// SPDX-License-Identifier: GPL-3.0-or-later

#include "typing_composer.h"
#include "text_commit.h"
#include "typing_flush.h"

#include <QAbstractScrollArea>
#include <QApplication>
#include <QComboBox>
#include <QFontDatabase>
#include <QInputMethodEvent>
#include <QKeyEvent>
#include <QLineEdit>
#include <QMouseEvent>
#include <QPainter>
#include <QPlainTextEdit>
#include <QScreen>
#include <QTextBlock>
#include <QTextCursor>
#include <QTextDocument>
#include <QTextEdit>
#include <QTimer>

#include <Qsci/qscilexer.h>
#include <Qsci/qsciscintilla.h>

namespace {

constexpr int kMaxCandidates = 8;

QColor fromBgr(long bgr) {
    return QColor(int(bgr & 0xFF), int((bgr >> 8) & 0xFF), int((bgr >> 16) & 0xFF));
}

QColor mix(const QColor &a, const QColor &b, qreal t) {
    return QColor::fromRgbF(a.redF() + (b.redF() - a.redF()) * t,
                            a.greenF() + (b.greenF() - a.greenF()) * t,
                            a.blueF() + (b.blueF() - a.blueF()) * t);
}

// Bytes [from, to) of the document, copied. Not SCI_GETRANGEPOINTER: SendScintilla
// returns a long, which on Windows is 32 bits and cuts the pointer in half.
QByteArray documentBytes(QsciScintilla *ed, long from, long to) {
    QByteArray buf;
    if (to <= from) return buf;
    buf.resize(int(to - from) + 1);
    ed->SendScintilla(QsciScintillaBase::SCI_GETTEXTRANGE, from, to, buf.data());
    buf.chop(1);
    return buf;
}

bool isAsciiLetter(QChar c) {
    const ushort u = c.unicode();
    return (u >= 'a' && u <= 'z') || (u >= 'A' && u <= 'Z');
}

bool isAsciiPrintable(QChar c) { return c.unicode() >= 0x20 && c.unicode() < 0x7F; }

bool isModifierKey(int key) {
    switch (key) {
    case Qt::Key_Shift:
    case Qt::Key_Control:
    case Qt::Key_Alt:
    case Qt::Key_AltGr:
    case Qt::Key_Meta:
    case Qt::Key_Super_L:
    case Qt::Key_Super_R:
    case Qt::Key_Hyper_L:
    case Qt::Key_Hyper_R:
    case Qt::Key_CapsLock:
    case Qt::Key_NumLock:
    case Qt::Key_ScrollLock:
    case Qt::Key_Mode_switch:
        return true;
    default:
        return false;
    }
}

// Lexers for prose: composing is allowed everywhere in them.
bool isProseLexer(const QString &lang) {
    return lang == QLatin1String("Plain Text") || lang == QLatin1String("Markdown") ||
           lang == QLatin1String("CSV");
}

bool has(const QString &d, const char *word) { return d.contains(QLatin1String(word)); }

// A TeX comment: an unescaped % earlier on the line.
bool inTexComment(const QString &line) {
    for (int i = 0; i < line.size(); ++i)
        if (line.at(i) == QLatin1Char('%') && (i == 0 || line.at(i - 1) != QLatin1Char('\\'))) return true;
    return false;
}

bool isQuote(QChar c) { return c == QLatin1Char('"') || c == QLatin1Char('\''); }

// Whether `text` leaves a `q` quote open: one after a space or a bracket opens, one after a
// letter and before a space or the end closes (an apostrophe inside a word does neither).
bool quoteOpenIn(const QString &text, QChar q) {
    int open = 0;
    for (int i = 0; i < text.size(); ++i) {
        if (text.at(i) != q) continue;
        const QChar before = i > 0 ? text.at(i - 1) : QLatin1Char(' ');
        const QChar after = i + 1 < text.size() ? text.at(i + 1) : QLatin1Char(' ');
        if (before.isSpace() || QStringLiteral("([{<").contains(before))
            ++open;
        else if (open > 0 && !after.isLetterOrNumber())
            --open;
    }
    return open > 0;
}

// Inside a {% %} or {{ }} tag of a Jinja, Twig or Liquid template, just before `caret`.
bool inTemplateTag(QsciScintilla *ed, long caret) {
    const QByteArray text = documentBytes(ed, qMax(0L, caret - 4000), caret);
    const int open = qMax(text.lastIndexOf("{%"), text.lastIndexOf("{{"));
    const int close = qMax(text.lastIndexOf("%}"), text.lastIndexOf("}}"));
    return open >= 0 && open > close;
}

// String-like styles: a run of one ends at its closing quote.
bool isStringStyle(const QString &d) {
    return has(d, "string") || has(d, "char") || has(d, "literal") || has(d, "heredoc") ||
           has(d, "verbatim");
}

// A run of `style` ending at `last` that starts and ends with the same quote is closed.
bool closedQuoteRun(QsciScintilla *ed, long last) {
    auto at = [ed](long p) { return char(ed->SendScintilla(QsciScintillaBase::SCI_GETCHARAT, p)); };
    auto styleAt = [ed](long p) { return ed->SendScintilla(QsciScintillaBase::SCI_GETSTYLEAT, p); };
    const char q = at(last);
    if (q != '"' && q != '\'' && q != '`') return false;
    if (last > 0 && at(last - 1) == '\\') return false;
    const long style = styleAt(last);
    long first = last;
    while (first > 0 && styleAt(first - 1) == style && at(first - 1) != '\n') --first;
    return first < last && at(first) == q;
}

}  // namespace

bool TypingComposer::composesInStyle(QsciLexer *lexer, int style) {
    const QString d = lexer->description(style).toLower();
    if (d.isEmpty()) return false;
    // Commands a shell runs, regexes, variables in strings, markers and keyword styles.
    static const char *const notProse[] = {
        "backtick", "command", "(qx", "%x", "(qr", "%r", "interpolated", "variable", "functions",
        "marker", "in a tag", "user-defined literal", "bad string", "base85", "hexadecimal",
        "immediately evaluated", "pre-char", "delimiter"};
    for (const char *w : notProse)
        if (has(d, w)) return false;
    if (d == QLatin1String("message string") || d == QLatin1String("message context")) return false;
    // "col" is an identifier in T-SQL, PostgreSQL and ANSI SQL.
    if (QLatin1String(lexer->language()) == QLatin1String("SQL") && has(d, "double-quoted")) return false;
    if (QLatin1String(lexer->language()) == QLatin1String("PostScript") && d == QLatin1String("literal"))
        return false;
    // Text between HTML/XML tags, here-document bodies.
    if (d == QLatin1String("html default") || has(d, "here document")) return true;
    return has(d, "comment") || isStringStyle(d) || has(d, "text");
}

namespace {

}  // namespace

// The candidate list at the caret: a tool-tip window that never takes focus.
class TypingPopup : public QWidget {
public:
    std::function<void(int)> picked;

    TypingPopup()
        : QWidget(nullptr, Qt::ToolTip | Qt::FramelessWindowHint | Qt::WindowDoesNotAcceptFocus) {
        setAttribute(Qt::WA_ShowWithoutActivating);
        setAttribute(Qt::WA_TranslucentBackground, false);
        setFocusPolicy(Qt::NoFocus);
        setObjectName(QStringLiteral("typingPopup"));
        setMouseTracking(true);
    }

    void setContent(const QString &buffer, const QStringList &cands, int selected) {
        m_buffer = buffer;
        m_cands = cands;
        m_selected = selected;
        relayout();
        update();
    }

    void setColors(const QColor &bg, const QColor &fg) {
        m_bg = bg;
        m_fg = fg;
        update();
    }

    int rowAt(const QPoint &p) const {
        const int y = p.y() - headerHeight();
        if (y < 0) return -1;
        const int row = y / rowHeight();
        return row < m_cands.size() ? row : -1;
    }

    QRect rowRect(int i) const { return QRect(0, headerHeight() + i * rowHeight(), width(), rowHeight()); }

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing, false);
        const QColor accent(0xCC, 0x78, 0x5C);
        const QColor muted = mix(m_bg, m_fg, 0.62);
        const QColor line = mix(m_bg, m_fg, 0.18);
        const QColor band = mix(m_bg, m_fg, 0.05);
        p.fillRect(rect(), m_bg);

        // Header: what the user typed.
        const QRect head(0, 0, width(), headerHeight());
        p.fillRect(head, band);
        p.setPen(line);
        p.drawLine(head.bottomLeft(), head.bottomRight());
        p.setFont(uiFont());
        p.setPen(muted);
        const QRect headText = head.adjusted(12, 0, -12, 0);
        p.drawText(headText, Qt::AlignLeft | Qt::AlignVCenter, typingLabel());
        p.setFont(monoFont());
        p.setPen(m_fg);
        p.drawText(headText, Qt::AlignRight | Qt::AlignVCenter, m_buffer);

        // Candidates.
        for (int i = 0; i < m_cands.size(); ++i) {
            const QRect r = rowRect(i);
            if (i == m_selected) {
                p.fillRect(r, mix(m_bg, accent, 0.22));
                p.fillRect(QRect(r.left(), r.top(), 3, r.height()), accent);
            }
            p.setFont(uiFont());
            p.setPen(muted);
            p.drawText(QRect(r.left() + 12, r.top(), 18, r.height()), Qt::AlignLeft | Qt::AlignVCenter,
                       QString::number(i + 1));
            p.setFont(candidateFont());
            p.setPen(m_fg);
            p.drawText(r.adjusted(36, 0, -12, 0), Qt::AlignLeft | Qt::AlignVCenter, m_cands.at(i));
        }

        // Footer: the keys.
        const QRect foot(0, height() - footerHeight(), width(), footerHeight());
        p.setPen(line);
        p.drawLine(foot.topLeft(), foot.topRight());
        p.setFont(hintFont());
        p.setPen(muted);
        p.drawText(foot.adjusted(12, 0, -12, 0), Qt::AlignLeft | Qt::AlignVCenter, hintLabel());

        p.setPen(mix(m_bg, m_fg, 0.32));
        p.setBrush(Qt::NoBrush);
        p.drawRect(rect().adjusted(0, 0, -1, -1));
    }

    void mouseMoveEvent(QMouseEvent *e) override {
        const int row = rowAt(e->pos());
        setCursor(row >= 0 ? Qt::PointingHandCursor : Qt::ArrowCursor);
    }

    void mousePressEvent(QMouseEvent *e) override {
        const int row = rowAt(e->pos());
        if (row >= 0 && picked) picked(row);
        e->accept();
    }

private:
    static QString typingLabel() {
        //: Typing popup header, followed by the Latin letters typed so far.
        return QCoreApplication::translate("TypingComposer", "You are typing:");
    }
    static QString hintLabel() {
        //: Typing popup footer: the keys that choose a candidate.
        return QCoreApplication::translate("TypingComposer",
                                           "Space: pick  ·  Up/Down: choose  ·  Esc: keep Latin");
    }
    QFont uiFont() const {
        QFont f = QApplication::font();
        return f;
    }
    QFont hintFont() const {
        QFont f = QApplication::font();
        f.setPointSizeF(qMax(7.0, f.pointSizeF() * 0.9));
        return f;
    }
    QFont monoFont() const {
        QFont f = QFontDatabase::systemFont(QFontDatabase::FixedFont);
        f.setPointSizeF(QApplication::font().pointSizeF());
        return f;
    }
    QFont candidateFont() const {
        QFont f = QApplication::font();
        f.setPointSizeF(f.pointSizeF() * 1.35);
        return f;
    }
    int headerHeight() const { return QFontMetrics(uiFont()).height() + 12; }
    int footerHeight() const { return QFontMetrics(hintFont()).height() + 10; }
    int rowHeight() const { return QFontMetrics(candidateFont()).height() + 8; }

    void relayout() {
        const QFontMetrics cand(candidateFont());
        int w = QFontMetrics(uiFont()).horizontalAdvance(typingLabel()) +
                QFontMetrics(monoFont()).horizontalAdvance(m_buffer) + 40;
        w = qMax(w, QFontMetrics(hintFont()).horizontalAdvance(hintLabel()) + 24);
        for (const QString &c : qAsConst(m_cands)) w = qMax(w, cand.horizontalAdvance(c) + 60);
        setFixedSize(qMax(w, 240), headerHeight() + int(m_cands.size()) * rowHeight() + footerHeight());
    }

    QString m_buffer;
    QStringList m_cands;
    int m_selected = 0;
    QColor m_bg = Qt::white;
    QColor m_fg = Qt::black;
};

static QList<TypingComposer *> &allComposers() {
    static QList<TypingComposer *> list;
    return list;
}

TypingComposer::TypingComposer(Converter convert, QObject *parent)
    : QObject(parent), m_convert(std::move(convert)) {
    allComposers().append(this);
    NpTypingFlush::hook() = [](QObject *w) {
        for (TypingComposer *c : allComposers())
            if (!w || c->m_target == w) c->commitPending();
    };
}

TypingComposer::~TypingComposer() {
    allComposers().removeAll(this);
    delete m_popup;
}

QWidget *TypingComposer::popup() const { return m_popup; }

QRect TypingComposer::candidateRect(int index) const {
    return m_popup && index >= 0 && index < m_candidates.size() ? m_popup->rowRect(index) : QRect();
}

void TypingComposer::attach(QWidget *w) {
    if (!w || m_attached.contains(w)) return;
    m_attached.insert(w);
    w->installEventFilter(this);
    if (auto *area = qobject_cast<QAbstractScrollArea *>(w)) area->viewport()->installEventFilter(this);
    // An editable combo takes the keys and hands them to its line edit unfiltered.
    if (auto *combo = qobject_cast<QComboBox *>(w->parentWidget()))
        if (combo->lineEdit() == w) combo->installEventFilter(this);
    connect(w, &QObject::destroyed, this, [this, w]() {
        m_attached.remove(w);
        m_userChoice.remove(w);
    });
}

bool TypingComposer::isAttached(QWidget *w) const { return m_attached.contains(w); }

bool TypingComposer::isAutomaticFor(QWidget *w) const {
    return w && m_autoPolicy && m_autoPolicy(w).has_value();
}

bool TypingComposer::isEnabledFor(QWidget *w) const {
    if (w && m_autoPolicy) {
        if (const std::optional<bool> automatic = m_autoPolicy(w)) {
            const auto it = m_userChoice.constFind(w);
            return it != m_userChoice.cend() ? it.value() : *automatic;
        }
    }
    return m_enabled;
}

void TypingComposer::setEnabledFor(QWidget *w, bool on) {
    if (!isAutomaticFor(w)) {
        setEnabled(on);
        return;
    }
    if (!on && w == m_target) commitPending();
    const bool was = isEnabledFor(w);
    m_userChoice.insert(w, on);
    if (was != on) emit enabledChanged(on);
}

void TypingComposer::setEnabled(bool on) {
    if (on == m_enabled) return;
    if (!on) commitPending();
    m_enabled = on;
    emit enabledChanged(on);
}

void TypingComposer::setScheme(const QString &scheme) {
    if (scheme == m_scheme) return;
    commitPending();
    m_scheme = scheme;
}

void TypingComposer::commitPending() {
    if (!isComposing()) return;
    commit(m_candidates.value(m_selected, m_buffer), nullptr);
}

QString TypingComposer::editorTextBeforeCaret(QsciScintilla *ed) {
    const long caret = ed->SendScintilla(QsciScintillaBase::SCI_GETCURRENTPOS);
    const long line = ed->SendScintilla(QsciScintillaBase::SCI_LINEFROMPOSITION, caret);
    const long from =
        qMax(ed->SendScintilla(QsciScintillaBase::SCI_POSITIONFROMLINE, line), caret - 4000);
    const QByteArray text = documentBytes(ed, from, caret);
    int skip = 0;  // start on a whole UTF-8 character
    while (skip < text.size() && (uchar(text.at(skip)) & 0xC0) == 0x80) ++skip;
    return QString::fromUtf8(text.constData() + skip, text.size() - skip);
}

bool TypingComposer::composeAllowedAt(QsciScintilla *ed) {
    QsciLexer *lexer = ed ? ed->lexer() : nullptr;
    if (!lexer || isProseLexer(QString::fromLatin1(lexer->language()))) return true;
    const long caret = ed->SendScintilla(QsciScintillaBase::SCI_GETCURRENTPOS);
    const long length = ed->SendScintilla(QsciScintillaBase::SCI_GETLENGTH);
    // Restyle the caret's line from its start: a pass that ended at the file end leaves stale styles.
    const long line = ed->SendScintilla(QsciScintillaBase::SCI_LINEFROMPOSITION, caret);
    const long lineStart = ed->SendScintilla(QsciScintillaBase::SCI_POSITIONFROMLINE, line);
    const long lineEnd = ed->SendScintilla(QsciScintillaBase::SCI_GETLINEENDPOSITION, line);
    const long endStyled = ed->SendScintilla(QsciScintillaBase::SCI_GETENDSTYLED);
    if (lineEnd - lineStart <= 8192)
        ed->SendScintilla(QsciScintillaBase::SCI_COLOURISE, lineStart, lineEnd);
    else if (endStyled <= caret)
        ed->SendScintilla(QsciScintillaBase::SCI_COLOURISE, endStyled, qMin(length, caret + 1));
    auto styleAt = [ed](long pos) { return int(ed->SendScintilla(QsciScintillaBase::SCI_GETSTYLEAT, pos)); };
    if (caret == 0) return length > 0 && composesInStyle(lexer, styleAt(0));
    const QLatin1String lang(lexer->language());
    if ((lang == QLatin1String("Jinja") || lang == QLatin1String("Twig") || lang == QLatin1String("Liquid")) &&
        inTemplateTag(ed, caret))
        return false;
    if (lang == QLatin1String("TeX") && inTexComment(editorTextBeforeCaret(ed))) return true;
    // Letters after a backslash are a command or an escape (\section, \n), never a word.
    long run = caret;
    auto charAt = [ed](long p) { return char(ed->SendScintilla(QsciScintillaBase::SCI_GETCHARAT, p)); };
    while (run > 0 && QChar::fromLatin1(charAt(run - 1)).isLetter()) --run;
    if (run > 0 && charAt(run - 1) == '\\') return false;
    const int prev = styleAt(caret - 1);
    if (!composesInStyle(lexer, prev)) return false;
    const QString d = lexer->description(prev).toLower();
    const bool comment = has(d, "comment"), string = !comment && isStringStyle(d);
    if (!comment && !string) return true;  // prose text runs up to the next tag or command
    // At a line end or the end of the file a string counts only while open; a comment always.
    const char next = caret < length ? char(ed->SendScintilla(QsciScintillaBase::SCI_GETCHARAT, caret)) : '\n';
    if (next == '\n' || next == '\r')
        return comment || has(d, "unclosed") || !closedQuoteRun(ed, caret - 1);
    // Mid-line: still inside only if the next character is too (not after a closing quote or */).
    return composesInStyle(lexer, styleAt(caret));
}

QWidget *TypingComposer::ownerOf(QObject *obj) const {
    auto *w = qobject_cast<QWidget *>(obj);
    if (!w) return nullptr;
    if (m_attached.contains(w)) return w;
    if (auto *combo = qobject_cast<QComboBox *>(w))
        if (QLineEdit *le = combo->lineEdit(); le && m_attached.contains(le)) return le;
    QWidget *parent = w->parentWidget();
    return parent && m_attached.contains(parent) ? parent : nullptr;
}

bool TypingComposer::eventFilter(QObject *obj, QEvent *ev) {
    switch (ev->type()) {
    case QEvent::ShortcutOverride:
    case QEvent::KeyPress:
    case QEvent::InputMethod:
    case QEvent::MouseButtonPress:
    case QEvent::MouseButtonDblClick:
    case QEvent::FocusOut:
    case QEvent::Hide:
    case QEvent::Resize:
    case QEvent::Move:
    case QEvent::Wheel:
        break;
    default:
        return false;  // before the policy below: paint events come by the thousand
    }
    if ((!m_enabled && !m_autoPolicy) || m_reentry || NpTextCommit::inProgress()) return false;
    QWidget *w = ownerOf(obj);
    if (!w) return false;
    if (!isEnabledFor(w)) {
        if (w == m_target) commitPending();  // turned off here since the word began
        return false;
    }
    const bool onWidget = obj == w || (obj == w->parentWidget() && qobject_cast<QComboBox *>(obj));
    switch (ev->type()) {
    case QEvent::ShortcutOverride: {
        if (!isComposing() || !onWidget) return false;
        auto *ke = static_cast<QKeyEvent *>(ev);
        const Qt::KeyboardModifiers cmd =
            ke->modifiers() & (Qt::ControlModifier | Qt::AltModifier | Qt::MetaModifier);
        if (cmd || (ke->key() >= Qt::Key_F1 && ke->key() <= Qt::Key_F35)) {
            commitPending();  // the shortcut then runs on the committed text
            return false;
        }
        ke->accept();  // Esc, Enter, Backspace, arrows, letters: the composer's keys
        return true;
    }
    case QEvent::KeyPress:
        return onWidget && handleKey(w, static_cast<QKeyEvent *>(ev));
    case QEvent::InputMethod:
        // An OS input method's text goes straight to the widget.
        if (onWidget) commitPending();
        return false;
    case QEvent::MouseButtonPress:
    case QEvent::MouseButtonDblClick:
    case QEvent::FocusOut:
    case QEvent::Hide:
        if (w == m_target) commitPending();
        return false;
    case QEvent::Resize:
    case QEvent::Move:
    case QEvent::Wheel:
        if (w == m_target && isComposing())
            QTimer::singleShot(0, this, [this]() { placePopup(); });
        return false;
    default:
        return false;
    }
}

bool TypingComposer::handleKey(QWidget *w, QKeyEvent *ke) {
    const int key = ke->key();
    if (isModifierKey(key)) return false;
    const Qt::KeyboardModifiers cmd =
        ke->modifiers() & (Qt::ControlModifier | Qt::AltModifier | Qt::MetaModifier);
    const QString text = ke->text();
    const bool oneAscii = text.size() == 1 && isAsciiPrintable(text.at(0));

    if (!isComposing() || w != m_target) {
        if (isComposing()) commitPending();
        if (cmd || !oneAscii || text == QLatin1String(" ")) return false;
        if (!startsComposition(w, text)) return false;
        startOrAppend(w, text);
        return true;
    }

    if (cmd) {
        commitPending();
        return false;
    }
    switch (key) {
    case Qt::Key_Backspace:
        m_buffer.chop(1);
        if (m_buffer.isEmpty())
            cancel();
        else
            refresh();
        return true;
    case Qt::Key_Escape:
        commit(m_buffer, nullptr);
        return true;
    case Qt::Key_Return:
    case Qt::Key_Enter:
        commit(m_candidates.value(m_selected, m_buffer), nullptr, true);
        return true;
    case Qt::Key_Up:
        select(m_selected - 1);
        return true;
    case Qt::Key_Down:
        select(m_selected + 1);
        return true;
    default:
        break;
    }
    if (oneAscii && (isAsciiLetter(text.at(0)) ||
                     (text != QLatin1String(" ") && joinsBuffer(text)))) {
        startOrAppend(w, text);
        return true;
    }
    if (!text.isEmpty() && text.at(0).isPrint()) {
        // Space, punctuation, other text: the word, then the key, as one step.
        commit(m_candidates.value(m_selected, m_buffer), ke);
        return true;
    }
    // Navigation, Tab, Delete: the word, then the key as usual.
    commitPending();
    return false;
}

bool TypingComposer::startsComposition(QWidget *w, const QString &text) const {
    if (!w->isEnabled()) return false;
    if (auto *le = qobject_cast<QLineEdit *>(w)) {
        if (le->isReadOnly() || le->echoMode() != QLineEdit::Normal) return false;
    } else if (auto *pe = qobject_cast<QPlainTextEdit *>(w)) {
        if (pe->isReadOnly()) return false;
    } else if (auto *te = qobject_cast<QTextEdit *>(w)) {
        if (te->isReadOnly()) return false;
    } else if (auto *ed = qobject_cast<QsciScintilla *>(w)) {
        if (ed->isReadOnly() || !composeAllowedAt(ed)) return false;
    } else {
        return false;
    }
    // A letter always composes; a digit or a sign only when the scheme
    // changes it (Hindi digits, a Devanagari danda).
    if (isAsciiLetter(text.at(0)) || best(text) != text) return true;
    // An opening quote the scheme reads in words starts one, so the engine sees "Auto".
    return (text == QLatin1String("\"") || text == QLatin1String("'")) && m_wordChars.contains(text);
}

QString TypingComposer::best(const QString &input) const {
    const QStringList c = m_convert ? m_convert(m_scheme, input, m_nativeDigits) : QStringList();
    return c.isEmpty() ? input : c.first();
}

bool TypingComposer::joinsBuffer(const QString &text) const {
    // The scheme's word characters join the word; without a list, a sign the conversion changes does.
    if (!m_wordChars.isEmpty()) return m_wordChars.contains(text);
    return best(m_buffer + text) != best(m_buffer) + text;
}

void TypingComposer::startOrAppend(QWidget *w, const QString &text) {
    if (!isComposing()) {
        m_target = w;
        if (auto *ed = qobject_cast<QsciScintilla *>(w))
            if (ed->SendScintilla(QsciScintillaBase::SCI_AUTOCACTIVE))
                ed->SendScintilla(QsciScintillaBase::SCI_AUTOCCANCEL);
        watchTarget(w);
    }
    m_buffer += text;
    refresh();
}

// The letters wait outside the widget; anything else that changes its text
// (clear, setText, undo, an edit by code or by an AI tool) ends the word unwritten.
void TypingComposer::watchTarget(QWidget *w) {
    auto dropped = [this]() {
        if (!m_reentry && isComposing()) cancel();
    };
    if (auto *le = qobject_cast<QLineEdit *>(w)) {
        m_watch << connect(le, &QLineEdit::textChanged, this, dropped);
    } else if (auto *ed = qobject_cast<QsciScintilla *>(w)) {
        // A big document's editor may still owe textChanged for a change
        // made before the word started (Editor::settleChange()): paid first.
        if (ed->metaObject()->indexOfMethod("settleChange()") >= 0)
            QMetaObject::invokeMethod(ed, "settleChange", Qt::DirectConnection);
        m_watch << connect(ed, &QsciScintilla::textChanged, this, dropped);
    } else {
        QTextDocument *doc = nullptr;
        if (auto *pe = qobject_cast<QPlainTextEdit *>(w)) doc = pe->document();
        else if (auto *te = qobject_cast<QTextEdit *>(w)) doc = te->document();
        if (doc) {
            // contentsChanged also fires for formatting (a highlighter): compare the text.
            m_snapshot = doc->toPlainText();
            m_watch << connect(doc, &QTextDocument::contentsChanged, this, [this, doc, dropped]() {
                if (doc->toPlainText() != m_snapshot) dropped();
            });
        }
    }
    m_watch << connect(w, &QObject::destroyed, this, [this]() { cancel(); });
}

QString TypingComposer::lineBeforeCaret() const {
    QWidget *w = m_target;
    if (auto *ed = qobject_cast<QsciScintilla *>(w)) return editorTextBeforeCaret(ed);
    if (auto *le = qobject_cast<QLineEdit *>(w)) return le->text().left(le->cursorPosition());
    if (auto *pe = qobject_cast<QPlainTextEdit *>(w))
        return pe->textCursor().block().text().left(pe->textCursor().positionInBlock());
    if (auto *te = qobject_cast<QTextEdit *>(w))
        return te->textCursor().block().text().left(te->textCursor().positionInBlock());
    return QString();
}

void TypingComposer::refresh() {
    // Quotes around the word stay quotes: an opening one at its start, and a final one that
    // closes it or a quote opened earlier on the line ("sehr scho"n" -> "sehr schön").
    QString lead, core = m_buffer, trail;
    if (core.size() > 1 && isQuote(core.at(0)) && m_wordChars.contains(core.at(0))) {
        lead = core.left(1);
        core.remove(0, 1);
    }
    if (core.size() > 1 && isQuote(core.back()) &&
        (lead == QString(core.back()) || (lead.isEmpty() && quoteOpenIn(lineBeforeCaret(), core.back())))) {
        trail = core.right(1);
        core.chop(1);
    }
    QStringList c = m_convert ? m_convert(m_scheme, core, m_nativeDigits) : QStringList();
    c.removeAll(QString());
    c.removeDuplicates();
    for (QString &one : c) one = lead + one + trail;
    // A final " that closes nothing stays a quote first, like a final comma.
    if (trail.isEmpty() && core.size() > 1 && core.endsWith(QLatin1Char('"'))) {
        c.removeAll(m_buffer);
        c.prepend(m_buffer);
    }
    if (c.isEmpty()) c << m_buffer;
    m_candidates = c.mid(0, kMaxCandidates);
    m_selected = 0;
    if (!m_popup) {
        m_popup = new TypingPopup;
        m_popup->picked = [this](int row) {
            if (row >= 0 && row < m_candidates.size()) commit(m_candidates.at(row), nullptr, true);
        };
    }
    m_popup->setContent(m_buffer, m_candidates, m_selected);
    placePopup();
}

void TypingComposer::select(int index) {
    if (m_candidates.isEmpty()) return;
    const int n = int(m_candidates.size());
    m_selected = (index % n + n) % n;
    if (m_popup) m_popup->setContent(m_buffer, m_candidates, m_selected);
}

void TypingComposer::placePopup() {
    QWidget *w = m_target;
    if (!m_popup || !w || !isComposing()) return;
    QColor bg = w->palette().color(QPalette::Base);
    QColor fg = w->palette().color(QPalette::Text);
    QRect caret;  // global
    if (auto *ed = qobject_cast<QsciScintilla *>(w)) {
        const long pos = ed->SendScintilla(QsciScintillaBase::SCI_GETCURRENTPOS);
        // The colours the editor paints at the caret (a lexer may leave STYLE_DEFAULT black).
        const long style = pos > 0 ? ed->SendScintilla(QsciScintillaBase::SCI_GETSTYLEAT, pos - 1) : 0L;
        bg = fromBgr(ed->SendScintilla(QsciScintillaBase::SCI_STYLEGETBACK, style));
        fg = fromBgr(ed->SendScintilla(QsciScintillaBase::SCI_STYLEGETFORE, style));
        const long line = ed->SendScintilla(QsciScintillaBase::SCI_LINEFROMPOSITION, pos);
        const int x = int(ed->SendScintilla(QsciScintillaBase::SCI_POINTXFROMPOSITION, 0L, pos));
        const int y = int(ed->SendScintilla(QsciScintillaBase::SCI_POINTYFROMPOSITION, 0L, pos));
        const int h = int(ed->SendScintilla(QsciScintillaBase::SCI_TEXTHEIGHT, line));
        caret = QRect(ed->viewport()->mapToGlobal(QPoint(x, y)), QSize(1, h));
    } else {
        const QRect r = w->inputMethodQuery(Qt::ImCursorRectangle).toRect();
        caret = QRect(w->mapToGlobal(r.topLeft()), r.size().expandedTo(QSize(1, w->fontMetrics().height())));
    }
    m_popup->setColors(bg, fg);
    QPoint at(caret.left(), caret.bottom() + 4);
    QScreen *screen = QGuiApplication::screenAt(caret.center());
    if (!screen) screen = w->screen();
    if (screen) {
        const QRect avail = screen->availableGeometry();
        if (at.y() + m_popup->height() > avail.bottom())
            at.setY(caret.top() - m_popup->height() - 4);
        at.setX(qBound(avail.left(), at.x(), qMax(avail.left(), avail.right() - m_popup->width())));
        at.setY(qMax(avail.top(), at.y()));
    }
    m_popup->move(at);
    if (!m_popup->isVisible()) m_popup->show();
    m_popup->raise();
}

void TypingComposer::cancel() {
    for (const QMetaObject::Connection &c : qAsConst(m_watch)) disconnect(c);
    m_watch.clear();
    m_snapshot.clear();
    m_buffer.clear();
    m_candidates.clear();
    m_selected = 0;
    if (m_popup) m_popup->hide();
}

void TypingComposer::commit(QString word, QKeyEvent *trailing, bool picked) {
    QPointer<QWidget> w = m_target;
    const QString typed = m_buffer;
    cancel();
    if (!w) return;
    m_reentry = true;
    ++NpTypingFlush::committing();
    // The word was typed while the widget was writable: it lands even if it was locked since.
    auto *ed = qobject_cast<QsciScintilla *>(w.data());
    auto *le = qobject_cast<QLineEdit *>(w.data());
    if (ed) {
        ed->beginUndoAction();
        const bool locked = ed->isReadOnly();
        if (locked) ed->SendScintilla(QsciScintillaBase::SCI_SETREADONLY, 0L);
        NpTextCommit::commit(ed, word);
        if (locked) ed->SendScintilla(QsciScintillaBase::SCI_SETREADONLY, 1L);
    } else if (!word.isEmpty()) {
        const bool locked = le && le->isReadOnly();
        if (locked) le->setReadOnly(false);
        QInputMethodEvent ime;
        ime.setCommitString(word);
        QCoreApplication::sendEvent(w, &ime);
        if (locked) le->setReadOnly(true);
    }
    if (trailing && w) {
        QKeyEvent again(trailing->type(), trailing->key(), trailing->modifiers(), trailing->text(),
                        trailing->isAutoRepeat(), ushort(trailing->count()));
        QCoreApplication::sendEvent(w, &again);
    }
    if (ed && w) ed->endUndoAction();
    --NpTypingFlush::committing();
    m_reentry = false;
    if (picked && w && !word.isEmpty()) emit wordPicked(w, word, typed);
}
