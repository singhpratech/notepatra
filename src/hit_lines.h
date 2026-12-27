// SPDX-License-Identifier: GPL-3.0-or-later
//
// The line of every search hit, for the result lists (Find All in Current,
// Find All in All Opened).
//
// Lines end at '\n' only, as the results panel has always counted them: a
// CRLF line keeps its '\r' in its text (the panel trims it). Hits come from
// the search as UTF-8 byte ranges in ascending order, so one forward pass
// over the bytes finds the line of every hit: the cost is the document plus
// the hits. Walking the lines again from the top for every hit cost hits x
// lines, and a 20 MB file with some 29,000 hits ran for minutes.

#ifndef NOTEPATRA_HIT_LINES_H
#define NOTEPATRA_HIT_LINES_H

#include <QString>
#include <QVector>
#include <cstring>

namespace HitLines {

struct Line {
    int number = 0; // 1-based
    QString text;   // the line without its '\n'
};

// Where the line that starts at `from` ends: its '\n', or `len`.
inline qint64 lineEnd(const char *data, qint64 len, qint64 from) {
    if (from >= len)
        return len;
    const void *nl = std::memchr(data + from, '\n', size_t(len - from));
    return nl ? qint64(static_cast<const char *>(nl) - data) : len;
}

// One Line per span, in order. A hit on a line's '\n' belongs to that line.
// Spans normally ascend; one that goes back starts the walk again from the
// top, so any order gives the right lines. Hits on one line share its text.
template <typename Spans> QVector<Line> linesOf(const char *data, qint64 len, const Spans &spans) {
    QVector<Line> out;
    out.reserve(int(spans.size()));
    qint64 start = 0, end = lineEnd(data, len, 0);
    int number = 1;
    bool decoded = false;
    QString text;
    for (const auto &span : spans) {
        const qint64 pos = qint64(span.start);
        if (pos < start) {
            start = 0;
            end = lineEnd(data, len, 0);
            number = 1;
            decoded = false;
        }
        while (pos > end && end < len) {
            start = end + 1;
            end = lineEnd(data, len, start);
            ++number;
            decoded = false;
        }
        if (!decoded) {
            text = QString::fromUtf8(data + start, int(end - start));
            decoded = true;
        }
        out.append({number, text});
    }
    return out;
}

} // namespace HitLines

#endif
