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
//
// Devanagari words get the same care where the app already draws runs (tree
// rows, rich-text labels): a monospace row font has no Devanagari, so the
// words fall back to whatever font fontconfig picks, often smaller than the
// Latin text and, with a font family list, unshaped. Each run of Devanagari
// letters and marks is drawn in the digit family at a size where its
// headline sits at the height Noto pairs with Latin (npDevanagariFont).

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

// Puts `f` in the digit family. A row font with a family list (the result
// trees add emoji fonts) keeps using its list unless the list is replaced.
inline void npUseDigitFamily(QFont &f) {
    if (npDigitFamily().isEmpty()) return;
    f.setFamily(npDigitFamily());
#if QT_VERSION >= QT_VERSION_CHECK(5, 13, 0)
    f.setFamilies(QStringList{npDigitFamily()});
#endif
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
    npUseDigitFamily(f);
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

// Devanagari letters, vowel signs, marks and danda (the native digits are a
// class of their own), the extended and Vedic blocks, and the joiners that
// sit inside a Devanagari cluster.
inline bool npIsDevanagariText(QChar c) {
    const ushort u = c.unicode();
    if (npIsNativeDigit(c)) return false;
    return (u >= 0x0900 && u <= 0x097F) || (u >= 0xA8E0 && u <= 0xA8FF) ||
           (u >= 0x1CD0 && u <= 0x1CFF) || u == 0x200C || u == 0x200D;
}

inline bool npHasDevanagari(const QString &text) {
    for (QChar c : text)
        if (npIsNativeDigit(c) || npIsDevanagariText(c)) return true;
    return false;
}

// Noto Sans and Noto Sans Devanagari, drawn as a pair, put the Devanagari
// headline at about 1.17x the Latin x-height (42 vs 36 units at 48pt).
constexpr qreal kNpHeadlineToXHeight = 1.15;
inline QString npHeadlineSample() { return QString::fromUtf8("कमनपल"); }

// The font for Devanagari words in text drawn in `base`: the digit family at
// a size where the headline reaches kNpHeadlineToXHeight x the Latin x-height
// of `base`. Never smaller than `base`, at most 1.6x.
inline QFont npDevanagariFont(const QFont &base) {
    static QHash<QString, QFont> cache;
    const QString key = base.key();
    const auto hit = cache.constFind(key);
    if (hit != cache.constEnd()) return hit.value();
    QFont f(base);
    npUseDigitFamily(f);
    QFont refBase(base), refDeva(f);
    refBase.setPointSizeF(48);
    refDeva.setPointSizeF(48);
    const qreal x = npAboveBaseline(refBase, QStringLiteral("x"));
    const qreal headline = npAboveBaseline(refDeva, npHeadlineSample());
    qreal factor = headline > 0 ? kNpHeadlineToXHeight * x / headline : 1.0;
    factor = qBound<qreal>(1.0, factor, 1.6);
    if (base.pointSizeF() > 0)
        f.setPointSizeF(base.pointSizeF() * factor);
    else if (base.pixelSize() > 0)
        f.setPixelSize(qRound(base.pixelSize() * factor));
    cache.insert(key, f);
    return f;
}

// Run classes for drawing: 0 other text, 1 native digits, 2 Devanagari words.
inline int npRunClass(QChar c) {
    if (npIsNativeDigit(c)) return 1;
    if (npIsDevanagariText(c)) return 2;
    return 0;
}

inline bool npHasNativeDigit(const QString &text) {
    for (QChar c : text)
        if (npIsNativeDigit(c)) return true;
    return false;
}

// Display string -> what a QLabel / QMessageBox should get. Plain text in,
// unchanged out unless it holds native digits; then rich text ("<qt>", so
// Qt::AutoText takes it as rich) with the rest HTML-escaped, spaces and line
// breaks kept (white-space: pre-wrap: a word-wrapping label still wraps),
// and each digit run in npDigitFont(base), each run of Devanagari words in
// npDevanagariFont(base). `html` = the input is already rich text: nothing is
// escaped, the runs are wrapped all the same (Devanagari never occurs inside
// a tag).
inline QString npRichDigits(const QString &text, const QFont &base, bool html = false) {
    if (!npNativeDigitsActive() || !npHasNativeDigit(text)) return text;
    const auto spanFor = [](const QFont &f) {
        const QString size = f.pointSizeF() > 0
            ? QStringLiteral("%1pt").arg(f.pointSizeF(), 0, 'f', 2)
            : QStringLiteral("%1px").arg(f.pixelSize());
        return QStringLiteral("<span style=\"font-family:'%1'; font-size:%2;\">")
            .arg(f.family().toHtmlEscaped(), size);
    };
    const QString openDigits = spanFor(npDigitFont(base));
    const QString openWords = spanFor(npDevanagariFont(base));
    QString out = html ? QStringLiteral("<qt>") : QStringLiteral("<qt><div style=\"white-space:pre-wrap;\">");
    int i = 0;
    while (i < text.size()) {
        int j = i;
        const int cls = npRunClass(text.at(i));
        while (j < text.size() && npRunClass(text.at(j)) == cls) ++j;
        const QString run = text.mid(i, j - i);
        if (cls == 1) out += openDigits + run + QStringLiteral("</span>");
        else if (cls == 2) out += openWords + (html ? run : run.toHtmlEscaped()) + QStringLiteral("</span>");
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
// (NpDigitTwin, numerals.h). A row with native digits or Devanagari words is
// painted in runs, digit runs in npDigitFont(row font), Devanagari words in
// npDevanagariFont(row font), all on one baseline; the row grows to fit.
// Rows without either are painted by QStyledItemDelegate as before.
class NpDigitRunDelegate : public QStyledItemDelegate {
public:
    using QStyledItemDelegate::QStyledItemDelegate;

    void paint(QPainter *painter, const QStyleOptionViewItem &option,
               const QModelIndex &index) const override {
        QStyleOptionViewItem opt(option);
        initStyleOption(&opt, index);
        if (!npHasDevanagari(opt.text)) {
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
        const QFont fonts[3] = {base, npDigitFont(base), npDevanagariFont(base)};
        // One baseline for every run, placed so the tallest run used fits.
        qreal ascent = QFontMetricsF(base).ascent(), descent = QFontMetricsF(base).descent();
        bool used[3] = {false, false, false};
        for (QChar c : text) used[npRunClass(c)] = true;
        for (int cls = 1; cls < 3; ++cls) {
            if (!used[cls]) continue;
            const QFontMetricsF fm(fonts[cls]);
            ascent = qMax(ascent, fm.ascent());
            descent = qMax(descent, fm.descent());
        }
        const qreal baseline = r.top() + (r.height() - (ascent + descent)) / 2.0 + ascent;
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
            const int cls = npRunClass(text.at(i));
            while (j < text.size() && npRunClass(text.at(j)) == cls) ++j;
            const QString run = text.mid(i, j - i);
            const QFont &f = fonts[cls];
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
        if (npHasDevanagari(opt.text)) {
            const QFont fonts[3] = {opt.font, npDigitFont(opt.font), npDevanagariFont(opt.font)};
            // The runs are wider than the same text in the row font, and the
            // Devanagari fonts taller.
            qreal runs = 0;
            int height = s.height();
            const QString &text = opt.text;
            int i = 0;
            while (i < text.size()) {
                int j = i;
                const int cls = npRunClass(text.at(i));
                while (j < text.size() && npRunClass(text.at(j)) == cls) ++j;
                const QFontMetricsF fm(fonts[cls]);
                runs += fm.horizontalAdvance(text.mid(i, j - i));
                if (cls != 0) height = qMax(height, qCeil(fm.height()) + 2);
                i = j;
            }
            s.setHeight(height);
            s.setWidth(s.width() + qMax(0, qCeil(runs - QFontMetricsF(opt.font).horizontalAdvance(text))));
        }
        return s;
    }
};

#endif
