// SPDX-License-Identifier: GPL-3.0-or-later
//
// test_chart_unicode — chart values written the Indian way.
//
// 1. "1,23,456", "₹2,00,000" and Devanagari digits ("१२,३४५") were read as
//    text by QString::toDouble(), so their rows were dropped from the chart.
//    Anything toDouble() already read must give the same value as before.

#include <QApplication>
#include <QJsonArray>
#include <QJsonObject>
#include <QWidget>
#include <QtCharts/QBarCategoryAxis>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarSet>
#include <QtCharts/QChart>
#include <QtCharts/QChartView>
#include <QtCharts/QValueAxis>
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
    const QVector<double> small = plotted(QJsonArray{"1,234", "12,345"});
    check(small == (QVector<double>{1234, 12345}), "below a lakh, Indian = Western grouping");
}

int main(int argc, char **argv) {
    QApplication app(argc, argv);
    testIndianNumbers();
    testAsciiUnchanged();
    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail ? 1 : 0;
}
