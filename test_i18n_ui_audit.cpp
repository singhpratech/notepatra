// SPDX-License-Identifier: GPL-3.0-or-later
//
// test_i18n_ui_audit — the real UI in every bundled language.
//
// For each language (English, every :/i18n/notepatra_*.qm, and the
// pseudo-locale en_XA when NOTEPATRA_I18N_DIR has it; or the comma list in
// NOTEPATRA_AUDIT_LANGUAGES) it installs the translation, builds a real
// MainWindow and walks:
//   - the menu bar and every menu, recursively;
//   - the main window's visible labels, buttons, group boxes and tab bars;
//   - the same in the AI Assistant dock, shown for the walk;
//   - Preferences, every tab.
// FAIL: a character with no glyph in the resolved font, Qt's font fallback
//       included (QTextLayout glyph id 0), when the machine has a font for
//       the language's script (otherwise the glyph check is reported as
//       skipped for that language, naming the script) and some installed
//       font has the character; a character no installed font has (English
//       lists the languages' names in their own scripts) is a SKIP naming
//       the code point;
// FAIL: two top-level menus with the same mnemonic letter (a clash the
//       English menu bar already has is reported as the English source's:
//       KNOWN for English, SAME for a translation that keeps it).
// REPORT (not a failure yet): duplicate mnemonics inside a menu, text wider
//       than its widget (label/button/group box/tab), menu-bar titles pushed
//       into the overflow. A per-language summary goes to stdout and, when
//       NOTEPATRA_AUDIT_REPORT=<file> is set, to that file.

#include "aipanel.h"
#include "mainwindow.h"
#include "preferences.h"
#include "ui_language.h"

#include <QAbstractButton>
#include <QAction>
#include <QApplication>
#include <QDir>
#include <QFile>
#include <QFontDatabase>
#include <QGlyphRun>
#include <QGroupBox>
#include <QHash>
#include <QLabel>
#include <QMenu>
#include <QMenuBar>
#include <QRawFont>
#include <QSet>
#include <QStyle>
#include <QTabBar>
#include <QTabWidget>
#include <QTemporaryDir>
#include <QTextDocument>
#include <QTextLayout>
#include <QTimer>

#include <cstdio>

namespace {

int g_fail = 0;
QStringList g_report;

// Top-level mnemonic clashes the English menu bar has today, by menu titles.
// None: Search/Settings (both &S through v0.1.138) was fixed in mainwindow.cpp
// (Settin&gs). A new English clash fails; list it here only with a fix pending.
const QStringList kKnownEnglishMenuBarClashes{};
QSet<QString> g_englishClashes;  // "letter@first,last" of the known ones

void line(const QString &s) {
    std::printf("%s\n", qPrintable(s));
    g_report << s;
}

QString plain(const QString &t) {
    QString s = t;
    s.replace(QLatin1String("&&"), QStringLiteral("\x01"));
    s.remove(QLatin1Char('&'));
    s.replace(QStringLiteral("\x01"), QStringLiteral("&"));
    return s;
}

QChar mnemonic(const QString &t) {
    for (int i = 0; i + 1 < t.size(); ++i) {
        if (t.at(i) != QLatin1Char('&')) continue;
        if (t.at(i + 1) == QLatin1Char('&')) { ++i; continue; }
        return t.at(i + 1).toLower();
    }
    return QChar();
}

QFontDatabase::WritingSystem scriptOf(const QString &code) {
    const QString base = code.section(QLatin1Char('_'), 0, 0);
    if (code == QLatin1String("zh_CN") || code == QLatin1String("zh")) return QFontDatabase::SimplifiedChinese;
    if (code == QLatin1String("zh_TW")) return QFontDatabase::TraditionalChinese;
    if (base == QLatin1String("ja")) return QFontDatabase::Japanese;
    if (base == QLatin1String("ko")) return QFontDatabase::Korean;
    if (base == QLatin1String("hi")) return QFontDatabase::Devanagari;
    return QFontDatabase::Latin;
}

// Whether any installed font has a glyph for the code point. Qt's fallback can
// only be blamed for a missing glyph when one of them does. Cached.
bool machineHasGlyph(uint ucs4) {
    static QHash<uint, bool> cache;
    const auto it = cache.constFind(ucs4);
    if (it != cache.cend()) return it.value();
    bool found = false;
    for (const QString &family : QFontDatabase().families()) {
        QFont f(family);
        f.setStyleStrategy(QFont::NoFontMerging);
        if (QRawFont::fromFont(f).supportsCharacter(ucs4)) {
            found = true;
            break;
        }
    }
    cache.insert(ucs4, found);
    return found;
}

// The family of the first run that drew a .notdef (glyph id 0), or "".
QString notdefFamily(const QString &text, const QFont &font) {
    QTextLayout layout(text, font);
    layout.beginLayout();
    layout.createLine().setLineWidth(1e6);
    layout.endLayout();
    for (const QGlyphRun &run : layout.glyphRuns())
        if (run.glyphIndexes().contains(0)) return run.rawFont().familyName();
    return QString();
}

struct Audit {
    QString code;
    bool glyphCheck = true;
    int texts = 0, missing = 0, uncovered = 0, clipped = 0, dupMenus = 0, overflow = 0;
    QSet<QString> seen;

    void glyphs(const QString &where, const QString &text, const QFont &font) {
        const QString p = plain(text).trimmed();
        if (p.isEmpty() || seen.contains(where + p)) return;
        seen.insert(where + p);
        ++texts;
        if (!glyphCheck) return;
        QString family = notdefFamily(p, font);
        if (family.isNull()) return;
        // Code points no installed font has cannot be drawn by any fallback
        // (English lists the other languages' names in their own scripts, on
        // a machine that may have no font for them): SKIP those. The rest of
        // the text must still draw, or Qt's fallback really failed.
        QString rest;
        QStringList none;
        for (const uint c : p.toUcs4()) {
            if (machineHasGlyph(c)) {
                if (QChar::requiresSurrogates(c)) {
                    rest += QChar(QChar::highSurrogate(c));
                    rest += QChar(QChar::lowSurrogate(c));
                } else {
                    rest += QChar(c);
                }
            } else {
                none << QStringLiteral("U+") +
                            QString::number(c, 16).toUpper().rightJustified(4, QLatin1Char('0'));
            }
        }
        if (!none.isEmpty()) {
            none.removeDuplicates();
            ++uncovered;
            line(QStringLiteral("  SKIP [%1] glyph check in %2: \"%3\": no installed font has %4")
                     .arg(code, where, p, none.join(QLatin1Char(' '))));
            family = notdefFamily(rest, font);
            if (family.isNull()) return;
        }
        ++missing;
        ++g_fail;
        line(QStringLiteral("  FAIL [%1] missing glyph in %2: \"%3\" (font %4)")
                 .arg(code, where, p, family));
    }

    void clip(const QString &where, const QString &text, int need, int have) {
        if (need <= have + 1) return;
        ++clipped;
        line(QStringLiteral("  CLIP [%1] %2: \"%3\" needs %4 px, has %5")
                 .arg(code, where, plain(text).simplified()).arg(need).arg(have));
    }

    void menu(QMenu *m, const QString &path) {
        QHash<QChar, QStringList> keys;
        for (QAction *a : m->actions()) {
            if (a->isSeparator() || !a->isVisible()) continue;
            glyphs(QStringLiteral("menu %1").arg(path), a->text(), m->font());
            const QChar k = mnemonic(a->text());
            if (!k.isNull()) keys[k] << plain(a->text());
            if (a->menu()) menu(a->menu(), path + QStringLiteral(" > ") + plain(a->text()));
        }
        for (auto it = keys.cbegin(); it != keys.cend(); ++it) {
            if (it.value().size() < 2) continue;
            ++dupMenus;
            line(QStringLiteral("  DUP  [%1] menu %2: &%3 on %4")
                     .arg(code, path, QString(it.key()), it.value().join(QStringLiteral(" / "))));
        }
    }

    void widgets(QWidget *root, const QString &where) {
        for (QLabel *l : root->findChildren<QLabel *>()) {
            if (!l->isVisible() || l->text().isEmpty()) continue;
            glyphs(where, l->text(), l->font());
            if (l->wordWrap() || !l->pixmap(Qt::ReturnByValue).isNull()) continue;
            int need = 0;
            if (Qt::mightBeRichText(l->text()) && l->textFormat() != Qt::PlainText) {
                QTextDocument doc;
                doc.setDefaultFont(l->font());
                doc.setHtml(l->text());
                need = int(doc.idealWidth() - 2 * doc.documentMargin());
            } else {
                for (const QString &ln : plain(l->text()).split(QLatin1Char('\n')))
                    need = qMax(need, l->fontMetrics().horizontalAdvance(ln));
            }
            clip(where + QStringLiteral(" label"), l->text(), need,
                 l->contentsRect().width() - 2 * l->margin() - qMax(0, l->indent()));
        }
        for (QAbstractButton *b : root->findChildren<QAbstractButton *>()) {
            if (!b->isVisible() || b->text().isEmpty()) continue;
            glyphs(where, b->text(), b->font());
            // The size hint, but not the style's minimum push-button width
            // (~80 px), which a fixed-size glyph button ("↻") never has.
            const int iconW = b->icon().isNull() ? 0 : b->iconSize().width() + 4;
            const int textNeed = b->fontMetrics().horizontalAdvance(plain(b->text())) + iconW +
                                 2 * b->style()->pixelMetric(QStyle::PM_ButtonMargin, nullptr, b) +
                                 2 * b->style()->pixelMetric(QStyle::PM_DefaultFrameWidth, nullptr, b);
            clip(where + QStringLiteral(" button"), b->text(), qMin(b->sizeHint().width(), textNeed), b->width());
        }
        for (QGroupBox *g : root->findChildren<QGroupBox *>()) {
            if (!g->isVisible() || g->title().isEmpty()) continue;
            glyphs(where, g->title(), g->font());
            clip(where + QStringLiteral(" group"), g->title(),
                 g->fontMetrics().horizontalAdvance(plain(g->title())) + 16, g->width());
        }
        for (QTabBar *t : root->findChildren<QTabBar *>()) {
            if (!t->isVisible()) continue;
            for (int i = 0; i < t->count(); ++i) {
                glyphs(where, t->tabText(i), t->font());
                if (t->elideMode() != Qt::ElideNone) continue;  // elides by design
                clip(where + QStringLiteral(" tab"), t->tabText(i),
                     t->fontMetrics().horizontalAdvance(plain(t->tabText(i))), t->tabRect(i).width());
            }
        }
    }
};

QStringList languages() {
    const QString env = qEnvironmentVariable("NOTEPATRA_AUDIT_LANGUAGES");
    if (!env.isEmpty()) return env.split(QLatin1Char(','), Qt::SkipEmptyParts);
    QStringList out{QStringLiteral("en")};
    for (const UiLanguage::Language &l : UiLanguage::availableLanguages()) out << l.code;
    const QString dir = qEnvironmentVariable("NOTEPATRA_I18N_DIR");
    if (!dir.isEmpty() && QFile::exists(QDir(dir).filePath(QStringLiteral("notepatra_en_XA.qm"))))
        out << QStringLiteral("en_XA");
    return out;
}

}  // namespace

int main(int argc, char *argv[]) {
    QTemporaryDir cfg;
    if (!cfg.isValid()) return 2;
    const QByteArray h = QDir::toNativeSeparators(cfg.path()).toUtf8();
    qputenv("XDG_CONFIG_HOME", h);
    qputenv("XDG_DATA_HOME", h);
    qputenv("HOME", h);
    qputenv("APPDATA", h);
    qputenv("LOCALAPPDATA", h);
    qputenv("USERPROFILE", h);
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QApplication app(argc, argv);
    QTimer::singleShot(280000, []() {
        std::printf("WATCHDOG: test_i18n_ui_audit wedged\n");
        std::fflush(stdout);
        std::_Exit(3);
    });
    std::printf("=== test_i18n_ui_audit ===\n");

    const QStringList codes = languages();
    QStringList summary;
    for (const QString &code : codes) {
        Audit a;
        a.code = code;
        const QString got = UiLanguage::install(app, code);
        if (got != code && code != QLatin1String("en")) {
            line(QStringLiteral("  FAIL [%1] could not install (got %2)").arg(code, got));
            ++g_fail;
            continue;
        }
        const auto ws = scriptOf(code);
        if (QFontDatabase().families(ws).isEmpty()) {
            a.glyphCheck = false;
            line(QStringLiteral("  SKIP [%1] glyph check: no %2 font installed")
                     .arg(code, QFontDatabase::writingSystemName(ws)));
        }
        line(QStringLiteral("-- %1 --").arg(code));
        {
            MainWindow mw(true);
            mw.resize(1280, 800);
            mw.show();
            QApplication::processEvents();

            // Menu bar: mnemonics unique across top-level menus; titles in view.
            QHash<QChar, QStringList> top;
            QHash<QChar, QList<int>> topAt;  // positions in the menu bar
            QMenuBar *mb = mw.menuBar();
            int position = 0;
            for (QAction *act : mb->actions()) {
                ++position;
                if (!act->isVisible()) continue;
                a.glyphs(QStringLiteral("menu bar"), act->text(), mb->font());
                const QChar k = mnemonic(act->text());
                if (!k.isNull()) {
                    top[k] << plain(act->text());
                    topAt[k] << position;
                }
                const QRect r = mb->actionGeometry(act);
                if (r.isEmpty() || r.right() > mb->width()) {
                    ++a.overflow;
                    line(QStringLiteral("  OVER [%1] menu bar: \"%2\" not in view at %3 px wide")
                             .arg(code, plain(act->text())).arg(mb->width()));
                }
                if (act->menu()) a.menu(act->menu(), plain(act->text()));
            }
            for (auto it = top.cbegin(); it != top.cend(); ++it) {
                if (it.value().size() < 2) continue;
                ++a.dupMenus;
                const QString titles = it.value().join(QStringLiteral(" / "));
                const QString where = QString(it.key()) + QLatin1Char('@') + QString::number(topAt[it.key()].first())
                                      + QLatin1Char(',') + QString::number(topAt[it.key()].last());
                // A clash the English menu bar already has is the English
                // source's (a known one is listed, not failed); a translation
                // that copies it is not blamed for it. Any other clash fails.
                const bool english = code == QLatin1String("en");
                if (english && kKnownEnglishMenuBarClashes.contains(titles)) {
                    g_englishClashes.insert(where);
                    line(QStringLiteral("  KNOWN [en] menu bar: &%1 on %2 (English source; fix in mainwindow.cpp)")
                             .arg(QString(it.key()), titles));
                    continue;
                }
                if (!english && g_englishClashes.contains(where)) {
                    line(QStringLiteral("  SAME [%1] menu bar: &%2 on %3 (as in English)")
                             .arg(code, QString(it.key()), titles));
                    continue;
                }
                ++g_fail;
                line(QStringLiteral("  FAIL [%1] menu bar: &%2 on %3").arg(code, QString(it.key()), titles));
            }
            a.widgets(&mw, QStringLiteral("main window"));

            // The AI Assistant dock (hidden at startup): its header and input
            // rows hold buttons sized for English text.
            mw.setAiDockVisible(true);
            QApplication::processEvents();
            if (auto *ai = mw.findChild<AIPanel *>(); ai && ai->isVisible())
                a.widgets(ai, QStringLiteral("AI panel"));
            else
                line(QStringLiteral("  NOTE [%1] AI panel not shown; not audited").arg(code));
            mw.setAiDockVisible(false);
            QApplication::processEvents();

            PreferencesDialog dlg(&mw);
            dlg.show();
            QApplication::processEvents();
            auto *tabs = dlg.findChild<QTabWidget *>();
            const int n = tabs ? tabs->count() : 0;
            for (int i = 0; i < n; ++i) {
                tabs->setCurrentIndex(i);
                QApplication::processEvents();
                a.widgets(&dlg, QStringLiteral("Preferences/%1").arg(plain(tabs->tabText(i))));
            }
            dlg.hide();
        }
        QApplication::processEvents();
        summary << QStringLiteral("%1: %2 texts, %3 missing glyphs%4, %5 clipped, %6 duplicate mnemonics, %7 menu-bar overflow")
                       .arg(code).arg(a.texts).arg(a.missing)
                       .arg(!a.glyphCheck ? QStringLiteral(" (glyph check skipped)")
                            : a.uncovered ? QStringLiteral(" (%1 texts with characters no installed font has)").arg(a.uncovered)
                                          : QString())
                       .arg(a.clipped).arg(a.dupMenus).arg(a.overflow);
    }
    UiLanguage::install(app, QStringLiteral("en"));

    line(QStringLiteral("== summary =="));
    for (const QString &s : summary) line(QStringLiteral("  ") + s);
    const QString reportPath = qEnvironmentVariable("NOTEPATRA_AUDIT_REPORT");
    if (!reportPath.isEmpty()) {
        QFile f(reportPath);
        if (f.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text))
            f.write(g_report.join(QLatin1Char('\n')).toUtf8() + "\n");
    }
    std::printf("=== %s: %d failure(s) ===\n", g_fail ? "FAIL" : "PASS", g_fail);
    return g_fail ? 1 : 0;
}
