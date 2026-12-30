// SPDX-License-Identifier: GPL-3.0-or-later

#include "editor.h"
#include "typing_flush.h"
#include "scintilla_keys.h"
#include <algorithm>
#include <QAccessible>
#include <QAccessibleWidget>
#include <QApplication>
#include <QFutureInterface>
#include <QFutureWatcher>
#include <QGuiApplication>
#include <QPointer>
#include <QRunnable>
#include <QThreadPool>
#include <QTimer>
#include <cstring>
#include "unicode_text.h"
#include "grapheme.h"
#include "line_number_margin.h"
#include "unicode_hex.h"
#include "editor_symbols.h"
#include "lexerutils.h"
#include "rustbridge.h"
#include "npp_palette.h"
#include "fonts.h"
#include "themes.h"
#include "config.h"
#include "hindi_words.h"
#include "large_doc.h"
#include "np_a11y.h"

// ALL 45 QScintilla lexers
#include <Qsci/qscilexerpython.h>
#include <Qsci/qscilexerjavascript.h>
#include <Qsci/qscilexercpp.h>
#include <Qsci/qscilexerhtml.h>
#include <Qsci/qscilexercss.h>
#include <Qsci/qscilexersql.h>
#include <Qsci/qscilexerbash.h>
#include <Qsci/qscilexerjava.h>
#include <Qsci/qscilexerruby.h>
#include <Qsci/qscilexerperl.h>
#include <Qsci/qscilexerlua.h>
#include <Qsci/qscilexermarkdown.h>
#include <Qsci/qscilexerjson.h>
#include <Qsci/qscilexerxml.h>
#include <Qsci/qscilexeryaml.h>
#include <Qsci/qscilexercsharp.h>
#include <Qsci/qscilexerbatch.h>
#include <Qsci/qscilexerdiff.h>
#include <Qsci/qscilexermakefile.h>
#include <Qsci/qscilexercmake.h>
#include <Qsci/qscilexerpascal.h>
// Optional lexers — available in QScintilla 2.14+ only
// Use __has_include to gracefully handle older versions
#if __has_include(<Qsci/qscilexeravs.h>)
#include <Qsci/qscilexeravs.h>
#define HAS_LEXER_AVS
#endif
#if __has_include(<Qsci/qscilexercoffeescript.h>)
#include <Qsci/qscilexercoffeescript.h>
#define HAS_LEXER_COFFEESCRIPT
#endif
#if __has_include(<Qsci/qscilexerd.h>)
#include <Qsci/qscilexerd.h>
#define HAS_LEXER_D
#endif
#if __has_include(<Qsci/qscilexerfortran.h>)
#include <Qsci/qscilexerfortran.h>
#include <Qsci/qscilexerfortran77.h>
#define HAS_LEXER_FORTRAN
#endif
#if __has_include(<Qsci/qscilexeridl.h>)
#include <Qsci/qscilexeridl.h>
#define HAS_LEXER_IDL
#endif
#if __has_include(<Qsci/qscilexermatlab.h>)
#include <Qsci/qscilexermatlab.h>
#include <Qsci/qscilexeroctave.h>
#define HAS_LEXER_MATLAB
#endif
#if __has_include(<Qsci/qscilexerpo.h>)
#include <Qsci/qscilexerpo.h>
#define HAS_LEXER_PO
#endif
#if __has_include(<Qsci/qscilexerpostscript.h>)
#include <Qsci/qscilexerpostscript.h>
#define HAS_LEXER_POSTSCRIPT
#endif
#if __has_include(<Qsci/qscilexerpov.h>)
#include <Qsci/qscilexerpov.h>
#define HAS_LEXER_POV
#endif
#if __has_include(<Qsci/qscilexerproperties.h>)
#include <Qsci/qscilexerproperties.h>
#define HAS_LEXER_PROPERTIES
#endif
#if __has_include(<Qsci/qscilexerspice.h>)
#include <Qsci/qscilexerspice.h>
#define HAS_LEXER_SPICE
#endif
#if __has_include(<Qsci/qscilexertcl.h>)
#include <Qsci/qscilexertcl.h>
#define HAS_LEXER_TCL
#endif
#if __has_include(<Qsci/qscilexertex.h>)
#include <Qsci/qscilexertex.h>
#define HAS_LEXER_TEX
#endif
#if __has_include(<Qsci/qscilexerverilog.h>)
#include <Qsci/qscilexerverilog.h>
#define HAS_LEXER_VERILOG
#endif
#if __has_include(<Qsci/qscilexervhdl.h>)
#include <Qsci/qscilexervhdl.h>
#define HAS_LEXER_VHDL
#endif
#if __has_include(<Qsci/qscilexermasm.h>)
#include <Qsci/qscilexermasm.h>
#define HAS_LEXER_MASM
#endif
#if __has_include(<Qsci/qscilexernasm.h>)
#include <Qsci/qscilexernasm.h>
#define HAS_LEXER_NASM
#endif
#if __has_include(<Qsci/qscilexerintelhex.h>)
#include <Qsci/qscilexerintelhex.h>
#define HAS_LEXER_INTELHEX
#endif
#if __has_include(<Qsci/qscilexersrec.h>)
#include <Qsci/qscilexersrec.h>
#define HAS_LEXER_SREC
#endif

#include <QAction>
#include <QContextMenuEvent>
#include <QCoreApplication>
#include <QFile>
#include <QFont>
#include <QColor>
#include <QFileInfo>
#include <QLocale>
#include <QHash>
#include <QKeySequence>
#include <QMenu>
#include <QMessageBox>
#include <QMouseEvent>
#include <QPainter>
#include <QResizeEvent>
#include <QScrollBar>
#include <QTextCodec>
#include <QScopedPointer>
#include <QApplication>
#include <QSet>
#include <QInputMethodEvent>
#include <QKeyEvent>
#include <QToolTip>
#include <QVector>
#include <QClipboard>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QThread>
#include <memory>
#include "gitgutter.h"
#include "theme_detect.h"
#include "git_hunk_apply.h"
#include "gutter_hunk_popup.h"

namespace {

static bool themeIsDark(const QString &themeName) {
    return themeName.compare("Dark", Qt::CaseInsensitive) == 0 ||
           themeName.compare("Monokai", Qt::CaseInsensitive) == 0;
}

struct MeasurementTheme {
    QColor bg;
    QColor border;
    QColor tick;
    QColor text;
    QColor accent;
    QColor overlay;
    QColor overlayText;
};

static MeasurementTheme measurementThemeFor(const QString &themeName) {
    if (themeIsDark(themeName)) {
        return {
            QColor("#252526"),
            QColor("#3C3C3C"),
            QColor("#6C737C"),
            QColor("#C8CDD4"),
            QColor("#D7BA7D"),
            QColor(215, 186, 125, 48),
            QColor("#1E1E1E")
        };
    }

    return {
        QColor("#F4F1EA"),
        QColor("#D7D0C4"),
        QColor("#9A9389"),
        QColor("#4B4A46"),
        QColor("#B7791F"),
        QColor(183, 121, 31, 40),
        QColor("#3A2A14")
    };
}

} // namespace

class EditorRulerBand : public QWidget {
public:
    enum Axis { Horizontal, Vertical };

    EditorRulerBand(Axis axis, QWidget *parent = nullptr)
        : QWidget(parent), m_axis(axis) {
        setAttribute(Qt::WA_TransparentForMouseEvents);
    }

    void setThemeName(const QString &themeName) {
        m_themeName = themeName;
        update();
    }

    void setScrollOffset(int offset) {
        m_scrollOffset = qMax(0, offset);
        update();
    }

    void setCrosshairPixel(int pixel) {
        m_crosshairPixel = pixel;
        update();
    }

    void clearCrosshairPixel() {
        m_crosshairPixel = -1;
        update();
    }

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter painter(this);
        const MeasurementTheme theme = measurementThemeFor(m_themeName);

        painter.fillRect(rect(), theme.bg);
        painter.setPen(theme.border);
        painter.drawRect(rect().adjusted(0, 0, -1, -1));

        painter.setPen(theme.tick);
        painter.setFont(notepatraUiFont(8));

        const int size = (m_axis == Horizontal) ? width() : height();
        for (int pos = 0; pos <= size; pos += 10) {
            const int logical = m_scrollOffset + pos;
            const bool major = (logical % 100) == 0;
            const bool mid = (logical % 50) == 0;
            const int tick = major ? 11 : (mid ? 8 : 5);

            if (m_axis == Horizontal) {
                painter.drawLine(pos, height() - 1, pos, height() - tick);
                if (major && pos + 24 < width()) {
                    painter.setPen(theme.text);
                    painter.drawText(pos + 2, 10, QString::number(logical));
                    painter.setPen(theme.tick);
                }
            } else {
                painter.drawLine(width() - 1, pos, width() - tick, pos);
                if (major && pos + 10 < height()) {
                    painter.save();
                    painter.translate(2, pos + 24);
                    painter.rotate(-90);
                    painter.setPen(theme.text);
                    painter.drawText(0, 0, QString::number(logical));
                    painter.restore();
                    painter.setPen(theme.tick);
                }
            }
        }

        if (m_crosshairPixel >= 0) {
            const int marker = m_crosshairPixel - m_scrollOffset;
            painter.setPen(QPen(theme.accent, 1));
            if (m_axis == Horizontal && marker >= 0 && marker < width()) {
                painter.drawLine(marker, 0, marker, height());
            } else if (m_axis == Vertical && marker >= 0 && marker < height()) {
                painter.drawLine(0, marker, width(), marker);
            }
        }
    }

private:
    Axis m_axis;
    QString m_themeName;
    int m_scrollOffset = 0;
    int m_crosshairPixel = -1;
};

class EditorCrosshairOverlay : public QWidget {
public:
    explicit EditorCrosshairOverlay(QWidget *parent = nullptr)
        : QWidget(parent) {
        setAttribute(Qt::WA_TransparentForMouseEvents);
    }

    void setThemeName(const QString &themeName) {
        m_themeName = themeName;
        update();
    }

    void setCrosshair(const QPoint &viewportPos, const QPoint &documentPx) {
        m_viewportPos = viewportPos;
        m_documentPx = documentPx;
        m_visible = true;
        update();
    }

    void clearCrosshair() {
        m_visible = false;
        update();
    }

protected:
    void paintEvent(QPaintEvent *) override {
        if (!m_visible) return;

        QPainter painter(this);
        const MeasurementTheme theme = measurementThemeFor(m_themeName);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setPen(QPen(theme.accent, 1));
        painter.drawLine(m_viewportPos.x(), 0, m_viewportPos.x(), height());
        painter.drawLine(0, m_viewportPos.y(), width(), m_viewportPos.y());

        //: Crosshair readout: %1 = x, %2 = y position in pixels
        const QString label = QCoreApplication::translate("Editor", "%1 px, %2 px").arg(m_documentPx.x()).arg(m_documentPx.y());
        painter.setFont(notepatraUiFont(9, QFont::DemiBold));
        QFontMetrics metrics(painter.font());
        QRect bubble(0, 0, metrics.horizontalAdvance(label) + 14, metrics.height() + 8);

        int bubbleX = m_viewportPos.x() + 10;
        int bubbleY = m_viewportPos.y() + 10;
        if (bubbleX + bubble.width() > width()) bubbleX = m_viewportPos.x() - bubble.width() - 10;
        if (bubbleY + bubble.height() > height()) bubbleY = m_viewportPos.y() - bubble.height() - 10;
        bubble.moveTopLeft(QPoint(qMax(4, bubbleX), qMax(4, bubbleY)));

        painter.setPen(Qt::NoPen);
        painter.setBrush(theme.overlay);
        painter.drawRoundedRect(bubble, 6, 6);
        painter.setPen(theme.overlayText);
        painter.drawText(bubble.adjusted(7, 0, -7, 0), Qt::AlignVCenter | Qt::AlignLeft, label);
    }

private:
    QString m_themeName;
    QPoint m_viewportPos;
    QPoint m_documentPx;
    bool m_visible = false;
};

// Every Editor alive, for Hindi suggestions from the other open documents.
static QList<Editor *> &liveEditors() {
    static QList<Editor *> list;
    return list;
}

// ── The text views' accessible ─────────────────────────────────────────
// QScintilla gives every text view an accessible (what a screen reader reads
// the text through) as soon as it is shown, whether or not anything reads
// it: Qt asks for one to announce the widget. From then on QScintilla tells
// it where the caret is after every scroll, caret move and repaint, and
// finds the caret's character offset by counting every character before
// it: about 60 ms a step deep in a 20 MB file, on each wheel step, Page Down
// or arrow key, with no screen reader anywhere.
//
// So unless assistive technology needs it (NpA11y::fullSupportWanted(), which
// is not Qt's "accessibility active": see np_a11y.h) a text view gets a plain
// accessible instead (its role, name and state, without the text), which
// QScintilla does not report to. When it becomes needed the plain ones are
// dropped, and each view gets QScintilla's own the next time it is asked;
// when it stops being needed, QScintilla's go and the plain ones come back.
namespace {
class PlainTextViewAccessible : public QAccessibleWidget {
public:
    explicit PlainTextViewAccessible(QWidget *w)
        : QAccessibleWidget(w, QAccessible::EditableText) {}
};

QAccessibleInterface *textViewAccessible(const QString &className, QObject *object) {
    // Asked for each class from the most derived up: Editor, then QsciScintilla
    // (the compare and formatter panes start here).
    if (className != QLatin1String("QsciScintilla") || !object || !object->isWidgetType())
        return nullptr;
    if (NpA11y::fullSupportWanted()) return nullptr;  // QScintilla's own
    return new PlainTextViewAccessible(static_cast<QWidget *>(object));
}

void fullSupportChanged(bool wanted) {
    // A screen reader gets every insert and delete again at once.
    for (Editor *e : liveEditors()) e->applyChangeMask();
    // Each view's accessible of the other kind goes: the plain ones when
    // full support starts, QScintilla's when it stops (they would go on
    // counting characters at every caret move). The next query makes the
    // right one.
    for (QWidget *w : QApplication::allWidgets()) {
        if (!qobject_cast<QsciScintilla *>(w)) continue;
        QAccessibleInterface *iface = QAccessible::queryAccessibleInterface(w);
        const bool plain = dynamic_cast<PlainTextViewAccessible *>(iface) != nullptr;
        if (iface && plain == wanted)
            QAccessible::deleteAccessibleInterface(QAccessible::uniqueId(iface));
    }
    // A reader that started with the window open is told where the focus
    // is, through the view's new accessible.
    QWidget *focus = QApplication::focusWidget();
    if (wanted && qobject_cast<QsciScintilla *>(focus)) {
        QAccessibleEvent ev(focus, QAccessible::Focus);
        QAccessible::updateAccessibility(&ev);
    }
}
}  // namespace

static void installTextViewAccessible() {
    static bool installed = false;
    if (installed) return;
    installed = true;
    QAccessible::installFactory(textViewAccessible);
    QObject::connect(NpA11y::notifier(), &NpA11y::Notifier::changed, NpA11y::notifier(),
                     &fullSupportChanged);
}

// QScintilla's destructor still sends notices (it closes an open list), and
// Qt drops this editor's own connections only after it: drop them first.
// That drops its own destroyed() connections too, so it leaves the list here.
Editor::~Editor() {
    liveEditors().removeAll(this);
    disconnect(this, nullptr, this, nullptr);
}

Editor::Editor(QWidget *parent) : QsciScintilla(parent) {
    m_fullModMask = long(SendScintilla(SCI_GETMODEVENTMASK));
    m_settleTimer = new QTimer(this);
    m_settleTimer->setSingleShot(true);
    m_settleTimer->setInterval(0);
    connect(m_settleTimer, &QTimer::timeout, this, &Editor::settleChange);
    installTextViewAccessible();
    liveEditors().append(this);  // ~Editor() takes it out
    setupEditor();
    setupMargins();

    viewport()->setMouseTracking(true);
    setMouseTracking(true);
    viewport()->installEventFilter(this);

    m_horizontalRuler = new EditorRulerBand(EditorRulerBand::Horizontal, this);
    m_verticalRuler = new EditorRulerBand(EditorRulerBand::Vertical, this);
    m_crosshairOverlay = new EditorCrosshairOverlay(viewport());
    m_rulerCorner = new QWidget(this);
    m_rulerCorner->setObjectName("editorRulerCorner");

    connect(this, &QsciScintilla::cursorPositionChanged, this, &Editor::onCursorMoved);
    connect(this, &QsciScintilla::marginClicked, this, &Editor::onMarginClicked);

    // QScintilla's own handler first, as before, minus a list with no screen under it.
    if (disconnect(this, SIGNAL(SCN_CHARADDED(int)), this, SLOT(handleCharAdded(int))))
        connect(this, &QsciScintillaBase::SCN_CHARADDED, this, [this](int ch) {
            const AutoCompletionSource src = autoCompletionSource();
            const bool hold = src != AcsNone && !completionAnchorOnScreen();
            if (hold) setAutoCompletionSource(AcsNone);
            QMetaObject::invokeMethod(this, "handleCharAdded", Qt::DirectConnection, Q_ARG(int, ch));
            if (hold) setAutoCompletionSource(src);
        });

    // v0.1.91 — manual change-history tracking. SCN_MODIFIED tells us which
    // lines changed; SCN_SAVEPOINTREACHED tells us the user just saved (or
    // we just loaded — guarded by m_loadingFile).
    // Typed-word completion for non-ASCII words (QScintilla's own word scan
    // is byte-based and never sees them). Runs after QScintilla's handler.
    // Not for the characters of a word the phonetic composer is putting in:
    // it asks for suggestions itself when a word is picked with Enter or a click.
    connect(this, &QsciScintillaBase::SCN_CHARADDED, this, [this](int) {
        settleChange();
        if (NpTypingFlush::committing() == 0) showUnicodeWordCompletion(true);
    });
    // "Enter is a new line" holds only for the suggestions shown after a
    // picked word: once any list closes (Esc, Tab, a click, a key that ends
    // the word), Enter takes an entry of the next list again.
    connect(this, &QsciScintillaBase::SCN_AUTOCCANCELLED, this,
            [this]() { m_suggestEnterIsNewline = false; });
    connect(this, QOverload<const char *, int>::of(&QsciScintillaBase::SCN_AUTOCSELECTION), this,
            [this](const char *, int) { m_suggestEnterIsNewline = false; });
    connect(this, &QsciScintillaBase::SCN_MODIFIED, this,
            [this](int pos, int type, const char *text, int length) {
                onChangeNotice(pos, type, text, length);
            });
    connect(this, &QsciScintillaBase::SCN_MODIFIED,
            this, &Editor::onScintillaModified);
    // convertEols' container undo actions, met by undo and redo.
    connect(this, &QsciScintillaBase::SCN_MODIFIED, this,
            [this](int, int type, const char *, int, int, int, int, int, int token, int) {
                if ((type & 0x40000) && (type & (0x20 | 0x40))) eolUndoStep(token, type);
            });
    connect(this, &QsciScintillaBase::SCN_SAVEPOINTREACHED,
            this, &Editor::onSavePointReached);
    connect(this, &QsciScintillaBase::SCN_SAVEPOINTLEFT,
            this, &Editor::onSavePointLeft);
    // D3 — invalidate the cached status-bar word count on every edit.
    // D8 — same edit marks the buffer as needing one session re-serialization
    // (covers user edits AND programmatic setText: loadFile, restore overlay,
    // encoding reload — all correctly force the next autosave tick to write).
    connect(this, &QsciScintilla::textChanged, this, [this]() {
        m_wordCountDirty = true;
        m_sessionTextDirty = true;
    });
    connect(horizontalScrollBar(), &QScrollBar::valueChanged, this, [this]() { syncMeasurementUi(); });
    connect(verticalScrollBar(), &QScrollBar::valueChanged, this, [this]() { syncMeasurementUi(); });

    setDocumentRulersVisible(Config::instance().showDocumentRulers);
    setCrosshairVisible(Config::instance().showCrosshair);
}

void Editor::setupEditor() {
    // v0.1.42 — every Config-controlled value is consumed by applyConfig().
    // setupEditor() now sets only the bits that don't have a Config knob
    // (brace-match colours, sticky-scroll, paper colour). Everything else
    // is applied through applyConfig() so the user's Preferences dialog
    // changes propagate via a single code path.
    setUtf8(true);

    setCaretLineBackgroundColor(QColor("#E8F5E9"));  // pastel green

    // Explicit colors — black text on white background
    setPaper(QColor("#FFFFFF"));
    setColor(QColor("#000000"));
    setMarginsBackgroundColor(QColor("#E4E4E4"));
    setMarginsForegroundColor(QColor("#2B91AF"));
    // Whitespace and EOL visibility are NOT set here — applyConfig() below owns
    // them, along with the rest of View > Show Symbol. Setting them here too
    // would just be a second, stale answer to the same question.
    setBackspaceUnindents(true);
    setTabIndents(true);
    setBraceMatching(QsciScintilla::StrictBraceMatch);
    setMatchedBraceBackgroundColor(QColor("#FFCCCC"));   // light red background
    setMatchedBraceForegroundColor(QColor("#CC0000"));   // dark red text
    setUnmatchedBraceBackgroundColor(QColor("#FF0000")); // bright red = unmatched
    setUnmatchedBraceForegroundColor(QColor("#FFFFFF")); // white text on red

    // Sticky scrolling — slower scroll speed, scroll past end
    SendScintilla(SCI_SETMOUSEDWELLTIME, 200);
    SendScintilla(SCI_SETENDATLASTLINE, 0);  // allow scrolling past last line
    SendScintilla(SCI_SETSCROLLWIDTH, 1);
    SendScintilla(SCI_SETSCROLLWIDTHTRACKING, 1);

    // v0.1.56 — multi-cursor / column-edit support.
    // SCI_SETMULTIPLESELECTION              → allow more than one caret/selection
    // SCI_SETADDITIONALSELECTIONTYPING      → typing inserts at every caret
    // SCI_SETMULTIPASTE                     → paste duplicates to every selection
    // SCI_SETADDITIONALCARETSBLINK / VISIBLE→ secondary carets render exactly like
    //                                          the primary so the user sees them all
    // SCI_SETRECTANGULARSELECTIONMODIFIER   → Alt+drag → column / rectangular select
    //                                          (the usual editor convention)
    // After this is enabled the user can:
    //   • Ctrl+click anywhere to ADD a caret at that position
    //   • Alt+drag down 50 lines to make a column selection
    //   • Type once and the same text appears at every caret / column row
    //   • Esc collapses back to a single caret
    SendScintilla(SCI_SETMULTIPLESELECTION, 1);
    SendScintilla(SCI_SETADDITIONALSELECTIONTYPING, 1);
    SendScintilla(SCI_SETMULTIPASTE, SC_MULTIPASTE_EACH);
    SendScintilla(SCI_SETADDITIONALCARETSBLINK, 1);
    SendScintilla(SCI_SETADDITIONALCARETSVISIBLE, 1);
    SendScintilla(SCI_SETRECTANGULARSELECTIONMODIFIER, SCMOD_ALT);
    // Make additional selections visually distinct enough to see at a glance.
    SendScintilla(SCI_SETADDITIONALSELALPHA, 90);

    setAutoCompletionCaseSensitivity(false);
    setAutoCompletionReplaceWord(true);

    // Apply every Config-controlled setting. Single source of truth.
    applyConfig();
}

// v0.1.42 — applyConfig() reads every Config field that affects the
// editor and applies it. Called by setupEditor() at construction, by
// the Preferences dialog after OK, and by anything else that mutates
// Config and needs to push the change to all open editors.
void Editor::applyConfig() {
    const auto &cfg = Config::instance();

    // Font (family + size)
    QFont font = notepatraCodeFont(cfg.fontSize > 0 ? cfg.fontSize : 11);
    if (cfg.smoothFont) font.setStyleStrategy(QFont::PreferAntialias);
    else                font.setStyleStrategy(QFont::NoAntialias);
    setFont(font);
    setMarginsFont(font);

    // Caret
    setCaretWidth(qBound(1, cfg.caretWidth, 3));
    setCaretLineVisible(cfg.highlightCurrentLine);

    // Tabs / indentation
    setIndentationsUseTabs(cfg.useTabs);
    setTabWidth(qMax(1, cfg.tabWidth));
    setAutoIndent(cfg.autoIndent);

    // Show Symbol state, so a newly-opened tab looks like every other tab and
    // the setting survives a restart.
    applySymbolSettings();

    // Word completion as configured; applySizeLimits() holds back
    // QScintilla's whole-document word scan on a big document.
    setAutoCompletionSource(cfg.autoComplete ? QsciScintilla::AcsAll : QsciScintilla::AcsNone);
    setAutoCompletionThreshold(cfg.autoComplete ? qMax(1, cfg.autoCompleteThreshold) : -1);
    m_heldCompletion = -1;

    // Wrap, indent guides, edge line, brace matching: as configured, within
    // this document's size limits. Zoom, Preferences and theme changes all
    // come through here, so a big tab never gets them back.
    applySizeLimits();

    // Line-number margin
    setMarginLineNumbers(0, cfg.showLineNumbers);
    // Shown: as wide as the largest number in this font (a new font size,
    // or numbers switched back on, which left the margin at width 0).
    if (cfg.showLineNumbers) NpLineNumbers::fit(this, lines());
    else setMarginWidth(0, 0);

    // Fold style
    QsciScintilla::FoldStyle fs = QsciScintilla::BoxedTreeFoldStyle;
    if (cfg.foldStyle == "CircleTree")  fs = QsciScintilla::CircledTreeFoldStyle;
    else if (cfg.foldStyle == "Plain")  fs = QsciScintilla::PlainFoldStyle;
    else if (cfg.foldStyle == "Boxed")  fs = QsciScintilla::BoxedFoldStyle;
    else if (cfg.foldStyle == "Circle") fs = QsciScintilla::CircledFoldStyle;
    else if (cfg.foldStyle == "None")   fs = QsciScintilla::NoFoldStyle;
    setFolding(fs, 2);

    // Default EOL for new documents — only applied when this editor has
    // no file path yet (i.e. it's a fresh "Untitled" buffer). Applying
    // it to a loaded file would silently change CRLF/LF/CR which the
    // user explicitly opened.
    if (m_filePath.isEmpty()) {
        if      (cfg.defaultEol == "Windows") { setEolMode(QsciScintilla::EolWindows); m_eolName = "Windows (CR LF)"; }
        else if (cfg.defaultEol == "Mac")     { setEolMode(QsciScintilla::EolMac);     m_eolName = "Macintosh (CR)"; }
        else                                  { setEolMode(QsciScintilla::EolUnix);    m_eolName = "Unix (LF)"; }
        emit eolModeChanged(m_eolName);
    }

    // Document rulers + crosshair (already had Config-driven setters)
    setDocumentRulersVisible(cfg.showDocumentRulers);
    setCrosshairVisible(cfg.showCrosshair);
}

namespace {
// The flags of Scintilla's insert and delete notifications. A notification
// goes out when it shares a bit with the mask, so masking these leaves the
// before-change notices (and markers, folds, container steps) going out,
// and the inserts and deletes not.
constexpr long kChangeNoticeFlags =
    QsciScintillaBase::SC_MOD_INSERTTEXT | QsciScintillaBase::SC_MOD_DELETETEXT |
    QsciScintillaBase::SC_PERFORMED_USER | QsciScintillaBase::SC_PERFORMED_UNDO |
    QsciScintillaBase::SC_PERFORMED_REDO | QsciScintillaBase::SC_MULTISTEPUNDOREDO |
    QsciScintillaBase::SC_LASTSTEPINUNDOREDO | QsciScintillaBase::SC_MULTILINEUNDOREDO |
    QsciScintillaBase::SC_STARTACTION;
constexpr int kInsertNotice = QsciScintillaBase::SC_MOD_INSERTTEXT;
constexpr int kDeleteNotice = QsciScintillaBase::SC_MOD_DELETETEXT;
constexpr int kBeforeNotices =
    QsciScintillaBase::SC_MOD_BEFOREINSERT | QsciScintillaBase::SC_MOD_BEFOREDELETE;
constexpr int kUndoRedo =
    QsciScintillaBase::SC_PERFORMED_UNDO | QsciScintillaBase::SC_PERFORMED_REDO;
}  // namespace

void Editor::onChangeNotice(int pos, int type, const char *text, int length) {
    if (type & kBeforeNotices) {
        settleChange();  // the change before this one
        trackCompletionWords(pos, type, length);
        // Before an insert / delete: the document is still as it was.
        if (m_journal) m_journal->aboutToChange();
        if (m_changesMasked) {
            // No insert / delete notification follows: settleChange()
            // finishes this one.
            m_pendingChange.on = true;
            m_pendingChange.insert = (type & QsciScintillaBase::SC_MOD_BEFOREINSERT) != 0;
            m_pendingChange.type = type;
            m_pendingChange.pos = pos;
            m_pendingChange.len = length;
            m_pendingChange.linesBefore = lines();
            ++m_editStamp;
            m_lastEdit.start();
            m_lastChangeUndoRedo = (type & kUndoRedo) != 0;
            if (!m_settleTimer->isActive()) m_settleTimer->start();
        }
        return;
    }
    if (!(type & (kInsertNotice | kDeleteNotice))) return;
    if (m_pendingChange.on) {
        // The mask came back between this change's two notifications: it
        // was taken as masked, and is finished that way.
        settleChange();
        return;
    }
    trackCompletionWords(pos, type, length);
    ++m_editStamp;  // undo and redo too: Alt+X remembers only its own last edit
    m_lastEdit.start();
    m_lastChangeUndoRedo = (type & kUndoRedo) != 0;  // performed by undo / redo
    const qint64 docLen = qint64(SendScintilla(SCI_GETLENGTH));
    if (m_journal) {
        if (type & kInsertNotice) m_journal->inserted(pos, text, length, docLen);
        else m_journal->deleted(pos, length, docLen);
    }
    // A paste, Replace All or undo can carry the document across a size
    // limit; a key cannot, but it costs one length read to check.
    if (sizeClassFor(docLen) != m_sizeClass ||
        (docLen > NpLargeDoc::kQuietChangesBytes) != m_overQuietSize)
        applySizeLimits();
}

// What the masked insert / delete notification would have done: the
// journal, word completion, change history and the size limits, then
// QScintilla's textChanged and linesChanged (it sent those first; nothing
// connected to them reads the others).
void Editor::settleChange() {
    if (!m_pendingChange.on) return;
    const PendingChange c = m_pendingChange;
    m_pendingChange = PendingChange();
    const int type = (c.insert ? kInsertNotice : kDeleteNotice) | (c.type & kUndoRedo);
    const qint64 docLen = qint64(SendScintilla(SCI_GETLENGTH));
    if (m_journal) {
        if (c.insert) {
            // The text is in the document now (the before-change notice
            // carries none); room for the NUL SCI_GETTEXTRANGE adds.
            QByteArray b(int(c.len) + 1, Qt::Uninitialized);
            SendScintilla(SCI_GETTEXTRANGE, c.pos, c.pos + c.len, b.data());
            m_journal->inserted(c.pos, b.constData(), c.len, docLen);
        } else {
            m_journal->deleted(c.pos, c.len, docLen);
        }
    }
    trackCompletionWords(int(c.pos), type, int(c.len));
    const int linesAdded = lines() - c.linesBefore;
    onScintillaModified(int(c.pos), type, nullptr, int(c.len), linesAdded, 0, 0, 0, 0, 0);
    if (sizeClassFor(docLen) != m_sizeClass ||
        (docLen > NpLargeDoc::kQuietChangesBytes) != m_overQuietSize)
        applySizeLimits();
    emit textChanged();
    if (linesAdded != 0) emit linesChanged();
}

void Editor::applyChangeMask() {
    if (m_bulkDepth > 0) return;  // endBulk() sets it
    const bool masked = m_overQuietSize && !NpA11y::fullSupportWanted();
    if (!masked) settleChange();
    m_changesMasked = masked;
    SendScintilla(SCI_SETMODEVENTMASK,
                  (unsigned long)(masked ? m_fullModMask & ~kChangeNoticeFlags : m_fullModMask));
}

int Editor::sizeClassFor(qint64 bytes) {
    if (bytes > NpLargeDoc::kLargeDocBytes) return 2;
    if (bytes > qMin(NpLargeDoc::kWrapMaxBytes, NpLargeDoc::kAutoCompleteMaxBytes)) return 1;
    return 0;
}

void Editor::applySizeLimits() { applySizeLimitsFor(SendScintilla(SCI_GETLENGTH)); }

bool Editor::wrapHeldOff() const {
    return Config::instance().wordWrap && wrapMode() == QsciScintilla::WrapNone &&
           m_sizeClass > 0;
}

void Editor::applySizeLimitsFor(qint64 bytes) {
    const auto &cfg = Config::instance();
    m_sizeClass = sizeClassFor(bytes);
    m_overQuietSize = bytes > NpLargeDoc::kQuietChangesBytes;
    applyChangeMask();
    const bool large = m_sizeClass == 2;

    const bool wrap = cfg.wordWrap && bytes <= NpLargeDoc::kWrapMaxBytes;
    const QsciScintilla::WrapMode wm = wrap ? QsciScintilla::WrapWord : QsciScintilla::WrapNone;
    if (wrapMode() != wm) setWrapMode(wm);

    // QScintilla's AcsAll / AcsDocument read the whole document on every
    // key past the threshold (its own scan, not a virtual we can bound).
    // Over the limit the source becomes AcsAPIs: no word scan, while the
    // editor's own word completion (showUnicodeWordCompletion, a bounded
    // read per key) keeps working. Back as it was when the text is small
    // again. Only ever held back, never chosen here: the source itself is
    // the editor's setting (applyConfig, or a caller's own).
    const QsciScintilla::AutoCompletionSource src = autoCompletionSource();
    if (bytes > NpLargeDoc::kAutoCompleteMaxBytes) {
        if (src == QsciScintilla::AcsAll || src == QsciScintilla::AcsDocument) {
            m_heldCompletion = int(src);
            setAutoCompletionSource(QsciScintilla::AcsAPIs);
        }
    } else if (m_heldCompletion >= 0) {
        if (src == QsciScintilla::AcsAPIs)
            setAutoCompletionSource(QsciScintilla::AutoCompletionSource(m_heldCompletion));
        m_heldCompletion = -1;
    }

    setIndentationGuides(cfg.showIndentGuides && !large);
    if (cfg.showEdge && !large) {
        setEdgeMode(QsciScintilla::EdgeLine);
        setEdgeColumn(qMax(1, cfg.edgeColumn));
    } else {
        setEdgeMode(QsciScintilla::EdgeNone);
    }
    // Brace matching may scan to the end of the document for a partner.
    setBraceMatching(large ? QsciScintilla::NoBraceMatch : QsciScintilla::StrictBraceMatch);
}

// v0.1.42 — encoding API.
void Editor::setEncoding(const QString &name) {
    if (m_encoding == name) return;
    m_encoding = name;
    emit encodingChanged(m_encoding);
}

// The legacy single-byte codec for an encoding label, or nullptr for the
// Unicode encodings (UTF-8/16/32 store every character).
static QTextCodec *legacyCodecFor(const QString &enc) {
    const QString lower = enc.toLower();
    if (enc.isEmpty() || lower.startsWith(QLatin1String("utf"))) return nullptr;
    QTextCodec *codec = QTextCodec::codecForName(enc.toUtf8());
    if (!codec) {
        if (lower.contains("ansi") || lower.contains("windows-1252"))
            codec = QTextCodec::codecForName("Windows-1252");
        else if (lower.contains("iso-8859-1") || lower.contains("latin-1"))
            codec = QTextCodec::codecForName("ISO 8859-1");
    }
    return codec;
}

QString Editor::unencodableReport(const QString &encoding, const QString &text, bool localized) {
    QTextCodec *codec = legacyCodecFor(encoding);
    if (!codec || codec->canEncode(text)) return QString();
    // Slow path only when something is lost: walk whole characters (a flag,
    // an emoji with its skin tone or VS16, a letter with its marks), count
    // the ones the codec cannot hold and list the first few distinct ones.
    constexpr int kListed = 8;
    int count = 0, firstLine = 0, line = 1;
    QStringList listed;
    bool more = false;
    for (int i = 0; i < text.size();) {
        const QChar c = text.at(i);
        if (c == QLatin1Char('\n')) { ++line; ++i; continue; }
        if (c.unicode() < 0x80) { ++i; continue; }
        const int end = Grapheme::clusterEnd(text, i);
        const QString cluster = text.mid(i, end - i);
        i = end;
        if (codec->canEncode(cluster)) continue;
        if (count++ == 0) firstLine = line;
        if (listed.contains(cluster)) continue;
        if (listed.size() < kListed) listed << cluster;
        else more = true;
    }
    if (count == 0) return QString();
    QStringList shown;
    for (const QString &cl : listed) {
        QStringList codes;
        for (const uint cp : cl.toUcs4())
            codes << QStringLiteral("U+") +
                         QString::number(cp, 16).toUpper().rightJustified(4, QLatin1Char('0'));
        shown << QStringLiteral("\"%1\" (%2)").arg(cl, codes.join(QLatin1Char(' ')));
    }
    if (localized)
        //: %1 = encoding name, %2 = line number, %3 = the characters with their code points.
        return tr("%1 cannot store %n character(s) in this document, starting on "
                  "line %2: %3. Saving in %1 would replace them with '?'. "
                  "Keep the file in UTF-8 instead (Encoding > Convert to > UTF-8).",
                  nullptr, count)
            .arg(encoding)
            .arg(firstLine)
            .arg(shown.join(QStringLiteral(", ")) + (more ? QStringLiteral(", ...") : QString()));
    return QStringLiteral("%1 cannot store %2 character(s) in this document, starting on "
                          "line %3: %4%5. Saving in %1 would replace them with '?'. "
                          "Keep the file in UTF-8 instead (Encoding > Convert to > UTF-8).")
        .arg(encoding).arg(count).arg(firstLine)
        .arg(shown.join(QStringLiteral(", ")), more ? QStringLiteral(", ...") : QString());
}

bool Editor::saveAsUtf8Instead(const QString &path) {
    if (!convertEncoding(QStringLiteral("UTF-8"))) return false;
    return saveFile(path);
}

bool Editor::convertEncoding(const QString &name, QString *problem, QString *problemLocalized) {
    // Keep the current QString text in memory (Qt strings are unicode);
    // only the LABEL changes. Next saveFile() writes bytes in the new
    // encoding. Marks the buffer dirty so the user is prompted to save.
    if (m_encoding == name) return true;
    const QString report = unencodableReport(name, text());
    if (!report.isEmpty()) {
        if (problem) *problem = report;
        if (problemLocalized) *problemLocalized = unencodableReport(name, text(), true);
        return false;
    }
    m_encoding = name;
    setModified(true);
    emit encodingChanged(m_encoding);
    return true;
}

bool Editor::reloadWithEncoding(const QString &name, bool force) {
    NpTypingFlush::before(this);
    if (m_filePath.isEmpty()) {
        // No file on disk to re-read from. Treat like convertEncoding.
        convertEncoding(name);
        return true;
    }
    if (isModified() && !force) return false;

    // Read raw bytes from disk and decode with the user's chosen codec.
    QFile f(m_filePath);
    if (!f.open(QIODevice::ReadOnly)) return false;
    QByteArray bytes = f.readAll();
    f.close();

    QString decoded;
    QString finalLabel = name;
    if (name.compare("UTF-8 BOM", Qt::CaseInsensitive) == 0 ||
        name.compare("UTF-8-BOM", Qt::CaseInsensitive) == 0) {
        if (bytes.startsWith(QByteArray::fromHex("EFBBBF")))
            bytes.remove(0, 3);
        decoded = QString::fromUtf8(bytes);
        finalLabel = QStringLiteral("UTF-8 BOM");
    } else if (name.compare("UTF-8", Qt::CaseInsensitive) == 0) {
        if (bytes.startsWith(QByteArray::fromHex("EFBBBF")))
            bytes.remove(0, 3);
        decoded = QString::fromUtf8(bytes);
    } else if (name.compare("UTF-16 LE BOM", Qt::CaseInsensitive) == 0) {
        if (bytes.startsWith(QByteArray::fromHex("FFFE")))
            bytes.remove(0, 2);
        QTextCodec *codec = QTextCodec::codecForName("UTF-16LE");
        if (!codec) return false;
        decoded = codec->toUnicode(bytes);
    } else if (name.compare("UTF-16 BE BOM", Qt::CaseInsensitive) == 0) {
        if (bytes.startsWith(QByteArray::fromHex("FEFF")))
            bytes.remove(0, 2);
        QTextCodec *codec = QTextCodec::codecForName("UTF-16BE");
        if (!codec) return false;
        decoded = codec->toUnicode(bytes);
    } else if (name.compare("UTF-32 LE BOM", Qt::CaseInsensitive) == 0) {
        if (bytes.startsWith(QByteArray::fromHex("FFFE0000")))
            bytes.remove(0, 4);
        const int n = bytes.size() / 4;
        QVector<uint> ucs4;
        ucs4.reserve(n);
        const uchar *p = reinterpret_cast<const uchar*>(bytes.constData());
        for (int i = 0; i < n; ++i) {
            const uchar *q = p + i * 4;
            ucs4.append(quint32(q[0]) | (quint32(q[1]) << 8) |
                        (quint32(q[2]) << 16) | (quint32(q[3]) << 24));
        }
        // fromUcs4 emits surrogate pairs for code points >0xFFFF (non-BMP safe).
        decoded = QString::fromUcs4(ucs4.constData(), ucs4.size());
    } else if (name.compare("UTF-32 BE BOM", Qt::CaseInsensitive) == 0) {
        if (bytes.startsWith(QByteArray::fromHex("0000FEFF")))
            bytes.remove(0, 4);
        const int n = bytes.size() / 4;
        QVector<uint> ucs4;
        ucs4.reserve(n);
        const uchar *p = reinterpret_cast<const uchar*>(bytes.constData());
        for (int i = 0; i < n; ++i) {
            const uchar *q = p + i * 4;
            ucs4.append((quint32(q[0]) << 24) | (quint32(q[1]) << 16) |
                        (quint32(q[2]) << 8) | quint32(q[3]));
        }
        decoded = QString::fromUcs4(ucs4.constData(), ucs4.size());
    } else {
        QTextCodec *codec = QTextCodec::codecForName(name.toUtf8());
        if (!codec) {
            const QString lower = name.toLower();
            if (lower.contains("utf-16 le") || lower == "utf-16le")
                codec = QTextCodec::codecForName("UTF-16LE");
            else if (lower.contains("utf-16 be") || lower == "utf-16be")
                codec = QTextCodec::codecForName("UTF-16BE");
            else if (lower.contains("ansi") || lower.contains("windows-1252"))
                codec = QTextCodec::codecForName("Windows-1252");
            else if (lower.contains("iso-8859-1") || lower.contains("latin-1"))
                codec = QTextCodec::codecForName("ISO 8859-1");
        }
        if (!codec) return false;
        decoded = codec->toUnicode(bytes);
    }

    {
        // Mirror loadFile: the savepoint lands in the m_loadingFile branch of
        // onSavePointReached, so the reopened doc starts with clean history.
        ScopedBulkLoad bulk(this);
        setText(decoded);
        JournalBase base;  // the file read another way: nothing else holds this text
        base.kind = JournalBase::Unknown;
        base.docLen = qint64(SendScintilla(SCI_GETLENGTH));
        setJournalBase(base);
        setModified(false);
    }
    m_encoding = finalLabel;
    emit encodingChanged(m_encoding);
    return true;
}

// v0.1.42 — set EOL by friendly name. Optionally converts existing text.
void Editor::setEolModeByName(const QString &name, bool convertExisting) {
    QsciScintilla::EolMode mode = QsciScintilla::EolUnix;
    QString display = "Unix (LF)";
    if (name.contains("Windows") || name.contains("CRLF") || name.contains("CR LF")) {
        mode = QsciScintilla::EolWindows; display = "Windows (CR LF)";
    } else if (name.contains("Mac") || (name.contains("CR") && !name.contains("LF"))) {
        mode = QsciScintilla::EolMac; display = "Macintosh (CR)";
    }
    setEolMode(mode);
    if (convertExisting) convertEols(mode);
    if (m_eolName != display) {
        m_eolName = display;
        emit eolModeChanged(m_eolName);
    }
}

// SCI_CONVERTEOLS changes one line end at a time, and QScintilla 2.14 counts
// the characters from the start of the document for every change it is told
// of (its accessibility events): a 512 KB file took 20 s, a 3 MB one many
// minutes, and undoing it as long again. The converted text in one
// replacement is one pass, and one undo step, as the conversion was. A
// conversion keeps every line where it is, so markers and the caret go back
// to their lines.
namespace {
// Tokens of convertEols' container undo actions.
constexpr int kEolStepStart = 0x4e504531, kEolStepEnd = 0x4e504532;
constexpr unsigned kLineMarkers = (1u << 21) - 1;  // markers 0-20
}  // namespace

QVector<QPair<long, unsigned>> Editor::lineMarkers() const {
    QVector<QPair<long, unsigned>> marks;
    for (long l = long(SendScintilla(SCI_MARKERNEXT, 0UL, long(kLineMarkers))); l >= 0;
         l = long(SendScintilla(SCI_MARKERNEXT, (unsigned long)(l + 1), long(kLineMarkers))))
        marks.append({l, unsigned(SendScintilla(SCI_MARKERGET, (unsigned long)l)) & kLineMarkers});
    return marks;
}

void Editor::setLineMarkers(const QVector<QPair<long, unsigned>> &marks) {
    for (int m = 0; m < 21; ++m) SendScintilla(SCI_MARKERDELETEALL, (unsigned long)m);
    for (const auto &mk : marks)
        for (int m = 0; m < 21; ++m)
            if (mk.second & (1u << m)) SendScintilla(SCI_MARKERADD, (unsigned long)mk.first, long(m));
}

// Undo meets the end of convertEols' step first, redo its start: the
// markers are read there, before the text changes, and set again at the
// other end, after it.
void Editor::eolUndoStep(int token, int type) {
    if (token != kEolStepStart && token != kEolStepEnd) return;
    const bool undo = (type & 0x20) != 0;  // SC_PERFORMED_UNDO
    if (token == (undo ? kEolStepEnd : kEolStepStart)) {
        m_eolStepMarkers = lineMarkers();
    } else {
        setLineMarkers(m_eolStepMarkers);
        m_eolStepMarkers.clear();
    }
}

void Editor::convertEols(EolMode mode) {
    if (isReadOnly()) return;
    const QByteArray before = documentBytes();
    const char *eol = mode == EolWindows ? "\r\n" : (mode == EolMac ? "\r" : "\n");
    const int eolLen = mode == EolWindows ? 2 : 1;
    QByteArray after;
    after.reserve(mode == EolWindows ? before.size() + before.count('\n') + 16 : before.size());
    const char *p = before.constData();
    const qint64 n = before.size();
    qint64 run = 0;
    for (qint64 i = 0; i < n; ++i) {
        const char c = p[i];
        if (c != '\r' && c != '\n') continue;
        after.append(p + run, int(i - run));
        after.append(eol, eolLen);
        if (c == '\r' && i + 1 < n && p[i + 1] == '\n') ++i;
        run = i + 1;
    }
    after.append(p + run, int(n - run));
    if (after == before) return;

    // Every line keeps its number: the markers go back by line.
    const QVector<QPair<long, unsigned>> marks = lineMarkers();
    auto where = [this](long pos) {
        const long line = long(SendScintilla(SCI_LINEFROMPOSITION, (unsigned long)pos));
        return qMakePair(line, pos - long(SendScintilla(SCI_POSITIONFROMLINE, (unsigned long)line)));
    };
    const auto caret = where(long(SendScintilla(SCI_GETCURRENTPOS)));
    const auto anchor = where(long(SendScintilla(SCI_GETANCHOR)));
    const long firstLine = long(SendScintilla(SCI_GETFIRSTVISIBLELINE));
    const long xOffset = long(SendScintilla(SCI_GETXOFFSET));

    // The two container actions tell undo and redo where the replacement
    // starts and ends (eolUndoStep).
    SendScintilla(SCI_BEGINUNDOACTION);
    SendScintilla(SCI_ADDUNDOACTION, (unsigned long)kEolStepStart, 0L);
    SendScintilla(SCI_TARGETWHOLEDOCUMENT);
    SendScintilla(SCI_REPLACETARGET, uintptr_t(after.size()), after.constData());
    SendScintilla(SCI_ADDUNDOACTION, (unsigned long)kEolStepEnd, 0L);
    SendScintilla(SCI_ENDUNDOACTION);

    // The removed lines' markers all landed on line 0.
    setLineMarkers(marks);
    auto back = [this](const QPair<long, long> &at) {
        const long start = long(SendScintilla(SCI_POSITIONFROMLINE, (unsigned long)at.first));
        const long end = long(SendScintilla(SCI_GETLINEENDPOSITION, (unsigned long)at.first));
        return start < 0 ? long(SendScintilla(SCI_GETLENGTH)) : qMin(start + at.second, end);
    };
    SendScintilla(SCI_SETSEL, (unsigned long)back(anchor), long(back(caret)));
    SendScintilla(SCI_SETFIRSTVISIBLELINE, (unsigned long)firstLine);
    SendScintilla(SCI_SETXOFFSET, (unsigned long)xOffset);
}

// v0.1.42 — zoom that persists to Config.
void Editor::zoomInPersistent() {
    auto &cfg = Config::instance();
    cfg.fontSize = qBound(6, cfg.fontSize + 1, 48);
    cfg.save();
    applyConfig();
}
void Editor::zoomOutPersistent() {
    auto &cfg = Config::instance();
    cfg.fontSize = qBound(6, cfg.fontSize - 1, 48);
    cfg.save();
    applyConfig();
}
void Editor::zoomResetPersistent() {
    auto &cfg = Config::instance();
    cfg.fontSize = 11;
    cfg.save();
    applyConfig();
}

int Editor::horizontalPixelOffset() const {
    return (int)SendScintilla(SCI_GETXOFFSET);
}

int Editor::verticalPixelOffset() const {
    const int lineHeight = qMax(1, (int)SendScintilla(SCI_TEXTHEIGHT, 0));
    const int firstVisibleLine = (int)SendScintilla(SCI_GETFIRSTVISIBLELINE);
    return qMax(0, firstVisibleLine * lineHeight);
}

void Editor::setupMargins() {
    // Line numbers
    setMarginType(0, QsciScintilla::NumberMargin);
    setMarginLineNumbers(0, true);
    NpLineNumbers::follow(this); // wider as the file grows past 99,999 lines

    // Fold margin
    setMarginType(2, QsciScintilla::SymbolMargin);
    setMarginWidth(2, 14);
    setMarginSensitivity(2, true);

    // Bookmark margin
    setMarginType(1, QsciScintilla::SymbolMargin);
    setMarginWidth(1, 16);
    setMarginSensitivity(1, true);
    markerDefine(QsciScintilla::Circle, 0);
    setMarkerForegroundColor(QColor("#FF0000"), 0);
    setMarkerBackgroundColor(QColor("#FF0000"), 0);

    // ─── Change-history gutter (margin 3) ────────────────────────────────
    // v0.1.91 — switched from per-file git-diff painting to Scintilla's
    // built-in Change History:
    //   • Edit a line → orange strip on the margin (unsaved change).
    //   • Save the file → strip turns green (saved change since file open).
    //   • Works for ANY file, in git or not — no git dependency for visuals.
    //
    // Margin click is still sensitive: onMarginClicked() falls back to
    // GitGutter::hunksForFile() to pop the stage-from-gutter dialog when
    // the file IS in a repo. The two features now coexist cleanly — the
    // visual strip tracks editor state; the click tracks repo state.
    setMarginType(3, QsciScintilla::SymbolMargin);
    setMarginWidth(3, 4);
    setMarginSensitivity(3, true);

    // Scintilla marker numbers reserved for change history (SC_MARKNUM_*):
    //   21 REVERTED_TO_ORIGIN          — edited, then reverted (no diff vs disk)
    //   22 SAVED                       — modified and saved → GREEN
    //   23 MODIFIED                    — modified, unsaved   → ORANGE
    //   24 REVERTED_TO_MODIFIED        — modified, then reverted back to saved-modified
    constexpr int kHistRevertOrigin   = 21;
    constexpr int kHistSaved          = 22;
    constexpr int kHistModified       = 23;
    constexpr int kHistRevertModified = 24;

    auto defineHistMarker = [this](int id, const QColor &c) {
        markerDefine(QsciScintilla::FullRectangle, id);
        setMarkerBackgroundColor(c, id);
        setMarkerForegroundColor(c, id);
    };
    defineHistMarker(kHistSaved,          QColor("#4CAF50")); // green
    defineHistMarker(kHistModified,       QColor("#FF9800")); // orange
    defineHistMarker(kHistRevertOrigin,   QColor("#9E9E9E")); // gray
    defineHistMarker(kHistRevertModified, QColor("#FFC107")); // amber

    // NOTE: Scintilla's SCI_SETCHANGEHISTORY (msg 2780) is silently dropped
    // by the QScintilla 2.14.1 build that ships on Ubuntu 24.04 — the
    // bundled Scintilla was compiled without the feature. We implement the
    // same UX manually via SCN_MODIFIED / SCN_SAVEPOINT* signals connected
    // in the constructor. See onScintillaModified() / onSavePointReached().

    // Constrain margin 3 to render ONLY change-history markers (21..24),
    // not bookmark (0) or any other future markers added in other margins.
    const long histMask = (1L << kHistRevertOrigin) |
                          (1L << kHistSaved) |
                          (1L << kHistModified) |
                          (1L << kHistRevertModified);
    SendScintilla(SCI_SETMARGINMASKN, 3, histMask);
    // Bookmark margin (margin 1) should ONLY show marker 0 (the red dot).
    SendScintilla(SCI_SETMARGINMASKN, 1, (long)(1L << 0));

    // Setup indicator 9 for double-click word highlight — NEON orange
    // (#FF5500) with high alpha so matches pop. Pure-saturation orange
    // reads as a true highlight, not a wash.
    //
    // Scintilla's SCI_INDICSETFORE expects a Win32 COLORREF (0x00BBGGRR),
    // NOT Qt's RGB packing. Always BGR-pack.
    SendScintilla(SCI_INDICSETSTYLE, 9, INDIC_ROUNDBOX);
    {
        QColor hi("#FF5500");
        long bgr = (long(hi.blue()) << 16) | (long(hi.green()) << 8) | long(hi.red());
        SendScintilla(SCI_INDICSETFORE, 9, bgr);
    }
    SendScintilla(SCI_INDICSETALPHA, 9, 160);
    SendScintilla(SCI_INDICSETOUTLINEALPHA, 9, 255);
}

// QScintilla collects completion words with a byte-based word-character
// set (ASCII letters, digits, '_'), set per lexer and not changeable from
// outside, so a Hindi, CJK or accented word never got a completion list:
// every byte of it reads as a separator. When the word before the caret
// holds a non-ASCII character, the list is built here from the document's
// words (letters, digits, combining marks, joiners) and shown with
// SCI_AUTOCSHOW; Scintilla then filters it as the user keeps typing. ASCII
// prefixes are left to QScintilla, so English completion is unchanged.
namespace {
// A completion word character: letters, digits, marks, '_' and the joiners.
bool isCompletionWordCp(uint cp) {
    if (cp < 0x80) {
        return (cp >= '0' && cp <= '9') || (cp >= 'a' && cp <= 'z') || (cp >= 'A' && cp <= 'Z') ||
               cp == '_';
    }
    return QChar::isLetterOrNumber(cp) || QChar::isMark(cp) || cp == 0x200C || cp == 0x200D;
}

// The code point starting at byte i (well-formed UTF-8 assumed; a stray
// byte decodes as itself and is never a word character), and its length.
uint decodeUtf8At(const char *d, long n, long i, int *len) {
    const uchar b = uchar(d[i]);
    int need = b >= 0xF0 ? 3 : b >= 0xE0 ? 2 : b >= 0xC0 ? 1 : 0;
    if (b < 0x80 || need == 0 || i + need >= n) {
        *len = 1;
        return b < 0x80 ? b : 0xFFFD;
    }
    uint cp = b & (0x3F >> need);
    for (int k = 1; k <= need; ++k) {
        const uchar c = uchar(d[i + k]);
        if ((c & 0xC0) != 0x80) { *len = 1; return 0xFFFD; }
        cp = (cp << 6) | (c & 0x3F);
    }
    *len = need + 1;
    return cp;
}
}  // namespace

// QScintilla collects completion words with a byte-based word-character
// set (ASCII letters, digits, '_'), set per lexer and not changeable from
// outside, so a Hindi, CJK or accented word never got a completion list:
// every byte of it reads as a separator. When the word before the caret
// holds a non-ASCII character, the list is built here from the document's
// words (letters, digits, combining marks, joiners) and shown with
// SCI_AUTOCSHOW; Scintilla then filters it as the user keeps typing. ASCII
// prefixes are left to QScintilla, so English completion is unchanged.
//
// It runs on every typed character, so it does no work unless that
// character ends a word holding non-ASCII text: it reads at most 256 bytes
// before the caret (64 for a short word). The document's words are counted
// once, the first time a list is needed, and then kept up to date edit by
// edit: each change reads only the words it touches (see
// trackCompletionWords), so a key costs the same in a 10 MB document as in
// a small one.
bool Editor::showUnicodeWordCompletion(bool fromTyping, int typedKeys) {
    settleChange();
    if (autoCompletionSource() == QsciScintilla::AcsNone && fromTyping) return false;
    if (SendScintilla(SCI_GETSELECTIONEMPTY) == 0) return false;
    const long caret = SendScintilla(SCI_GETCURRENTPOS);
    if (caret <= 0) return false;
    // The word before the caret, from a bounded window of bytes: 64, then
    // 256 when the word reaches the start of the first window.
    QByteArray window;
    long from = 0, start = 0, wn = 0;
    bool nonAscii = false;
    for (long size : {64L, 256L}) {
        from = qMax(0L, caret - size);
        window = completionBytes(from, caret);
        const char *w = window.constData();
        long skip = 0;
        // Start on a character boundary.
        while (from + skip < caret && (uchar(w[skip]) & 0xC0) == 0x80) ++skip;
        window.remove(0, int(skip));
        from += skip;
        w = window.constData();
        wn = caret - from;
        // Code point starts in the window, walked back from the caret.
        start = wn;
        nonAscii = false;
        while (start > 0) {
            long k = start - 1;
            while (k > 0 && (uchar(w[k]) & 0xC0) == 0x80) --k;
            int len = 0;
            const uint cp = decodeUtf8At(w, wn, k, &len);
            if (k + len != start || !isCompletionWordCp(cp)) break;
            if (cp >= 0x80) nonAscii = true;
            start = k;
        }
        if (start > 0 || from == 0) break;
    }
    if (start == wn || !nonAscii) return false;
    if (start == 0 && from > 0) return false;  // a word longer than the window
    const QString prefix = QString::fromUtf8(window.constData() + start, int(wn - start));
    if (fromTyping && qMax(int(prefix.size()), typedKeys) < qMax(1, autoCompletionThreshold()))
        return false;

    const long docLen = SendScintilla(SCI_GETLENGTH);
    if (docLen > 16L * 1024 * 1024) return false;
    if (!m_unicodeWordsBuilt && !buildCompletionWords()) return false;

    // A list already open (QScintilla's, from the ASCII start of "café", or
    // ours from the previous keystroke) is rebuilt for the longer prefix.
    if (SendScintilla(SCI_AUTOCACTIVE)) SendScintilla(SCI_AUTOCCANCEL);
    // Hindi: a short ranked list in its own order; anything else: the
    // document's words, sorted.
    const bool hindi = HindiWords::isDevanagari(prefix) && HindiWords::wanted();
    const bool caseSensitive = autoCompletionCaseSensitivity();
    QStringList words;
    if (hindi) {
        words = hindiSuggestions(prefix);
    } else {
        // Case-sensitive: the words with this prefix sit together in the map.
        auto it = caseSensitive ? m_unicodeWords.lowerBound(prefix) : m_unicodeWords.cbegin();
        for (; it != m_unicodeWords.cend() && words.size() < 500; ++it) {
            const QString &word = it.key();
            if (word.size() > prefix.size() &&
                word.startsWith(prefix, caseSensitive ? Qt::CaseSensitive : Qt::CaseInsensitive))
                words << word;
            else if (caseSensitive && !word.startsWith(prefix))
                break;
        }
    }
    if (words.isEmpty()) return false;
    if (!completionAnchorOnScreen(SendScintilla(SCI_GETCURRENTPOS) - long(prefix.toUtf8().size())))
        return false;
    const long oldSep = SendScintilla(SCI_AUTOCGETSEPARATOR);
    const long oldOrder = SendScintilla(SCI_AUTOCGETORDER);
    const long oldSingle = SendScintilla(SCI_AUTOCGETCHOOSESINGLE);
    SendScintilla(SCI_AUTOCSETSEPARATOR, long(' '));
    SendScintilla(SCI_AUTOCSETORDER, hindi ? 2L /* SC_ORDER_CUSTOM */ : 1L /* SC_ORDER_PERFORMSORT */);
    // While typing, never insert a lone match by itself.
    SendScintilla(SCI_AUTOCSETCHOOSESINGLE, fromTyping ? 0L : oldSingle);
    const QByteArray list = words.join(QLatin1Char(' ')).toUtf8();
    SendScintilla(SCI_AUTOCSHOW, uintptr_t(prefix.toUtf8().size()), list.constData());
    SendScintilla(SCI_AUTOCSETSEPARATOR, oldSep);
    SendScintilla(SCI_AUTOCSETORDER, oldOrder);
    SendScintilla(SCI_AUTOCSETCHOOSESINGLE, oldSingle);
    // Scintilla selects the first match in text order (again right after
    // this handler, for a typed character), not the first row of a custom
    // order: select the best suggestion once it is done. VCHOME moves only the
    // list while one is open.
    const quint64 shownAt = ++m_completionShown;
    if (hindi)
        QTimer::singleShot(0, this, [this, shownAt]() {
            if (shownAt == m_completionShown && SendScintilla(SCI_AUTOCACTIVE)) SendScintilla(SCI_VCHOME);
        });
    m_lastCompletion = words;
    m_suggestEnterIsNewline = typedKeys > 0;
    return SendScintilla(SCI_AUTOCACTIVE) != 0;
}

// At most 10 Hindi words longer than `prefix` that start with it: this
// document's words (most used first), then the other open documents' whose
// words are counted (countOtherDocumentsSoon), then the bundled list by
// frequency. The list is read on the first call.
QStringList Editor::hindiSuggestions(const QString &prefix) {
    constexpr int kMax = 10;
    QStringList out;
    QSet<QString> seen;
    auto take = [&](const QMap<QString, int> &words) {
        QVector<QPair<int, QString>> hits;
        for (auto it = words.lowerBound(prefix); it != words.cend() && it.key().startsWith(prefix); ++it)
            if (it.key().size() > prefix.size()) hits.append({it.value(), it.key()});
        std::stable_sort(hits.begin(), hits.end(),
                         [](const QPair<int, QString> &a, const QPair<int, QString> &b) { return a.first > b.first; });
        for (const auto &h : qAsConst(hits)) {
            if (out.size() >= kMax) return;
            if (!seen.contains(h.second)) { seen.insert(h.second); out << h.second; }
        }
    };
    take(m_unicodeWords);
    // Only the other documents whose words are counted already: counting one
    // (up to 16 MB) never runs on a keystroke, but soon after it.
    bool uncounted = false;
    for (Editor *other : liveEditors()) {
        if (other == this) continue;
        if (!other->m_unicodeWordsBuilt) uncounted = true;
        else if (out.size() < kMax) take(other->m_unicodeWords);
    }
    if (uncounted) countOtherDocumentsSoon();
    for (const QString &w : HindiWords::complete(prefix, 2 * kMax)) {
        if (out.size() >= kMax) break;
        if (!seen.contains(w)) { seen.insert(w); out << w; }
    }
    return out;
}

// One worker, so the other documents are counted one after another on a
// spare core and never compete with each other (or the GUI thread) for it.
// Owned by the application: its destructor waits for a count under way
// (16 MB at most), so no worker outlives the objects it uses.
static QThreadPool *wordCountPool() {
    static QPointer<QThreadPool> pool;
    if (!pool && qApp) {
        pool = new QThreadPool(qApp);
        pool->setMaxThreadCount(1);
    }
    return pool;
}

// The count running on the worker (its watcher; null when none is).
static QPointer<QObject> &backgroundCount() {
    static QPointer<QObject> watcher;
    return watcher;
}

static bool s_countOthersPending = false;  // countOtherDocumentsSoon() queued

bool Editor::wordCountIdle() { return !s_countOthersPending && !backgroundCount(); }

// Counts the words of the open documents that have none counted, for Hindi
// suggestions, away from the keystroke that asked and off the GUI thread:
// one document at a time on a worker (countWordsInBackground), a document
// of at most 16 MB, and while the documents with counted words hold at most
// 32 MB of text together. A document whose words were dropped after a large
// edit is counted again the same way. Counting them here, one per pass of
// the event loop, stalled the typing once per document for as long as it
// took (5 MB of Hindi: about 100 ms).
void Editor::countOtherDocumentsSoon() {
    if (s_countOthersPending || !qApp) return;
    s_countOthersPending = true;
    QTimer::singleShot(0, qApp, []() {
        s_countOthersPending = false;
        if (backgroundCount()) return;  // it asks again when it is done
        // 64-bit sums: long is 32 bits on Windows and documents grow once counted.
        constexpr qint64 kPerDocument = 16LL * 1024 * 1024, kTotal = 32LL * 1024 * 1024;
        qint64 used = 0;
        for (Editor *e : liveEditors())
            if (e->m_unicodeWordsBuilt) used += qint64(e->SendScintilla(SCI_GETLENGTH));
        for (Editor *e : liveEditors()) {
            if (e->m_unicodeWordsBuilt) continue;
            const qint64 len = qint64(e->SendScintilla(SCI_GETLENGTH));
            if (len > kPerDocument || used + len > kTotal) continue;
            if (e->countWordsInBackground()) return;  // the next one when it is done
        }
    });
}

// Bytes [from, to) of the document, without moving Scintilla's gap.
QByteArray Editor::completionBytes(long from, long to) {
    QByteArray buf;
    if (to <= from) return buf;
    buf.resize(int(to - from) + 1);
    SendScintilla(SCI_GETTEXTRANGE, from, to, buf.data());
    buf.chop(1);
    m_completionStats.bytesRead += to - from;
    return buf;
}

// Where the run of word characters that ends at `pos` starts (`pos` when
// none does). Reads 32 bytes, more only for a longer word.
long Editor::completionWordStart(long pos) {
    for (long size = 32;; size *= 4) {
        const long from = qMax(0L, pos - size);
        const QByteArray b = completionBytes(from, pos);
        const char *d = b.constData();
        const long n = b.size();
        long lo = 0;
        while (lo < n && (uchar(d[lo]) & 0xC0) == 0x80) ++lo;
        long start = n;
        while (start > lo) {
            long k = start - 1;
            while (k > lo && (uchar(d[k]) & 0xC0) == 0x80) --k;
            int len = 0;
            const uint cp = decodeUtf8At(d, n, k, &len);
            if (k + len != start || !isCompletionWordCp(cp)) return from + start;
            start = k;
        }
        if (from == 0 || size >= 4096) return from + start;
    }
}

// Where the run of word characters that starts at `pos` ends.
long Editor::completionWordEnd(long pos) {
    const long docLen = SendScintilla(SCI_GETLENGTH);
    for (long size = 32;; size *= 4) {
        const long to = qMin(docLen, pos + size);
        const QByteArray b = completionBytes(pos, to);
        const char *d = b.constData();
        const long n = b.size();
        long e = 0;
        bool cut = false;
        while (e < n) {
            const uchar c = uchar(d[e]);
            const int need = c >= 0xF0 ? 3 : c >= 0xE0 ? 2 : c >= 0xC0 ? 1 : 0;
            if (e + need >= n && to < docLen) { cut = true; break; }
            int len = 0;
            if (!isCompletionWordCp(decodeUtf8At(d, n, e, &len))) return pos + e;
            e += len;
        }
        if ((!cut && to >= docLen) || size >= 4096) return pos + e;
    }
}

// Counts (delta +1) or uncounts (-1) every word holding a non-ASCII
// character in [from, to), a range that starts and ends at word edges.
void Editor::countCompletionWords(long from, long to, int delta) {
    const QByteArray b = completionBytes(from, to);
    const char *d = b.constData();
    const long n = b.size();
    long i = 0;
    while (i < n) {
        int len = 0;
        if (!isCompletionWordCp(decodeUtf8At(d, n, i, &len))) { i += len; continue; }
        const long a = i;
        bool nonAscii = false;
        while (i < n) {
            const uint cp = decodeUtf8At(d, n, i, &len);
            if (!isCompletionWordCp(cp)) break;
            if (cp >= 0x80) nonAscii = true;
            i += len;
        }
        if (!nonAscii) continue;
        const QString word = QString::fromUtf8(d + a, int(i - a));
        auto it = m_unicodeWords.find(word);
        if (delta > 0) {
            if (it == m_unicodeWords.end()) m_unicodeWords.insert(word, delta);
            else it.value() += delta;
        } else if (it != m_unicodeWords.end()) {
            it.value() += delta;
            if (it.value() <= 0) m_unicodeWords.erase(it);
        }
    }
}

// The words holding a non-ASCII character in `d` and how often each occurs.
// A function of the bytes alone, so the same count runs on the GUI thread
// (this document, the first time a list is needed) and on a worker (another
// open document's copy, see countWordsInBackground).
static QMap<QString, int> countNonAsciiWords(const char *d, long docLen) {
    QMap<QString, int> words;
    long i = 0;
    while (i < docLen) {
        // Skip to the next non-ASCII byte, eight bytes at a time.
        while (i + 8 <= docLen) {
            quint64 v;
            std::memcpy(&v, d + i, 8);
            if (v & 0x8080808080808080ULL) break;
            i += 8;
        }
        while (i < docLen && uchar(d[i]) < 0x80) ++i;
        if (i >= docLen) break;
        int len = 0;
        if (!isCompletionWordCp(decodeUtf8At(d, docLen, i, &len))) { i += len; continue; }
        // The whole word around it: back over word characters, then forward.
        long a = i;
        while (a > 0) {
            long k = a - 1;
            while (k > 0 && (uchar(d[k]) & 0xC0) == 0x80) --k;
            int l = 0;
            if (!isCompletionWordCp(decodeUtf8At(d, docLen, k, &l)) || k + l != a) break;
            a = k;
        }
        long b = i;
        while (b < docLen) {
            int l = 0;
            if (!isCompletionWordCp(decodeUtf8At(d, docLen, b, &l))) break;
            b += l;
        }
        words[QString::fromUtf8(d + a, int(b - a))] += 1;
        i = b;
    }
    return words;
}

// The document's non-ASCII words, counted from its bytes in place.
bool Editor::buildCompletionWords() {
    m_unicodeWords.clear();
    const long docLen = SendScintilla(SCI_GETLENGTH);
    const char *d = static_cast<const char *>(SendScintillaPtrResult(SCI_GETCHARACTERPOINTER));
    if (!d) return false;
    ++m_completionStats.rebuilds;
    m_completionStats.bytesRead += docLen;
    m_unicodeWords = countNonAsciiWords(d, docLen);
    m_unicodeWordsBuilt = true;
    return true;
}

// Counts this document's words on the worker, from a copy of its bytes (a
// memcpy on the GUI thread; the count itself, about 20 ms a megabyte of
// Hindi, is what may not run there). The words are taken only if the
// document is still the text that was copied and nothing counted them in
// the meantime, so they are exactly what buildCompletionWords() would count.
bool Editor::countWordsInBackground() {
    if (m_unicodeWordsBuilt || backgroundCount()) return false;
    QThreadPool *pool = wordCountPool();
    const long docLen = SendScintilla(SCI_GETLENGTH);
    const char *d = static_cast<const char *>(SendScintillaPtrResult(SCI_GETCHARACTERPOINTER));
    if (!pool || !d) return false;
    const QByteArray copy(d, int(docLen));
    const qint64 stamp = m_editStamp;
    const void *docPointer = SendScintillaPtrResult(SCI_GETDOCPOINTER);
    auto *watcher = new QFutureWatcher<QMap<QString, int>>(this);
    backgroundCount() = watcher;
    connect(watcher, &QFutureWatcherBase::finished, this,
            [this, watcher, stamp, docLen, docPointer]() {
                watcher->deleteLater();
                backgroundCount() = nullptr;
                // Counted here meanwhile, or edited: counted again when next asked.
                if (m_unicodeWordsBuilt || stamp != m_editStamp ||
                    docLen != SendScintilla(SCI_GETLENGTH) ||
                    docPointer != SendScintillaPtrResult(SCI_GETDOCPOINTER))
                    return;
                m_unicodeWords = watcher->result();
                m_unicodeWordsBuilt = true;
                ++m_completionStats.rebuilds;
                m_completionStats.bytesCountedOffThread += docLen;
                countOtherDocumentsSoon();  // the next document, if one is waiting
            });
    // QtCore only (no QtConcurrent): the light test targets that build
    // editor.cpp link Qt5::Widgets alone.
    struct CountTask : QRunnable {
        QByteArray bytes;
        QFutureInterface<QMap<QString, int>> result;
        void run() override {
            result.reportResult(countNonAsciiWords(bytes.constData(), long(bytes.size())));
            result.reportFinished();
        }
    };
    auto *task = new CountTask;
    task->bytes = copy;
    task->result.reportStarted();
    watcher->setFuture(task->result.future());
    pool->start(task);
    return true;
}

// Keeps the counted words in step with an edit: before it, the words it
// touches are uncounted; after it, the same stretch (now longer or
// shorter) is counted again. A large edit (loading, Replace All, a big
// paste or undo) drops the words instead; they are counted again when a
// list is next needed. Nothing is done until a list has been needed once.
void Editor::trackCompletionWords(int pos, int type, int length) {
    if (!m_unicodeWordsBuilt) return;
    constexpr int kInsert = 0x1, kDelete = 0x2, kBeforeInsert = 0x400, kBeforeDelete = 0x800;
    auto drop = [this] {
        m_unicodeWords.clear();
        m_unicodeWordsBuilt = false;
        m_wordEditFrom = m_wordEditTo = -1;
    };
    if (type & (kBeforeInsert | kBeforeDelete)) {
        if (length > 64 * 1024 || m_wordEditFrom >= 0) return drop();
        const long end = (type & kBeforeDelete) ? long(pos) + length : long(pos);
        m_wordEditFrom = completionWordStart(pos);
        m_wordEditTo = completionWordEnd(end);
        countCompletionWords(m_wordEditFrom, m_wordEditTo, -1);
    } else if (type & (kInsert | kDelete)) {
        if (m_wordEditFrom < 0) return drop();
        const long to = (type & kInsert) ? m_wordEditTo + length : m_wordEditTo - length;
        countCompletionWords(m_wordEditFrom, to, +1);
        m_wordEditFrom = m_wordEditTo = -1;
    }
}

// QScintilla 2.14.1 crashes (null QScreen) opening a list whose word start is on no screen.
bool Editor::completionAnchorOnScreen(long anchor) {
    const long caret = SendScintilla(SCI_GETCURRENTPOS);
    const long lineStart =
        SendScintilla(SCI_POSITIONFROMLINE, SendScintilla(SCI_LINEFROMPOSITION, caret));
    const long from = qMax(lineStart, caret - 4096);
    QByteArray before = bytes(int(from), int(caret));
    before.truncate(int(caret - from));
    const int blank = qMax(before.lastIndexOf(' '), before.lastIndexOf('\t'));
    if (blank < 0 && from > lineStart) return false;  // no blank in 4 KB: unknown start
    const long run = from + blank + 1;
    const long word = SendScintilla(SCI_WORDSTARTPOSITION, caret, 1L);
    for (const long pos : {caret, word, run, anchor}) {
        if (pos < 0) continue;
        const QPoint at(int(SendScintilla(SCI_POINTXFROMPOSITION, 0UL, pos)),
                        int(SendScintilla(SCI_POINTYFROMPOSITION, 0UL, pos)));
        if (!QGuiApplication::screenAt(viewport()->mapToGlobal(at))) return false;
    }
    return true;
}

// QScintilla's own word lists read the whole document each time: not above
// kAutoCompleteMaxBytes (the non-ASCII list keeps its counted words).
void Editor::autoCompleteFromDocument() {
    m_suggestEnterIsNewline = false;
    if (!completionAnchorOnScreen()) return;
    if (!showUnicodeWordCompletion(false) &&
        SendScintilla(SCI_GETLENGTH) <= NpLargeDoc::kAutoCompleteMaxBytes)
        QsciScintilla::autoCompleteFromDocument();
}

void Editor::autoCompleteFromAll() {
    m_suggestEnterIsNewline = false;
    if (!completionAnchorOnScreen()) return;
    if (!showUnicodeWordCompletion(false) &&
        SendScintilla(SCI_GETLENGTH) <= NpLargeDoc::kAutoCompleteMaxBytes)
        QsciScintilla::autoCompleteFromAll();
}

void Editor::autoCompleteFromAPIs() {
    if (completionAnchorOnScreen()) QsciScintilla::autoCompleteFromAPIs();
}

bool Editor::normalizeToNfc() {
    const bool sel = hasSelectedText();
    const QString before = sel ? selectedText() : text();
    const QString after = before.normalized(QString::NormalizationForm_C);
    if (after == before || isReadOnly()) return false;
    beginUndoAction();
    if (!sel) {
        // Keep the caret on the same line instead of jumping to the end.
        int line = 0, index = 0;
        getCursorPosition(&line, &index);
        selectAll();
        replaceSelectedText(after);
        setCursorPosition(qMin(line, lines() - 1), 0);
    } else {
        replaceSelectedText(after);
    }
    endUndoAction();
    return true;
}

static QByteArray rangeBytes(const Editor *e, int start, int end);

QString Editor::unicodeToggleMessage(const NpUnicodeHex::Result &r, bool selection) {
    using NpUnicodeHex::Error;
    switch (r.error) {
    case Error::None:
        return QString();
    case Error::Nothing:
        return selection ? tr("Select a hex code such as 1F525, or one character.")
                         : tr("Type a hex code such as 1F525 before the caret first.");
    case Error::Surrogate:
        return tr("%1 is a surrogate code point, not a character.").arg(NpUnicodeHex::label(r.codePoint));
    case Error::NonCharacter:
        return tr("%1 is a noncharacter and cannot be inserted.").arg(NpUnicodeHex::label(r.codePoint));
    case Error::Null:
        return tr("U+0000 (NUL) cannot be inserted.");
    case Error::Control:
        return tr("%1 is a control character and is not inserted this way.")
            .arg(NpUnicodeHex::label(r.codePoint));
    case Error::OutOfRange:
        return tr("Unicode ends at U+10FFFF.");
    case Error::Unassigned:
        return tr("%1 is not an assigned character.").arg(NpUnicodeHex::label(r.codePoint));
    }
    return QString();
}

QString Editor::toggleUnicodeAtCaret(NpUnicodeHex::Known known) {
    using namespace NpUnicodeHex;
    if (isReadOnly()) return tr("The document is read-only.");
    // Every selection and caret on its own, left to right, one undo step.
    struct Piece {
        int index;
        long start, end, from = 0, to = 0;
        Result r;
    };
    const int n = int(SendScintilla(SCI_GETSELECTIONS));
    const int mainSel = int(SendScintilla(SCI_GETMAINSELECTION));
    QVector<Piece> pieces;
    for (int i = 0; i < n; ++i)
        pieces.append({i, long(SendScintilla(SCI_GETSELECTIONNSTART, i)),
                       long(SendScintilla(SCI_GETSELECTIONNEND, i))});
    std::sort(pieces.begin(), pieces.end(),
              [](const Piece &a, const Piece &b) { return a.start < b.start; });
    const bool remembered = n == 1 && m_altXStamp == m_editStamp && !m_altXChar.isEmpty();
    long prevEnd = 0;
    for (Piece &p : pieces) {
        if (p.start != p.end) {
            const QString text = QString::fromUtf8(rangeBytes(this, int(p.start), int(p.end)));
            // The character the last Alt+X made, still selected: back to its code.
            const bool back = remembered && m_altXSelStart == p.start && m_altXPos == p.end &&
                              text == m_altXChar;
            p.r = back ? charToHex(text) : convertSelection(text, known);
            p.from = p.start;
            p.to = p.end;
        } else {
            const long caret = p.start;
            const long lineStart = SendScintilla(SCI_POSITIONFROMLINE,
                                                 SendScintilla(SCI_LINEFROMPOSITION, caret));
            // Enough for "U+10FFFF" or one character, without reading a giant
            // line, and never into the previous selection.
            long start = qMax(qMax(lineStart, caret - 32), prevEnd);
            while (start < caret && (uchar(SendScintilla(SCI_GETCHARAT, start)) & 0xC0) == 0x80)
                ++start;
            const QString before = QString::fromUtf8(rangeBytes(this, int(start), int(caret)));
            const bool again = remembered && m_altXSelStart < 0 && m_altXPos == caret &&
                               before.endsWith(m_altXChar);
            p.r = toggle(before, again, known);
            p.to = caret;
            p.from = caret - before.right(p.r.remove).toUtf8().size();
        }
        prevEnd = p.end;
    }
    const Piece *failed = nullptr;
    int done = 0;
    for (const Piece &p : pieces) {
        if (p.r.error == Error::None) ++done;
        else if (!failed || p.index == mainSel) failed = &p;
    }
    if (done == 0) return unicodeToggleMessage(failed->r, failed->start != failed->end);
    beginUndoAction();
    for (int k = pieces.size() - 1; k >= 0; --k) {
        const Piece &p = pieces.at(k);
        if (p.r.error != Error::None) continue;
        const QByteArray bytes = p.r.insert.toUtf8();
        SendScintilla(SCI_SETTARGETRANGE, p.from, p.to);
        SendScintilla(SCI_REPLACETARGET, bytes.size(), bytes.constData());
    }
    endUndoAction();
    long delta = 0;
    int newMain = 0;
    for (int k = 0; k < pieces.size(); ++k) {
        const Piece &p = pieces.at(k);
        long anchor = p.start + delta, caret = p.end + delta;
        if (p.r.error == Error::None) {
            const long size = p.r.insert.toUtf8().size();
            const long from = p.from + delta;
            caret = from + size;
            anchor = p.start != p.end ? from : caret;
            delta += size - (p.to - p.from);
        }
        if (k == 0) SendScintilla(SCI_SETSELECTION, caret, anchor);
        else SendScintilla(SCI_ADDSELECTION, caret, anchor);
        if (p.index == mainSel) newMain = k;
    }
    SendScintilla(SCI_SETMAINSELECTION, newMain);
    // A character just made from hex turns back into its code on the next press.
    m_altXChar.clear();
    if (n == 1 && done == 1) {
        const Piece &p = pieces.first();
        const QString made = p.r.insert;
        if (made.toUcs4().size() == 1 && !made.startsWith(QLatin1String("U+"))) {
            m_altXChar = made;
            m_altXStamp = m_editStamp;
            m_altXPos = p.from + made.toUtf8().size();
            m_altXSelStart = p.start != p.end ? p.from : -1;
        }
    }
    return failed ? unicodeToggleMessage(failed->r, failed->start != failed->end) : QString();
}

// Split text into single code points (surrogate pairs stay together).
static QStringList codePoints(const QString &text) {
    QStringList out;
    for (int i = 0; i < text.size(); ++i) {
        const int len = (text.at(i).isHighSurrogate() && i + 1 < text.size()
                         && text.at(i + 1).isLowSurrogate()) ? 2 : 1;
        out << text.mid(i, len);
        i += len - 1;
    }
    return out;
}

using NpScintillaKeys::needsCommitPath;  // scintilla_keys.h says why

// Document bytes [start, end). QsciScintilla::bytes() appends a NUL.
static QByteArray rangeBytes(const Editor *e, int start, int end) {
    QByteArray b = e->bytes(start, end);
    b.truncate(qMax(0, end - start));
    return b;
}

// Left / Right (with or without Shift), forward Delete and Backspace over
// user-perceived characters. Scintilla steps one code point, so the caret
// stopped inside क्ष (after the virama), inside a flag (between its two
// regional indicators) or inside 👨‍👩‍👧, and Delete removed only part of one.
// Here a step covers a whole grapheme cluster (grapheme.h). Backspace keeps
// deleting one code point for Indic text (so a vowel sign can be retyped),
// but removes a whole emoji cluster, which has no meaningful pieces.
// Only single, non-rectangular selections are handled; ASCII never gets here
// past the first byte check, so its behaviour is Scintilla's own.
bool Editor::handleClusterKey(QKeyEvent *event) {
    const int key = event->key();
    if (key != Qt::Key_Left && key != Qt::Key_Right && key != Qt::Key_Delete &&
        key != Qt::Key_Backspace)
        return false;
    const Qt::KeyboardModifiers mods = event->modifiers() &
        (Qt::ShiftModifier | Qt::ControlModifier | Qt::AltModifier | Qt::MetaModifier);
    const bool shift = mods == Qt::ShiftModifier;
    if (mods != Qt::NoModifier && !shift) return false;
    const bool edit = key == Qt::Key_Delete || key == Qt::Key_Backspace;
    if (edit && (shift || isReadOnly())) return false;
    if (SendScintilla(SCI_GETSELECTIONS) != 1 || SendScintilla(SCI_SELECTIONISRECTANGLE))
        return false;
    const long caret = SendScintilla(SCI_GETCURRENTPOS);
    const long anchor = SendScintilla(SCI_GETANCHOR);
    if (caret != anchor && !shift) return false;  // collapse / delete selection: Scintilla's
    const bool forward = key == Qt::Key_Right || key == Qt::Key_Delete;
    auto byteAt = [this](long p) { return uchar(SendScintilla(SCI_GETCHARAT, p)); };
    const long docLen = SendScintilla(SCI_GETLENGTH);
    if (forward) {
        if (caret >= docLen) return false;
        if (byteAt(caret) < 0x80 && (caret + 1 >= docLen || byteAt(caret + 1) < 0x80)) return false;
    } else {
        if (caret <= 0 || byteAt(caret - 1) < 0x80) return false;
    }
    const long line = SendScintilla(SCI_LINEFROMPOSITION, caret);
    const long lineStart = SendScintilla(SCI_POSITIONFROMLINE, line);
    const long lineEnd = SendScintilla(SCI_GETLINEENDPOSITION, line);
    if ((forward && caret >= lineEnd) || (!forward && caret <= lineStart)) return false;
    if (lineEnd - lineStart > (1L << 20)) return false;  // one giant line: keep it cheap
    const QByteArray lb = rangeBytes(this, int(lineStart), int(lineEnd));
    const QString ls = QString::fromUtf8(lb.constData(), lb.size());
    const int idx = QString::fromUtf8(lb.constData(), int(caret - lineStart)).size();
    if (idx > ls.size()) return false;
    const int target = forward ? Grapheme::nextBoundary(ls, idx)
                               : Grapheme::previousBoundary(ls, idx);
    int oneCodePoint = idx;
    if (forward) oneCodePoint += (idx + 1 < ls.size() && ls.at(idx).isHighSurrogate()) ? 2 : 1;
    else oneCodePoint -= (idx >= 2 && ls.at(idx - 1).isLowSurrogate()) ? 2 : 1;
    if (target == oneCodePoint) return false;  // a one-code-point character: Scintilla's step
    const long targetByte = lineStart + ls.left(target).toUtf8().size();
    switch (key) {
    case Qt::Key_Right:
    case Qt::Key_Left:
        SendScintilla(SCI_SETSEL, shift ? anchor : targetByte, targetByte);
        SendScintilla(SCI_CHOOSECARETX);
        return true;
    case Qt::Key_Delete:
        beginUndoAction();
        SendScintilla(SCI_DELETERANGE, caret, targetByte - caret);
        endUndoAction();
        return true;
    default:  // Backspace
        if (!Grapheme::isEmojiCluster(ls, target, idx)) return false;
        beginUndoAction();
        SendScintilla(SCI_DELETERANGE, targetByte, caret - targetByte);
        endUndoAction();
        return true;
    }
}

// Scintilla classes ZWNJ / ZWJ (format characters) as spaces, so Ctrl+Left /
// Right and double-click split क्‌षणिक (with ZWNJ) into two words. True when
// `pos` sits right after a joiner that has word characters on both sides.
// After Scintilla's double-click word selection: an emoji cluster under the
// click is selected whole (Scintilla classes pictographs as punctuation and
// ZWJ as a space, so it took a run of several emoji, or half a family), and
// a word is extended across ZWNJ / ZWJ joiners inside it.
void Editor::fixDoubleClickSelection(int clickPos) {
    m_dblClickSelStart = m_dblClickSelEnd = -1;
    if (clickPos < 0) return;
    const long line = SendScintilla(SCI_LINEFROMPOSITION, clickPos);
    const long lineStart = SendScintilla(SCI_POSITIONFROMLINE, line);
    const long lineEnd = SendScintilla(SCI_GETLINEENDPOSITION, line);
    if (lineEnd - lineStart > (1L << 20) || clickPos >= lineEnd) return;
    const QByteArray lb = rangeBytes(this, int(lineStart), int(lineEnd));
    bool ascii = true;
    for (char c : lb) ascii = ascii && uchar(c) < 0x80;
    if (ascii) return;
    const QString ls = QString::fromUtf8(lb.constData(), lb.size());
    const int idx = QString::fromUtf8(lb.constData(), int(clickPos - lineStart)).size();
    const int cs = Grapheme::clusterStartAtOrBefore(ls, idx);
    const int ce = Grapheme::clusterEnd(ls, cs);
    if (Grapheme::isEmojiCluster(ls, cs, ce)) {
        m_dblClickSelStart = lineStart + ls.left(cs).toUtf8().size();
        m_dblClickSelEnd = lineStart + ls.left(ce).toUtf8().size();
        SendScintilla(SCI_SETSEL, m_dblClickSelStart, m_dblClickSelEnd);
        return;
    }
    long a = SendScintilla(SCI_GETSELECTIONSTART), b = SendScintilla(SCI_GETSELECTIONEND);
    if (a == b) return;
    bool grew = false;
    for (int guard = 0; guard < 64 && joinerBridgeAt(a); ++guard) {
        a = SendScintilla(SCI_WORDSTARTPOSITION, a - 3, 1);
        grew = true;
    }
    for (int guard = 0; guard < 64 && joinerBridgeAt(b + 3); ++guard) {
        b = SendScintilla(SCI_WORDENDPOSITION, b + 3, 1);
        grew = true;
    }
    if (grew) {
        m_dblClickSelStart = a;
        m_dblClickSelEnd = b;
        SendScintilla(SCI_SETSEL, a, b);
    }
}

void Editor::mouseReleaseEvent(QMouseEvent *event) {
    QsciScintilla::mouseReleaseEvent(event);
    // Not after a double-click-and-drag (Scintilla extends that by words).
    if (m_dblClickSelStart >= 0 &&
        (event->pos() - m_dblClickPoint).manhattanLength() < QApplication::startDragDistance()) {
        SendScintilla(SCI_SETSEL, m_dblClickSelStart, m_dblClickSelEnd);
    }
    if (m_dblClickSelStart >= 0) {
        m_dblClickSelStart = m_dblClickSelEnd = -1;
    }
}

bool Editor::joinerBridgeAt(long pos) const {
    auto *self = const_cast<Editor *>(this);
    const long len = self->SendScintilla(SCI_GETLENGTH);
    if (pos < 4 || pos >= len) return false;
    const QByteArray j = rangeBytes(this, int(pos - 3), int(pos));
    static const QByteArray zwnj("\xE2\x80\x8C"), zwj("\xE2\x80\x8D");
    if (j != zwnj && j != zwj) return false;
    const long before = self->SendScintilla(SCI_POSITIONBEFORE, pos - 3);
    const QString prev = QString::fromUtf8(rangeBytes(this, int(before), int(pos - 3)));
    const long after = self->SendScintilla(SCI_POSITIONAFTER, pos);
    const QString next = QString::fromUtf8(rangeBytes(this, int(pos), int(after)));
    return prev.size() == 1 && next.size() == 1 && UnicodeText::isWordChar(prev.at(0)) &&
           !UnicodeText::isJoiner(prev.at(0)) && UnicodeText::isWordChar(next.at(0)) &&
           !UnicodeText::isJoiner(next.at(0));
}

namespace {
// Finishes a masked change when the event that made it returns.
struct SettleOnReturn {
    QPointer<Editor> e;  // a key may close the tab
    ~SettleOnReturn() {
        if (e) e->settleChange();
    }
};
}  // namespace

void Editor::keyPressEvent(QKeyEvent *event) {
    const SettleOnReturn settle{this};
    const Qt::KeyboardModifiers cmd = Qt::ControlModifier | Qt::AltModifier | Qt::MetaModifier;
    // Suggestions after a word picked from the typing popup with Enter: the
    // next Enter is still a new line (Tab or a click takes a suggestion, and
    // Enter does once the list was moved through with the arrows).
    // A list closed without a notice (SCI_AUTOCCANCEL) ends it too.
    if (m_suggestEnterIsNewline && !SendScintilla(SCI_AUTOCACTIVE)) m_suggestEnterIsNewline = false;
    if (m_suggestEnterIsNewline) {
        const int k = event->key();
        if ((k == Qt::Key_Return || k == Qt::Key_Enter) && !(event->modifiers() & cmd)) {
            SendScintilla(SCI_AUTOCCANCEL);
            m_suggestEnterIsNewline = false;
        } else if (k == Qt::Key_Up || k == Qt::Key_Down || k == Qt::Key_PageUp || k == Qt::Key_PageDown)
            m_suggestEnterIsNewline = false;
    }
    // Scintilla copies on its own for Ctrl+C; the long-line view must leave
    // its cuts out.
    if (!m_viewCuts.isEmpty() && event->matches(QKeySequence::Copy)) {
        copy();
        event->accept();
        return;
    }
    if (handleClusterKey(event)) {
        event->accept();
        return;
    }
    // Word steps (+Shift): step over a joiner inside a word (see
    // joinerBridgeAt) instead of stopping at it. QScintilla's macOS keys:
    // Option+Left is WordLeft and Option+Right WordRightEnd, which stops at
    // a word's END, so before a joiner; Cmd(Qt Ctrl)+Left/Right go to the
    // line's ends. Elsewhere Ctrl+Left/Right, which stop at a word's start.
    const int key = event->key();
#ifdef Q_OS_MACOS
    const Qt::KeyboardModifiers wordMod = Qt::AltModifier;
    const bool stopsBeforeJoiner = key == Qt::Key_Right;
#else
    const Qt::KeyboardModifiers wordMod = Qt::ControlModifier;
    const bool stopsBeforeJoiner = false;
#endif
    const Qt::KeyboardModifiers others =
        (Qt::ControlModifier | Qt::AltModifier | Qt::MetaModifier) & ~wordMod;
    if ((key == Qt::Key_Left || key == Qt::Key_Right) && (event->modifiers() & wordMod) &&
        !(event->modifiers() & others)) {
        long before = SendScintilla(SCI_GETCURRENTPOS);
        QsciScintilla::keyPressEvent(event);
        for (int guard = 0; guard < 64; ++guard) {
            const long now = SendScintilla(SCI_GETCURRENTPOS);
            if (now == before || !joinerBridgeAt(stopsBeforeJoiner ? now + 3 : now)) break;
            before = now;
            QsciScintilla::keyPressEvent(event);
        }
        return;
    }
    if (!(event->modifiers() & cmd) && needsCommitPath(event->text())) {
        // Read-only, QScintilla still aborted on it.
        if (!isReadOnly()) {
            QInputMethodEvent commit;
            commit.setCommitString(event->text());
            beginUndoAction();
            QsciScintilla::inputMethodEvent(&commit);
            endUndoAction();
        }
        event->accept();
        return;
    }
    QsciScintilla::keyPressEvent(event);
}

// What input methods (Hindi phonetic IMEs, emoji pickers, CJK) read back to
// edit text in place. QScintilla 2.14.1 answers with the WHOLE document
// plus a stray trailing U+0000, and with BYTE offsets where Qt expects
// UTF-16 positions: after "😀😀ab" it reported 10 instead of 6, so an IME
// that replaces the text before the caret took the wrong characters. Here
// the surrounding text is the caret's line (a window of it on a giant line),
// and every position is a UTF-16 index into that text.
QVariant Editor::inputMethodQuery(Qt::InputMethodQuery query) const {
    switch (query) {
    case Qt::ImSurroundingText:
    case Qt::ImCursorPosition:
    case Qt::ImAnchorPosition:
    case Qt::ImTextBeforeCursor:
    case Qt::ImTextAfterCursor:
    case Qt::ImCurrentSelection:
        break;
    default:
        return QsciScintilla::inputMethodQuery(query);
    }
    auto *self = const_cast<Editor *>(this);
    if (query == Qt::ImCurrentSelection) return selectedText();
    const long caret = self->SendScintilla(SCI_GETCURRENTPOS);
    const long anchor = self->SendScintilla(SCI_GETANCHOR);
    const long line = self->SendScintilla(SCI_LINEFROMPOSITION, caret);
    long start = self->SendScintilla(SCI_POSITIONFROMLINE, line);
    long end = self->SendScintilla(SCI_GETLINEENDPOSITION, line);
    constexpr long kWindow = 8192;  // bytes each side of the caret
    auto isContinuation = [self](long p) {
        return (uchar(self->SendScintilla(SCI_GETCHARAT, p)) & 0xC0) == 0x80;
    };
    if (caret - start > kWindow) {
        start = caret - kWindow;
        while (start < caret && isContinuation(start)) ++start;
    }
    if (end - caret > kWindow) {
        end = caret + kWindow;
        while (end > caret && isContinuation(end)) --end;
    }
    const QByteArray bytesAll = rangeBytes(this, int(start), int(end));
    auto index16 = [&](long pos) {
        pos = qBound(start, pos, end);
        return QString::fromUtf8(bytesAll.constData(), int(pos - start)).size();
    };
    switch (query) {
    case Qt::ImSurroundingText:
        return QString::fromUtf8(bytesAll);
    case Qt::ImCursorPosition:
        return index16(caret);
    case Qt::ImAnchorPosition:
        return index16(anchor);
    case Qt::ImTextBeforeCursor:
        return QString::fromUtf8(bytesAll.constData(), int(caret - start));
    default:  // Qt::ImTextAfterCursor
        return QString::fromUtf8(bytesAll.mid(int(caret - start)));
    }
}

void Editor::inputMethodEvent(QInputMethodEvent *event) {
    const SettleOnReturn settle{this};
    const QStringList cps = codePoints(event->commitString());
    // An IME may ask to replace text around the caret first (phonetic Hindi
    // input rewrites the previous syllable this way). Its offsets are UTF-16
    // positions relative to the caret, as inputMethodQuery() reports them;
    // QScintilla ignored them, so the old syllable stayed and the new one was
    // added after it.
    const bool replaces = event->replacementLength() > 0 || event->replacementStart() != 0;
    if ((cps.size() > 1 || replaces) && event->preeditString().isEmpty() && !isReadOnly()) {
        beginUndoAction();
        if (replaces) {
            const long caret = SendScintilla(SCI_GETCURRENTPOS);
            const long line = SendScintilla(SCI_LINEFROMPOSITION, caret);
            const long ls = SendScintilla(SCI_POSITIONFROMLINE, line);
            const long le = SendScintilla(SCI_GETLINEENDPOSITION, line);
            const QByteArray lb = rangeBytes(this, int(ls), int(le));
            const QString text = QString::fromUtf8(lb);
            const int idx = QString::fromUtf8(lb.constData(), int(caret - ls)).size();
            const int a = qBound(0, idx + event->replacementStart(), int(text.size()));
            const int b = qBound(a, a + event->replacementLength(), int(text.size()));
            SendScintilla(SCI_SETSEL, ls + text.left(a).toUtf8().size(),
                          ls + text.left(b).toUtf8().size());
            if (cps.isEmpty()) removeSelectedText();
        }
        for (const QString &cp : cps) {
            QInputMethodEvent one;
            one.setCommitString(cp);
            QsciScintilla::inputMethodEvent(&one);
        }
        endUndoAction();
        event->accept();
        return;
    }
    QsciScintilla::inputMethodEvent(event);
}

void Editor::mouseDoubleClickEvent(QMouseEvent *event) {
    QsciScintilla::mouseDoubleClickEvent(event);
    m_dblClickPoint = event->pos();
    if (event->button() == Qt::LeftButton && !(event->modifiers() & Qt::AltModifier) &&
        SendScintilla(SCI_GETSELECTIONS) == 1)
        fixDoubleClickSelection(int(SendScintilla(SCI_CHARPOSITIONFROMPOINTCLOSE,
                                                  event->pos().x(), event->pos().y())));
    // After default double-click selects the word, highlight all occurrences
    if (hasSelectedText()) {
        QString word = selectedText().trimmed();
        if (!word.isEmpty() && word.length() > 1) {
            highlightAllOccurrences(word);
        }
    }
}

// Occurrence-highlight perf caps (D8): skip huge docs, bound indicator fills.
// The old body did TWO full text() extractions plus a toUtf8 copy and an
// uncapped fill loop — a double-click on a word with 1M+ matches drove
// Scintilla's RunStyles insertion super-linear and hung the GUI thread.
static constexpr long kOccurrenceMaxDocBytes = 4 * 1024 * 1024;
static constexpr int  kOccurrenceMaxMatches  = 5000;

void Editor::highlightAllOccurrences(const QString &word) {
    SendScintilla(SCI_SETINDICATORCURRENT, 9);
    // SCI_GETLENGTH is the document byte length (setUtf8(true) makes it equal
    // the old text().toUtf8().size()) — clear range identical, no extraction.
    const long docBytes = (long)SendScintilla(SCI_GETLENGTH);
    SendScintilla(SCI_INDICATORCLEARRANGE, 0, docBytes);

    if (docBytes > kOccurrenceMaxDocBytes) return;

    const QString docText = text();  // single full-document extraction
    // Find all occurrences using Rust Aho-Corasick (fast)
    const auto positions = RustCore::findAll(docText, word, false, true, true);

    int filled = 0;
    for (const auto &match : positions) {
        SendScintilla(SCI_INDICATORFILLRANGE, (long)match.start, (long)match.length);
        if (++filled >= kOccurrenceMaxMatches) break;
    }
}

int Editor::recomputeWordCount() {
    if (!m_wordCountDirty) return m_wordCount;
    const long bytes = SendScintilla(QsciScintillaBase::SCI_GETLENGTH);
    if (bytes > kWordCountMaxBytes) {
        m_wordCount = -1;
        m_wordCountDirty = false;
        return m_wordCount;
    }
    // UTF-8 continuation bytes are never ASCII whitespace, so a raw byte
    // scan counts words identically to the old QRegularExpression \s+ split
    // (Qt5 \s is ASCII-only without UCP). SCI_GETCHARACTERPOINTER must go
    // through SendScintillaPtrResult — the long-returning overload truncates
    // the pointer on LLP64 Windows.
    const char *p = static_cast<const char *>(
        SendScintillaPtrResult(QsciScintillaBase::SCI_GETCHARACTERPOINTER));
    int words = 0;
    bool inWord = false;
    if (p) {
        for (long i = 0; i < bytes; ++i) {
            const unsigned char c = static_cast<unsigned char>(p[i]);
            const bool ws = (c == ' ' || (c >= '\t' && c <= '\r'));
            if (ws) inWord = false;
            else if (!inWord) { inWord = true; ++words; }
        }
    } else {
        const QString t = text();
        for (const QChar &qc : t) {
            if (qc.isSpace()) inWord = false;
            else if (!inWord) { inWord = true; ++words; }
        }
    }
    m_wordCount = words;
    m_wordCountDirty = false;
    return m_wordCount;
}

bool Editor::loadFile(const QString &path, QString *errorOut) {
    NpTypingFlush::before(this);
    // D5 — no modal may exec() before this editor's top-level window is
    // visible (pre-show session restore / CLI / remote opens would hang
    // invisibly behind it).
    const QWidget *top = window();
    const bool windowVisible = top && top->isVisible();
    // Soft memory-budget gate (Preferences → Editing → Large files). Opening a
    // file pulls it fully into RAM; warn once before committing to a load that
    // exceeds the user's configured budget (default 2 GB). This is NOT a hard
    // refusal — the user can proceed if their machine has the memory.
    const qint64 memLimitBytes =
        (qint64)Config::instance().fileMemoryLimitMb * 1024 * 1024;
    // Size and time before the read: a file that changes while it is read
    // no longer matches them (the edit journal's base, edit_journal.h).
    const QFileInfo onDisk(path);
    const qint64 onDiskSize = onDisk.size();
    const qint64 onDiskMtime = onDisk.lastModified().toMSecsSinceEpoch();
    if (memLimitBytes > 0 && onDiskSize > memLimitBytes) {
        const double fileGb  = onDiskSize / (1024.0 * 1024.0 * 1024.0);
        const double limitGb = Config::instance().fileMemoryLimitMb / 1024.0;
        if (!windowVisible) {
            // Non-interactive context: decline (the dialog's default button),
            // report via errorOut so the caller can surface a notice.
            const QString msg = tr("\"%1\" was not opened: %2 GB exceeds your %3 GB memory limit. "
                                   "Raise it in Preferences → Editing → Large files, then open the file again.")
                .arg(QFileInfo(path).fileName())
                .arg(fileGb, 0, 'f', 2)
                .arg(limitGb, 0, 'f', 1);
            if (errorOut) *errorOut = msg;
            return false;
        }
        const auto reply = QMessageBox::question(this, tr("Large file"),
            tr("\"%1\" is %2 GB, larger than your %3 GB memory limit.\n\n"
               "Notepatra can open it, but loading needs roughly that much free "
               "RAM and may be slow or fail on a low-memory system. You can raise "
               "the limit in Preferences → Editing → Large files.\n\n"
               "Open it anyway?")
                .arg(QFileInfo(path).fileName())
                .arg(fileGb, 0, 'f', 2)
                .arg(limitGb, 0, 'f', 1),
            QMessageBox::Open | QMessageBox::Cancel, QMessageBox::Cancel);
        if (reply != QMessageBox::Open)
            return false;
    }

    // Free memory, not only the budget: the peak of a load is a measured
    // multiple of the file size (large_doc.h). Asked only where a window is
    // up to ask in; a restore or a scripted open keeps the budget rule alone.
    if (windowVisible) {
        const qint64 need = NpLargeDoc::loadPeakBytes(onDiskSize);
        const qint64 avail = NpLargeDoc::availableMemoryBytes();
        if (avail >= 0 && need > avail && need > 64 * NpLargeDoc::kMiB) {
            const QLocale loc;
            const auto reply = QMessageBox::question(this, tr("Large file"),
                tr("Opening \"%1\" takes about %2 of memory, and %3 is free right now. "
                   "The system may slow down or close other programs.\n\nOpen it anyway?")
                    .arg(QFileInfo(path).fileName(), loc.formattedDataSize(need),
                         loc.formattedDataSize(avail)),
                QMessageBox::Open | QMessageBox::Cancel, QMessageBox::Cancel);
            if (reply != QMessageBox::Open) return false;
        }
    }

    // Rust core: memory-safe read and encoding detection. The text stays
    // UTF-8 bytes from the core's buffer to Scintilla's, one copy.
    RustCore::FileBytes file(path);

    if (file.status == 3 || file.status == 4) {
        // errorOut != nullptr: caller surfaces the failure (never a modal
        // here). nullptr keeps today's modal, but only when visible.
        if (errorOut)
            *errorOut = tr("\"%1\": %2").arg(QFileInfo(path).fileName(), file.errorMsg);
        else if (windowVisible)
            QMessageBox::warning(this, tr("Error"), file.errorMsg);
        return false;
    }

    // m_loadingFile (ScopedBulkLoad) keeps the load and its save point out
    // of the change history: no orange strip across the whole file.
    ScopedBulkLoad bulk(this);

    if (file.status == 1 || file.status == 2) {
        // Binary or too large: show what the core says, read-only.
        const QByteArray note = file.data() ? QByteArray(file.data(), int(file.size()))
                                            : file.errorMsg.toUtf8();
        file.release();
        m_longestLine = 0;
        bulkLoad(note.constData(), note.size(), QStringLiteral("Plain Text"));
        setReadOnly(true);
        m_encoding = file.encoding;
        m_eolName = "N/A";
        m_filePath = path;
        JournalBase unknown;
        unknown.kind = JournalBase::Unknown;
        unknown.docLen = note.size();
        setJournalBase(unknown);
        setModified(false);
        return true;
    }

    m_filePath = path;
    m_encoding = file.encoding;

    switch (file.eolMode) {
        case 1: setEolMode(QsciScintilla::EolWindows); m_eolName = "Windows (CR LF)"; break;
        case 2: setEolMode(QsciScintilla::EolMac); m_eolName = "Macintosh (CR)"; break;
        default: setEolMode(QsciScintilla::EolUnix); m_eolName = "Unix (LF)"; break;
    }

    // The language comes from the path and the start of the text (a JSON
    // sniff reads the first 200 characters), so the lexer is set once,
    // before the text goes in, and styles only what is shown.
    const QString head = QString::fromUtf8(file.data(), int(qMin<qint64>(file.size(), 64 * 1024)));
    m_longestLine = qint64(file.maxLineLen);
    const qint64 docLen = file.size();
    if (m_longestLine > NpLargeDoc::kLongLineBytes)
        loadLongLineView(file.data(), file.size(), detectLanguageFromPath(path, head), false);
    else
        bulkLoad(file.data(), file.size(), detectLanguageFromPath(path, head));
    file.release();
    // The file is the document's clean text: an edit journal starts from it.
    JournalBase base;
    base.kind = file.truncated ? JournalBase::Unknown : JournalBase::File;
    base.path = QFileInfo(path).absoluteFilePath();
    base.fileSize = onDiskSize;
    base.mtimeMs = onDiskMtime;
    base.docLen = docLen;
    setJournalBase(base);
    setModified(false);

    if (file.truncated) {
        setReadOnly(true);
    }

    return true;
}

void Editor::adoptFile(const QString &path, const QString &encoding, const QString &eolName,
                       const char *utf8, qint64 len) {
    ScopedBulkLoad bulk(this);
    m_filePath = path;
    if (!encoding.isEmpty()) m_encoding = encoding;
    if (!eolName.isEmpty()) setEolModeByName(eolName, false);
    const QString head = QString::fromUtf8(utf8, int(qMin<qint64>(len, 64 * 1024)));
    loadText(utf8, len, detectLanguageFromPath(path, head), true);
}

// Encode without a byte-order mark. Qt's UTF-16LE/BE codecs emit their own
// BOM from fromUnicode(), so the BOM saveFile writes itself came out twice
// (FF FE FF FE ...), and a "UTF-16 LE" (no BOM) file gained one on save.
static QByteArray encodeNoHeader(QTextCodec *codec, const QString &text) {
    QScopedPointer<QTextEncoder> enc(codec->makeEncoder(QTextCodec::IgnoreHeader));
    return enc->fromUnicode(text);
}

void Editor::setText(const QString &text) {
    NpTypingFlush::before(this);
    // A big text for a fresh buffer goes in through bulkLoad: no undo copy,
    // no notification copies, no wrap or styling pass over it (session
    // restore, MCP and REST new tabs land here). Like QsciScintilla::setText
    // the buffer then counts as changed, with nothing to undo. Text that
    // replaces a buffer's own (a merge resolution) keeps QsciScintilla::
    // setText, so its notifications (change history, accessibility) are as
    // before; the size limits follow it through SCN_MODIFIED. A long-line
    // view is always replaced through bulkLoad: it ends the view.
    constexpr int kBulkChars = 64 * 1024;
    const bool fresh = m_loadingFile || (SendScintilla(SCI_GETLENGTH) == 0 &&
                                         !SendScintilla(SCI_CANUNDO) && !SendScintilla(SCI_CANREDO));
    if ((text.size() >= kBulkChars && fresh) || !m_viewCuts.isEmpty()) {
        const QByteArray utf8 = text.toUtf8();
        bulkLoad(utf8.constData(), utf8.size(), QString(), true);
        return;
    }
    QsciScintilla::setText(text);
}

// Scintilla's room to type into, moved to the top of the document, where
// typing in a freshly opened one starts: its text gap (it is at the end after a load, and moving
// it is a pass over the whole text: 100 ms at 200 MB on the first key), and
// room in its line index (which it grows by copying all of it: 50 ms when a
// key adds a line). A byte in and out, or for a big text a sixth of its
// line count in line ends. Only inside beginBulk() (no notifications).
void Editor::roomAtStart() {
    QByteArray in(" ");
    if (SendScintilla(SCI_GETLENGTH) >= NpLargeDoc::kMiB)
        in = QByteArray(int(SendScintilla(SCI_GETLINECOUNT) / 6 + 16), '\n');
    SendScintilla(SCI_INSERTTEXT, uintptr_t(0), in.constData());
    SendScintilla(SCI_DELETERANGE, 0UL, long(in.size()));
}

void Editor::bulkLoad(const char *utf8, qint64 len, const QString &language, bool markModified) {
    const BulkState st = beginBulk(len, language);
    // Room to type into. Scintilla sizes its text and style buffers to the
    // text exactly, so one of the first keys in a big document copied both
    // into bigger ones (285 ms at 200 MB). A sixteenth more up front is less
    // than its own growth would add, without the copy.
    if (len >= NpLargeDoc::kMiB) SendScintilla(SCI_ALLOCATE, (unsigned long)(len + len / 16));
    if (len > 0) SendScintilla(SCI_APPENDTEXT, uintptr_t(len), utf8);
    // endBulk() does this when it marks the text modified.
    if (len >= NpLargeDoc::kMiB && !markModified) roomAtStart();
    endBulk(st, markModified);
    notifyJournalReplaced(utf8, len, markModified);
}

Editor::BulkState Editor::beginBulk(qint64 len, const QString &language) {
    NpTypingFlush::before(this);
    settleChange();
    ++m_bulkDepth;
    BulkState st;
    st.prevLoading = m_loadingFile;
    m_loadingFile = true;

    // No SCN_MODIFIED while the text goes in: QScintilla answers each one
    // with a QString of the inserted text (twice its size) for
    // accessibility plus a copy for the signal, which tripled the peak
    // memory of a load. The masks gate only notifications; Scintilla's own
    // bookkeeping (lines, selection, layout) still runs.
    st.prevUndo = SendScintilla(SCI_GETUNDOCOLLECTION) != 0;
    st.readOnly = SendScintilla(SCI_GETREADONLY) != 0;
    // New text ends a long-line view; the read-only state was the view's.
    if (!m_viewCuts.isEmpty()) {
        m_viewCuts.clear();
        if (m_viewMadeReadOnly) {
            // setReadOnly, not the bare message: it also turns input
            // methods back on.
            setReadOnly(false);
            st.readOnly = false;
        }
        m_viewMadeReadOnly = false;
        syncLongLineBanner();
    }
    if (st.readOnly) SendScintilla(SCI_SETREADONLY, 0UL);
    SendScintilla(SCI_SETMODEVENTMASK, 0UL);
    SendScintilla(SCI_SETUNDOCOLLECTION, 0UL);
    SendScintilla(SCI_CLEARALL);

    // Limits and the lexer are set on the empty document: setting a lexer
    // on loaded text styles all of it at once, and wrap would lay out every
    // line.
    const int cls = sizeClassFor(len);
    QString lang = language.isEmpty() ? m_language : language;
    if (cls == 2) lang = QStringLiteral("Plain Text");
    m_sizeClass = cls;
    if (lang != m_language || (cls == 2) != (lexer() == nullptr))
        applyLexer(lang);
    applySizeLimitsFor(len);
    return st;
}

void Editor::endBulk(const BulkState &st, bool markModified) {
    SendScintilla(SCI_EMPTYUNDOBUFFER);
    SendScintilla(SCI_SETUNDOCOLLECTION, st.prevUndo ? 1UL : 0UL);
    if (markModified && st.prevUndo) {
        // Leave the save point the way an undoable edit does (QScintilla's
        // modified flag follows SCN_SAVEPOINTLEFT), without an undo step
        // the user could take: one byte at the start (where typing begins,
        // so Scintilla's gap is left there), gone again, history cleared.
        roomAtStart();
        SendScintilla(SCI_EMPTYUNDOBUFFER);
    }
    --m_bulkDepth;
    applyChangeMask();
    if (st.readOnly) SendScintilla(SCI_SETREADONLY, 1UL);

    // The top of the document, as a fresh open should show it.
    SendScintilla(SCI_SETEMPTYSELECTION, 0UL);
    SendScintilla(SCI_SETFIRSTVISIBLELINE, 0UL);
    SendScintilla(SCI_SETXOFFSET, 0UL);

    // What the suppressed notifications would have done.
    ++m_editStamp;
    m_lastEdit.start();
    m_unicodeWords.clear();
    m_unicodeWordsBuilt = false;
    m_wordEditFrom = m_wordEditTo = -1;
    if (!st.prevLoading) {
        m_modifiedLines.clear();
        m_savedLines.clear();
        markerDeleteAll(22);
        markerDeleteAll(23);
        emit changeHistoryUpdated();
    }
    m_loadingFile = st.prevLoading;
    emit textChanged();
    emit linesChanged();
}

// Where a long line may be cut for the view: after a separator outside a
// string, so the added line break is only whitespace to JSON, CSV-like and
// minified code; or, when a stretch has none (a huge string, base64), at
// four pieces' length, never inside a UTF-8 sequence.
void Editor::loadLongLineView(const char *utf8, qint64 len, const QString &language,
                              bool markModified) {
    const BulkState st = beginBulk(len, language);
    const qint64 piece = NpLargeDoc::kLongLinePieceBytes;
    QVector<qint64> cuts;
    QByteArray stage;  // appended to Scintilla a megabyte at a time
    stage.reserve(int(NpLargeDoc::kMiB + 8));
    qint64 sent = 0;  // bytes already in Scintilla
    qint64 copied = 0;  // source bytes already staged
    auto flush = [&]() {
        if (stage.isEmpty()) return;
        SendScintilla(SCI_APPENDTEXT, uintptr_t(stage.size()), stage.constData());
        sent += stage.size();
        stage.clear();
    };
    auto stageTo = [&](qint64 end) {
        while (copied < end) {
            const qint64 n = qMin<qint64>(end - copied, NpLargeDoc::kMiB);
            stage.append(utf8 + copied, int(n));
            copied += n;
            if (stage.size() >= NpLargeDoc::kMiB) flush();
        }
    };
    qint64 i = 0;
    while (i < len) {
        const void *nl = std::memchr(utf8 + i, '\n', size_t(len - i));
        const qint64 lineEnd = nl ? static_cast<const char *>(nl) - utf8 : len;
        if (lineEnd - i <= piece) {  // short line: as it is
            i = lineEnd + 1;
            continue;
        }
        qint64 run = 0;
        bool inString = false, escaped = false;
        for (qint64 j = i; j < lineEnd; ++j) {
            const char c = utf8[j];
            if (c == '\r') {  // a CR line end inside the LF-delimited stretch
                run = 0;
                inString = escaped = false;
                continue;
            }
            ++run;
            if (escaped) escaped = false;
            else if (c == '\\') escaped = inString;
            else if (c == '"') inString = !inString;
            if (run < piece) continue;
            const char next = j + 1 < lineEnd ? utf8[j + 1] : '\n';
            if (next == '\r' || next == '\n') continue;
            const bool soft = !inString && (c == ',' || c == ';' || c == '{' || c == '[' ||
                                            c == '}' || c == ']' || c == ' ' || c == '\t' ||
                                            c == '>');
            const bool hard = run >= 4 * piece && (uchar(next) & 0xC0) != 0x80;
            if (!soft && !hard) continue;
            stageTo(j + 1);
            cuts.append(sent + stage.size());
            stage.append('\n');
            if (stage.size() >= NpLargeDoc::kMiB) flush();
            run = 0;
        }
        i = lineEnd + 1;
    }
    stageTo(len);
    flush();
    endBulk(st, markModified);
    m_viewCuts = cuts;
    if (!m_viewCuts.isEmpty()) {
        m_viewMadeReadOnly = !isReadOnly();
        setReadOnly(true);
    }
    syncLongLineBanner();
    notifyJournalReplaced(utf8, len, markModified);  // the text without the cuts
}

QByteArray Editor::documentBytes(qint64 from, qint64 to) const {
    const qint64 docLen = qint64(SendScintilla(SCI_GETLENGTH));
    if (to < 0 || to > docLen) to = docLen;
    from = qBound<qint64>(0, from, to);
    // One copy around Scintilla's gap (SCI_GETTEXTRANGE does not move it)
    // into a buffer that is not cleared first; room for the NUL it adds.
    QByteArray b(int(to - from) + 1, Qt::Uninitialized);
    SendScintilla(SCI_GETTEXTRANGE, int(from), int(to), b.data());
    b.truncate(int(to - from));
    if (m_viewCuts.isEmpty()) return b;
    auto first = std::lower_bound(m_viewCuts.cbegin(), m_viewCuts.cend(), from);
    auto last = std::lower_bound(first, m_viewCuts.cend(), to);
    if (first == last) return b;
    QByteArray out;
    out.reserve(b.size());
    qint64 prev = 0;
    for (auto it = first; it != last; ++it) {
        out.append(b.constData() + prev, int(*it - from - prev));
        prev = *it - from + 1;
    }
    out.append(b.constData() + prev, int(b.size() - prev));
    return out;
}

QString Editor::fileText() const {
    if (m_viewCuts.isEmpty()) return text();
    return QString::fromUtf8(documentBytes());
}

QString Editor::selectedFileText() const {
    if (m_viewCuts.isEmpty() || SendScintilla(SCI_GETSELECTIONS) != 1) return selectedText();
    const qint64 from = qint64(SendScintilla(SCI_GETSELECTIONSTART));
    const qint64 to = qint64(SendScintilla(SCI_GETSELECTIONEND));
    return QString::fromUtf8(documentBytes(from, to));
}

// The i-th cut (0-based) sits before document offset m_viewCuts[i] - i.
qint64 Editor::viewPosFromDoc(qint64 docPos, bool end) const {
    if (m_viewCuts.isEmpty()) return docPos;
    // Cuts before `docPos` (before or at it for a span's start): binary
    // search on m_viewCuts[i] - i, which rises with i.
    int lo = 0, hi = m_viewCuts.size();
    while (lo < hi) {
        const int mid = (lo + hi) / 2;
        const qint64 at = m_viewCuts.at(mid) - mid;
        if (end ? at < docPos : at <= docPos) lo = mid + 1;
        else hi = mid;
    }
    return docPos + lo;
}

qint64 Editor::docPosFromView(qint64 viewPos) const {
    if (m_viewCuts.isEmpty()) return viewPos;
    const auto before = std::lower_bound(m_viewCuts.cbegin(), m_viewCuts.cend(), viewPos);
    return viewPos - qint64(before - m_viewCuts.cbegin());
}

void Editor::copy() {
    if (m_viewCuts.isEmpty() || SendScintilla(SCI_GETSELECTIONS) != 1) {
        QsciScintilla::copy();
        return;
    }
    const qint64 from = qint64(SendScintilla(SCI_GETSELECTIONSTART));
    const qint64 to = qint64(SendScintilla(SCI_GETSELECTIONEND));
    if (from == to) return;
    QApplication::clipboard()->setText(QString::fromUtf8(documentBytes(from, to)));
}

void Editor::editLongLineAnyway() {
    if (m_viewCuts.isEmpty() || m_formattingJson) return;
    const QByteArray whole = documentBytes();
    const bool modified = isModified();
    const JournalBase base = m_journalBase;
    ScopedBulkLoad bulk(this);
    bulkLoad(whole.constData(), whole.size(), QString(), modified);
    if (!modified) setJournalBase(base);  // the same text as before, at the same save point
}

namespace {
struct JsonFormatOutcome {
    bool ok = false;
    QByteArray text;
    QString why;
    qint64 longestLine = 0;
};
qint64 longestLineOf(const char *p, qint64 n) {
    qint64 best = 0, start = 0;
    while (start < n) {
        const void *nl = std::memchr(p + start, '\n', size_t(n - start));
        const qint64 end = nl ? static_cast<const char *>(nl) - p : n;
        best = qMax(best, end - start);
        start = end + 1;
    }
    return best;
}
qint64 longestLineOf(const QByteArray &b) { return longestLineOf(b.constData(), b.size()); }
}  // namespace

void Editor::loadText(const char *utf8, qint64 len, const QString &language, bool markModified) {
    // One memchr per line, a small part of the load that follows.
    const qint64 longest = longestLineOf(utf8, len);
    m_longestLine = longest;
    if (longest > NpLargeDoc::kLongLineBytes) {
        loadLongLineView(utf8, len, language, markModified);
    } else {
        bulkLoad(utf8, len, language, markModified);
    }
}

void Editor::formatLongLineJson() {
    if (m_viewCuts.isEmpty() || m_formattingJson) return;
    m_formattingJson = true;
    syncLongLineBanner();
    const QByteArray whole = documentBytes();
    // The formatted text has to fit next to everything else: its cap is
    // what free memory allows for loading it (large_doc.h), at most 1 GB.
    const qint64 avail = NpLargeDoc::availableMemoryBytes();
    const qint64 cap = avail > 0 ? qBound<qint64>(16 * NpLargeDoc::kMiB,
                                                  qint64(avail / (NpLargeDoc::kLoadPeakPerByte + 1)),
                                                  1024 * NpLargeDoc::kMiB)
                                 : 512 * NpLargeDoc::kMiB;
    auto outcome = std::make_shared<JsonFormatOutcome>();
    QThread *worker = QThread::create([whole, cap, outcome]() {
        outcome->ok = RustCore::formatJsonCapped(whole, 4, quint64(cap), &outcome->text,
                                                 &outcome->why);
        if (outcome->ok) outcome->longestLine = longestLineOf(outcome->text);
    });
    connect(worker, &QThread::finished, worker, &QObject::deleteLater);
    connect(worker, &QThread::finished, this, [this, outcome]() {
        m_formattingJson = false;
        if (!outcome->ok) {
            m_formatJsonError = outcome->why;
            syncLongLineBanner();
            emit formatJsonFinished(false);
            return;
        }
        m_formatJsonError.clear();
        const QByteArray text = std::move(outcome->text);
        outcome->text.clear();
        ScopedBulkLoad bulk(this);
        m_longestLine = outcome->longestLine;
        if (outcome->longestLine > NpLargeDoc::kLongLineBytes)
            loadLongLineView(text.constData(), text.size(), QStringLiteral("JSON"), true);
        else
            bulkLoad(text.constData(), text.size(), QStringLiteral("JSON"), true);
        emit formatJsonFinished(true);
    });
    worker->start();
}

void Editor::styleLongLineBanner() {
    if (!m_longLineBanner) return;
    const Theme t = resolveTheme(m_themeName.isEmpty() ? npResolvedThemeName() : m_themeName);
    auto mix = [](const QColor &a, const QColor &b, double f) {
        return QColor::fromRgbF(a.redF() + (b.redF() - a.redF()) * f,
                                a.greenF() + (b.greenF() - a.greenF()) * f,
                                a.blueF() + (b.blueF() - a.blueF()) * f);
    };
    const QString bg = mix(t.editorBg, t.editorFg, 0.08).name();
    const QString line = mix(t.editorBg, t.editorFg, 0.28).name();
    const QString hover = mix(t.editorBg, t.editorFg, 0.16).name();
    const QString dim = mix(t.editorFg, t.editorBg, 0.5).name();
    const QString fg = t.editorFg.name(), paper = t.editorBg.name();
    m_longLineBanner->setStyleSheet(
        QStringLiteral("QFrame#longLineBanner { background: %1; border-bottom: 1px solid %2; }"
                       "QFrame#longLineBanner QLabel { color: %3; background: transparent; }"
                       "QFrame#longLineBanner QPushButton { color: %3; background: %4;"
                       " border: 1px solid %2; border-radius: 3px; padding: 2px 10px; }"
                       "QFrame#longLineBanner QPushButton:hover { background: %5; }"
                       "QFrame#longLineBanner QPushButton:disabled { color: %6; }")
            .arg(bg, line, fg, paper, hover, dim));
}

static bool looksLikeJson(const QByteArray &head) {
    for (const char c : head) {
        if (c == ' ' || c == '\t' || c == '\r' || c == '\n') continue;
        return c == '{' || c == '[';
    }
    return false;
}

void Editor::syncLongLineBanner() {
    const bool show = !m_viewCuts.isEmpty();
    if (!show && !m_longLineBanner) return;
    if (!m_longLineBanner) {
        auto *banner = new QFrame(this);
        banner->setObjectName(QStringLiteral("longLineBanner"));
        banner->setFrameShape(QFrame::NoFrame);
        auto *row = new QHBoxLayout(banner);
        row->setContentsMargins(8, 3, 6, 3);
        row->setSpacing(6);
        auto *label = new QLabel(banner);
        label->setObjectName(QStringLiteral("longLineText"));
        label->setTextFormat(Qt::PlainText);
        label->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
        row->addWidget(label, 1);
        auto *format = new QPushButton(tr("Format JSON"), banner);
        format->setObjectName(QStringLiteral("longLineFormatJson"));
        format->setToolTip(tr("Pretty-print the JSON into short, editable lines. "
                              "The file changes only when you save."));
        connect(format, &QPushButton::clicked, this, &Editor::formatLongLineJson);
        row->addWidget(format);
        auto *edit = new QPushButton(tr("Edit anyway"), banner);
        edit->setObjectName(QStringLiteral("longLineEditAnyway"));
        edit->setToolTip(tr("Show the long lines whole and allow editing. "
                            "The editor may stop responding for a long time."));
        connect(edit, &QPushButton::clicked, this, &Editor::editLongLineAnyway);
        row->addWidget(edit);
        m_longLineBanner = banner;
        styleLongLineBanner();
    }
    auto *label = m_longLineBanner->findChild<QLabel *>(QStringLiteral("longLineText"));
    auto *format = m_longLineBanner->findChild<QPushButton *>(QStringLiteral("longLineFormatJson"));
    auto *edit = m_longLineBanner->findChild<QPushButton *>(QStringLiteral("longLineEditAnyway"));
    if (show) {
        const QString size = QLocale().formattedDataSize(m_longestLine);
        QString text;
        if (m_formattingJson)
            text = tr("Formatting the JSON...");
        else if (!m_formatJsonError.isEmpty())
            text = tr("The JSON was not formatted: %1").arg(m_formatJsonError);
        else
            text = tr("This file has a %1 line. Editing it would be very slow, so it is "
                      "shown read-only, cut into short lines.")
                       .arg(size);
        label->setText(text);
        label->setToolTip(tr("The cuts are only on screen: saving and copying keep the "
                             "file's own text. Search does not find text that runs "
                             "across a cut."));
        format->setVisible(m_formatJsonError.isEmpty() &&
                           looksLikeJson(documentBytes(0, 4096)));
        format->setEnabled(!m_formattingJson);
        edit->setEnabled(!m_formattingJson);
    } else {
        m_formatJsonError.clear();
    }
    m_longLineBanner->setVisible(show);
    syncMeasurementUi();
}

void Editor::setReadOnly(bool ro) {
    if (ro) NpTypingFlush::before(this);
    QsciScintilla::setReadOnly(ro);
}

bool Editor::saveFile(const QString &path) {
    NpTypingFlush::before(this);
    QString savePath = path.isEmpty() ? m_filePath : path;
    if (savePath.isEmpty()) return false;

    // UTF-8 (with or without BOM): the document's bytes go to disk as they
    // are, straight from Scintilla's buffer. The general path below decodes
    // the whole text into a QString and encodes it again: three copies of a
    // 200 MB file for nothing, and invalid bytes became U+FFFD.
    if (m_encoding.isEmpty() || m_encoding.compare("UTF-8", Qt::CaseInsensitive) == 0 ||
        m_encoding.compare("UTF-8 BOM", Qt::CaseInsensitive) == 0 ||
        m_encoding.compare("UTF-8-BOM", Qt::CaseInsensitive) == 0) {
        const bool bom = m_encoding.contains(QLatin1String("BOM"), Qt::CaseInsensitive);
        m_lastSaveError.clear();
        m_lastSaveErrorLocalized.clear();
        qint64 docLen = qint64(SendScintilla(SCI_GETLENGTH));
        // SendScintillaPtrResult: the long-returning overload truncates a
        // pointer on 64-bit Windows.
        const char *doc = docLen > 0 ? static_cast<const char *>(
                                           SendScintillaPtrResult(SCI_GETCHARACTERPOINTER))
                                     : nullptr;
        // The long-line view's cuts are not part of the file.
        QByteArray uncut;
        if (!m_viewCuts.isEmpty()) {
            uncut = documentBytes();
            doc = uncut.constData();
            docLen = uncut.size();
        }
        if (docLen > 0 && !doc) return false;
        QFile f(savePath);
        if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate)) return false;
        bool ok = !bom || f.write("\xEF\xBB\xBF", 3) == 3;
        ok = ok && (docLen == 0 || f.write(doc, docLen) == docLen);
        ok = ok && f.flush();
        f.close();
        if (!ok || f.error() != QFileDevice::NoError) return false;
        const QString head = QString::fromUtf8(doc ? doc : "", int(qMin<qint64>(docLen, 64 * 1024)));
        const bool pathChanged = setPathAndLanguage(savePath, head);
        // The file now holds exactly the BOM and the document.
        const QFileInfo saved(savePath);
        JournalBase base;
        base.kind = JournalBase::File;
        base.path = saved.absoluteFilePath();
        base.fileSize = saved.size();
        base.mtimeMs = saved.lastModified().toMSecsSinceEpoch();
        base.docLen = docLen;
        base.decode = 1;
        base.bomLen = bom ? 3 : 0;
        setJournalBase(base);
        setModified(false);
        if (pathChanged) emit documentIdentityChanged();
        return true;
    }

    // v0.1.42 — actually honour m_encoding when writing the file. Pre-
    // v0.1.42, the Encoding menu set a label on the editor but saveFile
    // only ever wrote UTF-8 bytes (RustCore::saveFile path was UTF-8-
    // centric). Now we encode the QString through the right QTextCodec
    // for the chosen encoding and write the bytes directly via QFile.
    // BOM bytes are prepended for UTF-8 BOM / UTF-16 LE / UTF-16 BE.
    // The document's own bytes, decoded keeping a leading U+FEFF: text()
    // decodes with QString::fromUtf8, which drops it as if it were a BOM, so
    // a document starting with U+FEFF (a ZWNBSP, or a file with two BOMs)
    // lost it on every save.
    const QByteArray docBytes = documentBytes();  // without a long-line view's cuts
    QScopedPointer<QTextDecoder> utf8Decoder(
        QTextCodec::codecForName("UTF-8")->makeDecoder(QTextCodec::IgnoreHeader));
    const QString textOut = utf8Decoder->toUnicode(docBytes);
    QByteArray bytes;
    const QString enc = m_encoding;

    // Refuse to write a legacy encoding that cannot hold the text: the codec
    // would turn every such character into '?' and the user would find out
    // only after reopening the file.
    m_lastSaveError = unencodableReport(enc, textOut);
    m_lastSaveErrorLocalized.clear();
    if (!m_lastSaveError.isEmpty()) {
        m_lastSaveErrorLocalized = unencodableReport(enc, textOut, true);
        return false;
    }

    // v0.1.78 — full BOM round-trip. Pre-v0.1.78, opening a UTF-16 LE BOM
    // file (e.g. SQL Server Generate-Scripts output) and saving it would
    // silently drop the BOM because QTextCodec("UTF-16LE") emits no BOM.
    // Now we prepend the BOM manually when the label says BOM, so the
    // file round-trips byte-for-byte.
    const QString lower = enc.toLower();
    if (enc.compare("UTF-8 BOM", Qt::CaseInsensitive) == 0 ||
        enc.compare("UTF-8-BOM", Qt::CaseInsensitive) == 0) {
        bytes = QByteArray::fromHex("EFBBBF");
        bytes += textOut.toUtf8();
    } else if (enc.compare("UTF-16 LE BOM", Qt::CaseInsensitive) == 0) {
        QTextCodec *codec = QTextCodec::codecForName("UTF-16LE");
        bytes = QByteArray::fromHex("FFFE");
        if (codec) bytes += encodeNoHeader(codec, textOut);
    } else if (enc.compare("UTF-16 BE BOM", Qt::CaseInsensitive) == 0) {
        QTextCodec *codec = QTextCodec::codecForName("UTF-16BE");
        bytes = QByteArray::fromHex("FEFF");
        if (codec) bytes += encodeNoHeader(codec, textOut);
    } else if (enc.compare("UTF-32 LE BOM", Qt::CaseInsensitive) == 0) {
        bytes = QByteArray::fromHex("FFFE0000");
        // toUcs4 folds surrogate pairs into real code points (non-BMP safe).
        for (const uint cp : textOut.toUcs4()) {
            bytes.append(char(cp & 0xFF));
            bytes.append(char((cp >> 8) & 0xFF));
            bytes.append(char((cp >> 16) & 0xFF));
            bytes.append(char((cp >> 24) & 0xFF));
        }
    } else if (enc.compare("UTF-32 BE BOM", Qt::CaseInsensitive) == 0) {
        bytes = QByteArray::fromHex("0000FEFF");
        for (const uint cp : textOut.toUcs4()) {
            bytes.append(char((cp >> 24) & 0xFF));
            bytes.append(char((cp >> 16) & 0xFF));
            bytes.append(char((cp >> 8) & 0xFF));
            bytes.append(char(cp & 0xFF));
        }
    } else if (enc.compare("UTF-8", Qt::CaseInsensitive) == 0 || enc.isEmpty()) {
        bytes = textOut.toUtf8();
    } else {
        // Pick the right codec by name, with friendly aliases.
        QTextCodec *codec = QTextCodec::codecForName(enc.toUtf8());
        if (!codec) {
            if (lower.contains("utf-16 le") || lower == "utf-16le")
                codec = QTextCodec::codecForName("UTF-16LE");
            else if (lower.contains("utf-16 be") || lower == "utf-16be")
                codec = QTextCodec::codecForName("UTF-16BE");
            else if (lower.contains("utf-16"))
                codec = QTextCodec::codecForName("UTF-16");
            else if (lower.contains("ansi") || lower.contains("windows-1252"))
                codec = QTextCodec::codecForName("Windows-1252");
            else if (lower.contains("iso-8859-1") || lower.contains("latin-1"))
                codec = QTextCodec::codecForName("ISO 8859-1");
        }
        if (!codec) {
            QMessageBox::warning(this, tr("Unknown encoding"),
                tr("Could not find a codec for %1. Falling back to UTF-8.").arg(enc));
            bytes = textOut.toUtf8();
        } else {
            bytes = encodeNoHeader(codec, textOut);
        }
    }

    QFile f(savePath);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        return false;
    }
    qint64 wrote = f.write(bytes);
    f.close();
    if (wrote != bytes.size()) return false;

    // v0.1.88.1 — if the save target's extension implies a different
    // language than the editor's current one (Save As from .txt → .cpp,
    // or from .py → .rs), re-apply the lexer so syntax highlighting +
    // status bar language indicator reflect the new file type live.
    // Pre-fix: post-Save-As the editor kept the old language indefinitely
    // until the user re-opened the file. User-reported.
    const bool pathChanged = setPathAndLanguage(savePath, textOut);
    // Another encoding: reading the file back is not known to give these bytes.
    JournalBase base;
    base.kind = JournalBase::Unknown;
    base.docLen = docBytes.size();
    setJournalBase(base);
    setModified(false);
    if (pathChanged) emit documentIdentityChanged();
    return true;
}

bool Editor::setPathAndLanguage(const QString &path, const QString &text) {
    const bool pathChanged = (m_filePath != path);
    m_filePath = path;
    // A large document stays plain text (applyLexer on loaded text styles
    // all of it at once).
    if (pathChanged && m_sizeClass != 2) {
        const QString newLang = detectLanguageFromPath(path, text);
        if (!newLang.isEmpty() && newLang != m_language) {
            applyLexer(newLang);
        }
    }
    return pathChanged;
}

void Editor::retargetPath(const QString &newPath) {
    // The language sniff reads only the start of the text.
    const long n = qMin(long(SendScintilla(SCI_GETLENGTH)), 64L * 1024);
    if (setPathAndLanguage(newPath, QString::fromUtf8(rangeBytes(this, 0, int(n)))))
        emit documentIdentityChanged();
}

void Editor::setLanguage(const QString &lang) {
    applyLexer(lang);
    emit documentIdentityChanged();
}

void Editor::applyLexer(const QString &lang) {
    m_language = lang;
    QsciLexer *lexer = nullptr;

    QFont font = notepatraCodeFont();

    // A large document gets no lexer at all as Plain Text: the plain-text
    // lexer copies every range it styles (all of it on Ctrl+End). Another
    // language picked by hand still gets its lexer.
    if (!(m_sizeClass == 2 && lang == QLatin1String("Plain Text")))
        lexer = createLexerForLanguage(lang, this);

    // Resolve theme so dark/monokai users get dark paper instead of the
    // hardcoded white that used to land here (the editor body painted
    // white on dark chrome — looked broken).
    const QString rawTheme = m_themeName.isEmpty() ? Config::instance().theme : m_themeName;
    QString themeName = rawTheme;
    if (themeName.compare("System", Qt::CaseInsensitive) == 0)
        themeName = detectSystemTheme();
    const bool darkTheme = themeName.compare("Dark", Qt::CaseInsensitive) == 0 ||
                           themeName.compare("Monokai", Qt::CaseInsensitive) == 0;
    const QColor editorPaper = (themeName.compare("Monokai", Qt::CaseInsensitive) == 0)
                                   ? QColor("#272822")
                                   : (darkTheme ? QColor("#1E1E1E") : QColor("#FFFFFF"));
    const QColor editorFg    = (themeName.compare("Monokai", Qt::CaseInsensitive) == 0)
                                   ? QColor("#F8F8F2")
                                   : (darkTheme ? QColor("#D4D4D4") : QColor("#000000"));

    if (lexer) {
        // Set lexer first so its default styles are initialised
        lexer->setDefaultFont(font);
        lexer->setDefaultPaper(editorPaper);
        lexer->setDefaultColor(editorFg);
        setLexer(lexer);
        // v0.1.84 — push curated SCI_SETKEYWORDS strings (sql_keywords.h /
        // lang_keywords.h) into Scintilla for this language. Closes the gap
        // where MERGE, RETURNING, LATERAL, JSONB, ... rendered as plain
        // identifier text because the lexer-bundled keyword set was stale.
        // Must run BEFORE applyNotepadPlusPalette so the palette paints the
        // freshly registered keyword tokens.
        populateExtraKeywords(this, QString::fromLatin1(
            lexer->language() ? lexer->language() : ""));
        // Apply Notepad++ default palette — Windows default QScintilla styles
        // sometimes render with no visible keyword color, so paint them ourselves.
        ::applyNotepadPlusPalette(lexer, font, themeName);
        setPaper(editorPaper);
    } else {
        setLexer(nullptr);
        setFont(font);
        setPaper(editorPaper);
        setColor(editorFg);
    }

    // ─── Re-apply brace match colors AFTER setLexer ─────────────────────
    // setLexer() resets STYLE_BRACELIGHT (34) and STYLE_BRACEBAD (35) to
    // Scintilla defaults, wiping out the red highlight colors that were
    // set in setupEditor(). Re-apply them here so brace matching keeps
    // working after every file load / language switch.
    setBraceMatching(m_sizeClass == 2 ? QsciScintilla::NoBraceMatch
                                      : QsciScintilla::StrictBraceMatch);
    setMatchedBraceBackgroundColor(QColor("#FFCCCC"));   // light red background
    setMatchedBraceForegroundColor(QColor("#CC0000"));   // dark red text
    setUnmatchedBraceBackgroundColor(QColor("#FF0000")); // bright red = unmatched
    setUnmatchedBraceForegroundColor(QColor("#FFFFFF")); // white text on red

    if (!m_themeName.isEmpty()) applyTheme(m_themeName);
}

// Delegate to the free function in npp_palette.cpp — factored out so
// test_palette.cpp can link it directly without pulling in Editor.cpp's
// rustbridge dependencies.
void Editor::applyNotepadPlusPalette(QsciLexer *lexer, const QFont &baseFont) {
    QString themeName = Config::instance().theme;
    if (themeName.compare("System", Qt::CaseInsensitive) == 0)
        themeName = detectSystemTheme();
    ::applyNotepadPlusPalette(lexer, baseFont, themeName);
}

void Editor::applyTheme(const QString &name) {
    // Callers may pass Config::theme as is: "System" resolves here, so the
    // paper and the lexer palette always come from the same concrete theme.
    const Theme theme = resolveTheme(name);
    const QString themeName = theme.name;
    m_themeName = themeName;

    setPaper(theme.editorBg);
    setColor(theme.editorFg);
    setCaretLineBackgroundColor(theme.caretLine);
    setCaretForegroundColor(theme.caret);
    setSelectionBackgroundColor(theme.selection);
    setMarginsBackgroundColor(theme.marginBg);
    setMarginsForegroundColor(theme.marginFg);
    setFoldMarginColors(theme.foldBg, theme.foldBg);
    setMatchedBraceBackgroundColor(theme.matchedBraceBg);
    setMatchedBraceForegroundColor(theme.matchedBraceFg);

    // STYLE_INDENTGUIDE is a RESERVED style (37), outside the 0-31 range that
    // the indexed lexer->setPaper(c, i) / setColor(c, i) calls in npp_palette
    // can address — so nothing else in the codebase can reach it. Left alone
    // it keeps Scintilla's built-in black-on-WHITE, and the guide paints its
    // own background: a white column down #1E1E1E paper. The BACK must track
    // the editor paper or it leaks; the FORE is the theme-derived low-contrast
    // blend. Both are set for every theme, Light included, because the default
    // is only accidentally right there.
    SendScintilla(SCI_STYLESETBACK, STYLE_INDENTGUIDE, theme.editorBg);
    SendScintilla(SCI_STYLESETFORE, STYLE_INDENTGUIDE, indentGuideColor(theme));

    if (auto *lex = lexer()) {
        lex->setDefaultPaper(theme.editorBg);
        lex->setDefaultColor(theme.editorFg);
        ::applyNotepadPlusPalette(lex, font(), themeName);
    }

    updateMeasurementTheme();
    if (m_longLineBanner) styleLongLineBanner();
    syncMeasurementUi();
}

void Editor::setDocumentRulersVisible(bool visible) {
    m_showDocumentRulers = visible;
    syncMeasurementUi();
}

void Editor::setCrosshairVisible(bool visible) {
    m_showCrosshair = visible;
    if (!visible && m_crosshairOverlay) m_crosshairOverlay->clearCrosshair();
    syncMeasurementUi();
}

void Editor::updateMeasurementTheme() {
    const QString themeName = m_themeName.isEmpty() ? npResolvedThemeName() : m_themeName;
    const MeasurementTheme theme = measurementThemeFor(themeName);

    if (m_horizontalRuler) m_horizontalRuler->setThemeName(themeName);
    if (m_verticalRuler) m_verticalRuler->setThemeName(themeName);
    if (m_crosshairOverlay) m_crosshairOverlay->setThemeName(themeName);
    if (m_rulerCorner) {
        m_rulerCorner->setStyleSheet(QString(
            "background: %1; border-right: 1px solid %2; border-bottom: 1px solid %2;")
            .arg(theme.bg.name(), theme.border.name()));
        m_rulerCorner->setToolTip(tr("Pixel rulers"));
    }
}

void Editor::syncMeasurementUi() {
    // The long-line banner sits above everything, rulers included.
    const bool banner = m_longLineBanner && !m_viewCuts.isEmpty();
    const int bannerH = banner ? m_longLineBanner->sizeHint().height() : 0;
    const int rulerH = m_showDocumentRulers ? 22 : 0;
    const int rulerTop = bannerH + rulerH;
    const int rulerLeft = m_showDocumentRulers ? 30 : 0;
    setViewportMargins(rulerLeft, rulerTop, 0, 0);

    const int vScrollbarWidth = verticalScrollBar()->isVisible() ? verticalScrollBar()->width() : 0;
    const int hScrollbarHeight = horizontalScrollBar()->isVisible() ? horizontalScrollBar()->height() : 0;
    if (banner) m_longLineBanner->setGeometry(0, 0, qMax(0, width() - vScrollbarWidth), bannerH);

    if (m_horizontalRuler) {
        m_horizontalRuler->setVisible(m_showDocumentRulers);
        m_horizontalRuler->setGeometry(rulerLeft, bannerH,
                                       qMax(0, width() - rulerLeft - vScrollbarWidth),
                                       rulerH);
        m_horizontalRuler->setScrollOffset(horizontalPixelOffset());
    }

    if (m_verticalRuler) {
        m_verticalRuler->setVisible(m_showDocumentRulers);
        m_verticalRuler->setGeometry(0, rulerTop,
                                     rulerLeft,
                                     qMax(0, height() - rulerTop - hScrollbarHeight));
        m_verticalRuler->setScrollOffset(verticalPixelOffset());
    }

    if (m_rulerCorner) {
        m_rulerCorner->setVisible(m_showDocumentRulers);
        m_rulerCorner->setGeometry(0, bannerH, rulerLeft, rulerH);
    }

    if (m_crosshairOverlay) {
        m_crosshairOverlay->setVisible(m_showCrosshair);
        m_crosshairOverlay->setGeometry(QRect(QPoint(0, 0), viewport()->size()));
    }

    updateMeasurementTheme();
}

bool Editor::eventFilter(QObject *obj, QEvent *event) {
    if (obj == viewport()) {
        if (event->type() == QEvent::MouseMove) {
            auto *mouseEvent = static_cast<QMouseEvent *>(event);
            const QPoint viewportPos = mouseEvent->pos();
            const QPoint documentPx(horizontalPixelOffset() + viewportPos.x(),
                                    verticalPixelOffset() + viewportPos.y());

            if (m_showDocumentRulers) {
                if (m_horizontalRuler) m_horizontalRuler->setCrosshairPixel(documentPx.x());
                if (m_verticalRuler) m_verticalRuler->setCrosshairPixel(documentPx.y());
            }
            if (m_showCrosshair && m_crosshairOverlay)
                m_crosshairOverlay->setCrosshair(viewportPos, documentPx);
        } else if (event->type() == QEvent::Leave) {
            if (m_horizontalRuler) m_horizontalRuler->clearCrosshairPixel();
            if (m_verticalRuler) m_verticalRuler->clearCrosshairPixel();
            if (m_crosshairOverlay) m_crosshairOverlay->clearCrosshair();
        }
    }
    return QsciScintilla::eventFilter(obj, event);
}

void Editor::resizeEvent(QResizeEvent *event) {
    QsciScintilla::resizeEvent(event);
    syncMeasurementUi();
}

void Editor::onCursorMoved(int line, int col) {
    int pos = static_cast<int>(SendScintilla(SCI_GETCURRENTPOS));
    emit cursorPositionUpdated(line + 1, col + 1, pos);
    // Note: do NOT clear brace highlight here. QScintilla repaints the
    // brace highlight automatically when the caret lands on/next to a brace,
    // and clearing on every tiny movement made goToMatchingBrace() invisible.
}

void Editor::onMarginClicked(int margin, int line, Qt::KeyboardModifiers) {
    if (margin == 2) {
        foldLine(line);
    } else if (margin == 1) {
        if (markersAtLine(line) & 1)
            markerDelete(line, 0);
        else
            markerAdd(line, 0);
    } else if (margin == 3) {
        // v0.1.62 — Git gutter click. Find the hunk that contains the
        // clicked (0-based) line, build a GutterHunkPopup, and anchor it
        // to that line's screen coordinates. Bails silently if the file
        // isn't on disk, isn't in a git repo, or has no hunk at this
        // line (e.g. user clicked the gutter between two hunks).
        if (m_filePath.isEmpty()) return;
        const int oneBased = line + 1;

        const QVector<DiffHunk> hunks = GitGutter::hunksForFile(m_filePath);
        if (hunks.isEmpty()) return;

        const int idx = GitGutter::hunkIndexForLine(hunks, oneBased);
        if (idx < 0) return;
        const DiffHunk &hunk = hunks[idx];

        // Reconstruct before/after text for the popup's DiffView. The
        // "before" is the slice of HEAD that the hunk covers; the
        // "after" is the slice of the on-disk file that the hunk
        // produces. We rebuild both directly from the hunk body so the
        // preview matches exactly the lines the user would stage.
        QStringList beforeLines, afterLines;
        for (const QString &raw : hunk.rawDiffLines) {
            if (raw.isEmpty()) continue;
            const QChar c = raw[0];
            const QString rest = raw.mid(1);
            if (c == '-') {
                beforeLines.append(rest);
            } else if (c == '+') {
                afterLines.append(rest);
            } else if (c == ' ') {
                beforeLines.append(rest);
                afterLines.append(rest);
            }
            // '\' = "No newline at end of file" — visually irrelevant.
        }
        const QString beforeText = beforeLines.join('\n');
        const QString afterText  = afterLines.join('\n');

        // Resolve the repo root from the file path itself — we can't
        // assume MainWindow set a workspace, the file may be opened
        // ad-hoc.
        const QString repoRoot = GitHunkApply::repoRootForFile(m_filePath);
        if (repoRoot.isEmpty()) return;

        // Anchor: convert the (line, 0) caret position to a viewport
        // pixel, then to global. QScintilla exposes SCI_POINTXFROMPOSITION
        // and SCI_POINTYFROMPOSITION for that purpose. We add a small
        // x-offset so the popup sits to the RIGHT of the gutter rather
        // than over the gutter itself.
        const int pos = positionFromLineIndex(line, 0);
        const int px = (int)SendScintilla(SCI_POINTXFROMPOSITION, 0L, (long)pos);
        const int py = (int)SendScintilla(SCI_POINTYFROMPOSITION, 0L, (long)pos);
        const QPoint local(px + 8, py);
        const QPoint globalPos = viewport()->mapToGlobal(local);

        auto *popup = new GutterHunkPopup(m_filePath, repoRoot, hunk,
                                          beforeText, afterText, this);
        // Refresh the gutter as soon as the index changes — the marker
        // disappears the moment staging succeeds.
        connect(popup, &GutterHunkPopup::hunkStaged, this, [this](const QString &) {
            updateGitGutter();
        });
        // Reverts mutate the working copy itself; we need to re-read the
        // file from disk so the buffer matches.
        connect(popup, &GutterHunkPopup::hunkReverted, this, [this](const QString &path) {
            // Only reload if the buffer is clean — we don't want to clobber
            // unsaved edits. (The popup only operates on the on-disk diff,
            // but the buffer may have post-save edits on top.)
            if (!NpTypingFlush::modifiedAfterFlush(this)) loadFile(path);
            updateGitGutter();
        });
        popup->showAt(globalPos);
    }
}

// Jump to a 1-based line, CLAMPED to the buffer. Returns the line actually
// landed on, so callers can report the truth rather than echo the request.
//
// Unclamped, an out-of-range line was worse than a no-op: Scintilla rejects the
// position and leaves the cursor at 0, so asking for line 99999 in a 4-line file
// silently moved the cursor to the TOP. Over MCP that response still said
// ok:true, and insert_text defaults to the cursor — so an assistant aiming at
// the end of a file wrote at the beginning, with an approval card that looked
// entirely legitimate.
int Editor::gotoLine(int line) {
    const int total = lines();
    const int target = qBound(1, line, total > 0 ? total : 1);
    setCursorPosition(target - 1, 0);
    ensureLineVisible(target - 1);
    return target;
}

void Editor::duplicateLine() {
    int line, col;
    getCursorPosition(&line, &col);
    QString lineText = text(line);
    insertAt(lineText, line + 1, 0);
}

void Editor::deleteLine() {
    int line, col;
    getCursorPosition(&line, &col);
    setSelection(line, 0, line + 1, 0);
    removeSelectedText();
}

void Editor::moveLineUp() {
    int line, col;
    getCursorPosition(&line, &col);
    if (line <= 0) return;

    beginUndoAction();
    QString current = text(line).trimmed();
    QString above = text(line - 1).trimmed();

    int endLine = (line < lines() - 1) ? line + 1 : line;
    int endCol = (line < lines() - 1) ? 0 : text(line).length();
    setSelection(line - 1, 0, endLine, endCol);

    QString replacement = current + "\n" + above;
    if (line < lines() - 1) replacement += "\n";
    replaceSelectedText(replacement);

    setCursorPosition(line - 1, col);
    endUndoAction();
}

void Editor::moveLineDown() {
    int line, col;
    getCursorPosition(&line, &col);
    if (line >= lines() - 1) return;

    beginUndoAction();
    QString current = text(line).trimmed();
    QString below = text(line + 1).trimmed();

    int endLine = (line + 1 < lines() - 1) ? line + 2 : line + 1;
    int endCol = (line + 1 < lines() - 1) ? 0 : text(line + 1).length();
    setSelection(line, 0, endLine, endCol);

    QString replacement = below + "\n" + current;
    if (line + 1 < lines() - 1) replacement += "\n";
    replaceSelectedText(replacement);

    setCursorPosition(line + 1, col);
    endUndoAction();
}

// v0.1.44 — single source of truth for line + block comment syntax per
// language. Returns empty strings for languages that don't have that
// kind of comment; callers (toggleComment, toggleBlockComment, the
// right-click menu) check emptiness to disable the action.
Editor::CommentSyntax Editor::commentSyntaxFor(const QString &lang) {
    static const QHash<QString, CommentSyntax> map = {
        // Hash-comment family
        {"Python",       {"#",     "",        ""      }},
        {"Bash",         {"#",     "",        ""      }},
        {"YAML",         {"#",     "",        ""      }},
        {"Ruby",         {"#",     "=begin",  "=end"  }},
        {"Perl",         {"#",     "",        ""      }},
        {"PowerShell",   {"#",     "<#",      "#>"    }},
        {"TCL",          {"#",     "",        ""      }},
        {"CMake",        {"#",     "",        ""      }},
        {"Makefile",     {"#",     "",        ""      }},
        {"Properties",   {"#",     "",        ""      }},
        {"AVS",          {"#",     "",        ""      }},
        {"PO",           {"#",     "",        ""      }},
        // C-family (// line + /* */ block)
        {"C",            {"//",    "/*",      "*/"    }},
        {"C++",          {"//",    "/*",      "*/"    }},
        {"C#",           {"//",    "/*",      "*/"    }},
        {"Java",         {"//",    "/*",      "*/"    }},
        {"JavaScript",   {"//",    "/*",      "*/"    }},
        {"TypeScript",   {"//",    "/*",      "*/"    }},
        {"D",            {"//",    "/*",      "*/"    }},
        {"Rust",         {"//",    "/*",      "*/"    }},
        {"Go",           {"//",    "/*",      "*/"    }},
        {"Swift",        {"//",    "/*",      "*/"    }},
        {"Kotlin",       {"//",    "/*",      "*/"    }},
        {"CSS",          {"",      "/*",      "*/"    }},
        {"Verilog",      {"//",    "/*",      "*/"    }},
        {"Pascal",       {"//",    "{",       "}"     }},
        {"POV",          {"//",    "/*",      "*/"    }},
        // SQL-family (-- line + /* */ block)
        {"SQL",          {"--",    "/*",      "*/"    }},
        {"VHDL",         {"--",    "",        ""      }},
        // Lua
        {"Lua",          {"--",    "--[[",    "]]"    }},
        // Markup (no line comment, only block)
        {"HTML",         {"",      "<!--",    "-->"   }},
        {"XML",          {"",      "<!--",    "-->"   }},
        {"Markdown",     {"",      "<!--",    "-->"   }},
        // Assembly / scripting variants
        {"ASM",          {";",     "",        ""      }},
        {"NASM",         {";",     "",        ""      }},
        {"MASM",         {";",     "",        ""      }},
        {"IDL",          {";",     "",        ""      }},
        {"Spice",        {";",     "",        ""      }},
        {"PostScript",   {"%",     "",        ""      }},
        {"TeX",          {"%",     "",        ""      }},
        {"Matlab",       {"%",     "%{",      "%}"    }},
        {"Octave",       {"%",     "%{",      "%}"    }},
        {"Fortran",      {"!",     "",        ""      }},
        {"Fortran77",    {"!",     "",        ""      }},
        {"CoffeeScript", {"#",     "###",     "###"   }},
        {"Batch",        {"REM ",  "",        ""      }},
        // Explicitly no comment syntax — menu items will be disabled.
        // Listed so the lookup is exhaustive and adding a new lang
        // surfaces here rather than silently falling through to
        // an empty default.
        {"JSON",         {"",      "",        ""      }},
        {"Diff",         {"",      "",        ""      }},
        {"IntelHex",     {"",      "",        ""      }},
        {"SRecord",      {"",      "",        ""      }},
        {"Plain Text",   {"",      "",        ""      }},
        // v0.1.55 — comment syntax for the 32 new lexers shipped in this
        // release. Each entry is sourced from the language's official
        // reference docs (linked in src/lexer_extras.cpp). Without this
        // map populated, Ctrl+Q (Toggle Line Comment) and Ctrl+Shift+Q
        // (Toggle Block Comment) would no-op for the new languages.
        // C-family — // line + /* */ block
        {"Dart",         {"//",    "/*",      "*/"    }},
        {"Solidity",     {"//",    "/*",      "*/"    }},
        {"Zig",          {"//",    "",        ""      }},  // no block comments by design
        {"Vala",         {"//",    "/*",      "*/"    }},
        {"Hack",         {"//",    "/*",      "*/"    }},
        {"Protobuf",     {"//",    "/*",      "*/"    }},
        {"Thrift",       {"//",    "/*",      "*/"    }},  // Thrift also accepts # but // is canonical
        {"GraphQL",      {"#",     "",        ""      }},  // GraphQL spec uses # only
        {"Scala",        {"//",    "/*",      "*/"    }},
        {"Groovy",       {"//",    "/*",      "*/"    }},
        {"Apex",         {"//",    "/*",      "*/"    }},
        // R, Julia — # line + #= =# block (Julia)
        {"R",            {"#",     "",        ""      }},
        {"Julia",        {"#",     "#=",      "=#"    }},
        // F# — // line + (* *) block, ML-derived
        {"F#",           {"//",    "(*",      "*)"    }},
        // HCL / Terraform — # OR // line, /* */ block
        {"HCL",          {"#",     "/*",      "*/"    }},
        // Python-family — # line, no block (use ''' or """)
        {"GDScript",     {"#",     "",        ""      }},
        {"Nim",          {"#",     "#[",      "]#"    }},
        {"Cython",       {"#",     "",        ""      }},
        {"Mojo",         {"#",     "",        ""      }},
        // Ruby-family
        {"Crystal",      {"#",     "",        ""      }},
        // Elixir — # line, no formal block; convention is #'#'#
        {"Elixir",       {"#",     "",        ""      }},
        // HTML-templating engines — Jinja {# #}, Liquid {% comment %},
        // Twig {# #} (host HTML uses <!-- --> separately).
        {"Jinja",        {"",      "{#",      "#}"    }},
        {"Liquid",       {"",      "{% comment %}", "{% endcomment %}"}},
        {"Twig",         {"",      "{#",      "#}"    }},
        // Shell-family — # line. Nushell + Fish + Dockerfile all use #
        {"Dockerfile",   {"#",     "",        ""      }},
        {"Fish",         {"#",     "",        ""      }},
        {"Nushell",      {"#",     "",        ""      }},
        // Properties / config formats
        {"TOML",         {"#",     "",        ""      }},
        {"DotEnv",       {"#",     "",        ""      }},
        {"Gitignore",    {"#",     "",        ""      }},
        // JSON5 (extends JSON which has no comments — JSON5 adds them)
        {"JSON5",        {"//",    "/*",      "*/"    }},
        // BibTeX — % line comment per BibTeX convention; @comment{...}
        // is a directive, not a comment per se.
        {"BibTeX",       {"%",     "",        ""      }},
    };
    return map.value(lang, CommentSyntax{"", "", ""});
}

void Editor::toggleComment() {
    const CommentSyntax cs = commentSyntaxFor(m_language);
    if (cs.line.isEmpty()) return;
    const QString comment = cs.line;

    int lineFrom, lineTo, colFrom, colTo;
    if (hasSelectedText()) {
        getSelection(&lineFrom, &colFrom, &lineTo, &colTo);
        if (colTo == 0) lineTo--;
    } else {
        getCursorPosition(&lineFrom, &colFrom);
        lineTo = lineFrom;
    }

    beginUndoAction();
    bool allCommented = true;
    for (int i = lineFrom; i <= lineTo; i++) {
        if (!text(i).trimmed().startsWith(comment)) {
            allCommented = false;
            break;
        }
    }

    for (int i = lineFrom; i <= lineTo; i++) {
        if (allCommented) {
            QString line = text(i);
            int idx = line.indexOf(comment);
            if (idx >= 0) {
                int removeLen = comment.length();
                if (idx + removeLen < line.length() && line[idx + removeLen] == ' ')
                    removeLen++;
                setSelection(i, idx, i, idx + removeLen);
                removeSelectedText();
            }
        } else {
            insertAt(comment + " ", i, 0);
        }
    }
    endUndoAction();
}

void Editor::toggleBlockComment() {
    const CommentSyntax cs = commentSyntaxFor(m_language);
    if (cs.blockOpen.isEmpty() || cs.blockClose.isEmpty()) return;

    int lineFrom = 0, lineTo = 0, colFrom = 0, colTo = 0;
    bool hadSelection = hasSelectedText();
    if (hadSelection) {
        getSelection(&lineFrom, &colFrom, &lineTo, &colTo);
    } else {
        // No selection → wrap the current line.
        getCursorPosition(&lineFrom, &colFrom);
        lineTo = lineFrom;
        colFrom = 0;
        colTo = text(lineFrom).length();
    }

    QString sel;
    if (hadSelection) {
        sel = selectedText();
    } else {
        sel = text(lineFrom);
        if (sel.endsWith('\n')) sel.chop(1);
    }

    beginUndoAction();
    const QString trimmed = sel.trimmed();
    if (trimmed.startsWith(cs.blockOpen) && trimmed.endsWith(cs.blockClose) &&
        trimmed.length() >= cs.blockOpen.length() + cs.blockClose.length()) {
        // Already wrapped — strip the markers.
        const int openIdx  = sel.indexOf(cs.blockOpen);
        const int closeIdx = sel.lastIndexOf(cs.blockClose);
        if (openIdx >= 0 && closeIdx > openIdx) {
            QString inner = sel.mid(openIdx + cs.blockOpen.length(),
                                    closeIdx - openIdx - cs.blockOpen.length());
            // Strip a single leading/trailing space that toggleBlockComment
            // itself inserted on the wrap step, so a wrap+unwrap round-trip
            // is idempotent.
            if (inner.startsWith(' ')) inner.remove(0, 1);
            if (inner.endsWith(' ')) inner.chop(1);
            QString prefix = sel.left(openIdx);
            QString suffix = sel.mid(closeIdx + cs.blockClose.length());
            QString result = prefix + inner + suffix;
            if (hadSelection) {
                setSelection(lineFrom, colFrom, lineTo, colTo);
                replaceSelectedText(result);
            } else {
                setSelection(lineFrom, 0, lineFrom, text(lineFrom).length());
                replaceSelectedText(result);
            }
        }
    } else {
        const QString wrapped = cs.blockOpen + " " + sel + " " + cs.blockClose;
        if (hadSelection) {
            replaceSelectedText(wrapped);
        } else {
            setSelection(lineFrom, 0, lineFrom, text(lineFrom).length());
            replaceSelectedText(wrapped);
        }
    }
    endUndoAction();
}

// v0.1.45 — explicit Comment-only / Uncomment-only operations. The
// toggle helpers above flip state; these always go in one direction.
// Shortcuts: Comment Line = Ctrl+K, Uncomment Line = Ctrl+Alt+U
// (Ctrl+Shift+K is Delete Current Line; moved here in v0.1.107).
void Editor::commentLine() {
    const CommentSyntax cs = commentSyntaxFor(m_language);
    if (cs.line.isEmpty()) return;

    int lineFrom, lineTo, colFrom, colTo;
    if (hasSelectedText()) {
        getSelection(&lineFrom, &colFrom, &lineTo, &colTo);
        if (colTo == 0) lineTo--;
    } else {
        getCursorPosition(&lineFrom, &colFrom);
        lineTo = lineFrom;
    }

    beginUndoAction();
    for (int i = lineFrom; i <= lineTo; i++) {
        // Skip lines that already start with the comment token —
        // commentLine never DOUBLES the comment marker.
        if (text(i).trimmed().startsWith(cs.line)) continue;
        insertAt(cs.line + " ", i, 0);
    }
    endUndoAction();
}

void Editor::uncommentLine() {
    const CommentSyntax cs = commentSyntaxFor(m_language);
    if (cs.line.isEmpty()) return;

    int lineFrom, lineTo, colFrom, colTo;
    if (hasSelectedText()) {
        getSelection(&lineFrom, &colFrom, &lineTo, &colTo);
        if (colTo == 0) lineTo--;
    } else {
        getCursorPosition(&lineFrom, &colFrom);
        lineTo = lineFrom;
    }

    beginUndoAction();
    for (int i = lineFrom; i <= lineTo; i++) {
        QString line = text(i);
        const int idx = line.indexOf(cs.line);
        // Only strip if the comment is the FIRST non-whitespace token
        // on the line — otherwise we'd remove the `--` from a SQL
        // expression like `WHERE x = a-b -- comment`.
        if (idx < 0) continue;
        if (line.left(idx).trimmed().isEmpty()) {
            int removeLen = cs.line.length();
            if (idx + removeLen < line.length() && line[idx + removeLen] == ' ')
                removeLen++;
            setSelection(i, idx, i, idx + removeLen);
            removeSelectedText();
        }
    }
    endUndoAction();
}

void Editor::commentBlock() {
    const CommentSyntax cs = commentSyntaxFor(m_language);
    if (cs.blockOpen.isEmpty() || cs.blockClose.isEmpty()) return;

    int lineFrom = 0, lineTo = 0, colFrom = 0, colTo = 0;
    bool hadSelection = hasSelectedText();
    if (hadSelection) {
        getSelection(&lineFrom, &colFrom, &lineTo, &colTo);
    } else {
        getCursorPosition(&lineFrom, &colFrom);
        lineTo = lineFrom;
        colFrom = 0;
        colTo = text(lineFrom).length();
    }

    QString sel;
    if (hadSelection) {
        sel = selectedText();
    } else {
        sel = text(lineFrom);
        if (sel.endsWith('\n')) sel.chop(1);
    }

    // commentBlock is unconditional: always wrap. If the user wants
    // toggle behaviour they can use Ctrl+Shift+Q.
    beginUndoAction();
    const QString wrapped = cs.blockOpen + " " + sel + " " + cs.blockClose;
    if (hadSelection) {
        replaceSelectedText(wrapped);
    } else {
        setSelection(lineFrom, 0, lineFrom, text(lineFrom).length());
        replaceSelectedText(wrapped);
    }
    endUndoAction();
}

void Editor::uncommentBlock() {
    const CommentSyntax cs = commentSyntaxFor(m_language);
    if (cs.blockOpen.isEmpty() || cs.blockClose.isEmpty()) return;

    int lineFrom = 0, lineTo = 0, colFrom = 0, colTo = 0;
    bool hadSelection = hasSelectedText();
    if (hadSelection) {
        getSelection(&lineFrom, &colFrom, &lineTo, &colTo);
    } else {
        getCursorPosition(&lineFrom, &colFrom);
        lineTo = lineFrom;
        colFrom = 0;
        colTo = text(lineFrom).length();
    }

    QString sel;
    if (hadSelection) {
        sel = selectedText();
    } else {
        sel = text(lineFrom);
        if (sel.endsWith('\n')) sel.chop(1);
    }

    const QString trimmed = sel.trimmed();
    if (!(trimmed.startsWith(cs.blockOpen) && trimmed.endsWith(cs.blockClose) &&
          trimmed.length() >= cs.blockOpen.length() + cs.blockClose.length())) {
        return; // not wrapped — uncommentBlock is a no-op (idempotent).
    }

    const int openIdx  = sel.indexOf(cs.blockOpen);
    const int closeIdx = sel.lastIndexOf(cs.blockClose);
    if (openIdx < 0 || closeIdx <= openIdx) return;

    QString inner = sel.mid(openIdx + cs.blockOpen.length(),
                            closeIdx - openIdx - cs.blockOpen.length());
    if (inner.startsWith(' ')) inner.remove(0, 1);
    if (inner.endsWith(' ')) inner.chop(1);
    QString prefix = sel.left(openIdx);
    QString suffix = sel.mid(closeIdx + cs.blockClose.length());
    QString result = prefix + inner + suffix;

    beginUndoAction();
    if (hadSelection) {
        setSelection(lineFrom, colFrom, lineTo, colTo);
        replaceSelectedText(result);
    } else {
        setSelection(lineFrom, 0, lineFrom, text(lineFrom).length());
        replaceSelectedText(result);
    }
    endUndoAction();
}

void Editor::contextMenuEvent(QContextMenuEvent *event) {
    QMenu menu(this);

    auto *undoAct = menu.addAction(tr("&Undo"), this, [this]() { undo(); });
    undoAct->setShortcut(QKeySequence::Undo);
    undoAct->setEnabled(isUndoAvailable());

    auto *redoAct = menu.addAction(tr("&Redo"), this, [this]() { redo(); });
    redoAct->setShortcut(QKeySequence::Redo);
    redoAct->setEnabled(isRedoAvailable());

    menu.addSeparator();

    auto *cutAct = menu.addAction(tr("Cu&t"), this, [this]() { cut(); });
    cutAct->setShortcut(QKeySequence::Cut);
    cutAct->setEnabled(hasSelectedText());

    auto *copyAct = menu.addAction(tr("&Copy"), this, [this]() { copy(); });
    copyAct->setShortcut(QKeySequence::Copy);
    copyAct->setEnabled(hasSelectedText());

    auto *pasteAct = menu.addAction(tr("&Paste"), this, [this]() { paste(); });
    pasteAct->setShortcut(QKeySequence::Paste);

    // The window owns the picker; a bare Editor (tests, tools) has none.
    if (QAction *picker = window()->findChild<QAction *>(QStringLiteral("actionEmojiPicker"))) {
        // The picker types where focus is: make that this editor.
        QPointer<QAction> act = picker;
        auto *emojiAct = menu.addAction(tr("Emoji && &Symbols..."), this, [this, act]() {
            setFocus();
            if (act) act->trigger();
        });
        emojiAct->setObjectName(QStringLiteral("ctxEmojiPicker"));
        emojiAct->setShortcut(picker->shortcut());
        emojiAct->setEnabled(!isReadOnly());
    }

    menu.addSeparator();
    menu.addAction(tr("Select &All"), this, [this]() { selectAll(); })
        ->setShortcut(QKeySequence::SelectAll);

    menu.addSeparator();

    // ── v0.1.44 — language-aware comment toggles ──
    const CommentSyntax cs = commentSyntaxFor(m_language);

    auto *lineAct = menu.addAction(
        cs.line.isEmpty()
            ? tr("Toggle &Line Comment  (no syntax for %1)").arg(m_language)
            : tr("Toggle &Line Comment  (%1)").arg(cs.line.trimmed().isEmpty() ? cs.line : cs.line.trimmed()),
        this, [this]() { toggleComment(); });
    lineAct->setShortcut(QKeySequence("Ctrl+/"));  // Ctrl+Q is the AI toggle
    lineAct->setEnabled(!cs.line.isEmpty());

    auto *blockAct = menu.addAction(
        (cs.blockOpen.isEmpty() || cs.blockClose.isEmpty())
            ? tr("Toggle &Block Comment  (no syntax for %1)").arg(m_language)
            : tr("Toggle &Block Comment  (%1 %2)").arg(cs.blockOpen, cs.blockClose),
        this, [this]() { toggleBlockComment(); });
    blockAct->setShortcut(QKeySequence("Ctrl+Shift+Q"));
    blockAct->setEnabled(!cs.blockOpen.isEmpty() && !cs.blockClose.isEmpty());

    // ── v0.1.45 — explicit Comment / Uncomment ──────────────────────
    menu.addSeparator();

    auto *cmtLineAct = menu.addAction(tr("Comm&ent Line"), this,
        [this]() { commentLine(); });
    cmtLineAct->setShortcut(QKeySequence("Ctrl+K"));
    cmtLineAct->setEnabled(!cs.line.isEmpty());

    auto *uncmtLineAct = menu.addAction(tr("U&ncomment Line"), this,
        [this]() { uncommentLine(); });
    // Ctrl+Alt+U — Ctrl+Shift+K is reserved for Delete Current Line (v0.1.107).
    uncmtLineAct->setShortcut(QKeySequence("Ctrl+Alt+U"));
    uncmtLineAct->setEnabled(!cs.line.isEmpty());

    auto *cmtBlockAct = menu.addAction(tr("Co&mment Block"), this,
        [this]() { commentBlock(); });
    cmtBlockAct->setEnabled(!cs.blockOpen.isEmpty() && !cs.blockClose.isEmpty());

    auto *uncmtBlockAct = menu.addAction(tr("Uncomment Bl&ock"), this,
        [this]() { uncommentBlock(); });
    uncmtBlockAct->setEnabled(!cs.blockOpen.isEmpty() && !cs.blockClose.isEmpty());

    emit contextMenuAboutToShow(&menu, event->pos());
    menu.exec(event->globalPos());
}

void Editor::toggleWordWrap() {
    setWrapMode(wrapMode() == QsciScintilla::WrapNone
                    ? QsciScintilla::WrapWord
                    : QsciScintilla::WrapNone);
}

// These flip the Config field rather than the widget directly. Poking
// QsciScintilla here would leave Config, the menu checkmark, and every other
// tab disagreeing with what this editor is showing — the exact desync the
// Show Symbol rework removed. The multi-tab path is MainWindow's menu handler.
void Editor::toggleWhitespace() {
    auto &cfg = Config::instance();
    cfg.showWhitespace = !cfg.showWhitespace;
    cfg.save();
    applySymbolSettings();
}

void Editor::toggleEol() {
    auto &cfg = Config::instance();
    cfg.showEol = !cfg.showEol;
    cfg.save();
    applySymbolSettings();
}

void Editor::applySymbolSettings() {
    const auto &cfg = Config::instance();

    setWhitespaceVisibility(cfg.showWhitespace ? QsciScintilla::WsVisible
                                               : QsciScintilla::WsInvisible);
    setEolVisibility(cfg.showEol);

    // Whitespace dots at size 2: Scintilla's default of 1 is
    // nearly invisible on a HiDPI display.
    SendScintilla(SCI_SETWHITESPACESIZE, 2);

    // Wrap symbol: one arrow at the right edge only, so a wrapped line is
    // marked once and the text itself stays clean.
    SendScintilla(SCI_SETWRAPVISUALFLAGSLOCATION, SC_WRAPVISUALFLAGLOC_DEFAULT);
    SendScintilla(SCI_SETWRAPVISUALFLAGS,
                  cfg.showWrapSymbol ? SC_WRAPVISUALFLAG_END
                                     : SC_WRAPVISUALFLAG_NONE);

    EditorSymbols::applyFromConfig(this);
}

void Editor::clearBraceHighlight() {
    SendScintilla(SCI_BRACEHIGHLIGHT, (unsigned long)-1, (long)-1);
}

void Editor::goToMatchingBrace() {
    // Ctrl+B moves the caret to the matching brace.
    // Pressing it again swivels back — because the caret is now ON the
    // other brace and BRACEMATCH returns the original position.
    int pos = (int)SendScintilla(SCI_GETCURRENTPOS);

    auto isBrace = [](int c) {
        return c == '(' || c == ')' || c == '[' || c == ']' || c == '{' || c == '}';
    };

    // Probe order: char AT caret, then char BEFORE caret (caret can sit on either side)
    int bracePos = -1;
    int ch = (int)SendScintilla(SCI_GETCHARAT, (unsigned long)pos, (long)0);
    if (isBrace(ch)) {
        bracePos = pos;
    } else if (pos > 0) {
        ch = (int)SendScintilla(SCI_GETCHARAT, (unsigned long)(pos - 1), (long)0);
        if (isBrace(ch)) bracePos = pos - 1;
    }

    if (bracePos < 0) return;

    int matchPos = (int)SendScintilla(SCI_BRACEMATCH, (unsigned long)bracePos, (long)0);
    if (matchPos < 0) {
        SendScintilla(SCI_BRACEBADLIGHT, (unsigned long)bracePos);
        return;
    }

    // Move caret PAST the matching brace so the next Ctrl+B press finds it
    // (SCI_GETCHARAT at new caret position returns the brace we just moved to,
    // because caret lands immediately AFTER it).
    SendScintilla(SCI_GOTOPOS, (unsigned long)(matchPos + 1));
    ensureLineVisible((int)SendScintilla(SCI_LINEFROMPOSITION,
                                         (unsigned long)matchPos, (long)0));

    // Re-apply the visual brace highlight AFTER the goto (cursor-moved slot
    // clears it; we want it visible on the destination brace).
    SendScintilla(SCI_BRACEHIGHLIGHT, (unsigned long)bracePos, (long)matchPos);
}

void Editor::updateGitGutter() {
    // v0.1.91 — Visual painting moved to manual change-history tracking
    // (onScintillaModified / onSavePointReached / onSavePointLeft below).
    // Orange strip on the margin for modified-since-open lines, green
    // strip after save.
    //
    // The function is kept as a no-op because several call sites
    // (mainwindow save/load hooks, edit-event hooks) still call it. The
    // stage-from-gutter popup remains wired through onMarginClicked →
    // GitGutter::hunksForFile, so the repo-aware click action is unchanged.
}

// ─── Manual change-history (margin-3 strip) ──────────────────────────────
//
// Why manual: Scintilla v5.3+ has SCI_SETCHANGEHISTORY but the QScintilla
// 2.14.1 build distributed by Ubuntu 24.04 was compiled without the feature
// (verified via SCI_GETCHANGEHISTORY round-tripping 0 for any input). We
// reproduce the same UX by listening to Scintilla's raw SCN_MODIFIED and
// SCN_SAVEPOINT* notifications and toggling marker 22 (saved-since-open,
// green) / marker 23 (modified-since-save, orange) per line ourselves.
//
// Marker IDs match what setupEditor() defined and what the margin-3 mask
// permits. m_loadingFile gates the wholesale setText() in loadFile() so we
// don't paint every line orange on file open.

void Editor::onScintillaModified(int position, int modificationType,
                                  const char *text, int length, int linesAdded,
                                  int line, int /*foldLevelNow*/,
                                  int /*foldLevelPrev*/, int /*token*/,
                                  int /*annotationLinesAdded*/) {
    Q_UNUSED(text);
    Q_UNUSED(length);
    if (m_loadingFile) return;

    // Bits we care about: SC_MOD_INSERTTEXT (0x01) and SC_MOD_DELETETEXT
    // (0x02). Skip pure style / margin / fold / line-state events.
    constexpr int kInsert = 0x01;
    constexpr int kDelete = 0x02;
    if ((modificationType & (kInsert | kDelete)) == 0) return;

    // Bulk insert (programmatic setText / giant paste) — per-line tracking
    // would issue ~4 Scintilla calls per line; reset history wholesale.
    constexpr int kBulkLineThreshold = 1000;
    if (linesAdded > kBulkLineThreshold) {
        m_modifiedLines.clear();
        m_savedLines.clear();
        markerDeleteAll(22);
        markerDeleteAll(23);
        emit changeHistoryUpdated();
        return;
    }

    // Compute the first line affected. SCN_MODIFIED supplies `line` but
    // some bindings forward 0 for single-line edits — fall back to
    // recomputing from position.
    int startLine = line;
    if (startLine <= 0) {
        startLine = static_cast<int>(SendScintilla(SCI_LINEFROMPOSITION,
                                                   (unsigned long)position,
                                                   (long)0));
    }

    // Affected line span: startLine .. startLine + max(0, linesAdded).
    // For a single-line edit linesAdded == 0 → just startLine.
    const int spanEnd = startLine + (linesAdded > 0 ? linesAdded : 0);

    for (int ln = startLine; ln <= spanEnd; ++ln) {
        if (ln < 0 || ln >= lines()) continue;
        m_modifiedLines.insert(ln);
        m_savedLines.remove(ln);
        // Promote: line was previously "saved" (green) but is now edited
        // again — remove green, add orange.
        markerDelete(ln, 22);
        markerAdd(ln, 23);
    }
    emit changeHistoryUpdated();
}

void Editor::setJournalBase(const JournalBase &base) {
    m_journalBase = base;
    m_journalBaseStamp = m_editStamp;
}

void Editor::notifyJournalReplaced(const char *utf8, qint64 len, bool modified) {
    m_lastChangeUndoRedo = false;
    if (m_journal) m_journal->replaced(utf8, len, modified);
}

void Editor::onSavePointReached() {
    settleChange();  // an undo back to the save point: its last step
    // A save point that whoever set it did not describe (setModified(false)
    // on some other text) is a text nothing outside the buffer holds. Undo
    // and redo arrive back at the one described last.
    if (m_editStamp != m_journalBaseStamp && !m_lastChangeUndoRedo)
        m_journalBase.kind = JournalBase::Unknown;
    if (m_journal) m_journal->savePointReached();
    // File-on-disk matches the buffer. Flip every orange-marked line to
    // green to indicate "this line WAS edited, and that edit is now saved".
    if (m_loadingFile) {
        // Save-point during load is the post-setText() setModified(false)
        // call — not a user save. Don't flip anything, just clear state.
        m_modifiedLines.clear();
        m_savedLines.clear();
        markerDeleteAll(22);
        markerDeleteAll(23);
        emit changeHistoryUpdated();
        return;
    }
    // BELT: every orange marker becomes green on save, regardless of
    // whether m_modifiedLines is in sync (which it might not be if a
    // modification arrived through a code path that bypassed our
    // SCN_MODIFIED handler — e.g. setText() outside loadFile()).
    markerDeleteAll(23);
    // BRACES: paint green on every line we know was edited.
    for (int ln : m_modifiedLines) {
        if (ln < 0 || ln >= lines()) continue;
        markerAdd(ln, 22);
        m_savedLines.insert(ln);
    }
    m_modifiedLines.clear();
    emit changeHistoryUpdated();
    // Force a margin repaint. Some X11 / compositor combinations don't
    // synthesise a paint event purely from markerDelete/markerAdd state
    // changes — the buffer is correct, but the user keeps seeing the
    // stale pixel until the next scroll or click.
    update();
}

void Editor::onSavePointLeft() {
    // Buffer diverged from disk again. Nothing to do — subsequent
    // onScintillaModified() calls will paint orange on the edited lines.
}
