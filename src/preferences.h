// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef PREFERENCES_H
#define PREFERENCES_H

#include <QDialog>

class PreferencesDialog : public QDialog {
    Q_OBJECT
public:
    explicit PreferencesDialog(QWidget *parent = nullptr);
    // The question asked before saving a Base URL outside the vendor list
    // (AiBaseUrlVerdict::ConfirmNonVendor); for plain http:// it says the key
    // and prompts would travel unencrypted.
    static QString nonVendorBaseUrlQuestion(const QString &baseUrl);

signals:
    // v0.1.42 — emitted when the user clicks OK or Apply. MainWindow
    // listens and re-applies Config to every open editor + propagates
    // to chrome (toolbar visibility, tab bar settings, etc.).
    void settingsApplied();
    // Emitted on OK or Apply, just before settingsApplied(), with the
    // interface language to put in effect now (the one in effect when
    // nothing changed). MainWindow switches the whole UI live.
    void uiLanguageChosen(const QString &code);

protected:
    bool event(QEvent *e) override;

private:
    // Raises the minimum height so no page is squeezed below what its
    // controls and wrapped notes need.
    void keepPagesWhole();
};

#endif
