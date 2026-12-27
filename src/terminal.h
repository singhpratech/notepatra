// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef TERMINAL_H
#define TERMINAL_H

#include <QWidget>
#include <QProcess>
#include <QTextEdit>
#include <QLineEdit>
#include <QLabel>
#include "terminal_stream.h"

class QHBoxLayout;
class QPushButton;

class TerminalWidget : public QWidget {
    Q_OBJECT
public:
    explicit TerminalWidget(QWidget *parent = nullptr);
    ~TerminalWidget();
    void setWorkingDirectory(const QString &dir);
    void runCommand(const QString &cmd);
    // The command line: the On-Screen Keyboard types here (Enter runs it).
    QLineEdit *inputField() const { return m_input; }
    QString workingDirectory() const { return m_cwd; }
    // The "Terminal - bash" strip on top; a host with its own heading
    // (the Git tool) hides it to save the room.
    void setHeaderVisible(bool on) { m_header->setVisible(on); }
    QString headerText() const { return m_header->text().trimmed(); }

signals:
    // A command the user ran has ended (the Git tool follows git commands).
    // output is the decoded text, ANSI codes included, last 8000 characters.
    void commandFinished(const QString &command, int exitCode, const QString &output);

public slots:
    // Re-apply theme-aware chrome (header strip, prompt pill, input bar,
    // copy button) when MainWindow emits themeChanged(). The QTextEdit
    // output view itself is intentionally frozen to the dark-calibrated
    // ANSI colour palette regardless of theme — see constructor comment.
    void onThemeChanged();

private slots:
    void onReadyRead();
    void onCommandEntered();

protected:
    void resizeEvent(QResizeEvent *e) override;
    void showEvent(QShowEvent *e) override;
    void hideEvent(QHideEvent *e) override;
    void changeEvent(QEvent *e) override;

private:
    void applyPalette();
    void relayoutInput();
    QString inputHint() const;
    QHBoxLayout *m_inputRow = nullptr;
    QString m_promptFull; // the prompt before it is shortened to fit
    QHBoxLayout *m_buttonRow = nullptr;
    QTextEdit *m_output;
    QLineEdit *m_input;
    QLabel *m_header = nullptr;
    QLabel *m_promptLabel = nullptr;
    QPushButton *m_copyBtn = nullptr;
    QPushButton *m_stopBtn = nullptr;
    QProcess *m_process;
    // One decoder per command: keeps a UTF-8 character or an ANSI escape
    // split across two reads together (see terminal_stream.h).
    TerminalStreamDecoder m_stream;
    QString m_cwd;
    QString m_prompt;
    // Interactive (line-based) CLI running via a PTY wrapper — input box
    // feeds stdin instead of starting a new shell -c invocation on Enter.
    bool m_interactive = false;
    QString m_interactiveCmdName;
    QString m_runningCmd;
    QString m_cmdOutput;
    void noteOutput(const QString &text);
    void updatePrompt();
};

#endif
