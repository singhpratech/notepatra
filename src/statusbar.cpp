// SPDX-License-Identifier: GPL-3.0-or-later

#include "statusbar.h"
#include "theme_detect.h"
#include "numerals.h"
#include "numerals_render.h"
#include <QHBoxLayout>
#include <QFont>
#include <QMouseEvent>
#include <QToolButton>
#include <QCoreApplication>
#include <QVariant>

static QLabel *makeSep() {
    auto *sep = new QLabel;
    sep->setFixedWidth(1);
    sep->setFixedHeight(18);
    sep->setObjectName("statusSep");
    return sep;
}

static QLabel *makeLabel(const QString &text, int minW, bool bold = false) {
    auto *l = new QLabel(text);
    l->setMinimumWidth(minW);
    l->setAlignment(Qt::AlignCenter | Qt::AlignVCenter);
    QFont f = l->font();
    f.setPointSize(9);
    f.setBold(bold);
    l->setFont(f);
    return l;
}

// The size label's parts live in properties on the label and the text is
// rebuilt from them, so a translated label is never parsed back. The
// properties hold the plain values (ASCII digits); only the text shows them
// with the UI's digits (npDisplayNumber, numerals.h).
// A new line count drops the word count until updateWords() sets it again;
// a new length keeps both (the behaviour the parsed text used to have).
static void refreshSize(QLabel *size) {
    const int length = size->property("npLength").toInt();
    const int lines = size->property("npLines").toInt();
    const QVariant words = size->property("npWords");
    if (words.isValid()) {
        //: Status bar: %1 = document length in characters, %2 = line count, %3 = word count.
        size->setText(npRichDigits(QCoreApplication::translate("NppStatusBar",
                                                  "length : %1   lines : %2   words : %3")
                          .arg(npDisplayNumber(length), npDisplayNumber(lines),
                               npDisplayDigits(words.toString())), size->font()));
    } else {
        //: Status bar: %1 = document length in characters, %2 = line count.
        size->setText(npRichDigits(QCoreApplication::translate("NppStatusBar", "length : %1   lines : %2")
                          .arg(npDisplayNumber(length), npDisplayNumber(lines)), size->font()));
    }
}

// Line-ending names and "Plain Text" arrive as the editor's English names,
// which other code matches by value. They are translated only here, for
// display; any other name (a lexer or encoding name) is shown as is.
static QString displayName(const QString &name) {
    static const char *const kNames[] = {
        QT_TRANSLATE_NOOP("NppStatusBar", "Windows (CR LF)"),
        QT_TRANSLATE_NOOP("NppStatusBar", "Unix (LF)"),
        QT_TRANSLATE_NOOP("NppStatusBar", "Macintosh (CR)"),
        QT_TRANSLATE_NOOP("NppStatusBar", "Plain Text"),
    };
    for (const char *n : kNames)
        if (name == QLatin1String(n)) return QCoreApplication::translate("NppStatusBar", n);
    return name;
}

NppStatusBar::NppStatusBar(QWidget *parent) : QWidget(parent) {
    setFixedHeight(26);
    auto *lay = new QHBoxLayout(this);
    lay->setContentsMargins(4, 0, 4, 0);
    lay->setSpacing(0);

    m_lang = makeLabel(QStringLiteral(" ") + tr("Normal text", "status bar: language of a new tab"), 120, true);
    m_lang->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_lang->setCursor(Qt::PointingHandCursor);
    m_lang->setToolTip(tr("Click to change language"));
    lay->addWidget(m_lang, 1);
    lay->addWidget(makeSep());

    m_size = makeLabel(QString(), 170);
    m_size->setProperty("npLength", 0);
    m_size->setProperty("npLines", 1);
    refreshSize(m_size);
    lay->addWidget(m_size);
    lay->addWidget(makeSep());

    m_pos = makeLabel(QString(), 260);
    updatePosition(1, 1, 1);
    lay->addWidget(m_pos);
    lay->addWidget(makeSep());

    // v0.1.92 — change-history counter. Hidden when no lines have been
    // edited (avoids visual noise on freshly-loaded files / pure-readers).
    m_changes = makeLabel("", 160);
    m_changes->setToolTip(tr("Modified (unsaved) lines · saved-this-session lines"));
    m_changes->setVisible(false);
    lay->addWidget(m_changes);
    lay->addWidget(makeSep());

    m_keyboard = new QToolButton(this);
    m_keyboard->setObjectName("statusKeyboard");
    m_keyboard->setCheckable(true);
    m_keyboard->setAutoRaise(true);
    m_keyboard->setFocusPolicy(Qt::NoFocus);  // the editor keeps the caret
    m_keyboard->setIconSize(QSize(16, 16));
    m_keyboard->setCursor(Qt::PointingHandCursor);
    lay->addWidget(m_keyboard);

    m_typing = makeLabel(QString(), 0, true);
    m_typing->setCursor(Qt::PointingHandCursor);
    m_typing->setToolTip(tr("Phonetic typing is on. Click to change the language or turn it off"));
    m_typing->setVisible(false);
    lay->addWidget(m_typing);

    m_eol = makeLabel(displayName(QStringLiteral("Unix (LF)")), 90);
    m_eol->setCursor(Qt::PointingHandCursor);
    m_eol->setToolTip(tr("Click to change line endings"));
    lay->addWidget(m_eol);
    lay->addWidget(makeSep());

    m_enc = makeLabel("UTF-8", 70);
    m_enc->setCursor(Qt::PointingHandCursor);
    m_enc->setToolTip(tr("Click to change encoding"));
    lay->addWidget(m_enc);
    lay->addWidget(makeSep());

    m_ins = makeLabel(tr("INS", "status bar: insert mode"), 36, true);
    lay->addWidget(m_ins);

    m_lang->setObjectName("statusLang");
    m_size->setObjectName("statusSize");
    m_pos->setObjectName("statusPos");
    m_changes->setObjectName("statusChanges");
    m_eol->setObjectName("statusEol");
    m_enc->setObjectName("statusEnc");
    m_ins->setObjectName("statusIns");
    m_typing->setObjectName("statusTyping");

    // Hidden on tool tabs; they keep their space so the bar does not shift.
    m_editorOnly = {m_size, m_pos, m_eol, m_enc, m_ins};
    for (QLabel *sep : findChildren<QLabel *>(QStringLiteral("statusSep"))) m_editorOnly << sep;
    for (QWidget *w : m_editorOnly) {
        QSizePolicy sp = w->sizePolicy();
        sp.setRetainSizeWhenHidden(true);
        w->setSizePolicy(sp);
    }
}

static void setRetainSize(QWidget *w, bool retain) {
    QSizePolicy sp = w->sizePolicy();
    sp.setRetainSizeWhenHidden(retain);
    w->setSizePolicy(sp);
}

void NppStatusBar::showNonEditor(const QString &tabName) {
    if (m_editorMode) {
        // A visible change counter keeps its space too; a hidden one has none.
        setRetainSize(m_changes, m_changes->isVisible());
        m_editorMode = false;
    }
    for (QWidget *w : m_editorOnly) w->setVisible(false);
    m_changes->setVisible(false);
    m_typing->setVisible(false);
    m_lang->setText(" " + tabName);
    m_lang->setCursor(Qt::ArrowCursor);
    m_lang->setToolTip(QString());
}

void NppStatusBar::showEditor() {
    if (m_editorMode) return;
    m_editorMode = true;
    for (QWidget *w : m_editorOnly) w->setVisible(true);
    m_changes->setVisible(!m_changes->text().isEmpty());
    m_typing->setVisible(!m_typing->text().isEmpty());
    setRetainSize(m_changes, false);
    m_lang->setCursor(Qt::PointingHandCursor);
    m_lang->setToolTip(tr("Click to change language"));
}

// The cursor text, rebuilt from the label's properties (plain values), so
// the label text (which a translation may change) is never parsed back.
static QString positionText(const QLabel *pos) {
    //: Status bar: cursor line, column and character position.
    return QCoreApplication::translate("NppStatusBar", "Ln : %1   Col : %2   Pos : %3")
        .arg(npDisplayNumber(pos->property("npLine").toInt()),
             npDisplayNumber(pos->property("npCol").toInt()),
             npDisplayNumber(pos->property("npPos").toInt()));
}

void NppStatusBar::updatePosition(int line, int col, int pos) {
    m_pos->setProperty("npLine", line);
    m_pos->setProperty("npCol", col);
    m_pos->setProperty("npPos", pos);
    m_pos->setText(npRichDigits(positionText(m_pos), m_pos->font()));
}

void NppStatusBar::updateSelection(int chars, int lines) {
    if (chars > 0) {
        m_pos->setProperty("npSelChars", chars);
        m_pos->setProperty("npSelLines", lines);
        //: Status bar: %1 = cursor position text, %2 = selected characters, %3 = selected lines.
        m_pos->setText(npRichDigits(tr("%1   |   Sel : %2 | %3")
                                        .arg(positionText(m_pos).trimmed(), npDisplayNumber(chars),
                                             npDisplayNumber(lines)),
                                    m_pos->font()));
    }
}

void NppStatusBar::updateLines(int count) {
    m_size->setProperty("npLines", count);
    m_size->setProperty("npWords", QVariant());
    refreshSize(m_size);
}

void NppStatusBar::updateLength(int length) {
    m_size->setProperty("npLength", length);
    refreshSize(m_size);
}

void NppStatusBar::updateWords(int count) {
    // count < 0 = suppressed (very large doc) or not yet computed.
    const QString shown = count < 0 ? QString(QChar(0x2014)) : QString::number(count);
    m_size->setProperty("npWords", shown);
    refreshSize(m_size);
}

void NppStatusBar::updateChangeHistory(int modified, int saved) {
    if (modified == 0 && saved == 0) {
        m_changes->setText("");
        m_changes->setVisible(false);
        return;
    }
    m_changes->setVisible(m_editorMode);  // a tool tab keeps it hidden
    m_changes->setProperty("npModified", modified);
    m_changes->setProperty("npSaved", saved);
    //: Status bar: lines modified and not saved, lines saved this session.
    m_changes->setText(npRichDigits(tr("%1 modified  ·  %2 saved")
                                        .arg(npDisplayNumber(modified), npDisplayNumber(saved)),
                                    m_changes->font()));
}

void NppStatusBar::updateLanguage(const QString &lang) { m_lang->setText(" " + displayName(lang)); }
void NppStatusBar::updateEncoding(const QString &enc) { m_enc->setText(enc); }
void NppStatusBar::updateEol(const QString &eol) { m_eol->setText(displayName(eol)); }
void NppStatusBar::updateTyping(const QString &text) {
    m_typing->setText(text);
    m_typing->setVisible(m_editorMode && !text.isEmpty());
}

void NppStatusBar::updateInsertMode(bool ovr) { m_ins->setText(ovr ? tr("OVR", "status bar: overwrite mode")
                                                                  : tr("INS", "status bar: insert mode"));
}

void NppStatusBar::mousePressEvent(QMouseEvent *event) {
    // Tool tab: the language slot is the tab's name, nothing to change.
    if (event->button() != Qt::LeftButton || !m_editorMode) { QWidget::mousePressEvent(event); return; }
    QWidget *target = childAt(event->pos());
    const QPoint g = event->globalPos();
    if (target == m_lang)      { emit languageClicked(g); event->accept(); return; }
    if (target == m_enc)       { emit encodingClicked(g); event->accept(); return; }
    if (target == m_eol)       { emit eolClicked(g);      event->accept(); return; }
    if (target == m_typing)    { emit typingClicked(g);   event->accept(); return; }
    QWidget::mousePressEvent(event);
}

void NppStatusBar::applyColors(const QString &bg, const QString &fg, const QString &sep) {
    setStyleSheet(QString(
        "NppStatusBar { background-color: %1; border-top: 1px solid %3; }"
        "NppStatusBar QLabel { color: %2; background: transparent; padding: 0 4px; }"
        "NppStatusBar #statusSep { background-color: %3; padding: 0; margin: 4px 2px; }"
        "NppStatusBar #statusTyping { background-color: %4; color: #FFFFFF; padding: 0 8px; }"
        "NppStatusBar #statusKeyboard { background: transparent; border: none; padding: 0 6px; }"
        "NppStatusBar #statusKeyboard:hover { background-color: %3; }"
        "NppStatusBar #statusKeyboard:checked { background-color: %4; }"
    ).arg(bg, fg, sep, npBrandOrange()));
}
