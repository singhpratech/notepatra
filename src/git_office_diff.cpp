// SPDX-License-Identifier: GPL-3.0-or-later
#include "git_office_diff.h"

#include "rustbridge.h"

#include <QCoreApplication>
#include <QJsonArray>
#include <QLocale>

namespace GitOfficeDiff {

namespace {

// Spelled like QObject::tr so lupdate finds every string, %n plurals too.
QString tr(const char *s, const char *disambiguation = nullptr, int n = -1) {
    return QCoreApplication::translate("GitOfficeDiff", s, disambiguation, n);
}

QString esc(const QString &s) {
    return s.toHtmlEscaped();
}

QString cellValue(const QJsonValue &v, const QJsonValue &formula, const Colors &c) {
    QString out = v.isNull() || v.isUndefined() ? QString() : esc(v.toString());
    if (formula.isString() && !formula.toString().isEmpty())
        out += QStringLiteral("<br><span style='color:%1; font-size:small;'>=%2</span>")
                   .arg(c.muted, esc(formula.toString()));
    return out;
}

QString sheetHtml(const QJsonObject &sh, const Colors &c) {
    const QString status = sh.value(QLatin1String("status")).toString();
    const int n = sh.value(QLatin1String("change_count")).toInt();
    QString name = esc(sh.value(QLatin1String("name")).toString());
    if (sh.contains(QLatin1String("old_name")))
        name = esc(sh.value(QLatin1String("old_name")).toString()) + QStringLiteral(" &rarr; ") +
               name;
    QString what;
    if (status == QLatin1String("added"))
        what = tr("new sheet");
    else if (status == QLatin1String("removed"))
        what = tr("sheet removed");
    else if (status == QLatin1String("renamed"))
        what = tr("renamed, %n cell(s) changed", nullptr, n);
    else if (n == 0)
        what = tr("no changes");
    else
        what = tr("%n cell(s) changed", nullptr, n);
    QString html = QStringLiteral("<p style='margin:14px 0 4px 0;'><b>%1</b> "
                                  "<span style='color:%2;'>&middot; %3</span></p>")
                       .arg(name, c.muted, esc(what));
    const QJsonArray changes = sh.value(QLatin1String("changes")).toArray();
    if (changes.isEmpty())
        return html;
    // 99%: at 100% Qt rounds a four-column table 1px past odd view widths (a scrollbar).
    html += QStringLiteral("<table width='99%' cellspacing='0' cellpadding='5' "
                           "style='border-collapse:collapse;'>"
                           "<tr style='background:%1;'><th align='left'>%2</th>"
                           "<th align='left'>%3</th><th align='left'>%4</th>"
                           "<th align='left'>%5</th></tr>")
                .arg(c.head, esc(tr("Cell")), esc(tr("Before")), esc(tr("After")),
                     esc(tr("Change")));
    for (const QJsonValue &v : changes) {
        const QJsonObject ch = v.toObject();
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
                                       ch.value(QLatin1String("old_formula")), c);
        const QString newV = cellValue(ch.value(QLatin1String("new")),
                                       ch.value(QLatin1String("new_formula")), c);
        html += QStringLiteral("<tr><td style='border-top:1px solid %1;'><code>%2</code></td>"
                               "<td style='border-top:1px solid %1;'><s style='color:%3;'>%4</s></td>"
                               "<td style='border-top:1px solid %1; background:%5; color:%6;'>"
                               "<b>%7</b></td>"
                               "<td style='border-top:1px solid %1; color:%6;'>%8</td></tr>")
                    .arg(c.border, esc(ch.value(QLatin1String("ref")).toString()), c.muted, oldV,
                         bg, fg, newV, esc(label));
    }
    html += QStringLiteral("</table>");
    return html;
}

QString spreadsheetHtml(const QJsonObject &r, const Colors &c) {
    const int n = r.value(QLatin1String("change_count")).toInt();
    QString html = QStringLiteral("<p style='color:%1;'>%2</p>")
                       .arg(c.muted,
                            esc(n == 0 ? tr("No cell changed.")
                                       : tr("%n cell(s) changed in this version.", nullptr, n)));
    for (const QJsonValue &v : r.value(QLatin1String("sheets")).toArray())
        html += sheetHtml(v.toObject(), c);
    if (r.value(QLatin1String("truncated")).toBool())
        html += QStringLiteral("<p style='color:%1;'>%2</p>")
                    .arg(c.muted,
                         esc(tr("Only the first %n changes are listed.", nullptr,
                                r.value(QLatin1String("max_changes")).toInt())));
    return html;
}

QString entryHtml(const QJsonObject &e, const Colors &c) {
    const QString op = e.value(QLatin1String("op")).toString();
    const QString type = e.value(QLatin1String("type")).toString();
    QString body;
    if (op == QLatin1String("modified") && e.contains(QLatin1String("segments"))) {
        for (const QJsonValue &sv : e.value(QLatin1String("segments")).toArray()) {
            const QJsonObject s = sv.toObject();
            const QString t = esc(s.value(QLatin1String("text")).toString());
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
    } else {
        body = esc(e.value(QLatin1String("text")).toString());
    }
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
    return QStringLiteral("<tr><td width='18' style='color:%1; background:%2;'><b>%3</b></td>"
                          "<td style='background:%2; color:%4;'>%5</td></tr>")
        .arg(fg, bg, mark, op == QLatin1String("equal") ? c.text : fg, body);
}

QString documentHtml(const QJsonObject &r, const Colors &c) {
    const int n = r.value(QLatin1String("change_count")).toInt();
    QString html = QStringLiteral("<p style='color:%1;'>%2</p>")
                       .arg(c.muted, esc(n == 0 ? tr("No paragraph changed.")
                                                : tr("%n paragraph(s) changed.", nullptr, n)));
    html += QStringLiteral("<table width='100%' cellspacing='0' cellpadding='6'>");
    const QJsonArray entries = r.value(QLatin1String("entries")).toArray();
    // Long runs of unchanged paragraphs collapse to one line, keeping one
    // paragraph of context on each side.
    int i = 0;
    while (i < entries.size()) {
        const QJsonObject e = entries.at(i).toObject();
        if (e.value(QLatin1String("op")).toString() != QLatin1String("equal")) {
            html += entryHtml(e, c);
            ++i;
            continue;
        }
        int j = i;
        while (j < entries.size() &&
               entries.at(j).toObject().value(QLatin1String("op")).toString() ==
                   QLatin1String("equal"))
            ++j;
        const int run = j - i;
        if (run <= 3) {
            for (int k = i; k < j; ++k)
                html += entryHtml(entries.at(k).toObject(), c);
        } else {
            const bool atStart = i == 0, atEnd = j == entries.size();
            if (!atStart)
                html += entryHtml(entries.at(i).toObject(), c);
            const int hidden = run - (atStart ? 0 : 1) - (atEnd ? 0 : 1);
            html += QStringLiteral("<tr><td></td><td style='color:%1;'><i>%2</i></td></tr>")
                        .arg(c.muted,
                             esc(tr("... %n unchanged paragraph(s) ...", nullptr, hidden)));
            if (!atEnd)
                html += entryHtml(entries.at(j - 1).toObject(), c);
        }
        i = j;
    }
    html += QStringLiteral("</table>");
    if (r.value(QLatin1String("truncated")).toBool())
        html += QStringLiteral("<p style='color:%1;'>%2</p>")
                    .arg(c.muted, esc(tr("The document is long; only the start is shown.")));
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
    if (code == QLatin1String("empty"))
        what = tr("The file is empty.");
    else if (code == QLatin1String("encrypted"))
        what = tr("The file is protected with a password, so its contents can't be compared.");
    else if (code == QLatin1String("legacy_format"))
        what = tr("This is an old-style .xls or .doc file. Only .xlsx, .ods, .docx and .odt "
                  "can be compared.");
    else if (code == QLatin1String("not_office") || code == QLatin1String("kind_mismatch"))
        what = tr("The file isn't a Word or Excel document after all.");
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
