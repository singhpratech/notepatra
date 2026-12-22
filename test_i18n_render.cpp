// SPDX-License-Identifier: GPL-3.0-or-later
//
// test_i18n_render — do the UI languages' scripts actually render?
//
// Devanagari (Hindi) is a complex script: conjuncts, a pre-base matra drawn
// before the consonant it follows, reph, below-base matras, nukta, anusvara
// and chandrabindu all need OpenType shaping and a font that has the glyphs.
// For each script this finds an installed font that declares support for it
// (QFontDatabase writing systems) and checks, with QTextLayout glyph runs:
//   (a) no glyph is .notdef (glyph id 0, the "tofu" box), both in that font
//       alone and in the application font with Qt's normal font fallback;
//   (b) Devanagari only: for conjunct, pre-base matra and reph strings the
//       shaped glyph sequence differs from the plain one-glyph-per-code-point
//       character map, i.e. shaping ran (कि: the matra glyph comes first);
//   (c) Devanagari only: nothing is clipped: the ink of every glyph, marks
//       above and below included, is inside the laid-out line, and the size
//       Qt gives the text (QFontMetrics::size, a QLabel's size hint) holds
//       that line. The line may be taller than the application font's
//       height when the Devanagari fallback font's is.
// No font for a script = QSKIP naming the font to install, never a silent pass.
// Chinese, Japanese and Korean get check (a).

#include <QApplication>
#include <QFontDatabase>
#include <QFontMetricsF>
#include <QGlyphRun>
#include <QLabel>
#include <QRawFont>
#include <QTextLayout>
#include <QtTest>

namespace {

struct Shaped {
    QVector<quint32> glyphs;
    qreal lineHeight = 0;     // line ascent + descent
    qreal lineAscent = 0;
    qreal lineDescent = 0;
    qreal inkTop = 0;         // highest ink, relative to the baseline (negative = up)
    qreal inkBottom = 0;      // lowest ink, relative to the baseline
    QStringList families;     // fonts the runs were drawn with
};

Shaped shape(const QString &text, const QFont &font) {
    Shaped s;
    QTextLayout layout(text, font);
    layout.beginLayout();
    QTextLine line = layout.createLine();
    line.setLineWidth(100000);
    layout.endLayout();
    s.lineAscent = line.ascent();
    s.lineDescent = line.descent();
    s.lineHeight = line.ascent() + line.descent();
    const qreal baseline = line.y() + line.ascent();
    for (const QGlyphRun &run : layout.glyphRuns()) {
        const QRawFont raw = run.rawFont();
        s.families << raw.familyName();
        const QVector<quint32> ids = run.glyphIndexes();
        const QVector<QPointF> pos = run.positions();
        for (int i = 0; i < ids.size(); ++i) {
            s.glyphs << ids.at(i);
            const QRectF box = raw.boundingRect(ids.at(i)).translated(pos.at(i));
            if (box.isEmpty()) continue;
            s.inkTop = qMin(s.inkTop, box.top() - baseline);
            s.inkBottom = qMax(s.inkBottom, box.bottom() - baseline);
        }
    }
    return s;
}

QString glyphList(const QVector<quint32> &v) {
    QStringList out;
    for (quint32 g : v) out << QString::number(g);
    return out.join(QLatin1Char(' '));
}

// Fonts known to shape the script well come first; otherwise any family the
// font database says supports it.
QString pickFamily(QFontDatabase::WritingSystem ws, const QStringList &preferred) {
    QFontDatabase db;
    const QStringList have = db.families(ws);
    for (const QString &p : preferred)
        if (have.contains(p)) return p;
    for (const QString &f : have)
        if (!f.contains(QLatin1String("Unifont"), Qt::CaseInsensitive)) return f;
    return have.value(0);
}

const QStringList kDevanagariFonts = {
    QStringLiteral("Noto Sans Devanagari"), QStringLiteral("Nirmala UI"),
    QStringLiteral("Kohinoor Devanagari"), QStringLiteral("Devanagari Sangam MN"),
    QStringLiteral("Lohit Devanagari"), QStringLiteral("Mangal"),
    QStringLiteral("Noto Serif Devanagari")};

}  // namespace

class TestI18nRender : public QObject {
    Q_OBJECT
private slots:
    void initTestCase() {
        // Names the fonts in the log, so a CI run shows what it checked.
        qInfo("app font: %s", qPrintable(QApplication::font().family()));
        qInfo("Devanagari: %s", qPrintable(pickFamily(QFontDatabase::Devanagari, kDevanagariFonts)));
        qInfo("app font draws Devanagari with: %s",
              qPrintable(shape(QStringLiteral("फ़ाइल सहेजें"), QApplication::font())
                             .families.join(QLatin1Char('/'))));
        for (auto ws : {QFontDatabase::SimplifiedChinese, QFontDatabase::Japanese, QFontDatabase::Korean})
            qInfo("%s: %s", qPrintable(QFontDatabase::writingSystemName(ws)),
                  qPrintable(pickFamily(ws, {})));
    }
    void devanagari_data();
    void devanagari();
    void cjk_data();
    void cjk();
};

void TestI18nRender::devanagari_data() {
    QTest::addColumn<QString>("text");
    QTest::addColumn<bool>("mustReshape");
    // Strings are NFC (nukta as क + U+093C, which is what NFC produces).
    QTest::newRow("conjunct ksha") << QStringLiteral("क्ष") << true;
    QTest::newRow("conjunct tra") << QStringLiteral("त्र") << true;
    QTest::newRow("conjunct jnya") << QStringLiteral("ज्ञ") << true;
    QTest::newRow("conjunct shra") << QStringLiteral("श्र") << true;
    QTest::newRow("pre-base matra ki") << QStringLiteral("कि") << true;
    QTest::newRow("reph rka") << QStringLiteral("र्क") << true;
    QTest::newRow("below-base ku") << QStringLiteral("कु") << false;
    QTest::newRow("below-base kri") << QStringLiteral("कृ") << false;
    QTest::newRow("nukta fa") << QStringLiteral("फ़") << false;
    QTest::newRow("nukta za") << QStringLiteral("ज़") << false;
    QTest::newRow("anusvara kam") << QStringLiteral("कं") << false;
    QTest::newRow("chandrabindu kaan") << QStringLiteral("काँ") << false;
    QTest::newRow("UI word file") << QStringLiteral("फ़ाइल") << false;
    QTest::newRow("UI word save") << QStringLiteral("सहेजें") << false;
}

void TestI18nRender::devanagari() {
    QFETCH(QString, text);
    QFETCH(bool, mustReshape);
    QVERIFY2(text == text.normalized(QString::NormalizationForm_C), "test string is not NFC");

    const QString family = pickFamily(QFontDatabase::Devanagari, kDevanagariFonts);
    if (family.isEmpty())
        QSKIP("No Devanagari font installed: Hindi cannot be checked. Install "
              "Noto Sans Devanagari (Debian/Ubuntu: fonts-noto-core); Windows has "
              "Nirmala UI, macOS Kohinoor Devanagari.");

    // (a) in the Devanagari font alone: no fallback can hide a missing glyph.
    QFont devaFont(family);
    devaFont.setStyleStrategy(QFont::NoFontMerging);
    const Shaped strict = shape(text, devaFont);
    QVERIFY2(!strict.glyphs.isEmpty(), qPrintable(family + ": no glyphs"));
    QVERIFY2(!strict.glyphs.contains(0),
             qPrintable(QStringLiteral("%1: .notdef in [%2]").arg(family, glyphList(strict.glyphs))));

    // (a) as the UI draws it: application font + Qt's font fallback.
    const QFont uiFont = QApplication::font();
    const Shaped ui = shape(text, uiFont);
    QVERIFY2(!ui.glyphs.contains(0),
             qPrintable(QStringLiteral("app font %1 (via %2): .notdef in [%3]")
                            .arg(uiFont.family(), ui.families.join(QLatin1Char('/')),
                                 glyphList(ui.glyphs))));

    // (b) shaping ran: shaped glyphs differ from the plain cmap lookup.
    if (mustReshape) {
        const QRawFont raw = QRawFont::fromFont(devaFont, QFontDatabase::Devanagari);
        QVERIFY(raw.isValid());
        const QVector<quint32> naive = raw.glyphIndexesForString(text);
        QVERIFY2(strict.glyphs != naive,
                 qPrintable(QStringLiteral("%1: shaped [%2] == unshaped [%3]: no OpenType "
                                           "shaping")
                                .arg(family, glyphList(strict.glyphs), glyphList(naive))));
        if (text == QStringLiteral("कि")) {
            // The i-matra is drawn before the consonant it follows: the
            // first glyph is not the consonant (fonts may substitute a
            // width-matched i-matra variant, so its id can differ from the
            // cmap one), and the consonant, when kept as is, comes after it.
            QVERIFY2(strict.glyphs.first() != naive.first(),
                     qPrintable(QStringLiteral("%1: consonant drawn first in [%2]")
                                    .arg(family, glyphList(strict.glyphs))));
            QVERIFY(strict.glyphs.indexOf(naive.first()) != 0);
        }
    }

    // (c) nothing clipped. The UI font's fallback for Devanagari can have a
    // taller line than the UI font itself (CI: DejaVu Sans 19 px with Noto
    // Sans Devanagari 22 px; macOS: .AppleSystemUIFont 18.8 px with
    // .AppleIndicFont 24.5 px), so a Hindi row may be taller than an English
    // one. That is spacing, not clipping, as long as the ink of every glyph
    // is inside the laid-out line and Qt sizes widgets for that line:
    // QFontMetrics::size (labels, menu items, buttons, tabs) runs the same
    // layout, and a QLabel's size hint holds it.
    const QString fonts = ui.families.join(QLatin1Char('/'));
    QVERIFY2(-ui.inkTop <= ui.lineAscent + 0.5 && ui.inkBottom <= ui.lineDescent + 0.5,
             qPrintable(QStringLiteral("ink %1..%2 px outside line ascent %3 / descent %4 (fonts %5)")
                            .arg(ui.inkTop).arg(ui.inkBottom).arg(ui.lineAscent)
                            .arg(ui.lineDescent).arg(fonts)));
    const QFontMetricsF fm(uiFont);
    const qreal asked = fm.size(Qt::TextSingleLine, text).height();
    QVERIFY2(asked + 0.5 >= ui.lineHeight,
             qPrintable(QStringLiteral("Qt asks for %1 px, the line is %2 px (fonts %3)")
                            .arg(asked).arg(ui.lineHeight).arg(fonts)));
    QLabel label(text);
    label.setFont(uiFont);
    QVERIFY2(label.sizeHint().height() + 1 >= ui.lineHeight,
             qPrintable(QStringLiteral("label size hint %1 px, the line is %2 px (fonts %3)")
                            .arg(label.sizeHint().height()).arg(ui.lineHeight).arg(fonts)));
}

void TestI18nRender::cjk_data() {
    QTest::addColumn<int>("writingSystem");
    QTest::addColumn<QString>("text");
    QTest::addColumn<QString>("install");
    QTest::newRow("Simplified Chinese") << int(QFontDatabase::SimplifiedChinese)
                                        << QStringLiteral("打开文件") << QStringLiteral("Noto Sans CJK SC (fonts-noto-cjk)");
    QTest::newRow("Japanese") << int(QFontDatabase::Japanese)
                              << QStringLiteral("ファイルを開く") << QStringLiteral("Noto Sans CJK JP (fonts-noto-cjk)");
    QTest::newRow("Korean") << int(QFontDatabase::Korean)
                            << QStringLiteral("파일 열기") << QStringLiteral("Noto Sans CJK KR (fonts-noto-cjk)");
}

void TestI18nRender::cjk() {
    QFETCH(int, writingSystem);
    QFETCH(QString, text);
    QFETCH(QString, install);
    const auto ws = QFontDatabase::WritingSystem(writingSystem);
    const QString family = pickFamily(ws, {});
    if (family.isEmpty())
        QSKIP(qPrintable(QStringLiteral("No %1 font installed; install %2.")
                             .arg(QFontDatabase::writingSystemName(ws), install)));
    QFont font(family);
    font.setStyleStrategy(QFont::NoFontMerging);
    const Shaped strict = shape(text, font);
    QVERIFY2(!strict.glyphs.isEmpty() && !strict.glyphs.contains(0),
             qPrintable(QStringLiteral("%1: .notdef in [%2]").arg(family, glyphList(strict.glyphs))));
    const Shaped ui = shape(text, QApplication::font());
    QVERIFY2(!ui.glyphs.contains(0),
             qPrintable(QStringLiteral("app font: .notdef in [%1]").arg(glyphList(ui.glyphs))));
}

QTEST_MAIN(TestI18nRender)
#include "test_i18n_render.moc"
