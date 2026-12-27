// SPDX-License-Identifier: GPL-3.0-or-later

#include "preferences.h"
#include "config.h"
#include "network_policy.h"
#include "numerals.h"
#include "shortcut_hints.h"
#include "typing_auto.h"
#include "typing_schemes.h"
#include "ui_language.h"

#include <QApplication>
#include <QButtonGroup>
#include <QCheckBox>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QFontComboBox>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QLocale>
#include <QMessageBox>
#include <QProxyStyle>
#include <QPushButton>
#include <QRadioButton>
#include <QSignalBlocker>
#include <QSpinBox>
#include <QStackedWidget>
#include <QStyleOptionGroupBox>
#include <QTabWidget>
#include <QUrl>
#include <QVBoxLayout>

#include <memory>

namespace {
// Fusion sizes a group box title from its ink bounds and clips the text it
// draws there: in some fonts a long title lost its last letter.
class WholeTitleStyle : public QProxyStyle {
public:
    WholeTitleStyle() : QProxyStyle(QApplication::style()->objectName()) {}
    QRect subControlRect(ComplexControl cc, const QStyleOptionComplex *opt, SubControl sc,
                         const QWidget *w) const override {
        QRect r = QProxyStyle::subControlRect(cc, opt, sc, w);
        const auto *box = qstyleoption_cast<const QStyleOptionGroupBox *>(opt);
        if (cc != CC_GroupBox || sc != SC_GroupBoxLabel || !box || box->text.isEmpty()) return r;
        QString shown = box->text;
        shown.replace(QStringLiteral("&&"), QStringLiteral("\x01"));
        shown.remove(QLatin1Char('&'));
        shown.replace(QLatin1Char('\x01'), QLatin1Char('&'));
        const int need = opt->fontMetrics.horizontalAdvance(shown) + 2;
        if (r.width() < need) r.setWidth(qMin(need, opt->rect.right() - r.left() + 1));
        return r;
    }
};
}  // namespace

QString PreferencesDialog::nonVendorBaseUrlQuestion(const QString &baseUrl) {
    const QUrl url = QUrl::fromUserInput(baseUrl.trimmed());
    const QString question =
        tr("You are about to send your API key and chat prompts to a "
           "non-vendor host:\n\n    %1\n\n"
           "Only continue if you explicitly trust this host. A malicious "
           "\"faster mirror\" URL is a known way to harvest API keys.\n\n"
           "Continue?").arg(url.host().toLower());
    if (url.scheme() != QLatin1String("http")) return question;
    //: Before "You are about to send your API key...", for a Base URL starting with http://.
    return tr("This Base URL uses plain http://: your API key and chat prompts would travel "
              "unencrypted, readable by anyone on the network between you and this host.") +
           QStringLiteral("\n\n") + question;
}

// v0.1.42 rewrite — every control on every tab is wired to Config.
// Init reads from Config, OK/Apply writes back. Settings-applied signal
// lets MainWindow propagate the change to every open Editor.

PreferencesDialog::PreferencesDialog(QWidget *parent) : QDialog(parent) {
    setWindowTitle(tr("Preferences"));
    setMinimumSize(640, 540);

    auto &cfg = Config::instance();

    auto *layout = new QVBoxLayout(this);
    auto *tabs = new QTabWidget;
    // Every tab in view: no scroll arrows hiding "AI" when the titles are
    // longer (French, German, Portuguese). The tab bar's full width becomes
    // part of the minimum size raised at the end of the constructor.
    tabs->setUsesScrollButtons(false);
    layout->addWidget(tabs);

    // ─── General tab ─────────────────────────────────────────────────
    auto *general = new QWidget;
    auto *gLayout = new QVBoxLayout(general);

    // Interface language. English (the source language) first, then every
    // bundled translation as "native name (English name)", both from QLocale.
    // The code lives in the item's userData; saving never reads the text.
    auto *langGroup = new QGroupBox(tr("Language"));
    auto *langLay = new QVBoxLayout(langGroup);
    auto *langRow = new QHBoxLayout;
    auto *langLabel = new QLabel(tr("Interface language:"));
    auto *langCombo = new QComboBox;
    langCombo->setObjectName(QStringLiteral("uiLanguageCombo"));
    langCombo->addItem(QLocale::languageToString(QLocale::English), UiLanguage::englishCode());
    for (const UiLanguage::Language &l : UiLanguage::availableLanguages())
        langCombo->addItem(UiLanguage::displayName(l), l.code);
    // NOTEPATRA_UI_LANGUAGE overrides the stored choice for this run: show
    // the language in effect, and save only a choice the user makes here.
    // The language choices as the dialog opened (or as the last Apply left
    // them): what counts as "changed" when saving.
    struct LanguageStart {
        bool env = false;     // NOTEPATRA_UI_LANGUAGE in effect, not yet overridden here
        int language = 0;     // langCombo index
        int typing = 0;       // typingCombo index
        bool typingAuto = false;  // "Turn on typing automatically in text" as shown
    };
    auto start = std::make_shared<LanguageStart>();
    start->env = UiLanguage::startupCode(cfg.uiLanguage) != cfg.uiLanguage &&
                 !UiLanguage::inEffect().isEmpty();
    {
        const int idx = langCombo->findData(start->env ? UiLanguage::inEffect() : cfg.uiLanguage);
        langCombo->setCurrentIndex(idx < 0 ? 0 : idx);
    }
    start->language = langCombo->currentIndex();
    langLabel->setBuddy(langCombo);
    langRow->addWidget(langLabel);
    langRow->addWidget(langCombo, 1);
    langLay->addLayout(langRow);
    // Digits of the numbers Notepatra reports (status bar, search counts,
    // View > Summary), offered only while a language with its own digits is
    // selected. Hidden, it keeps (and saves) the stored choice.
    auto *numeralsRow = new QWidget;
    numeralsRow->setObjectName(QStringLiteral("uiNumeralsRow"));
    auto *numeralsLay = new QHBoxLayout(numeralsRow);
    numeralsLay->setContentsMargins(0, 0, 0, 0);
    //: Preferences > General > Language: which digits numbers are shown with.
    numeralsLay->addWidget(new QLabel(tr("Numbers:")));
    //: Numbers option: Devanagari digits; keep the sample digits as they are.
    auto *rbNumeralsNative = new QRadioButton(tr("Devanagari (१२३)"));
    rbNumeralsNative->setObjectName(QStringLiteral("uiNumeralsNative"));
    //: Numbers option: the digits 0-9; keep the sample digits as they are.
    auto *rbNumeralsLatin = new QRadioButton(tr("English (123)"));
    rbNumeralsLatin->setObjectName(QStringLiteral("uiNumeralsLatin"));
    (cfg.uiNumerals == npNumeralsLatin() ? rbNumeralsLatin : rbNumeralsNative)->setChecked(true);
    numeralsLay->addWidget(rbNumeralsNative);
    numeralsLay->addWidget(rbNumeralsLatin);
    numeralsLay->addStretch(1);
    // Phonetic typing language (global; turned on per window with the key).
    auto *typingRow = new QWidget;
    typingRow->setObjectName(QStringLiteral("typingLanguageRow"));
    auto *typingLay = new QHBoxLayout(typingRow);
    typingLay->setContentsMargins(0, 0, 0, 0);
    auto *typingLabel = new QLabel(tr("Typing language:"));
    auto *typingCombo = new QComboBox;
    typingCombo->setObjectName(QStringLiteral("typingLanguageCombo"));
    for (const TypingScheme &sc : npTypingSchemes()) typingCombo->addItem(npTypingSchemeLabel(sc), sc.id);
    {
        const int idx =
            typingCombo->findData(npTypingSchemeFor(cfg.typingScheme, UiLanguage::inEffect()).id);
        typingCombo->setCurrentIndex(idx < 0 ? 0 : idx);
    }
    start->typing = typingCombo->currentIndex();
    typingLabel->setBuddy(typingCombo);
    typingLay->addWidget(typingLabel);
    typingLay->addWidget(typingCombo, 1);
    langLay->addWidget(typingRow);
    //: Preferences > General > Language: %1 = the key that turns phonetic typing on and off.
    auto *typingHint = new QLabel(tr("%1 turns phonetic typing on and off.")
                                      .arg(Shortcuts::nativeText(Shortcuts::phoneticTyping())));
    langLay->addWidget(typingHint);
    // Typing on by itself in text, off in code. Never changed, it follows the
    // interface language in effect (on for Hindi) and saves nothing.
    //: Preferences > General > Language: phonetic typing turns itself on where you write text.
    auto *cbTypingAuto = new QCheckBox(tr("Turn on typing automatically in text"));
    cbTypingAuto->setObjectName(QStringLiteral("typingAutoCheck"));
    //: Tooltip of "Turn on typing automatically in text"; %1 = the key that turns typing on and off.
    cbTypingAuto->setToolTip(tr("On in plain text and Markdown, the Find boxes, the AI prompt and Noter; "
                                "off in code files and in number, path and password fields. "
                                "%1 still turns it on or off where you are.")
                                 .arg(Shortcuts::nativeText(Shortcuts::phoneticTyping())));
    start->typingAuto = npTypingAutoOn(cfg.typingAuto, UiLanguage::inEffect());
    cbTypingAuto->setChecked(start->typingAuto);
    langLay->addWidget(cbTypingAuto);
    typingRow->setVisible(typingCombo->count() > 0);
    typingHint->setVisible(typingCombo->count() > 0);
    cbTypingAuto->setVisible(typingCombo->count() > 0);
    // Digits for the UI (Hindi interface) and for Hindi typing.
    langLay->addWidget(numeralsRow);
    auto syncNumeralsRow = [numeralsRow, langCombo, typingCombo]() {
        numeralsRow->setVisible(
            npLanguageHasNativeDigits(langCombo->currentData().toString()) ||
            npTypingScheme(typingCombo->currentData().toString()).nativeDigits);
    };
    syncNumeralsRow();
    connect(langCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), numeralsRow,
            [syncNumeralsRow](int) { syncNumeralsRow(); });
    connect(typingCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), numeralsRow,
            [syncNumeralsRow](int) { syncNumeralsRow(); });
    gLayout->addWidget(langGroup);

    auto *tbGroup = new QGroupBox(tr("Toolbar"));
    auto *tbLay = new QVBoxLayout(tbGroup);
    auto *cbHideToolbar = new QCheckBox(tr("Hide toolbar"));
    cbHideToolbar->setChecked(cfg.hideToolbar);
    tbLay->addWidget(cbHideToolbar);
    gLayout->addWidget(tbGroup);

    auto *tabGroup = new QGroupBox(tr("Tab Bar"));
    auto *tabLay = new QVBoxLayout(tabGroup);
    auto *cbDoubleClickClose = new QCheckBox(tr("Double-click to close tab"));
    cbDoubleClickClose->setChecked(cfg.doubleClickToCloseTab);
    auto *cbTabsClosable = new QCheckBox(tr("Show close button on each tab"));
    cbTabsClosable->setChecked(cfg.tabsClosable);
    tabLay->addWidget(cbDoubleClickClose);
    tabLay->addWidget(cbTabsClosable);
    gLayout->addWidget(tabGroup);

    auto *welcomeGroup = new QGroupBox(tr("Startup"));
    auto *welcomeLay = new QVBoxLayout(welcomeGroup);
    auto *cbWelcomeOnStart = new QCheckBox(tr("Show Welcome tab on startup (when no session files to restore)"));
    cbWelcomeOnStart->setChecked(cfg.showWelcomeOnStartup);
    welcomeLay->addWidget(cbWelcomeOnStart);
    gLayout->addWidget(welcomeGroup);

    auto *a11yGroup = new QGroupBox(tr("Accessibility"));
    auto *a11yLay = new QVBoxLayout(a11yGroup);
    auto *a11yRow = new QHBoxLayout;
    auto *a11yLabel = new QLabel(tr("Screen-reader support:"));
    auto *a11yCombo = new QComboBox;
    a11yCombo->setObjectName(QStringLiteral("screenReaderSupportCombo"));
    a11yCombo->addItem(tr("Automatic"), QStringLiteral("automatic"));
    a11yCombo->addItem(tr("Always on"), QStringLiteral("always"));
    a11yCombo->setCurrentIndex(cfg.screenReaderSupport == QLatin1String("always") ? 1 : 0);
    a11yLabel->setBuddy(a11yCombo);
    a11yRow->addWidget(a11yLabel);
    a11yRow->addWidget(a11yCombo);
    a11yRow->addStretch();
    a11yLay->addLayout(a11yRow);
    // The explanation goes in the tooltip and the accessible description (what
    // a screen reader announces with the box), not on the page: as a visible
    // note it made General the tallest page and the whole dialog taller.
    const QString a11yWhy =
        tr("Automatic gives a screen reader the full text of each editor while the system "
           "reports one running, and keeps very large files fast otherwise. Choose Always on "
           "if your assistive technology is not detected; typing in very large files is then "
           "slower.");
    a11yLabel->setToolTip(a11yWhy);
    a11yCombo->setToolTip(a11yWhy);
    a11yCombo->setAccessibleDescription(a11yWhy);
    gLayout->addWidget(a11yGroup);

    gLayout->addStretch();
    tabs->addTab(general, tr("General"));

    // ─── Editing tab ─────────────────────────────────────────────────
    auto *editing = new QWidget;
    auto *eLay = new QVBoxLayout(editing);

    auto *fontGroup = new QGroupBox(tr("Font"));
    auto *fontLay = new QVBoxLayout(fontGroup);
    auto *fontFamilyRow = new QHBoxLayout;
    fontFamilyRow->addWidget(new QLabel(tr("Family:")));
    auto *fontFamilyCombo = new QFontComboBox;
    fontFamilyCombo->setFontFilters(QFontComboBox::MonospacedFonts);
    if (!cfg.fontFamily.isEmpty()) fontFamilyCombo->setCurrentFont(QFont(cfg.fontFamily));
    fontFamilyRow->addWidget(fontFamilyCombo, 1);
    auto *cbAllFonts = new QCheckBox(tr("Show all fonts"));
    fontFamilyRow->addWidget(cbAllFonts);
    QObject::connect(cbAllFonts, &QCheckBox::toggled, fontFamilyCombo, [fontFamilyCombo](bool all) {
        fontFamilyCombo->setFontFilters(all ? QFontComboBox::AllFonts : QFontComboBox::MonospacedFonts);
    });
    fontLay->addLayout(fontFamilyRow);

    auto *fontSizeRow = new QHBoxLayout;
    fontSizeRow->addWidget(new QLabel(tr("Size:")));
    auto *fontSizeSpin = new QSpinBox;
    fontSizeSpin->setRange(6, 48);
    fontSizeSpin->setValue(cfg.fontSize > 0 ? cfg.fontSize : 11);
    fontSizeRow->addWidget(fontSizeSpin);
    fontSizeRow->addStretch();
    fontLay->addLayout(fontSizeRow);

    auto *cbSmoothFont = new QCheckBox(tr("Anti-aliased (smooth) font rendering"));
    cbSmoothFont->setChecked(cfg.smoothFont);
    fontLay->addWidget(cbSmoothFont);

    eLay->addWidget(fontGroup);

    auto *caretGroup = new QGroupBox(tr("Caret"));
    auto *cLay = new QHBoxLayout(caretGroup);
    cLay->addWidget(new QLabel(tr("Width:")));
    auto *caretW = new QSpinBox;
    caretW->setRange(1, 3);
    caretW->setValue(qBound(1, cfg.caretWidth, 3));
    cLay->addWidget(caretW);
    cLay->addStretch();
    eLay->addWidget(caretGroup);

    auto *cbHighlightLine = new QCheckBox(tr("Highlight current line"));
    cbHighlightLine->setChecked(cfg.highlightCurrentLine);
    eLay->addWidget(cbHighlightLine);

    auto *cbWordWrap = new QCheckBox(tr("Word wrap"));
    cbWordWrap->setChecked(cfg.wordWrap);
    eLay->addWidget(cbWordWrap);

    auto *cbAutoIndent = new QCheckBox(tr("Auto-indent"));
    cbAutoIndent->setChecked(cfg.autoIndent);
    eLay->addWidget(cbAutoIndent);

    auto *edgeGroup = new QGroupBox(tr("Right-margin guide"));
    auto *edgeLay = new QHBoxLayout(edgeGroup);
    auto *cbShowEdge = new QCheckBox(tr("Show vertical line at column"));
    cbShowEdge->setChecked(cfg.showEdge);
    auto *edgeColumnSpin = new QSpinBox;
    edgeColumnSpin->setRange(20, 500);
    edgeColumnSpin->setValue(cfg.edgeColumn > 0 ? cfg.edgeColumn : 120);
    edgeLay->addWidget(cbShowEdge);
    edgeLay->addWidget(edgeColumnSpin);
    edgeLay->addStretch();
    eLay->addWidget(edgeGroup);

    // ─── Large files (memory budget) ─────────────────────────────────
    auto *memGroup = new QGroupBox(tr("Large files"));
    auto *memLay = new QVBoxLayout(memGroup);
    auto *memRow = new QHBoxLayout;
    memRow->addWidget(new QLabel(tr("Memory limit for opening a file:")));
    auto *memSpin = new QSpinBox;
    memSpin->setRange(1, 64);
    //: unit after the memory-limit number (gigabytes); keep the leading space
    memSpin->setSuffix(tr(" GB"));
    // Config stores MB; round-trip to whole GB for the control.
    memSpin->setValue(qBound(1, (cfg.fileMemoryLimitMb + 512) / 1024, 64));
    memRow->addWidget(memSpin);
    memRow->addStretch();
    memLay->addLayout(memRow);
    auto *memNote = new QLabel(
        tr("Default is 2 GB. Notepatra can still open files larger than this — it "
        "just asks you to confirm first, because the load needs that much free "
        "RAM. Raise the limit if your machine has the memory to spare."));
    memNote->setWordWrap(true);
    {
        QFont nf = memNote->font();
        nf.setItalic(true);
        memNote->setFont(nf);
        QPalette pal = memNote->palette();           // theme-safe muted text
        QColor c = pal.color(QPalette::WindowText);
        c.setAlpha(160);
        pal.setColor(QPalette::WindowText, c);
        memNote->setPalette(pal);
    }
    memLay->addWidget(memNote);
    eLay->addWidget(memGroup);

    eLay->addStretch();
    tabs->addTab(editing, tr("Editing"));

    // ─── Margins tab ─────────────────────────────────────────────────
    auto *margins = new QWidget;
    auto *mLay = new QVBoxLayout(margins);

    auto *foldGroup = new QGroupBox(tr("Fold margin style"));
    auto *fLay = new QVBoxLayout(foldGroup);
    auto *foldCombo = new QComboBox;
    //: one of the fold-margin marker styles listed in this combo box
    foldCombo->addItem(tr("Boxed tree (default)"), "BoxedTree");
    foldCombo->addItem(tr("Circle tree"),          "CircleTree");
    foldCombo->addItem(tr("Plain"),                "Plain");
    foldCombo->addItem(tr("Boxed"),                "Boxed");
    foldCombo->addItem(tr("Circle"),               "Circle");
    foldCombo->addItem(tr("None (no folding)"),    "None");
    {
        int idx = foldCombo->findData(cfg.foldStyle);
        if (idx < 0) idx = 0;
        foldCombo->setCurrentIndex(idx);
    }
    fLay->addWidget(foldCombo);
    mLay->addWidget(foldGroup);

    auto *cbShowLineNumbers = new QCheckBox(tr("Display line numbers"));
    cbShowLineNumbers->setChecked(cfg.showLineNumbers);
    mLay->addWidget(cbShowLineNumbers);

    auto *cbShowBookmarks = new QCheckBox(tr("Display bookmark margin"));
    cbShowBookmarks->setChecked(cfg.showBookmarkMargin);
    mLay->addWidget(cbShowBookmarks);

    auto *cbShowIndentGuides = new QCheckBox(tr("Display indent guides"));
    cbShowIndentGuides->setChecked(cfg.showIndentGuides);
    mLay->addWidget(cbShowIndentGuides);

    auto *cbShowDocRulers = new QCheckBox(tr("Display document rulers (horizontal + vertical)"));
    cbShowDocRulers->setChecked(cfg.showDocumentRulers);
    mLay->addWidget(cbShowDocRulers);

    auto *cbShowCrosshair = new QCheckBox(tr("Show crosshair overlay (caret guide)"));
    cbShowCrosshair->setChecked(cfg.showCrosshair);
    mLay->addWidget(cbShowCrosshair);

    mLay->addStretch();
    tabs->addTab(margins, tr("Margins"));

    // ─── Tab Settings tab ────────────────────────────────────────────
    auto *tabSettings = new QWidget;
    auto *tsLay = new QVBoxLayout(tabSettings);

    auto *tsGroup = new QGroupBox(tr("Tab settings"));
    auto *tsgLay = new QVBoxLayout(tsGroup);

    auto *tsRow = new QHBoxLayout;
    tsRow->addWidget(new QLabel(tr("Tab size (columns):")));
    auto *tabSize = new QSpinBox;
    tabSize->setRange(1, 16);
    tabSize->setValue(qMax(1, cfg.tabWidth));
    tsRow->addWidget(tabSize);
    tsRow->addStretch();
    tsgLay->addLayout(tsRow);

    auto *rbReplaceTabs = new QRadioButton(tr("Replace tabs with spaces"));
    auto *rbUseTabs     = new QRadioButton(tr("Use tab character"));
    auto *tabsBg = new QButtonGroup(this);
    tabsBg->addButton(rbReplaceTabs);
    tabsBg->addButton(rbUseTabs);
    if (cfg.useTabs) rbUseTabs->setChecked(true); else rbReplaceTabs->setChecked(true);
    tsgLay->addWidget(rbReplaceTabs);
    tsgLay->addWidget(rbUseTabs);

    tsLay->addWidget(tsGroup);
    tsLay->addStretch();
    tabs->addTab(tabSettings, tr("Tab Settings"));

    // ─── Auto-Completion tab ─────────────────────────────────────────
    auto *acTab = new QWidget;
    auto *acLay = new QVBoxLayout(acTab);

    auto *cbAutoComplete = new QCheckBox(tr("Enable auto-completion"));
    cbAutoComplete->setChecked(cfg.autoComplete);
    acLay->addWidget(cbAutoComplete);

    auto *acRow = new QHBoxLayout;
    //: N stands for the number chosen in the spin box next to this label
    acRow->addWidget(new QLabel(tr("Trigger after N characters:")));
    auto *acThresh = new QSpinBox;
    acThresh->setRange(1, 10);
    acThresh->setValue(qBound(1, cfg.autoCompleteThreshold, 10));
    acRow->addWidget(acThresh);
    acRow->addStretch();
    acLay->addLayout(acRow);
    acLay->addStretch();
    tabs->addTab(acTab, tr("Auto-Completion"));

    // ─── New Document tab ────────────────────────────────────────────
    auto *newDoc = new QWidget;
    auto *ndLay = new QVBoxLayout(newDoc);

    auto *eolGroup = new QGroupBox(tr("Default line ending for new documents"));
    auto *eolLay = new QVBoxLayout(eolGroup);
    auto *rbCrlf = new QRadioButton(tr("Windows (CR LF)"));
    auto *rbLf   = new QRadioButton(tr("Unix (LF)"));
    auto *rbCr   = new QRadioButton(tr("Macintosh (CR — classic Mac OS)"));
    auto *eolBg = new QButtonGroup(this);
    eolBg->addButton(rbCrlf);
    eolBg->addButton(rbLf);
    eolBg->addButton(rbCr);
    if      (cfg.defaultEol == "Windows") rbCrlf->setChecked(true);
    else if (cfg.defaultEol == "Mac")     rbCr->setChecked(true);
    else                                  rbLf->setChecked(true);
    eolLay->addWidget(rbCrlf);
    eolLay->addWidget(rbLf);
    eolLay->addWidget(rbCr);
    ndLay->addWidget(eolGroup);
    ndLay->addStretch();
    tabs->addTab(newDoc, tr("New Document"));

    // ─── AI Backend tab ──────────────────────────────────────────────
    auto *aiTab = new QWidget;
    auto *aiLay = new QVBoxLayout(aiTab);

    auto *backendGroup = new QGroupBox(tr("AI Backend"));
    auto *backendLay = new QVBoxLayout(backendGroup);

    auto *rbOllama = new QRadioButton(tr("Ollama — ollama serve (default, auto-detect)"));
    auto *rbLlama  = new QRadioButton(tr("llama.cpp — llama-server --port 8080 (loads GGUF directly)"));
    auto *rbOpen   = new QRadioButton(tr("Custom OpenAI-compatible endpoint — set Base URL + key below"));
    auto *aiBg = new QButtonGroup(this);
    aiBg->addButton(rbOllama);
    aiBg->addButton(rbLlama);
    aiBg->addButton(rbOpen);
    const QString be = cfg.aiBackend;
    if (be.compare("llama.cpp", Qt::CaseInsensitive) == 0)         rbLlama->setChecked(true);
    else if (be.startsWith("OpenAI", Qt::CaseInsensitive) ||
             be.compare("custom", Qt::CaseInsensitive) == 0)        rbOpen->setChecked(true);
    else                                                            rbOllama->setChecked(true);
    // A radio button cannot wrap and, by default, may be squeezed below its
    // text, which cut off the long OpenAI-compatible line (translations run
    // longer still). Minimum width = the whole text, so the dialog's minimum
    // (raised at the end of this constructor) makes room for it.
    for (QRadioButton *rb : {rbOllama, rbLlama, rbOpen}) {
        rb->setSizePolicy(QSizePolicy::Minimum, rb->sizePolicy().verticalPolicy());
        backendLay->addWidget(rb);
    }
    aiLay->addWidget(backendGroup);

    auto *urlRow = new QHBoxLayout;
    urlRow->addWidget(new QLabel(tr("Base URL:")));
    auto *urlEdit = new QLineEdit(cfg.aiBaseUrl);
    urlEdit->setPlaceholderText(tr("Leave empty to use the default for the chosen backend"));
    urlRow->addWidget(urlEdit, 1);
    aiLay->addLayout(urlRow);
    // http:// to a public host: refused when typed here (save below). A value
    // stored earlier is kept, so it does not block the other settings, and this
    // note under the field says what is wrong with it.
    const QString insecureBaseUrlText =
        tr("The Base URL uses http:// to a public host. Your API key would "
           "be sent in plaintext and visible to anyone on the network path.\n\n"
           "Use https:// or leave the Base URL empty.");
    auto *insecureUrlNote = new QLabel(insecureBaseUrlText);
    insecureUrlNote->setObjectName(QStringLiteral("insecureBaseUrlNote"));
    insecureUrlNote->setWordWrap(true);
    aiLay->addWidget(insecureUrlNote);
    auto showInsecureNote = [insecureUrlNote](const QString &text) {
        insecureUrlNote->setVisible(NotepatraNetworkPolicy::checkAiBaseUrl(text, QString()) ==
                                    NotepatraNetworkPolicy::AiBaseUrlVerdict::InsecureHttp);
    };
    showInsecureNote(urlEdit->text());
    connect(urlEdit, &QLineEdit::textChanged, insecureUrlNote, showInsecureNote);

    auto *keyRow = new QHBoxLayout;
    keyRow->addWidget(new QLabel(tr("API Key:")));
    auto *keyEdit = new QLineEdit(cfg.aiApiKey);
    keyEdit->setEchoMode(QLineEdit::Password);
    keyEdit->setPlaceholderText(tr("Optional — only needed for OpenAI / OpenRouter / authed endpoints"));
    keyRow->addWidget(keyEdit, 1);
    aiLay->addLayout(keyRow);

    // v0.1.98 — signal that cloud providers exist but are configured in the
    // AI panel (one place for keys), rather than duplicating key fields here.
    // (User: "for OpenRouter, say set it in the AI panel — keep it integrated.")
    auto *cloudNote = new QLabel(
        tr("Looking for OpenRouter, OpenAI, Azure, or Ollama Cloud? Add those in "
        "the AI panel — open it and use its Settings (gear) button to enter the "
        "API key. Cloud backends are configured there so your keys stay in one place."));
    cloudNote->setWordWrap(true);
    {
        QFont nf = cloudNote->font();
        nf.setItalic(true);
        cloudNote->setFont(nf);
        QPalette pal = cloudNote->palette();           // theme-safe muted text
        QColor c = pal.color(QPalette::WindowText);
        c.setAlpha(160);
        pal.setColor(QPalette::WindowText, c);
        cloudNote->setPalette(pal);
    }
    aiLay->addWidget(cloudNote);

    aiLay->addStretch();
    tabs->addTab(aiTab, tr("AI"));

    // ─── OK / Apply / Cancel ─────────────────────────────────────────
    auto *btnRow = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Apply | QDialogButtonBox::Cancel);
    layout->addWidget(btnRow);

    // Single save lambda — used by both OK and Apply. Returns true on success,
    // false if validation rejected the input (dialog stays open so the user can fix it).
    // (Capture by value implicitly includes `this` in C++17; MSVC rejects
    // the explicit `[=, this]` form when -std=c++17 — keep just `[=]`.)
    auto save = [=]() -> bool {
        // ── AI Base URL validation ──
        // Free-form URL that the AI client sends the API key + prompts to.
        // Hard-reject malformed input and plain-http public hosts; warn-and-confirm
        // for any host outside the vendor allowlist (an attacker-controlled "faster mirror"
        // would otherwise harvest API keys silently). Only a value changed in this
        // dialog is checked: a stored one must not block saving anything else.
        using NotepatraNetworkPolicy::AiBaseUrlVerdict;
        switch (NotepatraNetworkPolicy::checkAiBaseUrl(urlEdit->text(),
                                                       Config::instance().aiBaseUrl)) {
        case AiBaseUrlVerdict::Accept:
            break;
        case AiBaseUrlVerdict::Invalid:
            QMessageBox::warning(this, tr("Invalid Base URL"),
                tr("The Base URL does not look like a valid http(s) URL.\n\n"
                   "Example: https://api.openai.com/v1\n"
                   "Or leave empty to use the default for the chosen backend."));
            return false;
        case AiBaseUrlVerdict::InsecureHttp:
            QMessageBox::warning(this, tr("Insecure Base URL"), insecureBaseUrlText);
            return false;
        case AiBaseUrlVerdict::ConfirmNonVendor: {
            const auto reply = QMessageBox::question(
                this, tr("Non-vendor Base URL"), nonVendorBaseUrlQuestion(urlEdit->text()),
                QMessageBox::Yes | QMessageBox::No,
                QMessageBox::No);
            if (reply != QMessageBox::Yes) return false;
            break;
        }
        }

        auto &cfg2 = Config::instance();

        // General. The interface language applies at once (MainWindow, on
        // uiLanguageChosen); with NOTEPATRA_UI_LANGUAGE set, only a choice
        // made here replaces it.
        const bool languagePicked = langCombo->currentIndex() != start->language;
        const QString language = !start->env || languagePicked ? langCombo->currentData().toString()
                                                                : UiLanguage::inEffect();
        if (!start->env || languagePicked)
            cfg2.uiLanguage        = langCombo->currentData().toString();
        cfg2.uiNumerals            = rbNumeralsLatin->isChecked() ? npNumeralsLatin()
                                                                  : npNumeralsNative();
        const bool typingPicked = typingCombo->currentIndex() != start->typing;
        const bool languageChanges = language != UiLanguage::inEffect();
        if (languageChanges && !typingPicked) {
            // A new interface language brings its own typing language and
            // keyboard layout, whatever was picked before; a typing language
            // picked here in the same go wins.
            cfg2.typingScheme.clear();
            cfg2.vkbLayout.clear();
        } else if (languageChanges) {
            cfg2.typingScheme      = typingCombo->currentData().toString();
            cfg2.vkbLayout.clear();
        } else if (typingCombo->count() > 0 && (!cfg2.typingScheme.isEmpty() || typingPicked)) {
            // Stored only once chosen: until then it follows the interface language.
            cfg2.typingScheme      = typingCombo->currentData().toString();
        }
        if (cbTypingAuto->isChecked() != start->typingAuto)
            cfg2.typingAuto        = cbTypingAuto->isChecked() ? 1 : 0;
        cfg2.hideToolbar           = cbHideToolbar->isChecked();
        cfg2.doubleClickToCloseTab = cbDoubleClickClose->isChecked();
        cfg2.tabsClosable          = cbTabsClosable->isChecked();
        cfg2.showWelcomeOnStartup  = cbWelcomeOnStart->isChecked();
        cfg2.screenReaderSupport   = a11yCombo->currentData().toString();

        // Editing
        cfg2.fontFamily            = fontFamilyCombo->currentFont().family();
        cfg2.fontSize              = fontSizeSpin->value();
        cfg2.smoothFont            = cbSmoothFont->isChecked();
        cfg2.caretWidth            = caretW->value();
        cfg2.highlightCurrentLine  = cbHighlightLine->isChecked();
        cfg2.wordWrap              = cbWordWrap->isChecked();
        cfg2.autoIndent            = cbAutoIndent->isChecked();
        cfg2.showEdge              = cbShowEdge->isChecked();
        cfg2.edgeColumn            = edgeColumnSpin->value();
        cfg2.fileMemoryLimitMb     = memSpin->value() * 1024;   // GB → MB

        // Margins
        cfg2.foldStyle             = foldCombo->currentData().toString();
        cfg2.showLineNumbers       = cbShowLineNumbers->isChecked();
        cfg2.showBookmarkMargin    = cbShowBookmarks->isChecked();
        cfg2.showIndentGuides      = cbShowIndentGuides->isChecked();
        cfg2.showDocumentRulers    = cbShowDocRulers->isChecked();
        cfg2.showCrosshair         = cbShowCrosshair->isChecked();

        // Tab Settings
        cfg2.tabWidth              = tabSize->value();
        cfg2.useTabs               = rbUseTabs->isChecked();

        // Auto-Completion
        cfg2.autoComplete          = cbAutoComplete->isChecked();
        cfg2.autoCompleteThreshold = acThresh->value();

        // New Document
        if      (rbCrlf->isChecked()) cfg2.defaultEol = "Windows";
        else if (rbCr->isChecked())   cfg2.defaultEol = "Mac";
        else                          cfg2.defaultEol = "Unix";

        // AI Backend
        if      (rbLlama->isChecked()) cfg2.aiBackend = "llama.cpp";
        else if (rbOpen->isChecked())  cfg2.aiBackend = "OpenAI-compat";
        else                           cfg2.aiBackend = "Ollama";
        cfg2.aiBaseUrl = urlEdit->text().trimmed();
        cfg2.aiApiKey  = keyEdit->text();

        cfg2.save();
        emit uiLanguageChosen(language);
        emit settingsApplied();
        // Apply keeps the dialog open: what it shows is now the starting point.
        if (languagePicked) start->env = false;
        {
            const QSignalBlocker block(typingCombo);
            const int idx = typingCombo->findData(
                npTypingSchemeFor(cfg2.typingScheme, UiLanguage::inEffect()).id);
            if (idx >= 0) typingCombo->setCurrentIndex(idx);
        }
        syncNumeralsRow();
        // Never changed, the box follows the interface language now in effect.
        if (languageChanges) {
            const QSignalBlocker block(cbTypingAuto);
            cbTypingAuto->setChecked(npTypingAutoOn(cfg2.typingAuto, UiLanguage::inEffect()));
        }
        start->language = langCombo->currentIndex();
        start->typing = typingCombo->currentIndex();
        start->typingAuto = cbTypingAuto->isChecked();
        return true;
    };

    QObject::connect(btnRow, &QDialogButtonBox::accepted, this, [this, save]() {
        if (save()) accept();
    });
    QObject::connect(btnRow, &QDialogButtonBox::rejected, this, &PreferencesDialog::reject);
    QObject::connect(btnRow->button(QDialogButtonBox::Apply), &QPushButton::clicked, this, [save]() { save(); });

    // The explicit 640x540 floor above stops the layout from raising the
    // dialog's minimum itself (QLayout::SetDefaultConstraint), so a page wider
    // than 640 px (a long or translated radio button) was cut off. Raise the
    // minimum to what the content needs.
    auto *titleStyle = new WholeTitleStyle;
    titleStyle->setParent(this);
    for (QGroupBox *box : findChildren<QGroupBox *>()) box->setStyle(titleStyle);
    ensurePolished();
    setMinimumSize(minimumSize().expandedTo(layout->totalMinimumSize()));
}

// A wrapped note counts only through height-for-width, which the minimum set
// in the constructor leaves out (and Qt asks a tab page for it only when the
// page in front has a note of its own). The explicit minimum also stops the
// layout from raising it when the window gains a strip later (the on-screen
// keyboard toggle adds one under the content when the dialog is shown). A
// page then got less height than it needs and the layout crushed the controls
// above its note (combos at half height). The minimum height covers every page
// at the minimum width; any wider, the notes wrap into fewer lines. Runs only
// while shown: then the layout has placed the page in front, whose width every
// page shares (before that its width is a placeholder).
void PreferencesDialog::keepPagesWhole() {
    if (!isVisible()) return;
    auto *tabs = findChild<QTabWidget *>(QString(), Qt::FindDirectChildrenOnly);
    QWidget *front = tabs ? tabs->currentWidget() : nullptr;
    auto *stack = front ? qobject_cast<QStackedWidget *>(front->parentWidget()) : nullptr;
    if (!layout() || !stack || front->width() <= 0) return;
    const int pageWidth = front->width() - (width() - minimumWidth());
    int tallest = stack->minimumSizeHint().height();  // what the minimum counts now
    const int counted = tallest;
    for (int i = 0; i < tabs->count(); ++i)
        tallest = qMax(tallest, tabs->widget(i)->heightForWidth(pageWidth));
    const int need = layout()->totalMinimumSize().height() + (tallest - counted);
    if (need > minimumHeight()) setMinimumHeight(need);
}

bool PreferencesDialog::event(QEvent *e) {
    const bool done = QDialog::event(e);
    // Show: after the keyboard toggle took its strip. LayoutRequest: margins
    // or text (a live language switch) changed.
    if (e->type() == QEvent::Show || e->type() == QEvent::LayoutRequest) keepPagesWhole();
    return done;
}
