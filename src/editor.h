// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef EDITOR_H
#define EDITOR_H

#include <Qsci/qsciscintilla.h>
#include <Qsci/qscilexer.h>
#include <QString>
#include <QSet>
#include <QVector>
#include <QElapsedTimer>
#include <limits>
#include <QMap>
#include <QPoint>
#include <QVariant>

#include "editor_symbols.h"
#include "edit_journal_hook.h"
#include "unicode_hex.h"

class QContextMenuEvent;
class QMenu;

class Editor : public QsciScintilla {
    Q_OBJECT
public:
    explicit Editor(QWidget *parent = nullptr);
    ~Editor() override;

    bool loadFile(const QString &path, QString *errorOut = nullptr);
    bool saveFile(const QString &path = QString());
    // Both let a pending phonetic word land first (typing_flush.h).
    void setText(const QString &text) override;
    void setReadOnly(bool ro) override;
    // Point the buffer at a file already moved on disk; never writes.
    void retargetPath(const QString &newPath);
    void setLanguage(const QString &lang);
    void applyTheme(const QString &themeName);
    void setDocumentRulersVisible(bool visible);
    void setCrosshairVisible(bool visible);
    bool documentRulersVisible() const { return m_showDocumentRulers; }
    bool crosshairVisible() const { return m_showCrosshair; }

    // v0.1.42 — re-apply every Config-controlled editor setting to this
    // instance. Used by setupEditor() at construction, by the Preferences
    // dialog after the user clicks OK, and by anything else that mutates
    // the global Config and needs the change to propagate. Single source
    // of truth — every Config field that affects the editor is consumed
    // here, NOT scattered across the codebase.
    void applyConfig();

    // v0.1.42 — encoding API that actually works.
    // setEncoding(name) just updates m_encoding so future saves use it.
    // reloadWithEncoding(name) re-reads bytes from disk and decodes them
    // through the new codec (refuses + returns false if buffer is dirty
    // unless force=true, since the in-memory edits would be lost).
    // convertEncoding(name) keeps current text but changes the encoding
    // label so the next save writes the bytes in the new encoding (and
    // adds/removes BOM as appropriate).
    void setEncoding(const QString &name);
    bool reloadWithEncoding(const QString &name, bool force = false);
    // Returns false (and leaves the encoding alone) when the document holds
    // characters the target encoding cannot store, e.g. Hindi in
    // Windows-1252: saving would have written them as '?'. *problem gets a
    // message for the user.
    // problemLocalized gets the same message in the UI language.
    bool convertEncoding(const QString &name, QString *problem = nullptr,
                         QString *problemLocalized = nullptr);

    // Empty when every character of `text` can be written in `encoding`;
    // otherwise a user-facing message naming the first character that
    // cannot. Unicode encodings (UTF-8/16/32) always return empty. English
    // (MCP replies) unless `localized` (dialogs).
    static QString unencodableReport(const QString &encoding, const QString &text,
                                     bool localized = false);

    // Edit > Normalize Unicode (NFC): the selection, or the whole document
    // when nothing is selected, in Unicode NFC, as one undo step. Returns
    // false when the text was already NFC (nothing changes).
    bool normalizeToNfc();
    // Edit > Insert > Unicode Code/Character (Alt+X, as in Word): hex before
    // each caret (or selected) becomes its character, a character becomes
    // U+XXXX. One undo step. Returns an error message, or empty on success.
    QString toggleUnicodeAtCaret(NpUnicodeHex::Known known = nullptr);
    // The status message for a refused Alt+X (`selection`: it was a selection).
    static QString unicodeToggleMessage(const NpUnicodeHex::Result &r, bool selection);
    // After a save refused for unencodable text: switch the document to
    // UTF-8 and save it to `path` (empty = its own path).
    bool saveAsUtf8Instead(const QString &path = QString());
    // Why the last saveFile() returned false, when it refused on purpose
    // (unencodable characters). Empty after a successful save or a plain
    // write error. English; the Localized one is for dialogs.
    QString lastSaveError() const { return m_lastSaveError; }
    QString lastSaveErrorLocalized() const { return m_lastSaveErrorLocalized; }

    // v0.1.42 — EOL mode by name. Updates QsciScintilla's eol mode AND
    // m_eolName so the status bar reflects the change. Optionally
    // converts existing line endings via convertEols().
    void setEolModeByName(const QString &name, bool convertExisting);
    // Every line end to `mode` in one replacement (QsciScintilla's own goes
    // one line at a time, quadratic in the document's size). One undo step.
    void convertEols(EolMode mode);

    // Replaces the whole text with `len` UTF-8 bytes in one step, the way a
    // big document must be loaded (large_doc.h): the size limits and the
    // lexer for `language` (empty: keep the current one) are set first, on
    // an empty document, so nothing is wrapped or styled eagerly; the bytes
    // go in without an undo copy and without per-insert notifications (one
    // textChanged() at the end); the caret ends at the top. NUL bytes are
    // kept. The undo history is cleared. `markModified`: the buffer counts
    // as unsaved afterwards (a restored unsaved buffer); otherwise the
    // modified flag is as the caller leaves it.
    void bulkLoad(const char *utf8, qint64 len, const QString &language = QString(),
                  bool markModified = false);
    // bulkLoad(), but as loadFile() shows a file: in long-line view when a
    // line is over NpLargeDoc::kLongLineBytes (an unsaved buffer restored
    // from the session).
    void loadText(const char *utf8, qint64 len, const QString &language = QString(),
                  bool markModified = false);
    // A file-backed buffer whose text comes from elsewhere (an unsaved
    // buffer restored from the session): `path` with the encoding and line
    // endings it had, `utf8` as its text, counted as modified. The file is
    // not read.
    void adoptFile(const QString &path, const QString &encoding, const QString &eolName,
                   const char *utf8, qint64 len);
    // Counts inserts and deletes (undo, redo and bulkLoad too): equal
    // stamps mean the same text.
    qint64 editStamp() const { return m_editStamp; }
    // Milliseconds since the last insert or delete; the largest qint64 when
    // there has been none.
    qint64 msSinceEdit() const {
        return m_lastEdit.isValid() ? m_lastEdit.elapsed() : std::numeric_limits<qint64>::max();
    }
    // Size class of the text now: 0 small, 1 over kWrapMaxBytes / the
    // completion limit, 2 over kLargeDocBytes (see large_doc.h).
    int sizeClass() const { return m_sizeClass; }
    // Word wrap, word completion, indent guides, the edge line and brace
    // matching as Config asks, within the size limits. Part of applyConfig();
    // also run when an edit moves the document across a limit.
    void applySizeLimits();
    // True when Config wants word wrap but this document is too big for it.
    bool wrapHeldOff() const;

    // Over NpLargeDoc::kQuietChangesBytes, unless assistive technology needs
    // them (NpA11y::fullSupportWanted()), Scintilla's insert and delete
    // notifications are masked (see large_doc.h). The editor takes each change from its before-change
    // notice and finishes it once the change is in: at the next change, at
    // the end of the key or input-method event, at a save point, before a
    // journal flush or bulk load, and from the event loop. What an insert or
    // delete feeds (journal, change history, word completion, textChanged,
    // linesChanged, size limits) gets it there.
    Q_INVOKABLE void settleChange();
    // The mask for the document's size and NpA11y::fullSupportWanted() now.
    void applyChangeMask();
    bool changesMasked() const { return m_changesMasked; }

    // Long-line view. Scintilla lays out a whole line to draw any part of
    // it, so a file with a line over NpLargeDoc::kLongLineBytes (a 200 MB
    // one-line JSON took over a minute per key) opens read-only with its
    // long lines cut into pieces of about kLongLinePieceBytes, under a
    // banner offering Format JSON and Edit anyway. The cuts exist on screen
    // only: saving, copying and documentBytes() give the text without them.
    bool isLongLineView() const { return !m_viewCuts.isEmpty(); }
    // The longest line of the text last loaded from a file, in bytes.
    qint64 longestLine() const { return m_longestLine; }
    // The document's UTF-8 bytes from `from` to `to` (-1: the end), in
    // Scintilla positions; in the long-line view without the cuts.
    QByteArray documentBytes(qint64 from = 0, qint64 to = -1) const;
    // The text as the file holds it (text(), without a long-line view's
    // cuts): what MCP and the AI read.
    QString fileText() const;
    // The selection, likewise without the cuts.
    QString selectedFileText() const;
    // Long-line view: a document offset (as documentBytes() counts) to a
    // Scintilla position, and back. `end`: the offset ends a span, so a cut
    // right there stays outside it. The same number outside the view.
    qint64 viewPosFromDoc(qint64 docPos, bool end = false) const;
    qint64 docPosFromView(qint64 viewPos) const;
    // The banner's buttons. Edit anyway: the text whole and editable.
    // Format JSON: pretty-printed on a worker thread, then loaded as an
    // unsaved change; formatJsonFinished(ok) follows.
    void editLongLineAnyway();
    void formatLongLineJson();
    bool isFormattingJson() const { return m_formattingJson; }
    void copy() override;

    // v0.1.42 — zoom helpers that actually persist.
    void zoomInPersistent();
    void zoomOutPersistent();
    void zoomResetPersistent();

    // The edit journal (edit_journal.h) this document reports its changes
    // to; none by default. The hook must outlive the editor or be cleared.
    void setJournalHook(EditJournalHook *hook) { m_journal = hook; }
    EditJournalHook *journalHook() const { return m_journal; }
    // The document at its last save point, as far as anything outside the
    // buffer holds it (opened from or saved to a file, or empty).
    const JournalBase &journalBase() const { return m_journalBase; }

    // RAII guard for wholesale programmatic setText() outside loadFile().
    // Suppresses per-line change-history churn; on scope exit resets the
    // changed-lines state so markers/counts never reflect a bulk replace.
    class ScopedBulkLoad {
    public:
        explicit ScopedBulkLoad(Editor *e) : m_e(e), m_prev(e->m_loadingFile) {
            e->m_loadingFile = true;
        }
        ~ScopedBulkLoad() {
            m_e->m_loadingFile = m_prev;
            m_e->m_modifiedLines.clear();
            m_e->m_savedLines.clear();
            m_e->markerDeleteAll(22);
            m_e->markerDeleteAll(23);
            emit m_e->changeHistoryUpdated();
        }
        ScopedBulkLoad(const ScopedBulkLoad &) = delete;
        ScopedBulkLoad &operator=(const ScopedBulkLoad &) = delete;
    private:
        Editor *m_e;
        bool m_prev;
    };

    QString filePath() const { return m_filePath; }
    QString language() const { return m_language; }
    QString encoding() const { return m_encoding; }
    QString eolModeName() const { return m_eolName; }

    // Public so tests can verify the exact Notepad++ palette is applied
    // without having to construct a full Editor (which pulls in the Rust core).
    static void applyNotepadPlusPalette(QsciLexer *lexer, const QFont &baseFont);

    // v0.1.44 — language-aware comment syntax. Public + static so tests
    // and the right-click menu can both query without constructing an
    // Editor. Returns empty strings for languages that lack the given
    // comment kind; "Plain Text" / unknown returns all empty.
    struct CommentSyntax { QString line; QString blockOpen; QString blockClose; };
    static CommentSyntax commentSyntaxFor(const QString &lang);

    // Clamped to [1, lines()]; returns the line actually landed on.
    int gotoLine(int line);
    void updateGitGutter();
    void duplicateLine();
    void deleteLine();
    void moveLineUp();
    void moveLineDown();
    void toggleComment();
    void toggleBlockComment();

    // v0.1.45 — explicit Comment / Uncomment per kind, in addition to
    // the toggles. Explicit: callers know exactly which direction
    // they want, so the right-click menu and Ctrl+K (comment) /
    // Ctrl+Alt+U (uncomment) shortcuts can do "always-add" or
    // "always-remove" without depending on the current line state.
    void commentLine();
    void uncommentLine();
    void commentBlock();
    void uncommentBlock();

    void toggleWordWrap();
    void toggleWhitespace();
    void toggleEol();

    // v0.1.124 — View → Show Symbol, in one place.
    //
    // Reads every Show Symbol field from Config and applies it: whitespace
    // dots, EOL markers, wrap symbol, and the two non-printing-character
    // tables. Menu handlers set the Config field and call this on each tab, so
    // there is exactly one code path from setting to pixels — the previous
    // menu poked setWhitespaceVisibility() directly from three different
    // lambdas and persisted none of it.
    void applySymbolSettings();

    // Show Symbol for views that are NOT Editors.
    //
    // The Compare panes and the formatter output panels are plain
    // QsciScintilla, so they never run applySymbolSettings(). Compare is the
    // case that stings: two files differing only by an invisible character
    // would show two identical-looking lines while the diff insists they
    // differ — which is precisely the situation this whole feature exists to
    // resolve.
    // Inline, and a pure forwarder: an out-of-line body in editor.cpp meant
    // test_fmtpanel_diff and test_compare_widget could not link at all, since
    // they build compare.cpp/fmtpanel.cpp but deliberately do not build the
    // editor. Keep the real work in EditorSymbols.
    static void applySymbolsTo(QsciScintilla *sci) {
        EditorSymbols::applyFromConfig(sci);
    }
    void goToMatchingBrace();
    void clearBraceHighlight();

    // D3 — status-bar word count cache. lastWordCount() is O(1) and may be
    // stale; -1 = not yet computed OR suppressed above kWordCountMaxBytes.
    int lastWordCount() const { return m_wordCount; }
    bool wordCountDirty() const { return m_wordCountDirty; }
    int recomputeWordCount();
    static constexpr int kWordCountMaxBytes = 2 * 1024 * 1024;

    // D8 — session-autosave change detection: set on textChanged, cleared by
    // MainWindow::saveSession after a successful session.json write.
    bool sessionTextDirty() const { return m_sessionTextDirty; }
    void clearSessionTextDirty() { m_sessionTextDirty = false; }

    // Public so the perf contract test can drive it directly.
    void highlightAllOccurrences(const QString &word);

signals:
    void cursorPositionUpdated(int line, int col, int pos);
    void encodingChanged(const QString &name);
    void eolModeChanged(const QString &name);
    // v0.1.92 — emitted whenever m_modifiedLines / m_savedLines changes so
    // the status bar can refresh its "N unsaved · M saved" counter.
    void changeHistoryUpdated();
    // The file path (Save As / rename) or the language changed.
    void documentIdentityChanged();
    // Emitted just before the context menu opens, so a feature can add
    // entries to `menu`. `pos` is the click position in viewport pixels.
    void contextMenuAboutToShow(QMenu *menu, const QPoint &pos);

public:
    // Completion for a word holding non-ASCII text before the caret (run on
    // every typed character when `fromTyping`). True when a list is shown.
    // `typedKeys`: the keys the word took (a phonetic word just picked from
    // the typing popup), counted toward the threshold instead of its length
    // when larger; Enter then still starts a new line (Tab takes a word). A Devanagari word gets Hindi suggestions: this document's
    // words, then other open documents', then the bundled list (hindi_words.h).
    bool showUnicodeWordCompletion(bool fromTyping, int typedKeys = 0);
    // True when a completion list at the caret's word (or `anchor`) has a screen under it.
    bool completionAnchorOnScreen(long anchor = -1);
    // What that completion has cost so far: full word counts, document bytes
    // read on the GUI thread, and bytes counted on the worker instead (this
    // document's words wanted for another document's Hindi suggestions).
    struct CompletionStats {
        int rebuilds = 0;
        qint64 bytesRead = 0;
        qint64 bytesCountedOffThread = 0;
    };
    CompletionStats completionStats() const { return m_completionStats; }
    // True when no background word count is running or queued.
    static bool wordCountIdle();
    // The counted words (empty until a list was needed once).
    QMap<QString, int> completionWords() const { return m_unicodeWords; }
    // The words of the last list showUnicodeWordCompletion() showed, in its order.
    QStringList lastCompletionList() const { return m_lastCompletion; }

public slots:
    // Word completion for non-ASCII words (Hindi, CJK, accented Latin); see
    // showUnicodeWordCompletion(). ASCII prefixes go to QScintilla as before.
    void autoCompleteFromDocument() override;
    void autoCompleteFromAll() override;
    void autoCompleteFromAPIs() override;

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void inputMethodEvent(QInputMethodEvent *event) override;
    QVariant inputMethodQuery(Qt::InputMethodQuery query) const override;
    void mouseDoubleClickEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void contextMenuEvent(QContextMenuEvent *event) override;
    bool eventFilter(QObject *obj, QEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

signals:
    void formatJsonFinished(bool ok);

private slots:
    void onCursorMoved(int line, int col);
    void onMarginClicked(int margin, int line, Qt::KeyboardModifiers state);
    // v0.1.91 — manual change-history (a strip in margin 3).
    // The Ubuntu QScintilla 2.14.1 build has Scintilla compiled without
    // SCI_SETCHANGEHISTORY support (the message round-trips as a no-op), so
    // we track per-line modification state ourselves via Scintilla's raw
    // SCN_MODIFIED / SCN_SAVEPOINTREACHED / SCN_SAVEPOINTLEFT signals.
    void onScintillaModified(int position, int modificationType,
                              const char *text, int length, int linesAdded,
                              int line, int foldLevelNow, int foldLevelPrev,
                              int token, int annotationLinesAdded);
    void onSavePointReached();
    void onSavePointLeft();

private:
    void setupEditor();
    void setupMargins();
    void applyLexer(const QString &lang);
    bool setPathAndLanguage(const QString &path, const QString &text);
    void applySyntaxColors(QsciLexer *lexer, const QString &themeName);
    void syncMeasurementUi();
    void updateMeasurementTheme();
    int horizontalPixelOffset() const;
    int verticalPixelOffset() const;

    QString m_filePath;
    QString m_language = "Plain Text";
    QString m_encoding = "UTF-8";
    QString m_lastSaveError;
    QString m_lastSaveErrorLocalized;
    QByteArray completionBytes(long from, long to);
    long completionWordStart(long pos);
    long completionWordEnd(long pos);
    void countCompletionWords(long from, long to, int delta);
    bool buildCompletionWords();
    bool countWordsInBackground();
    void trackCompletionWords(int pos, int type, int length);
    QStringList hindiSuggestions(const QString &prefix);
    static void countOtherDocumentsSoon();
    bool handleClusterKey(QKeyEvent *event);
    bool joinerBridgeAt(long pos) const;
    void fixDoubleClickSelection(int clickPos);
    // Selection fixDoubleClickSelection() chose; re-applied on the button
    // release, where Scintilla may reset a word selection it did not make.
    long m_dblClickSelStart = -1, m_dblClickSelEnd = -1;
    QPoint m_dblClickPoint;
    QString m_eolName = "Unix (LF)";
    QString m_themeName;
    int m_sizeClass = 0;  // see sizeClass()
    int m_heldCompletion = -1;  // completion source applySizeLimitsFor() held back
    // settleChange(): the change in the document whose notification was
    // masked, until it is finished.
    struct PendingChange {
        bool on = false;
        bool insert = false;
        int type = 0;  // its before-change notice's flags
        long pos = 0;
        long len = 0;
        int linesBefore = 0;
    };
    PendingChange m_pendingChange;
    class QTimer *m_settleTimer = nullptr;
    bool m_changesMasked = false;
    bool m_overQuietSize = false;  // over kQuietChangesBytes, as of applySizeLimitsFor()
    int m_bulkDepth = 0;
    long m_fullModMask = 0;  // Scintilla's own mask, everything
    void onChangeNotice(int pos, int type, const char *text, int length);
    static int sizeClassFor(qint64 bytes);
    void applySizeLimitsFor(qint64 bytes);
    // bulkLoad() in steps: beginBulk() empties the document and sets the
    // limits and lexer for `len` bytes, the caller appends, endBulk() puts
    // back what beginBulk() turned off.
    struct BulkState {
        bool prevLoading = false;
        bool prevUndo = true;
        bool readOnly = false;
    };
    BulkState beginBulk(qint64 len, const QString &language);
    void endBulk(const BulkState &st, bool markModified);
    // Scintilla's room to type into, moved to the top (inside a bulk load).
    void roomAtStart();
    void loadLongLineView(const char *utf8, qint64 len, const QString &language,
                          bool markModified);
    void syncLongLineBanner();
    void styleLongLineBanner();  // colours from the editor theme
    QVector<qint64> m_viewCuts;  // positions of the '\n' the view added, ascending
    qint64 m_longestLine = 0;
    bool m_viewMadeReadOnly = false;
    bool m_formattingJson = false;
    QString m_formatJsonError;  // why the last Format JSON left the text as it was
    QWidget *m_longLineBanner = nullptr;
    // Change-history bookkeeping. m_loadingFile gates SCN_MODIFIED so the
    // wholesale setText() during loadFile() doesn't mark every line orange.
    bool m_loadingFile = false;
    // Lines edited since the last save point. Used to flip marker 23 →
    // marker 22 on SCN_SAVEPOINTREACHED.
    QSet<int> m_modifiedLines;
    // Lines that have a green (saved-after-edit) marker. Kept parallel to
    // marker 22 so the status bar can report the saved-line count in O(1)
    // instead of walking the buffer. Cleared on loadFile/setText reload.
    QSet<int> m_savedLines;
    int m_wordCount = -1;
    bool m_wordCountDirty = true;
    // Document words holding a non-ASCII character and how often each
    // occurs, for showUnicodeWordCompletion(); counted once, then kept up to
    // date by trackCompletionWords().
    QMap<QString, int> m_unicodeWords;
    bool m_unicodeWordsBuilt = false;
    long m_wordEditFrom = -1, m_wordEditTo = -1;  // the edit under way
    CompletionStats m_completionStats;
    QStringList m_lastCompletion;
    bool m_suggestEnterIsNewline = false;
    quint64 m_completionShown = 0;  // lists shown so far
    bool m_sessionTextDirty = true;  // starts true: first save must serialize
    // Insert/delete counter, and the edit the last Alt+X left (for its toggle).
    qint64 m_editStamp = 0;
    QElapsedTimer m_lastEdit;  // restarted with each m_editStamp step
    EditJournalHook *m_journal = nullptr;
    JournalBase m_journalBase;
    qint64 m_journalBaseStamp = 0;  // m_editStamp when m_journalBase was set
    bool m_lastChangeUndoRedo = false;
    // Markers 0-20 by line (bookmarks and the like; 21-24 are the change
    // history). convertEols keeps them, and so do its undo and redo: it
    // brackets its replacement with two container undo actions.
    QVector<QPair<long, unsigned>> lineMarkers() const;
    void setLineMarkers(const QVector<QPair<long, unsigned>> &marks);
    void eolUndoStep(int token, int type);
    QVector<QPair<long, unsigned>> m_eolStepMarkers;
    void setJournalBase(const JournalBase &base);
    void notifyJournalReplaced(const char *utf8, qint64 len, bool modified);
    qint64 m_altXStamp = -1;
    long m_altXPos = -1;
    long m_altXSelStart = -1;  // the made character is selected from here
    QString m_altXChar;

public:
    // A change whose notification was masked is counted first.
    int modifiedLineCount() const {
        const_cast<Editor *>(this)->settleChange();
        return m_modifiedLines.size();
    }
    int savedLineCount() const {
        const_cast<Editor *>(this)->settleChange();
        return m_savedLines.size();
    }

private:
    bool m_showDocumentRulers = false;
    bool m_showCrosshair = false;
    class EditorRulerBand *m_horizontalRuler = nullptr;
    class EditorRulerBand *m_verticalRuler = nullptr;
    class EditorCrosshairOverlay *m_crosshairOverlay = nullptr;
    QWidget *m_rulerCorner = nullptr;
};

#endif // EDITOR_H
