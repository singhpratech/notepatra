// SPDX-License-Identifier: GPL-3.0-or-later

#include "preview_pane.h"
#include "fonts.h"

#include "config.h"
#include "editor.h"
#include "sql_notebook.h"
#include "themes.h"

#include <QDesktopServices>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QImage>
#include <QLabel>
#include <QScrollBar>
#include <QStackedWidget>
#include <QTextBrowser>
#include <QTimer>
#include <QToolButton>
#include <QUrl>
#include <QVBoxLayout>

#ifdef NOTEPATRA_WITH_WEBENGINE
#include <QWebEnginePage>
#include <QWebEngineProfile>
#include <QWebEngineSettings>
#include <QWebEngineUrlRequestInterceptor>
#include <QWebEngineView>
#endif

namespace {

#ifdef NOTEPATRA_WITH_WEBENGINE
// The pane shows ONE document: our own setHtml loads. A previewed file cannot
// navigate the pane (meta refresh, forms, iframes); http(s)/mailto links open externally.
class PreviewWebPage : public QWebEnginePage {
public:
    using QWebEnginePage::QWebEnginePage;
protected:
    bool acceptNavigationRequest(const QUrl &url, NavigationType type, bool isMainFrame) override {
        if (type == NavigationTypeTyped && isMainFrame) return true;
        if (type == NavigationTypeLinkClicked) {
            const QString s = url.scheme().toLower();
            if (s == QLatin1String("http") || s == QLatin1String("https") || s == QLatin1String("mailto"))
                QDesktopServices::openUrl(url);
        }
        return false;
    }
};

// Every request the preview page makes passes here: only local schemes load, never a subframe.
class PreviewRequestBlocker : public QWebEngineUrlRequestInterceptor {
public:
    explicit PreviewRequestBlocker(PreviewPane::WebRequestLog *log, QObject *parent)
        : QWebEngineUrlRequestInterceptor(parent), m_log(log) {}
    void interceptRequest(QWebEngineUrlRequestInfo &info) override {
        const bool allow = PreviewPane::isLocalPreviewUrl(info.requestUrl()) &&
                           info.resourceType() != QWebEngineUrlRequestInfo::ResourceTypeSubFrame;
        info.block(!allow);
        if (!allow) {
            ++m_log->blocked;
            return;
        }
        m_log->allowed.append(info.requestUrl().toString().left(200));
        if (m_log->allowed.size() > 50) m_log->allowed.removeFirst();
    }
private:
    PreviewPane::WebRequestLog *m_log;
};
#endif

QString blend(const QColor &from, const QColor &to, qreal k) {
    return QColor(qRound(from.red() + (to.red() - from.red()) * k),
                  qRound(from.green() + (to.green() - from.green()) * k),
                  qRound(from.blue() + (to.blue() - from.blue()) * k))
        .name();
}

// Translated where it is shown: tr(kPlaceholderText) in PreviewPane.
const char *const kPlaceholderText = QT_TRANSLATE_NOOP(
    "PreviewPane",
    "Preview shows Markdown, HTML, Jupyter notebooks (.ipynb) and SQL notebooks "
    "(cells separated by -- %%).");

// QWebEngineView::setHtml goes through a data: URL capped at 2 MB.
constexpr int kMaxWebHtmlChars = 1500 * 1024;

// One line that elides on the right instead of widening the pane; keeps the full text.
class ElidedLabel : public QLabel {
public:
    explicit ElidedLabel(bool alwaysTip) : m_alwaysTip(alwaysTip) {
        setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
    }
    void setFullText(const QString &text) {
        m_full = text;
        updateElision();
    }
    QString fullText() const { return m_full; }
    QSize minimumSizeHint() const override { return {0, QLabel::minimumSizeHint().height()}; }

protected:
    void resizeEvent(QResizeEvent *event) override {
        QLabel::resizeEvent(event);
        updateElision();
    }

private:
    void updateElision() {
        const int avail = contentsRect().width() - 2 * margin() - 2 * qMax(0, indent());
        const QString shown = fontMetrics().elidedText(m_full, Qt::ElideRight, qMax(0, avail));
        if (shown != text()) setText(shown);
        const QString tip = (m_alwaysTip || shown != m_full) ? m_full : QString();
        if (tip != toolTip()) setToolTip(tip);
    }
    QString m_full;
    bool m_alwaysTip;
};

ElidedLabel *elided(QLabel *label) { return static_cast<ElidedLabel *>(label); }

} // namespace

PreviewPane::PreviewPane(QWidget *parent) : QWidget(parent) {
    setObjectName(QStringLiteral("previewPane"));
    setMinimumWidth(160);
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    m_headerRow = new QWidget;
    m_headerRow->setObjectName(QStringLiteral("previewPaneHeaderRow"));
    m_headerRow->setAttribute(Qt::WA_StyledBackground, true);
    auto *headerLayout = new QHBoxLayout(m_headerRow);
    headerLayout->setContentsMargins(0, 0, 4, 0);
    headerLayout->setSpacing(4);
    auto *header = new ElidedLabel(false);
    header->setFullText(tr("Preview"));
    m_header = header;
    m_header->setObjectName(QStringLiteral("previewPaneHeader"));
    m_header->setMinimumHeight(24);
    headerLayout->addWidget(m_header, 1);
    m_openBtn = new QToolButton;
    m_openBtn->setObjectName(QStringLiteral("previewPaneOpenInBrowser"));
    m_openBtn->setText(tr("Open in browser"));
    m_openBtn->setToolButtonStyle(Qt::ToolButtonTextOnly);
    m_openBtn->setAutoRaise(true);
    m_openBtn->setVisible(false);
    connect(m_openBtn, &QToolButton::clicked, this, [this]() {
        const QString path = m_editor ? m_editor->filePath() : QString();
        if (m_mode == Mode::Html && !path.isEmpty()) QDesktopServices::openUrl(QUrl::fromLocalFile(path));
    });
    headerLayout->addWidget(m_openBtn, 0, Qt::AlignVCenter);
    layout->addWidget(m_headerRow);

    m_hint = new ElidedLabel(true);
    m_hint->setObjectName(QStringLiteral("previewPaneHint"));
    m_hint->setVisible(false);
    layout->addWidget(m_hint);

    m_stack = new QStackedWidget;
    m_placeholder = new QLabel(tr(kPlaceholderText));
    m_placeholder->setObjectName(QStringLiteral("previewPanePlaceholder"));
    m_placeholder->setWordWrap(true);
    m_placeholder->setAlignment(Qt::AlignCenter);
    m_placeholder->setMargin(16);
    m_stack->addWidget(m_placeholder);

    m_browser = new QTextBrowser;
    m_browser->setObjectName(QStringLiteral("previewPaneBrowser"));
    m_browser->setOpenLinks(false);
    m_browser->setOpenExternalLinks(true);
    m_browser->setFrameShape(QFrame::NoFrame);
    connect(m_browser, &QTextBrowser::anchorClicked, this, [this](const QUrl &url) {
        if (url.scheme().isEmpty() && url.path().isEmpty() && url.hasFragment()) {
            m_browser->scrollToAnchor(url.fragment());
            return;
        }
        const QString scheme = url.scheme().toLower();
        if (scheme == QLatin1String("http") || scheme == QLatin1String("https") ||
            scheme == QLatin1String("mailto"))
            QDesktopServices::openUrl(url);
    });
    m_stack->addWidget(m_browser);

    m_sql = new SqlNotebookWidget;
    m_stack->addWidget(m_sql);
    layout->addWidget(m_stack, 1);

    m_debounce = new QTimer(this);
    m_debounce->setSingleShot(true);
    m_debounce->setInterval(kDebounceMs);
    connect(m_debounce, &QTimer::timeout, this, &PreviewPane::refreshNow);
}

PreviewPane::Mode PreviewPane::modeFor(const Editor *ed) {
    if (!ed) return Mode::None;
    const QString path = ed->filePath();
    const QString suffix = QFileInfo(path).suffix().toLower();
    if (suffix == QLatin1String("ipynb")) return Mode::Notebook;
    const QString lang = ed->language();
    if (lang == QLatin1String("Markdown")) return Mode::Markdown;
    if (lang == QLatin1String("SQL")) return Mode::SqlNotebook;
    if (lang == QLatin1String("HTML") &&
        (path.isEmpty() || suffix == QLatin1String("html") || suffix == QLatin1String("htm") ||
         suffix == QLatin1String("xhtml")))
        return Mode::Html;
    return Mode::None;
}

bool PreviewPane::isLocalPreviewUrl(const QUrl &url) {
    const QString s = url.scheme().toLower();
    return s == QLatin1String("file") || s == QLatin1String("data") || s == QLatin1String("qrc");
}

QString PreviewPane::headerText() const {
    return m_header ? elided(m_header)->fullText() : QString();
}

QString PreviewPane::hintText() const {
    return m_hint && !m_hint->isHidden() ? elided(m_hint)->fullText() : QString();
}

void PreviewPane::setHint(const QString &text) {
    elided(m_hint)->setFullText(text);
    m_hint->setVisible(!text.isEmpty());
}

void PreviewPane::updateOpenButton() {
    const bool html = m_mode == Mode::Html;
    m_openBtn->setVisible(html);
    if (!html) return;
    const Editor *ed = m_editor.data();
    const bool saved = ed && !ed->filePath().isEmpty();
    m_openBtn->setEnabled(saved);
    if (!saved)
        m_openBtn->setToolTip(tr("Save the file to open it in a browser"));
    else if (ed->isModified())
        m_openBtn->setToolTip(tr("Open the saved file in your default browser. It shows the last saved "
                                 "version; unsaved edits are not included."));
    else
        m_openBtn->setToolTip(tr("Open the saved file in your default browser"));
}

void PreviewPane::setSource(Editor *ed) {
    if (m_textConn) disconnect(m_textConn);
    if (m_identityConn) disconnect(m_identityConn);
    if (m_modifiedConn) disconnect(m_modifiedConn);
    m_editor = ed;
    if (ed) {
        m_textConn = connect(ed, &QsciScintilla::textChanged, this, &PreviewPane::scheduleRefresh);
        m_identityConn = connect(ed, &Editor::documentIdentityChanged, this, &PreviewPane::onIdentityChanged);
        // Fires on save and on the first edit after it, not per keystroke.
        m_modifiedConn = connect(ed, &QsciScintilla::modificationChanged, this, &PreviewPane::updateOpenButton);
    }
    m_debounce->stop();
    m_dirty = true;
    m_sourceChanged = true;
    if (isVisible()) {
        refreshNow();
        return;
    }
    const Mode previous = m_mode;
    m_mode = modeFor(ed);
    if (previous != m_mode) emit modeChanged();
}

void PreviewPane::scheduleRefresh() {
    m_dirty = true;
    if (isVisible()) m_debounce->start();
}

void PreviewPane::onIdentityChanged() {
    m_dirty = true;
    if (m_identityPending) return;
    m_identityPending = true;  // Save As emits twice when the language changes too
    QTimer::singleShot(0, this, [this]() {
        m_identityPending = false;
        if (isVisible()) {
            refreshNow();
            return;
        }
        const Mode previous = m_mode;
        m_mode = modeFor(m_editor.data());
        if (previous != m_mode) emit modeChanged();
    });
}

void PreviewPane::showEvent(QShowEvent *event) {
    QWidget::showEvent(event);
    if (m_chromeDirty) applyChrome();
    if (m_dirty) QTimer::singleShot(0, this, &PreviewPane::refreshNow);
}

void PreviewPane::onThemeChanged() {
    m_chromeDirty = true;
    m_dirty = true;
    if (isVisible()) refreshNow();
}

void PreviewPane::applyChrome() {
    m_chromeDirty = false;
    const Theme t = resolveTheme(Config::instance().theme);
    const bool dark = t.editorBg.lightness() < 128;
    NotebookRender::Colors &c = m_colors;
    c.bg = t.editorBg.name();
    c.fg = t.editorFg.name();
    c.dimFg = blend(t.editorBg, t.editorFg, 0.6);
    c.codeBg = blend(t.editorBg, t.editorFg, 0.10);
    c.border = blend(t.editorBg, t.editorFg, 0.25);
    c.accent = dark ? QStringLiteral("#4EC9B0") : QStringLiteral("#0B7A75");
    c.linkFg = dark ? QStringLiteral("#7EC8FF") : QStringLiteral("#1A5FB4");

    m_headerRow->setStyleSheet(QStringLiteral(
        "#previewPaneHeaderRow { background: %1; border-bottom: 1px solid %3; }"
        "#previewPaneHeader { font-weight: 600; padding: 3px 8px; background: transparent; color: %2; }"
        "#previewPaneOpenInBrowser { color: %2; background: transparent; border: 1px solid %3; "
        "border-radius: 3px; padding: 1px 6px; }"
        "#previewPaneOpenInBrowser:hover { background: %4; border-color: %3; }"
        "#previewPaneOpenInBrowser:pressed { background: %5; border-color: %3; }"
        "#previewPaneOpenInBrowser:disabled { color: %6; }")
        .arg(t.tabBg.name(), t.tabFg.name(), t.tabBorder.name(), t.tabActiveBg.name(),
             blend(t.tabBg, t.tabFg, 0.15), blend(t.tabBg, t.tabFg, 0.45)));
    m_hint->setStyleSheet(QStringLiteral(
        "QLabel { padding: 2px 8px; background: %1; color: %2; border-bottom: 1px solid %3; }")
        .arg(c.bg, c.dimFg, c.border));
    m_placeholder->setStyleSheet(
        QStringLiteral("QLabel { background: %1; color: %2; }").arg(c.bg, c.dimFg));
    m_browser->setStyleSheet(
        QStringLiteral("QTextBrowser { background: %1; color: %2; border: none; }").arg(c.bg, c.fg));
    m_browser->document()->setDefaultStyleSheet(QStringLiteral(
        "body { color: %1; }"
        "a { color: %2; }"
        "pre, code { background-color: %3; font-family: '%6', monospace; }"
        "table { border-color: %4; }"
        "th { background-color: %3; }"
        "td, th { border-color: %4; padding: 4px; }"
        "blockquote { color: %5; }")
        .arg(c.fg, c.linkFg, c.codeBg, c.border, c.dimFg, notepatraMonoFamily()));
    m_sql->applyColors(c);
}

void PreviewPane::showPlaceholder(const QString &text) {
    m_placeholder->setText(text);
    m_stack->setCurrentWidget(m_placeholder);
}

void PreviewPane::setBrowserHtml(const QString &html, const QString &baseDir) {
    QScrollBar *sb = m_browser->verticalScrollBar();
    const int scroll = sb ? sb->value() : 0;
    if (!baseDir.isEmpty()) {
        m_browser->document()->setBaseUrl(QUrl::fromLocalFile(baseDir + QLatin1Char('/')));
        m_browser->setSearchPaths({baseDir});  // relative <img src> resolve against the file's folder
    }
    m_browser->document()->setHtml(html);
    if (sb) sb->setValue(scroll);
    m_stack->setCurrentWidget(m_browser);
}

void PreviewPane::refreshNow() {
    m_debounce->stop();
    m_dirty = false;
    if (m_chromeDirty) applyChrome();
    Editor *ed = m_editor.data();
    const Mode previous = m_mode;
    m_mode = modeFor(ed);

    const QString path = ed ? ed->filePath() : QString();
    const QString name = path.isEmpty() ? tr("untitled") : QFileInfo(path).fileName();
    const QString dir = path.isEmpty() ? QString() : QFileInfo(path).absolutePath();
    ElidedLabel *header = elided(m_header);
    switch (m_mode) {
    case Mode::Markdown: header->setFullText(tr("Markdown preview — %1").arg(name)); break;
    case Mode::Html: header->setFullText(tr("HTML preview — %1").arg(name)); break;
    case Mode::Notebook: header->setFullText(tr("Notebook — %1").arg(name)); break;
    case Mode::SqlNotebook: header->setFullText(tr("SQL notebook — %1").arg(name)); break;
    case Mode::None: header->setFullText(tr("Preview")); break;
    }
    updateOpenButton();
    // Only HTML that was actually rendered gets a hint.
    QString hint;
    bool basicHtml = false;

    if (m_mode == Mode::None) {
        showPlaceholder(tr(kPlaceholderText));
    } else if (ed->length() > kMaxPreviewChars) {
        showPlaceholder(tr("This file is too large to preview."));
    } else {
        const QString text = ed->text();
        const NotebookRender::Colors &c = m_colors;
        if (m_mode == Mode::Markdown) {
            setBrowserHtml(NotebookRender::markdownToHtml(text, &c), dir);
        } else if (m_mode == Mode::Html) {
#ifdef NOTEPATRA_WITH_WEBENGINE
            if (text.size() <= kMaxWebHtmlChars) {
                if (!m_web) {
                    // Off-the-record profile of its own, so the blocker never touches other web views.
                    m_webProfile = new QWebEngineProfile(this);
                    m_webProfile->setHttpCacheType(QWebEngineProfile::MemoryHttpCache);
                    m_webProfile->setUrlRequestInterceptor(new PreviewRequestBlocker(&m_webLog, m_webProfile));
                    m_web = new QWebEngineView;
                    m_web->setPage(new PreviewWebPage(m_webProfile, m_web));
                    // Static preview of an arbitrary file: no scripts, no network; local images/CSS beside the file still load.
                    QWebEngineSettings *ws = m_web->settings();
                    ws->setAttribute(QWebEngineSettings::JavascriptEnabled, false);
                    ws->setAttribute(QWebEngineSettings::LocalContentCanAccessRemoteUrls, false);
                    ws->setAttribute(QWebEngineSettings::LocalContentCanAccessFileUrls, true);
                    ws->setAttribute(QWebEngineSettings::PluginsEnabled, false);
                    ws->setAttribute(QWebEngineSettings::AutoLoadImages, true);
                    m_stack->addWidget(m_web);
                }
                m_web->setHtml(text, path.isEmpty() ? QUrl() : QUrl::fromLocalFile(path));
                m_stack->setCurrentWidget(m_web);
                hint = tr("Scripts are off and nothing is loaded from the network. "
                          "Use Open in browser to run the page.");
            } else {
                setBrowserHtml(text, dir);
                basicHtml = true;
                hint = tr("This file is too large for the full preview, so basic rendering is shown. "
                          "Use Open in browser for the real page.");
            }
#else
            setBrowserHtml(text, dir);
            basicHtml = true;
            hint = tr("Basic rendering: modern CSS and scripts are not shown. "
                      "Use Open in browser for the real page.");
#endif
        } else if (m_mode == Mode::Notebook) {
            QVector<NotebookRender::NotebookImage> images;
            QString err;
            const QString html = NotebookRender::ipynbToHtml(text.toUtf8(), c, &images, &err);
            if (!err.isEmpty()) {
                setBrowserHtml(QStringLiteral("<p>%1</p>")
                                   .arg(NotebookRender::escapeHtml(tr("Cannot render this notebook: %1").arg(err))),
                               dir);
            } else {
                QTextDocument *doc = m_browser->document();
                for (const auto &img : images)
                    doc->addResource(QTextDocument::ImageResource, QUrl(img.name),
                                     QImage::fromData(img.pngBytes, "PNG"));
                setBrowserHtml(html, dir);
            }
        } else if (m_mode == Mode::SqlNotebook) {
            if (m_sourceChanged || previous != Mode::SqlNotebook) m_sql->refreshConnections();
            const QVector<NotebookRender::SqlCell> cells = NotebookRender::splitSqlCells(text);
            m_sql->setCells(cells, ed);
            m_sql->setSeparatorHintVisible(!cells.isEmpty() && !NotebookRender::hasSqlCellSeparators(text));
            m_stack->setCurrentWidget(m_sql);
        }
    }
    if (basicHtml) header->setFullText(tr("HTML preview (basic) — %1").arg(name));
    setHint(hint);
    m_sourceChanged = false;
    if (previous != m_mode) emit modeChanged();
}
