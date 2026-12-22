// SPDX-License-Identifier: GPL-3.0-or-later
//
// test_chart_unicode — chart values written the Indian way.
//
// 1. "1,23,456", "₹2,00,000" and Devanagari digits ("१२,३४५") were read as
//    text by QString::toDouble(), so their rows were dropped from the chart.
//    Anything toDouble() already read must give the same value as before.
// 2. A single-metric bar chart with 3-20 categories draws one series per bar
//    (one colour each). The y axis then took its range from the FIRST bar
//    only, so every taller bar was cut off at the top.

#include <QApplication>
#include <QJsonArray>
#include <QJsonObject>
#include <QWidget>
#include <QtCharts/QBarCategoryAxis>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarSet>
#include <QtCharts/QBoxPlotSeries>
#include <QtCharts/QBoxSet>
#include <QtCharts/QCategoryAxis>
#include <QtCharts/QPieSeries>
#include <QtCharts/QPieSlice>
#include <QtCharts/QChart>
#include <QtCharts/QChartView>
#include <QtCharts/QValueAxis>
#include <algorithm>
#include <cstdio>

#include "src/chartrender.h"

QT_CHARTS_USE_NAMESPACE

static int g_pass = 0, g_fail = 0;
static void check(bool ok, const QString &what) {
    if (ok) { ++g_pass; std::printf("  [PASS] %s\n", qPrintable(what)); }
    else    { ++g_fail; std::printf("  [FAIL] %s\n", qPrintable(what)); }
}

static QChart *chartOf(QWidget *w) {
    QChartView *v = w ? w->findChild<QChartView *>() : nullptr;
    return v ? v->chart() : nullptr;
}

// Renders a single-colour bar chart of `values` (as JSON strings or numbers)
// and returns the plotted values and their category labels.
static QVector<double> plotted(const QJsonArray &values, QStringList *cats = nullptr) {
    QJsonArray rows;
    for (int i = 0; i < values.size(); ++i)
        rows.append(QJsonObject{{"k", QString("c%1").arg(i)}, {"v", values.at(i)}});
    const QJsonObject spec{{"type", "bar"}, {"x", "k"}, {"y", "v"},
                           {"multiColor", false}, {"data", rows}};
    QString err;
    QWidget *w = ChartRender::renderFromObject(spec, nullptr, &err, false);
    QVector<double> out;
    if (QChart *c = chartOf(w)) {
        for (QAbstractSeries *s : c->series())
            if (auto *bs = qobject_cast<QBarSeries *>(s))
                for (QBarSet *set : bs->barSets())
                    for (int i = 0; i < set->count(); ++i) out << set->at(i);
        if (cats)
            for (QAbstractAxis *a : c->axes(Qt::Horizontal))
                if (auto *ca = qobject_cast<QBarCategoryAxis *>(a)) *cats = ca->categories();
    }
    delete w;
    return out;
}

static void testIndianNumbers() {
    std::printf("=== Indian grouping, ₹, Devanagari digits ===\n");
    const QVector<double> v = plotted(QJsonArray{
        "1,23,456", QString::fromUtf8("₹2,00,000"), QString::fromUtf8("१२,३४५"),
        QString::fromUtf8("₹ 12,34,56,789.50"), QString::fromUtf8("-₹1,500"),
        QString::fromUtf8("₹-75"), QString::fromUtf8("\u2212९९"), QString::fromUtf8("१२३४५६७"),
        QString::fromUtf8("  ४२.५ ")});
    const QVector<double> want{123456, 200000, 12345, 123456789.5, -1500, -75, -99, 1234567, 42.5};
    check(v == want, QString("all nine values plotted as numbers (got %1)").arg(v.size()));
    for (int i = 0; i < qMin(v.size(), want.size()); ++i)
        if (v[i] != want[i]) std::printf("    value %d: got %f want %f\n", i, v[i], want[i]);
}

static void testAsciiUnchanged() {
    std::printf("=== ASCII parsing unchanged ===\n");
    QStringList cats;
    const QVector<double> v = plotted(QJsonArray{"42", " 7 ", "1e3", "-2.5", 12, "abc",
                                                 "123,456", "1,234,567", "1,2,3", ",123", "12,345,",
                                                 "1,23,45", "12.34.56", QString::fromUtf8("₹"),
                                                 QString::fromUtf8("१२a")},
                                      &cats);
    check(v == (QVector<double>{42, 7, 1000, -2.5, 12}),
          QString("only the five plain numbers plot (got %1)").arg(v.size()));
    check(cats == (QStringList{"c0", "c1", "c2", "c3", "c4"}), "text rows stay dropped: " + cats.join(','));
}

// One decision per column: numeric only when every non-empty cell reads
// under one grouping style AND the column shows which style it is.
static void testColumnDecision() {
    std::printf("=== grouped numbers: decided once per column ===\n");
    QStringList cats;
    QVector<double> v = plotted(QJsonArray{"1,234", "100,000", "123,456", "1,234,567", "42", "2,500.75"}, &cats);
    check(v == (QVector<double>{1234, 100000, 123456, 1234567, 42, 2500.75}),
          QString("US column: every row plotted (got %1)").arg(v.size()));
    v = plotted(QJsonArray{"1,234", "12,345", "1,00,000", "12,34,567", QString::fromUtf8("₹500")});
    check(v == (QVector<double>{1234, 12345, 100000, 1234567, 500}),
          QString("Indian column: every row plotted (got %1)").arg(v.size()));
    v = plotted(QJsonArray{"1,250", "2,500", "12,750"}, &cats);
    check(v.isEmpty(), QString("European-ambiguous column (1,250 may be 1.25) stays text, as before (got %1)")
                           .arg(v.size()));
    v = plotted(QJsonArray{"1,5", "2,25", "3"}, &cats);
    check(v == (QVector<double>{3}), "European decimal commas stay text; the plain row still plots");
    v = plotted(QJsonArray{"1,23,456", "123,456", "7"}, &cats);
    check(v == (QVector<double>{7}) && cats == QStringList{"c2"},
          "mixed Indian and US grouping: column left exactly as before (only the plain row)");
    v = plotted(QJsonArray{"10", "20", "30"});
    check(v == (QVector<double>{10, 20, 30}), "plain column unchanged");
    v = plotted(QJsonArray{"1,234", "12,345"});
    check(v.isEmpty(), "one-comma column with no other evidence stays text, as before");
}

// Every piece of text a chart shows: axis categories, slice and box labels,
// series and bar-set names.
static QStringList chartTexts(QChart *c) {
    QStringList t;
    if (!c) return t;
    for (QAbstractAxis *a : c->axes()) {
        if (auto *ba = qobject_cast<QBarCategoryAxis *>(a)) t << ba->categories();
        if (auto *ca = qobject_cast<QCategoryAxis *>(a)) t << ca->categoriesLabels();
    }
    for (QAbstractSeries *s : c->series()) {
        t << s->name();
        if (auto *ps = qobject_cast<QPieSeries *>(s))
            for (QPieSlice *sl : ps->slices()) t << sl->label();
        if (auto *bs = qobject_cast<QAbstractBarSeries *>(s))
            for (QBarSet *set : bs->barSets()) t << set->label();
        if (auto *bx = qobject_cast<QBoxPlotSeries *>(s))
            for (QBoxSet *set : bx->boxSets()) t << set->label();
    }
    return t;
}

// Labels that look like grouped numbers stay text in every chart type; only
// the measure column is read as numbers.
static void testLabelsKeepTheirText() {
    std::printf("=== number-like labels keep their text ===\n");
    // One consistent grouping per label column (a mixed column was never
    // converted), western and Indian.
    const QList<QStringList> labelSets{
        {"1,000,000", "2,500,000", "1,234,567"},
        {QString::fromUtf8("₹5,00,000"), QString::fromUtf8("₹10,00,000"), QString::fromUtf8("₹25,00,000")}};
    for (const QStringList &labels : labelSets) {
    QJsonArray rows;
    for (int i = 0; i < labels.size(); ++i)
        rows.append(QJsonObject{{"band", labels[i]}, {"n", QString("1,%100,000").arg(i + 1)},
                                {"m", QString::number(i + 2)}});
    struct T { const char *type; QJsonObject extra; };
    const T types[] = {
        {"bar", {}},           {"bar", {{"multiColor", false}}}, {"horizontal-bar", {}},
        {"line", {}},          {"area", {}},                     {"scatter", {}},
        {"pie", {{"label", "band"}, {"value", "n"}}},           {"donut", {{"label", "band"}, {"value", "n"}}},
        {"boxplot", {}},
    };
    for (const T &k : types) {
        QJsonObject spec{{"type", k.type}, {"x", "band"}, {"y", "n"}, {"data", rows}};
        for (auto it = k.extra.begin(); it != k.extra.end(); ++it) spec[it.key()] = it.value();
        QWidget *w = ChartRender::renderFromObject(spec, nullptr, nullptr, false);
        const QStringList texts = chartTexts(chartOf(w));
        const QString all = texts.join(QLatin1Char('|'));
        bool everyLabel = true;
        for (const QString &l : labels)
            if (!all.contains(l)) everyLabel = false;
        check(chartOf(w) && everyLabel && !all.contains("e+0") && !all.contains("00000|") &&
                  !all.endsWith("00000"),
              QString("%1%2: labels shown as written (%3)")
                  .arg(k.type, k.extra.contains("multiColor") ? " (one colour)" : "", all.left(160)));
        delete w;
    }
    // A multi-measure bar keeps its labels too.
    QWidget *w = ChartRender::renderFromObject(
        QJsonObject{{"type", "bar"}, {"x", "band"}, {"y", QJsonArray{"n", "m"}}, {"data", rows}},
        nullptr, nullptr, false);
    const QString all = chartTexts(chartOf(w)).join('|');
    check(all.contains(labels[0]) && all.contains(labels[2]) && !all.contains("e+0") &&
              !all.contains("00000|"),
          "multi-bar: labels shown as written (" + all.left(120) + ")");
    delete w;
    }
}

static QValueAxis *yAxisOf(QChart *c) {
    for (QAbstractAxis *a : c->axes(Qt::Vertical))
        if (auto *va = qobject_cast<QValueAxis *>(a)) return va;
    return nullptr;
}

static void testMultiColourAxisRange() {
    std::printf("=== multi-colour bar chart y axis covers every bar ===\n");
    struct Case { const char *name; QVector<double> vals; };
    const Case cases[] = {
        {"first bar smallest", {10, 50, 30}},
        {"ascending, 8 bars", {1, 2, 3, 4, 5, 6, 7, 800}},
        {"negative values", {-5, 20, -40, 10}},
        {"all zero", {0, 0, 0}},
        {"20 bars", {3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5, 8, 9, 7, 9, 3, 2, 3, 8, 46}},
    };
    for (const Case &k : cases) {
        QJsonArray rows;
        for (int i = 0; i < k.vals.size(); ++i)
            rows.append(QJsonObject{{"k", QString::fromUtf8("राज्य %1").arg(i)}, {"v", k.vals[i]}});
        QWidget *w = ChartRender::renderFromObject(
            QJsonObject{{"type", "bar"}, {"x", "k"}, {"y", "v"}, {"data", rows}}, nullptr, nullptr, false);
        QChart *c = chartOf(w);
        QValueAxis *y = c ? yAxisOf(c) : nullptr;
        const double hi = *std::max_element(k.vals.begin(), k.vals.end());
        const double lo = *std::min_element(k.vals.begin(), k.vals.end());
        check(c && c->series().size() == k.vals.size(),
              QString("%1: one series per bar").arg(k.name));
        check(y && y->max() >= hi && y->min() <= qMin(0.0, lo) && y->max() > y->min(),
              QString("%1: axis [%2, %3] covers [%4, %5]").arg(k.name)
                  .arg(y ? y->min() : 0).arg(y ? y->max() : 0).arg(qMin(0.0, lo)).arg(hi));
        delete w;
    }
}

int main(int argc, char **argv) {
    QApplication app(argc, argv);
    testIndianNumbers();
    testAsciiUnchanged();
    testColumnDecision();
    testLabelsKeepTheirText();
    testMultiColourAxisRange();
    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail ? 1 : 0;
}
