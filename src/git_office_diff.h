// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef NOTEPATRA_GIT_OFFICE_DIFF_H
#define NOTEPATRA_GIT_OFFICE_DIFF_H

// Renders RustCore::officeDiff() results (Word / Excel / OpenDocument) as
// HTML for the Git tool's compare page: a per-sheet cell table, or the
// document's paragraphs with word-level changes. Pure functions.

#include <QJsonObject>
#include <QString>

namespace GitOfficeDiff {

// QTextBrowser lays the whole page out on the GUI thread, so a page draws
// at most kMaxRows rows (cells, paragraphs, sheet headings), at most
// kMaxChars characters of one cell or paragraph, and stops adding rows once
// it shows kMaxPageChars characters; the rest is counted, not drawn.
constexpr int kMaxRows = 1000;
constexpr int kMaxChars = 2000;
constexpr int kMaxPageChars = 150000;

struct Colors {
    QString text, muted, border, card, head;
    QString addBg, addFg, delBg, delFg, modBg, modFg;
};

// True for .xlsx/.xlsm/.ods/.docx/.docm/.odt.
bool isOfficePath(const QString &path);
// A plain-words message for an {ok:false, code} result.
QString errorMessage(const QJsonObject &result);
// The whole compare as HTML ("" when result is an error). Thread-safe:
// the Git tool builds it on a worker thread.
QString toHtml(const QJsonObject &result, const Colors &c);
// "Binary file changed: 1,234 bytes -> 2,345 bytes."
QString binarySummary(qint64 oldSize, qint64 newSize);

} // namespace GitOfficeDiff

#endif
