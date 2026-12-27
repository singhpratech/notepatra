// SPDX-License-Identifier: GPL-3.0-or-later
//
// test_theme_orange_text: the brand orange as TEXT reads at WCAG AA.
//
// #CC785C stays as it is for fills, buttons, badges, borders and accents. As
// small text it is too faint (3.3:1 on white, 4.0:1 on Monokai's cards), so
// text in the brand's hue uses npBrandOrangeText(theme), a shade of the same
// hue: darker in Light, lighter in Dark and Monokai.
//
// 1. The shades: the brand's hue, and at least 4.5:1 on every background the
//    shared palettes (NpPalette, the Git tool's) put their text on.
// 2. What is drawn: a window per theme with the tools open that show orange
//    text. Every run of orange text (the brand's hue and the other oranges,
//    such as Project Search's Cancel and Clear history) is measured against
//    the pixels around it, also with every button under the mouse.
// 3. One definition: no brand orange or shade literal outside theme_detect.h
//    (diagram palettes are the user's drawing, not the app's chrome).

#include "config.h"
#include "fileexplorer.h"
#include "gittool_dialogs.h"
#include "mainwindow.h"
#include "projectsearch.h"
#include "searchresults.h"
#include "theme_detect.h"
#include "vkeyboard.h"

#include <QAbstractButton>
#include <QAction>
#include <QApplication>
#include <QDir>
#include <QDirIterator>
#include <QDockWidget>
#include <QElapsedTimer>
#include <QFile>
#include <QFontMetricsF>
#include <QHash>
#include <QImage>
#include <QPaintDevice>
#include <QPaintEngine>
#include <QPointer>
#include <QProcess>
#include <QPushButton>
#include <QRegularExpression>
#include <QSet>
#include <QTest>
#include <QTemporaryDir>
#include <QTextItem>
#include <QThread>
#include <QTimer>
#include <QWidget>
#include <cmath>
#include <cstdio>
#include <cstdlib>

namespace {

int g_pass = 0, g_fail = 0;

void check(bool ok, const QString &what, const QString &detail = QString()) {
    (ok ? g_pass : g_fail)++;
    std::printf("  [%s] %s\n", ok ? "PASS" : "FAIL", qPrintable(what));
    if (!ok && !detail.isEmpty())
        std::printf("         %s\n", qPrintable(detail));
}

void pump(int ms = 150) {
    QElapsedTimer t;
    t.start();
    while (t.elapsed() < ms) {
        QApplication::processEvents(QEventLoop::AllEvents, 20);
        QThread::msleep(5);
    }
}

double channel(double c) {
    c /= 255.0;
    return c <= 0.04045 ? c / 12.92 : std::pow((c + 0.055) / 1.055, 2.4);
}
double luminance(const QColor &c) {
    return 0.2126 * channel(c.red()) + 0.7152 * channel(c.green()) + 0.0722 * channel(c.blue());
}
double contrast(const QColor &a, const QColor &b) {
    double x = luminance(a), y = luminance(b);
    if (x < y)
        std::swap(x, y);
    return (x + 0.05) / (y + 0.05);
}
QString ratio(double r) {
    return QString::number(r, 'f', 2);
}

// The brand's hue (15 degrees) at about its saturation: #CC785C and the
// shades made from it. Error reds (11 degrees and below) and the other
// oranges (22 degrees and up) are not the brand.
bool brandHue(const QColor &c) {
    if (c.alpha() < 128)
        return false;
    const QColor h = c.toHsl();
    const double hue = h.hslHueF() * 360.0;
    return hue >= 12.0 && hue <= 19.0 && h.hslSaturationF() >= 0.35 &&
           h.hslSaturationF() <= 0.65 && h.lightnessF() >= 0.25 && h.lightnessF() <= 0.85;
}

// Any orange: 12 to 35 degrees, saturated, neither near black nor white.
// Error reds (11 degrees and below) and yellows (36 and up) are not orange.
bool orangeHue(const QColor &c) {
    if (c.alpha() < 128)
        return false;
    const QColor h = c.toHsl();
    const double hue = h.hslHueF() * 360.0;
    return hue >= 12.0 && hue <= 35.0 && h.hslSaturationF() >= 0.35 && h.lightnessF() >= 0.25 &&
           h.lightnessF() <= 0.85;
}

// Records each run of text a widget paints: where, in which colour and font.
class TextRecorder : public QPaintDevice {
  public:
    struct Item {
        QPointF at;
        QString text;
        QColor color;
        QFont font;
    };
    TextRecorder(QSize size, int dpi, int physicalDpi)
        : m_size(size), m_dpi(dpi), m_physicalDpi(physicalDpi) {}
    QPaintEngine *paintEngine() const override {
        return &m_engine;
    }
    const QVector<Item> &items() const {
        return m_engine.items;
    }

  protected:
    int metric(PaintDeviceMetric m) const override {
        switch (m) {
        case PdmWidth: return m_size.width();
        case PdmHeight: return m_size.height();
        case PdmWidthMM: return m_size.width() * 254 / (m_dpi * 10);
        case PdmHeightMM: return m_size.height() * 254 / (m_dpi * 10);
        case PdmNumColors: return 0x7fffffff;
        case PdmDepth: return 32;
        case PdmDpiX: case PdmDpiY: return m_dpi;
        case PdmPhysicalDpiX: case PdmPhysicalDpiY: return m_physicalDpi;
        case PdmDevicePixelRatio: return 1;
        case PdmDevicePixelRatioScaled: return int(QPaintDevice::devicePixelRatioFScale());
        }
        return 0;
    }

  private:
    struct Engine : QPaintEngine {
        Engine() : QPaintEngine(QPaintEngine::AllFeatures) {}
        QVector<Item> items;
        QTransform xf;
        QColor pen;
        bool begin(QPaintDevice *) override { return true; }
        bool end() override { return true; }
        void updateState(const QPaintEngineState &st) override {
            if (st.state() & QPaintEngine::DirtyTransform)
                xf = st.transform();
            if (st.state() & QPaintEngine::DirtyPen)
                pen = st.pen().color();
        }
        void drawPixmap(const QRectF &, const QPixmap &, const QRectF &) override {}
        void drawPolygon(const QPointF *, int, PolygonDrawMode) override {}
        void drawPolygon(const QPoint *, int, PolygonDrawMode) override {}
        void drawPath(const QPainterPath &) override {}
        void drawTextItem(const QPointF &p, const QTextItem &ti) override {
            items.append({xf.map(p), ti.text(), pen, ti.font()});
        }
        Type type() const override { return QPaintEngine::User; }
    };
    QSize m_size;
    int m_dpi, m_physicalDpi;
    mutable Engine m_engine;
};

QString describe(QWidget *w) {
    QStringList parts;
    for (int i = 0; w && i < 3; ++i, w = w->parentWidget())
        parts << QString::fromLatin1(w->metaObject()->className()) +
                     (w->objectName().isEmpty() ? QString() : "#" + w->objectName());
    return parts.join(QStringLiteral(" < "));
}

struct Run {
    QString text, where;
    QColor fg, bg;
    double ratio;
};

// Every run of orange text drawn in `area` of `w` that a person can see,
// with the background around it as drawn.
QVector<Run> orangeRuns(QWidget *w, int *unseen, QRect area = QRect()) {
    QVector<Run> runs;
    if (area.isNull())
        area = w->rect();
    const QImage img = w->grab(area).toImage().convertToFormat(QImage::Format_RGB32);
    TextRecorder rec(area.size(), w->logicalDpiX(), w->physicalDpiX());
    w->render(&rec, QPoint(), QRegion(area));
    for (const TextRecorder::Item &it : rec.items()) {
        if (!orangeHue(it.color) || it.text.trimmed().isEmpty())
            continue;
        const QFontMetricsF fm(it.font);
        const QRectF box(it.at.x(), it.at.y() - fm.ascent(), fm.horizontalAdvance(it.text),
                         fm.ascent() + fm.descent());
        const QRect r = box.toAlignedRect().adjusted(-1, -1, 1, 1).intersected(img.rect());
        if (r.width() < 3 || r.height() < 3) {
            ++*unseen;
            continue;
        }
        QHash<QRgb, int> hist;
        for (int y = r.top(); y <= r.bottom(); ++y)
            for (int x = r.left(); x <= r.right(); ++x)
                ++hist[img.pixel(x, y)];
        QRgb bg = 0;
        int most = -1;
        for (auto i = hist.cbegin(); i != hist.cend(); ++i)
            if (i.value() > most) {
                most = i.value();
                bg = i.key();
            }
        const QColor bgc = QColor::fromRgb(bg);
        auto dist = [](const QColor &a, const QColor &b) {
            return std::abs(a.red() - b.red()) + std::abs(a.green() - b.green()) +
                   std::abs(a.blue() - b.blue());
        };
        // The text is there (not scrolled away or covered): some pixel in
        // its box is nearer its colour than the background's.
        int nearest = 1 << 30;
        for (auto i = hist.cbegin(); i != hist.cend(); ++i)
            nearest = qMin(nearest, dist(QColor::fromRgb(i.key()), it.color));
        if (nearest * 2 > dist(it.color, bgc)) {
            ++*unseen;
            continue;
        }
        QColor fg = it.color;
        if (fg.alpha() < 255) { // a translucent pen shows blended with what is below
            const double a = fg.alphaF();
            fg = QColor(int(fg.red() * a + bgc.red() * (1 - a)),
                        int(fg.green() * a + bgc.green() * (1 - a)),
                        int(fg.blue() * a + bgc.blue() * (1 - a)));
        }
        runs.append({it.text.trimmed().left(40),
                     describe(w->childAt(box.center().toPoint() + area.topLeft())),
                     it.color, bgc, contrast(fg, bgc)});
    }
    return runs;
}

struct Tally {
    int measured = 0, hovered = 0, unseen = 0;
    int onlyUnderMouse = 0; // orange only while the mouse is on its button
    QSet<QString> texts;    // every orange text measured
    double worst = 99;
    QStringList fails;
    QHash<QString, double> lowestByColor; // "#fg on #bg" -> ratio
};

// The window as it is, then each visible button with the mouse on it
// (style sheets colour some texts only on :hover).
void measure(QWidget *w, const QString &theme, const QString &surface, Tally &t) {
    int seen[2] = {0, 0}, newOnes = 0;
    QSet<QString> still;
    QList<QPointer<QAbstractButton>> buttons;
    for (QAbstractButton *b : w->findChildren<QAbstractButton *>())
        if (b->isVisible() && b->isEnabled() && b->window() == w->window() &&
            !b->visibleRegion().isEmpty())
            buttons << b;
    for (int pass = 0; pass <= buttons.size(); ++pass) {
        QRect area;
        if (pass > 0) {
            QAbstractButton *b = buttons.at(pass - 1);
            if (!b || !b->isVisible())
                continue;
            QTest::mouseMove(b, b->rect().center());
            QApplication::processEvents();
            if (!b->underMouse())
                continue;
            area = QRect(b->mapTo(w, QPoint(0, 0)), b->size()).intersected(w->rect());
            if (area.isEmpty())
                continue;
        }
        const int kind = pass == 0 ? 0 : 1;
        for (const Run &r : orangeRuns(w, &t.unseen, area)) {
            (kind == 0 ? t.measured : t.hovered)++;
            ++seen[kind];
            t.texts.insert(r.text);
            const QString id = r.text + QLatin1Char('|') + r.fg.name();
            if (kind == 0)
                still.insert(id);
            else if (!still.contains(id))
                ++newOnes;
            t.worst = qMin(t.worst, r.ratio);
            const QString key = r.fg.name().toUpper() + " on " + r.bg.name().toUpper();
            if (!t.lowestByColor.contains(key) || t.lowestByColor.value(key) > r.ratio)
                t.lowestByColor.insert(key, r.ratio);
            if (r.ratio < 4.5)
                t.fails << QString("%1 %2%3: \"%4\" %5 on %6 is %7:1 (%8)")
                               .arg(theme, surface, kind ? QStringLiteral(" (hover)") : QString(),
                                    r.text, r.fg.name().toUpper(), r.bg.name().toUpper(),
                                    ratio(r.ratio), r.where);
        }
    }
    QTest::mouseMove(w, QPoint(w->width() - 2, w->height() - 2)); // off every button
    QApplication::processEvents();
    t.onlyUnderMouse += newOnes;
    std::printf("    %-26s %2d orange runs; mouse on each of %d buttons: %d, %d of them only then\n",
                qPrintable(surface), seen[0], int(buttons.size()), seen[1], newOnes);
}

QAction *featureAction(MainWindow &mw, const QString &id) {
    for (QAction *a : mw.findChildren<QAction *>())
        if (a->property("npFeatureAction").toString() == id)
            return a;
    return nullptr;
}

QAction *actionNamed(MainWindow &mw, const char *context, const char *source) {
    const QString text = QCoreApplication::translate(context, source);
    for (QAction *a : mw.findChildren<QAction *>())
        if (a->text() == text)
            return a;
    return nullptr;
}

void git(const QString &dir, const QStringList &args) {
    QProcess p;
    p.setWorkingDirectory(dir);
    p.start(QStringLiteral("git"), args);
    p.waitForFinished(20000);
}

void put(const QString &path, const QByteArray &body) {
    QDir().mkpath(QFileInfo(path).absolutePath());
    QFile f(path);
    if (f.open(QIODevice::WriteOnly))
        f.write(body);
}

} // namespace

int main(int argc, char **argv) {
    QTemporaryDir tmp;
    if (!tmp.isValid())
        return 2;
    const QString base = tmp.path();
    const QByteArray home = QDir::toNativeSeparators(base + "/home").toUtf8();
    QDir().mkpath(base + "/home/.config");
    for (const char *v : {"HOME", "XDG_CONFIG_HOME", "XDG_DATA_HOME", "XDG_CACHE_HOME", "APPDATA",
                          "LOCALAPPDATA", "USERPROFILE"})
        qputenv(v, home);
    put(base + "/gitconfig", "[init]\n\tdefaultBranch = main\n[user]\n\tname = Test\n"
                             "\temail = test@example.invalid\n");
    qputenv("GIT_CONFIG_GLOBAL", (base + "/gitconfig").toUtf8());
    qputenv("GIT_CONFIG_NOSYSTEM", "1");
    qputenv("QT_QPA_PLATFORM", "offscreen");
#ifdef Q_OS_WIN
    // Qt's offscreen plugin on Windows reads fonts only from QT_QPA_FONTDIR
    // (or Qt's lib/fonts, which Qt no longer ships). With none, every glyph
    // is an empty box, and no orange text run shows the pixels this test
    // measures (all of them counted "not visible"). The system's fonts, as
    // a user has them.
    if (!qEnvironmentVariableIsSet("QT_QPA_FONTDIR")) {
        const QDir fonts(qEnvironmentVariable("WINDIR", QStringLiteral("C:\\Windows")) +
                         QStringLiteral("\\Fonts"));
        if (fonts.exists())
            qputenv("QT_QPA_FONTDIR", fonts.absolutePath().toUtf8());
    }
#endif
    qunsetenv("NOTEPATRA_UI_LANGUAGE");
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    QApplication app(argc, argv);
    QCoreApplication::setOrganizationName("NotepatraTest");
    QCoreApplication::setApplicationName("test_theme_orange_text");
    QTimer::singleShot(540000, []() {
        std::printf("WATCHDOG: test_theme_orange_text wedged\n");
        std::fflush(stdout);
        std::_Exit(3);
    });
    std::printf("=== test_theme_orange_text ===\n");

    const QStringList themes = {"Light", "Dark", "Monokai"};
    const QColor brand(npBrandOrange());

    // ── 1. The shades and the shared palettes ──
    std::printf("== the brand orange's text shades ==\n");
    check(npBrandOrange().compare("#CC785C", Qt::CaseInsensitive) == 0,
          "fills keep the brand orange #CC785C");
    for (const QString &theme : themes) {
        Config::instance().theme = theme;
        const QColor shade(npBrandOrangeText(theme));
        check(qAbs(shade.toHsl().hslHueF() - brand.toHsl().hslHueF()) * 360 < 1.5 &&
                  qAbs(shade.toHsl().hslSaturationF() - brand.toHsl().hslSaturationF()) < 0.03,
              theme + ": the text shade " + shade.name().toUpper() + " is the brand's hue");
        check(QColor(npBrandOrangeText()) == shade,
              theme + ": npBrandOrangeText() follows the theme setting");
        const bool light = theme == QLatin1String("Light");
        check(light ? shade.lightnessF() < brand.lightnessF() : shade.lightnessF() > brand.lightnessF(),
              theme + (light ? ": darker than the brand" : ": lighter than the brand"));

        struct Role {
            QString name, fg;
            QStringList bgs;
        };
        const NpPalette np = npPalette();
        const GitUiPalette gp = gitUiPalette();
        const QList<Role> roles = {
            {"NpPalette.accentText", np.accentText,
             {np.bg, np.chromeBg, np.cardBg, np.inputBg, np.btnBg, np.btnHover}},
            // Links are transparent on every state; list rows sit on the
            // view, its hover and its selection.
            {"GitUiPalette.primaryText", gp.primaryText,
             {gp.bg, gp.panel, gp.card, gp.hover, gp.selection, gp.infoBg, gp.conflictBg, gp.head,
              gp.btnBg, gp.input}},
        };
        for (const Role &r : roles) {
            double worst = 99, before = 99;
            QString on;
            for (const QString &bg : r.bgs) {
                const double c = contrast(QColor(r.fg), QColor(bg));
                if (c < worst) {
                    worst = c;
                    on = bg;
                }
                before = qMin(before, contrast(brand, QColor(bg)));
            }
            const bool orange = brandHue(QColor(r.fg));
            check(worst >= 4.5,
                  QString("%1 %2 %3 is at least 4.5:1 on its %4 backgrounds (lowest %5:1 on %6%7)")
                      .arg(theme, r.name, r.fg.toUpper())
                      .arg(r.bgs.size())
                      .arg(ratio(worst), on.toUpper(),
                           orange ? QString("; #CC785C there: %1:1").arg(ratio(before))
                                  : QString()));
        }
    }

    // ── 2. What is drawn ──
    const QString repo = base + "/repo";
    QDir().mkpath(repo);
    git(repo, {"init", "-q"});
    put(repo + "/notes/plan.txt", "needle one\nneedle two\n");
    put(repo + "/src/main.txt", "a needle\n");
    git(repo, {"add", "-A"});
    git(repo, {"commit", "-q", "-m", "first"});

    QHash<QString, Tally> tallies;
    for (const QString &theme : themes) {
        std::printf("== %s: the orange texts drawn ==\n", qPrintable(theme));
        Config::instance().theme = theme;
        Config::instance().recentFiles = QStringList{repo + "/notes/plan.txt"};
        Tally &t = tallies[theme];
        MainWindow mw(true);
        mw.resize(1280, 860);
        mw.show();
        mw.runStartupNow();
        pump(300);
        if (QAction *w = actionNamed(mw, "MainWindow", "Show Welcome Tab"))
            w->trigger();
        pump();
        measure(&mw, theme, "Welcome", t);
        if (auto *fx = mw.findChild<FileExplorer *>())
            fx->setRoot(repo);

        for (const char *id : {"ProjectSearch", "Terminal", "RESTClient", "PasswordGenerator",
                               "SQLFormatter", "JSONTools", "HTMLTools", "Git"}) {
            QAction *a = featureAction(mw, QString::fromLatin1(id));
            check(a != nullptr, theme + ": tool action " + id + " found");
            if (!a)
                continue;
            a->trigger();
            pump(250);
            QPointer<QPushButton> cancel;
            if (qstrcmp(id, "ProjectSearch") == 0) {
                if (auto *ps = mw.findChild<ProjectSearch *>()) {
                    ps->setFolder(repo);
                    ps->setQuery(QStringLiteral("needle"));
                    ps->triggerSearchForTesting();
                    pump(1500);
                    // Cancel as it looks while a search runs (enabled).
                    for (QPushButton *b : ps->findChildren<QPushButton *>())
                        if (b->text() == QCoreApplication::translate("ProjectSearch", "Cancel"))
                            cancel = b;
                    if (cancel)
                        cancel->setEnabled(true);
                }
            }
            if (qstrcmp(id, "Git") == 0)
                pump(1500); // the branch list and history load
            measure(&mw, theme, QString::fromLatin1(id), t);
            if (cancel)
                cancel->setEnabled(false);
        }
        check(t.texts.contains("Cancel") && t.texts.contains("Clear history"),
              theme + ": Project Search's Cancel and Clear history were measured",
              QStringList(t.texts.values()).join(", "));
        if (SearchResultsPanel *sr = mw.searchResults()) {
            sr->setVisible(true);
            for (QWidget *p = sr; p; p = p->parentWidget())
                if (auto *dock = qobject_cast<QDockWidget *>(p)) {
                    dock->show();
                    dock->raise(); // in front of the docks tabbed with it
                }
            sr->beginSession(QStringLiteral("needle"));
            sr->addFileSection(repo + "/notes/plan.txt", 2);
            sr->addResultLine(1, QStringLiteral("needle one"), QStringLiteral("needle"));
            sr->setHeader(QStringLiteral("needle"), 2, 1);
            pump();
            measure(&mw, theme, "Search results", t);
        }
        mw.setAiDockVisible(true);
        pump(400);
        measure(&mw, theme, "AI panel", t);
        mw.setOnScreenKeyboardVisible(true);
        pump();
        if (auto *vk = mw.findChild<VirtualKeyboard *>()) {
            vk->setLayoutId(QStringLiteral("de-qwertz")); // has dead keys: ^ and the acute
            pump();
            measure(&mw, theme, "On-screen keyboard", t);
            if (vk->window() != &mw && vk->window()->isVisible())
                measure(vk->window(), theme, "On-screen keyboard window", t);
        }

        std::printf("  %d orange text runs measured, %d more under the mouse, %d not visible; "
                    "lowest %s:1\n",
                    t.measured, t.hovered, t.unseen, qPrintable(ratio(t.worst)));
        QStringList pairs = t.lowestByColor.keys();
        pairs.sort();
        for (const QString &k : pairs)
            std::printf("    %s  %s:1\n", qPrintable(k), qPrintable(ratio(t.lowestByColor.value(k))));
        check(t.fails.isEmpty(),
              theme + ": every orange text is at least 4.5:1 on what it is drawn on",
              t.fails.mid(0, 25).join("\n         "));
        mw.setOnScreenKeyboardVisible(false);
        mw.close();
        pump();
    }
    check(tallies.value("Light").measured >= 6 && tallies.value("Light").onlyUnderMouse >= 2,
          "Light: the measure saw the orange texts, also ones shown only under the mouse "
          "(not vacuous)",
          QString("%1 runs, %2 only under the mouse").arg(tallies.value("Light").measured)
              .arg(tallies.value("Light").onlyUnderMouse));
    check(tallies.value("Dark").measured >= 2 && tallies.value("Monokai").measured >= 2,
          "Dark and Monokai: the measure saw orange texts (not vacuous)",
          QString("Dark %1, Monokai %2").arg(tallies.value("Dark").measured)
              .arg(tallies.value("Monokai").measured));

    // ── 3. One definition ──
    std::printf("== one definition of the brand orange ==\n");
    {
        const QRegularExpression lit(
            QStringLiteral("#(cc785c|9b4b31|d38b73|db9e8a)\\b|204\\s*,\\s*120\\s*,\\s*92"),
            QRegularExpression::CaseInsensitiveOption);
        QStringList hits;
        int scanned = 0;
        QDirIterator it(QStringLiteral(NOTEPATRA_SOURCE_DIR "/src"),
                        {"*.cpp", "*.h", "*.qss", "*.css"}, QDir::Files,
                        QDirIterator::Subdirectories);
        while (it.hasNext()) {
            const QString path = it.next();
            const QString rel = QDir(QStringLiteral(NOTEPATRA_SOURCE_DIR)).relativeFilePath(path);
            if (rel == QLatin1String("src/theme_detect.h") || rel.startsWith("src/diagram/"))
                continue;
            QFile f(path);
            if (!f.open(QIODevice::ReadOnly))
                continue;
            ++scanned;
            int line = 0;
            for (const QByteArray &l : f.readAll().split('\n')) {
                ++line;
                if (lit.match(QString::fromUtf8(l)).hasMatch())
                    hits << QString("%1:%2: %3").arg(rel).arg(line).arg(QString::fromUtf8(l).trimmed());
            }
        }
        check(scanned > 100, QString("scanned the sources (%1 files)").arg(scanned));
        check(hits.isEmpty(),
              "the brand orange and its text shades are spelled only in theme_detect.h",
              hits.mid(0, 20).join("\n         "));
    }

    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
