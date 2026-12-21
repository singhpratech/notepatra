// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef NOTEPATRA_EMOJI_PICKER_H
#define NOTEPATRA_EMOJI_PICKER_H

// Edit > Insert > Emoji & Symbols: a popup near the caret with a search box,
// categories, a glyph grid and a skin-tone choice. Inserts at every caret of
// the editor it was opened for, as one undo step.

#include <QFrame>
#include <QPointer>
#include <QStringList>

class QComboBox;
class QLabel;
class QLineEdit;
class QListWidget;
class QListWidgetItem;
class QToolButton;
class QsciScintilla;

class EmojiPicker : public QFrame {
    Q_OBJECT
public:
    enum Role { InsertRole = Qt::UserRole + 1, EntryRole, CodesRole };
    static constexpr int kMaxRecent = 36;

    explicit EmojiPicker(QWidget *parent = nullptr);

    // Show near `target`'s caret; inserts go to `target`.
    void popupFor(QsciScintilla *target);
    QsciScintilla *target() const { return m_target; }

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

    // Recent inserts, newest first (Config::recentSymbols).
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
    void fillTexts(const QStringList &texts);
    void fillEntries(const QVector<int> &entries, const QString &extraText = QString());
    void addItem(const QString &text, int entry);
    void updateInfo(QListWidgetItem *item);
    void stepCategory(int delta);
    QString categoryName(const QString &id) const;
    QString subsetName(const QString &id) const;

    QPointer<QsciScintilla> m_target;
    QLineEdit *m_search = nullptr;
    QListWidget *m_categories = nullptr;
    QComboBox *m_subset = nullptr;
    QListWidget *m_grid = nullptr;
    QLabel *m_info = nullptr;
    QLabel *m_hint = nullptr;
    QList<QToolButton *> m_toneButtons;
    QString m_category;
    int m_tone = 0;
};

#endif
