// SPDX-License-Identifier: GPL-3.0-or-later

#include "diagram_editor.h"

#include "diagram_ai_dialog.h"
#include "diagram_view.h"
#include "mermaid_import.h"
#include "npd_parser.h"
#include "npd_templates.h"

#include <QDialog>
#include <QDialogButtonBox>
#include <QDir>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QFont>
#include <QFontDatabase>
#include <QHBoxLayout>
#include <QLabel>
#include <QMenu>
#include <QMessageBox>
#include <QPalette>
#include <QPlainTextEdit>
#include <QSaveFile>
#include <QSplitter>
#include <QStyle>
#include <QTextBrowser>
#include <QTimer>
#include <QToolButton>
#include <QVBoxLayout>

using namespace NpdTemplates;

DiagramEditor::DiagramEditor(QWidget *parent) : QWidget(parent) {
    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    // ── toolbar ──
    auto *bar = new QWidget(this);
    bar->setObjectName("diagramToolbar");
    auto *barLay = new QHBoxLayout(bar);
    barLay->setContentsMargins(8, 6, 8, 6);
    barLay->setSpacing(6);

    auto *newBtn = makeMenuButton(tr("New", "menu button: new diagram from a template"),
                                  tr("Start a new diagram from a template"));
    auto *newMenu = new QMenu(newBtn);
    newMenu->addAction(tr("Flow chart"), this, [this] { setNpdText(QString::fromUtf8(kFlowTemplate)); m_path.clear(); m_dirty = false; emitTitle(); });
    newMenu->addAction(tr("ER diagram"), this, [this] { setNpdText(QString::fromUtf8(kErTemplate)); m_path.clear(); m_dirty = false; emitTitle(); });
    newMenu->addAction(tr("System design"), this, [this] { setNpdText(QString::fromUtf8(kSystemTemplate)); m_path.clear(); m_dirty = false; emitTitle(); });
    newBtn->setMenu(newMenu);
    barLay->addWidget(newBtn);

    auto *openBtn = new QToolButton(bar);
    openBtn->setText(tr("Open", "verb: open a diagram file"));
    openBtn->setToolButtonStyle(Qt::ToolButtonTextOnly);
    openBtn->setIcon(style()->standardIcon(QStyle::SP_DialogOpenButton));
    openBtn->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    openBtn->setToolTip(tr("Open a .npd diagram file"));
    connect(openBtn, &QToolButton::clicked, this, &DiagramEditor::openFile);
    barLay->addWidget(openBtn);

    auto *saveBtn = new QToolButton(bar);
    saveBtn->setText(tr("Save"));
    saveBtn->setIcon(style()->standardIcon(QStyle::SP_DialogSaveButton));
    saveBtn->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    saveBtn->setToolTip(tr("Save the .npd source"));
    connect(saveBtn, &QToolButton::clicked, this, [this] { saveFile(); });
    barLay->addWidget(saveBtn);

    auto *aiBtn = new QToolButton(bar);
    aiBtn->setText(tr("AI Generate"));
    aiBtn->setToolButtonStyle(Qt::ToolButtonTextOnly);
    aiBtn->setToolTip(tr("Describe a diagram in words; review the generated .npd before inserting"));
    connect(aiBtn, &QToolButton::clicked, this, &DiagramEditor::generateWithAi);
    barLay->addWidget(aiBtn);

    auto *mmBtn = new QToolButton(bar);
    mmBtn->setText(tr("Import Mermaid"));
    mmBtn->setToolButtonStyle(Qt::ToolButtonTextOnly);
    mmBtn->setToolTip(tr("Paste a Mermaid flowchart and convert it to .npd"));
    connect(mmBtn, &QToolButton::clicked, this, &DiagramEditor::importMermaid);
    barLay->addWidget(mmBtn);

    auto *exportBtn = makeMenuButton(tr("Export"), tr("Export the rendered diagram"));
    auto *exportMenu = new QMenu(exportBtn);
    // Only list formats this build can actually produce (native Qt: PNG/JPEG/PDF
    // always; WebP only with the qwebp plugin; SVG/HTML only with Qt Svg).
    for (const QString &fmt : DiagramView::supportedExportFormats()) {
        exportMenu->addAction(fmt, this, [this, fmt] { m_pendingExportFmt = fmt.toLower(); exportAs(); });
    }
    exportBtn->setMenu(exportMenu);
    barLay->addWidget(exportBtn);

    auto *fitBtn = new QToolButton(bar);
    fitBtn->setText(tr("Fit", "button: fit the diagram to the view"));
    fitBtn->setToolButtonStyle(Qt::ToolButtonTextOnly);
    fitBtn->setToolTip(tr("Fit the diagram to the view"));
    connect(fitBtn, &QToolButton::clicked, this, [this] { renderNow(); });
    barLay->addWidget(fitBtn);

    auto *helpBtn = new QToolButton(bar);
    helpBtn->setText(tr("Help"));
    helpBtn->setIcon(style()->standardIcon(QStyle::SP_MessageBoxQuestion));
    helpBtn->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    helpBtn->setToolTip(tr("How to create a diagram + .npd syntax (shapes, icons, arrows)"));
    connect(helpBtn, &QToolButton::clicked, this, &DiagramEditor::showSyntaxHelp);
    barLay->addWidget(helpBtn);

    barLay->addStretch(1);
    m_status = new QLabel(tr("New diagram"), bar);
    m_status->setObjectName("diagramStatus");
    barLay->addWidget(m_status);
    root->addWidget(bar);

    // ── split: source | preview ──
    auto *split = new QSplitter(Qt::Horizontal, this);
    m_edit = new QPlainTextEdit(split);
    m_edit->setObjectName("diagramSource");
    m_edit->setLineWrapMode(QPlainTextEdit::NoWrap);
    m_edit->setTabStopDistance(28);
    const QFont mono = QFontDatabase::systemFont(QFontDatabase::FixedFont);
    m_edit->setFont(mono);
    //: The lines after the blank line are .npd source code: keep them unchanged.
    m_edit->setPlaceholderText(tr("Write .npd here — or pick New ▾ for a template.\n\n"
                                  "node a (Start)\nnode b [Process]\na -> b : go"));
    split->addWidget(m_edit);

    m_preview = new DiagramView(split);
    split->addWidget(m_preview);
    split->setStretchFactor(0, 2);
    split->setStretchFactor(1, 3);
    split->setSizes({420, 680});
    root->addWidget(split, 1);

    // ── live render (debounced) + error surfacing ──
    m_debounce = new QTimer(this);
    m_debounce->setSingleShot(true);
    m_debounce->setInterval(350);
    connect(m_debounce, &QTimer::timeout, this, &DiagramEditor::renderNow);
    connect(m_edit, &QPlainTextEdit::textChanged, this, [this] {
        if (!m_dirty) { m_dirty = true; emitTitle(); }
        scheduleRender();
    });
    connect(m_preview, &DiagramView::renderError, this, [this](const QString &msg) {
        m_status->setText(msg);
        m_status->setStyleSheet("color:#b35900;");
    });

    onThemeChanged();
    setNpdText(QString::fromUtf8(kFlowTemplate));
    m_dirty = false;
    emitTitle();
}

QToolButton *DiagramEditor::makeMenuButton(const QString &text, const QString &tip) {
    auto *b = new QToolButton(this);
    b->setText(text);
    b->setToolTip(tip);
    b->setPopupMode(QToolButton::InstantPopup);
    b->setToolButtonStyle(Qt::ToolButtonTextOnly);
    return b;
}

void DiagramEditor::setNpdText(const QString &text) {
    m_edit->setPlainText(text);
    renderNow();
}

QString DiagramEditor::npdText() const { return m_edit->toPlainText(); }

void DiagramEditor::restoreDocument(const QString &text, const QString &path, bool modified) {
    setNpdText(text);
    m_path = path;
    m_dirty = modified;
    emitTitle();
}

void DiagramEditor::setModified(bool modified) {
    if (m_dirty == modified) return;
    m_dirty = modified;
    emitTitle();
}

void DiagramEditor::scheduleRender() { m_debounce->start(); }

void DiagramEditor::renderNow() {
    const QString src = m_edit->toPlainText();
    m_preview->setSource(src);
    const Npd::Diagram d = Npd::parse(src);
    if (d.ok()) {
        // One whole sentence per singular/plural combination (English output
        // unchanged: "1 node · 2 edges · parsed clean").
        const bool oneNode = d.nodes.size() == 1, oneEdge = d.edges.size() == 1;
        const QString fmt = oneNode ? (oneEdge ? tr("%1 node · %2 edge · parsed clean")
                                               : tr("%1 node · %2 edges · parsed clean"))
                                    : (oneEdge ? tr("%1 nodes · %2 edge · parsed clean")
                                               : tr("%1 nodes · %2 edges · parsed clean"));
        m_status->setText(fmt.arg(d.nodes.size()).arg(d.edges.size()));
        m_status->setStyleSheet("color:#2e7d32;");
    } else {
        //: %1 is a .npd parse error (English; it is shared with the AI and MCP tools).
        const QString fmt = d.nodes.size() == 1 ? tr("%1 · (%2 node)") : tr("%1 · (%2 nodes)");
        m_status->setText(fmt.arg(d.errors.first()).arg(d.nodes.size()));
        m_status->setStyleSheet("color:#b35900;");
    }
}

QString DiagramEditor::templateSource(const QString &kind) {
    if (kind == QLatin1String("flow")) return QString::fromUtf8(kFlowTemplate);
    if (kind == QLatin1String("er")) return QString::fromUtf8(kErTemplate);
    if (kind == QLatin1String("system")) return QString::fromUtf8(kSystemTemplate);
    return QString();
}

void DiagramEditor::newFromTemplate() { setNpdText(QString::fromUtf8(kFlowTemplate)); }

void DiagramEditor::openFile() {
    const QString path = QFileDialog::getOpenFileName(
        this, tr("Open diagram"), QString(), tr("Notepatra diagram (*.npd);;All files (*)"));
    if (path.isEmpty()) return;
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(this, tr("Open diagram"), tr("Could not read:\n%1").arg(path));
        return;
    }
    setNpdText(QString::fromUtf8(f.readAll()));
    m_path = path;
    m_dirty = false;
    emitTitle();
}

bool DiagramEditor::saveFile() {
    QString path = m_path;
    if (path.isEmpty()) {
        path = QFileDialog::getSaveFileName(this, tr("Save diagram"), "diagram.npd",
                                            tr("Notepatra diagram (*.npd)"));
        if (path.isEmpty()) return false;
        if (!path.endsWith(".npd", Qt::CaseInsensitive)) path += ".npd";
    }
    // QSaveFile writes a temporary file and renames it over the target only
    // once every byte is written, so a failed write (disk full, permissions,
    // a vanished folder) leaves the previous file intact. The plain QFile it
    // replaces truncated in place and reported success whatever write() did.
    QSaveFile f(path);
    const QByteArray bytes = m_edit->toPlainText().toUtf8();
    const bool written = f.open(QIODevice::WriteOnly | QIODevice::Text) &&
                         f.write(bytes) == bytes.size() && f.commit();
    if (!written) {
        const QString why = f.errorString();
        f.cancelWriting();
        // The edits stay in the tab, still marked modified.
        const QString shown = QDir::toNativeSeparators(path);
        QMessageBox::warning(this, tr("Save diagram"),
                             why.isEmpty()
                                 ? tr("Could not write:\n%1").arg(shown)
                                 //: %2 is the system's reason the file could not be written.
                                 : tr("Could not write:\n%1\n\n%2").arg(shown, why));
        return false;
    }
    m_path = path;
    m_dirty = false;
    emitTitle();
    return true;
}

void DiagramEditor::exportAs() {
    const QString fmt = m_pendingExportFmt.isEmpty() ? QStringLiteral("png") : m_pendingExportFmt;
    const QString ext = fmt;
    const QString base = m_path.isEmpty() ? QStringLiteral("diagram")
                                          : QFileInfo(m_path).completeBaseName();
    const QString path = QFileDialog::getSaveFileName(
        this, tr("Export diagram"), base + "." + ext,
        //: File-dialog filter; %1 is a format name such as PNG, %2 its extension.
        tr("%1 (*.%2);;All files (*)").arg(fmt.toUpper(), ext));
    if (path.isEmpty()) return;
    if (m_preview->exportTo(fmt, path)) {
        m_status->setText(tr("Exported %1").arg(QFileInfo(path).fileName()));
        m_status->setStyleSheet("color:#2e7d32;");
    }
    // failure path emits renderError → already shown in the status strip
}

void DiagramEditor::generateWithAi() {
    DiagramAiDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted) {
        const QString npd = dlg.resultNpd().trimmed();
        if (!npd.isEmpty()) {
            setNpdText(npd);   // single undoable replace → redo/undo for free
            m_path.clear();
            m_dirty = true;
            emitTitle();
        }
    }
}

void DiagramEditor::importMermaid() {
    QDialog dlg(this);
    dlg.setWindowTitle(tr("Import Mermaid"));
    dlg.resize(560, 460);
    auto *lay = new QVBoxLayout(&dlg);
    lay->addWidget(new QLabel(tr("Paste a Mermaid flowchart, then Import:"), &dlg));
    auto *edit = new QPlainTextEdit(&dlg);
    edit->setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));
    edit->setPlaceholderText("flowchart TD\n"
                             "  A[Start] --> B{OK?}\n"
                             "  B -->|yes| C[Done]\n"
                             "  B -->|no| A");
    lay->addWidget(edit, 1);
    // Why the text could not be imported (another Mermaid type, nothing
    // found). Shown in the dialog, which stays open so the text can be fixed;
    // the diagram is left untouched rather than replaced by an empty one.
    auto *error = new QLabel(&dlg);
    error->setObjectName(QStringLiteral("mermaidImportError"));
    error->setWordWrap(true);
    error->setTextFormat(Qt::PlainText);
    error->setStyleSheet("color:#b35900;");
    error->hide();
    lay->addWidget(error);
    auto *bb = new QDialogButtonBox(QDialogButtonBox::Cancel, &dlg);
    bb->addButton(tr("Import"), QDialogButtonBox::AcceptRole);
    QString npd;
    connect(bb, &QDialogButtonBox::accepted, &dlg, [&] {
        QString why;
        npd = Npd::mermaidToNpd(edit->toPlainText(), &why);
        if (npd.trimmed().isEmpty()) {
            error->setText(why.isEmpty() ? tr("Nothing to import.") : why);
            error->show();
            return;
        }
        dlg.accept();
    });
    connect(bb, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);
    connect(edit, &QPlainTextEdit::textChanged, error, &QLabel::hide);
    lay->addWidget(bb);
    if (dlg.exec() == QDialog::Accepted && !npd.trimmed().isEmpty()) {
        setNpdText(npd);
        m_path.clear();
        m_dirty = true;
        emitTitle();
    }
}

void DiagramEditor::showSyntaxHelp() {
    QDialog dlg(this);
    dlg.setWindowTitle(tr("Diagrams — how to create one"));
    dlg.resize(640, 620);
    auto *lay = new QVBoxLayout(&dlg);
    auto *browser = new QTextBrowser(&dlg);
    browser->setOpenExternalLinks(false);
    //: Rich-text help page: translate the prose; keep the HTML tags and the
    //: .npd source lines inside <pre> and <code> unchanged.
    browser->setHtml(tr(
        "\n"
        "<h2>Three ways to create a diagram</h2>\n"
        "<ol>\n"
        "<li><b>AI Generate</b> — click it, describe what you want in plain English\n"
        "    (\"a login flow with validation; users in a database\"), review the generated\n"
        "    diagram, then Insert. <i>No syntax to learn.</i></li>\n"
        "<li><b>New</b> — start from a Flow, ER, or System template and tweak it.</li>\n"
        "<li><b>Write .npd</b> in the left pane — the canvas on the right updates as you type.\n"
        "    (Or <b>Import Mermaid</b> if you already have a Mermaid flowchart.)</li>\n"
        "</ol>\n"
        "\n"
        "<h3>Shapes — the outline around a node</h3>\n"
        "<pre>node a (Start)          pill   — start / end\n"
        "node b [Process]        box    — default\n"
        "node c {Valid?}         diamond — decision\n"
        "node d ([Users])        cylinder — database</pre>\n"
        "\n"
        "<h3>Icons — rich glyphs</h3>\n"
        "<pre>icon db :database \"Users DB\"</pre>\n"
        "<p>Icon names: <code>database, server, user, patient, hospital, document,\n"
        "cloud, gear, table, process, decision, chart</code>.</p>\n"
        "\n"
        "<h3>Arrows &amp; connections</h3>\n"
        "<pre>a -&gt; b                  arrow a to b\n"
        "a -&gt; b : yes            arrow with a label (space before the colon)\n"
        "a &lt;-&gt; b : sync          bidirectional (label optional)\n"
        "a -.-&gt; b                dashed — async / optional / best-effort\n"
        "a &lt;.-&gt; b                dashed both ways\n"
        "a -&gt; b -&gt; c : ok        chain — a to b, then b to c; label rides the last hop</pre>\n"
        "<p>Colours go on <b>node</b> lines (see below), not on connection lines.</p>\n"
        "\n"
        "<h3>Keep shapes clean — detail on hover</h3>\n"
        "<pre>node dash [Dashboard] :: \"Loads the saved session and open tabs\"</pre>\n"
        "<p>Short text stays in the shape; the full text shows when you hover the node.</p>\n"
        "\n"
        "<h3>Colour individual symbols (optional)</h3>\n"
        "<pre>node start (Start) green\n"
        "node proc  [Process] #1565c0\n"
        "node check {Valid?} orange\n"
        "node err   [Error] red</pre>\n"
        "<p>Add a colour <b>after the shape</b> — a <code>#hex</code> value (<code>#1565c0</code>)\n"
        "or a common name (green, blue, orange, red, teal, purple…). On a <b>light</b> palette\n"
        "(paper, slate) the node is <b>tinted</b>: a soft wash of the colour, a full-strength\n"
        "border and the normal dark text. On a <b>dark</b> palette the node is filled solid with\n"
        "auto-contrast text. Either way it stays readable. Nodes with no colour keep the\n"
        "diagram <b>palette</b>, so leaving them all uncoloured gives the clean monochrome look.</p>\n"
        "<p>Colour works on <b>every node type and every diagram</b> — boxes, pills, decisions,\n"
        "database cylinders (<code>node t ([Table]) green</code>) and icons\n"
        "(<code>icon db :database \"DB\" #1565c0</code>) in flow, ER <em>and</em> system diagrams alike.\n"
        "The colour goes after the shape and before any <code>::</code> hover.</p>\n"
        "\n"
        "<h3>Group, annotate, explain</h3>\n"
        "<pre>group \"Edge tier\" : cdn api      draws a labelled container behind those nodes\n"
        "note api \"Rate-limited to 100 rps\"   a small card pinned beside the node\n"
        "legend dashed \"async\"            legend row — a dashed-line swatch\n"
        "legend #cc785c \"hot path\"        legend row — a colour swatch</pre>\n"
        "<p>Every id in a <code>group</code> must be a real node, and a node can be in\n"
        "<b>one</b> group only. The legend box appears only when you write at least one\n"
        "<code>legend</code> line.</p>\n"
        "\n"
        "<h3>Title, direction, palette, caption</h3>\n"
        "<pre>diagram flow            flow | er | system\n"
        "title \"User Login\"\n"
        "direction LR            TB (top-down, default) | LR (left-to-right)\n"
        "palette auto            auto | paper | slate | clay | ocean | forest | mono | default\n"
        "textbox \"A caption shown under the diagram.\"</pre>\n"
        "<p><b>auto</b> (the default when you write no palette line) follows the app theme:\n"
        "the light <b>paper</b> palette in a light theme, the dark <b>default</b> one in a\n"
        "dark theme. <b>paper</b> and <b>slate</b> are light; the rest are dark.</p>\n"
        "\n"
        "<h3>Canvas &amp; export</h3>\n"
        "<p>Drag to pan, scroll to zoom, double-click to fit. Export the rendered diagram\n"
        "with the <b>Export</b> button — <b>PNG, JPEG and PDF</b> on every build, plus\n"
        "<b>SVG, HTML and WebP</b> where your Qt has the Svg module / WebP image plugin.\n"
        "The menu only lists formats this build can actually write.</p>\n"
        "\n"
        "<h3>A complete example</h3>\n"
        "<pre>diagram flow\n"
        "title \"User Login\"\n"
        "palette auto\n"
        "node start (Start) green\n"
        "node check {Valid?} orange\n"
        "node dash [Dashboard] #1565c0 :: \"Loads saved session + tabs\"\n"
        "icon db :database \"Users\"\n"
        "start -&gt; check\n"
        "check -&gt; dash : yes\n"
        "check -&gt; start : no\n"
        "dash -&gt; db</pre>\n"));
    lay->addWidget(browser, 1);
    auto *bb = new QDialogButtonBox(QDialogButtonBox::Close, &dlg);
    connect(bb, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);
    connect(bb, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
    lay->addWidget(bb);
    dlg.exec();
}

void DiagramEditor::emitTitle() {
    QString name = m_path.isEmpty() ? QStringLiteral("Diagram") : QFileInfo(m_path).fileName();
    if (m_dirty) name += " •";   // bullet = unsaved
    emit titleChanged(name);
}

void DiagramEditor::onThemeChanged() {
    // `palette auto` resolves against the host theme, so a theme switch has to
    // re-render the preview, not just restyle the toolbar.
    if (m_preview && m_edit) renderNow();
    const bool dark = palette().color(QPalette::Window).lightness() < 128;
    const QString barBg = dark ? "#2b2b2b" : "#f3f1ea";
    const QString line = dark ? "#3a3a3a" : "#dcd8cc";
    setStyleSheet(QStringLiteral(
        "#diagramToolbar{background:%1;border-bottom:1px solid %2;}"
        "#diagramToolbar QToolButton{padding:4px 10px;border:1px solid transparent;border-radius:5px;}"
        "#diagramToolbar QToolButton:hover{background:rgba(127,127,127,0.18);}"
        "#diagramStatus{color:%3;padding-right:4px;}")
        .arg(barBg, line, dark ? "#cfcfcf" : "#555"));
}
