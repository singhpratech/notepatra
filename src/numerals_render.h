// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef NUMERALS_RENDER_H
#define NUMERALS_RENDER_H

#include "numerals.h"

#include <QAbstractItemView>
#include <QApplication>
#include <QFont>
#include <QFontDatabase>
#include <QFontMetricsF>
#include <QHash>
#include <QLabel>
#include <QPainter>
#include <QStatusBar>
#include <QStringList>
#include <QStyle>
#include <QStyledItemDelegate>
#include <QTimer>
#include <QtMath>

// Showing the native digits of numerals.h big and clear (owner request).
//
// Devanagari digits come from whatever font has them; at the UI's size they
// sit well below the Latin digits and letters around them (the fallback
// font draws them at about 80 % of the Latin digit height, ० much smaller).
// Each run of native digits is drawn in a font picked for its digits and
// scaled so the digits reach the Latin digit height of the text's own font:
//   - labels and message boxes: npRichDigits() turns the display string into
//     rich text where only the digit runs carry that font (same baseline;
//     the rest of the text keeps the widget's font, spaces and line breaks);
//   - tree rows, which cannot hold rich text: NpDigitRunDelegate.
// When native digits are off, or a string has none, nothing changes: the
// text stays plain. Header-only like numerals.h.

// Installed families whose Devanagari digits are well drawn, best first.
// Empty when none is installed: the digit runs then keep the text's family
// (and are still scaled).
inline QString npDigitFamily() {
    static const QString family = [] {
        const QStringList installed = QFontDatabase().families(QFontDatabase::Devanagari);
        for (const char *name : {"Noto Sans Devanagari", "Nirmala UI", "Kohinoor Devanagari",
                                 "Devanagari Sangam MN", "Mangal", "Lohit Devanagari"}) {
            const QString n = QString::fromLatin1(name);
            for (const QString &f : installed)
                if (f.compare(n, Qt::CaseInsensitive) == 0) return f;
        }
        return QString();
    }();
    return family;
}

// Height of a string's glyphs above the baseline, from the font's metrics.
inline qreal npAboveBaseline(const QFont &font, const QString &text) {
    return -QFontMetricsF(font).tightBoundingRect(text).top();
}

// The digit font for text drawn in `base`: the digit family at a size where
// the native digits (० aside: it is small by design) reach 1.05x the height
// above the baseline of the Latin digits 0-9 in `base` (Latin digits are
// cap height). Never smaller than `base`, at most 1.6x.
inline QFont npDigitFont(const QFont &base) {
    static QHash<QString, QFont> cache;
    const QString key = base.key();
    const auto hit = cache.constFind(key);
    if (hit != cache.constEnd()) return hit.value();
    QFont f(base);
    if (!npDigitFamily().isEmpty()) f.setFamily(npDigitFamily());
    // Measured at 48pt: at UI sizes hinting rounds every digit to the same
    // pixel height and hides the difference the eye still sees.
    QFont refBase(base), refDigit(f);
    refBase.setPointSizeF(48);
    refDigit.setPointSizeF(48);
    const qreal latin = npAboveBaseline(refBase, QStringLiteral("0123456789"));
    const qreal native = npAboveBaseline(refDigit, QString::fromUtf8("१२३४५६७८९"));
    qreal factor = native > 0 ? 1.05 * latin / native : 1.0;
    factor = qBound<qreal>(1.0, factor, 1.6);
    if (base.pointSizeF() > 0)
        f.setPointSizeF(base.pointSizeF() * factor);
    else if (base.pixelSize() > 0)
        f.setPixelSize(qRound(base.pixelSize() * factor));
    cache.insert(key, f);
    return f;
}

inline bool npIsNativeDigit(QChar c) { return c.unicode() >= 0x0966 && c.unicode() <= 0x096F; }

inline bool npHasNativeDigit(const QString &text) {
    for (QChar c : text)
        if (npIsNativeDigit(c)) return true;
    return false;
}

// Display string -> what a QLabel / QMessageBox should get. Plain text in,
// unchanged out unless it holds native digits; then rich text ("<qt>", so
// Qt::AutoText takes it as rich) with the rest HTML-escaped, spaces and line
// breaks kept (white-space: pre-wrap: a word-wrapping label still wraps),
// and each digit run in npDigitFont(base). `html` = the input is already rich
// text: nothing is escaped, the digit runs are wrapped all the same (native
// digits never occur inside a tag).
inline QString npRichDigits(const QString &text, const QFont &base, bool html = false) {
    if (!npNativeDigitsActive() || !npHasNativeDigit(text)) return text;
    const QFont d = npDigitFont(base);
    const QString size = d.pointSizeF() > 0
        ? QStringLiteral("%1pt").arg(d.pointSizeF(), 0, 'f', 2)
        : QStringLiteral("%1px").arg(d.pixelSize());
    const QString open = QStringLiteral("<span style=\"font-family:'%1'; font-size:%2;\">")
                             .arg(d.family().toHtmlEscaped(), size);
    QString out = html ? QStringLiteral("<qt>") : QStringLiteral("<qt><div style=\"white-space:pre-wrap;\">");
    int i = 0;
    while (i < text.size()) {
        int j = i;
        const bool digits = npIsNativeDigit(text.at(i));
        while (j < text.size() && npIsNativeDigit(text.at(j)) == digits) ++j;
        const QString run = text.mid(i, j - i);
        if (digits) out += open + run + QStringLiteral("</span>");
        else out += html ? run : run.toHtmlEscaped();
        i = j;
    }
    out += html ? QStringLiteral("</qt>") : QStringLiteral("</div></qt>");
    return out;
}

// label->setText() through npRichDigits() in the label's own font.
inline void npSetDigitText(QLabel *label, const QString &text) {
    label->setText(npRichDigits(text, label->font()));
}

// QStatusBar::showMessage paints plain text, so native digits would come out
// at the plain fallback's small size. A temporary message with native digits
// is shown instead in a rich-text label added to the bar, for the same time;
// any later showMessage (or a message without native digits) clears it.
inline void npShowStatusMessage(QStatusBar *bar, const QString &text, int timeoutMs = 0) {
    if (!bar) return;
    auto *label = bar->findChild<QLabel *>(QStringLiteral("npDigitStatusMessage"));
    if (!npNativeDigitsActive() || !npHasNativeDigit(text)) {
        if (label) {
            label->clear();
            label->hide();
        }
        bar->showMessage(text, timeoutMs);
        return;
    }
    if (!label) {
        label = new QLabel(bar);
        label->setObjectName(QStringLiteral("npDigitStatusMessage"));
        bar->addWidget(label, 1);
        QObject::connect(bar, &QStatusBar::messageChanged, label, [label](const QString &message) {
            if (message.isEmpty()) return;
            label->clear();
            label->hide();
        });
    }
    bar->clearMessage();
    npSetDigitText(label, text);
    label->show();
    const int serial = label->property("npSerial").toInt() + 1;
    label->setProperty("npSerial", serial);
    if (timeoutMs > 0) {
        QTimer::singleShot(timeoutMs, label, [label, serial]() {
            if (label->property("npSerial").toInt() != serial) return;
            label->clear();
            label->hide();
        });
    }
}

// Tree rows (Search Results, Project Search): the row's text is for display;
// what is copied or saved is its ASCII spelling, kept in a role by the panel
// (NpDigitTwin, numerals.h). A row with native digits is painted
// in runs, digit runs in npDigitFont(row font), all on one baseline. Rows
// without native digits are painted by QStyledItemDelegate as before.
class NpDigitRunDelegate : public QStyledItemDelegate {
public:
    using QStyledItemDelegate::QStyledItemDelegate;

    void paint(QPainter *painter, const QStyleOptionViewItem &option,
               const QModelIndex &index) const override {
        QStyleOptionViewItem opt(option);
        initStyleOption(&opt, index);
        if (!npNativeDigitsActive() || !npHasNativeDigit(opt.text)) {
            QStyledItemDelegate::paint(painter, option, index);
            return;
        }
        const QString text = opt.text;
        opt.text.clear();
        const QWidget *w = opt.widget;
        QStyle *style = w ? w->style() : QApplication::style();
        style->drawControl(QStyle::CE_ItemViewItem, &opt, painter, w);
        QRect r = style->subElementRect(QStyle::SE_ItemViewItemText, &opt, w);
        const int margin = style->pixelMetric(QStyle::PM_FocusFrameHMargin, nullptr, w) + 1;
        r.adjust(margin, 0, -margin, 0);
        const QFont base = opt.font;
        const QFont digit = npDigitFont(base);
        const QFontMetricsF bm(base);
        const qreal baseline = r.top() + (r.height() - bm.height()) / 2.0 + bm.ascent();
        const QPalette::ColorGroup cg = !(opt.state & QStyle::State_Enabled) ? QPalette::Disabled
                                        : (opt.state & QStyle::State_Active) ? QPalette::Normal
                                                                             : QPalette::Inactive;
        painter->save();
        painter->setClipRect(r);
        painter->setPen(opt.palette.color(cg, (opt.state & QStyle::State_Selected)
                                                  ? QPalette::HighlightedText
                                                  : QPalette::Text));
        qreal x = r.left();
        int i = 0;
        while (i < text.size() && x < r.right()) {
            int j = i;
            const bool digits = npIsNativeDigit(text.at(i));
            while (j < text.size() && npIsNativeDigit(text.at(j)) == digits) ++j;
            const QString run = text.mid(i, j - i);
            const QFont &f = digits ? digit : base;
            painter->setFont(f);
            painter->drawText(QPointF(x, baseline), run);
            x += QFontMetricsF(f).horizontalAdvance(run);
            i = j;
        }
        painter->restore();
    }

    QSize sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const override {
        QSize s = QStyledItemDelegate::sizeHint(option, index);
        QStyleOptionViewItem opt(option);
        initStyleOption(&opt, index);
        if (npNativeDigitsActive() && npHasNativeDigit(opt.text)) {
            const QFont digit = npDigitFont(opt.font);
            s.setHeight(qMax(s.height(), qCeil(QFontMetricsF(digit).height()) + 2));
            // The digit runs are wider than the same digits in the row font.
            QString digitsOnly;
            for (QChar c : opt.text)
                if (npIsNativeDigit(c)) digitsOnly += c;
            s.setWidth(s.width() + qCeil(QFontMetricsF(digit).horizontalAdvance(digitsOnly) -
                                         QFontMetricsF(opt.font).horizontalAdvance(digitsOnly)));
        }
        return s;
    }
};

#endif
