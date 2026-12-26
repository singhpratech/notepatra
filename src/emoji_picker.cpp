// SPDX-License-Identifier: GPL-3.0-or-later

#include "emoji_picker.h"

#include "config.h"
#include "emoji_data.h"
#include "fonts.h"
#include "text_commit.h"
#include "text_field.h"
#include "theme_detect.h"
#include "unicode_hex.h"

#include <Qsci/qsciscintilla.h>

#include <QApplication>
#include <QComboBox>
#include <QFontMetrics>
#include <QGuiApplication>
#include <QHash>
#include <QHBoxLayout>
#include <QImage>
#include <QKeyEvent>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMouseEvent>
#include <QPainter>
#include <QPixmap>
#include <QRegularExpression>
#include <QScreen>
#include <QSet>
#include <QShortcut>
#include <QStyledItemDelegate>
#include <QTimer>
#include <QToolButton>
#include <QVBoxLayout>

namespace {

const char *const kEmojiSections[] = {"smileys", "people", "nature", "food", "travel",
                                      "activities", "objects", "symbols", "flags"};

// Invisible characters get a short label in the grid instead of a blank cell.
QString invisibleLabel(const QString &text) {
    if (text.size() != 1) return QString();
    switch (text.at(0).unicode()) {
    case 0x00A0: return QStringLiteral("NBSP");
    case 0x202F: return QStringLiteral("NNBSP");
    case 0x2009: return QStringLiteral("THIN");
    case 0x200A: return QStringLiteral("HAIR");
    case 0x2002: return QStringLiteral("EN");
    case 0x2003: return QStringLiteral("EM");
    case 0x200B: return QStringLiteral("ZWSP");
    case 0x200C: return QStringLiteral("ZWNJ");
    case 0x200D: return QStringLiteral("ZWJ");
    case 0x2060: return QStringLiteral("WJ");
    case 0x00AD: return QStringLiteral("SHY");
    default: return QString();
    }
}

class GlyphDelegate : public QStyledItemDelegate {
public:
    using QStyledItemDelegate::QStyledItemDelegate;
    QColor hover, selected, text, muted;

    void paint(QPainter *p, const QStyleOptionViewItem &opt, const QModelIndex &idx) const override {
        p->save();
        const QRect r = opt.rect.adjusted(2, 2, -2, -2);
        p->setRenderHint(QPainter::Antialiasing);
        if (opt.state & QStyle::State_Selected) {
            p->setPen(Qt::NoPen);
            p->setBrush(selected);
            p->drawRoundedRect(r, 6, 6);
        } else if (opt.state & QStyle::State_MouseOver) {
            p->setPen(Qt::NoPen);
            p->setBrush(hover);
            p->drawRoundedRect(r, 6, 6);
        }
        const QString shown = idx.data(Qt::DisplayRole).toString();
        const QString label = invisibleLabel(idx.data(EmojiPicker::InsertRole).toString());
        if (!label.isEmpty()) {
            QFont small = opt.font;
            small.setPixelSize(9);
            small.setBold(true);
            p->setFont(small);
            QPen pen(muted);
            pen.setStyle(Qt::DashLine);
            p->setPen(pen);
            p->setBrush(Qt::NoBrush);
            p->drawRoundedRect(r.adjusted(4, 10, -4, -10), 3, 3);
            p->setPen(text);
            p->drawText(r, Qt::AlignCenter, label);
        } else {
            // Sequences Qt 5 cannot join (some ZWJ emoji) draw as several
            // glyphs: shrink them to the cell instead of spilling over.
            QFont f = idx.data(Qt::FontRole).value<QFont>();
            const int w = QFontMetrics(f).horizontalAdvance(shown);
            if (w > r.width() - 4 && f.pixelSize() > 0)
                f.setPixelSize(qMax(8, f.pixelSize() * (r.width() - 4) / w));
            p->setFont(f);
            p->setPen(text);
            p->setClipRect(r);
            p->drawText(r, Qt::AlignCenter, shown);
        }
        p->restore();
    }
    QSize sizeHint(const QStyleOptionViewItem &, const QModelIndex &) const override {
        return QSize(44, 44);
    }
};

QIcon toneIcon(const QColor &c) {
    const qreal dpr = qApp->devicePixelRatio();
    QPixmap pm(QSize(16, 16) * dpr);
    pm.setDevicePixelRatio(dpr);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(QColor(0, 0, 0, 90));
    p.setBrush(c);
    p.drawEllipse(QRectF(1.5, 1.5, 13, 13));
    return QIcon(pm);
}

}  // namespace

QFont EmojiPicker::glyphFont(bool emoji) const {
    static QHash<QString, QFont> cache;  // per base font and kind
    const QString key = font().toString() + (emoji ? QLatin1String("|emoji") : QLatin1String("|text"));
    const auto hit = cache.constFind(key);
    if (hit != cache.constEnd()) return *hit;
    QFont f = font();
    QStringList families;
    const QString colour = notepatraInstalledColorEmojiFamily();
    if (emoji && !colour.isEmpty()) families << colour;
    families << notepatraDefaultUiFamily() << notepatraDevanagariFamilies()
             << QStringLiteral("DejaVu Sans") << QStringLiteral("Segoe UI Symbol")
             << QStringLiteral("Noto Sans Symbols2") << QStringLiteral("Noto Sans Math");
    if (!emoji && !colour.isEmpty()) families << colour;
    f.setFamilies(families);
    f.setPixelSize(emoji ? 26 : 22);
    cache.insert(key, f);
    return f;
}

bool EmojiPicker::drawsColourEmoji(const QFont &font) {
    static QHash<QString, bool> cache;
    const QString key = font.toString() + QString::number(font.styleStrategy());
    const auto hit = cache.constFind(key);
    if (hit != cache.constEnd()) return *hit;
    QImage img(48, 48, QImage::Format_ARGB32_Premultiplied);
    img.fill(Qt::transparent);
    {
        QPainter p(&img);
        p.setFont(font);
        p.setPen(Qt::black);
        p.drawText(img.rect(), Qt::AlignCenter, QString::fromUcs4(U"\U0001F600", 1));
    }
    // A box, a blank or a black outline has no saturated pixels; a colour face has many.
    int coloured = 0;
    for (int y = 0; y < img.height(); ++y)
        for (int x = 0; x < img.width(); ++x) {
            const QColor c = QColor::fromRgba(img.pixel(x, y));
            if (c.alpha() > 128 && c.hsvSaturation() > 80) ++coloured;
        }
    const bool colour = coloured >= 20;
    cache.insert(key, colour);
    return colour;
}

EmojiPicker::EmojiPicker(QWidget *parent) : QFrame(parent, Qt::Popup) {
    setObjectName(QStringLiteral("emojiPicker"));
    setAttribute(Qt::WA_DeleteOnClose, false);
    setFrameShape(QFrame::StyledPanel);
    m_tone = qBound(0, Config::instance().emojiSkinTone, 5);

    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(8, 8, 8, 6);
    root->setSpacing(6);

    auto *top = new QHBoxLayout;
    m_search = new QLineEdit(this);
    m_search->setObjectName(QStringLiteral("emojiSearch"));
    m_search->setClearButtonEnabled(true);
    top->addWidget(m_search, 1);
    static const QColor toneColours[6] = {QColor("#FFCC22"), QColor("#F7DECE"), QColor("#E0BB95"),
                                          QColor("#BF8F68"), QColor("#9B643D"), QColor("#594539")};
    for (int t = 0; t < 6; ++t) {
        auto *b = new QToolButton(this);
        b->setObjectName(QStringLiteral("emojiTone%1").arg(t));
        b->setCheckable(true);
        b->setAutoExclusive(true);
        b->setAutoRaise(true);
        b->setIcon(toneIcon(toneColours[t]));
        b->setIconSize(QSize(16, 16));
        b->setChecked(t == m_tone);
        connect(b, &QToolButton::clicked, this, [this, t]() { setSkinTone(t); });
        m_toneButtons << b;
        top->addWidget(b);
    }
    root->addLayout(top);

    auto *mid = new QHBoxLayout;
    mid->setSpacing(6);
    m_categories = new QListWidget(this);
    m_categories->setObjectName(QStringLiteral("emojiCategories"));
    m_categories->setFixedWidth(150);
    m_categories->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_categories->setTextElideMode(Qt::ElideRight);
    QStringList ids = {QStringLiteral("recent")};
    for (const char *s : kEmojiSections) ids << QLatin1String(s);
    ids << QStringLiteral("chars");
    for (const QString &id : ids) {
        auto *it = new QListWidgetItem(m_categories);
        it->setData(Qt::UserRole, id);
    }
    mid->addWidget(m_categories);

    auto *right = new QVBoxLayout;
    right->setSpacing(4);
    m_subset = new QComboBox(this);
    m_subset->setObjectName(QStringLiteral("emojiSubset"));
    for (const QString &s : EmojiCatalog::instance().sections())
        if (s.startsWith(QLatin1String("chars:"))) m_subset->addItem(QString(), s);
    m_subset->hide();
    right->addWidget(m_subset);
    m_grid = new QListWidget(this);
    m_grid->setObjectName(QStringLiteral("emojiGrid"));
    m_grid->setViewMode(QListView::IconMode);
    m_grid->setFlow(QListView::LeftToRight);
    m_grid->setWrapping(true);
    m_grid->setResizeMode(QListView::Adjust);
    m_grid->setMovement(QListView::Static);
    m_grid->setUniformItemSizes(true);
    m_grid->setGridSize(QSize(44, 44));
    m_grid->setSelectionMode(QAbstractItemView::SingleSelection);
    m_grid->setMouseTracking(true);
    m_grid->setItemDelegate(new GlyphDelegate(m_grid));
    m_grid->setMinimumSize(9 * 44 + 24, 6 * 44 + 4);
    right->addWidget(m_grid, 1);
    mid->addLayout(right, 1);
    root->addLayout(mid, 1);

    m_info = new QLabel(this);
    m_info->setObjectName(QStringLiteral("emojiInfo"));
    m_info->setTextFormat(Qt::PlainText);
    m_info->setMinimumHeight(m_info->fontMetrics().height() + 4);
    root->addWidget(m_info);
    m_fontNote = new QLabel(this);
    m_fontNote->setObjectName(QStringLiteral("emojiFontNote"));
    m_fontNote->setWordWrap(true);
    m_fontNote->hide();
    root->addWidget(m_fontNote);
    m_hint = new QLabel(this);
    m_hint->setObjectName(QStringLiteral("emojiHint"));
    m_hint->setWordWrap(true);
    root->addWidget(m_hint);

    // Typing in the search box refills the grid once the typing pauses: a
    // refill lists up to some 2,000 glyphs (about 20 ms), and doing it for
    // every letter made each key wait for the one before. Text set by code
    // (Esc clearing the box, for one) shows at once. QLineEdit emits
    // textEdited before textChanged, so the flag marks this very change.
    m_searchTimer = new QTimer(this);
    m_searchTimer->setSingleShot(true);
    m_searchTimer->setInterval(kSearchDelayMs);
    connect(m_searchTimer, &QTimer::timeout, this, [this]() { refill(); });
    connect(m_search, &QLineEdit::textEdited, this, [this]() {
        m_searchTyped = true;
        m_searchTimer->start();
    });
    connect(m_search, &QLineEdit::textChanged, this, [this]() {
        if (m_searchTyped) {
            m_searchTyped = false;
            return;
        }
        m_searchTimer->stop();
        refill();
    });
    connect(m_categories, &QListWidget::currentItemChanged, this,
            [this](QListWidgetItem *it) {
                if (!it) return;
                m_category = it->data(Qt::UserRole).toString();
                if (!m_search->text().isEmpty()) {
                    const QSignalBlocker block(m_search);
                    m_search->clear();
                }
                refill();
            });
    connect(m_subset, QOverload<int>::of(&QComboBox::currentIndexChanged), this,
            [this](int) { refill(); });
    connect(m_grid, &QListWidget::currentItemChanged, this,
            [this](QListWidgetItem *it) { updateInfo(it); });
    connect(m_grid, &QListWidget::itemEntered, this, [this](QListWidgetItem *it) { updateInfo(it); });
    m_search->installEventFilter(this);
    m_grid->installEventFilter(this);
    m_grid->viewport()->installEventFilter(this);

    auto *next = new QShortcut(QKeySequence(QStringLiteral("Ctrl+PgDown")), this);
    next->setContext(Qt::WidgetWithChildrenShortcut);
    connect(next, &QShortcut::activated, this, [this]() { stepCategory(1); });
    auto *prev = new QShortcut(QKeySequence(QStringLiteral("Ctrl+PgUp")), this);
    prev->setContext(Qt::WidgetWithChildrenShortcut);
    connect(prev, &QShortcut::activated, this, [this]() { stepCategory(-1); });

    setTabOrder(m_search, m_toneButtons.first());
    for (int i = 1; i < m_toneButtons.size(); ++i)
        setTabOrder(m_toneButtons.at(i - 1), m_toneButtons.at(i));
    setTabOrder(m_toneButtons.last(), m_categories);
    setTabOrder(m_categories, m_subset);
    setTabOrder(m_subset, m_grid);

    retranslate();
    applyTheme();
    showCategory(recent().isEmpty() ? QStringLiteral("smileys") : QStringLiteral("recent"));
}

QString EmojiPicker::categoryName(const QString &id) const {
    if (id == QLatin1String("recent")) return tr("Recent");
    if (id == QLatin1String("smileys")) return tr("Smileys");
    if (id == QLatin1String("people")) return tr("People");
    if (id == QLatin1String("nature")) return tr("Animals & Nature");
    if (id == QLatin1String("food")) return tr("Food & Drink");
    if (id == QLatin1String("travel")) return tr("Travel & Places");
    if (id == QLatin1String("activities")) return tr("Activities");
    if (id == QLatin1String("objects")) return tr("Objects");
    if (id == QLatin1String("symbols")) return tr("Symbols");
    if (id == QLatin1String("flags")) return tr("Flags");
    if (id == QLatin1String("chars")) return tr("Characters");
    return id;
}

QString EmojiPicker::subsetName(const QString &id) const {
    if (id == QLatin1String("chars:typography")) return tr("Punctuation");
    if (id == QLatin1String("chars:spaces")) return tr("Spaces and joiners");
    if (id == QLatin1String("chars:arrows")) return tr("Arrows");
    if (id == QLatin1String("chars:math")) return tr("Math");
    if (id == QLatin1String("chars:currency")) return tr("Currency");
    if (id == QLatin1String("chars:devanagari")) return tr("Devanagari");
    if (id == QLatin1String("chars:box")) return tr("Box drawing");
    if (id == QLatin1String("chars:shapes")) return tr("Shapes and marks");
    return id.mid(6);
}

void EmojiPicker::retranslate() {
    m_search->setPlaceholderText(tr("Search emoji and symbols"));
    m_search->setAccessibleName(tr("Search emoji and symbols"));
    m_categories->setAccessibleName(tr("Categories"));
    m_grid->setAccessibleName(tr("Characters"));
    for (int i = 0; i < m_categories->count(); ++i) {
        QListWidgetItem *it = m_categories->item(i);
        it->setText(categoryName(it->data(Qt::UserRole).toString()));
        it->setToolTip(it->text());
    }
    for (int i = 0; i < m_subset->count(); ++i)
        m_subset->setItemText(i, subsetName(m_subset->itemData(i).toString()));
    const QString toneNames[6] = {tr("No skin tone"), tr("Light skin tone"),
                                  tr("Medium-light skin tone"), tr("Medium skin tone"),
                                  tr("Medium-dark skin tone"), tr("Dark skin tone")};
    for (int t = 0; t < m_toneButtons.size(); ++t) {
        m_toneButtons.at(t)->setToolTip(toneNames[t]);
        m_toneButtons.at(t)->setAccessibleName(toneNames[t]);
    }
    m_hint->setText(tr("Enter or click: insert. Shift+Enter or Shift+click: insert and stay "
                       "open. Ctrl+PgDn / Ctrl+PgUp: next or previous category."));
    m_fontNote->setText(tr("Install a colour emoji font to see these in colour."));
    updateInfo(m_grid->currentItem());
    fitCategoryWidth();
}

void EmojiPicker::fitCategoryWidth() {
    const QFontMetrics fm(m_categories->font());
    int widest = 0;
    for (int i = 0; i < m_categories->count(); ++i)
        widest = qMax(widest, fm.horizontalAdvance(m_categories->item(i)->text()));
    // Item padding (6 px a side in the style sheet), the frame, and some air.
    m_categories->setFixedWidth(qMax(150, widest + 12 + 2 * m_categories->frameWidth() + 16));
}

void EmojiPicker::applyTheme() {
    const NpPalette p = npPalette();
    setStyleSheet(QStringLiteral(
        "QFrame#emojiPicker { background: %1; border: 1px solid %2; border-radius: 6px; }"
        "QLineEdit { background: %3; color: %4; border: 1px solid %5; border-radius: 4px;"
        "  padding: 4px 6px; selection-background-color: %6; selection-color: %7; }"
        "QLineEdit:focus { border-color: %8; }"
        "QListWidget#emojiCategories { background: %9; color: %4; border: none; outline: 0; }"
        "QListWidget#emojiCategories::item { padding: 4px 6px; border-radius: 4px; }"
        "QListWidget#emojiCategories::item:selected { background: %6; color: %7; }"
        "QListWidget#emojiCategories::item:hover:!selected { background: %10; }"
        "QListWidget#emojiGrid { background: %11; border: 1px solid %2; border-radius: 4px;"
        "  outline: 0; }"
        "QLabel { color: %12; background: transparent; }"
        "QLabel#emojiInfo, QLabel#emojiFontNote { color: %4; }"
        "QToolButton { border: 1px solid transparent; border-radius: 4px; padding: 2px; }"
        "QToolButton:hover { background: %10; }"
        "QToolButton:checked { border-color: %8; background: %10; }"
        "QComboBox { background: %3; color: %4; border: 1px solid %5; border-radius: 4px;"
        "  padding: 2px 6px; }"
        "QComboBox QAbstractItemView { background: %3; color: %4;"
        "  selection-background-color: %6; selection-color: %7; }"
        "QScrollBar:vertical { background: %11; width: 10px; }"
        "QScrollBar::handle:vertical { background: %5; border-radius: 4px; min-height: 24px; }"
        "QScrollBar::add-line, QScrollBar::sub-line { height: 0; }")
                      .arg(p.bg, p.border, p.inputBg, p.inputFg, p.inputBorder, p.selectionBg,
                           p.selectionFg, p.inputFocus, p.chromeBg)
                      .arg(p.btnHover, p.cardBg, p.textMuted));
    QPalette gp = m_grid->palette();
    gp.setColor(QPalette::Base, QColor(p.cardBg));
    gp.setColor(QPalette::Text, QColor(p.text));
    m_grid->setPalette(gp);
    QPalette cp = m_categories->palette();
    cp.setColor(QPalette::Base, QColor(p.chromeBg));
    m_categories->setPalette(cp);
    auto *d = static_cast<GlyphDelegate *>(m_grid->itemDelegate());
    d->hover = QColor(p.btnHover);
    d->selected = QColor(p.selectionBg);
    d->selected.setAlpha(110);
    d->text = QColor(p.text);
    d->muted = QColor(p.textMuted);
}

void EmojiPicker::showCategory(const QString &id) {
    for (int i = 0; i < m_categories->count(); ++i) {
        if (m_categories->item(i)->data(Qt::UserRole).toString() == id) {
            if (m_categories->currentRow() == i) {
                m_category = id;
                if (!m_search->text().isEmpty()) {
                    const QSignalBlocker block(m_search);
                    m_search->clear();
                }
                refill();
            } else {
                m_categories->setCurrentRow(i);
            }
            return;
        }
    }
}

void EmojiPicker::stepCategory(int delta) {
    const int n = m_categories->count();
    int row = m_categories->currentRow();
    row = ((row < 0 ? 0 : row) + delta + n) % n;
    m_categories->setCurrentRow(row);
}

void EmojiPicker::setSkinTone(int tone) {
    tone = qBound(0, tone, 5);
    if (QToolButton *b = m_toneButtons.value(tone)) b->setChecked(true);
    if (tone == m_tone) return;
    m_tone = tone;
    Config::instance().emojiSkinTone = tone;
    Config::instance().save();
    // Redraw the toned glyphs in place; the selection stays where it was.
    const auto &cat = EmojiCatalog::instance();
    for (int i = 0; i < m_grid->count(); ++i) {
        QListWidgetItem *it = m_grid->item(i);
        const int entry = it->data(EntryRole).toInt();
        if (entry < 0 || cat.entries().at(entry).toneAt.isEmpty()) continue;
        if (m_category == QLatin1String("recent") && m_search->text().isEmpty()) continue;
        const QString t = EmojiCatalog::withTone(cat.entries().at(entry), m_tone);
        it->setText(t);
        it->setData(InsertRole, t);
    }
    updateInfo(m_grid->currentItem());
}

void EmojiPicker::addItem(const QString &text, int entry) {
    const auto &cat = EmojiCatalog::instance();
    auto *it = new QListWidgetItem(text, m_grid);
    it->setData(InsertRole, text);
    it->setData(EntryRole, entry);
    const bool emoji = entry >= 0
                           ? !cat.entries().at(entry).section.startsWith(QLatin1String("chars"))
                           : text.toUcs4().value(0) >= 0x1F000;
    it->setData(Qt::FontRole, glyphFont(emoji));
    QString name = entry >= 0 ? cat.entries().at(entry).name : QString();
    if (entry >= 0 && !cat.entries().at(entry).localName.isEmpty())
        name = cat.entries().at(entry).localName;
    it->setData(Qt::AccessibleTextRole, name.isEmpty() ? NpUnicodeHex::labels(text) : name);
    QString tip = name.isEmpty() ? QString() : name + QLatin1Char('\n');
    if (entry >= 0 && name != cat.entries().at(entry).name)  // a pack name: English as well
        tip += cat.entries().at(entry).name + QLatin1Char('\n');
    it->setToolTip(tip + NpUnicodeHex::labels(text));
}

void EmojiPicker::fillEntries(const QVector<int> &entries, const QString &extraText) {
    const auto &cat = EmojiCatalog::instance();
    m_grid->clear();
    QSet<QString> shown;  // the rupee sign is in two character subsets
    if (!extraText.isEmpty()) {
        addItem(extraText, cat.find(extraText));
        shown.insert(extraText);
    }
    for (int e : entries) {
        const QString t = EmojiCatalog::withTone(cat.entries().at(e), m_tone);
        if (shown.contains(t)) continue;
        shown.insert(t);
        addItem(t, e);
    }
    if (m_grid->count() > 0) m_grid->setCurrentRow(0);
    updateInfo(m_grid->currentItem());
}

void EmojiPicker::fillTexts(const QStringList &texts) {
    const auto &cat = EmojiCatalog::instance();
    m_grid->clear();
    for (const QString &t : texts) addItem(t, cat.find(t));
    if (m_grid->count() > 0) m_grid->setCurrentRow(0);
    updateInfo(m_grid->currentItem());
}

void EmojiPicker::flushSearch() {
    if (!m_searchTimer || !m_searchTimer->isActive()) return;
    m_searchTimer->stop();
    refill();
}

void EmojiPicker::refill() {
    if (m_searchTimer) m_searchTimer->stop();
    const auto &cat = EmojiCatalog::instance();
    const QString q = m_search->text().trimmed();
    const bool chars = m_category == QLatin1String("chars") && q.isEmpty();
    m_subset->setVisible(chars);
    // Search results span every category: none is shown as chosen meanwhile.
    if (!q.isEmpty())
        m_categories->clearSelection();
    else if (QListWidgetItem *cur = m_categories->currentItem())
        cur->setSelected(true);
    if (!q.isEmpty()) {
        // "1F525", "U+1F525" or a pasted character lead the results.
        QString extra;
        static const QRegularExpression hex(QStringLiteral("^(?:[uU]\\+)?([0-9A-Fa-f]{2,6})$"));
        const auto m = hex.match(q);
        if (m.hasMatch()) {
            const uint cp = m.captured(1).toUInt(nullptr, 16);
            if (NpUnicodeHex::checkCodePoint(cp, &EmojiCatalog::knows) == NpUnicodeHex::Error::None)
                extra = QString::fromUcs4(&cp, 1);
        } else if (cat.find(q) >= 0) {
            extra = q;
        }
        fillEntries(cat.search(q), extra);
        if (m_grid->count() == 0) m_info->setText(tr("No matches"));
        return;
    }
    if (m_category == QLatin1String("recent")) {
        fillTexts(recent());
        if (m_grid->count() == 0) m_info->setText(tr("Nothing inserted yet"));
        return;
    }
    if (chars) {
        fillEntries(cat.section(m_subset->currentData().toString()));
        return;
    }
    fillEntries(cat.section(m_category));
}

void EmojiPicker::updateInfo(QListWidgetItem *item) {
    if (!item) {
        m_info->clear();
        return;
    }
    const QString text = item->data(InsertRole).toString();
    const int entry = item->data(EntryRole).toInt();
    QString name;
    if (entry >= 0) {
        const EmojiEntry &e = EmojiCatalog::instance().entries().at(entry);
        name = e.localName.isEmpty() ? e.name : e.localName;
    }
    m_info->setText(name.isEmpty() ? NpUnicodeHex::labels(text)
                                   : name + QStringLiteral("  \u00B7  ") + NpUnicodeHex::labels(text));
}

bool EmojiPicker::activateRow(int row, bool keepOpen) {
    QListWidgetItem *it = m_grid->item(row);
    if (!it) return false;
    const QString text = it->data(InsertRole).toString();
    if (!m_target) {
        m_info->setText(tr("The editor this was opened for is closed."));
        return false;
    }
    if (auto *sci = qobject_cast<QsciScintilla *>(m_target.data())) {
        if (sci->isReadOnly()) {
            m_info->setText(tr("The document is read-only."));
            return false;
        }
        NpTextCommit::commit(sci, text);
    } else if (!NpTextField::isPlainField(m_target)) {
        m_info->setText(tr("This field is read-only."));
        return false;
    } else if (!NpTextField::insert(m_target, text)) {
        m_info->setText(tr("This does not fit in the field."));
        return false;
    }
    addRecent(text);
    emit inserted(text);
    if (keepOpen) {
        m_grid->setCurrentRow(row);
        return true;
    }
    QPointer<QWidget> target = m_target;
    close();
    if (target) target->setFocus();
    return true;
}

static bool isRecentEntry(const QString &s) {
    if (s.isEmpty() || s.size() > 64) return false;
    for (int i = 0; i < s.size(); ++i) {
        const QChar c = s.at(i);
        if (c.isHighSurrogate() && i + 1 < s.size() && s.at(i + 1).isLowSurrogate()) {
            ++i;
            continue;
        }
        if (c.isSurrogate() || c.category() == QChar::Other_Control) return false;
    }
    return true;
}

QStringList EmojiPicker::recent() {
    QStringList r;
    for (const QString &s : Config::instance().recentSymbols) {
        if (r.size() >= kMaxRecent) break;
        if (isRecentEntry(s) && !r.contains(s)) r << s;
    }
    return r;
}

void EmojiPicker::addRecent(const QString &text) {
    if (!isRecentEntry(text)) return;
    QStringList &r = Config::instance().recentSymbols;
    r = recent();
    r.removeAll(text);
    r.prepend(text);
    while (r.size() > kMaxRecent) r.removeLast();
    Config::instance().save();
}

void EmojiPicker::popupFor(QWidget *target) {
    m_target = target;
    applyTheme();
    fitCategoryWidth();
    m_fontNote->setVisible(!drawsColourEmoji(glyphFont(true)));
    if (!m_search->text().isEmpty()) {
        const QSignalBlocker block(m_search);
        m_search->clear();
    }
    showCategory(m_category.isEmpty() || (m_category == QLatin1String("recent") && recent().isEmpty())
                     ? (recent().isEmpty() ? QStringLiteral("smileys") : QStringLiteral("recent"))
                     : m_category);
    if (m_category == QLatin1String("recent")) refill();  // pick up inserts since last time
    // Every category in view without scrolling, in any language and style.
    ensurePolished();
    m_categories->ensurePolished();
    m_categories->setMinimumHeight(m_categories->sizeHintForRow(0) * m_categories->count() +
                                   2 * m_categories->frameWidth() + 4);
    adjustSize();
    QPoint below, above;
    QScreen *screen = nullptr;
    if (auto *sci = qobject_cast<QsciScintilla *>(target)) {
        const long pos = sci->SendScintilla(QsciScintillaBase::SCI_GETCURRENTPOS);
        const int x = int(sci->SendScintilla(QsciScintillaBase::SCI_POINTXFROMPOSITION, 0UL, pos));
        const int y = int(sci->SendScintilla(QsciScintillaBase::SCI_POINTYFROMPOSITION, 0UL, pos));
        const long line = sci->SendScintilla(QsciScintillaBase::SCI_LINEFROMPOSITION, pos);
        const int h = int(sci->SendScintilla(QsciScintillaBase::SCI_TEXTHEIGHT, line));
        const QRect vr = sci->viewport()->rect();
        const QPoint caret(qBound(vr.left(), x, vr.right()), qBound(vr.top(), y, vr.bottom()));
        below = sci->viewport()->mapToGlobal(caret + QPoint(0, h + 2));
        above = sci->viewport()->mapToGlobal(caret - QPoint(0, 2));
        screen = QGuiApplication::screenAt(below);
        if (!screen) screen = sci->screen();
    } else if (target) {
        const QRect r = target->inputMethodQuery(Qt::ImCursorRectangle).toRect();
        below = target->mapToGlobal(r.bottomLeft() + QPoint(0, 2));
        above = target->mapToGlobal(r.topLeft() - QPoint(0, 2));
        screen = QGuiApplication::screenAt(below);
        if (!screen) screen = target->screen();
    } else if (parentWidget()) {
        below = above = parentWidget()->mapToGlobal(parentWidget()->rect().center());
        screen = parentWidget()->screen();
    }
    if (!screen) screen = QGuiApplication::primaryScreen();
    const QRect avail = screen ? screen->availableGeometry() : QRect(0, 0, 1280, 800);
    const QSize sz = size();
    int px = qBound(avail.left(), below.x(), qMax(avail.left(), avail.right() - sz.width()));
    int py = below.y();
    if (py + sz.height() > avail.bottom()) py = above.y() - sz.height();
    py = qBound(avail.top(), py, qMax(avail.top(), avail.bottom() - sz.height()));
    move(px, py);
    show();
    raise();
    activateWindow();
    m_search->setFocus();
}

void EmojiPicker::showEvent(QShowEvent *event) {
    QFrame::showEvent(event);
    m_search->setFocus();
}

bool EmojiPicker::eventFilter(QObject *obj, QEvent *event) {
    if (obj == m_grid->viewport() && event->type() == QEvent::MouseButtonRelease) {
        auto *me = static_cast<QMouseEvent *>(event);
        if (me->button() == Qt::LeftButton) {
            const QModelIndex idx = m_grid->indexAt(me->pos());
            if (idx.isValid()) {
                activateRow(idx.row(), me->modifiers() & Qt::ShiftModifier);
                return true;
            }
        }
    }
    if (event->type() != QEvent::KeyPress) return QFrame::eventFilter(obj, event);
    auto *ke = static_cast<QKeyEvent *>(event);
    const bool shift = ke->modifiers() & Qt::ShiftModifier;
    const bool enter = ke->key() == Qt::Key_Return || ke->key() == Qt::Key_Enter;
    if (obj == m_search) {
        // A key that uses the results first shows them for what was typed.
        if (enter || ke->key() == Qt::Key_Down || ke->key() == Qt::Key_PageDown) flushSearch();
        if (enter) {
            activateRow(qMax(0, m_grid->currentRow()), shift);
            return true;
        }
        if (ke->key() == Qt::Key_Down || ke->key() == Qt::Key_PageDown) {
            m_grid->setFocus();
            if (!m_grid->currentItem() && m_grid->count()) m_grid->setCurrentRow(0);
            return true;
        }
    } else if (obj == m_grid) {
        if (enter) {
            activateRow(m_grid->currentRow(), shift);
            return true;
        }
        // Typing in the grid goes to the search box.
        const QString t = ke->text();
        const bool cmd = ke->modifiers() & (Qt::ControlModifier | Qt::AltModifier | Qt::MetaModifier);
        if (!cmd && !t.isEmpty() && t.at(0).isPrint()) {
            m_search->setFocus();
            m_search->insert(t);
            return true;
        }
        if (!cmd && ke->key() == Qt::Key_Backspace) {
            m_search->setFocus();
            m_search->backspace();
            return true;
        }
    }
    return QFrame::eventFilter(obj, event);
}

void EmojiPicker::keyPressEvent(QKeyEvent *event) {
    if (event->key() == Qt::Key_Escape) {
        if (!m_search->text().isEmpty()) {
            m_search->clear();
            m_search->setFocus();
        } else {
            close();
        }
        event->accept();
        return;
    }
    QFrame::keyPressEvent(event);
}

void EmojiPicker::changeEvent(QEvent *event) {
    if (event->type() == QEvent::LanguageChange) retranslate();
    QFrame::changeEvent(event);
}
