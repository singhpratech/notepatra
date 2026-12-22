// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef NOTEPATRA_TYPING_COMPOSER_H
#define NOTEPATRA_TYPING_COMPOSER_H

#include <QObject>
#include <QPointer>
#include <QRect>
#include <QSet>
#include <QStringList>

#include <functional>

class QKeyEvent;
class QsciLexer;
class QsciScintilla;
class TypingPopup;
class QWidget;

// Phonetic typing: Latin keys typed into an editor or a text field are held
// in a buffer, shown with their conversions in a popup at the caret, and only
// the chosen word is inserted (through NpTextCommit for an editor, an
// input-method commit for a text field). Installed as an event filter on each
// widget only after the user first turns typing on; while off it passes every
// event through untouched.
class TypingComposer : public QObject {
    Q_OBJECT
public:
    // Candidates for `input` in `scheme`, best first (at most 8 are shown).
    using Converter = std::function<QStringList(const QString &scheme, const QString &input,
                                                bool nativeDigits)>;

    explicit TypingComposer(Converter convert, QObject *parent = nullptr);
    ~TypingComposer() override;

    // Filters `w` (an editor and its viewport, or a QLineEdit / QPlainTextEdit /
    // QTextEdit); a second call for the same widget does nothing.
    void attach(QWidget *w);
    bool isAttached(QWidget *w) const;

    // Turning typing off (or changing the scheme) commits a pending word first.
    void setEnabled(bool on);
    bool isEnabled() const { return m_enabled; }
    void setConverter(Converter convert) { m_convert = std::move(convert); }
    void setScheme(const QString &scheme);
    QString scheme() const { return m_scheme; }
    void setNativeDigits(bool on) { m_nativeDigits = on; }
    bool nativeDigits() const { return m_nativeDigits; }
    // Signs that always continue a word in this scheme (besides letters).
    void setWordChars(const QString &chars) { m_wordChars = chars; }

    bool isComposing() const { return !m_buffer.isEmpty(); }
    QString buffer() const { return m_buffer; }
    QStringList candidates() const { return m_candidates; }
    int selectedIndex() const { return m_selected; }
    QWidget *popup() const;
    // Where candidate `index` is drawn, in popup coordinates.
    QRect candidateRect(int index) const;
    QWidget *target() const { return m_target; }

    // Commits the selected candidate (no-op when nothing is pending).
    void commitPending();

    // Whether a composition may start at the caret: a code file composes only
    // inside comments and strings, prose (no lexer, plain text, Markdown, CSV)
    // everywhere.
    static bool composeAllowedAt(QsciScintilla *ed);
    // Whether `style` of `lexer` is a comment, a string or prose text.
    static bool composesInStyle(QsciLexer *lexer, int style);
    // The caret's line before the caret, at most its last 4000 bytes.
    static QString editorTextBeforeCaret(QsciScintilla *ed);

signals:
    void enabledChanged(bool on);

protected:
    bool eventFilter(QObject *obj, QEvent *ev) override;

private:
    QWidget *ownerOf(QObject *obj) const;
    bool handleKey(QWidget *w, QKeyEvent *ke);
    bool startsComposition(QWidget *w, const QString &text) const;
    bool joinsBuffer(const QString &text) const;
    QString best(const QString &input) const;
    QString lineBeforeCaret() const;
    void startOrAppend(QWidget *w, const QString &text);
    void watchTarget(QWidget *w);
    void refresh();
    void commit(QString word, QKeyEvent *trailing);
    void cancel();
    void select(int index);
    void placePopup();

    Converter m_convert;
    bool m_enabled = false;
    bool m_nativeDigits = false;
    bool m_reentry = false;
    QString m_scheme;
    QString m_wordChars;
    QString m_buffer;
    QStringList m_candidates;
    int m_selected = 0;
    QPointer<QWidget> m_target;
    // While composing: the target's text-change signals, and its plain text at the start.
    QList<QMetaObject::Connection> m_watch;
    QString m_snapshot;
    QSet<QWidget *> m_attached;
    TypingPopup *m_popup = nullptr;
};

#endif
