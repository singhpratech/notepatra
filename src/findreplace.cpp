// SPDX-License-Identifier: GPL-3.0-or-later

#include "findreplace.h"
#include "editor.h"
#include "fonts.h"
#include "hit_lines.h"
#include "mainwindow.h"
#include "numerals.h"
#include "numerals_render.h"
#include "rustbridge.h"
#include "searchresults.h"
#include "theme_detect.h"
#include "unicode_text.h"
#include "text_search.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QLabel>
#include <QPushButton>
#include <QMessageBox>
#include <QFileDialog>
#include <QDir>
#include <QDirIterator>
#include <QRegularExpression>
#include <QSplitter>
#include <QFrame>
#include <algorithm>

// Helper: get text from QComboBox reliably
static QString comboText(QComboBox *cb) {
    if (cb->lineEdit()) return cb->lineEdit()->text();
    return cb->currentText();
}

// Regex whole word: wrap the pattern in \b anchors (Rust \b is Unicode
// aware). Literal whole word is checked on the spans instead (TextSearch),
// which also works next to punctuation and emoji, where \b never fires.
static QString wholeWordWrap(const QString &pattern) {
    return QStringLiteral("\\b(?:%1)\\b").arg(pattern);
}

// One search spec for every Rust-engine path in this dialog, so Count, Find
// Next, Replace, Replace All, Find All and Mark agree on what a match is.
// Regex patterns are line-anchored ((?m): ^ and $ match at every line, as in
// Notepad++ and in the Scintilla-engine Find Next this replaced) and CRLF-aware
// ((?R): `.` and `$` treat \r\n as one line break).
//
// Literal text is matched by TextSearch: canonically equivalent spellings
// match each other (फ़ as U+095E or फ + nukta, é composed or not), whole word
// is a neighbour check, and no match splits an emoji cluster.
using SearchSpec = TextSearch::Query;
static SearchSpec searchSpec(const QString &needle, bool isRegex, bool wholeWord, bool cs) {
    SearchSpec q;
    q.caseSensitive = cs;
    if (!isRegex) {
        q.pattern = needle;
        q.wholeWord = wholeWord;
        return q;
    }
    q.pattern = QStringLiteral("(?mR)") + (wholeWord ? wholeWordWrap(needle) : needle);
    q.regex = true;
    return q;
}

// The editor's document as UTF-8 bytes, in place (Scintilla's own buffer:
// no copy). Valid until the document changes.
struct DocBytes {
    const char *data;
    qint64 len;
};
static DocBytes docBytes(Editor *e) {
    const qint64 len = e->SendScintilla(QsciScintilla::SCI_GETLENGTH);
    const char *data = static_cast<const char *>(
        e->SendScintillaPtrResult(QsciScintilla::SCI_GETCHARACTERPOINTER));
    return {data ? data : "", data ? len : 0};
}

// The editor's word characters (its lexer's), for whole word.
static TextSearch::WordChars editorWordChars(Editor *e) {
    const long n = e->SendScintilla(QsciScintilla::SCI_GETWORDCHARS, 0UL, static_cast<void *>(nullptr));
    QByteArray chars(int(qMax(0L, n)) + 1, '\0');
    if (n > 0) e->SendScintilla(QsciScintilla::SCI_GETWORDCHARS, 0UL, static_cast<void *>(chars.data()));
    chars.truncate(int(qMax(0L, n)));
    return TextSearch::WordChars(chars);
}

// Every match of `spec` in the editor's document, as byte spans (Scintilla
// positions), and in a QString (a file on disk).
// `dropped`: how many engine matches whole word or an emoji split left out.
static QVector<RustCore::Match> dialogSpans(Editor *e, SearchSpec spec, int *dropped = nullptr) {
    spec.wordChars = editorWordChars(e);
    const DocBytes doc = docBytes(e);
    return TextSearch::findAll(doc.data, doc.len, spec, dropped);
}
static QVector<RustCore::Match> dialogSpans(const QString &text, const SearchSpec &spec,
                                            int *dropped = nullptr) {
    const QByteArray t = text.toUtf8();
    return TextSearch::findAll(t.constData(), t.size(), spec, dropped);
}

// What Find, Count, Find All and Mark search: in a long-line view the text
// without the cuts the view added on screen, so a match across one is
// found; its span is then given back in Scintilla positions (a cut inside
// a match is part of the selection).
static RustCore::Match viewSpan(Editor *e, const RustCore::Match &m) {
    const qint64 a = e->viewPosFromDoc(qint64(m.start));
    const qint64 b = e->viewPosFromDoc(qint64(m.start + m.length), true);
    return RustCore::Match{size_t(a), size_t(qMax<qint64>(0, b - a))};
}
static QVector<RustCore::Match> findSpans(Editor *e, SearchSpec spec, int *dropped = nullptr) {
    if (!e->isLongLineView()) return dialogSpans(e, spec, dropped);
    spec.wordChars = editorWordChars(e);
    const QByteArray doc = e->documentBytes();
    QVector<RustCore::Match> spans = TextSearch::findAll(doc.constData(), doc.size(), spec, dropped);
    for (RustCore::Match &m : spans) m = viewSpan(e, m);
    return spans;
}

// Find Next / Replace on literal text can use QScintilla's own fast search
// only for a plain ASCII needle without whole word; everything else goes
// through the spans Count uses.
static bool needsSpanSearch(const SearchSpec &spec) {
    return spec.regex || spec.wholeWord || !TextSearch::isAscii(spec.pattern);
}

// A regex replacement as Notepad++ users type it, in the Rust engine's
// template syntax. Both back-reference styles work: \1..\9 (and \0, the
// whole match) as in Notepad++ and Scintilla, $1 / ${name} as in the Rust
// engine; `\\` is a backslash, `\$` and `$$` a dollar, `\n` `\r` `\t` a line
// feed, return and tab. `$1a` means group 1 then "a" (the engine alone
// would read a group named "1a" and drop it).
static QString regexReplacementTemplate(const QString &repl) {
    QString out;
    out.reserve(repl.size() + 8);
    for (int i = 0; i < repl.size(); ++i) {
        const QChar c = repl.at(i);
        if (c == QLatin1Char('\\') && i + 1 < repl.size()) {
            const QChar n = repl.at(++i);
            if (n.isDigit() && n.unicode() < 0x80) out += QStringLiteral("${%1}").arg(n);
            else if (n == QLatin1Char('\\')) out += QLatin1Char('\\');
            else if (n == QLatin1Char('$')) out += QStringLiteral("$$");
            else if (n == QLatin1Char('n')) out += QLatin1Char('\n');
            else if (n == QLatin1Char('r')) out += QLatin1Char('\r');
            else if (n == QLatin1Char('t')) out += QLatin1Char('\t');
            else { out += c; out += n; }
            continue;
        }
        if (c == QLatin1Char('$') && i + 1 < repl.size() && repl.at(i + 1).isDigit() &&
            repl.at(i + 1).unicode() < 0x80) {
            int j = i + 1;
            while (j < repl.size() && repl.at(j).unicode() < 0x80 && repl.at(j).isDigit()) ++j;
            out += QStringLiteral("${%1}").arg(repl.mid(i + 1, j - i - 1));
            i = j - 1;
            continue;
        }
        if (c == QLatin1Char('$') && i + 1 < repl.size() && repl.at(i + 1) == QLatin1Char('$')) {
            out += QStringLiteral("$$");
            ++i;
            continue;
        }
        out += c;
    }
    return out;
}

// `text` with every span replaced. Literal: the replacement as typed.
// Regex: back-references expanded per match by the engine Replace All uses;
// `dropped` (from dialogSpans) 0 means the spans are every engine match, so
// the engine replaces in one pass.
static QString replaceSpans(const QString &text, const QVector<RustCore::Match> &spans,
                            const SearchSpec &spec, const QString &repl, int dropped) {
    if (!spec.regex) return TextSearch::spliceAll(text, spans, repl);
    const QString tmpl = regexReplacementTemplate(repl);
    const bool cs = spec.caseSensitive;
    if (dropped == 0) return RustCore::replaceAll(text, spec.pattern, tmpl, true, cs);
    // Some matches were dropped (whole word, or they would split an emoji
    // cluster): expand the kept ones, each at its own place in the text,
    // with one compiled regex.
    return RustCore::replaceSpans(text, spec.pattern, cs, tmpl, spans);
}

// Replace the whole document with `bytes` as one undo step. The caret keeps
// its line and column and the view its first line (within the new text).
//
// Both are for speed as much as for staying put. The lexer restyles from the
// first changed byte, here the start, up to whatever is shown: a view sent to
// the end, as Replace All did, restyled the whole document before it could
// paint (about a second for 20 MB of C++). Undo puts the caret where its
// last step happened, and replacing the text in one step left that, and the
// view, at the end too. So the new text goes in as its first character at
// the start, then the old text after it is deleted, then the rest of the
// new text goes in: undone in reverse, the last step is at the start. The
// old text is gone before the rest arrives, so the document never holds
// both copies.
static void replaceDocument(Editor *e, const QByteArray &bytes) {
    const long caret = e->SendScintilla(QsciScintilla::SCI_GETCURRENTPOS);
    const long line = e->SendScintilla(QsciScintilla::SCI_LINEFROMPOSITION, caret);
    const long column = e->SendScintilla(QsciScintilla::SCI_GETCOLUMN, caret);
    const long firstVisible = e->SendScintilla(QsciScintilla::SCI_GETFIRSTVISIBLELINE);
    const long oldLen = e->SendScintilla(QsciScintilla::SCI_GETLENGTH);
    long head = 1;  // the new text's first character (UTF-8 bytes)
    while (head < bytes.size() && (uchar(bytes.at(int(head))) & 0xC0) == 0x80) ++head;
    e->SendScintilla(QsciScintilla::SCI_BEGINUNDOACTION);
    if (bytes.isEmpty()) {
        e->SendScintilla(QsciScintilla::SCI_TARGETWHOLEDOCUMENT);
        e->SendScintilla(QsciScintilla::SCI_REPLACETARGET, uintptr_t(0), "");
    } else {
        e->SendScintilla(QsciScintilla::SCI_SETTARGETRANGE, 0UL, 0L);
        e->SendScintilla(QsciScintilla::SCI_REPLACETARGET, uintptr_t(head), bytes.constData());
        e->SendScintilla(QsciScintilla::SCI_DELETERANGE, static_cast<unsigned long>(head), oldLen);
        e->SendScintilla(QsciScintilla::SCI_SETTARGETRANGE, static_cast<unsigned long>(head), head);
        e->SendScintilla(QsciScintilla::SCI_REPLACETARGET, uintptr_t(bytes.size() - head),
                         bytes.constData() + head);
    }
    const long lastLine = e->SendScintilla(QsciScintilla::SCI_GETLINECOUNT) - 1;
    e->SendScintilla(QsciScintilla::SCI_GOTOPOS,
                     e->SendScintilla(QsciScintilla::SCI_FINDCOLUMN,
                                      static_cast<unsigned long>(qMin(line, lastLine)), column));
    e->SendScintilla(QsciScintilla::SCI_SETFIRSTVISIBLELINE,
                     static_cast<unsigned long>(firstVisible));
    e->SendScintilla(QsciScintilla::SCI_ENDUNDOACTION);
}

// Select the next (or previous) match relative to the current selection,
// searching the document's bytes from the caret on (or back from it), as
// Scintilla's own Find Next does. Spans are UTF-8 byte ranges, which are
// Scintilla positions. QScintilla's own regex engine (findFirst) matches
// BYTES, so `[०-९]+` selected part of a Devanagari character and Replace
// wrote into the middle of one (पृष्ठ -> #ृष्ठ).
static bool selectRustMatch(Editor *e, SearchSpec spec, bool forward) {
    spec.wordChars = editorWordChars(e);
    long selStart = e->SendScintilla(QsciScintilla::SCI_GETSELECTIONSTART);
    long selEnd = e->SendScintilla(QsciScintilla::SCI_GETSELECTIONEND);
    RustCore::Match hit{0, 0};
    if (e->isLongLineView()) {  // the text without the view's cuts (findSpans)
        const QByteArray doc = e->documentBytes();
        selStart = long(e->docPosFromView(selStart));
        selEnd = long(e->docPosFromView(selEnd));
        if (!TextSearch::findNext(doc.constData(), doc.size(), spec, selStart, selEnd, forward,
                                  &hit))
            return false;
        hit = viewSpan(e, hit);
    } else {
        const DocBytes doc = docBytes(e);
        if (!TextSearch::findNext(doc.data, doc.len, spec, selStart, selEnd, forward, &hit))
            return false;
    }
    const long a = long(hit.start), b = long(hit.start + hit.length);
    const long line = e->SendScintilla(QsciScintilla::SCI_LINEFROMPOSITION, a);
    e->SendScintilla(QsciScintilla::SCI_ENSUREVISIBLEENFORCEPOLICY, line);
    e->SendScintilla(QsciScintilla::SCI_SETSEL, a, b);
    return true;
}

void FindReplaceDialog::setDialogStatus(const QString &msg, bool isError) {
    // The bottom dialog status bar is the SINGLE source of truth — visible
    // regardless of active tab. The Find-tab inline m_resultLabel is kept
    // alive as a hidden widget so existing layout slots don't shift.
    const NpPalette pal = npPalette();
    const QString col = isError ? pal.errorFg : pal.accent;
    if (m_dialogStatus) {
        m_dialogStatus->setStyleSheet(QString("color: %1;").arg(col));
        // Native digits drawn at full size (rich text only when there are any).
        m_dialogStatus->setText(npRichDigits(msg, m_dialogStatus->font()));
    }
}

FindReplaceDialog::FindReplaceDialog(QWidget *parent) : QDialog(parent) {
    setWindowTitle(tr("Find / Replace"));
    // 580 was enough on Linux/GTK; Windows wider buttons + bold font need
    // more room or the right column ate into the input fields. v0.1.92
    // bumped to 720 + 440 so the bottom status bar fits the longest
    // message ("Reached end — press Find Next again to wrap to top") on
    // a single line at the default size.
    setMinimumWidth(720);
    setMinimumHeight(440);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);

    auto *mainLayout = new QVBoxLayout(this);

    m_tabs = new QTabWidget;
    mainLayout->addWidget(m_tabs);

    // v0.1.92 — Notepad++-style status bar at the BOTTOM of the dialog,
    // outside the tab widget. Always visible, single source of truth for
    // result messages from Find / Replace / Count / Find in Files / Mark.
    // Previously the Find tab's m_resultLabel was the only display, so
    // results from Replace All / Replace tab silently dropped on the
    // floor (m_resultsOutput was set to nullptr by v0.1.48 cleanup).
    auto *statusFrame = new QFrame;
    statusFrame->setFrameShape(QFrame::StyledPanel);
    statusFrame->setFrameShadow(QFrame::Sunken);
    auto *statusLay = new QHBoxLayout(statusFrame);
    statusLay->setContentsMargins(8, 4, 8, 4);
    m_dialogStatus = new QLabel("");
    QFont sf = m_dialogStatus->font();
    sf.setItalic(true);
    m_dialogStatus->setFont(sf);
    m_dialogStatus->setTextInteractionFlags(Qt::TextSelectableByMouse);
    // Word-wrap + expand horizontally so long messages
    // ("Reached end of document — press Find Next again to wrap to top")
    // wrap to a 2nd line instead of truncating. setMinimumWidth(0) lets
    // the bar shrink with the dialog; setSizePolicy(Expanding, Preferred)
    // lets it eat all available horizontal space.
    m_dialogStatus->setWordWrap(true);
    m_dialogStatus->setMinimumWidth(0);
    m_dialogStatus->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    statusLay->addWidget(m_dialogStatus, 1);
    mainLayout->addWidget(statusFrame);

    auto *findTab = new QWidget;    buildFindTab(findTab);      m_tabs->addTab(findTab, tr("Find"));
    auto *replTab = new QWidget;    buildReplaceTab(replTab);    m_tabs->addTab(replTab, tr("Replace"));
    auto *fifTab = new QWidget;     buildFindInFilesTab(fifTab); m_tabs->addTab(fifTab, tr("Find in Files"));
    auto *markTab = new QWidget;    buildMarkTab(markTab);       m_tabs->addTab(markTab, tr("Mark"));
    auto *gotoTab = new QWidget;    buildGotoTab(gotoTab);       m_tabs->addTab(gotoTab, tr("Go to"));

    // v0.1.48 — the stale "Search results will appear here…" QTextEdit was
    // removed. Find in Files now publishes results to the dockable
    // SearchResultsPanel at the bottom of the main window (v0.1.46), and
    // single-file Find/Replace writes a one-line status into the dialog
    // status bar instead of into a redundant 150-px panel. m_resultsOutput
    // is kept as a nullptr field so the few remaining writers stay null-
    // safe without needing call-site changes elsewhere.
    m_resultsOutput = nullptr;

    // v0.1.92 — carry the Find string forward when the user switches tabs
    // so they don't have to retype "foo" after pressing Replace. Only fills
    // the destination if it's currently empty — never clobbers a value
    // the user has already typed into the other tab.
    connect(m_tabs, &QTabWidget::currentChanged, this, [this](int idx) {
        const QString findText = comboText(m_findInput);
        const QString replFindText = comboText(m_replFindInput);
        if (idx == 1 && replFindText.isEmpty() && !findText.isEmpty()) {
            m_replFindInput->setCurrentText(findText);
        } else if (idx == 0 && findText.isEmpty() && !replFindText.isEmpty()) {
            m_findInput->setCurrentText(replFindText);
        }
    });
}

// ═══════════════════════════════════════
// Find tab
// ═══════════════════════════════════════

void FindReplaceDialog::buildFindTab(QWidget *tab) {
    auto *layout = new QGridLayout(tab);

    layout->addWidget(new QLabel(tr("Find what:")), 0, 0);
    m_findInput = new QComboBox;
    m_findInput->setEditable(true);
    m_findInput->setInsertPolicy(QComboBox::InsertAtTop);
    m_findInput->setMaxCount(20);
    m_findInput->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    layout->addWidget(m_findInput, 0, 1, 1, 3);

    // Options row 1
    auto *opts1 = new QHBoxLayout;
    // Explicit spacing — Windows fusion/vista style collapses default
    // QHBoxLayout gaps to 0, so the checkboxes used to butt against each
    // other ("Match caseMatch whole word"). Linux gtk style was fine.
    opts1->setSpacing(12);
    m_matchCase = new QCheckBox(tr("Match &case"));
    m_wholeWord = new QCheckBox(tr("Match &whole word only"));
    m_wrapAround = new QCheckBox(tr("Wra&p around"));
    m_wrapAround->setChecked(true);
    opts1->addWidget(m_matchCase);
    opts1->addWidget(m_wholeWord);
    opts1->addWidget(m_wrapAround);
    layout->addLayout(opts1, 1, 0, 1, 4);

    // Search mode
    auto *modeGroup = new QGroupBox(tr("Search Mode"));
    auto *modeLay = new QVBoxLayout(modeGroup);
    m_modeNormal = new QRadioButton(tr("No&rmal"));
    m_modeNormal->setChecked(true);
    m_modeExtended = new QRadioButton(tr("E&xtended (\\n, \\r, \\t, \\0, \\x...)"));
    m_modeRegex = new QRadioButton(tr("Regular &expression"));
    modeLay->addWidget(m_modeNormal);
    modeLay->addWidget(m_modeExtended);
    modeLay->addWidget(m_modeRegex);
    m_dotMatchesNewline = new QCheckBox(tr(". matches newl&ine"));
    m_dotMatchesNewline->setEnabled(false);
    modeLay->addWidget(m_dotMatchesNewline);
    layout->addWidget(modeGroup, 2, 0, 1, 2);

    // Hidden until wired into the search engine — no code reads it yet.
    m_dotMatchesNewline->setVisible(false);

    // Direction
    auto *dirGroup = new QGroupBox(tr("Direction"));
    auto *dirLay = new QHBoxLayout(dirGroup);
    m_dirUp = new QRadioButton(tr("&Up"));
    m_dirDown = new QRadioButton(tr("&Down"));
    m_dirDown->setChecked(true);
    dirLay->addWidget(m_dirUp);
    dirLay->addWidget(m_dirDown);
    layout->addWidget(dirGroup, 2, 2, 1, 2);
    // Hidden until directional search is implemented — Find Previous
    // already covers upward search; nothing reads these radios yet.
    dirGroup->setVisible(false);

    m_inSelection = new QCheckBox(tr("In se&lection"));
    layout->addWidget(m_inSelection, 3, 0, 1, 2);
    // Hidden until selection-scoped search is implemented.
    m_inSelection->setVisible(false);

    // v0.1.92 — m_resultLabel is now hidden. All status text routes
    // through the dialog-level bottom bar (m_dialogStatus). Kept as a
    // hidden widget so the grid layout indices below don't have to be
    // renumbered.
    m_resultLabel = new QLabel("");
    m_resultLabel->setVisible(false);

    // Buttons
    auto *btnLay = new QVBoxLayout;
    auto *findNextBtn = new QPushButton(tr("Find &Next"));     findNextBtn->setDefault(true);
    auto *findPrevBtn = new QPushButton(tr("Find Pre&vious"));
    auto *countBtn = new QPushButton(tr("Coun&t"));
    auto *findAllCurBtn = new QPushButton(tr("Find All in Current"));
    auto *findAllOpenBtn = new QPushButton(tr("Find All in All &Opened"));
    auto *closeBtn = new QPushButton(tr("Close"));

    // setMinimumWidth (not setFixedWidth) — Windows' default font renders
    // "Find All in All Opened" wider than 170 px so the text was cropping
    // to "nd All in All Opene". Letting the button grow past the floor
    // fixes the truncation without affecting Linux/macOS where 170 px was
    // already enough.
    for (auto *b : {findNextBtn, findPrevBtn, countBtn, findAllCurBtn, findAllOpenBtn, closeBtn})
        b->setMinimumWidth(210);

    btnLay->addWidget(findNextBtn);
    btnLay->addWidget(findPrevBtn);
    btnLay->addWidget(countBtn);
    btnLay->addWidget(findAllCurBtn);
    btnLay->addWidget(findAllOpenBtn);
    btnLay->addStretch();
    btnLay->addWidget(closeBtn);
    layout->addLayout(btnLay, 0, 4, 4, 1);

    connect(findNextBtn, &QPushButton::clicked, this, [this]() { doFindNext(true); });
    connect(findPrevBtn, &QPushButton::clicked, this, [this]() { doFindNext(false); });
    connect(countBtn, &QPushButton::clicked, this, &FindReplaceDialog::doCount);
    connect(findAllCurBtn, &QPushButton::clicked, this, &FindReplaceDialog::doFindAllCurrent);
    connect(findAllOpenBtn, &QPushButton::clicked, this, &FindReplaceDialog::doFindAllOpened);
    connect(closeBtn, &QPushButton::clicked, this, &QDialog::close);
    connect(m_findInput->lineEdit(), &QLineEdit::returnPressed, this, [this]() { doFindNext(true); });
}

// ═══════════════════════════════════════
// Replace tab
// ═══════════════════════════════════════

void FindReplaceDialog::buildReplaceTab(QWidget *tab) {
    auto *layout = new QGridLayout(tab);

    layout->addWidget(new QLabel(tr("Find what:")), 0, 0);
    m_replFindInput = new QComboBox;
    m_replFindInput->setEditable(true);
    m_replFindInput->setInsertPolicy(QComboBox::InsertAtTop);
    m_replFindInput->setMaxCount(20);
    m_replFindInput->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    layout->addWidget(m_replFindInput, 0, 1, 1, 3);

    layout->addWidget(new QLabel(tr("Replace with:")), 1, 0);
    m_replInput = new QComboBox;
    m_replInput->setEditable(true);
    m_replInput->setInsertPolicy(QComboBox::InsertAtTop);
    m_replInput->setMaxCount(20);
    m_replInput->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    layout->addWidget(m_replInput, 1, 1, 1, 3);

    // Options
    auto *opts = new QHBoxLayout;
    opts->setSpacing(12);
    m_rMatchCase = new QCheckBox(tr("Match &case"));
    m_rWholeWord = new QCheckBox(tr("Match &whole word only"));
    m_rWrapAround = new QCheckBox(tr("Wra&p around"));
    m_rWrapAround->setChecked(true);
    opts->addWidget(m_rMatchCase);
    opts->addWidget(m_rWholeWord);
    opts->addWidget(m_rWrapAround);
    layout->addLayout(opts, 2, 0, 1, 4);

    // Search mode
    auto *modeGroup = new QGroupBox(tr("Search Mode"));
    auto *modeLay = new QHBoxLayout(modeGroup);
    modeLay->setSpacing(12);
    m_rModeNormal = new QRadioButton(tr("Normal"));
    m_rModeNormal->setChecked(true);
    m_rModeExtended = new QRadioButton(tr("Extended"));
    m_rModeRegex = new QRadioButton(tr("Regex"));
    modeLay->addWidget(m_rModeNormal);
    modeLay->addWidget(m_rModeExtended);
    modeLay->addWidget(m_rModeRegex);
    layout->addWidget(modeGroup, 3, 0, 1, 2);

    m_rInSelection = new QCheckBox(tr("In selection"));
    layout->addWidget(m_rInSelection, 3, 2, 1, 2);
    // Hidden until selection-scoped replace is implemented.
    m_rInSelection->setVisible(false);

    // Buttons
    auto *btnLay = new QVBoxLayout;
    auto *findBtn = new QPushButton(tr("Find &Next"));
    auto *replBtn = new QPushButton(tr("&Replace"));
    auto *replAllBtn = new QPushButton(tr("Replace &All"));
    auto *replAllOpenBtn = new QPushButton(tr("Replace All in All &Opened"));
    auto *closeBtn = new QPushButton(tr("Close"));

    // setMinimumWidth — see comment on the Find tab. Same Windows-font
    // truncation risk for "Replace All in All Opened".
    for (auto *b : {findBtn, replBtn, replAllBtn, replAllOpenBtn, closeBtn})
        b->setMinimumWidth(230);

    btnLay->addWidget(findBtn);
    btnLay->addWidget(replBtn);
    btnLay->addWidget(replAllBtn);
    btnLay->addWidget(replAllOpenBtn);
    btnLay->addStretch();
    btnLay->addWidget(closeBtn);
    layout->addLayout(btnLay, 0, 4, 4, 1);

    connect(findBtn, &QPushButton::clicked, this, [this]() {
        auto *e = getEditor(); if (!e) return;
        QString text = comboText(m_replFindInput); if (text.isEmpty()) return;
        if (m_rModeExtended->isChecked()) text = processExtended(text);
        bool isRegex = m_rModeRegex->isChecked();
        const SearchSpec spec = searchSpec(text, isRegex, m_rWholeWord->isChecked(),
                                           m_rMatchCase->isChecked());
        if (needsSpanSearch(spec) || e->isLongLineView()) {
            if (!selectRustMatch(e, spec, true)
                && m_rWrapAround->isChecked()) {
                e->setCursorPosition(0, 0);
                selectRustMatch(e, spec, true);
            }
            return;
        }
        e->findFirst(text, isRegex, m_rMatchCase->isChecked(), m_rWholeWord->isChecked(),
                     m_rWrapAround->isChecked(), true);
    });
    connect(replBtn, &QPushButton::clicked, this, &FindReplaceDialog::doReplace);
    connect(replAllBtn, &QPushButton::clicked, this, &FindReplaceDialog::doReplaceAll);
    connect(replAllOpenBtn, &QPushButton::clicked, this, &FindReplaceDialog::doReplaceAllOpened);
    connect(closeBtn, &QPushButton::clicked, this, &QDialog::close);
}

// ═══════════════════════════════════════
// Find in Files tab
// ═══════════════════════════════════════

void FindReplaceDialog::buildFindInFilesTab(QWidget *tab) {
    auto *layout = new QGridLayout(tab);

    layout->addWidget(new QLabel(tr("Find what:")), 0, 0);
    m_fifFindInput = new QComboBox;
    m_fifFindInput->setEditable(true);
    m_fifFindInput->setMaxCount(20);
    m_fifFindInput->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    layout->addWidget(m_fifFindInput, 0, 1, 1, 2);

    layout->addWidget(new QLabel(tr("Directory:")), 1, 0);
    m_fifDirectory = new QComboBox;
    m_fifDirectory->setEditable(true);
    m_fifDirectory->setMaxCount(10);
    m_fifDirectory->addItem(QDir::toNativeSeparators(QDir::homePath()));
    m_fifDirectory->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    layout->addWidget(m_fifDirectory, 1, 1);

    auto *browseBtn = new QPushButton("...");
    browseBtn->setFixedWidth(30);
    layout->addWidget(browseBtn, 1, 2);

    layout->addWidget(new QLabel(tr("Filters:")), 2, 0);
    m_fifFilters = new QComboBox;
    m_fifFilters->setEditable(true);
    m_fifFilters->addItems({"*.*", "*.py", "*.js *.ts", "*.cpp *.h", "*.java", "*.html *.css",
                            "*.json *.xml *.yaml", "*.sql", "*.rs", "*.go", "*.sh"});
    layout->addWidget(m_fifFilters, 2, 1, 1, 2);

    // Options
    auto *opts = new QHBoxLayout;
    opts->setSpacing(12);
    m_fifMatchCase = new QCheckBox(tr("Match case"));
    m_fifWholeWord = new QCheckBox(tr("Whole word"));
    m_fifRegex = new QCheckBox(tr("Regex"));
    m_fifSubfolders = new QCheckBox(tr("In all sub-folders"));
    m_fifSubfolders->setChecked(true);
    m_fifHidden = new QCheckBox(tr("Hidden folders"));
    opts->addWidget(m_fifMatchCase);
    opts->addWidget(m_fifWholeWord);
    opts->addWidget(m_fifRegex);
    opts->addWidget(m_fifSubfolders);
    opts->addWidget(m_fifHidden);
    layout->addLayout(opts, 3, 0, 1, 3);

    // Buttons
    auto *btnLay = new QVBoxLayout;
    auto *findAllBtn = new QPushButton(tr("Find All"));
    findAllBtn->setFixedWidth(140);
    auto *closeBtn = new QPushButton(tr("Close"));
    closeBtn->setFixedWidth(140);
    btnLay->addWidget(findAllBtn);
    btnLay->addStretch();
    btnLay->addWidget(closeBtn);
    layout->addLayout(btnLay, 0, 3, 4, 1);

    connect(browseBtn, &QPushButton::clicked, this, [this]() {
        QString dir = QFileDialog::getExistingDirectory(this, tr("Select Directory"), comboText(m_fifDirectory));
        if (!dir.isEmpty()) m_fifDirectory->setCurrentText(QDir::toNativeSeparators(dir));
    });
    connect(findAllBtn, &QPushButton::clicked, this, &FindReplaceDialog::doFindInFiles);
    connect(closeBtn, &QPushButton::clicked, this, &QDialog::close);
}

// ═══════════════════════════════════════
// Mark tab
// ═══════════════════════════════════════

void FindReplaceDialog::buildMarkTab(QWidget *tab) {
    auto *layout = new QGridLayout(tab);

    layout->addWidget(new QLabel(tr("Find what:")), 0, 0);
    m_markFindInput = new QComboBox;
    m_markFindInput->setEditable(true);
    m_markFindInput->setMaxCount(20);
    m_markFindInput->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    layout->addWidget(m_markFindInput, 0, 1, 1, 2);

    auto *opts = new QHBoxLayout;
    opts->setSpacing(12);
    m_markCase = new QCheckBox(tr("Match case"));
    m_markWholeWord = new QCheckBox(tr("Whole word"));
    m_markRegex = new QCheckBox(tr("Regex"));
    m_markPurge = new QCheckBox(tr("Purge for each search"));
    m_markPurge->setChecked(true);
    opts->addWidget(m_markCase);
    opts->addWidget(m_markWholeWord);
    opts->addWidget(m_markRegex);
    opts->addWidget(m_markPurge);
    layout->addLayout(opts, 1, 0, 1, 3);

    auto *btnLay = new QVBoxLayout;
    auto *markAllBtn = new QPushButton(tr("Mark All"));
    markAllBtn->setFixedWidth(140);
    auto *clearBtn = new QPushButton(tr("Clear All Marks"));
    clearBtn->setFixedWidth(140);
    auto *closeBtn = new QPushButton(tr("Close"));
    closeBtn->setFixedWidth(140);
    btnLay->addWidget(markAllBtn);
    btnLay->addWidget(clearBtn);
    btnLay->addStretch();
    btnLay->addWidget(closeBtn);
    layout->addLayout(btnLay, 0, 3, 2, 1);

    connect(markAllBtn, &QPushButton::clicked, this, &FindReplaceDialog::doMarkAll);
    connect(clearBtn, &QPushButton::clicked, this, [this]() {
        auto *e = getEditor(); if (!e) return;
        e->SendScintilla(QsciScintilla::SCI_SETINDICATORCURRENT, 8);
        e->SendScintilla(QsciScintilla::SCI_INDICATORCLEARRANGE, 0,
                         e->SendScintilla(QsciScintilla::SCI_GETLENGTH));
        setDialogStatus(tr("All marks cleared"));
    });
    connect(closeBtn, &QPushButton::clicked, this, &QDialog::close);
}

// ═══════════════════════════════════════
// Go to tab
// ═══════════════════════════════════════

void FindReplaceDialog::buildGotoTab(QWidget *tab) {
    auto *layout = new QVBoxLayout(tab);
    layout->addStretch();

    auto *row1 = new QHBoxLayout;
    m_gotoLine = new QRadioButton(tr("Line"));
    m_gotoLine->setChecked(true);
    m_gotoOffset = new QRadioButton(tr("Offset"));
    row1->addWidget(m_gotoLine);
    row1->addWidget(m_gotoOffset);
    row1->addStretch();
    layout->addLayout(row1);

    auto *row2 = new QHBoxLayout;
    m_gotoInput = new QLineEdit;
    m_gotoInput->setPlaceholderText(tr("Enter line number or byte offset..."));
    m_gotoInput->setInputMethodHints(Qt::ImhDigitsOnly);
    row2->addWidget(m_gotoInput);
    layout->addLayout(row2);

    auto *row3 = new QHBoxLayout;
    row3->addStretch();
    auto *goBtn = new QPushButton(tr("Go"));
    goBtn->setFixedWidth(100);
    auto *closeBtn = new QPushButton(tr("Close"));
    closeBtn->setFixedWidth(100);
    row3->addWidget(goBtn);
    row3->addWidget(closeBtn);
    layout->addLayout(row3);
    layout->addStretch();

    connect(closeBtn, &QPushButton::clicked, this, &QDialog::close);
    connect(goBtn, &QPushButton::clicked, this, [this]() {
        auto *e = getEditor(); if (!e) return;
        // Any script's decimal digits (२३, ٢٣) read as the number; not ² or ①.
        QString digits = m_gotoInput->text().trimmed();
        bool ok = !digits.isEmpty();
        for (QChar &c : digits) {
            if (c.isDigit()) c = QChar('0' + c.digitValue());
            else ok = false;
        }
        const int val = ok ? digits.toInt(&ok) : 0;
        if (!ok || val < 1) {
            setDialogStatus(tr("Enter a whole number of 1 or more"), true);
            return;
        }
        if (m_gotoLine->isChecked()) {
            e->gotoLine(val);
        } else {
            // Go to byte offset
            long pos = 0; int line = 0;
            while (line < e->lines() && pos < val) {
                pos += e->text(line).toUtf8().size();
                line++;
            }
            e->setCursorPosition(line > 0 ? line - 1 : 0, 0);
        }
        close();
    });
    connect(m_gotoInput, &QLineEdit::returnPressed, goBtn, &QPushButton::click);
}

// ═══════════════════════════════════════
// Actions
// ═══════════════════════════════════════


MainWindow *FindReplaceDialog::mainWindow() {
    return qobject_cast<MainWindow *>(parent());
}

Editor *FindReplaceDialog::getEditor() {
    auto *mw = mainWindow();
    return mw ? mw->currentEditor() : nullptr;
}

QString FindReplaceDialog::processExtended(const QString &text) {
    // Convert \n, \r, \t, \0, \xNN escape sequences
    QString result;
    result.reserve(text.size());
    for (int i = 0; i < text.size(); i++) {
        if (text[i] == '\\' && i + 1 < text.size()) {
            QChar next = text[i + 1];
            if (next == 'n') { result += '\n'; i++; }
            else if (next == 'r') { result += '\r'; i++; }
            else if (next == 't') { result += '\t'; i++; }
            else if (next == '0') { result += '\0'; i++; }
            else if (next == '\\') { result += '\\'; i++; }
            else if (next == 'x' && i + 3 < text.size()) {
                bool ok;
                int code = text.mid(i + 2, 2).toInt(&ok, 16);
                if (ok) { result += QChar(code); i += 3; }
                else result += text[i];
            }
            else result += text[i];
        } else {
            result += text[i];
        }
    }
    return result;
}

void FindReplaceDialog::doFindNext(bool forward) {
    auto *e = getEditor();
    if (!e) {
        setDialogStatus(tr("No editor tab active"), true);
        return;
    }
    QString text = comboText(m_findInput);
    if (text.isEmpty()) {
        setDialogStatus(tr("Type something to find"), true);
        return;
    }
    if (m_findInput->findText(text) < 0) m_findInput->insertItem(0, text);

    // Reset the end-of-cycle flag whenever the search context changes —
    // new needle, flipped direction, or first Find Next in this session.
    if (text != m_lastFindText || forward != m_lastFindForward) {
        m_atFindCycleEnd = false;
        m_lastFindText = text;
        m_lastFindForward = forward;
    }

    bool isRegex = m_modeRegex->isChecked();
    QString needle = text;
    if (m_modeExtended->isChecked()) needle = processExtended(needle);
    const SearchSpec spec = searchSpec(needle, isRegex, m_wholeWord->isChecked(),
                                       m_matchCase->isChecked());
    auto findOnce = [&]() {
        if (needsSpanSearch(spec) || e->isLongLineView())
            return selectRustMatch(e, spec, forward);
        return e->findFirst(needle, false, m_matchCase->isChecked(),
                            m_wholeWord->isChecked(), /*wrap=*/false, forward);
    };

    // First attempt: search from cursor forward (or backward) WITHOUT
    // wrap-around. If we find a match we're still mid-cycle; if not, we
    // hit the end of this iteration.
    bool found = findOnce();
    if (found) {
        m_atFindCycleEnd = false;
        setDialogStatus(tr("Found: \"%1\"").arg(text));
        return;
    }

    // Reached end of remaining range. If wrap-around is OFF, just report
    // "not found in remaining document" — never silently jump.
    if (!m_wrapAround->isChecked()) {
        setDialogStatus((forward ? tr("Reached end of document — \"%1\" not found further")
                                 : tr("Reached start of document — \"%1\" not found further"))
                            .arg(text), true);
        return;
    }

    if (!m_atFindCycleEnd) {
        // First Find Next at the end of the cycle — STOP with a notice.
        // Cursor stays at its current position. Second Find Next will
        // actually wrap.
        m_atFindCycleEnd = true;
        setDialogStatus(forward ? tr("Reached end of document — press Find Next again to wrap to top")
                                : tr("Reached start of document — press Find Previous again to wrap to bottom"),
                        true);
        return;
    }

    // Second consecutive Find Next at the end — wrap to the start (or end
    // for backward search) and search again. This RESTARTS the cycle.
    if (forward) {
        e->setCursorPosition(0, 0);
    } else {
        int lastLine = e->lines() - 1;
        if (lastLine < 0) lastLine = 0;
        e->setCursorPosition(lastLine, e->text(lastLine).length());
    }
    found = findOnce();
    if (found) {
        m_atFindCycleEnd = false;
        setDialogStatus((forward ? tr("Search wrapped — resumed from top: \"%1\"")
                                 : tr("Search wrapped — resumed from bottom: \"%1\""))
                            .arg(text));
    } else {
        // Zero matches in the document at all (rare — only if every prior
        // "Found" was on stale text).
        setDialogStatus(tr("Not found anywhere: \"%1\"").arg(text), true);
    }
}

void FindReplaceDialog::findNext() { doFindNext(true); }
void FindReplaceDialog::findPrevious() { doFindNext(false); }

void FindReplaceDialog::doCount() {
    auto *e = getEditor(); if (!e) return;
    QString needle = comboText(m_findInput);
    if (needle.isEmpty()) return;

    if (m_modeExtended->isChecked()) needle = processExtended(needle);

    const SearchSpec spec = searchSpec(needle, m_modeRegex->isChecked(),
                                       m_wholeWord->isChecked(), m_matchCase->isChecked());
    const int count = findSpans(e, spec).size();
    setDialogStatus(npDisplayTemplate(tr("Count: %n match(es) for \"%1\"", nullptr, count)).arg(needle));
}

void FindReplaceDialog::doFindAllCurrent() {
    auto *e = getEditor(); if (!e) return;
    auto *mw = mainWindow(); if (!mw) return;
    QString needle = comboText(m_findInput);
    if (needle.isEmpty()) return;

    if (m_modeExtended->isChecked()) needle = processExtended(needle);

    const SearchSpec spec = searchSpec(needle, m_modeRegex->isChecked(),
                                       m_wholeWord->isChecked(), m_matchCase->isChecked());
    auto positions = findSpans(e, spec);

    // Show results in bottom panel (like Notepad++).
    // v0.1.46 — DO NOT clear(); each search must stack as a new
    // session so the user can see previous queries collapsed below
    // the current one. clear() wipes the entire history and is
    // reserved for an explicit user action (panel close + reopen).
    auto *sr = mw->searchResults();

    // Real path may be empty (unsaved tab) — stored as-is so double-
    // click activates the existing tab instead of opening "Untitled".
    QString filePath = e->filePath();
    QString fileName = filePath.isEmpty() ? tr("Untitled") : filePath;

    // The spans are UTF-8 byte offsets into the document's own bytes: one
    // pass over those bytes gives every hit's line.
    const DocBytes doc = docBytes(e);
    const QVector<HitLines::Line> results = HitLines::linesOf(doc.data, doc.len, positions);

    // v0.1.45 — open a new session FIRST so files+lines land under
    // the new top-level row (Notepad++-style stacked history). Final
    // setHeader updates that row's label with the totals.
    sr->beginSession(needle);
    sr->addFileSection(filePath, results.size(), fileName);
    for (const auto &r : results)
        sr->addResultLine(r.number, r.text, needle);
    sr->setHeader(needle, results.size(), 1);

    // Show the panel
    sr->setVisible(true);
    mw->vertSplitter()->setSizes({500, 200});

    setDialogStatus(npDisplayTemplate(
        tr("Find All in Current Document: %n hit(s)", nullptr, int(positions.size()))));
}

void FindReplaceDialog::doFindAllOpened() {
    auto *mw = mainWindow(); if (!mw) return;
    QString needle = comboText(m_findInput);
    if (needle.isEmpty()) return;

    if (m_modeExtended->isChecked()) needle = processExtended(needle);

    auto *sr = mw->searchResults();
    // v0.1.45 — open a new stacked session instead of wiping history.
    // Users can still hit "Clear" via the panel UI to reset everything.
    sr->beginSession(needle);

    int totalHits = 0;
    int fileCount = 0;

    auto *tabs = mw->findChild<QTabWidget *>();
    if (!tabs) return;

    for (int t = 0; t < tabs->count(); t++) {
        auto *ed = qobject_cast<Editor *>(tabs->widget(t));
        if (!ed) continue;

        QString name = ed->filePath().isEmpty() ? tabs->tabText(t) : ed->filePath();
        const SearchSpec spec = searchSpec(needle, m_modeRegex->isChecked(),
                                           m_wholeWord->isChecked(), m_matchCase->isChecked());
        auto positions = findSpans(ed, spec);
        if (positions.isEmpty()) continue;

        fileCount++;
        // Real path (empty for unsaved tabs) as data, tab text as label.
        sr->addFileSection(ed->filePath(), positions.size(), name);

        const DocBytes doc = docBytes(ed);
        for (const auto &r : HitLines::linesOf(doc.data, doc.len, positions)) {
            sr->addResultLine(r.number, r.text, needle);
            totalHits++;
        }
    }

    sr->setHeader(needle, totalHits, fileCount);
    sr->setVisible(true);
    mw->vertSplitter()->setSizes({500, 200});
    // Each count is its own %n message: "1 hit in 1 file", "2 hits in 1 file".
    setDialogStatus(tr("Find All in All Opened: %1 in %2", "%1 = N hit(s), %2 = M file(s)")
                        .arg(npDisplayTemplate(tr("%n hit(s)", nullptr, totalHits)),
                             npDisplayTemplate(tr("%n file(s)", nullptr, fileCount))));
}

void FindReplaceDialog::doReplace() {
    auto *e = getEditor();
    if (!e) { setDialogStatus(tr("No editor tab active"), true); return; }
    QString repl = comboText(m_replInput);
    if (m_rModeExtended->isChecked()) repl = processExtended(repl);

    QString text = comboText(m_replFindInput);
    if (m_rModeExtended->isChecked()) text = processExtended(text);

    const bool isRegex   = m_rModeRegex->isChecked();
    const bool matchCase = m_rMatchCase->isChecked();
    const bool wholeWord = m_rWholeWord->isChecked();

    // Replace only what is actually a match, and only report a replacement that
    // actually happened. This is Notepad++'s processReplace() contract, and the
    // previous code met neither half of it:
    //
    //   * didReplace was set from the mere EXISTENCE of a selection. But
    //     QsciScintilla::replace() quietly does nothing unless a previous
    //     findFirst() armed its internal find state — the situation in every
    //     freshly opened tab. So "Replaced 1 occurrence" printed over an
    //     untouched buffer, and because the code then advanced to the next
    //     match, that occurrence was skipped for good.
    //   * Once findFirst() HAD run, replace() targets the selection whatever it
    //     contains, so replacing with an unrelated selection overwrote text the
    //     user never searched for.
    //
    // Re-finding at the selection's own start both verifies the selection and
    // arms the find state, which is what makes the following replace() real.
    bool didReplace = false;
    const SearchSpec spec = searchSpec(text, isRegex, wholeWord, matchCase);
    if (needsSpanSearch(spec)) {
        // Regex, whole word and non-ASCII text: the spans Count and Replace
        // All use, not QScintilla's byte-based search. The selection must be
        // exactly one of Count's spans; a regex replacement is expanded by
        // the same engine Replace All uses ($1, ${name}), so a single Replace
        // and Replace All agree.
        QString problem;
        if (e->hasSelectedText() && !text.isEmpty()) {
            const long selStart = e->SendScintilla(QsciScintilla::SCI_GETSELECTIONSTART);
            const long selEnd = e->SendScintilla(QsciScintilla::SCI_GETSELECTIONEND);
            // Is the selection itself a match? The first match from its
            // start on must be exactly the selection.
            const DocBytes doc = docBytes(e);
            RustCore::Match m{0, 0};
            SearchSpec here = spec;
            here.wordChars = editorWordChars(e);
            if (TextSearch::findNext(doc.data, doc.len, here, selStart, selStart, true, &m)
                && long(m.start) == selStart && long(m.start + m.length) == selEnd) {
                const QByteArray hit8(doc.data + m.start, int(m.length));
                const QString hit = QString::fromUtf8(hit8);
                if (!spec.regex) {
                    e->replaceSelectedText(repl);
                    didReplace = true;
                } else {
                // Expanding on the match alone is only right when the pattern
                // matches it alone the same way (no dependence on context).
                const auto self = RustCore::findAll(hit, spec.pattern, true, matchCase, false);
                if (self.size() == 1 && self[0].start == 0
                    && self[0].length == size_t(hit8.size())) {
                    e->replaceSelectedText(
                        RustCore::replaceAll(hit, spec.pattern, regexReplacementTemplate(repl),
                                             true, matchCase));
                    didReplace = true;
                } else {
                    problem = tr("This match depends on the text around it and "
                                 "cannot be replaced on its own; use Replace All");
                }
                }
            }
        }
        if (!problem.isEmpty()) {
            setDialogStatus(problem, true);
            return;
        }
        bool found = selectRustMatch(e, spec, true);
        if (!found && m_rWrapAround->isChecked()) {
            e->setCursorPosition(0, 0);
            found = selectRustMatch(e, spec, true);
        }
        if (didReplace && found)
            setDialogStatus(tr("Replaced 1 occurrence — next match selected"));
        else if (didReplace)
            setDialogStatus(tr("Replaced 1 occurrence — no further matches"));
        else if (found)
            setDialogStatus(tr("Next match selected — press Replace again to replace it"));
        else
            setDialogStatus(tr("Not found: \"%1\"").arg(text), true);
        return;
    }
    if (e->hasSelectedText()) {
        const long selStart = e->SendScintilla(QsciScintilla::SCI_GETSELECTIONSTART);
        const long selEnd   = e->SendScintilla(QsciScintilla::SCI_GETSELECTIONEND);
        int selLine = 0, selIndex = 0, endLine = 0, endIndex = 0;
        e->getSelection(&selLine, &selIndex, &endLine, &endIndex);

        if (!text.isEmpty()
            && e->findFirst(text, isRegex, matchCase, wholeWord,
                            /*wrap*/ false, /*forward*/ true, selLine, selIndex)) {
            const long foundStart = e->SendScintilla(QsciScintilla::SCI_GETSELECTIONSTART);
            const long foundEnd   = e->SendScintilla(QsciScintilla::SCI_GETSELECTIONEND);
            if (foundStart == selStart && foundEnd == selEnd) {
                e->replace(repl);
                didReplace = true;
            }
        }
    }

    // Find next
    bool found = e->findFirst(text, isRegex, matchCase, wholeWord,
                              m_rWrapAround->isChecked(), true);
    if (didReplace && found)
        setDialogStatus(tr("Replaced 1 occurrence — next match selected"));
    else if (didReplace)
        setDialogStatus(tr("Replaced 1 occurrence — no further matches"));
    else if (found)
        setDialogStatus(tr("Next match selected — press Replace again to replace it"));
    else
        setDialogStatus(tr("Not found: \"%1\"").arg(text), true);
}

void FindReplaceDialog::doReplaceAll() {
    auto *e = getEditor(); if (!e) return;
    QString findText = comboText(m_replFindInput);
    QString replText = comboText(m_replInput);
    if (findText.isEmpty()) return;

    if (m_rModeExtended->isChecked()) {
        findText = processExtended(findText);
        replText = processExtended(replText);
    }

    // Add to history
    if (m_replFindInput->findText(findText) < 0) m_replFindInput->insertItem(0, findText);
    if (m_replInput->findText(replText) < 0) m_replInput->insertItem(0, replText);

    const SearchSpec spec = searchSpec(findText, m_rModeRegex->isChecked(),
                                       m_rWholeWord->isChecked(), m_rMatchCase->isChecked());
    int dropped = 0;
    const auto spans = dialogSpans(e, spec, &dropped);
    const int count = spans.size();
    // Zero matches: leave the document untouched (no dirty flag).
    if (count == 0) {
        setDialogStatus(tr("Replace All: 0 occurrences replaced"), true);
        return;
    }

    if (spec.regex) {
        replaceDocument(e, replaceSpans(e->text(), spans, spec, replText, dropped).toUtf8());
    } else {
        const DocBytes doc = docBytes(e);
        replaceDocument(e, TextSearch::spliceAll(doc.data, doc.len, spans, replText.toUtf8()));
    }
    setDialogStatus(npDisplayTemplate(tr("Replace All: %n occurrence(s) replaced", nullptr, int(count))));
}

void FindReplaceDialog::doReplaceAllOpened() {
    auto *mw = mainWindow(); if (!mw) return;
    QString findText = comboText(m_replFindInput);
    QString replText = comboText(m_replInput);
    if (findText.isEmpty()) return;

    if (m_rModeExtended->isChecked()) {
        findText = processExtended(findText);
        replText = processExtended(replText);
    }

    auto *tabs = mw->findChild<QTabWidget *>();
    if (!tabs) return;

    const SearchSpec spec = searchSpec(findText, m_rModeRegex->isChecked(),
                                       m_rWholeWord->isChecked(), m_rMatchCase->isChecked());

    int totalReplaced = 0;
    int filesTouched = 0;

    for (int t = 0; t < tabs->count(); t++) {
        auto *ed = qobject_cast<Editor *>(tabs->widget(t));
        if (!ed || ed->isReadOnly()) continue;

        const QString doc = ed->text();
        int dropped = 0;
        const auto spans = dialogSpans(doc, spec, &dropped);
        const int count = spans.size();
        if (count == 0) continue;

        replaceDocument(ed, replaceSpans(doc, spans, spec, replText, dropped).toUtf8());
        totalReplaced += count;
        ++filesTouched;
    }

    setDialogStatus(tr("Replace All in Opened: %1 across %2", "%1 = N occurrence(s), %2 = M file(s)")
                        .arg(npDisplayTemplate(tr("%n occurrence(s)", nullptr, totalReplaced)),
                             npDisplayTemplate(tr("%n file(s)", nullptr, filesTouched))));
}

void FindReplaceDialog::doFindInFiles() {
    auto *mw = mainWindow(); if (!mw) return;
    QString needle = comboText(m_fifFindInput);
    QString dir = comboText(m_fifDirectory);
    QString filterStr = comboText(m_fifFilters);
    if (needle.isEmpty() || dir.isEmpty()) return;

    // The hit count and the listed lines both come from the same spans as
    // Count in the Find tab.
    const SearchSpec spec = searchSpec(needle, m_fifRegex->isChecked(),
                                       m_fifWholeWord->isChecked(), m_fifMatchCase->isChecked());

    // "*.*" is the legacy Windows "any file" pattern and it is what this dialog
    // offers as its FIRST, default filter. Qt matches wildcards literally, so
    // "*.*" demands a dot in the name — passing it straight to QDirIterator
    // silently skipped Makefile, Dockerfile, LICENSE, README, .gitignore and
    // every other extension-less file, then reported "0 hits" as though the
    // text simply were not there. A search tool that confidently says "not
    // found" about a file it never opened is worse than one that is slow.
    // Notepad++ matches with PathMatchSpec, where "*.*" means any file.
    QStringList filters;
    for (const auto &f : filterStr.split(' ', Qt::SkipEmptyParts))
        filters << (f == QLatin1String("*.*") ? QStringLiteral("*") : f);
    if (filters.isEmpty()) filters << QStringLiteral("*");

    QDir::Filters dirFilters = QDir::Files | QDir::NoDotAndDotDot;
    if (m_fifHidden->isChecked()) dirFilters |= QDir::Hidden;

    QDirIterator::IteratorFlags iterFlags;
    if (m_fifSubfolders->isChecked()) iterFlags = QDirIterator::Subdirectories;

    // Publish hits to the dockable SearchResultsPanel — same stacked-
    // session path Find All uses. The old in-dialog output widget was
    // removed in v0.1.48, so results were silently dropped until now.
    auto *sr = mw->searchResults();
    sr->beginSession(needle);

    QDirIterator it(dir, filters, dirFilters, iterFlags);
    int totalHits = 0, fileCount = 0;

    while (it.hasNext()) {
        QString filePath = it.next();
        QFile file(filePath);
        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) continue;

        // Skip binary/huge files
        if (file.size() > 50 * 1024 * 1024) continue;

        // BOM, else UTF-8 when valid, else the system code page. A bare
        // QTextStream read every file in the system code page, so on Windows
        // a UTF-8 Hindi or CJK file never matched.
        const QString content = NpText::decodeText(file.readAll());

        const auto spans = dialogSpans(content, spec);
        const int count = spans.size();
        if (count == 0) continue;

        fileCount++;
        totalHits += count;

        sr->addFileSection(filePath, (int)count,
                           QDir::toNativeSeparators(filePath));

        const QStringList lines = content.split('\n');
        // Spans are byte offsets: walk the lines once, listing each hit line.
        qint64 lineStart = 0;
        int i = 0, lastListed = -1;
        for (const auto &m : spans) {
            while (i < lines.size()) {
                const qint64 lineEnd = lineStart + lines[i].toUtf8().size();
                if (qint64(m.start) <= lineEnd) break;
                lineStart = lineEnd + 1;
                ++i;
            }
            if (i < lines.size() && i != lastListed) {
                sr->addResultLine(i + 1, lines[i], needle);
                lastListed = i;
            }
        }

        if (fileCount >= 1000) break;
    }

    sr->setHeader(needle, totalHits, fileCount);
    sr->setVisible(true);
    mw->vertSplitter()->setSizes({500, 200});

    if (totalHits == 0)
        setDialogStatus(npDisplayTemplate(tr("Find in Files: 0 hits for \"%1\"")).arg(needle), true);
    else
        setDialogStatus(tr("Find in Files: %1 in %2", "%1 = N hit(s), %2 = M file(s)")
                            .arg(npDisplayTemplate(tr("%n hit(s)", nullptr, totalHits)),
                             npDisplayTemplate(tr("%n file(s)", nullptr, fileCount))));
}

void FindReplaceDialog::doMarkAll() {
    auto *e = getEditor(); if (!e) return;
    QString needle = comboText(m_markFindInput);
    if (needle.isEmpty()) return;

    // Setup indicator. Scintilla SCI_INDICSETFORE wants Win32 COLORREF
    // (0x00BBGGRR), NOT Qt RGB. Previously passed 0x0000FF expecting blue
    // but byte-swap actually rendered pure RED. Now BGR-packed properly
    // for Tailwind blue-500 (#3B82F6) — a "find/search" blue that's
    // visually distinct from the neon-orange double-click match indicator.
    e->SendScintilla(QsciScintilla::SCI_INDICSETSTYLE, 8, QsciScintilla::INDIC_ROUNDBOX);
    {
        QColor markFg("#3B82F6");
        long bgr = (long(markFg.blue()) << 16) | (long(markFg.green()) << 8) | long(markFg.red());
        e->SendScintilla(QsciScintilla::SCI_INDICSETFORE, 8, bgr);
    }
    e->SendScintilla(QsciScintilla::SCI_INDICSETALPHA, 8, 80);
    e->SendScintilla(QsciScintilla::SCI_SETINDICATORCURRENT, 8);

    // The document's length in bytes (UTF-8 mode), without copying it out
    // twice (text(), then toUtf8()) just to measure it.
    const long docLen = e->SendScintilla(QsciScintilla::SCI_GETLENGTH);

    // Clear previous marks if purge checked
    if (m_markPurge->isChecked()) {
        e->SendScintilla(QsciScintilla::SCI_INDICATORCLEARRANGE, 0, docLen);
    }

    const SearchSpec spec = searchSpec(needle, m_markRegex->isChecked(),
                                       m_markWholeWord->isChecked(), m_markCase->isChecked());
    auto positions = findSpans(e, spec);

    // v0.1.87 — cap Mark All to 10000 indicators on very large files.
    // SCI_INDICATORFILLRANGE issues a paint invalidation per call; on a
    // 118 MB file with 100k matches the redraw stalls the UI for seconds.
    // 10000 highlights still gives a strong "many matches" signal without
    // freezing the editor. The result label reports the truncation so
    // users understand the count.
    const bool largeFile = docLen > 50L * 1024 * 1024;
    const size_t cap = largeFile ? size_t{10000} : positions.size();
    const size_t drawCount = std::min<size_t>(cap, positions.size());

    for (size_t i = 0; i < drawCount; ++i) {
        // Each match's OWN length. This used to paint needle.toUtf8().size()
        // bytes at every hit, so marking `\d+` highlighted three characters
        // regardless of how many digits actually matched.
        e->SendScintilla(QsciScintilla::SCI_INDICATORFILLRANGE,
                         (int)positions[i].start, (long)positions[i].length);
    }

    if (largeFile && positions.size() > cap) {
        setDialogStatus(
            npDisplayTemplate(tr("Marked first %1 of %n occurrence(s) — capped for performance on large files",
                                 nullptr, int(positions.size())))
                .arg(npDisplayNumber(qint64(drawCount))));
    } else {
        setDialogStatus(npDisplayTemplate(tr("Marked %n occurrence(s)", nullptr, int(positions.size()))));
    }
}

// ═══════════════════════════════════════
// Show methods
// ═══════════════════════════════════════

void FindReplaceDialog::showFind() {
    m_tabs->setCurrentIndex(0);
    auto *e = getEditor();
    if (e && e->hasSelectedText()) m_findInput->setCurrentText(e->selectedText());
    m_findInput->setFocus();
    m_findInput->lineEdit()->selectAll();
    show(); raise();
}

void FindReplaceDialog::showReplace() {
    m_tabs->setCurrentIndex(1);
    auto *e = getEditor();
    if (e && e->hasSelectedText()) m_replFindInput->setCurrentText(e->selectedText());
    m_replFindInput->setFocus();
    show(); raise();
}

void FindReplaceDialog::showFindInFiles() {
    m_tabs->setCurrentIndex(2);
    m_fifFindInput->setFocus();
    show(); raise();
}

void FindReplaceDialog::showMark() {
    m_tabs->setCurrentIndex(3);
    m_markFindInput->setFocus();
    show(); raise();
}

void FindReplaceDialog::showGoto() {
    m_tabs->setCurrentIndex(4);
    m_gotoInput->setFocus();
    m_gotoInput->selectAll();
    show(); raise();
}

QList<QWidget *> FindReplaceDialog::typingFields() const {
    return {m_findInput->lineEdit(), m_replFindInput->lineEdit(), m_replInput->lineEdit(),
            m_fifFindInput->lineEdit(), m_markFindInput->lineEdit(), m_gotoInput};
}
