// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef NOTEPATRA_EMOJI_PICKER_H
#define NOTEPATRA_EMOJI_PICKER_H

// Edit > Insert > Emoji & Symbols: a popup near the caret with a search box,
// categories, a glyph grid and a skin-tone choice. Inserts at every caret of
// the editor it was opened for, as one undo step, or into a plain text field.

#include <QFrame>
#include <QPointer>
#include <QStringList>

class QComboBox;
class QLabel;
class QLineEdit;
class QListWidget;
class QListWidgetItem;
class QToolButton;

class EmojiPicker : public QFrame {
    Q_OBJECT
public:
    enum Role { InsertRole = Qt::UserRole + 1, EntryRole, CodesRole };
    static constexpr int kMaxRecent = 36;
    // How long typing in the search box pauses before the grid is refilled.
    static constexpr int kSearchDelayMs = 120;

    explicit EmojiPicker(QWidget *parent = nullptr);

    // Show near `target`'s caret (an editor or a plain text field); inserts go there.
    void popupFor(QWidget *target);
    QWidget *target() const { return m_target; }

    // Insert the grid item at `row`. keepOpen = Shift (picker stays up).
    bool activateRow(int row, bool keepOpen);
    // Category ids: "recent", "smileys" ... "flags", "chars".
    void showCategory(const QString &id);
    QString currentCategory() const { return m_category; }
    int skinTone() const { return m_tone; }
    void setSkinTone(int tone);

    QLineEdit *searchBox() const { return m_search; }
    QListWidget *grid() const { return m_grid; }
    QListWidget *categoryList() const { return m_categories; }
    QComboBox *subsetBox() const { return m_subset; }
    QLabel *infoLabel() const { return m_info; }
    QToolButton *toneButton(int tone) const { return m_toneButtons.value(tone); }
    // The "install a colour emoji font" note, shown when emoji draw without colour.
    QLabel *fontNote() const { return m_fontNote; }
    // Whether `font` draws a sample emoji in colour (not a box, blank or monochrome).
    static bool drawsColourEmoji(const QFont &font);
    // The font the grid draws emoji (or other characters) with.
    QFont glyphFont(bool emoji) const;

    // Recent inserts, newest first (Config::recentSymbols).
    // Saved entries that are too long, hold control characters or lone
    // surrogates are dropped.
    static QStringList recent();
    static void addRecent(const QString &text);

signals:
    void inserted(const QString &text);

protected:
    bool eventFilter(QObject *obj, QEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void changeEvent(QEvent *event) override;
    void showEvent(QShowEvent *event) override;

private:
    void retranslate();
    void applyTheme();
    void refill();
    void flushSearch();  // a refill the typing put off, now
    void fillTexts(const QStringList &texts);
    void fillEntries(const QVector<int> &entries, const QString &extraText = QString());
    void addItem(const QString &text, int entry);
    void updateInfo(QListWidgetItem *item);
    void stepCategory(int delta);
    void fitCategoryWidth();
    QString categoryName(const QString &id) const;
    QString subsetName(const QString &id) const;

    QPointer<QWidget> m_target;
    QLineEdit *m_search = nullptr;
    QListWidget *m_categories = nullptr;
    QComboBox *m_subset = nullptr;
    QListWidget *m_grid = nullptr;
    QLabel *m_info = nullptr;
    QLabel *m_hint = nullptr;
    QLabel *m_fontNote = nullptr;
    QList<QToolButton *> m_toneButtons;
    QString m_category;
    int m_tone = 0;
    class QTimer *m_searchTimer = nullptr;
    bool m_searchTyped = false;
};

#endif
