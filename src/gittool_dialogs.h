// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef NOTEPATRA_GITTOOL_DIALOGS_H
#define NOTEPATRA_GITTOOL_DIALOGS_H

// The Git tool's palette, stylesheet and dialogs. Every dialog is opened
// with open() (window-modal, no nested event loop) and reports through
// signals; none of them is a QMessageBox.

#include "git_activity.h"
#include "git_engine.h"
#include "git_ssh.h"

#include <QDialog>
#include <QStyledItemDelegate>
#include <QLayout>
#include <QSet>
#include <QPalette>
#include <QUrl>

class QAbstractButton;
class QButtonGroup;
class QCheckBox;
class QComboBox;
class QLabel;
class QLineEdit;
class QListWidget;
class QPlainTextEdit;
class QProgressBar;
class QPushButton;
class QRadioButton;
class QToolButton;
class QTreeWidget;
class QTreeWidgetItem;

struct GitUiPalette {
    bool dark = true;
    QString bg, panel, card, border, text, muted, input;
    QString btnBg, btnHover, btnBorder;
    QString primary, primaryFg, primaryHover, danger, dangerFg;
    QString primaryText;  // primary as text: AA on every background here
    QString success, error, warning;
    QString selection, selectionFg, hover, infoBg, conflictBg;
    QString addBg, addFg, delBg, delFg, modBg, modFg, head;
};

GitUiPalette gitUiPalette();
QString gitUiStyleSheet(const GitUiPalette &p);
QPalette gitUiQPalette(const GitUiPalette &p, const QPalette &base);
// Applies the stylesheet + palette to a dialog or panel.
void gitUiStyle(QWidget *w);

// No text may be cut off, in any language, at any window size. These keep
// rows and dialogs fitting their texts.

// Lays its items out left to right and wraps to the next line when the next
// one does not fit. Items that expand horizontally share a line's spare
// room; the others keep their size hint.
class GitFlowLayout : public QLayout {
  public:
    explicit GitFlowLayout(QWidget *parent = nullptr, int hSpacing = 6, int vSpacing = 6);
    ~GitFlowLayout() override;
    void addItem(QLayoutItem *item) override;
    int count() const override;
    QLayoutItem *itemAt(int index) const override;
    QLayoutItem *takeAt(int index) override;
    Qt::Orientations expandingDirections() const override;
    bool hasHeightForWidth() const override;
    int heightForWidth(int width) const override;
    QSize minimumSize() const override;
    QSize sizeHint() const override;
    void setGeometry(const QRect &rect) override;

  private:
    int arrange(const QRect &rect, bool apply) const;
    QList<QLayoutItem *> m_items;
    int m_h, m_v;
};

// A one-line row (a QHBoxLayout on `row`) that keeps its texts whole when it
// is narrow: first the `fold` buttons move, last first, into the `more`
// button's menu, then the `optional` widgets hide (each says nothing that
// is not also in a tooltip nearby). The row owns their visibility: callers must not
// show or hide them.
// A path shortened to `width` pixels the way people tell files apart: the
// folders go first, from the left ("…/reports/q3.txt", then "…/q3.txt");
// only a name that does not fit alone loses its middle, keeping the
// extension ("quarterly-…final.txt").
QString gitElidePath(const QString &path, const QFontMetrics &fm, int width);
// The same for a sentence that ends in a path ("Discard changes to
// docs/a/b.txt"): the path's folders go first, then the words before it.
QString gitElidePathInText(const QString &text, const QFontMetrics &fm, int width);

// Draws one column's text through gitElidePath (or gitElidePathInText);
// the other columns as usual.
class GitPathDelegate : public QStyledItemDelegate {
  public:
    GitPathDelegate(int column, bool inText, QObject *parent = nullptr);
    void paint(QPainter *p, const QStyleOptionViewItem &option,
               const QModelIndex &index) const override;

  private:
    int m_column;
    bool m_inText;
};

class GitOverflowRow : public QObject {
  public:
    GitOverflowRow(QWidget *row, QList<QWidget *> optional, QList<QAbstractButton *> fold,
                   QToolButton *more);
    void refit();
    // The buttons now in the More menu.
    QList<QAbstractButton *> folded() const;

  protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

  private:
    QWidget *m_row;
    QList<QWidget *> m_optional;
    QList<QAbstractButton *> m_fold;
    QToolButton *m_more;
    QSet<QWidget *> m_hidden;
    bool m_busy = false;
};

// Keeps a dialog as tall as its contents at its width: wrapped text gets
// the lines it needs, and a part that hides gives its room back.
void gitKeepFitted(QDialog *d);

// Yes / No, optionally red for something that can lose work.
class GitConfirmDialog : public QDialog {
    Q_OBJECT
  public:
    GitConfirmDialog(QWidget *parent, const QString &title, const QString &text,
                     const QString &okLabel, bool dangerous);
    // A dangerous action goes ahead only after this word is typed (empty:
    // nothing to type). Compared without case or outer spaces.
    QString requiredWord() const {
        return m_word;
    }
    void typeWord(); // types it (tests)

  private:
    QString m_word;
    QLineEdit *m_type = nullptr;
};

// "Trust this server?": a server this computer hasn't connected to. Shows
// the fingerprints read from it; Cancel is the default.
class GitTrustHostDialog : public QDialog {
    Q_OBJECT
  public:
    GitTrustHostDialog(QWidget *parent, const GitSsh::HostScan &scan);
    bool canTrust() const {
        return m_canTrust;
    }

  private:
    bool m_canTrust = false;
};

// One line of text (rename a branch, change a URL).
class GitTextDialog : public QDialog {
    Q_OBJECT
  public:
    GitTextDialog(QWidget *parent, const QString &title, const QString &label,
                  const QString &initial);
    QString value() const;

  private:
    QLineEdit *m_edit = nullptr;
};

// Which SSH private key to sign in with: "let ssh choose", the keys in
// ~/.ssh (any file name), or any key file picked with Browse.
class GitSshKeyPicker : public QWidget {
    Q_OBJECT
  public:
    explicit GitSshKeyPicker(QWidget *parent = nullptr);
    QString keyPath() const; // "" = ssh chooses
    void setKeyPath(const QString &path);
    // The public half to paste into the host: the chosen key's, or the one
    // ssh tries first. "" when there is none.
    QString publicLine() const;

  signals:
    void changed();

  private:
    void refill(const QString &select);
    void updateDetails();
    void browse();
    QComboBox *m_combo = nullptr;
    QLabel *m_details = nullptr;
    QPushButton *m_fixBtn = nullptr;
    QString m_error;
};

// ssh asks for a key's passphrase (GitAskpass). Checked against the key
// file before ssh gets it, so a typo is caught here.
class GitPassphraseDialog : public QDialog {
    Q_OBJECT
  public:
    GitPassphraseDialog(QWidget *parent, std::shared_ptr<GitAskpassPrompt> prompt);
    ~GitPassphraseDialog() override;
    // Makes this dialog GitAskpass's provider, over the active window.
    static void install();

  private:
    void unlock();
    std::shared_ptr<GitAskpassPrompt> m_prompt;
    QLineEdit *m_pass = nullptr;
    QCheckBox *m_remember = nullptr;
    QLabel *m_error = nullptr;
    bool m_checkable = false; // OpenSSH format: the passphrase can be checked here
};

// git asks for an HTTPS username + personal access token / password (GIT_ASKPASS).
class GitHttpAuthDialog : public QDialog {
    Q_OBJECT
  public:
    GitHttpAuthDialog(QWidget *parent, std::shared_ptr<GitHttpAuthPrompt> prompt);
    ~GitHttpAuthDialog() override;
    // Makes this dialog GitAskpass's HTTP provider, over the active window.
    static void install();

  private:
    void signIn();
    std::shared_ptr<GitHttpAuthPrompt> m_prompt;
    QLineEdit *m_user = nullptr;
    QLineEdit *m_token = nullptr;
    QCheckBox *m_rememberSession = nullptr;
    QCheckBox *m_saveKeychain = nullptr;
    QLabel *m_error = nullptr;
};

// The SSH key this repository signs in with (a remote's menu).
class GitSshKeyDialog : public QDialog {
    Q_OBJECT
  public:
    GitSshKeyDialog(QWidget *parent, const QString &current);
    QString keyPath() const;

  private:
    GitSshKeyPicker *m_picker = nullptr;
};

// Connect a remote, or Clone a repository.
class GitConnectDialog : public QDialog {
    Q_OBJECT
  public:
    enum Mode { Remote, Clone };
    GitConnectDialog(QWidget *parent, Mode mode, const QString &suggestedName,
                     const QString &initialUrl, const QString &cloneParent);
    ~GitConnectDialog() override;
    Mode mode() const {
        return m_mode;
    }
    QString remoteName() const;
    QString url() const;          // as typed
    QString effectiveUrl() const; // HTTPS with the username, if given (never a token)
    bool isHttps() const;
    bool rememberMe() const;
    QString httpUser() const;
    QByteArray accessToken() const;
    GitHttpAuth httpAuth() const;
    void setHttpUser(const QString &user);
    void setAccessToken(const QString &token);
    QString cloneTarget() const;
    // The SSH key chosen ("" = ssh chooses); for SSH addresses only.
    QString sshKey() const;
    void setSshKey(const QString &path);
    // Shows the result of a connection test or an action.
    void showResult(const QString &text, const QString &kind);
    void setBusy(bool busy, const QString &text = QString());
    void setProgress(const QString &text, int percent);

  signals:
    void testRequested(const QString &url);
    void submitted();
    void keyGenRequested();
    void openUrlRequested(const QUrl &url);
    void cancelRequested();

  private:
    void updateDetection();
    void setHttps(bool https);
    Mode m_mode;
    QLineEdit *m_name = nullptr;
    QLineEdit *m_url = nullptr;
    QLabel *m_detected = nullptr;
    QPushButton *m_sshBtn = nullptr;
    QPushButton *m_httpsBtn = nullptr;
    QWidget *m_sshBox = nullptr;
    QWidget *m_httpsBox = nullptr;
    GitSshKeyPicker *m_keyPicker = nullptr;
    QPushButton *m_keyPageBtn = nullptr;
    QPushButton *m_copyKeyBtn = nullptr;
    QLineEdit *m_user = nullptr;
    QLineEdit *m_token = nullptr;
    QPushButton *m_tokenPageBtn = nullptr;
    QCheckBox *m_remember = nullptr;
    QLineEdit *m_target = nullptr;
    QLabel *m_result = nullptr;
    QProgressBar *m_progress = nullptr;
    QPushButton *m_testBtn = nullptr;
    QPushButton *m_okBtn = nullptr;
    QPushButton *m_cancelBtn = nullptr;
    bool m_https = true;
    bool m_busy = false;
    bool m_targetEdited = false;
};

// Merge a branch into the current one.
class GitMergeDialog : public QDialog {
    Q_OBJECT
  public:
    GitMergeDialog(QWidget *parent, const QString &current, const QStringList &branches);
    QListWidget *list() const {
        return m_list;
    }
    // What the chosen branch brings in: its commits that yours lacks
    // (newest first, at most a screenful; `more` when there are others).
    void setPreview(const QString &branch, const QStringList &subjects, bool more,
                    const QString &error = QString());
    QString previewText() const;
  signals:
    void mergeRequested(const QString &ref);
    void branchChosen(const QString &ref); // asks for its preview

  private:
    QListWidget *m_list = nullptr;
    QLabel *m_preview = nullptr;
    QString m_current;
};

// Rewrite history: reword, squash, drop, reorder, split, with a preview.
class GitRewriteDialog : public QDialog {
    Q_OBJECT
  public:
    // commits: newest first, from HEAD down to the oldest one to change.
    GitRewriteDialog(QWidget *parent, const QVector<GitCommitInfo> &commits,
                     const QHash<QString, GitRewriteStep::Op> &preset);
    // The steps in the engine's order (oldest first, new order).
    QVector<GitRewriteStep> steps() const;
    // The new history, newest first, as shown in the preview.
    QStringList previewLines() const;
    void setOp(int row, GitRewriteStep::Op op);
    void setMessage(int row, const QString &message);
    void moveRow(int row, int delta);
    // The commits are on a server: warn and offer Revert or an explicit force.
    void showPushedWarning(const QString &message);
    void showError(const QString &message);
    void setBusy(bool busy);

  signals:
    void rewriteRequested(const QVector<GitRewriteStep> &steps, bool allowPushed);
    void revertRequested(const QStringList &oidsNewestFirst);

  private:
    struct Row {
        GitCommitInfo commit;
        GitRewriteStep::Op op = GitRewriteStep::Pick;
        QString message; // edited message (reword / squash group)
    };
    void rebuildList();
    void rebuildPreview();
    void loadMessageEditor();
    QVector<Row> m_rows; // newest first
    QTreeWidget *m_list = nullptr;
    QPlainTextEdit *m_message = nullptr;
    QLabel *m_messageLabel = nullptr;
    QListWidget *m_preview = nullptr;
    QLabel *m_warning = nullptr;
    QCheckBox *m_force = nullptr;
    QPushButton *m_revert = nullptr;
    QPushButton *m_run = nullptr;
    bool m_loadingEditor = false;
};

// Reset the branch to a commit: soft / mixed / hard.
class GitResetDialog : public QDialog {
    Q_OBJECT
  public:
    GitResetDialog(QWidget *parent, const QString &shortOid, const QString &branch);
    QString mode() const;
    void setMode(const QString &mode);
  signals:
    void resetRequested(const QString &mode);

  private:
    QRadioButton *m_soft = nullptr;
    QRadioButton *m_mixed = nullptr;
    QRadioButton *m_hard = nullptr;
    QLabel *m_warn = nullptr;
};

// Name a commit with a tag.
class GitTagDialog : public QDialog {
    Q_OBJECT
  public:
    GitTagDialog(QWidget *parent, const QString &shortOid);
  signals:
    void tagRequested(const QString &name, const QString &message);

  private:
    QLineEdit *m_name = nullptr;
    QLineEdit *m_message = nullptr;
};

// Undo an entry that has a choice (a push): safe Revert, or move the
// server back (red, needs an explicit "I understand").
class GitUndoDialog : public QDialog {
    Q_OBJECT
  public:
    GitUndoDialog(QWidget *parent, const GitActivityEntry &entry);
    void choose(const QString &optionId);
    void setUnderstood(bool on);
    // Undo goes ahead only after this word is typed.
    QString requiredWord() const {
        return m_word;
    }
    void typeWord(); // types it (tests)
  signals:
    void undoRequested(const QString &optionId, bool confirm);

  private:
    void sync();
    QString m_word;
    QLineEdit *m_type = nullptr;
    QVector<GitUndoOption> m_options;
    QButtonGroup *m_group = nullptr;
    QCheckBox *m_understood = nullptr;
    QLabel *m_warn = nullptr;
    QPushButton *m_ok = nullptr;
};

#endif
