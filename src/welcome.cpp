// SPDX-License-Identifier: GPL-3.0-or-later

#include "welcome.h"
#include "theme_detect.h"
#include "config.h"
#include "fonts.h"
#include "tool_colors.h"
#include "shortcut_hints.h"

#include <QCheckBox>
#include <QCoreApplication>
#include <QDir>
#include <QEvent>
#include <QFileInfo>
#include <QFontMetrics>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QIcon>
#include <QLabel>
#include <QMouseEvent>
#include <QPixmap>
#include <QPushButton>
#include <QScrollArea>
#include <QScrollBar>
#include <QStyle>
#include <QVBoxLayout>
#include <functional>

// Clickable card container — QPushButton with a nested QVBoxLayout was
// clipping the description text because QPushButton's internal sizeHint
// is driven by its text property, not the child layout. Using a QFrame
// that captures mousePressEvent via a std::function callback avoids the
// MOC/signals machinery and lets the layout drive sizing honestly.
namespace {
class ClickableCard : public QFrame {
public:
    explicit ClickableCard(QWidget *parent = nullptr) : QFrame(parent) {
        setCursor(Qt::PointingHandCursor);
        setAttribute(Qt::WA_StyledBackground, true);
    }
    void setOnClick(std::function<void()> cb) { m_cb = std::move(cb); }
protected:
    void mousePressEvent(QMouseEvent *event) override {
        if (event->button() == Qt::LeftButton && m_cb) m_cb();
    }
private:
    std::function<void()> m_cb;
};
}

#ifndef NOTEPATRA_VERSION
#define NOTEPATRA_VERSION "0.0.0-dev"
#endif

namespace {

static bool welcomeIsDark() { return npIsDarkTheme(); }  // "System" resolved

struct WelcomePalette {
    QString bg;
    QString cardBg;
    QString cardHover;
    QString cardBorder;
    QString textPrimary;
    QString textSecondary;
    QString textMuted;
    QString accent;      // fills and borders
    QString onAccent;    // text on an accent fill
    QString shortcutBg;
    QString shortcutText;
    QString accentText;  // the accent as text: AA on bg, cardBg and cardHover
};

static WelcomePalette welcomePalette() {
    if (welcomeIsDark()) {
        return {
            "#1E1E1E", "#252526", "#2D2D2F", "#3E3E42",
            "#E8E6E3", "#B8B5B1", "#6C6C6C",
            npBrandOrange(), "#FFFFFF",
            "#3A3A3A", "#E8E6E3", npBrandOrangeText()
        };
    }
    return {
        "#FAF9F5", "#FFFFFF", "#F5F4EE", "#E5E4DF",
        "#141413", "#54524E", "#8E8C88",
        npBrandOrange(), "#FFFFFF",
        "#E8E6E3", "#3A3A3A", npBrandOrangeText()
    };
}

static QString cardButtonStyle() {
    const auto p = welcomePalette();
    return QString(
        "QPushButton { "
        "  background: %1; "
        "  color: %2; "
        "  border: 1px solid %3; "
        "  border-radius: 8px; "
        "  padding: 14px 18px; "
        "  text-align: left; "
        "  font-size: 13px; "
        "} "
        "QPushButton:hover { background: %4; border-color: %5; }"
    ).arg(p.cardBg, p.textPrimary, p.cardBorder, p.cardHover, p.accent);
}

static QString primaryActionStyle() {
    const auto p = welcomePalette();
    return QString(
        "QPushButton { "
        "  background: %1; "
        "  color: %2; "
        "  border: none; "
        "  border-radius: 6px; "
        "  padding: 10px 20px; "
        "  font-size: 13px; "
        "  font-weight: 600; "
        "} "
        "QPushButton:hover { background: %3; }"
    ).arg(p.accent, p.onAccent, "#B86A4E");
}

static QString secondaryActionStyle() {
    const auto p = welcomePalette();
    return QString(
        "QPushButton { "
        "  background: transparent; "
        "  color: %1; "
        "  border: 1px solid %2; "
        "  border-radius: 6px; "
        "  padding: 10px 20px; "
        "  font-size: 13px; "
        "  font-weight: 500; "
        "} "
        "QPushButton:hover { background: %3; }"
    ).arg(p.textPrimary, p.cardBorder, p.cardHover);
}

} // namespace

WelcomeWidget::WelcomeWidget(QWidget *parent) : QWidget(parent) {
    const auto p = welcomePalette();
    setStyleSheet(QString("WelcomeWidget { background: %1; }").arg(p.bg));

    auto *outer = new QVBoxLayout(this);
    outer->setContentsMargins(0, 0, 0, 0);
    outer->setSpacing(0);

    m_scroll = new QScrollArea;
    m_scroll->setWidgetResizable(true);
    m_scroll->setFrameShape(QFrame::NoFrame);
    m_scroll->setStyleSheet(QString("QScrollArea { background: %1; border: none; }").arg(p.bg));
    m_scroll->setWidget(buildContent());
    outer->addWidget(m_scroll);
}

QWidget *WelcomeWidget::buildContent() {
    const auto p = welcomePalette();
    auto *content = new QWidget;
    content->setStyleSheet(QString("background: %1;").arg(p.bg));
    auto *layout = new QVBoxLayout(content);
    layout->setContentsMargins(60, 40, 60, 40);
    layout->setSpacing(36);

    buildHeroSection(layout);
    buildQuickActions(layout);
    buildRecentFiles(layout);
    buildFeatureCards(layout);
    buildShortcutsSection(layout);
    buildFooter(layout);
    layout->addStretch();
    return content;
}

// The page is put together from translations, key names and the recent
// files: built again in the new interface language, at the same scroll
// position.
void WelcomeWidget::changeEvent(QEvent *event) {
    QWidget::changeEvent(event);
    if (event->type() != QEvent::LanguageChange || !m_scroll) return;
    const int at = m_scroll->verticalScrollBar()->value();
    QWidget *old = m_scroll->takeWidget();
    m_scroll->setWidget(buildContent());
    if (old) old->deleteLater();
    m_scroll->verticalScrollBar()->setValue(at);
}

static QPixmap loadWelcomeLogo(int size) {
    // 1. Qt's standard icon theme lookup — works once install.sh has dropped
    //    icons into ~/.local/share/icons/hicolor (Linux) or on systems with
    //    a configured theme. Returns the highest-res variant available.
    QIcon themed = QIcon::fromTheme(QStringLiteral("notepatra"));
    if (!themed.isNull()) {
        QPixmap pm = themed.pixmap(size, size);
        if (!pm.isNull()) return pm;
    }
    // 2. Try a handful of on-disk locations — handy for dev runs out of a
    //    build tree and for packaged bundles (AppImage/.app/Program Files).
    const QString exeDir = QCoreApplication::applicationDirPath();
    const QStringList candidates = {
        exeDir + "/../share/icons/hicolor/512x512/apps/notepatra.png",
        exeDir + "/../share/icons/hicolor/256x256/apps/notepatra.png",
        exeDir + "/../share/pixmaps/notepatra.png",
        exeDir + "/resources/notepatra.png",
        exeDir + "/../resources/notepatra.png",
        QDir::homePath() + "/.local/share/icons/hicolor/512x512/apps/notepatra.png",
        QDir::homePath() + "/.local/share/icons/hicolor/256x256/apps/notepatra.png",
        // dev fallback when running ./build/notepatra from source checkout
        exeDir + "/../resources/notepatra-512.png",
    };
    for (const QString &path : candidates) {
        QPixmap pm(path);
        if (!pm.isNull()) return pm;
    }
    return QPixmap();
}

void WelcomeWidget::buildHeroSection(QVBoxLayout *parent) {
    const auto p = welcomePalette();

    auto *hero = new QWidget;
    auto *heroLayout = new QVBoxLayout(hero);
    heroLayout->setContentsMargins(0, 20, 0, 0);
    heroLayout->setSpacing(8);

    // Logo above the "Welcome to Notepatra" headline — makes the hero feel
    // like a proper brand moment instead of a wall of text. Silent fallback
    // if the icon can't be located so headless tests don't explode.
    QPixmap logoPm = loadWelcomeLogo(96);
    if (!logoPm.isNull()) {
        auto *logo = new QLabel;
        logo->setPixmap(logoPm.scaled(88, 88, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        logo->setStyleSheet("background: transparent;");
        heroLayout->addWidget(logo);
        heroLayout->addSpacing(6);
    }

    auto *title = new QLabel(tr("Welcome to Notepatra"));
    QFont titleFont = notepatraUiFont();
    titleFont.setPointSize(32);
    titleFont.setWeight(QFont::DemiBold);
    title->setFont(titleFont);
    title->setStyleSheet(QString("color: %1;").arg(p.textPrimary));

    auto *tagline = new QLabel(
        tr("A native C++/Rust code editor with local-first AI (cloud-optional). "
           "Built for the AI era — free forever, no telemetry, no mandatory API key*."));
    QFont taglineFont = notepatraUiFont();
    taglineFont.setPointSize(14);
    tagline->setFont(taglineFont);
    tagline->setStyleSheet(QString("color: %1;").arg(p.textSecondary));
    tagline->setWordWrap(true);

    // v0.1.36 — honest footnote on the "no cloud" claim. Notepatra ships
    // OpenAI-compatible backend support (OpenRouter / OpenAI direct /
    // Anthropic-via-proxy / Gemini-via-OpenRouter / etc.) for users who
    // explicitly opt in. The default backend is Ollama (local), so out
    // of the box nothing leaves the machine — but the asterisk + this
    // line keep the marketing claim aligned with reality.
    auto *taglineNote = new QLabel(
        tr("* You can opt into cloud LLMs (OpenAI / OpenRouter / etc.) in "
           "the AI panel; those requests leave your machine if you do."));
    QFont noteFont = notepatraUiFont();
    noteFont.setPointSize(10);
    taglineNote->setFont(noteFont);
    taglineNote->setStyleSheet(QString("color: %1;").arg(p.textMuted));
    taglineNote->setWordWrap(true);

    auto *version = new QLabel(QString("v%1  ·  Linux · macOS · Windows  ·  GPL-3.0")
                                   .arg(NOTEPATRA_VERSION));
    QFont versionFont = notepatraUiFont();
    versionFont.setPointSize(11);
    version->setFont(versionFont);
    version->setStyleSheet(QString("color: %1;").arg(p.textMuted));

    heroLayout->addWidget(title);
    heroLayout->addWidget(tagline);
    heroLayout->addWidget(taglineNote);
    heroLayout->addSpacing(4);
    heroLayout->addWidget(version);
    parent->addWidget(hero);
}

void WelcomeWidget::buildQuickActions(QVBoxLayout *parent) {
    auto *row = new QHBoxLayout;
    row->setSpacing(10);

    auto *newBtn = new QPushButton(tr("  New file"));
    newBtn->setStyleSheet(primaryActionStyle());
    newBtn->setCursor(Qt::PointingHandCursor);
    connect(newBtn, &QPushButton::clicked, this, &WelcomeWidget::actionNewFile);

    auto *openBtn = new QPushButton(tr("  Open file…"));
    openBtn->setStyleSheet(secondaryActionStyle());
    openBtn->setCursor(Qt::PointingHandCursor);
    connect(openBtn, &QPushButton::clicked, this, &WelcomeWidget::actionOpenFile);

    auto *folderBtn = new QPushButton(tr("  Open folder…"));
    folderBtn->setStyleSheet(secondaryActionStyle());
    folderBtn->setCursor(Qt::PointingHandCursor);
    connect(folderBtn, &QPushButton::clicked, this, &WelcomeWidget::actionOpenFolder);

    row->addWidget(newBtn);
    row->addWidget(openBtn);
    row->addWidget(folderBtn);
    row->addStretch();

    auto *container = new QWidget;
    container->setLayout(row);
    parent->addWidget(container);
}

void WelcomeWidget::buildRecentFiles(QVBoxLayout *parent) {
    const auto &cfg = Config::instance();
    if (cfg.recentFiles.isEmpty()) return;

    const auto p = welcomePalette();

    auto *header = new QLabel(tr("Recent files"));
    QFont hf = notepatraUiFont();
    hf.setPointSize(11);
    hf.setWeight(QFont::DemiBold);
    hf.setLetterSpacing(QFont::AbsoluteSpacing, 0.5);
    header->setFont(hf);
    header->setStyleSheet(QString("color: %1; text-transform: uppercase;").arg(p.textMuted));

    auto *list = new QWidget;
    auto *listLayout = new QVBoxLayout(list);
    listLayout->setContentsMargins(0, 0, 0, 0);
    listLayout->setSpacing(4);

    int shown = 0;
    for (const QString &path : cfg.recentFiles) {
        if (shown >= 8) break;
        QFileInfo fi(path);
        if (!fi.exists()) continue;

        auto *btn = new QPushButton(QString("  %1  ·  %2").arg(fi.fileName(), QDir::toNativeSeparators(fi.absolutePath())));
        btn->setStyleSheet(QString(
            "QPushButton { background: transparent; color: %1; border: none; "
            "padding: 6px 8px; text-align: left; font-size: 13px; border-radius: 4px; }"
            "QPushButton:hover { background: %2; color: %3; }"
        ).arg(p.textSecondary, p.cardHover, p.accentText));
        btn->setCursor(Qt::PointingHandCursor);
        connect(btn, &QPushButton::clicked, this,
                [this, path]() { emit actionOpenRecent(path); });
        listLayout->addWidget(btn);
        ++shown;
    }

    if (shown == 0) return;

    parent->addWidget(header);
    parent->addWidget(list);
}

QWidget *WelcomeWidget::makeFeatureCard(QStyle::StandardPixmap icon, const QString &title,
                                        const QString &description, const QString &actionId,
                                        const QString &accentColor) {
    const auto p = welcomePalette();

    auto *card = new ClickableCard;
    // Allow the card to grow as needed for description word-wrap; the grid
    // column width drives the minimum. Larger min-height gives room for
    // icon + title + 2-3 lines of wrapped description without clipping.
    // Each card also gets a soft shadow on hover and a stronger rest-state
    // border so they read as discrete surfaces on the Welcome canvas
    // rather than a single blurred block.
    card->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::MinimumExpanding);
    card->setMinimumHeight(180);
    // A 3-px accent bar on the left of every card, tinted with the
    // feature's accent colour, gives each tile its own identity — similar
    // to the way Xcode's sidebar + Notion's boards separate blocks.
    card->setStyleSheet(QString(
        "ClickableCard { "
        "  background: %1; "
        "  border: 1px solid %2; "
        "  border-left: 3px solid %3; "
        "  border-radius: 12px; "
        "} "
        "ClickableCard:hover { "
        "  border-color: %3; "
        "  border-left: 3px solid %3; "
        "  background: %4; "
        "}"
    ).arg(p.cardBg, p.cardBorder, accentColor, p.cardHover));

    auto *layout = new QVBoxLayout(card);
    layout->setContentsMargins(18, 16, 18, 16);
    layout->setSpacing(8);

    // QStyle icons, never emoji glyphs: those tofu without a colour-emoji font.
    auto *iconLabel = new QLabel;
    iconLabel->setPixmap(card->style()->standardIcon(icon).pixmap(28, 28));
    iconLabel->setFixedHeight(32);
    iconLabel->setStyleSheet("background: transparent;");

    auto *titleLabel = new QLabel(title);
    QFont tFont = notepatraUiFont();
    tFont.setPointSize(14);
    tFont.setWeight(QFont::DemiBold);
    titleLabel->setFont(tFont);
    titleLabel->setStyleSheet(QString("background: transparent; color: %1;").arg(p.textPrimary));
    titleLabel->setWordWrap(true);

    auto *descLabel = new QLabel(description);
    QFont dFont = notepatraUiFont();
    dFont.setPointSize(11);
    descLabel->setFont(dFont);
    descLabel->setStyleSheet(QString("background: transparent; color: %1; line-height: 1.4;")
                                 .arg(p.textSecondary));
    descLabel->setWordWrap(true);
    descLabel->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::MinimumExpanding);

    layout->addWidget(iconLabel);
    layout->addWidget(titleLabel);
    layout->addWidget(descLabel, 1);   // description takes remaining space

    card->setOnClick([this, actionId]() { emit actionOpenMenu(actionId); });
    return card;
}

void WelcomeWidget::buildFeatureCards(QVBoxLayout *parent) {
    const auto p = welcomePalette();

    auto *header = new QLabel(tr("Everything built-in — no plugins to install"));
    QFont hf = notepatraUiFont();
    hf.setPointSize(11);
    hf.setWeight(QFont::DemiBold);
    hf.setLetterSpacing(QFont::AbsoluteSpacing, 0.5);
    header->setFont(hf);
    header->setStyleSheet(QString("color: %1; text-transform: uppercase;").arg(p.textMuted));
    parent->addWidget(header);

    auto *grid = new QGridLayout;
    grid->setSpacing(18);   // more breathing room so each card is an island
    grid->setContentsMargins(0, 0, 0, 0);

    struct Feat {
        QStyle::StandardPixmap icon;
        QString title, desc, actionId, accent;
    };
    // v0.1.94 — accent hex sourced from notepatraToolAccent() so the
    // Welcome card matches the tab strip AND the feature-toolbar icon
    // for the same tool. Edit colours ONLY in tool_colors.cpp.
    auto hex = [](const char *key) {
        return notepatraToolAccent(QString::fromLatin1(key)).name();
    };
    auto key = [](const char *k) { return Shortcuts::nativeText(QKeySequence(QString::fromLatin1(k))); };
    const QList<Feat> features = {
        // Project Search promoted to slot 1 — the single most-used
        // productivity feature. AI Assistant follows, then the rest.
        {QStyle::SP_FileDialogContentsView, tr("Project Search (%1)").arg(key("Ctrl+Shift+G")),
         tr("Lightning-fast recursive search across file names AND contents. Any size, any language. Exact line:col coordinates — double-click a match to jump the caret to the exact character."),
         "ProjectSearch", hex("ProjectSearch")},
        {QStyle::SP_MessageBoxInformation, tr("AI Assistant"),
         tr("Local-first AI — Ollama · llama.cpp (GGUF) · LM Studio · any OpenAI-compatible server. Cloud backends optional: OpenRouter, OpenAI, Azure, Ollama Cloud. Explain · Find Bugs · Refactor · Tests. Zero telemetry."),
         "AIAssistant", hex("AI")},
        {QStyle::SP_ComputerIcon, tr("Terminal"),
         tr("Built-in shell tab. Run git, npm, make, cargo — without leaving the editor."),
         "Terminal", hex("Terminal")},
        {QStyle::SP_FileDialogDetailedView, tr("Compare"),
         tr("Word-level diff with red/green intra-line highlighting. Pick any two tabs or any file on disk."),
         "Compare", hex("Compare")},
        {QStyle::SP_FileIcon, tr("JSON Tools"),
         tr("Format · Minify · Fix + Format · AI Fix. Fixes trailing commas, unquoted keys, single quotes; says where anything else is wrong."),
         "JSONTools", hex("JSON")},
        {QStyle::SP_FileLinkIcon, tr("HTML Tools"),
         tr("Format with configurable indent, minify, check structure, AI Fix suggestions."),
         "HTMLTools", hex("HTML")},
        {QStyle::SP_DriveHDIcon, tr("SQL Formatter"),
         tr("T-SQL · PL/SQL · MySQL · PostgreSQL · SQLite. UPPERCASE/lowercase keywords, custom indent."),
         "SQLFormatter", hex("SQL")},
        {QStyle::SP_BrowserReload, tr("Bracket Tools"),
         tr("Checks for mismatched brackets / braces / parens. Auto-fix + AI Fix for anything the parser can't repair."),
         "BracketTools", hex("Bracket")},
        {QStyle::SP_DriveNetIcon, tr("REST Client"),
         tr("Built-in HTTP request tester. Pretty-prints JSON responses. Import curl commands."),
         "RESTClient", hex("REST")},
        {QStyle::SP_DirOpenIcon, tr("Noter (%1)").arg(key("Ctrl+Alt+N")),
         tr("Meeting notes. AI Extract pulls a summary + action items; reminders fire while Notepatra runs (Noter tab not required), all in a central Reminders list. Local-first, no bots."),
         "Noter", hex("Noter")},
        {QStyle::SP_DialogYesButton, tr("Password Generator"),
         tr("Random passwords, word passphrases and SSH key pairs (Ed25519 / ECDSA / RSA) from the OS random source, with a real entropy readout. Fully offline · nothing written to disk unless you save a key · the clipboard clears itself after 30 seconds."),
         "PasswordGenerator", hex("Password")},
        {QStyle::SP_FileDialogInfoView, tr("Preview Pane (%1)").arg(key("Ctrl+Shift+V")),
         //: %1 = a keyboard shortcut; "-- %%" is literal SQL notebook cell syntax, keep it.
         tr("Live Markdown and HTML preview beside the editor, a read-only Jupyter .ipynb viewer, and SQL notebook cells (split on \"-- %%\" lines) you run one at a time with %1.").arg(key("Ctrl+Return")),
         "PreviewPane", hex("PreviewPane")},
        {QStyle::SP_FileDialogListView, tr("Data Analyst"),
         tr("The Data mode of the AI dock: ask about your CSV files and saved database connections in plain words and get answers with charts inline. Add sources with Manage Connections…"),
         "DataAnalyst", hex("DataAnalyst")},
        {QStyle::SP_DesktopIcon, tr("Diagram"),
         tr("Write flow charts, ER diagrams and system designs as .npd text with a live canvas beside it. AI Generate, Mermaid import, PNG and PDF export. Tools › Diagram."),
         "Diagram", hex("Diagram")},
        {QStyle::SP_DirLinkIcon, "MCP",
         tr("The notepatra-mcp sidecar lets Claude Desktop and other MCP clients read and edit your open tabs, local only. Every write waits for your Approve in this window. Click for the setup guide."),
         "MCP", hex("MCP")},
    };

    int col = 0, row = 0;
    for (const Feat &f : features) {
        grid->addWidget(makeFeatureCard(f.icon, f.title, f.desc, f.actionId, f.accent), row, col);
        if (++col >= 3) { col = 0; ++row; }
    }

    auto *gridWrap = new QWidget;
    gridWrap->setLayout(grid);
    parent->addWidget(gridWrap);
}

QWidget *WelcomeWidget::makeShortcutRow(const QString &keys, const QString &action, int keyWidth) {
    const auto p = welcomePalette();

    auto *row = new QWidget;
    auto *h = new QHBoxLayout(row);
    h->setContentsMargins(0, 0, 0, 0);
    h->setSpacing(12);

    auto *kb = new QLabel(keys);
    QFont kbFont = notepatraCodeFont();
    kbFont.setPointSize(11);
    kb->setFont(kbFont);
    kb->setStyleSheet(QString(
        "background: %1; color: %2; border-radius: 4px; "
        "padding: 2px 8px; min-width: %3px; max-width: %3px;"
    ).arg(p.shortcutBg, p.shortcutText).arg(keyWidth));

    auto *act = new QLabel(action);
    QFont actFont = notepatraUiFont();
    actFont.setPointSize(12);
    act->setFont(actFont);
    act->setStyleSheet(QString("color: %1;").arg(p.textSecondary));

    h->addWidget(kb);
    h->addWidget(act);
    h->addStretch();
    return row;
}

void WelcomeWidget::buildShortcutsSection(QVBoxLayout *parent) {
    const auto p = welcomePalette();

    auto *header = new QLabel(tr("Essential keyboard shortcuts"));
    QFont hf = notepatraUiFont();
    hf.setPointSize(11);
    hf.setWeight(QFont::DemiBold);
    hf.setLetterSpacing(QFont::AbsoluteSpacing, 0.5);
    header->setFont(hf);
    header->setStyleSheet(QString("color: %1; text-transform: uppercase;").arg(p.textMuted));
    parent->addWidget(header);

    auto *grid = new QGridLayout;
    grid->setHorizontalSpacing(40);
    grid->setVerticalSpacing(4);

    struct SC { QList<QKeySequence> keys; const char *action; };
    auto ks = [](const char *k) { return QKeySequence(QString::fromLatin1(k)); };
    const QList<SC> shortcuts = {
        {{ks("Ctrl+N")},              QT_TRANSLATE_NOOP("WelcomeWidget", "New file")},
        {{ks("Ctrl+O")},              QT_TRANSLATE_NOOP("WelcomeWidget", "Open file")},
        {{ks("Ctrl+S")},              QT_TRANSLATE_NOOP("WelcomeWidget", "Save")},
        {{ks("Ctrl+Shift+S")},        QT_TRANSLATE_NOOP("WelcomeWidget", "Save As…")},
        {{ks("Ctrl+Alt+S")},          QT_TRANSLATE_NOOP("WelcomeWidget", "Save All")},
        {{ks("Ctrl+W")},              QT_TRANSLATE_NOOP("WelcomeWidget", "Close tab")},
        {{ks("Ctrl+F")},              QT_TRANSLATE_NOOP("WelcomeWidget", "Find")},
        {{Shortcuts::replace()},      QT_TRANSLATE_NOOP("WelcomeWidget", "Replace")},
        {{ks("Ctrl+G")},              QT_TRANSLATE_NOOP("WelcomeWidget", "Go to line")},
        {{ks("Ctrl+D")},              QT_TRANSLATE_NOOP("WelcomeWidget", "Duplicate line")},
        {{ks("Ctrl+/")},              QT_TRANSLATE_NOOP("WelcomeWidget", "Toggle comment")},
        {{ks("Ctrl+B")},              QT_TRANSLATE_NOOP("WelcomeWidget", "Jump to matching brace")},
        {{ks("F3"), ks("Shift+F3")},  QT_TRANSLATE_NOOP("WelcomeWidget", "Find next / previous")},
        {Shortcuts::aiAssistant(),    QT_TRANSLATE_NOOP("WelcomeWidget", "AI Assistant")},
        {{Shortcuts::terminal()},     QT_TRANSLATE_NOOP("WelcomeWidget", "Terminal")},
        {{ks("Alt+0")},               QT_TRANSLATE_NOOP("WelcomeWidget", "Fold all")},
    };

    // Key names are translated by Qt ("Strg+Umschalt+A", "Control+Mayúsculas+A"),
    // so the key column is as wide as its widest entry, 216 px at least, and
    // the same in every row.
    QStringList keyTexts;
    QFont kbFont = notepatraCodeFont();
    kbFont.setPointSize(11);
    const QFontMetrics kbMetrics(kbFont);
    int keyWidth = 216;
    for (const SC &sc : shortcuts) {
        // Decided on the English source, never on the translated label.
        keyTexts << (QString::fromUtf8(sc.action).contains(QLatin1Char('/'))
                         ? Shortcuts::nativeText(sc.keys.value(0)) + " / "
                               + Shortcuts::nativeText(sc.keys.value(1))
                         : Shortcuts::hint(sc.keys));
        keyWidth = qMax(keyWidth, kbMetrics.horizontalAdvance(keyTexts.last()) + 2);
    }
    int col = 0, rowIdx = 0;
    for (int i = 0; i < shortcuts.size(); ++i) {
        grid->addWidget(makeShortcutRow(keyTexts.at(i), tr(shortcuts.at(i).action), keyWidth), rowIdx, col);
        if (++col >= 2) { col = 0; ++rowIdx; }
    }

    auto *wrap = new QWidget;
    wrap->setLayout(grid);
    parent->addWidget(wrap);
}

void WelcomeWidget::buildFooter(QVBoxLayout *parent) {
    const auto p = welcomePalette();

    auto *separator = new QFrame;
    separator->setFrameShape(QFrame::HLine);
    separator->setStyleSheet(QString("color: %1; background: %1; max-height: 1px;")
                                 .arg(p.cardBorder));
    parent->addWidget(separator);

    auto *row = new QHBoxLayout;
    row->setContentsMargins(0, 0, 0, 0);
    row->setSpacing(16);

    auto *hint = new QLabel(
        tr("Tip: run <code>ollama pull qwen2.5-coder:3b</code> for a local AI Assistant. "
           "With Ollama, your code stays on your machine. Cloud backends "
           "(OpenAI, OpenRouter, Azure, Ollama Cloud) are available too — opt-in."));
    QFont hintFont = notepatraUiFont();
    hintFont.setPointSize(11);
    hint->setFont(hintFont);
    hint->setStyleSheet(QString("color: %1;").arg(p.textMuted));
    hint->setWordWrap(true);

    auto *dontShow = new QCheckBox(tr("Don't show this tab on startup"));
    dontShow->setStyleSheet(QString("color: %1;").arg(p.textSecondary));
    connect(dontShow, &QCheckBox::toggled, this, [this](bool checked) {
        if (checked) emit actionDismissForever();
    });

    row->addWidget(hint, 1);
    row->addWidget(dontShow);

    auto *wrap = new QWidget;
    wrap->setLayout(row);
    parent->addWidget(wrap);
}
