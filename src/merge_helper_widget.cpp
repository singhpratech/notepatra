// SPDX-License-Identifier: GPL-3.0-or-later

// MergeHelperWidget — see merge_helper_widget.h for the design.

#include "merge_helper_widget.h"
#include "theme_detect.h"

#include <QFileInfo>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QScrollArea>
#include <QVBoxLayout>

#include <Qsci/qsciscintilla.h>
#include <Qsci/qsciscintillabase.h>

namespace {

QString rowStyle() {
    // Gold conflict tint — softer on dark so the row doesn't glow.
    return npIsDarkTheme()
        ? QStringLiteral(
              "QFrame#mergeRow {"
              "  background: rgba(255, 215, 0, 0.08);"
              "  border: 1px solid rgba(255, 190, 80, 0.45);"
              "  border-radius: 4px;"
              "  padding: 4px 8px;"
              "}")
        : QStringLiteral(
              "QFrame#mergeRow {"
              "  background: rgba(255, 215, 0, 0.10);"
              "  border: 1px solid rgba(255, 165, 0, 0.55);"
              "  border-radius: 4px;"
              "  padding: 4px 8px;"
              "}");
}

QString actionBtnStyle(const QString &accent) {
    return QString(
        "QPushButton {"
        "  padding: 3px 10px;"
        "  border-radius: 4px;"
        "  background: %1;"
        "  color: white;"
        "  font-weight: 600;"
        "}"
        "QPushButton:hover { background: %2; }")
        .arg(accent, QColor(accent).darker(115).name());
}

} // namespace

MergeHelperWidget::MergeHelperWidget(QWidget *parent) : QWidget(parent) {
    setObjectName("mergeHelperWidget");

    auto *outer = new QVBoxLayout(this);
    outer->setContentsMargins(8, 8, 8, 8);
    outer->setSpacing(6);

    m_header = new QLabel(this);
    // warningFg from the shared palette — the old hardcoded #B8860B was
    // near-invisible on Dark / Monokai.
    m_header->setStyleSheet(
        QString("font-weight: 700; font-size: 13px; color: %1; padding: 2px 4px;")
            .arg(npPalette().warningFg));
    outer->addWidget(m_header);

    auto *scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);

    m_rowsHost = new QWidget(scroll);
    m_rowsLayout = new QVBoxLayout(m_rowsHost);
    m_rowsLayout->setContentsMargins(0, 0, 0, 0);
    m_rowsLayout->setSpacing(4);
    m_rowsLayout->addStretch();
    scroll->setWidget(m_rowsHost);

    outer->addWidget(scroll, 1);

    setStyleSheet(npIsDarkTheme()
        ? "QWidget#mergeHelperWidget { background: rgba(255,255,255,0.03); "
          "border-top: 1px solid rgba(255,255,255,0.12); }"
        : "QWidget#mergeHelperWidget { background: rgba(0,0,0,0.02); "
          "border-top: 1px solid rgba(0,0,0,0.10); }");
}

void MergeHelperWidget::attach(QsciScintilla *editor, const QString &filePath) {
    m_editor = editor;
    m_filePath = filePath;
    rescan();
}

void MergeHelperWidget::clearRowsUi() {
    if (!m_rowsLayout) return;
    while (m_rowsLayout->count() > 0) {
        QLayoutItem *item = m_rowsLayout->takeAt(0);
        if (!item) continue;
        if (QWidget *w = item->widget()) w->deleteLater();
        delete item;
    }
    m_rowsLayout->addStretch();
}

void MergeHelperWidget::buildRowsUi() {
    clearRowsUi();
    if (!m_rowsLayout) return;

    for (int i = 0; i < m_regions.size(); ++i) {
        const MergeHelper::ConflictRegion &r = m_regions[i];

        auto *row = new QFrame(m_rowsHost);
        row->setObjectName("mergeRow");
        row->setStyleSheet(rowStyle());

        auto *rowLayout = new QHBoxLayout(row);
        rowLayout->setContentsMargins(6, 4, 6, 4);
        rowLayout->setSpacing(6);

        const QString oursLbl = r.oursLabel.isEmpty() ? tr("ours", "git merge: our side of a conflict")
                                                      : r.oursLabel;
        const QString theirsLbl = r.theirsLabel.isEmpty() ? tr("theirs", "git merge: their side of a conflict")
                                                          : r.theirsLabel;
        auto *label = new QLabel(tr("Conflict %1/%2 — %3 ↔ %4 (line %5)")
                                     .arg(i + 1)
                                     .arg(m_regions.size())
                                     .arg(oursLbl, theirsLbl)
                                     .arg(r.startLine + 1));
        label->setStyleSheet("font-weight: 600;");
        rowLayout->addWidget(label, 1);

        auto *takeOurs = new QPushButton(tr("Take ours"));
        takeOurs->setCursor(Qt::PointingHandCursor);
        takeOurs->setStyleSheet(actionBtnStyle("#2E7D32"));
        connect(takeOurs, &QPushButton::clicked, this,
                [this, i]() {
                    if (i < m_regions.size())
                        resolveRegion(i, m_regions[i].ours);
                });
        rowLayout->addWidget(takeOurs);

        auto *takeTheirs = new QPushButton(tr("Take theirs"));
        takeTheirs->setCursor(Qt::PointingHandCursor);
        takeTheirs->setStyleSheet(actionBtnStyle("#1565C0"));
        connect(takeTheirs, &QPushButton::clicked, this,
                [this, i]() {
                    if (i < m_regions.size())
                        resolveRegion(i, m_regions[i].theirs);
                });
        rowLayout->addWidget(takeTheirs);

        auto *takeBoth = new QPushButton(tr("Take both"));
        takeBoth->setCursor(Qt::PointingHandCursor);
        takeBoth->setStyleSheet(actionBtnStyle("#6A1B9A"));
        connect(takeBoth, &QPushButton::clicked, this,
                [this, i]() {
                    if (i < m_regions.size()) {
                        const auto &reg = m_regions[i];
                        QString combined = reg.ours;
                        if (!combined.isEmpty() && !combined.endsWith('\n'))
                            combined += '\n';
                        combined += reg.theirs;
                        resolveRegion(i, combined);
                    }
                });
        rowLayout->addWidget(takeBoth);

        auto *jumpBtn = new QPushButton(tr("Jump →"));
        jumpBtn->setCursor(Qt::PointingHandCursor);
        jumpBtn->setStyleSheet(actionBtnStyle("#546E7A"));
        connect(jumpBtn, &QPushButton::clicked, this,
                [this, i]() { jumpToRegion(i); });
        rowLayout->addWidget(jumpBtn);

        // Insert before the trailing stretch.
        m_rowsLayout->insertWidget(m_rowsLayout->count() - 1, row);
    }
}

void MergeHelperWidget::applyAnnotations() {
    if (!m_editor) return;

    // Reset any existing annotations first so we don't accumulate stale
    // labels between rescans.
    clearAnnotations();

    // Style 200 = our annotation style. ANNOTATION_BOXED gives the
    // bordered "callout" look that reads as a meta UI affordance, not
    // editable content.
    m_editor->SendScintilla(QsciScintillaBase::SCI_ANNOTATIONSETVISIBLE,
                            (long)QsciScintillaBase::ANNOTATION_BOXED);
    // Scintilla COLORREF is 0x00BBGGRR (BGR). The pale-gold paper below
    // is correctly BGR-packed (#FAE6C8 displayed → 0x00C8E6FA). The dark
    // blue foreground used to be 0x00204050 (intended #204050 dark blue)
    // but that's an RGB packing — Scintilla rendered it as olive-brown.
    // Now BGR-packed to actually render dark blue.
    m_editor->SendScintilla(QsciScintillaBase::SCI_STYLESETBACK, 200,
                            (long)0x00C8E6FA);  // pale gold paper (#FAE6C8 displayed, BGR-packed)
    m_editor->SendScintilla(QsciScintillaBase::SCI_STYLESETFORE, 200,
                            (long)0x00504020);  // dark blue text (#204050 displayed, BGR-packed)

    for (int i = 0; i < m_regions.size(); ++i) {
        const auto &r = m_regions[i];
        const QString label =
            tr("▼ Conflict %1/%2  —  ours: %3   theirs: %4")
                .arg(i + 1)
                .arg(m_regions.size())
                .arg(r.oursLabel.isEmpty() ? QStringLiteral("HEAD") : r.oursLabel,
                     r.theirsLabel.isEmpty() ? tr("incoming") : r.theirsLabel);

        const QByteArray bytes = label.toUtf8();
        m_editor->SendScintilla(QsciScintillaBase::SCI_ANNOTATIONSETTEXT,
                                r.startLine, bytes.constData());
        m_editor->SendScintilla(QsciScintillaBase::SCI_ANNOTATIONSETSTYLE,
                                r.startLine, 200);
    }
}

void MergeHelperWidget::clearAnnotations() {
    if (!m_editor) return;
    m_editor->SendScintilla(QsciScintillaBase::SCI_ANNOTATIONCLEARALL);
}

void MergeHelperWidget::rescan() {
    if (!m_editor) {
        m_regions.clear();
        clearRowsUi();
        if (m_header) m_header->setText(tr("Merge helper — no editor attached."));
        return;
    }

    const QString buf = m_editor->text();
    m_regions = MergeHelper::scanConflicts(buf);

    const QString file =
        m_filePath.isEmpty() ? tr("(unsaved buffer)")
                             : QFileInfo(m_filePath).fileName();

    if (m_regions.isEmpty()) {
        if (m_header)
            m_header->setText(tr("✓ %1 — no remaining conflicts").arg(file));
        clearRowsUi();
        clearAnnotations();
        emit allConflictsResolved();
        return;
    }

    if (m_header)
        m_header->setText(tr("Resolve conflicts in %1 — %2 remaining")
                              .arg(file)
                              .arg(m_regions.size()));

    buildRowsUi();
    applyAnnotations();
}

void MergeHelperWidget::resolveRegion(int regionIndex, const QString &replacement) {
    if (!m_editor) return;
    if (regionIndex < 0 || regionIndex >= m_regions.size()) return;

    const QString buf = m_editor->text();
    const QString next = MergeHelper::applyResolution(buf, m_regions, regionIndex,
                                                     replacement);
    if (next == buf) return;

    // Preserve scroll position so the editor doesn't jump back to the
    // top after each resolution.
    const int firstVisible = m_editor->firstVisibleLine();
    m_editor->setText(next);
    m_editor->setFirstVisibleLine(firstVisible);

    rescan();
}

void MergeHelperWidget::jumpToRegion(int regionIndex) {
    if (!m_editor) return;
    if (regionIndex < 0 || regionIndex >= m_regions.size()) return;
    const int line = m_regions[regionIndex].startLine;
    m_editor->setCursorPosition(line, 0);
    m_editor->setFirstVisibleLine(qMax(0, line - 2));
    m_editor->setFocus(Qt::OtherFocusReason);
}
