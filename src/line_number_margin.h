#pragma once

#include <Qsci/qsciscintilla.h>

#include <QLatin1Char>
#include <QObject>
#include <QString>
#include <QVariant>

// The line-number margin is as wide as the largest number it shows, plus a
// digit (Scintilla pads the number by a few pixels), and never narrower than
// five digits, the width every view had before. A fixed five-digit margin
// cut off the left of numbers from 100,000 up.
namespace NpLineNumbers {

inline int digits(long n) {
    int d = 1;
    for (n = n < 0 ? -n : n; n >= 10; n /= 10)
        ++d;
    return d;
}

// The width for numbers up to `largest`, in the margin's font at its
// current size (call again after a font change).
inline int widthInDigits(long largest) {
    return digits(largest) + 1 > 5 ? digits(largest) + 1 : 5;
}

inline void fit(QsciScintilla *view, long largest, int margin = 0) {
    const int width = widthInDigits(largest);
    view->setMarginWidth(margin, QString(width, QLatin1Char('9')));
    view->setProperty("npLineNumberDigits", width);
}

// A number margin: wide enough for the view's line count. Leaves a hidden
// margin (width 0) alone.
inline void fitToLines(QsciScintilla *view, int margin = 0) {
    if (view->marginLineNumbers(margin))
        fit(view, view->lines(), margin);
}

// ... and again when lines are added or removed, measuring only when the
// number of digits changes (typing a new line costs nothing).
inline void follow(QsciScintilla *view, int margin = 0) {
    fitToLines(view, margin);
    QObject::connect(view, &QsciScintilla::linesChanged, view, [view, margin]() {
        if (view->marginLineNumbers(margin) &&
            view->property("npLineNumberDigits").toInt() != widthInDigits(view->lines()))
            fit(view, view->lines(), margin);
    });
}

} // namespace NpLineNumbers
