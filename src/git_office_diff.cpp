// SPDX-License-Identifier: GPL-3.0-or-later
#include "git_office_diff.h"

#include "rustbridge.h"

#include <QCoreApplication>
#include <QJsonArray>
#include <QLocale>
#include <QVector>

#include <algorithm>

namespace GitOfficeDiff {

namespace {

// One long table costs QTextBrowser far more than the same rows split up
// (about 0.6 ms a row at 1000 rows, against 0.3 ms in tables of 100).
constexpr int kRowsPerTable = 100;

// Spelled like QObject::tr so lupdate finds every string, %n plurals too.
QString tr(const char *s, const char *disambiguation = nullptr, int n = -1) {
    return QCoreApplication::translate("GitOfficeDiff", s, disambiguation, n);
}

QString esc(const QString &s) {
    return s.toHtmlEscaped();
}

QString num(qint64 n) {
    return QLocale().toString(n);
}

QString note(const QString &text, const Colors &c) {
    return QStringLiteral("<p style='color:%1;'>%2</p>").arg(c.muted, esc(text));
}

QString moreChars(int n, const Colors &c) {
    return QStringLiteral(" <i style='color:%1;'>%2</i>")
        .arg(c.muted, esc(tr("[%n more character(s) not shown]", nullptr, n)));
}

// The first `max` characters of s (never half a surrogate pair).
int cutPoint(const QString &s, int max) {
    if (max <= 0)
        return 0;
    if (s.size() <= max)
        return s.size();
    return s.at(max - 1).isHighSurrogate() ? max - 1 : max;
}

// Adds the characters shown to `chars`.
QString clipped(const QString &s, const Colors &c, qint64 &chars) {
    const int k = cutPoint(s, kMaxChars);
    chars += k;
    if (k == s.size())
        return esc(s);
    return esc(s.left(k)) + moreChars(s.size() - k, c);
}

// Rows and characters drawn on the page so far.
struct Rows {
    int used = 0;
    qint64 chars = 0;
    bool full() const { return used >= kMaxRows || chars >= kMaxPageChars; }
};

QString cellValue(const QJsonValue &v, const QJsonValue &formula, const Colors &c,
                  qint64 &chars) {
    QString out = v.isString() ? clipped(v.toString(), c, chars) : QString();
    if (formula.isString() && !formula.toString().isEmpty())
        out += QStringLiteral("<br><span style='color:%1; font-size:small;'>=%2</span>")
                   .arg(c.muted, clipped(formula.toString(), c, chars));
    return out;
}

// Sheets whose tab moved: those outside the longest run of sheets that kept
// their order, so dragging one tab marks that sheet and not every one after it.
QVector<bool> movedSheets(const QJsonArray &sheets) {
    QVector<int> oldPos, at;
    for (int i = 0; i < sheets.size(); ++i) {
        const QJsonObject s = sheets.at(i).toObject();
        const QJsonValue o = s.value(QLatin1String("old_index"));
        if (o.isDouble() && s.value(QLatin1String("new_index")).isDouble()) {
            oldPos.append(o.toInt());
            at.append(i);
        }
    }
    // Longest increasing run of old positions (patience sorting).
    QVector<int> tailPos, tailIdx, prev(oldPos.size(), -1);
    for (int k = 0; k < oldPos.size(); ++k) {
        const int l =
            int(std::lower_bound(tailPos.begin(), tailPos.end(), oldPos[k]) - tailPos.begin());
        if (l > 0)
            prev[k] = tailIdx[l - 1];
        if (l == tailPos.size()) {
            tailPos.append(oldPos[k]);
            tailIdx.append(k);
        } else {
            tailPos[l] = oldPos[k];
            tailIdx[l] = k;
        }
    }
    QVector<bool> kept(oldPos.size(), false);
    for (int k = tailIdx.isEmpty() ? -1 : tailIdx.last(); k >= 0; k = prev[k])
        kept[k] = true;
    QVector<bool> moved(sheets.size(), false);
    for (int k = 0; k < oldPos.size(); ++k)
        if (!kept[k])
            moved[at[k]] = true;
    return moved;
}

QString tableStart(const Colors &c, bool header) {
    // 99%: at 100% Qt rounds a four-column table 1px past odd view widths (a
    // scrollbar).
    QString html = QStringLiteral("<table width='99%' cellspacing='0' cellpadding='5' "
                                  "style='border-collapse:collapse;'>");
    if (header)
        html += QStringLiteral("<tr style='background:%1;'><th align='left' width='12%'>%2</th>"
                               "<th align='left' width='38%'>%3</th>"
                               "<th align='left' width='38%'>%4</th>"
                               "<th align='left' width='12%'>%5</th></tr>")
                    .arg(c.head, esc(tr("Cell")), esc(tr("Before")), esc(tr("After")),
                         esc(tr("Change")));
    return html;
}

QString changeRow(const QJsonObject &ch, const Colors &c, bool widths, qint64 &chars) {
    const QString type = ch.value(QLatin1String("type")).toString();
    QString bg = c.modBg, fg = c.modFg, label = tr("edited");
    if (type == QLatin1String("added")) {
        bg = c.addBg;
        fg = c.addFg;
        label = tr("added");
    } else if (type == QLatin1String("removed")) {
        bg = c.delBg;
        fg = c.delFg;
        label = tr("removed");
    }
    const QString oldV = cellValue(ch.value(QLatin1String("old")),
                                   ch.value(QLatin1String("old_formula")), c, chars);
    const QString newV = cellValue(ch.value(QLatin1String("new")),
                                   ch.value(QLatin1String("new_formula")), c, chars);
    // Fixed column shares on the first row of each split table keep them lined up.
    const QString td = QStringLiteral("<td%1 style='border-top:1px solid %2;")
                           .arg(widths ? QStringLiteral(" width='12%'") : QString(), c.border);
    const QString tdWide = QStringLiteral("<td%1 style='border-top:1px solid %2;")
                               .arg(widths ? QStringLiteral(" width='38%'") : QString(), c.border);
    // Built by concatenation: a second arg() pass would read %N in cell text.
    return QStringLiteral("<tr>") + td + QStringLiteral("'><code>") +
           esc(ch.value(QLatin1String("ref")).toString()) + QStringLiteral("</code></td>") +
           tdWide + QStringLiteral("'><s style='color:") + c.muted + QStringLiteral(";'>") + oldV +
           QStringLiteral("</s></td>") + tdWide + QStringLiteral(" background:") + bg +
           QStringLiteral("; color:") + fg + QStringLiteral(";'><b>") + newV +
           QStringLiteral("</b></td>") + td + QStringLiteral(" color:") + fg +
           QStringLiteral(";'>") + esc(label) + QStringLiteral("</td></tr>");
}

QString sheetHtml(const QJsonObject &sh, bool moved, const Colors &c, Rows &rows, int &shown) {
    const QString status = sh.value(QLatin1String("status")).toString();
    const int n = sh.value(QLatin1String("change_count")).toInt();
    QString name = esc(sh.value(QLatin1String("name")).toString());
    if (sh.contains(QLatin1String("old_name")))
        name = esc(sh.value(QLatin1String("old_name")).toString()) + QStringLiteral(" &rarr; ") +
               name;
    QString what;
    if (status == QLatin1String("added")) {
        what = tr("new sheet");
    } else if (status == QLatin1String("removed")) {
        what = tr("sheet removed");
    } else {
        what = n == 0 ? tr("no cell changed") : tr("%n cell(s) changed", nullptr, n);
        if (moved)
            what = tr("tab moved, %1").arg(what);
        if (status == QLatin1String("renamed"))
            what = tr("renamed, %1").arg(what);
    }
    QString html = QStringLiteral("<p style='margin:14px 0 4px 0;'><b>%1</b> "
                                  "<span style='color:%2;'>&middot; %3</span></p>")
                       .arg(name, c.muted, esc(what));
    ++rows.used;
    const QJsonArray changes = sh.value(QLatin1String("changes")).toArray();
    int drawn = 0;
    for (const QJsonValue &v : changes) {
        if (rows.full())
            break;
        if (drawn % kRowsPerTable == 0) {
            if (drawn > 0)
                html += QStringLiteral("</table>");
            html += tableStart(c, drawn == 0);
        }
        html += changeRow(v.toObject(), c, drawn % kRowsPerTable == 0 && drawn > 0, rows.chars);
        ++drawn;
        ++rows.used;
    }
    if (drawn > 0)
        html += QStringLiteral("</table>");
    shown += drawn;
    if (n > drawn)
        html += note(tr("%n more changed cell(s) in this sheet are not shown.", nullptr, n - drawn), c);
    return html;
}

QString spreadsheetHtml(const QJsonObject &r, const Colors &c) {
    const int n = r.value(QLatin1String("change_count")).toInt();
    const QJsonArray sheets = r.value(QLatin1String("sheets")).toArray();
    const QVector<bool> moved = movedSheets(sheets);
    QString html = note(n > 0                  ? tr("%n cell(s) changed in this version.", nullptr, n)
                        : moved.contains(true) ? tr("No cell changed; the sheet tabs were reordered.")
                                               : tr("No cell changed."),
                        c);
    html += note(tr("Compares cell values and formulas. Formatting, comments, charts, merged "
                    "cells and whether a sheet is hidden are not compared; dates show as the "
                    "number stored in the file."),
                 c);
    Rows rows;
    int shown = 0, sheetsLeft = 0;
    for (int i = 0; i < sheets.size(); ++i) {
        if (rows.full()) {
            ++sheetsLeft;
            continue;
        }
        html += sheetHtml(sheets.at(i).toObject(), moved.at(i), c, rows, shown);
    }
    if (sheetsLeft > 0)
        html += note(tr("%n more sheet(s) are not shown.", nullptr, sheetsLeft), c);
    if (shown < n)
        html += note(tr("Showing %1 of %2 changed cells.").arg(num(shown), num(n)), c);
    return html;
}

QString typeName(const QString &type, int level) {
    if (type == QLatin1String("h"))
        return tr("heading %1").arg(level);
    if (type == QLatin1String("li"))
        return tr("list item");
    if (type == QLatin1String("row"))
        return tr("table row");
    return tr("body text");
}

QString segmentsHtml(const QJsonArray &segments, const Colors &c, qint64 &chars) {
    QString body;
    int room = kMaxChars, left = 0;
    for (const QJsonValue &sv : segments) {
        const QJsonObject s = sv.toObject();
        const QString text = s.value(QLatin1String("text")).toString();
        const int k = cutPoint(text, room);
        left += text.size() - k;
        room -= k;
        if (k == 0)
            continue;
        const QString t = esc(text.left(k));
        const QString sop = s.value(QLatin1String("op")).toString();
        if (sop == QLatin1String("removed"))
            body += QStringLiteral("<s style='background:%1; color:%2;'>%3</s>")
                        .arg(c.delBg, c.delFg, t);
        else if (sop == QLatin1String("added"))
            body += QStringLiteral("<span style='background:%1; color:%2;'>%3</span>")
                        .arg(c.addBg, c.addFg, t);
        else
            body += t;
    }
    chars += kMaxChars - room;
    if (left > 0)
        body += moreChars(left, c);
    return body;
}

QString block(const QString &mark, const QString &markFg, const QString &bg, const QString &fg,
              const QString &body) {
    return QStringLiteral("<p style='margin:0 0 6px 0; background-color:%1; color:%2;'>"
                          "<code style='color:%3;'><b>%4</b></code>&nbsp;&nbsp;%5</p>")
        .arg(bg, fg, markFg, mark, body);
}

QString entryHtml(const QJsonObject &e, const Colors &c, qint64 &chars) {
    const QString op = e.value(QLatin1String("op")).toString();
    const QString type = e.value(QLatin1String("type")).toString();
    QString body;
    if (op == QLatin1String("modified") && e.contains(QLatin1String("segments")))
        body = segmentsHtml(e.value(QLatin1String("segments")).toArray(), c, chars);
    else
        body = clipped(e.value(QLatin1String("text")).toString(), c, chars);
    QString mark = QStringLiteral("&nbsp;"), bg = QStringLiteral("transparent"), fg = c.text;
    if (op == QLatin1String("added")) {
        mark = QStringLiteral("+");
        bg = c.addBg;
        fg = c.addFg;
    } else if (op == QLatin1String("removed")) {
        mark = QStringLiteral("&minus;");
        bg = c.delBg;
        fg = c.delFg;
        body = QStringLiteral("<s>") + body + QStringLiteral("</s>");
    } else if (op == QLatin1String("modified")) {
        mark = QStringLiteral("~");
        fg = c.modFg;
    }
    if (type == QLatin1String("h"))
        body = QStringLiteral("<b style='font-size:large;'>") + body + QStringLiteral("</b>");
    else if (type == QLatin1String("li"))
        body = QStringLiteral("&bull; ") + body;
    else if (type == QLatin1String("row"))
        body = QStringLiteral("<code>") + body + QStringLiteral("</code>");
    // A heading that became body text (or a level change) has the same words:
    // say what it was, or the "~" row would show no change at all.
    if (op == QLatin1String("modified") && e.contains(QLatin1String("old_type")))
        body += QStringLiteral(" <span style='color:%1; font-size:small;'>%2</span>")
                    .arg(c.muted,
                         esc(tr("(was %1)")
                                 .arg(typeName(e.value(QLatin1String("old_type")).toString(),
                                               e.value(QLatin1String("old_level")).toInt(1)))));
    return block(mark, fg, bg, op == QLatin1String("equal") ? c.text : fg, body);
}

QString documentHtml(const QJsonObject &r, const Colors &c) {
    const int n = r.value(QLatin1String("change_count")).toInt();
    QString html = note(n == 0 ? tr("No paragraph changed.") : tr("%n paragraph(s) changed.", nullptr, n), c);
    html += note(tr("Compares the body text: paragraphs, headings, lists, tables and text boxes. "
                    "Headers, footers, footnotes, endnotes, comments and formatting are not "
                    "compared."),
                 c);
    const QJsonArray entries = r.value(QLatin1String("entries")).toArray();
    auto isEqual = [&entries](int k) {
        return entries.at(k).toObject().value(QLatin1String("op")).toString() ==
               QLatin1String("equal");
    };
    Rows rows;
    int shown = 0;
    auto draw = [&](int k) {
        if (rows.full())
            return false;
        html += entryHtml(entries.at(k).toObject(), c, rows.chars);
        ++rows.used;
        if (!isEqual(k))
            ++shown;
        return true;
    };
    // Long runs of unchanged paragraphs collapse to one line, keeping one
    // paragraph of context on each side.
    int i = 0;
    while (i < entries.size()) {
        if (!isEqual(i)) {
            if (!draw(i))
                break;
            ++i;
            continue;
        }
        int j = i;
        while (j < entries.size() && isEqual(j))
            ++j;
        const int run = j - i;
        bool ok = true;
        if (run <= 3) {
            for (int k = i; k < j && ok; ++k)
                ok = draw(k);
        } else {
            const bool atStart = i == 0, atEnd = j == entries.size();
            if (!atStart)
                ok = draw(i);
            if (ok && !rows.full()) {
                const int hidden = run - (atStart ? 0 : 1) - (atEnd ? 0 : 1);
                html += block(QStringLiteral("&nbsp;"), c.muted, QStringLiteral("transparent"),
                              c.muted,
                              QStringLiteral("<i>%1</i>")
                                  .arg(esc(tr("... %n unchanged paragraph(s) ...", nullptr, hidden))));
                ++rows.used;
            } else {
                ok = false;
            }
            if (ok && !atEnd)
                ok = draw(j - 1);
        }
        if (!ok)
            break;
        i = j;
    }
    if (shown < n)
        html += note(tr("Showing %1 of %2 changed paragraphs.").arg(num(shown), num(n)), c);
    return html;
}

} // namespace

bool isOfficePath(const QString &path) {
    return RustCore::officeKindForPath(path);
}

QString errorMessage(const QJsonObject &r) {
    const QString code = r.value(QLatin1String("code")).toString();
    const QString err = r.value(QLatin1String("error")).toString();
    const bool oldSide = err.startsWith(QLatin1String("old version"));
    const bool newSide = err.startsWith(QLatin1String("new version"));
    QString what;
    if (code == QLatin1String("kind_mismatch"))
        return tr("One version is a spreadsheet and the other a text document, so they can't "
                  "be compared.");
    if (code == QLatin1String("empty"))
        what = tr("The file is empty.");
    else if (code == QLatin1String("encrypted"))
        what = tr("The file is protected with a password, so its contents can't be compared.");
    else if (code == QLatin1String("legacy_format"))
        what = tr("This is an old-style .xls or .doc file. Only .xlsx, .ods, .docx and .odt "
                  "can be compared.");
    else if (code == QLatin1String("not_office"))
        what = tr("The file isn't a Word, Excel or OpenDocument file.");
    else if (code == QLatin1String("unsupported"))
        what = tr("This kind of Office file can't be compared yet.");
    else if (code == QLatin1String("too_large"))
        what = tr("The file is too large to compare here.");
    else if (code == QLatin1String("malformed"))
        what = tr("The file is damaged or not a valid Office file.");
    else
        what = tr("The file couldn't be compared.");
    if (oldSide)
        return tr("Old version: %1").arg(what);
    if (newSide)
        return tr("New version: %1").arg(what);
    return what;
}

QString toHtml(const QJsonObject &r, const Colors &c) {
    if (!r.value(QLatin1String("ok")).toBool())
        return QString();
    const QString kind = r.value(QLatin1String("kind")).toString();
    const QString inner = kind == QLatin1String("spreadsheet") ? spreadsheetHtml(r, c)
                                                                : documentHtml(r, c);
    return QStringLiteral("<div style='color:%1;'>%2</div>").arg(c.text, inner);
}

QString binarySummary(qint64 oldSize, qint64 newSize) {
    const QLocale loc;
    if (oldSize < 0)
        return tr("New binary file, %1 bytes.").arg(loc.toString(newSize));
    if (newSize < 0)
        return tr("Binary file deleted (it had %1 bytes).").arg(loc.toString(oldSize));
    return tr("Binary file changed: %1 bytes before, %2 bytes now.")
        .arg(loc.toString(oldSize), loc.toString(newSize));
}

} // namespace GitOfficeDiff
