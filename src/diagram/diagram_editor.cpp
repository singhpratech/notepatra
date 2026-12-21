// SPDX-License-Identifier: GPL-3.0-or-later

#include "diagram_editor.h"
#include "../fonts.h"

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

    auto *newBtn = makeMenuButton("New", "Start a new diagram from a template");
    auto *newMenu = new QMenu(newBtn);
    newMenu->addAction("Flow chart", this, [this] { setNpdText(QString::fromUtf8(kFlowTemplate)); m_path.clear(); m_dirty = false; emitTitle(); });
    newMenu->addAction("ER diagram", this, [this] { setNpdText(QString::fromUtf8(kErTemplate)); m_path.clear(); m_dirty = false; emitTitle(); });
    newMenu->addAction("System design", this, [this] { setNpdText(QString::fromUtf8(kSystemTemplate)); m_path.clear(); m_dirty = false; emitTitle(); });
    newBtn->setMenu(newMenu);
    barLay->addWidget(newBtn);

    auto *openBtn = new QToolButton(bar);
    openBtn->setText("Open");
    openBtn->setToolButtonStyle(Qt::ToolButtonTextOnly);
    openBtn->setIcon(style()->standardIcon(QStyle::SP_DialogOpenButton));
    openBtn->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    openBtn->setToolTip("Open a .npd diagram file");
    connect(openBtn, &QToolButton::clicked, this, &DiagramEditor::openFile);
    barLay->addWidget(openBtn);

    auto *saveBtn = new QToolButton(bar);
    saveBtn->setText("Save");
    saveBtn->setIcon(style()->standardIcon(QStyle::SP_DialogSaveButton));
    saveBtn->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    saveBtn->setToolTip("Save the .npd source");
    connect(saveBtn, &QToolButton::clicked, this, [this] { saveFile(); });
    barLay->addWidget(saveBtn);

    auto *aiBtn = new QToolButton(bar);
    aiBtn->setText("AI Generate");
    aiBtn->setToolButtonStyle(Qt::ToolButtonTextOnly);
    aiBtn->setToolTip("Describe a diagram in words; review the generated .npd before inserting");
    connect(aiBtn, &QToolButton::clicked, this, &DiagramEditor::generateWithAi);
    barLay->addWidget(aiBtn);

    auto *mmBtn = new QToolButton(bar);
    mmBtn->setText("Import Mermaid");
    mmBtn->setToolButtonStyle(Qt::ToolButtonTextOnly);
    mmBtn->setToolTip("Paste a Mermaid flowchart and convert it to .npd");
    connect(mmBtn, &QToolButton::clicked, this, &DiagramEditor::importMermaid);
    barLay->addWidget(mmBtn);

    auto *exportBtn = makeMenuButton("Export", "Export the rendered diagram");
    auto *exportMenu = new QMenu(exportBtn);
    // Only list formats this build can actually produce (native Qt: PNG/JPEG/PDF
    // always; WebP only with the qwebp plugin; SVG/HTML only with Qt Svg).
    for (const QString &fmt : DiagramView::supportedExportFormats()) {
        exportMenu->addAction(fmt, this, [this, fmt] { m_pendingExportFmt = fmt.toLower(); exportAs(); });
    }
    exportBtn->setMenu(exportMenu);
    barLay->addWidget(exportBtn);

    auto *fitBtn = new QToolButton(bar);
    fitBtn->setText("Fit");
    fitBtn->setToolButtonStyle(Qt::ToolButtonTextOnly);
    fitBtn->setToolTip("Fit the diagram to the view");
    connect(fitBtn, &QToolButton::clicked, this, [this] { renderNow(); });
    barLay->addWidget(fitBtn);

    auto *helpBtn = new QToolButton(bar);
    helpBtn->setText("Help");
    helpBtn->setIcon(style()->standardIcon(QStyle::SP_MessageBoxQuestion));
    helpBtn->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    helpBtn->setToolTip("How to create a diagram + .npd syntax (shapes, icons, arrows)");
    connect(helpBtn, &QToolButton::clicked, this, &DiagramEditor::showSyntaxHelp);
    barLay->addWidget(helpBtn);

    barLay->addStretch(1);
    m_status = new QLabel("New diagram", bar);
    m_status->setObjectName("diagramStatus");
    barLay->addWidget(m_status);
    root->addWidget(bar);

    // ── split: source | preview ──
    auto *split = new QSplitter(Qt::Horizontal, this);
    m_edit = new QPlainTextEdit(split);
    m_edit->setObjectName("diagramSource");
    m_edit->setLineWrapMode(QPlainTextEdit::NoWrap);
    m_edit->setTabStopDistance(28);
    QFont mono = QFontDatabase::systemFont(QFontDatabase::FixedFont);
    mono.setFamily(notepatraMonoFamily());
    m_edit->setFont(mono);
    m_edit->setPlaceholderText("Write .npd here — or pick New ▾ for a template.\n\n"
                               "node a (Start)\nnode b [Process]\na -> b : go");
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
        m_status->setText(QStringLiteral("%1 node%2 · %3 edge%4 · parsed clean")
                              .arg(d.nodes.size()).arg(d.nodes.size() == 1 ? "" : "s")
                              .arg(d.edges.size()).arg(d.edges.size() == 1 ? "" : "s"));
        m_status->setStyleSheet("color:#2e7d32;");
    } else {
        m_status->setText(QStringLiteral("%1 · (%2 node%3)")
                              .arg(d.errors.first())
                              .arg(d.nodes.size()).arg(d.nodes.size() == 1 ? "" : "s"));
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
        this, "Open diagram", QString(), "Notepatra diagram (*.npd);;All files (*)");
    if (path.isEmpty()) return;
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Open diagram", "Could not read:\n" + path);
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
        path = QFileDialog::getSaveFileName(this, "Save diagram", "diagram.npd",
                                            "Notepatra diagram (*.npd)");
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
        QMessageBox::warning(this, "Save diagram",
                             "Could not write:\n" + QDir::toNativeSeparators(path) +
                                 (why.isEmpty() ? QString() : "\n\n" + why));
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
        this, "Export diagram", base + "." + ext,
        fmt.toUpper() + " (*." + ext + ");;All files (*)");
    if (path.isEmpty()) return;
    if (m_preview->exportTo(fmt, path)) {
        m_status->setText("Exported " + QFileInfo(path).fileName());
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
    dlg.setWindowTitle("Import Mermaid");
    dlg.resize(560, 460);
    auto *lay = new QVBoxLayout(&dlg);
    lay->addWidget(new QLabel("Paste a Mermaid flowchart, then Import:", &dlg));
    auto *edit = new QPlainTextEdit(&dlg);
    edit->setFont(notepatraMonoFont(QFontDatabase::systemFont(QFontDatabase::FixedFont).pointSize()));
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
    bb->addButton("Import", QDialogButtonBox::AcceptRole);
    QString npd;
    connect(bb, &QDialogButtonBox::accepted, &dlg, [&] {
        QString why;
        npd = Npd::mermaidToNpd(edit->toPlainText(), &why);
        if (npd.trimmed().isEmpty()) {
            error->setText(why.isEmpty() ? QStringLiteral("Nothing to import.") : why);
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
    dlg.setWindowTitle("Diagrams — how to create one");
    dlg.resize(640, 620);
    auto *lay = new QVBoxLayout(&dlg);
    auto *browser = new QTextBrowser(&dlg);
    browser->setOpenExternalLinks(false);
    browser->setHtml(QStringLiteral(R"HTML(
<h2>Three ways to create a diagram</h2>
<ol>
<li><b>AI Generate</b> — click it, describe what you want in plain English
    ("a login flow with validation; users in a database"), review the generated
    diagram, then Insert. <i>No syntax to learn.</i></li>
<li><b>New</b> — start from a Flow, ER, or System template and tweak it.</li>
<li><b>Write .npd</b> in the left pane — the canvas on the right updates as you type.
    (Or <b>Import Mermaid</b> if you already have a Mermaid flowchart.)</li>
</ol>

<h3>Shapes — the outline around a node</h3>
<pre>node a (Start)          pill   — start / end
node b [Process]        box    — default
node c {Valid?}         diamond — decision
node d ([Users])        cylinder — database</pre>

<h3>Icons — rich glyphs</h3>
<pre>icon db :database "Users DB"</pre>
<p>Icon names: <code>database, server, user, patient, hospital, document,
cloud, gear, table, process, decision, chart</code>.</p>

<h3>Arrows &amp; connections</h3>
<pre>a -&gt; b                  arrow a to b
a -&gt; b : yes            arrow with a label (space before the colon)
a &lt;-&gt; b : sync          bidirectional (label optional)
a -.-&gt; b                dashed — async / optional / best-effort
a &lt;.-&gt; b                dashed both ways
a -&gt; b -&gt; c : ok        chain — a to b, then b to c; label rides the last hop</pre>
<p>Colours go on <b>node</b> lines (see below), not on connection lines.</p>

<h3>Keep shapes clean — detail on hover</h3>
<pre>node dash [Dashboard] :: "Loads the saved session and open tabs"</pre>
<p>Short text stays in the shape; the full text shows when you hover the node.</p>

<h3>Colour individual symbols (optional)</h3>
<pre>node start (Start) green
node proc  [Process] #1565c0
node check {Valid?} orange
node err   [Error] red</pre>
<p>Add a colour <b>after the shape</b> — a <code>#hex</code> value (<code>#1565c0</code>)
or a common name (green, blue, orange, red, teal, purple…). On a <b>light</b> palette
(paper, slate) the node is <b>tinted</b>: a soft wash of the colour, a full-strength
border and the normal dark text. On a <b>dark</b> palette the node is filled solid with
auto-contrast text. Either way it stays readable. Nodes with no colour keep the
diagram <b>palette</b>, so leaving them all uncoloured gives the clean monochrome look.</p>
<p>Colour works on <b>every node type and every diagram</b> — boxes, pills, decisions,
database cylinders (<code>node t ([Table]) green</code>) and icons
(<code>icon db :database "DB" #1565c0</code>) in flow, ER <em>and</em> system diagrams alike.
The colour goes after the shape and before any <code>::</code> hover.</p>

<h3>Group, annotate, explain</h3>
<pre>group "Edge tier" : cdn api      draws a labelled container behind those nodes
note api "Rate-limited to 100 rps"   a small card pinned beside the node
legend dashed "async"            legend row — a dashed-line swatch
legend #cc785c "hot path"        legend row — a colour swatch</pre>
<p>Every id in a <code>group</code> must be a real node, and a node can be in
<b>one</b> group only. The legend box appears only when you write at least one
<code>legend</code> line.</p>

<h3>Title, direction, palette, caption</h3>
<pre>diagram flow            flow | er | system
title "User Login"
direction LR            TB (top-down, default) | LR (left-to-right)
palette auto            auto | paper | slate | clay | ocean | forest | mono | default
textbox "A caption shown under the diagram."</pre>
<p><b>auto</b> (the default when you write no palette line) follows the app theme:
the light <b>paper</b> palette in a light theme, the dark <b>default</b> one in a
dark theme. <b>paper</b> and <b>slate</b> are light; the rest are dark.</p>

<h3>Canvas &amp; export</h3>
<p>Drag to pan, scroll to zoom, double-click to fit. Export the rendered diagram
with the <b>Export</b> button — <b>PNG, JPEG and PDF</b> on every build, plus
<b>SVG, HTML and WebP</b> where your Qt has the Svg module / WebP image plugin.
The menu only lists formats this build can actually write.</p>

<h3>A complete example</h3>
<pre>diagram flow
title "User Login"
palette auto
node start (Start) green
node check {Valid?} orange
node dash [Dashboard] #1565c0 :: "Loads saved session + tabs"
icon db :database "Users"
start -&gt; check
check -&gt; dash : yes
check -&gt; start : no
dash -&gt; db</pre>
)HTML"));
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
