// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef NOTEPATRA_SAVE_REPORT_H
#define NOTEPATRA_SAVE_REPORT_H

#include <QCoreApplication>
#include <QDir>
#include <QString>

// How a failed save is reported. Editor::saveFile() refuses to write a
// document its encoding cannot hold (Hindi in windows-1252, emoji in
// ISO-8859-1) and leaves the reason in lastSaveError(); any other failure
// (read-only file, full disk) leaves it empty. Every save path in the app
// goes through MainWindow::saveEditorOrReport(), which offers a UTF-8 save
// for a refusal and shows writeFailedText() otherwise; MCP saves answer
// with wireError(), never a dialog.
namespace SaveReport {

// True when the save was refused for the encoding, not a write error.
inline bool isEncodingRefusal(const QString &saveError) { return !saveError.isEmpty(); }

// The message box text for a write error at `path`; `consequence` says what
// happened to the user's action ("Close cancelled.").
inline QString writeFailedText(const QString &path, const QString &consequence) {
    QString text = QCoreApplication::translate("MainWindow", "Could not write to:\n\n%1")
                       .arg(QDir::toNativeSeparators(path));
    if (!consequence.isEmpty()) text += QStringLiteral("\n\n") + consequence;
    return text;
}

// The error an MCP client receives: the encoding refusal in full (it names
// the encoding and the characters), or the plain write failure.
inline QString wireError(const QString &path, const QString &saveError) {
    if (isEncodingRefusal(saveError))
        return QStringLiteral("could not save %1: %2")
            .arg(QDir::toNativeSeparators(path), saveError);
    return QStringLiteral("could not save: %1").arg(QDir::toNativeSeparators(path));
}

}  // namespace SaveReport

#endif
