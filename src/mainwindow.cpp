// SPDX-License-Identifier: GPL-3.0-or-later

#include "mainwindow.h"
#include "unicode_text.h"
#include "save_report.h"
#include "editor.h"
#include "large_doc.h"
#include "session_snapshot.h"
#include "edit_journal.h"
#include "emoji_data.h"
#include "emoji_picker.h"
#include "text_field.h"
#include "lexerutils.h"
#include "build_flavor.h"
#include "inlineedit.h"
#include "npp_palette.h"
#include "preferences.h"
#include "rustbridge.h"
#include "fonts.h"
#include "updater.h"
#include "ai_log_dialog.h"
#include "ai_interaction_log.h"
#include "fontpack_dialog.h"
#include "mcp_bridge.h"
#include "atomic_write.h"
#include "functionlist.h"
#include "numerals.h"
#include "numerals_render.h"
#include "passwordgen_core.h"
#include "vkeyboard.h"
#include "diagram/mermaid_import.h"
#include <QSaveFile>
#include <QCryptographicHash>
#include <QTemporaryFile>
#include <QPointer>
#include <QScopeGuard>
#include <QFutureWatcher>
#include <QtConcurrent>
#include <numeric>
#include <algorithm>
#ifdef Q_OS_WIN
// NOMINMAX: windows.h defines min/max as preprocessor macros that collide
// with std::min/std::max calls elsewhere in this file. Define before include.
#  define NOMINMAX
#  include <windows.h>
#endif
#ifdef Q_OS_LINUX
#  include <xcb/xcb.h>
#  include <cstring>
#endif
#ifndef Q_OS_WIN
#  include <csignal>   // kill(pid,0) liveness probe (session marker)
#  include <cerrno>
#endif
#include <cstdio>      // std::rename (atomic session write)
#include <QCoreApplication>
#include <QDir>
#include <QDirIterator>

#include <QCheckBox>
#include <QRegularExpression>
#include <QNetworkAccessManager>
#include <QSslSocket>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QDesktopServices>
#include <QEventLoop>
#include <QSettings>
#include <QTimer>
#include <QUrl>
#include <QPainter>
#include <QMouseEvent>
#include <functional>

// ─── VerticalLabel ───────────────────────────────────────────────────
// v0.1.70 — JetBrains-style rotated tool-window rail label. Renders
// QLabel text rotated -90° (reads bottom-to-top). Used on the AI dock
// activity strip to label the file-tree toggle button without eating
// horizontal width. Click handler is stored as std::function so we can
// avoid the Q_OBJECT-in-cpp moc dance.
class VerticalLabel : public QLabel {
public:
    explicit VerticalLabel(const QString &text, QWidget *parent = nullptr)
        : QLabel(text, parent) {
        setAlignment(Qt::AlignCenter);
    }
    void setClickHandler(std::function<void()> h) { m_handler = std::move(h); }
protected:
    void paintEvent(QPaintEvent *) override {
        QPainter p(this);
        p.setRenderHint(QPainter::TextAntialiasing);
        p.setFont(font());
        p.setPen(palette().color(foregroundRole()));
        p.translate(width() / 2.0, height() / 2.0);
        p.rotate(-90);
        const QFontMetrics fm(font());
        const int tw = fm.horizontalAdvance(text());
        p.drawText(-tw / 2, fm.ascent() / 2 - 2, text());
    }
    QSize sizeHint() const override {
        const QFontMetrics fm(font());
        return QSize(fm.height() + 2, fm.horizontalAdvance(text()) + 10);
    }
    QSize minimumSizeHint() const override { return sizeHint(); }
    void mousePressEvent(QMouseEvent *ev) override {
        if (ev->button() == Qt::LeftButton && m_handler) m_handler();
        QLabel::mousePressEvent(ev);
    }
private:
    std::function<void()> m_handler;
};

// ─── Tolerant JSON pretty printer ─────────────────────────────────────
// Tokenizes ANY JSON-ish input (even broken JSON) and re-emits it with
// uniform indentation + one logical token group per line. Handles cases
// where the broken input is missing commas, has unquoted keys, single
// quotes, etc — the tokenizer recovers and the printer aligns it so a
// line-by-line diff against the FIXED version shows actual semantic
// changes (added quotes, fixed values) instead of just whitespace noise.
//
// Strategy: tokenize first (string / number / identifier / punctuation),
// then walk tokens and emit. When we see two consecutive value tokens
// with no separator, insert a comma+newline anyway so the diff aligns.
static QString tolerantPrettyJson(const QString &input, int indentSize = 4) {
    // ─── 1. Tokenize ───
    struct Token {
        enum Kind { Punct, String, Bare } kind;
        QString text;
        QChar punct;  // only valid for Punct
    };
    QList<Token> toks;

    int i = 0;
    while (i < input.length()) {
        QChar c = input[i];
        if (c.isSpace()) { ++i; continue; }

        if (c == '"' || c == '\'') {
            // String literal — read until matching quote, honoring escapes
            QChar quote = c;
            int j = i + 1;
            QString s; s += '"';
            while (j < input.length()) {
                QChar cc = input[j];
                if (cc == '\\' && j + 1 < input.length()) {
                    s += cc; s += input[j+1];
                    j += 2; continue;
                }
                if (cc == quote) { ++j; break; }
                s += cc; ++j;
            }
            s += '"';
            toks.append({Token::String, s, QChar()});
            i = j;
            continue;
        }

        if (c == '{' || c == '}' || c == '[' || c == ']' ||
            c == ',' || c == ':') {
            toks.append({Token::Punct, QString(c), c});
            ++i;
            continue;
        }

        // Bare token: identifier, number, or keyword (true/false/null/etc)
        // Read until whitespace or punctuation
        int j = i;
        while (j < input.length()) {
            QChar cc = input[j];
            if (cc.isSpace()) break;
            if (cc == '{' || cc == '}' || cc == '[' || cc == ']' ||
                cc == ',' || cc == ':' || cc == '"' || cc == '\'') break;
            ++j;
        }
        if (j > i) {
            toks.append({Token::Bare, input.mid(i, j - i), QChar()});
            i = j;
        } else {
            // Couldn't advance — single weird char, skip
            ++i;
        }
    }

    // ─── 2. Emit with indentation ───
    QString out;
    int level = 0;
    auto indent = [&](int n) {
        out += QString(qMax(0, n) * indentSize, QChar(' '));
    };
    auto isValue = [](const Token &t) {
        return t.kind == Token::String || t.kind == Token::Bare;
    };
    auto isCloser = [](const Token &t) {
        return t.kind == Token::Punct && (t.punct == '}' || t.punct == ']');
    };

    for (int k = 0; k < toks.size(); ++k) {
        const Token &t = toks[k];
        const Token *prev = (k > 0) ? &toks[k-1] : nullptr;

        // Insert a synthetic newline if previous token was a value or closer
        // and this token is ALSO a value or opener — i.e. missing comma case.
        bool needSyntheticBreak = false;
        if (prev) {
            bool prevWasEnd = isValue(*prev) || isCloser(*prev);
            bool thisIsStart = isValue(t) ||
                (t.kind == Token::Punct && (t.punct == '{' || t.punct == '['));
            if (prevWasEnd && thisIsStart) {
                needSyntheticBreak = true;
            }
        }

        if (needSyntheticBreak) {
            out += '\n';
            indent(level);
        }

        if (t.kind == Token::Punct) {
            QChar p = t.punct;
            if (p == '{' || p == '[') {
                out += p;
                ++level;
                out += '\n';
                indent(level);
            } else if (p == '}' || p == ']') {
                --level;
                while (out.endsWith(' ')) out.chop(1);
                if (!out.endsWith('\n')) out += '\n';
                indent(level);
                out += p;
            } else if (p == ',') {
                while (out.endsWith(' ')) out.chop(1);
                out += ',';
                out += '\n';
                indent(level);
            } else if (p == ':') {
                out += ": ";
            }
        } else if (t.kind == Token::String) {
            out += t.text;
        } else { // Bare — wrap in quotes if it looks like an unquoted key
            // (heuristic: next non-whitespace token is ':')
            bool isKey = (k + 1 < toks.size() &&
                          toks[k+1].kind == Token::Punct &&
                          toks[k+1].punct == ':');
            if (isKey) {
                out += '"';
                out += t.text;
                out += '"';
            } else {
                out += t.text;
            }
        }
    }
    return out;
}

#include <QApplication>
#include <QClipboard>
#include <QCloseEvent>
#include <QInputDialog>
#include <QProcess>
#include <QPrinter>
#include <QPrintDialog>
#include <QTextDocument>
#include <QTextStream>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QTimer>
#include "compare.h"
#include "http_editor_support.h"
#include "merge_helper_widget.h"
#include "hexeditor.h"
#include "gitgutter.h"
#include "fmtpanel.h"
#include "formatter_tools.h"
#include "ollama.h"
#include "ollamastatus.h"
#include "notes.h"
#include "notes_reminder.h"
#include "notes_todos.h"
#include "notes_storage.h"
#include <QSystemTrayIcon>
#include "diagram/diagram_editor.h"
#include "passwordgen.h"
#include "diagram/diagram_view.h"
// v0.1.119 — MCP depth verbs reuse the real app code paths.
#include "git_tools.h"
#include "ai_tools.h"
#include "dbconnections.h"
#include "tool_colors.h"
#include "preview_pane.h"
#include "update_check_policy.h"
#include "sql_notebook.h"
// v0.1.120 — MCP phase 2 chart verbs (both safe in Lite; the renderer paints
// an "install charts pack" stub without WebEngine).
#include "chart_spec_to_vega.h"
#include "charts/vega_chart_renderer.h"
#include <QRegularExpression>
#include <QFileDialog>
#include <QFileSystemModel>
#include <QSortFilterProxyModel>
#include <QTreeView>
#include <QHeaderView>
#include <QDateTime>
#include <QFileInfo>
#include <QHash>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QMenuBar>
#include <QMessageBox>
#include <QScreen>
#include <QShortcut>
#include <QSplitter>
#include <QStatusBar>
#include <QTextBrowser>
#include <QToolBar>
#include <QToolButton>
#include <QDialog>
#include <QDialogButtonBox>
#include <QPainter>
#include <QLineF>
#include <QPainterPath>
#include <QLinearGradient>
#include <QMimeData>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QDesktopServices>
#include <QUrl>
#include <Qsci/qsciscintilla.h>
#include "shortcut_hints.h"
#include "typing_composer.h"
#include "typing_flush.h"
#include "typing_auto.h"
#include "typing_schemes.h"
#include "ui_language.h"
#include "np_a11y.h"
#include "ui_retranslate.h"

// macOS truncates the titles of 14 top-level menus, so there the menu bar
// is File | Edit | Search | View | Tools | Format | Settings | Window | Help:
// Encoding and Language move under Format, and Utilities, Plugins, Macro
// and Run under Tools. Each menu is built the same way in both layouts;
// only its parent differs. NOTEPATRA_TEST_COMPACT_MENUBAR=1/0 picks a
// layout on any platform for tests.
static bool compactMenuBar() {
    const QByteArray forced = qgetenv("NOTEPATRA_TEST_COMPACT_MENUBAR");
    if (!forced.isEmpty()) return forced != "0";
#ifdef Q_OS_MACOS
    return true;
#else
    return false;
#endif
}

// The feature toolbar and the Welcome cards trigger menu actions. They find
// them by a stable key stored on the action, never by the menu text, which is
// translated.
static const char kFeatureActionProp[] = "npFeatureAction";

// A tool tab's stable key: TabManager::applyToolAccents() picks the tab's
// accent colour from it instead of from the (translated) tab title. The value
// is the English title, so every tool keeps exactly the colour it had.
static const char kToolKeyProp[] = "npToolKey";

// A tab titled from data ("Diff · a.txt"): MCP reads the English title while
// the tab still shows the localized one it was opened with.
static const char kWireTitleProp[] = "npWireTitle";
static const char kShownTitleProp[] = "npShownTitle";
static void setWireTitle(QWidget *w, const QString &wire, const QString &shown) {
    w->setProperty(kWireTitleProp, wire);
    w->setProperty(kShownTitleProp, shown);
}

static QAction *findFeatureAction(QObject *root, const QString &key) {
    for (QAction *action : root->findChildren<QAction *>()) {
        if (action && action->property(kFeatureActionProp).toString() == key) return action;
    }
    return nullptr;
}

// Widget property holding a tab's MCP tab_id (stamped lazily by host.tabId).
// A tab whose widget is rebuilt in place must carry it to the new widget.
static const char kMcpTabIdProp[] = "npMcpTabId";

// v0.1.119 — inject plain text as escaped <p> paragraphs into a Noter note's
// HTML body (used by the MCP create_note / append_note verbs). Insertion is
// before </main> (the notes-body region), else before </body>. Text is
// HTML-escaped and split per line so NotesStorage::saveNote's validate-body
// (QXmlStreamReader) always sees well-formed markup — no bare entities.
static QString mcpInjectNoteBody(QString html, const QString &text) {
    if (text.isEmpty()) return html;
    QString block;
    const QStringList lines = text.split(QLatin1Char('\n'));
    for (const QString &raw : lines) {
        QString e = raw;
        e.replace(QLatin1Char('&'), QLatin1String("&amp;"));
        e.replace(QLatin1Char('<'), QLatin1String("&lt;"));
        e.replace(QLatin1Char('>'), QLatin1String("&gt;"));
        block += QStringLiteral("<p class=\"p\">%1</p>").arg(e);
    }
    int at = html.lastIndexOf(QStringLiteral("</main>"), -1, Qt::CaseInsensitive);
    if (at < 0)
        at = html.lastIndexOf(QStringLiteral("</body>"), -1, Qt::CaseInsensitive);
    if (at < 0) return html + block;
    html.insert(at, block);
    return html;
}

#ifdef NOTEPATRA_WITH_WEBENGINE
// MCP render_chart/export_chart accept either a Vega-Lite v5 spec or the
// simplified {type,x,y,data} form; translate the latter. Empty result + *err
// on an unsupported/malformed simplified spec.
static QJsonObject mcpChartToVegaLite(const QJsonObject &spec, QString *err) {
    const bool isVegaLite = spec.contains(QLatin1String("mark")) ||
                            spec.contains(QLatin1String("$schema")) ||
                            spec.contains(QLatin1String("encoding"));
    if (isVegaLite) return spec;
    QString terr;
    const QJsonObject vl = ChartSpecToVega::translate(
        spec, ChartSpecToVega::Theme{false, QStringLiteral("Light")}, &terr);
    if (vl.isEmpty() && err)
        *err = terr.isEmpty() ? QStringLiteral("unsupported chart spec") : terr;
    return vl;
}
#endif

// SSOT for the Language surface: the menu, MCP set_language resolution, and
// list_languages all read these lists — add a language in ONE place.
static const QStringList &commonLanguageTokens() {
    static const QStringList list = {
        QStringLiteral("Bash"), QStringLiteral("C"), QStringLiteral("C#"),
        QStringLiteral("C++"), QStringLiteral("CSS"), QStringLiteral("HTML"),
        QStringLiteral("Java"), QStringLiteral("JavaScript"),
        QStringLiteral("JSON"), QStringLiteral("Lua"),
        QStringLiteral("Markdown"), QStringLiteral("Perl"),
        QStringLiteral("Python"), QStringLiteral("Ruby"),
        QStringLiteral("SQL"), QStringLiteral("XML"), QStringLiteral("YAML")};
    return list;
}

static const QStringList &moreLanguageTokens() {
    static const QStringList list = [] {
        QStringList l = {
            QStringLiteral("ASM"), QStringLiteral("Apex"), QStringLiteral("AVS"),
            QStringLiteral("Batch"), QStringLiteral("BibTeX"),
            QStringLiteral("CMake"), QStringLiteral("CoffeeScript"),
            QStringLiteral("Crystal"), QStringLiteral("Cython"),
            QStringLiteral("D"), QStringLiteral("Dart"), QStringLiteral("Diff"),
            QStringLiteral("Dockerfile"), QStringLiteral("DotEnv"),
            QStringLiteral("Elixir"), QStringLiteral("F#"), QStringLiteral("Fish"),
            QStringLiteral("Fortran"), QStringLiteral("Fortran77"),
            QStringLiteral("GDScript"), QStringLiteral("Gitignore"),
            QStringLiteral("Go"), QStringLiteral("GraphQL"), QStringLiteral("Groovy"),
            QStringLiteral("Hack"), QStringLiteral("HCL"), QStringLiteral("IDL"),
            QStringLiteral("IntelHex"), QStringLiteral("Jinja"),
            QStringLiteral("JSON5"), QStringLiteral("Julia"),
            QStringLiteral("Kotlin"), QStringLiteral("Liquid"),
            QStringLiteral("Makefile"), QStringLiteral("MASM"),
            QStringLiteral("Matlab"), QStringLiteral("Mojo"),
            QStringLiteral("NASM"), QStringLiteral("Nim"), QStringLiteral("Nushell"),
            QStringLiteral("Octave"), QStringLiteral("Pascal"), QStringLiteral("PO"),
            QStringLiteral("PostScript"), QStringLiteral("POV"),
            QStringLiteral("PowerShell"), QStringLiteral("Properties"),
            QStringLiteral("Protobuf"), QStringLiteral("R"), QStringLiteral("Rust"),
            QStringLiteral("Scala"), QStringLiteral("Solidity"),
            QStringLiteral("Spice"), QStringLiteral("SRecord"),
            QStringLiteral("Swift"), QStringLiteral("TCL"), QStringLiteral("TeX"),
            QStringLiteral("Thrift"), QStringLiteral("TOML"), QStringLiteral("Twig"),
            QStringLiteral("TypeScript"), QStringLiteral("Vala"),
            QStringLiteral("Verilog"), QStringLiteral("VHDL"), QStringLiteral("Zig")};
        l.sort(Qt::CaseInsensitive);
        return l;
    }();
    return list;
}

static const QStringList &allKnownLanguageTokens() {
    static const QStringList list = QStringList()
        << QStringLiteral("Plain Text") << commonLanguageTokens()
        << moreLanguageTokens();
    return list;
}

// Canonicalizes an agent-supplied language token; "" when unknown.
static QString resolveLanguageToken(const QString &input) {
    const QString token = input.trimmed();
    if (token.isEmpty()) return QString();
    // (a) exact factory success — accepts every token the menu can set.
    if (QsciLexer *probe = createLexerForLanguage(token, nullptr)) {
        delete probe;
        return token;
    }
    // (b) case-insensitive match against the canonical set.
    for (const QString &l : allKnownLanguageTokens())
        if (l.compare(token, Qt::CaseInsensitive) == 0) return l;
    // (c) common agent aliases.
    static const QHash<QString, QString> aliases = {
        {QStringLiteral("python"), QStringLiteral("Python")},
        {QStringLiteral("py"), QStringLiteral("Python")},
        {QStringLiteral("js"), QStringLiteral("JavaScript")},
        {QStringLiteral("ts"), QStringLiteral("TypeScript")},
        {QStringLiteral("cpp"), QStringLiteral("C++")},
        {QStringLiteral("c++"), QStringLiteral("C++")},
        {QStringLiteral("csharp"), QStringLiteral("C#")},
        {QStringLiteral("c#"), QStringLiteral("C#")},
        {QStringLiteral("sh"), QStringLiteral("Bash")},
        {QStringLiteral("shell"), QStringLiteral("Bash")},
        {QStringLiteral("bash"), QStringLiteral("Bash")},
        {QStringLiteral("yml"), QStringLiteral("YAML")},
        {QStringLiteral("yaml"), QStringLiteral("YAML")},
        {QStringLiteral("md"), QStringLiteral("Markdown")},
        {QStringLiteral("golang"), QStringLiteral("Go")},
        {QStringLiteral("go"), QStringLiteral("Go")},
        {QStringLiteral("rs"), QStringLiteral("Rust")},
        {QStringLiteral("rb"), QStringLiteral("Ruby")},
        {QStringLiteral("kt"), QStringLiteral("Kotlin")}};
    return aliases.value(token.toLower());
}

static void drawAiFeatureGlyph(QPainter &painter, const QRectF &rect) {
    painter.setPen(QPen(Qt::white, 1.8, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    painter.setBrush(Qt::NoBrush);

    QRectF bubble(rect.left() + 4.5, rect.top() + 6.0, rect.width() - 10.0, rect.height() - 13.0);
    QPainterPath bubblePath;
    bubblePath.addRoundedRect(bubble, 6.0, 6.0);
    bubblePath.moveTo(bubble.left() + 10.0, bubble.bottom());
    bubblePath.lineTo(bubble.left() + 13.0, bubble.bottom() + 4.0);
    bubblePath.lineTo(bubble.left() + 17.0, bubble.bottom() - 0.2);
    painter.drawPath(bubblePath);

    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor("#DDF5FF"));
    for (int i = 0; i < 3; ++i)
        painter.drawEllipse(QPointF(bubble.left() + 8.5 + i * 5.0, bubble.center().y()), 1.5, 1.5);

    painter.setBrush(QColor("#F6D26B"));
    QPainterPath spark;
    spark.moveTo(rect.right() - 8.0, rect.top() + 5.0);
    spark.lineTo(rect.right() - 6.4, rect.top() + 8.2);
    spark.lineTo(rect.right() - 3.3, rect.top() + 9.2);
    spark.lineTo(rect.right() - 6.1, rect.top() + 10.9);
    spark.lineTo(rect.right() - 6.8, rect.top() + 14.1);
    spark.lineTo(rect.right() - 8.9, rect.top() + 11.5);
    spark.lineTo(rect.right() - 12.1, rect.top() + 12.1);
    spark.lineTo(rect.right() - 10.4, rect.top() + 9.3);
    spark.lineTo(rect.right() - 11.9, rect.top() + 6.5);
    spark.lineTo(rect.right() - 8.8, rect.top() + 7.3);
    spark.closeSubpath();
    painter.drawPath(spark);
}

static void drawSearchFeatureGlyph(QPainter &painter, const QRectF &rect) {
    // Magnifying-glass icon for the Project Search toolbar button.
    // Circle lens in the upper-left, diagonal handle extending to the
    // bottom-right. White stroke on the feature's accent-coloured tile.
    //
    // v0.1.54 — pulled the lens 4 % toward centre (0.40 → 0.44) and shrank
    // the radius from 0.28 to 0.25 to keep the stroke clear of the
    // rounded-square's corner curve at every DPI. Pre-fix the lens's
    // top-left stroke pixel sat at logical (3.6, 3.6) which is only 0.36
    // logical px inside the rounded corner — at 150 % DPI antialiasing
    // smeared the corner curve and the lens stroke into the same physical
    // pixel and the lens read as "clipped at the top". With the new
    // values the lens stroke sits ≥ 1.5 logical px inside the corner —
    // crisp on every monitor.
    painter.setPen(QPen(Qt::white, 2.0, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    painter.setBrush(Qt::NoBrush);

    const qreal r = rect.width() * 0.25;
    const QPointF center(rect.left() + rect.width() * 0.44,
                         rect.top()  + rect.height() * 0.44);
    painter.drawEllipse(center, r, r);

    // Handle: 45° line from lens edge to rect corner.
    const QPointF edge(center.x() + r * 0.707, center.y() + r * 0.707);
    const QPointF tip (rect.right() - 5.0,     rect.bottom() - 5.0);
    painter.drawLine(edge, tip);
}

static void drawTerminalFeatureGlyph(QPainter &painter, const QRectF &rect) {
    painter.setPen(QPen(Qt::white, 1.6, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    painter.setBrush(Qt::NoBrush);

    QRectF screen(rect.left() + 4.0, rect.top() + 5.5, rect.width() - 8.0, rect.height() - 11.0);
    painter.drawRoundedRect(screen, 4.0, 4.0);
    painter.drawLine(QPointF(screen.left() + 4.0, screen.top() + 8.0),
                     QPointF(screen.left() + 8.0, screen.top() + 11.5));
    painter.drawLine(QPointF(screen.left() + 4.0, screen.top() + 15.0),
                     QPointF(screen.left() + 8.0, screen.top() + 11.5));
    painter.drawLine(QPointF(screen.left() + 11.5, screen.top() + 16.0),
                     QPointF(screen.left() + 18.5, screen.top() + 16.0));
}

static void drawCompareFeatureGlyph(QPainter &painter, const QRectF &rect) {
    QRectF leftDoc(rect.left() + 4.5, rect.top() + 5.5, rect.width() / 2.0 - 3.5, rect.height() - 11.0);
    QRectF rightDoc(rect.center().x() + 0.5, rect.top() + 5.5, rect.width() / 2.0 - 5.0, rect.height() - 11.0);

    painter.setPen(QPen(Qt::white, 1.3, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    painter.setBrush(QColor(255, 255, 255, 28));
    painter.drawRoundedRect(leftDoc, 3.5, 3.5);
    painter.drawRoundedRect(rightDoc, 3.5, 3.5);

    painter.setPen(QPen(QColor("#F48771"), 1.6, Qt::SolidLine, Qt::RoundCap));
    painter.drawLine(QPointF(leftDoc.left() + 3.5, leftDoc.top() + 8.0),
                     QPointF(leftDoc.right() - 3.5, leftDoc.top() + 8.0));
    painter.drawLine(QPointF(leftDoc.left() + 3.5, leftDoc.top() + 13.0),
                     QPointF(leftDoc.right() - 7.0, leftDoc.top() + 13.0));

    painter.setPen(QPen(QColor("#7DDA99"), 1.6, Qt::SolidLine, Qt::RoundCap));
    painter.drawLine(QPointF(rightDoc.left() + 3.5, rightDoc.top() + 8.0),
                     QPointF(rightDoc.right() - 6.5, rightDoc.top() + 8.0));
    painter.drawLine(QPointF(rightDoc.left() + 3.5, rightDoc.top() + 16.0),
                     QPointF(rightDoc.right() - 3.5, rightDoc.top() + 16.0));

    painter.setPen(QPen(QColor("#F7D774"), 1.6));
    painter.drawLine(QPointF(rect.center().x(), rect.top() + 6.0),
                     QPointF(rect.center().x(), rect.bottom() - 6.0));
}

static void drawJsonFeatureGlyph(QPainter &painter, const QRectF &rect) {
    painter.setPen(QPen(Qt::white, 1.6, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    painter.setBrush(Qt::NoBrush);
    painter.drawLine(QPointF(rect.left() + 10.0, rect.top() + 7.0), QPointF(rect.left() + 7.5, rect.top() + 10.0));
    painter.drawLine(QPointF(rect.left() + 7.5, rect.top() + 10.0), QPointF(rect.left() + 10.0, rect.top() + 13.0));
    painter.drawLine(QPointF(rect.left() + 10.0, rect.top() + 13.0), QPointF(rect.left() + 7.5, rect.top() + 16.0));
    painter.drawLine(QPointF(rect.left() + 7.5, rect.top() + 16.0), QPointF(rect.left() + 10.0, rect.top() + 19.0));

    painter.drawLine(QPointF(rect.right() - 10.0, rect.top() + 7.0), QPointF(rect.right() - 7.5, rect.top() + 10.0));
    painter.drawLine(QPointF(rect.right() - 7.5, rect.top() + 10.0), QPointF(rect.right() - 10.0, rect.top() + 13.0));
    painter.drawLine(QPointF(rect.right() - 10.0, rect.top() + 13.0), QPointF(rect.right() - 7.5, rect.top() + 16.0));
    painter.drawLine(QPointF(rect.right() - 7.5, rect.top() + 16.0), QPointF(rect.right() - 10.0, rect.top() + 19.0));

    painter.setPen(QPen(QColor("#D6ECFF"), 1.4, Qt::SolidLine, Qt::RoundCap));
    painter.drawLine(QPointF(rect.center().x() - 1.5, rect.top() + 8.5),
                     QPointF(rect.center().x() - 1.5, rect.bottom() - 8.0));
    painter.drawLine(QPointF(rect.center().x() - 1.5, rect.top() + 8.5),
                     QPointF(rect.center().x() + 6.0, rect.top() + 8.5));
    painter.drawLine(QPointF(rect.center().x() - 1.5, rect.center().y()),
                     QPointF(rect.center().x() + 7.0, rect.center().y()));
    painter.drawLine(QPointF(rect.center().x() - 1.5, rect.bottom() - 8.0),
                     QPointF(rect.center().x() + 5.0, rect.bottom() - 8.0));

    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor("#AEE3FF"));
    painter.drawEllipse(QPointF(rect.center().x() - 1.5, rect.top() + 8.5), 1.9, 1.9);
    painter.setBrush(QColor("#7FDBB6"));
    painter.drawEllipse(QPointF(rect.center().x() + 7.5, rect.top() + 8.5), 1.9, 1.9);
    painter.setBrush(QColor("#F7D774"));
    painter.drawEllipse(QPointF(rect.center().x() + 8.5, rect.center().y()), 1.9, 1.9);
    painter.setBrush(QColor("#F7A08A"));
    painter.drawEllipse(QPointF(rect.center().x() + 5.5, rect.bottom() - 8.0), 1.9, 1.9);
}

static void drawHtmlFeatureGlyph(QPainter &painter, const QRectF &rect) {
    painter.setPen(QPen(Qt::white, 2.0, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    painter.setBrush(Qt::NoBrush);
    painter.drawLine(QPointF(rect.left() + 9.0, rect.center().y()),
                     QPointF(rect.left() + 13.0, rect.top() + 9.0));
    painter.drawLine(QPointF(rect.left() + 9.0, rect.center().y()),
                     QPointF(rect.left() + 13.0, rect.bottom() - 9.0));
    painter.drawLine(QPointF(rect.right() - 9.0, rect.center().y()),
                     QPointF(rect.right() - 13.0, rect.top() + 9.0));
    painter.drawLine(QPointF(rect.right() - 9.0, rect.center().y()),
                     QPointF(rect.right() - 13.0, rect.bottom() - 9.0));
    painter.setPen(QPen(QColor("#FFD48A"), 1.8, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    painter.drawLine(QPointF(rect.center().x() + 2.0, rect.top() + 8.5),
                     QPointF(rect.center().x() - 1.0, rect.bottom() - 8.5));
}

static void drawSqlFeatureGlyph(QPainter &painter, const QRectF &rect) {
    painter.setPen(QPen(Qt::white, 1.5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    painter.setBrush(QColor(255, 255, 255, 24));

    QRectF body(rect.left() + 7.0, rect.top() + 8.0, rect.width() - 14.0, rect.height() - 14.0);
    QRectF topOval(body.left(), body.top() - 2.5, body.width(), 7.0);
    QRectF midOval(body.left(), body.center().y() - 2.0, body.width(), 7.0);
    QRectF bottomOval(body.left(), body.bottom() - 4.0, body.width(), 7.0);

    painter.drawEllipse(topOval);
    painter.drawLine(QPointF(body.left(), topOval.center().y()),
                     QPointF(body.left(), bottomOval.center().y()));
    painter.drawLine(QPointF(body.right(), topOval.center().y()),
                     QPointF(body.right(), bottomOval.center().y()));
    painter.drawArc(midOval, 0, 180 * 16);
    painter.drawEllipse(bottomOval);
}

static void drawBracketsFeatureGlyph(QPainter &painter, const QRectF &rect) {
    painter.setPen(QPen(Qt::white, 1.9, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    painter.setBrush(Qt::NoBrush);

    painter.drawLine(QPointF(rect.left() + 10.0, rect.top() + 7.5), QPointF(rect.left() + 6.5, rect.top() + 7.5));
    painter.drawLine(QPointF(rect.left() + 6.5, rect.top() + 7.5), QPointF(rect.left() + 6.5, rect.bottom() - 7.5));
    painter.drawLine(QPointF(rect.left() + 6.5, rect.bottom() - 7.5), QPointF(rect.left() + 10.0, rect.bottom() - 7.5));

    painter.drawLine(QPointF(rect.right() - 10.0, rect.top() + 7.5), QPointF(rect.right() - 6.5, rect.top() + 7.5));
    painter.drawLine(QPointF(rect.right() - 6.5, rect.top() + 7.5), QPointF(rect.right() - 6.5, rect.bottom() - 7.5));
    painter.drawLine(QPointF(rect.right() - 6.5, rect.bottom() - 7.5), QPointF(rect.right() - 10.0, rect.bottom() - 7.5));

    painter.setBrush(QColor("#F6D26B"));
    painter.setPen(Qt::NoPen);
    painter.drawRoundedRect(QRectF(rect.center().x() - 4.0, rect.center().y() - 4.0, 8.0, 8.0), 2.0, 2.0);
}

static void drawRestFeatureGlyph(QPainter &painter, const QRectF &rect) {
    painter.setPen(QPen(Qt::white, 1.7, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    painter.setBrush(Qt::NoBrush);

    painter.drawLine(QPointF(rect.left() + 8.0, rect.top() + 10.0),
                     QPointF(rect.right() - 10.0, rect.top() + 10.0));
    painter.drawLine(QPointF(rect.right() - 13.5, rect.top() + 7.0),
                     QPointF(rect.right() - 9.5, rect.top() + 10.0));
    painter.drawLine(QPointF(rect.right() - 13.5, rect.top() + 13.0),
                     QPointF(rect.right() - 9.5, rect.top() + 10.0));

    painter.drawLine(QPointF(rect.right() - 8.0, rect.bottom() - 10.0),
                     QPointF(rect.left() + 10.0, rect.bottom() - 10.0));
    painter.drawLine(QPointF(rect.left() + 13.5, rect.bottom() - 13.0),
                     QPointF(rect.left() + 9.5, rect.bottom() - 10.0));
    painter.drawLine(QPointF(rect.left() + 13.5, rect.bottom() - 7.0),
                     QPointF(rect.left() + 9.5, rect.bottom() - 10.0));

    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor("#D4F7FF"));
    painter.drawEllipse(QPointF(rect.left() + 7.0, rect.top() + 10.0), 2.1, 2.1);
    painter.drawEllipse(QPointF(rect.right() - 7.0, rect.bottom() - 10.0), 2.1, 2.1);
}

// Noter — pad with folded corner + 3 ruled lines + accent action-bullet.
// Reads as "meeting notes with a todo" without resorting to emoji.
static void drawNoterFeatureGlyph(QPainter &painter, const QRectF &rect) {
    painter.setPen(QPen(Qt::white, 1.7, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    painter.setBrush(Qt::NoBrush);

    const qreal pad = 7.0;
    const qreal foldSize = 5.0;

    // Page outline with folded top-right corner.
    QPainterPath page;
    page.moveTo(rect.left() + pad, rect.top() + pad);
    page.lineTo(rect.right() - pad - foldSize, rect.top() + pad);
    page.lineTo(rect.right() - pad, rect.top() + pad + foldSize);
    page.lineTo(rect.right() - pad, rect.bottom() - pad);
    page.lineTo(rect.left() + pad, rect.bottom() - pad);
    page.closeSubpath();
    painter.drawPath(page);

    // Folded-corner notch.
    painter.drawLine(QPointF(rect.right() - pad - foldSize, rect.top() + pad),
                     QPointF(rect.right() - pad - foldSize, rect.top() + pad + foldSize));
    painter.drawLine(QPointF(rect.right() - pad - foldSize, rect.top() + pad + foldSize),
                     QPointF(rect.right() - pad, rect.top() + pad + foldSize));

    // Three ruled lines suggesting note content.
    const qreal lineX1 = rect.left() + pad + 4.0;
    const qreal lineX2 = rect.right() - pad - 3.0;
    const qreal y0 = rect.top() + pad + foldSize + 4.0;
    const qreal step = 4.5;

    painter.drawLine(QPointF(lineX1, y0),            QPointF(lineX2 - 5, y0));
    painter.drawLine(QPointF(lineX1, y0 + step),     QPointF(lineX2,     y0 + step));
    painter.drawLine(QPointF(lineX1, y0 + 2 * step), QPointF(lineX2 - 9, y0 + 2 * step));

    // Action-item bullet — small peach dot at the start of one line.
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor("#FFE4D6"));
    painter.drawEllipse(QPointF(rect.left() + pad + 1.8, y0 + 2 * step), 1.6, 1.6);
}

static void drawGitFeatureGlyph(QPainter &painter, const QRectF &rect) {
    // A Notepatra leaf whose midrib is the main line of commits, with one
    // branch vein: the brand leaf, read as a version graph.
    const qreal ox = rect.left() - 1.0, oy = rect.top() - 1.0;
    auto at = [ox, oy](qreal x, qreal y) { return QPointF(ox + x, oy + y); };

    QPainterPath leaf(at(16.0, 4.2));
    leaf.cubicTo(at(18.2, 8.4), at(25.6, 10.0), at(25.6, 16.0));
    leaf.cubicTo(at(25.6, 22.6), at(20.0, 24.2), at(16.0, 23.6));
    leaf.cubicTo(at(12.0, 24.2), at(6.4, 22.6), at(6.4, 16.0));
    leaf.cubicTo(at(6.4, 10.0), at(13.8, 8.4), at(16.0, 4.2));

    painter.setBrush(Qt::NoBrush);
    painter.setPen(QPen(Qt::white, 1.4, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    painter.drawPath(leaf);
    painter.drawLine(at(16.0, 23.6), at(16.0, 28.0));  // stem

    painter.setPen(QPen(Qt::white, 1.5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    painter.drawLine(at(16.0, 23.6), at(16.0, 8.5));   // midrib: the main line
    QPainterPath branch(at(16.0, 19.0));
    branch.cubicTo(at(16.0, 16.5), at(20.5, 15.5), at(20.5, 12.5));
    painter.drawPath(branch);

    const QColor hole = notepatraToolAccent(QStringLiteral("Git")).darker(115);
    painter.setPen(Qt::NoPen);
    for (const QPointF &c : {at(16.0, 19.0), at(16.0, 13.5), at(20.5, 12.5)}) {
        painter.setBrush(Qt::white);
        painter.drawEllipse(c, 2.0, 2.0);
        painter.setBrush(hole);
        painter.drawEllipse(c, 0.9, 0.9);
    }
}

static void drawDiagramFeatureGlyph(QPainter &painter, const QRectF &rect) {
    // Two nodes joined by an arrow — a mini flowchart for the .npd diagram tool.
    QRectF nodeA(rect.left() + 3.5, rect.top() + 4.5, 12.0, 8.5);
    QRectF nodeB(rect.right() - 15.5, rect.bottom() - 13.0, 12.0, 8.5);

    painter.setPen(QPen(Qt::white, 1.3, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    painter.setBrush(QColor(255, 255, 255, 32));
    painter.drawRoundedRect(nodeA, 2.4, 2.4);
    painter.drawRoundedRect(nodeB, 2.4, 2.4);

    const QPointF from(nodeA.center().x() + 2.0, nodeA.bottom());
    const QPointF to(nodeB.center().x() - 2.0, nodeB.top());
    painter.setPen(QPen(Qt::white, 1.4, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    painter.drawLine(from, to);

    // Arrowhead at the target end (unit vector via QLineF — no <cmath> needed).
    const QLineF u = QLineF(from, to).unitVector();
    const qreal ux = u.dx(), uy = u.dy();
    const qreal nx = -uy, ny = ux;
    const qreal a = 4.0, w = 2.6;
    const QPointF base(to.x() - ux * a, to.y() - uy * a);
    QPainterPath head;
    head.moveTo(to);
    head.lineTo(base.x() + nx * w, base.y() + ny * w);
    head.lineTo(base.x() - nx * w, base.y() - ny * w);
    head.closeSubpath();
    painter.setPen(Qt::NoPen);
    painter.setBrush(Qt::white);
    painter.drawPath(head);
}

static void drawPasswordFeatureGlyph(QPainter &painter, const QRectF &rect) {
    // A padlock: shackle arc above a rounded body with a keyhole. Drawn
    // with primitives, never an emoji codepoint — an emoji glyph tofus on
    // any Linux box without a colour-emoji font.
    const qreal cx = rect.center().x();
    const QRectF body(cx - 8.0, rect.center().y() - 2.0, 16.0, 12.5);

    // Shackle — a half-ring whose ends meet the top of the body.
    QRectF shackle(cx - 5.2, body.top() - 9.0, 10.4, 13.0);
    painter.setPen(QPen(Qt::white, 2.0, Qt::SolidLine, Qt::RoundCap));
    painter.setBrush(Qt::NoBrush);
    painter.drawArc(shackle, 0 * 16, 180 * 16);

    painter.setPen(QPen(Qt::white, 1.4, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    painter.setBrush(QColor(255, 255, 255, 40));
    painter.drawRoundedRect(body, 2.6, 2.6);

    // Keyhole — a dot with a short stem, so the lock reads at 16 px too.
    painter.setPen(Qt::NoPen);
    painter.setBrush(Qt::white);
    painter.drawEllipse(QPointF(cx, body.center().y() - 1.4), 1.8, 1.8);
    painter.setPen(QPen(Qt::white, 1.6, Qt::SolidLine, Qt::RoundCap));
    painter.drawLine(QPointF(cx, body.center().y() - 0.4),
                     QPointF(cx, body.center().y() + 3.0));
}

static void drawPreviewFeatureGlyph(QPainter &painter, const QRectF &rect) {
    // An eye: almond outline, iris ring, solid pupil.
    const QPointF c = rect.center();
    QPainterPath eye;
    eye.moveTo(c.x() - 10.0, c.y());
    eye.quadTo(c.x(), c.y() - 9.5, c.x() + 10.0, c.y());
    eye.quadTo(c.x(), c.y() + 9.5, c.x() - 10.0, c.y());
    painter.setPen(QPen(Qt::white, 1.6, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    painter.setBrush(QColor(255, 255, 255, 40));
    painter.drawPath(eye);
    painter.setBrush(Qt::NoBrush);
    painter.drawEllipse(c, 3.6, 3.6);
    painter.setPen(Qt::NoPen);
    painter.setBrush(Qt::white);
    painter.drawEllipse(c, 1.6, 1.6);
}

static QIcon makeFeatureIcon(const QColor &base, const QString &iconKind, const QString &glyph = QString()) {
    // v0.1.51 — paint at native device-pixel resolution so the toolbar
    // icons stay crisp on Windows 150 % display zoom and other fractional
    // / Retina configurations. Pre-fix the icon was always rasterized
    // into a 32×32 pixmap, then bilinear-scaled by Qt to ~48 device px
    // at 150 %, which produced the pixelation the user reported. Now we:
    //
    //   1. Multiply backing-store size by `devicePixelRatio()` so the
    //      pixmap holds enough pixels for the actual display density.
    //   2. Tag the pixmap with `setDevicePixelRatio(dpr)` so Qt treats
    //      it as logical 32×32 (and doesn't re-scale it again on draw).
    //
    // A QPainter on that pixmap already maps logical to device pixels
    // (it scales by the pixmap's ratio itself), so the drawXxxFeatureGlyph()
    // helpers draw in logical 32-px coordinates and come out at the full
    // density. Scaling the painter by `dpr` again drew the icon at dpr²:
    // at 2× only its top-left quarter fitted, so every toolbar icon looked
    // cut off. AA_UseHighDpiPixmaps from main.cpp tells Qt to use the
    // result without any further scaling.
    const qreal dpr = qApp ? qApp->devicePixelRatio() : 1.0;
    const int   nat = static_cast<int>(32 * dpr + 0.5);  // device-px backing
    QPixmap pixmap(nat, nat);
    pixmap.setDevicePixelRatio(dpr);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setRenderHint(QPainter::SmoothPixmapTransform);

    QRect rect = QRect(0, 0, 32, 32).adjusted(1, 1, -1, -1);
    QLinearGradient gradient(rect.topLeft(), rect.bottomRight());
    gradient.setColorAt(0.0, base.lighter(125));
    gradient.setColorAt(1.0, base.darker(110));

    painter.setPen(QPen(base.darker(160), 1));
    painter.setBrush(gradient);
    painter.drawRoundedRect(rect, 8, 8);

    if (iconKind == "ai") {
        drawAiFeatureGlyph(painter, rect);
    } else if (iconKind == "search") {
        drawSearchFeatureGlyph(painter, rect);
    } else if (iconKind == "terminal") {
        drawTerminalFeatureGlyph(painter, rect);
    } else if (iconKind == "compare") {
        drawCompareFeatureGlyph(painter, rect);
    } else if (iconKind == "json") {
        drawJsonFeatureGlyph(painter, rect);
    } else if (iconKind == "html") {
        drawHtmlFeatureGlyph(painter, rect);
    } else if (iconKind == "sql") {
        drawSqlFeatureGlyph(painter, rect);
    } else if (iconKind == "brackets") {
        drawBracketsFeatureGlyph(painter, rect);
    } else if (iconKind == "rest") {
        drawRestFeatureGlyph(painter, rect);
    } else if (iconKind == "noter") {
        drawNoterFeatureGlyph(painter, rect);
    } else if (iconKind == "git") {
        drawGitFeatureGlyph(painter, rect);
    } else if (iconKind == "diagram") {
        drawDiagramFeatureGlyph(painter, rect);
    } else if (iconKind == "password") {
        drawPasswordFeatureGlyph(painter, rect);
    } else if (iconKind == "preview") {
        drawPreviewFeatureGlyph(painter, rect);
    } else {
        QFont font = notepatraCodeFont(glyph.size() > 2 ? 8 : 10, QFont::Bold);
        painter.setFont(font);
        painter.setPen(Qt::white);
        painter.drawText(rect, Qt::AlignCenter, glyph);
    }

    return QIcon(pixmap);
}

static void addFeatureShortcut(QToolBar *toolbar, QAction *action,
                               const QColor &base, const QString &iconKind,
                               const QString &label, const QString &tooltip = QString(),
                               bool showCheckedState = false) {
    if (!toolbar || !action) return;

    auto *button = new QToolButton;
    button->setObjectName("featureShortcutButton");
    button->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    button->setAutoRaise(true);
    button->setCursor(Qt::PointingHandCursor);
    button->setIcon(makeFeatureIcon(base, iconKind));
    button->setIconSize(QSize(32, 32));
    button->setText(label);
    button->setToolTip(tooltip.isEmpty() ? action->text() : tooltip);
    button->setMinimumSize(78, 60);

    QObject::connect(button, &QToolButton::clicked, action, &QAction::trigger);

    // v0.1.70 — only the AI Assistant button reflects its action's checked
    // state visually (ON/OFF toggle). Other tools (Terminal, JSON, etc.)
    // have checkable actions internally (so the View menu shows a check
    // when their tab is open) but the user wants the toolbar buttons to
    // stay plain trigger-style. Pass showCheckedState=true to opt in.
    if (showCheckedState && action->isCheckable()) {
        button->setCheckable(true);
        button->setChecked(action->isChecked());
        QObject::connect(action, &QAction::toggled, button, &QToolButton::setChecked);
    }

    toolbar->addWidget(button);
}

static QString featureGuideHtml() {
    // Page head and tail: markup and CSS only, nothing to translate.
    const QString head = QStringLiteral(R"HTML(
<html>
<head>
<style>
body { font-family: %1; line-height: 1.45; color: #d4d4d4; background: #1e1e1e; }
h1 { color: #4ec9b0; margin: 0 0 12px 0; font-size: 24px; }
h2 { color: #7ec8ff; margin: 18px 0 6px 0; font-size: 18px; }
h3 { color: #f2c14e; margin: 14px 0 4px 0; font-size: 15px; }
p, li { font-size: 13px; }
code, pre { font-family: %2; }
code { background: #252526; color: #f7d774; padding: 1px 4px; border-radius: 4px; }
ul { margin-top: 4px; }
</style>
</head>
<body>
)HTML");
    // The guide text, one translatable message per section; %3..%9 are
    // keyboard shortcuts filled in below.
    const QString body =
        QCoreApplication::translate("MainWindow",
            "<h1>Notepatra Help Guide</h1>\n"
            "<p>Open this guide from the top <b>?</b> menu whenever you need to understand what a built-in tool does or where a feature lives. The icon row exposes the major workflows quickly; the menus expose the rest of the editor.</p>\n"
            "\n")
        + QCoreApplication::translate("MainWindow",
            "<h2>Getting Started</h2>\n"
            "<ul>\n"
            "<li><b>Create and open files:</b> Use <code>Ctrl+N</code>, <code>Ctrl+O</code>, drag and drop, or the File menu.</li>\n"
            "<li><b>Save and restore work:</b> Session restore and crash recovery are built in. Modified files are autosaved to recovery storage.</li>\n"
            "<li><b>Workspace navigation:</b> Open a folder as a workspace and browse files from the sidebar with <code>Ctrl+Shift+E</code>.</li>\n"
            "<li><b>Status bar:</b> The bottom bar shows line, column, language, encoding, EOL mode, line count, length, and word count.</li>\n"
            "<li><b>Where features live:</b> use the icon row for the main built-in tools, the <b>Tools</b> menu for the built-in tools and formatter panels, the <b>Utilities</b> menu for smaller helpers, and the <b>Plugins</b> menu for plugins you install. On macOS, Utilities and Plugins are at the end of the Tools menu.</li>\n"
            "</ul>\n"
            "\n")
        + QCoreApplication::translate("MainWindow",
            "<h2>Core Editing</h2>\n"
            "<ul>\n"
            "<li><b>Syntax highlighting:</b> Use the Language menu or file extension detection. Notepatra supports a broad lexer set including Python, JavaScript, C/C++, Java, SQL, JSON, HTML, CSS, Bash, YAML, Markdown, Lua, and many more.</li>\n"
            "<li><b>Code editing tools:</b> Undo/redo, multi-tab editing, brace matching, bookmarks, line duplication, line moving, comment toggling, whitespace cleanup, EOL conversion, and case conversion are built in.</li>\n"
            "<li><b>Search:</b> Find, replace, regex search, find in files, go to line, bookmark navigation, and results panel navigation are integrated.</li>\n"
            "<li><b>View controls:</b> Word wrap, fold/unfold, whitespace and EOL markers, indent guides, zoom, and full screen are available from the View menu.</li>\n"
            "<li><b>Themes and fonts:</b> switch between Light, Dark, and Monokai from <b>Settings &gt; Theme</b>. The default editor fonts are tuned to be calmer and easier on the eyes across the app.</li>\n"
            "</ul>\n"
            "\n")
        + QCoreApplication::translate("MainWindow",
            "<h2>Built-In Tool Row</h2>\n"
            "<h3>AI Assistant</h3>\n"
            "<ul>\n"
            "<li>Opens as a panel on the right and works with local models (Ollama, llama.cpp) or a cloud backend you add in the AI panel.</li>\n"
            "<li>Use it to explain code, find bugs, refactor, generate tests, add comments, translate, optimize, and draft docs.</li>\n"
            "<li>The paperclip button attaches text files, images, PDFs, and Office documents as extra prompt context.</li>\n"
            "<li>The microphone button supports speech-to-text when local recording and <code>whisper</code> CLI are available.</li>\n"
            "<li>The <code>Reset</code> button clears the visible chat and the assistant session state.</li>\n"
            "<li><b>AI Interaction Log:</b> every request and response to any AI backend — local or cloud, including Noter's Extract — is recorded for 7 days in <b>Tools &gt; AI Interaction Log…</b>, a browsable, credential-scrubbed audit table. It is on by default and can be turned off with <b>Log AI interactions</b> in that window.</li>\n"
            "</ul>\n"
            "\n"
            "<h3>Terminal</h3>\n"
            "<ul>\n"
            "<li>Opens a built-in terminal tab, typically rooted to the current file’s directory.</li>\n"
            "<li>Useful for build commands, git, package managers, and quick shell work.</li>\n"
            "</ul>\n"
            "\n"
            "<h3>Compare</h3>\n"
            "<ul>\n"
            "<li>Open side-by-side file or tab comparisons from the Compare entry.</li>\n"
            "<li>Navigation buttons move between differences, and <code>Recompare</code> recalculates the diff after changes.</li>\n"
            "<li>Modified rows and character-level edits are highlighted separately so you can spot both changed lines and changed characters.</li>\n"
            "<li>Use the lock toggle to unlock the panes, make fixes directly in compare mode, then press <code>Recompare</code>.</li>\n"
            "<li>The overview bar gives you a quick visual map of where differences live across the file pair.</li>\n"
            "</ul>\n"
            "\n"
            "<h3>JSON / HTML / SQL / Brackets</h3>\n"
            "<ul>\n"
            "<li><b>JSON Tools:</b> format, minify, fix malformed JSON, compare before/after output, and optionally use local AI fixing.</li>\n"
            "<li><b>HTML Tools:</b> format and clean up HTML-oriented content in a dedicated tool panel.</li>\n"
            "<li><b>SQL Formatter:</b> uppercase/lowercase SQL formatting and before/after compare support.</li>\n"
            "<li><b>Bracket Tools:</b> bracket matching and structural editing helpers for code cleanup.</li>\n"
            "</ul>\n"
            "\n"
            "<h3>REST and Git</h3>\n"
            "<ul>\n"
            "<li><b>REST Client:</b> in a <code>.http</code> / <code>.rest</code> file, <code>%9</code> (Tools &gt; Send Request) sends the request under the caret; <code>{{variables}}</code>, environments from <code>http-client.env.json</code>, Import cURL / Copy as cURL and a request history.</li>\n"
            "<li><b>Git Integration:</b> inspect repository status, changed files, and work with repository context without leaving the editor.</li>\n"
            "<li><b>Git gutter:</b> modified files show changed-line markers directly in the editor margin.</li>\n"
            "</ul>\n"
            "\n"
            "<h3>Noter</h3>\n"
            "<ul>\n"
            "<li><code>Ctrl+Alt+N</code> (or the icon row, or <b>Tools &gt; Noter — Meeting Thinkpad</b>) toggles Noter: it opens the tab, and pressing it again while the tab is focused closes it. Noter is a two-pane meeting workspace (notes list on the left, editor on the right). Fully local — notes live under <code>~/Documents/Notepatra/Noter/</code>, with no accounts and no bots.</li>\n"
            "<li><b>+ Noter</b> (or <code>Ctrl+Alt+M</code>) creates a note. A small top toolbar inserts <b>Action Items</b> / <b>What I plan</b> / <b>To-dos</b> section headers and checkbox bullets; click a checkbox to mark it done and strike the line through.</li>\n"
            "<li><b>Extract</b> (footer button or <code>Ctrl+Alt+E</code>) runs your configured AI backend over the note and returns a short <b>summary</b> plus <b>action items, decisions, questions and risks</b>. An action that mentions a time (\"ship the build 10am tomorrow\") comes back with that date/time pre-filled.</li>\n"
            "<li><b>Reminders:</b> right-click a note to set a reminder, or schedule action items straight from Extract (each with a calendar + time picker). Every reminder appears in the central <b>Reminders</b> section of the sidebar, grouped <i>Overdue / Today / This week / Later</i> — click to open the note, the pencil to change the time, the ✕ to delete. Desktop notifications fire at the due time whenever Notepatra is running — the Noter tab does not need to be open. Reminders that come due while Notepatra is closed arrive as a single catch-up notification on the next launch. Re-running Extract flags items already scheduled so you don't get duplicates.</li>\n"
            "<li><b>Noter shortcuts</b> (active while the Noter tab has focus): <code>Ctrl+Alt+M</code> new note, <code>Ctrl+Alt+J</code> jump to the note search box (quick-switch between notes), <code>Ctrl+Alt+E</code> Extract, <code>Ctrl+Alt+T</code> jump to the Reminders section in the sidebar, <code>Ctrl+Alt+B</code> show/hide the sidebar, <code>Ctrl+Alt+P</code> pop the current note out into its own window, <code>F4</code> toggle the checkbox on the current line. <code>Ctrl+Alt+N</code> toggles the Noter tab itself from anywhere.</li>\n"
            "</ul>\n"
            "\n"
            "<h3>Password Generator</h3>\n"
            "<ul>\n"
            "<li>The icon row (next to <b>AI</b>) or <b>Tools &gt; Password Generator — Passwords / Passphrases / SSH keys</b> toggles it: pressing it again while the tab is focused closes it. It runs entirely offline — there is no wordlist download, no network call, and no backend.</li>\n"
            "<li><b>Three pages</b>, chosen from the left rail with <code>Alt+1</code>, <code>Alt+2</code> and <code>Alt+3</code>. <i>Password</i> draws single characters from a-z, A-Z, 0-9 and a shell-safe symbol set (quotes, backslash, backtick and pipe are left out so a password survives being pasted into a command line, a YAML file or a connection string); you can add your own characters, exclude the look-alikes <code>0 O 1 l I</code>, and require at least one character from every set. <i>Passphrase</i> joins words from a 2,048-word built-in list, so each word is worth exactly 11 bits.</li>\n"
            "<li><b>SSH key.</b> Generates an OpenSSH pair — Ed25519 (recommended), ECDSA P-256 / P-384, RSA 3072 / 4096, or RSA 2048 (legacy) — with an optional passphrase that encrypts the private key the same way <code>ssh-keygen</code> does. The comment is left <b>empty</b> on purpose: <code>ssh-keygen</code> would put <code>user@host</code> there, which copies your username and machine name into every <code>authorized_keys</code> the key is pasted into. The public line and its SHA256 fingerprint are shown at once; the private key stays hidden until you tick <b>Show private key</b>. <b>Save private key…</b> sets the file to <code>0600</code> before writing, refuses to overwrite, and writes the <code>.pub</code> beside it. Generation happens off the UI thread, so RSA-4096 takes a few seconds without freezing the window.</li>\n"
            "<li><b>The bits figure is the real one.</b> It is the base-2 logarithm of how many distinct values the current settings can produce, not a guess at how complicated the result looks. Ticking <b>At least one from each set</b> makes the number drop slightly — that is correct, because the guarantee rules out every password that misses a set.</li>\n"
            "<li><b>Nothing is stored.</b> The tab is not an editor, so nothing it shows is written to <code>session.json</code>, sent to an AI backend, or readable by a connected MCP client. Nothing reaches the disk unless you choose <b>Save private key…</b>. <b>Copy</b> puts the value on the system clipboard and takes it back after 30 seconds, unless you copied something else in the meantime — that wipe arms for the private key, not for the public one. Use <b>Insert into editor</b> or <b>Open in new tab</b> when you do want it in a file.</li>\n"
            "<li><b>Randomness</b> comes from the operating system's random source through the Rust core, for passwords, passphrases and keys alike.</li>\n"
            "</ul>\n"
            "\n"
            "<h3>Preview Pane</h3>\n"
            "<ul>\n"
            "<li><b>View &gt; Preview Pane</b> (<code>%7</code>, or <b>Preview</b> in the icon row) opens a pane beside the editor that renders the current tab and follows you when you switch tabs.</li>\n"
            "<li><b>Markdown</b> and <b>HTML</b> tabs render live as you type.</li>\n"
            "<li><b>HTML rendering:</b> the Lite edition and every macOS build use basic rendering (older HTML and a small part of CSS, no scripts); the header then says <b>HTML preview (basic)</b>. The Full edition on Linux and Windows uses a browser engine with scripts off and nothing loaded from the network, and falls back to basic rendering for files over about 1.5 MB. A line under the header says which one you are seeing.</li>\n"
            "<li><b>Open in browser</b> in the pane header (HTML tabs only) opens the saved file in your default browser, which shows the real page. It shows the last saved version, so save first; an untitled tab has to be saved before it can be opened.</li>\n"
            "<li><b>Jupyter notebooks</b> (<code>.ipynb</code>) show read-only: markdown and code cells with their saved outputs.</li>\n"
            "<li><b>SQL notebooks:</b> a SQL file split on <code>-- %%</code> lines becomes a list of cells. Pick a saved connection, then press <b>Run</b> on a cell, <b>Run All</b>, or <code>%8</code> in the editor to run the cell at the cursor. Cells run one at a time.</li>\n"
            "</ul>\n"
            "\n"
            "<h3>Data Analyst</h3>\n"
            "<ul>\n"
            "<li>A mode of the AI dock: open the dock (<code>%3</code>) and choose <b>Data</b>. Ask about your data in plain words; the assistant queries CSV files and your saved database connections and draws charts inline in the chat.</li>\n"
            "<li>Data mode needs at least one saved connection. Add one with <b>Manage Connections…</b> in the Data row: SQLite, PostgreSQL, MySQL or SQL Server, plus DuckDB in the Full edition.</li>\n"
            "</ul>\n"
            "\n"
            "<h3>Diagram</h3>\n"
            "<ul>\n"
            "<li><b>Tools &gt; Diagram — Flow / ER / System (.npd)</b> (or <b>Diagram</b> in the icon row) toggles a Diagram tab: <code>.npd</code> text on one side, a live canvas on the other.</li>\n"
            "<li><b>New</b> starts from a Flow chart, ER diagram or System design template. <b>AI Generate</b> turns a description into <code>.npd</code> that you review before it is inserted; <b>Import Mermaid</b> converts a pasted Mermaid flowchart.</li>\n"
            "<li><b>Export</b> writes PNG, JPEG or PDF, plus SVG and HTML when the build includes Qt SVG.</li>\n"
            "</ul>\n"
            "\n"
            "<h3>MCP sidecar (notepatra-mcp)</h3>\n"
            "<ul>\n"
            "<li><code>notepatra-mcp</code> is a separate, optional program that lets Claude Desktop, Claude Code and other MCP clients see your open tabs, search, read Noter notes and, with your approval, edit and save.</li>\n"
            "<li>Install it with <code>cargo install notepatra-mcp</code> or from the release page, then register it with your client using the <code>--socket</code> flag so it talks to the running editor.</li>\n"
            "<li>It is local only: the client starts it over stdio and it reaches Notepatra through a per-user local socket (a named pipe on Windows).</li>\n"
            "<li>Every write shows an <b>Approve / Deny</b> card inside Notepatra and is denied automatically if you do not answer. Credential files (SSH keys, <code>.env</code>, <code>*.pem</code> and similar) are never readable through it.</li>\n"
            "<li>Setup snippets for each client: <a href=\"https://notepatra.org/mcp.html\">notepatra.org/mcp.html</a>.</li>\n"
            "</ul>\n"
            "\n")
        + QCoreApplication::translate("MainWindow",
            "<h3>Tahni (git)</h3>\n"
            "<ul>\n"
            "<li><b>Tahni</b> is the built-in git client. The <b>Tahni</b> button in the icon row, <b>Tools &gt; Tahni</b> or <code>%1</code> opens it for the current file's folder: save versions, switch and merge branches, read the history, push and pull, with <b>Undo</b> for every action.</li>\n"
            "<li>It runs <code>git</code>, which must be installed. <b>Git activity</b> lists the git commands each button ran; <b>Your terminal</b> takes any git command, and the panels follow.</li>\n"
            "</ul>\n"
            "\n").arg(Shortcuts::nativeText(Shortcuts::gitTool()).toHtmlEscaped())
        + QCoreApplication::translate("MainWindow",
            "<h2>Tools, Utilities, and Panels</h2>\n"
            "<ul>\n"
            "<li><b>Markdown tools:</b> convert selections into lists, tables, headings, links, and code blocks.</li>\n"
            "<li><b>Hex viewer:</b> open a saved file in hex view.</li>\n"
            "<li><b>Hash tools:</b> MD5, SHA-1, SHA-256, and SHA-512 are available under <b>Utilities</b>.</li>\n"
            "<li><b>Base64 tools:</b> encode or decode selected text directly from the <b>Utilities</b> menu.</li>\n"
            "<li><b>Measurement tools:</b> <b>Utilities &gt; Measurement</b> lets you turn document rulers and a crosshair pixel measure on or off when you need them.</li>\n"
            "<li><b>Encoding tools:</b> UTF-8, BOM, UTF-16, legacy encodings, and EOL conversion are built into the menu bar workflow.</li>\n"
            "<li><b>Macros:</b> record and replay editor actions from the <b>Macro</b> menu.</li>\n"
            "<li><b>Plugins:</b> the built-in formatter panels are in the Tools menu; the Plugins menu lists any compatible plugins you install.</li>\n"
            "</ul>\n"
            "\n")
        + QCoreApplication::translate("MainWindow",
            "<h2>Language and Lexer Behavior</h2>\n"
            "<ul>\n"
            "<li>Language detection follows file extensions where possible, but you can override it at any time from the <b>Language</b> menu.</li>\n"
            "<li>If a file uses an uncommon extension, set the language manually once and work with the correct lexer, folding, and keyword highlighting immediately.</li>\n"
            "<li>The same language and theme styling is intended to stay consistent across Linux, Windows, macOS, and Linux ARM builds.</li>\n"
            "</ul>\n"
            "\n")
        + QCoreApplication::translate("MainWindow",
            "<h2>Useful Shortcuts</h2>\n"
            "<ul>\n"
            "<li><code>Ctrl+N</code> new file, <code>Ctrl+O</code> open, <code>Ctrl+S</code> save, <code>Ctrl+W</code> close tab</li>\n"
            "<li><code>Ctrl+F</code> find, <code>%4</code> replace, <code>Ctrl+Shift+F</code> find in files, <code>Ctrl+G</code> go to line</li>\n"
            "<li><code>%3</code> AI Assistant, <code>%5</code> Terminal, <code>Ctrl+Shift+R</code> REST Client, <code>%9</code> Send Request (.http), <code>Ctrl+Shift+E</code> Workspace</li>\n"
            "<li><code>Ctrl+Alt+N</code> toggle Noter, <code>Ctrl+Alt+M</code> new note in Noter (full Noter shortcut list in the Noter section above)</li>\n"
            "<li><code>%6</code> full screen, <code>Ctrl+=</code> / <code>Ctrl+-</code> zoom, <code>Ctrl+0</code> reset zoom</li>\n"
            "</ul>\n"
            "\n")
        + QCoreApplication::translate("MainWindow",
            "<h2>Practical Tip</h2>\n"
            "<p>If you are unsure where a feature lives, first check the <b>Help</b> menu for this guide and the shortcut list. Then use the icon row for the main workflows and the <b>Tools</b> and <b>Utilities</b> menus for the deeper editing and utility commands.</p>\n");
    const QString tail = QStringLiteral("</body>\n</html>\n");
    return (head + body + tail).arg(notepatraUiCssFamily(), notepatraCodeCssFamily(),
                Shortcuts::aiAssistantHint().toHtmlEscaped(),
                Shortcuts::nativeText(Shortcuts::replace()).toHtmlEscaped(),
                Shortcuts::nativeText(Shortcuts::terminal()).toHtmlEscaped(),
                Shortcuts::nativeText(Shortcuts::fullScreen()).toHtmlEscaped(),
                Shortcuts::nativeText(QKeySequence("Ctrl+Shift+V")).toHtmlEscaped(),
                Shortcuts::nativeText(QKeySequence(Qt::CTRL | Qt::Key_Return)).toHtmlEscaped(),
                Shortcuts::nativeText(Shortcuts::sendHttpRequest()).toHtmlEscaped());
}

static void showRichHelpDialog(QWidget *parent, const QString &title, const QString &html) {
    auto *dialog = new QDialog(parent);
    dialog->setAttribute(Qt::WA_DeleteOnClose);
    dialog->setWindowTitle(title);
    dialog->resize(860, 720);

    auto *layout = new QVBoxLayout(dialog);
    layout->setContentsMargins(10, 10, 10, 10);
    layout->setSpacing(8);

    auto *browser = new QTextBrowser(dialog);
    browser->setOpenExternalLinks(true);
    browser->setHtml(html);
    browser->moveCursor(QTextCursor::Start);
    layout->addWidget(browser, 1);

    auto *buttons = new QDialogButtonBox(QDialogButtonBox::Close, dialog);
    QObject::connect(buttons, &QDialogButtonBox::rejected, dialog, &QDialog::close);
    QObject::connect(buttons, &QDialogButtonBox::accepted, dialog, &QDialog::close);
    layout->addWidget(buttons);

    dialog->show();
    dialog->raise();
    dialog->activateWindow();
}

// v0.1.94 — clamp a desired window rect to the union of currently-connected
// monitors. Pre-fix bug: a previous session on a now-disconnected secondary
// monitor would persist e.g. windowX=2500,windowY=200 in config; on relaunch
// move(2500,200) put the window off-screen. User saw "Notepatra invisible",
// then double-clicked the launcher repeatedly accumulating PIDs while the
// orphaned first instance kept running off-screen — fed the multi-PID bug.
//
// Strategy: if `want` intersects ANY available screen by at least 100 px in
// each axis, accept it. Else recenter on the primary screen at the requested
// size (capped at 90 % of primary's available area so we never overflow).
static QRect clampWindowToScreens(const QRect &want) {
    const auto screens = QGuiApplication::screens();
    if (screens.isEmpty()) return want;  // headless test; trust caller
    for (QScreen *s : screens) {
        const QRect inter = s->availableGeometry().intersected(want);
        if (inter.width() >= 100 && inter.height() >= 100) {
            return want;  // Visible enough on at least one monitor.
        }
    }
    const QRect avail = (QGuiApplication::primaryScreen()
                             ? QGuiApplication::primaryScreen()->availableGeometry()
                             : screens.first()->availableGeometry());
    int w = std::min(want.width(),  (avail.width()  * 9) / 10);
    int h = std::min(want.height(), (avail.height() * 9) / 10);
    if (w < 400) w = 400;
    if (h < 300) h = 300;
    return QRect(avail.x() + (avail.width()  - w) / 2,
                 avail.y() + (avail.height() - h) / 2,
                 w, h);
}

// v0.1.100 — produce a CENTERED window rect of the requested size that always
// keeps the native title bar on-screen.
//
// Why center instead of restoring the saved x/y: the save side records x()/y()
// (Qt FRAME coords — top-left INCLUDING the title bar) but the restore side
// calls setGeometry() (Qt CLIENT coords — excludes the frame). On Windows that
// mismatch set the client top to the old frame top, so the title bar climbed
// up by one title-bar height on every cold start until the min/max/close
// buttons walked off the top of the screen and became unreachable. Centering
// on the saved SIZE sidesteps the frame/client mismatch entirely.
//
// The client top is kept at least kTitleAllow below the work-area top, so the
// frame's title bar (which sits ABOVE the client rect setGeometry positions)
// is never clipped — even at large sizes or 150 % display scaling.
static QRect centeredWindowRect(int wWant, int hWant) {
    const QRect avail = (QGuiApplication::primaryScreen()
                             ? QGuiApplication::primaryScreen()->availableGeometry()
                             : QRect(0, 0, 1280, 800));
    const int kTitleAllow = 48;  // worst-case Windows title bar incl. scaling
    int w = qBound(400, wWant, qMax(400, avail.width()  - 40));
    int h = qBound(300, hWant, qMax(300, avail.height() - kTitleAllow));
    int x = avail.x() + (avail.width() - w) / 2;
    int y = qMax(avail.y() + kTitleAllow, avail.y() + (avail.height() - h) / 2);
    return clampWindowToScreens(QRect(x, y, w, h));
}

// Phonetic typing engine (rust-core translit), the composer's production converter.
static QStringList typingConvert(const QString &scheme, const QString &input, bool nativeDigits) {
    return RustCore::translitConvert(scheme, input, nativeDigits);
}

static QVector<TypingScheme> engineTypingSchemes() {
    QVector<TypingScheme> out;
    for (const RustCore::TranslitScheme &e : RustCore::translitSchemes())
        out.push_back({e.id, e.name, e.native, e.script, e.kind, e.nativeDigits, e.wordChars});
    return out;
}

MainWindow::MainWindow(bool standaloneNoSession)
    : m_standaloneNoSession(standaloneNoSession) {
    m_uiLanguageShown = UiLanguage::inEffect();
    setWindowTitle("new 1 - " NOTEPATRA_FLAVOR_NAME);
    setMinimumSize(640, 480);
    setAcceptDrops(true);  // Enable drag-and-drop

    // ── Central layout ──
    auto *central = new QWidget;
    auto *centralLayout = new QVBoxLayout(central);
    centralLayout->setContentsMargins(0, 0, 0, 0);
    centralLayout->setSpacing(0);

    // Vertical splitter: editor area (top) + search results (bottom)
    m_vertSplitter = new QSplitter(Qt::Vertical);
    centralLayout->addWidget(m_vertSplitter, 1);

    m_splitter = new QSplitter(Qt::Horizontal);
    m_vertSplitter->addWidget(m_splitter);

    // Search results panel — hidden until Find All is used
    m_searchResults = new SearchResultsPanel;
    m_searchResults->setVisible(false);
    m_searchResults->setMinimumHeight(80);
    m_vertSplitter->addWidget(m_searchResults);
    m_vertSplitter->setSizes({700, 0});

    // v0.1.45 — red ✕ in the panel header → hide it (history kept).
    connect(m_searchResults, &SearchResultsPanel::closeRequested, this, [this]() {
        m_searchResults->setVisible(false);
        m_vertSplitter->setSizes({700, 0});
    });

    // Double-click search result → jump to that line in editor
    connect(m_searchResults, &SearchResultsPanel::resultDoubleClicked, this, [this](const QString &file, int line) {
        // Find the tab with this file, or open it
        if (!file.isEmpty()) {
            bool found = false;
            for (int i = 0; i < m_tabs->count(); i++) {
                auto *ed = m_tabs->editorAt(i);
                if (ed && ed->filePath() == file) {
                    m_tabs->setCurrentIndex(i);
                    ed->gotoLine(line);
                    found = true;
                    break;
                }
            }
            if (!found) {
                openFile(file);
                if (auto *ed = m_tabs->currentEditor()) ed->gotoLine(line);
            }
        } else {
            if (auto *ed = m_tabs->currentEditor()) ed->gotoLine(line);
        }
        // After jumping, try to find and select the search term on that line
        if (auto *ed = m_tabs->currentEditor()) {
            // Get the search term from the find dialog
            if (m_findDialog && !m_findDialog->findInput()->currentText().isEmpty()) {
                QString term = m_findDialog->findInput()->currentText();
                int l, c; ed->getCursorPosition(&l, &c);
                ed->findFirst(term, false, false, false, false, true, l, 0);
            }
        }
    });

    // File explorer (hidden by default — only shown when Coding Mode
    // is active inside the AI dock). v0.1.70 — moved from the main
    // splitter (where it sat at index 0 on the far left) to live INSIDE
    // the AI dock host as the left half of an internal splitter. User
    // explicitly asked: "left panel should be inside the AI mode not
    // outside" (red-arrow screenshot showing tree → AI dock).
    m_explorer = new FileExplorer;
    m_explorer->setMinimumWidth(180);
    m_explorer->setMaximumWidth(400);
    m_explorer->setVisible(false);
    // NOTE: parenting happens below inside the aiDockHost construction.

    connect(m_explorer, &FileExplorer::fileOpenRequested, this, &MainWindow::openFile);
    // v0.1.61 — restore the user's hidden-paths set from Config, and
    // persist any changes the user makes via the right-click menu.
    m_explorer->setHiddenPaths(Config::instance().explorerHiddenPaths);
    connect(m_explorer, &FileExplorer::hiddenPathsChanged, this,
            [](const QStringList &paths) {
        Config::instance().explorerHiddenPaths = paths;
        Config::instance().save();
    });

    // Center: tabs, sharing an inner splitter with the (hidden) preview pane so
    // m_splitter keeps its [editor group | AI dock host | function list] order.
    m_tabs = new TabManager;
    m_editorSplit = new QSplitter(Qt::Horizontal);
    m_editorSplit->setChildrenCollapsible(false);
    m_editorSplit->addWidget(m_tabs);
    m_previewPane = new PreviewPane;
    m_previewPane->setVisible(false);
    m_editorSplit->addWidget(m_previewPane);
    m_splitter->addWidget(m_editorSplit);
    connect(this, &MainWindow::themeChanged, m_previewPane, &PreviewPane::onThemeChanged);

    // Right: AI Assistant side-dock (hidden by default). Gives users the
    // Cursor / VS Code Copilot 3-column layout on demand:
    //    [ FileExplorer | EditorTabs | AIPanel (right dock) ]
    // Toggle via Tools → Dock AI Assistant on Right, or Ctrl+Alt+A.
    // The dock re-uses the same AIPanel widget class as the tab-based
    // AI Assistant — identical functionality, different surface.
    m_aiDockHost = new QWidget;
    // v0.1.70 — lowered from 320 → 200 so a true 20% dock-width fits on
    // typical windows. The earlier 320 min silently bumped Qt's setSizes
    // up, distorting the user-requested 80/20 ratio to ~72/28 on a
    // 1140px window. 200 gives the dock at least the activity strip
    // (32px) + chat input (~150px) on the narrowest reasonable window.
    m_aiDockHost->setMinimumWidth(200);
    // v0.1.42 — removed setMaximumWidth(640). The hard 640 cap stopped
    // users from dragging the QSplitter handle past that width on
    // Windows + macOS, where it presented as "manual resize doesn't
    // work" (the splitter would refuse to widen the dock further).
    // The QSplitter parent still enforces a sane minimum on the editor
    // pane, so removing the max here just lets users size the chat as
    // wide as their screen allows.
    // v0.1.70 — dock host is now a horizontal layout: [activity strip |
    // internal split [tree | AI panel]]. The activity strip is a thin
    // VS-Code-style icon column. Currently it holds one 📁 toggle for the
    // file tree; future icons (search-in-AI-context, git status, etc.)
    // can slot in below.
    auto *aiDockLayout = new QHBoxLayout(m_aiDockHost);
    aiDockLayout->setContentsMargins(0, 0, 0, 0);
    aiDockLayout->setSpacing(0);
    m_aiDockPanel = new AIPanel;

    // Activity strip — fixed 32px wide, full height. Holds:
    //   • [+] menu button at the top (SSMS-style "Add…" affordance —
    //     new file, open file, open folder, add database connection).
    //   • 📁 file-tree toggle with a vertical "FILES" label below it
    //     (JetBrains-style rotated tool-window label).
    auto *activityStrip = new QWidget;
    activityStrip->setFixedWidth(32);
    activityStrip->setObjectName("aiActivityStrip");
    activityStrip->setStyleSheet(
        "#aiActivityStrip { background: rgba(0,0,0,0.05); "
        "border-right: 1px solid rgba(0,0,0,0.08); }");
    auto *stripLayout = new QVBoxLayout(activityStrip);
    stripLayout->setContentsMargins(2, 6, 2, 6);
    stripLayout->setSpacing(6);

    // v0.1.70 — the standalone `+` button on the activity strip is removed.
    // User clarification: the SSMS-style `+/-` belongs on the TREE BRANCH
    // indicators (next to each folder, like SSMS Object Explorer shows for
    // databases / tables / views), not on the strip. See FileExplorer's
    // SsmsBranchStyle for that change. Activity strip now only hosts the
    // folder-tree toggle + vertical FILES label.
    m_explorerToggleBtn = new QToolButton;
    m_explorerToggleBtn->setIcon(style()->standardIcon(QStyle::SP_DirIcon));
    m_explorerToggleBtn->setIconSize(QSize(18, 18));
    m_explorerToggleBtn->setCheckable(true);
    m_explorerToggleBtn->setFixedSize(28, 28);
    m_explorerToggleBtn->setToolTip(
        tr("Toggle File Explorer · visible inside the AI dock when on (Ctrl+Shift+E)"));
    m_explorerToggleBtn->setCursor(Qt::PointingHandCursor);
    m_explorerToggleBtn->setStyleSheet(
        "QToolButton { background: transparent; border: none; "
        "border-radius: 4px; padding: 2px; }"
        "QToolButton:hover { background: rgba(0,0,0,0.10); }"
        "QToolButton:checked { background: rgba(78,201,176,0.30); }");
    connect(m_explorerToggleBtn, &QToolButton::clicked, this, [this](bool checked) {
        if (!m_explorer) return;
        m_explorer->setVisible(checked);
        // v0.1.70 — main splitter must re-balance because dock width
        // depends on tree visibility (60/40 when tree shown, 80/20 when
        // hidden). Order: setVisible above must run first so the
        // rebalance reads the correct treeVisible state.
        rebalanceAiDockSplit();
        if (m_aiDockInternalSplit) {
            const int dockW = m_aiDockInternalSplit->size().width();
            if (checked) {
                const int treeW = 220;
                const int chatW = std::max(280, dockW - treeW);
                m_aiDockInternalSplit->setSizes({treeW, chatW});
            } else {
                m_aiDockInternalSplit->setSizes({0, std::max(1, dockW)});
            }
        }
    });
    stripLayout->addWidget(m_explorerToggleBtn, 0, Qt::AlignHCenter);

    // Vertical rotated "FILES" label under the folder icon —
    // JetBrains-style tool-window rail label. Uses a custom-paint QLabel.
    auto *filesVLabel = new VerticalLabel(tr("FILES"));
    filesVLabel->setStyleSheet("color: rgba(0,0,0,0.55); font-size: 10px; "
                               "font-weight: 600; letter-spacing: 1px;");
    filesVLabel->setCursor(Qt::PointingHandCursor);
    filesVLabel->setToolTip(tr("Click to toggle file explorer"));
    // Clicking the rotated label is a shortcut for toggling the explorer.
    filesVLabel->setClickHandler([this]() {
        if (m_explorerToggleBtn) {
            m_explorerToggleBtn->setChecked(!m_explorerToggleBtn->isChecked());
            emit m_explorerToggleBtn->clicked(m_explorerToggleBtn->isChecked());
        }
    });
    stripLayout->addWidget(filesVLabel, 0, Qt::AlignHCenter);

    stripLayout->addStretch(1);

    aiDockLayout->addWidget(activityStrip);

    // Internal horizontal split: [file tree | AI panel]. File tree is
    // hidden (zero width) by default; activity strip button + coding-mode
    // signal both manage its visibility.
    auto *dockSplit = new QSplitter(Qt::Horizontal);
    dockSplit->setHandleWidth(4);
    dockSplit->setChildrenCollapsible(false);
    dockSplit->addWidget(m_explorer);     // index 0 — file tree (hidden by default)
    dockSplit->addWidget(m_aiDockPanel);  // index 1 — AI chat surface
    dockSplit->setStretchFactor(0, 0);    // file tree takes a fixed-ish width
    dockSplit->setStretchFactor(1, 1);    // AI chat takes the rest
    dockSplit->setSizes({0, 1000});       // start with tree collapsed
    aiDockLayout->addWidget(dockSplit, 1);
    m_aiDockInternalSplit = dockSplit;
    // Theme propagation — the panel re-renders its chat transcript and
    // chrome when the user flips Config::theme at runtime.
    connect(this, &MainWindow::themeChanged, m_aiDockPanel, &AIPanel::onThemeChanged);
    // Pull-based workspace awareness — the panel calls back into us right
    // before each Send so the model sees the freshest selection + tab list.
    m_aiDockPanel->setContextProvider([this](AIPanel *p) { populateAiContext(p); });
    connect(m_aiDockPanel, &AIPanel::insertText, this, [this](const QString &text) {
        if (auto *e = currentEditor()) e->insert(text);
    });
    connect(m_aiDockPanel, &AIPanel::replaceSelection, this, [this](const QString &text) {
        if (auto *e = currentEditor(); e && e->hasSelectedText()) e->replaceSelectedText(text);
    });
    // Coding Mode opens the file explorer (left). The AI chat this
    // checkbox lives in IS the coding chat — there's no separate tab
    // to open, the dock is already visible (that's where the toggle
    // is). Uncheck hides the explorer so the user gets a clean editor.
    connect(m_aiDockPanel, &AIPanel::codingModeRequested, this, [this](bool on) {
        if (!m_explorer) return;
        // v0.1.70 — Coding mode auto-shows the file explorer INSIDE the
        // AI dock; chat / data hide it. The activity-strip toggle button
        // mirrors the same state so the user can manually flip later.
        m_explorer->setVisible(on);
        if (m_explorerToggleBtn) m_explorerToggleBtn->setChecked(on);

        // Main splitter — tree-visible needs more dock width (60/40)
        // than tree-hidden (80/20). Re-balance based on the new state.
        rebalanceAiDockSplit();

        // Internal dock split: allocate ~220px for the file tree, give the
        // rest to the AI chat. When mode flips off, collapse tree to 0.
        if (m_aiDockInternalSplit) {
            const int dockW = m_aiDockInternalSplit->size().width();
            if (on) {
                const int treeW = 220;
                const int chatW = std::max(280, dockW - treeW);
                m_aiDockInternalSplit->setSizes({treeW, chatW});
            } else {
                m_aiDockInternalSplit->setSizes({0, std::max(1, dockW)});
            }
        }

        // v0.1.70 — VS Code-style "Open Folder / Open File / Skip" picker.
        // When the user enters Coding mode for the first time in this
        // session AND no workspace is set, prompt them to pick a folder
        // (or file) so the AI has something concrete to read/edit. One-
        // shot per session via m_codingFolderPromptShown — re-entering
        // Coding mode after dismissing doesn't re-pester.
        // Fire ONLY when the user genuinely has nothing to work on: no folder
        // opened AND not a single file-backed tab anywhere.
        //
        // The tab scan matters: with a Terminal or Welcome tab focused, any
        // "current file" check reads empty even though real files are open one
        // tab over, and the dialog would contradict itself by demanding "a
        // folder or file" while both are already there.
        //
        // Worth stating plainly: this prompt has never once fired in a shipped
        // build. Its old gate was FileExplorer::rootPath().isEmpty(), and that
        // defaults to $HOME, so the condition was permanently false. Fixing the
        // workspace-root bug is what woke it up.
        bool anyFileOpen = false;
        for (int i = 0; m_tabs && i < m_tabs->count() && !anyFileOpen; ++i)
            if (auto *ed = m_tabs->editorAt(i))
                anyFileOpen = !ed->filePath().isEmpty();

        if (on && !m_codingFolderPromptShown && !anyFileOpen
            && workspaceFolder().isEmpty()) {
            m_codingFolderPromptShown = true;
            QMessageBox box(this);
            box.setWindowTitle(tr("Coding Mode — open something to work on"));
            box.setIcon(QMessageBox::Information);
            box.setTextFormat(Qt::RichText);
            box.setText(tr(
                "<b>Coding Mode</b> works best with a folder or file open "
                "so the AI can read, edit, and run git operations against "
                "real workspace files."));
            box.setInformativeText(tr(
                "Pick one — you can always change later:"));
            QPushButton *openFolderBtn = box.addButton(
                tr("Open Folder…"), QMessageBox::AcceptRole);
            QPushButton *openFileBtn = box.addButton(
                tr("Open File…"), QMessageBox::AcceptRole);
            QPushButton *skipBtn = box.addButton(
                tr("Skip — continue without a workspace"),
                QMessageBox::RejectRole);
            box.setDefaultButton(openFolderBtn);
            box.exec();
            QAbstractButton *clicked = box.clickedButton();
            if (clicked == openFolderBtn) {
                const QString p = QFileDialog::getExistingDirectory(this,
                    tr("Open Folder as Workspace"), QDir::homePath());
                if (!p.isEmpty()) {
                    m_explorer->setRoot(p);
                }
            } else if (clicked == openFileBtn) {
                const QStringList paths = QFileDialog::getOpenFileNames(this,
                    tr("Open File(s)"), QDir::homePath());
                for (const QString &f : paths) openFile(f);
            }
            // skipBtn or close-window → no-op; user stays in Coding mode
            // without a workspace. AI tools that need one will say so.
        }
    });

    // v0.1.39 — agentic write_file / apply_diff modified a file. If
    // the file is already open in a tab, reload the editor silently
    // (skip the "modified by another program" dialog — the user just
    // told the AI to do this). Otherwise, open it in a new tab.
    connect(m_aiDockPanel, &AIPanel::fileWrittenByAgent, this,
            [this](const QString &absPath, bool /*created*/) {
        if (absPath.isEmpty()) return;
        const QString canonical = QFileInfo(absPath).absoluteFilePath();
        for (int i = 0; i < m_tabs->count(); i++) {
            auto *ed = m_tabs->editorAt(i);
            if (ed && ed->filePath() == canonical) {
                // Unsaved edits (a pending phonetic word too): never reload over them — hand
                // off to the watcher's "File Changed" prompt (keep / reload is the user's call).
                if (NpTypingFlush::modifiedAfterFlush(ed)) {
                    if (m_fileWatcher) {
                        m_fileTimestamps.remove(canonical);
                        if (!m_fileWatcher->files().contains(canonical))
                            m_fileWatcher->addPath(canonical);
                        QTimer::singleShot(0, this, [this, canonical]() {
                            onWatchedFileChanged(canonical);
                        });
                    }
                    return;
                }
                // Already open — silent reload. Update the watcher's
                // timestamp first so its fileChanged dialog doesn't fire.
                if (m_fileWatcher && m_fileTimestamps.contains(canonical))
                    m_fileTimestamps[canonical] = QFileInfo(canonical).lastModified();
                ed->loadFile(canonical);
                if (m_fileWatcher) {
                    m_fileTimestamps[canonical] = QFileInfo(canonical).lastModified();
                    if (!m_fileWatcher->files().contains(canonical))
                        m_fileWatcher->addPath(canonical);
                }
                updateTabTitle(i);
                return;
            }
        }
        // Not open — open it in a new tab.
        openFile(canonical);
    });
    // v0.1.56 — fullscreen toggle for the AI dock. When the user clicks the
    // ⛶ button in the panel header, hide every sibling widget in the
    // splitter (file explorer, editor tabs) and resize the AI dock to take
    // the whole window. Click again to restore. Splitter sizes + sibling
    // visibility are saved at expand-time so restore is exact. Useful for
    // heavy data-analyst sessions where the chat is the primary surface.
    // v0.1.73 — red ✕ close button inside the dock now routes through the
    // canonical hide handler.  Pre-v0.1.73 the button called
    // parentWidget()->setVisible(false) directly, which left
    // Config::aiDockVisible + toolbar button state out of sync AND
    // sometimes squashed the splitter slot to 0 so subsequent re-shows
    // (via the toolbar) opened a 0-width "blank" dock.  Now AIPanel
    // emits closeDockRequested() and we drive the same path the toolbar
    // does.
    connect(m_aiDockPanel, &AIPanel::closeDockRequested, this, [this]() {
        setAiDockVisible(false);
    });

    connect(m_aiDockPanel, &AIPanel::fullscreenToggled, this, [this](bool on) {
        if (!m_splitter || !m_aiDockHost) return;
        if (on) {
            // v0.1.70 — Only save siblings the FIRST time we enter fullscreen.
            // Coding → Data (and back) re-fires fullscreenToggled(true) while
            // already in fullscreen; if we cleared + re-saved here, we'd
            // overwrite the original pre-fullscreen state with the (now-
            // hidden) current state — so the subsequent fullscreen-off
            // restore would leave siblings hidden. Reproducer:
            // test_ai_fullscreen_exit S11.
            if (m_aiSavedSiblingVisibility.isEmpty()) {
                m_aiSavedSplitterSizes = m_splitter->sizes();
                for (int i = 0; i < m_splitter->count(); ++i) {
                    QWidget *w = m_splitter->widget(i);
                    if (w == m_aiDockHost) continue;
                    m_aiSavedSiblingVisibility.insert(w, w->isVisible());
                }
            }
            // Hide all siblings (idempotent — they may already be hidden
            // from a prior fullscreen-toggled(true) within the same session).
            for (int i = 0; i < m_splitter->count(); ++i) {
                QWidget *w = m_splitter->widget(i);
                if (w == m_aiDockHost) continue;
                w->setVisible(false);
            }
            // Make sure the AI dock is visible AND takes 100 % of the splitter.
            m_aiDockHost->setVisible(true);
            QList<int> sizes;
            const int total = m_splitter->size().width();
            for (int i = 0; i < m_splitter->count(); ++i) {
                sizes.append(m_splitter->widget(i) == m_aiDockHost ? total : 0);
            }
            m_splitter->setSizes(sizes);
        } else {
            // Restore sibling visibility BEFORE applying saved sizes — Qt
            // ignores size hints for hidden widgets and would silently drop
            // their slots back to 0.
            for (auto it = m_aiSavedSiblingVisibility.constBegin();
                 it != m_aiSavedSiblingVisibility.constEnd(); ++it) {
                if (it.key()) it.key()->setVisible(it.value());
            }
            if (!m_aiSavedSplitterSizes.isEmpty()) {
                m_splitter->setSizes(m_aiSavedSplitterSizes);
            }
            m_aiSavedSiblingVisibility.clear();
            m_aiSavedSplitterSizes.clear();
        }
    });

    // v0.1.70 — AI dock ALWAYS starts hidden on app launch, regardless of
    // saved Config::aiDockVisible. User UX rule: "AI cannot start on new
    // app start only when AI assistant is clicked". The user opens it via
    // Ctrl+Q / the AI toolbar icon / Tools menu. Config is synced to false
    // here so the toggle logic stays consistent (next toggle flips to true).
    m_aiDockHost->setVisible(false);
    Config::instance().aiDockVisible = false;
    m_splitter->addWidget(m_aiDockHost);

    connect(m_tabs, &QTabWidget::tabCloseRequested, this, &MainWindow::closeTab);
    connect(m_tabs, &QTabWidget::currentChanged, this, [this](int) {
        if (Editor *ed = m_tabs->currentEditor()) m_lastEditor = ed;
        if (m_typing) attachTypingTargets();  // also a Noter tab's body
        updateTypingIndicator();
        if (m_macroRecording && m_macro) {
            m_macro->endRecording();
            m_savedMacro = m_macro->save();
            m_macroRecording = false;
            macroUpdateActions();
        }
        updateTitle();
        updateStatusBar();
        if (m_previewPane) m_previewPane->setSource(currentEditor());
        // v0.1.42 — refresh View menu checkmarks to mirror the new
        // active editor's actual state (whitespace / EOL / wrap /
        // indent guide). Pre-v0.1.42 these stuck on whatever the
        // previously-active tab happened to be in.
        syncViewMenuToActiveEditor();
        // v0.1.68 — if the user (or anything other than newFile/openFile)
        // switched the active tab while the AI dock is fullscreen, the new
        // active tab is currently hidden behind the dock. Exit fullscreen
        // so the switch actually becomes visible. newFile/openFile set
        // m_skipAiAutoExitOnNextTabChange before their setCurrentIndex
        // so this branch is skipped during the v0.1.61 background-tab
        // create flow.
        if (m_skipAiAutoExitOnNextTabChange) {
            m_skipAiAutoExitOnNextTabChange = false;
        } else {
            exitAiFullscreenIfActive();
        }
    });
    connect(m_tabs, &TabManager::tabContextNew, this, [this]() { newFile(); });
    connect(m_tabs, &TabManager::tabContextClose, this, [this](int idx) { closeTab(idx); });
    connect(m_tabs, &TabManager::tabContextCloseAll, this, [this]() {
        closeAllTabs();
    });
    connect(m_tabs, &TabManager::tabContextCloseOthers, this, [this](int keep) {
        // Track the kept tab by widget, not index — each closeTab() above
        // it shifts `keep` down and the stale index closed the wrong tab.
        QWidget *keepW = m_tabs->widget(keep);
        for (int i = m_tabs->count() - 1; i >= 0; i--)
            if (m_tabs->widget(i) != keepW) closeTab(i);
    });
    connect(m_tabs, &TabManager::tabContextCloseLeft, this, [this](int idx) {
        for (int i = idx - 1; i >= 0; i--) closeTab(i);
    });
    connect(m_tabs, &TabManager::tabContextCloseRight, this, [this](int idx) {
        for (int i = m_tabs->count() - 1; i > idx; i--) closeTab(i);
    });
    connect(m_tabs, &TabManager::tabContextSave, this, [this](int idx) {
        auto *ed = m_tabs->editorAt(idx);
        if (ed && !ed->filePath().isEmpty()) {
            if (!saveEditorOrReport(ed, QString(), QString())) return;
            updateTabTitle(idx);
        } else {
            saveFileAs();
        }
    });
    connect(m_tabs, &TabManager::tabContextSaveAs, this, [this](int) { saveFileAs(); });
    connect(m_tabs, &TabManager::tabContextRename, this, &MainWindow::promptRenameTab);

    // Function list (hidden by default)
    m_funcList = new FunctionList;
    m_funcList->setMinimumWidth(180);
    m_funcList->setMaximumWidth(350);
    m_funcList->setVisible(false);
    m_splitter->addWidget(m_funcList);

    connect(m_funcList, &FunctionList::navigateRequested, this, [this](int line) {
        if (auto *e = currentEditor()) e->gotoLine(line);
    });

    // All features (Terminal, AI, Git, SQL Fmt, REST, Markdown) open as new tabs — no panels

    // Status bar
    m_statusBar = new NppStatusBar;
    centralLayout->addWidget(m_statusBar);
    // A tool tab's name in the status bar (and an untitled tab's in the title)
    // is the tab bar's text, which a language switch re-translates after
    // LanguageChange: shown again once it has.
    UiRetranslate::afterSwitch(this, [this]() {
        updateStatusBar();
        updateTitle();
    });

    // D3 — debounced word-count recompute; one linear pass, per-editor cache.
    m_wordCountTimer = new QTimer(this);
    m_wordCountTimer->setSingleShot(true);
    m_wordCountTimer->setInterval(300);
    connect(m_wordCountTimer, &QTimer::timeout, this, [this]() {
        if (auto *e = currentEditor())
            m_statusBar->updateWords(e->recomputeWordCount());
    });

    setCentralWidget(central);

    // ── Menus, toolbar, shortcuts ──
    if (npTypingSchemes().isEmpty()) npSetTypingSchemes(engineTypingSchemes());
    buildMenus();
    buildToolbar();
    setupShortcuts();

    // On-Screen Keyboard from anywhere: Ctrl+Alt+K in any window (dialogs
    // too), a toggle in the status bar and at the bottom of every dialog.
    m_vkbHooks = new VkWindowHooks(this, m_vkbAct, [this]() { return ensureOnScreenKeyboard(); });
    m_vkbHooks->adoptToggle(m_statusBar->keyboardToggle());

    // v0.1.42 — propagate Config to every editor + chrome at startup so
    // settings the user persisted in a previous session actually take
    // effect (font, tab width, word wrap, etc.). Pre-v0.1.42 these
    // were loaded into Config but never read by any code path.
    applyConfigEverywhere();

    // ── Status-bar click-through ──
    // Click the language / encoding / EOL indicators to open the
    // matching menu at cursor position — same UX as VS Code, Sublime,
    // Atom. The menus are held by pointer or found by objectName, so we
    // don't have to duplicate the action logic here.
    connect(m_statusBar, &NppStatusBar::languageClicked, this, [this](const QPoint &g) {
        // Held by pointer: in the compact menu bar it sits under Format.
        if (m_languageMenu) m_languageMenu->popup(g);
    });
    connect(m_statusBar, &NppStatusBar::encodingClicked, this, [this](const QPoint &g) {
        if (m_encodingMenu) m_encodingMenu->popup(g);
    });
    connect(m_statusBar, &NppStatusBar::typingClicked, this, [this](const QPoint &g) {
        if (m_typingMenu) m_typingMenu->popup(g);
    });
    connect(m_statusBar, &NppStatusBar::eolClicked, this, [this](const QPoint &g) {
        // EOL Conversion is a submenu inside Edit; found by objectName, not
        // by its (translated) title.
        if (auto *eol = menuBar()->findChild<QMenu *>(QStringLiteral("menuEolConversion")))
            eol->popup(g);
    });

    // Apply theme from saved config
    {
        // Apply the configured theme. "System" is resolved via
        // resolveTheme() to either Light or Dark based on the OS
        // preference, falling back to Light when nothing is detected.
        const QString themeName = Config::instance().theme;
        applyThemeToAll(resolveTheme(themeName));
    }

    // First-launch / no-file-to-restore welcome tab.
    //
    // On the first run, or any launch where the user has no session to
    // restore AND they haven't dismissed the Welcome tab via the
    // "Don't show again" checkbox, we open a Welcome page before the
    // blank editor. It's the user's first impression — without it, a
    // new user sees "new 1" and has no idea Notepatra has AI, Compare,
    // Git, JSON tools, etc.  With it, every feature is one click away.
    //
    // The Welcome tab is a real tab (closable, movable) and never
    // re-appears if it's still open from a previous session restore.
    if (Config::instance().showWelcomeOnStartup) {
        showWelcomeTab();
    } else {
        newFile();
    }

    // Restore window geometry from config. v0.1.94 — every restore path
    // goes through clampWindowToScreens() so a previous session on a now-
    // disconnected monitor cannot leave us invisible.
    {
        auto &cfg = Config::instance();
        if (cfg.maximized) {
            showMaximized();
        } else if (cfg.windowW > 100 && cfg.windowH > 100) {
            // v0.1.100 — center on the saved SIZE rather than restoring the
            // saved x/y. See centeredWindowRect(): the saved x()/y() are FRAME
            // coords but setGeometry() takes CLIENT coords, so restoring them
            // walked the title bar off the top of the screen on Windows.
            setGeometry(centeredWindowRect(cfg.windowW, cfg.windowH));
        } else {
            // First launch / no saved size — a modest, clearly-NOT-maximized
            // centered default the user can maximize themselves.
            setGeometry(centeredWindowRect(1100, 760));
        }
    }

    // v0.1.71 — AI interaction log housekeeping. Prune rows older than
    // 7 days + enforce the 50 MB size cap on startup. Cheap (millisecond)
    // SQLite DELETE; no-op when the user has opted out of logging.
    AiInteractionLog::pruneOld();

    // D1 — session restore + CLI opens are deferred to runStartupNow() (0 ms
    // timer) so the window is shown and painting before any heavy file work.
    if (!m_standaloneNoSession && QFileInfo::exists(sessionFilePath()))
        m_statusBar->updateLanguage(tr("Restoring session..."));
    QTimer::singleShot(0, this, &MainWindow::runStartupNow);

    // Optional check-on-startup — throttled to once per 24h via QSettings
    // so we don't hammer the GitHub API on every launch. User can disable
    // entirely by setting updates/checkOnStartup=false; the test suite turns
    // it off with NOTEPATRA_NO_UPDATE_CHECK (update_check_policy.h).
    QSettings settings("Notepatra", "Notepatra");
    if (NpUpdateCheck::startupCheckWanted(
            settings.value("updates/checkOnStartup", true).toBool(),
            settings.value("updates/lastCheck").toDateTime(), QDateTime::currentDateTime(),
            qgetenv(NpUpdateCheck::kDisableEnvVar))) {
        QTimer::singleShot(3000, this, [this]() {
            checkForUpdates(/*silent=*/true);
            QSettings s("Notepatra", "Notepatra");
            s.setValue("updates/lastCheck", QDateTime::currentDateTime());
        });
    }

    // Noter reminders are app-lifetime. The app's own config decides, never a
    // probe of ~/Documents: on macOS even a stat there raises the Documents
    // permission prompt and blocks the GUI thread until it is answered. Runs
    // from the event loop after the window is shown, so the window paints
    // and the MCP bridge greets before any blocking open. Profiles older
    // than the flag (-1) probe the DB path, at most once per launch, and
    // record only a FOUND DB: a miss may be a Documents folder that is
    // blocked or not yet synced this launch, and saving it as 0 would turn
    // an existing user's reminders off until they next open Noter.
    QTimer::singleShot(1500, this, [this]() {
        auto &cfg = Config::instance();
        static bool probedThisLaunch = false;
        if (cfg.noterInUse < 0 && !probedThisLaunch) {
            probedThisLaunch = true;
            if (QFileInfo::exists(NotesPanel::todosDbPath())) {
                cfg.noterInUse = 1;
                cfg.save();
            }
        }
        if (cfg.noterInUse == 1)
            ensureNoterReminderService();
    });

    // Auto-save session every autoSaveIntervalSec seconds (default 5,
    // bounded [1s, 300s]). saveSession() now writes full
    // unsaved-buffer content into session.json, so the legacy recovery_*.txt
    // pile is no longer needed — autoSaveRecovery() removed from this tick.
    m_autoSaveTimer = new QTimer(this);
    connect(m_autoSaveTimer, &QTimer::timeout, this, [this]() {
        saveSession();       // no-ops in standalone mode
        checkFileChanges();
        // Persist window geometry + config. Standalone windows skip it —
        // their throwaway geometry must not clobber the primary's.
        if (!m_standaloneNoSession) {
            auto &cfg = Config::instance();
            cfg.windowX = x(); cfg.windowY = y();
            cfg.windowW = width(); cfg.windowH = height();
            cfg.maximized = isMaximized();
            rememberPreviewPaneState();
            cfg.save();
        }
    });
    m_autoSaveTimer->start(qBound(1, Config::instance().autoSaveIntervalSec, 300) * 1000);

    // File change watcher — detects external modifications
    setupFileWatcher();

    // v0.1.118 — MCP bridge: editor access for the AI sidecar over a
    // dedicated QLocalServer (single-instance name + "-mcp"). Read verbs
    // answer directly; write verbs run only after the human approves the
    // bridge's in-window card. Primary only; standalone windows never serve it.
    if (!m_standaloneNoSession) {
        // Capture the launch directory now (before anything can chdir): the
        // git verbs use it as a last-resort repo root so an agent that starts
        // Notepatra from inside a checkout still gets git even with no folder
        // open and only untitled tabs (issue #3).
        m_startupCwd = QDir::currentPath();
        McpEditorHost host;
        host.tabCount = [this] { return m_tabs->count(); };
        // A tool tab is named in English over MCP, whatever the UI language:
        // its key is the English title while the tab still shows that title.
        host.tabTitle = [this](int i) {
            const QString shown = m_tabs->tabText(i);
            const QWidget *w = m_tabs->widget(i);
            const QString key = w ? w->property(kToolKeyProp).toString() : QString();
            if (!key.isEmpty() &&
                shown == QCoreApplication::translate("MainWindow", key.toUtf8().constData()))
                return key;
            const QString wire = w ? w->property(kWireTitleProp).toString() : QString();
            if (!wire.isEmpty() && shown == w->property(kShownTitleProp).toString()) return wire;
            return shown;
        };
        host.tabPath = [this](int i) {
            auto *ed = m_tabs->editorAt(i);
            return ed ? ed->filePath() : QString();
        };
        // R7: unsaved work by tab TYPE: 1 = modified, 0 = nothing to lose,
        // -1 = this kind of tab cannot say (a terminal, a tool panel), so
        // close_tab must ask the human instead of assuming "clean".
        auto dirtyState = [this](int i) -> int {
            QWidget *w = m_tabs->widget(i);
            if (!w) return 0;
            if (Editor *ed = m_tabs->editorAt(i)) return ed->isModified() ? 1 : 0;
            if (auto *de = qobject_cast<DiagramEditor *>(w)) return de->isModified() ? 1 : 0;
            if (auto *np = qobject_cast<NotesPanel *>(w)) return np->hasUnsavedChanges() ? 1 : 0;
            if (qobject_cast<WelcomeWidget *>(w)) return 0;
            return -1;
        };
        host.tabModified = [dirtyState](int i) { return dirtyState(i) == 1; };
        host.tabReportsModified = [dirtyState](int i) { return dirtyState(i) >= 0; };
        // R18: changes whenever the tab's text does; the bridge compares it
        // at Approve so typing during the wait is never discarded unseen.
        host.tabRevision = [this](int i) -> QByteArray {
            QString text;
            if (Editor *ed = m_tabs->editorAt(i)) text = ed->fileText();
            else if (auto *de = qobject_cast<DiagramEditor *>(m_tabs->widget(i))) text = de->npdText();
            else return QByteArray();
            return QCryptographicHash::hash(text.toUtf8(), QCryptographicHash::Sha256);
        };
        host.tabText = [this](int i) {
            auto *ed = m_tabs->editorAt(i);
            return ed ? ed->fileText() : QString();  // a long-line view without its cuts
        };
        // v0.1.121 (issue #1): only tabs backed by a real Editor are editable
        // text buffers. editorAt() is nullptr for the Welcome page, a Diagram
        // canvas, and the Noter panel — exactly the tabs an agent must not
        // read_tab / insert_text / save_tab against.
        host.tabEditable = [this](int i) {
            return m_tabs->editorAt(i) != nullptr;
        };
        // v0.1.126 (NP-13): identity that outlives a reorder.
        //
        // The tab WIDGET is the document — it survives reordering, save-as and
        // its neighbours closing, all of which move the index. Stamp a
        // monotonic id on it the first time anyone asks, and the id is stable
        // for that document's lifetime. Ids are never reused: a reopened file
        // is a new tab and correctly gets a new one.
        host.tabId = [this, nextTabId = std::make_shared<qint64>(1)](
                         int i) -> qint64 {
            QWidget *w = m_tabs->widget(i);
            if (!w) return -1;
            const QVariant existing = w->property(kMcpTabIdProp);
            if (existing.isValid()) return existing.toLongLong();
            const qint64 assigned = (*nextTabId)++;
            w->setProperty(kMcpTabIdProp, assigned);
            return assigned;
        };
        host.openFile = [this](const QString &p) {
            openFile(p);   // same internal path the single-instance handoff uses
            const QString abs = QFileInfo(p).absoluteFilePath();
            for (int i = 0; i < m_tabs->count(); ++i) {
                auto *ed = m_tabs->editorAt(i);
                if (ed && ed->filePath() == abs) return i;
            }
            return -1;
        };
        host.selection = [this](int *tabIndex) {
            if (tabIndex) *tabIndex = m_tabs->currentIndex();
            auto *ed = currentEditor();
            return ed ? ed->selectedFileText() : QString();
        };
        // STRICT folder-only. NOT a current-file fallback: with a single file
        // open in $HOME that fallback resolves to $HOME, and search_project
        // walks the user's entire profile — the exact leak this release fixes,
        // reached through a one-file door instead of a no-file door.
        host.workspaceRoot = [this] { return workspaceFolder(); };
        // ── v0.1.118 expansive wave — every lambda routes through the SAME
        //    code path the equivalent menu/status-bar surface uses. ──
        host.currentTabIndex = [this] { return m_tabs->currentIndex(); };
        host.tabLanguage = [this](int i) {
            auto *ed = m_tabs->editorAt(i);
            return ed ? ed->language() : QString();
        };
        host.tabEncoding = [this](int i) {
            auto *ed = m_tabs->editorAt(i);
            return ed ? ed->encoding() : QString();
        };
        // v0.1.133: the extra get_status fields, read from the same Editor
        // state the status bar shows.
        host.tabState = [this](int i) -> QJsonObject {
            QJsonObject o;
            auto *ed = m_tabs->editorAt(i);
            if (!ed) return o;
            o[QStringLiteral("eol")] = ed->eolModeName();
            o[QStringLiteral("line_count")] = ed->lines();
            o[QStringLiteral("length")] = ed->length();
            o[QStringLiteral("read_only")] = ed->isReadOnly();
            o[QStringLiteral("word_wrap")] =
                ed->wrapMode() != QsciScintilla::WrapNone;
            if (ed->hasSelectedText()) {
                int l1 = 0, c1 = 0, l2 = 0, c2 = 0;
                ed->getSelection(&l1, &c1, &l2, &c2);
                c1 = NpText::codePointIndexToUtf16(ed->text(l1), c1); // UTF-16 units
                c2 = NpText::codePointIndexToUtf16(ed->text(l2), c2);
                QJsonObject sel;
                sel[QStringLiteral("start_line")] = l1 + 1;
                sel[QStringLiteral("start_col")] = c1 + 1;
                sel[QStringLiteral("end_line")] = l2 + 1;
                sel[QStringLiteral("end_col")] = c2 + 1;
                o[QStringLiteral("selection")] = sel;
            } else {
                o[QStringLiteral("selection")] = QJsonValue();
            }
            return o;
        };
        host.cursorPosition = [this](int *line, int *col) {
            int l = 0, c = 0;
            if (auto *ed = currentEditor()) {
                ed->getCursorPosition(&l, &c);
                // MCP columns are UTF-16 code units, 1-based (see mcp_bridge.cpp)
                c = NpText::codePointIndexToUtf16(ed->text(l), c);
                ++l; ++c; // status-bar convention: 1-based
            }
            if (line) *line = l;
            if (col) *col = c;
        };
        host.recentFiles = [] { return Config::instance().recentFiles; };
        host.newTab = [this](const QString &text) {
            Editor *ed = newFile(); // same path as Ctrl+N
            if (!ed) return -1;
            if (!text.isEmpty()) {
                Editor::ScopedBulkLoad bulk(ed); // no change-history churn
                ed->setText(text);
            }
            return m_tabs->currentIndex(); // newFile() focuses the new tab
        };
        host.gotoLine = [this](int tabIndex, int line) -> int {
            if (tabIndex < 0 || tabIndex >= m_tabs->count()) return -1;
            auto *ed = m_tabs->editorAt(tabIndex);
            if (!ed) return -1;
            m_tabs->setCurrentIndex(tabIndex);
            // 1-based; clamps to the buffer and ensures the line is visible.
            const int landed = ed->gotoLine(line);
            ed->setFocus();
            return landed;
        };
        // v0.1.121 (issue #5): move the selection to a 1-based range. Cols are
        // clamped to each line's text length (EOL excluded) so an over-long
        // col lands at line end, never on the next line.
        host.selectRange = [this](int tabIndex, int startLine, int startCol,
                                  int endLine, int endCol) {
            auto *ed = m_tabs->editorAt(tabIndex);
            if (!ed) return false;
            const int lineCount = ed->lines();
            const int lineFrom = startLine - 1;
            const int lineTo = endLine - 1;
            if (lineFrom < 0 || lineFrom >= lineCount || lineTo < 0 ||
                lineTo >= lineCount)
                return false;
            auto clampCol = [ed](int line, int col1based) {
                const QString t = ed->text(line);
                int len = t.size();
                while (len > 0 &&
                       (t.at(len - 1) == QLatin1Char('\n') ||
                        t.at(len - 1) == QLatin1Char('\r')))
                    --len;
                // col counts UTF-16 units; QScintilla indexes code points.
                return NpText::utf16ToCodePointIndex(t.left(len), col1based - 1);
            };
            m_tabs->setCurrentIndex(tabIndex);
            ed->setSelection(lineFrom, clampCol(lineFrom, startCol), lineTo,
                             clampCol(lineTo, endCol));
            ed->setFocus();
            return true;
        };
        host.setLanguage = [this](int tabIndex, const QString &lang) {
            auto *ed = m_tabs->editorAt(tabIndex);
            if (!ed) return false;
            // Validate through the same factory the Language menu feeds.
            QsciLexer *probe = createLexerForLanguage(lang, nullptr);
            if (!probe) return false;
            delete probe;
            ed->setLanguage(lang);
            if (m_tabs->currentIndex() == tabIndex)
                m_statusBar->updateLanguage(lang);
            return true;
        };
        host.compareTabs = [this](int a, int b) {
            // Same code path as Tools → Compare Two Open Tabs, with
            // explicit indices instead of current/next.
            if (a < 0 || b < 0 || a >= m_tabs->count() ||
                b >= m_tabs->count() || a == b)
                return false;
            auto *left = m_tabs->editorAt(a);
            auto *right = m_tabs->editorAt(b);
            if (!left || !right) return false;
            const QString leftName = left->filePath().isEmpty()
                ? m_tabs->tabText(a)
                : QFileInfo(left->filePath()).fileName();
            const QString rightName = right->filePath().isEmpty()
                ? m_tabs->tabText(b)
                : QFileInfo(right->filePath()).fileName();
            auto *dlg = new CompareDialog(left->text(), leftName,
                                          right->text(), rightName, this);
            dlg->setAttribute(Qt::WA_DeleteOnClose);
            dlg->show(); // non-modal, user closes it — visibly reversible
            return true;
        };
        host.formatText = [](const QString &kind, const QString &text,
                             QString *errorOut) -> QString {
            // Pure function over the SAME rustbridge calls fmtpanel /
            // sqlfmtpanel use. Never touches any buffer.
            QString out;
            try {
                if (kind == QLatin1String("json")) {
                    // v0.1.126 (NP-09): validate BEFORE formatting, on the MCP
                    // path only.
                    //
                    // RustCore::formatJson is the JSON panel's auto-fixer: it
                    // closes unbalanced brackets, strips trailing commas and
                    // quotes bare keys. In the panel a human sees that happen
                    // and can undo it. Over MCP nobody does — so `[1,2` came
                    // back as `[1,2]` with isError:false, and an agent that
                    // formatted a truncated file then wrote it back had
                    // fabricated data the user never had. The tool's own
                    // description has always said "Fails on invalid JSON";
                    // this makes that true. The panel keeps its fixer.
                    // The formatter's own verdict, verbatim: "not valid JSON:
                    // line L, column C: ..." or a size limit (a valid file over
                    // the limit is never called invalid, never a silent no-op).
                    const QString refusal = RustCore::jsonFormatRefusal(text, 4, false);
                    if (!refusal.isEmpty()) {
                        if (errorOut) *errorOut = refusal;
                        return QString();
                    }
                    out = RustCore::formatJson(text);
                }
                else if (kind == QLatin1String("sql"))
                    out = RustCore::formatSql(text);
                else if (kind == QLatin1String("html")) {
                    QString msg;
                    out = RustCore::formatHtml(text, 2, &msg);
                    if (!msg.isEmpty()) {
                        if (errorOut)
                            *errorOut = QStringLiteral("HTML formatter declined: %1").arg(msg);
                        return QString();
                    }
                }
            } catch (const std::exception &e) {
                if (errorOut)
                    *errorOut = QString::fromUtf8(e.what());
                return QString();
            } catch (...) {
                if (errorOut) *errorOut = QStringLiteral("formatter failed");
                return QString();
            }
            if (out.isEmpty() && errorOut)
                *errorOut = QStringLiteral("formatter returned empty output");
            return out;
        };
        host.notesRoot = [] { return NotesPanel::defaultNotesFolder(); };
        // ── Phase 0A — language SSOT surface for the MCP bridge. ──
        host.knownLanguages = [] { return allKnownLanguageTokens(); };
        host.resolveLanguage = [](const QString &in) {
            return resolveLanguageToken(in);
        };
        // ── v0.1.118 WRITE tier — each lambda reuses the SAME Editor/save
        //    path the equivalent menu action uses, wrapped in one undo step.
        //    The bridge calls them only after the human clicks Approve. ──
        host.approvalParent = [this]() -> QWidget * { return this; };
        host.hasSelection = [this](int i) {
            auto *ed = m_tabs->editorAt(i);
            return ed && ed->hasSelectedText();
        };
        host.insertText = [this](int i, int line, int col,
                                 const QString &text) {
            auto *ed = m_tabs->editorAt(i);
            if (!ed) return false;
            ed->beginUndoAction();
            if (line >= 1) {
                if (line - 1 >= ed->lines()) {
                    ed->endUndoAction();
                    return false;
                }
                // Clamp col to the line's text length (EOL chars excluded)
                // so an over-long col lands at line end, never on the next
                // line past the \n.
                const QString lineText = ed->text(line - 1);
                int len = lineText.size();
                while (len > 0 && (lineText.at(len - 1) == QLatin1Char('\n') ||
                                   lineText.at(len - 1) == QLatin1Char('\r')))
                    --len;
                // col counts UTF-16 units; QScintilla indexes code points.
                ed->insertAt(text, line - 1,
                             NpText::utf16ToCodePointIndex(lineText.left(len), col - 1));
            } else {
                ed->insert(text); // at cursor
            }
            ed->endUndoAction();
            return true;
        };
        host.replaceSelection = [this](int i, const QString &text) {
            auto *ed = m_tabs->editorAt(i);
            if (!ed || !ed->hasSelectedText()) return false;
            ed->beginUndoAction();
            ed->replaceSelectedText(text);
            ed->endUndoAction();
            return true;
        };
        host.applyEdit = [this](int i, const QString &find,
                                const QString &replace, bool all) {
            auto *ed = m_tabs->editorAt(i);
            if (!ed) return -1;
            int count = 0;
            ed->beginUndoAction();
            // Literal (non-regex), case-sensitive, NO wrap: the scan always
            // terminates at EOF even when `replace` contains `find`.
            bool found = ed->findFirst(find, false, true, false, false, true,
                                       0, 0, false);
            while (found) {
                ed->replace(replace);
                ++count;
                if (!all) break;
                found = ed->findNext();
            }
            ed->endUndoAction();
            return count;
        };
        host.saveTab = [this](int i) {
            auto *ed = m_tabs->editorAt(i);
            // Untitled tabs are refused by the bridge before this runs; the
            // re-check keeps a Save As dialog impossible on any path.
            if (!ed || ed->filePath().isEmpty()) return false;
            if (!ed->saveFile()) return false;  // the bridge reports saveError(i)
            updateTabTitle(i);
            ed->updateGitGutter();
            if (m_fileWatcher) {
                const QString path = ed->filePath();
                m_fileTimestamps[path] = QFileInfo(path).lastModified();
            }
            return true;
        };
        // v0.1.121 (issue #4): "Save As" to an explicit path the bridge has
        // already validated (absolute, parent folder exists). Same headless
        // path as host.saveTab — Editor::saveFile(path) — never a dialog.
        host.saveError = [this](int i) {
            auto *ed = m_tabs->editorAt(i);
            return ed ? ed->lastSaveError() : QString();
        };
        host.saveTabAs = [this](int i, const QString &path) {
            auto *ed = m_tabs->editorAt(i);
            if (!ed || path.isEmpty()) return false;
            if (!ed->saveFile(path)) return false;
            updateTabTitle(i);
            ed->updateGitGutter();
            if (m_fileWatcher) {
                const QString saved = ed->filePath();
                m_fileTimestamps[saved] = QFileInfo(saved).lastModified();
            }
            return true;
        };
        // ── v0.1.119 depth wave — each lambda reuses the SAME real code path
        //    the equivalent feature uses (git_tools, DbConnections classifier
        //    + runQuery, NotesStorage/NotesTodos, DiagramView export). ──
        // READ: Noter reminders (unbucketed; the bridge buckets them).
        host.reminders = [this]() -> QJsonArray {
            QJsonArray arr;
            // A read must not create the Noter DB for someone who never used it.
            if (!m_noterReminderEngine && Config::instance().noterInUse != 1)
                return arr;
            ensureNoterReminderService(); // idempotent; guarantees m_noterTodos
            if (!m_noterTodos) return arr;
            const QVector<TodoRow> rows = m_noterTodos->allScheduledReminders();
            for (const TodoRow &r : rows) {
                if (!r.reminderAt.isValid()) continue;
                QJsonObject o;
                o[QStringLiteral("id")] = r.id; // delete/snooze/dismiss_reminder
                o[QStringLiteral("note_file")] =
                    QDir::toNativeSeparators(r.sourceFile);
                o[QStringLiteral("note_title")] =
                    r.meetingTitle.isEmpty()
                        ? QFileInfo(r.sourceFile).fileName()
                        : r.meetingTitle;
                o[QStringLiteral("due_iso")] =
                    r.reminderAt.toUTC().toString(Qt::ISODate);
                arr.append(o);
            }
            return arr;
        };
        // READ: read-only git — reuses git_tools.cpp (no new QProcess path).
        host.runGit = [this](const QString &sub, const QJsonObject &args,
                             QString *err) -> QString {
            // Candidate roots: the workspace (Explorer) folder first, then the
            // current file's directory — so git "just works" on an open repo
            // file even when the workspace folder isn't itself a repository.
            QStringList roots;
            const QString wsRoot = workspaceFolder();
            if (!wsRoot.isEmpty()) roots << wsRoot;
            if (auto *ed = currentEditor())
                if (!ed->filePath().isEmpty()) {
                    const QString fdir =
                        QFileInfo(ed->filePath()).absolutePath();
                    if (!roots.contains(fdir)) roots << fdir;
                }
            // Last resort (issue #3): the process launch directory, so git
            // still resolves when no folder is open and every tab is untitled
            // (an agent launched Notepatra from inside the repo). Appended
            // LAST — the workspace and the file's own directory always win.
            if (!m_startupCwd.isEmpty() && !roots.contains(m_startupCwd))
                roots << m_startupCwd;
            if (roots.isEmpty()) {
                if (err) *err = QStringLiteral("no workspace folder open");
                return QString();
            }
            QJsonObject a = args;
            if (sub == QLatin1String("log") &&
                a.contains(QLatin1String("limit")))
                a[QStringLiteral("max_count")] = a.value(QLatin1String("limit"));
            if (sub == QLatin1String("show") &&
                a.contains(QLatin1String("ref")))
                a[QStringLiteral("commit")] = a.value(QLatin1String("ref"));
            AiTools::ToolCall call;
            call.name = QStringLiteral("git_") + sub;
            call.args = a;
            auto runOnce = [&](const QString &root) -> AiTools::ToolResult {
                if (sub == QLatin1String("status"))
                    return GitTools::executeGitStatus(call, root);
                if (sub == QLatin1String("diff"))
                    return GitTools::executeGitDiff(call, root);
                if (sub == QLatin1String("log"))
                    return GitTools::executeGitLog(call, root);
                if (sub == QLatin1String("show"))
                    return GitTools::executeGitShow(call, root);
                if (sub == QLatin1String("branch"))
                    return GitTools::executeGitBranchList(call, root);
                AiTools::ToolResult e;
                e.isError = true;
                e.content =
                    QStringLiteral("{\"message\":\"unknown git subcommand\"}");
                return e;
            };
            // Workspace root wins when it is a repo; otherwise fall through to
            // the file's repo so an agent editing a repo file always gets git.
            AiTools::ToolResult res = runOnce(roots.first());
            for (int i = 1; i < roots.size() && res.isError; ++i)
                res = runOnce(roots.at(i));
            if (res.isError) {
                const QJsonObject body =
                    QJsonDocument::fromJson(res.content.toUtf8()).object();
                QString msg = body.value(QLatin1String("message")).toString();
                if (msg.isEmpty())
                    msg = res.errorKind.isEmpty()
                              ? QStringLiteral("git error")
                              : res.errorKind;
                if (err) *err = msg;
                return QString();
            }
            return res.content;
        };
        // READ: .npd source of a diagram tab (for validate_npd tab_index).
        host.diagramSource = [this](int i, QString *out) -> bool {
            auto *de = qobject_cast<DiagramEditor *>(m_tabs->widget(i));
            if (!de) return false;
            if (out) *out = de->npdText();
            return true;
        };
        // READ: SELECT-only SQL through the REAL classifier + runQuery.
        host.runSql = [this](const QString &sql, const QString &csvPath,
                             QString *err) -> QJsonObject {
            // restrictFilesystem=true: the MCP sandbox must never become an
            // arbitrary-file-read primitive via DuckDB's read_text/read_csv_auto/
            // read_blob/… table functions (all read-only SQL, so the base
            // classifier passes them). The desktop data-analyst calls classifySql
            // WITHOUT this flag, so a power user typing read_csv_auto('x.csv')
            // in the SQL console is unaffected.
            // The engine is DuckDB (a CSV in Full) or SQLite (a CSV in Lite,
            // or no CSV): neither needs MySQL's reading of '--'.
#ifdef NOTEPATRA_HAVE_DUCKDB
            const QString engineDriver =
                csvPath.isEmpty() ? QStringLiteral("QSQLITE") : QStringLiteral("DUCKDB");
#else
            const QString engineDriver = QStringLiteral("QSQLITE");
#endif
            const DbConnections::SqlVerdict v = DbConnections::classifySql(
                sql, /*restrictFilesystem=*/true, /*strictBatch=*/false, engineDriver);
            if (!(v.singleStatement && v.readOnly)) {
                if (err)
                    *err = v.reason.isEmpty()
                        ? QStringLiteral("query is not read-only (SELECT only)")
                        : QStringLiteral("query rejected: %1").arg(v.reason);
                return QJsonObject();
            }
            DbConnections::Record rec;
            rec.usedBy = QString::fromLatin1(QT_TRANSLATE_NOOP("DuckDb", "a query from an MCP client"));
            QString engine;
            if (!csvPath.isEmpty()) {
                // Confine csv_path to the workspace root the git verbs use
                // (FileExplorer::rootPath), via the SAME resolveSafePath helper:
                // canonicalize + symlink-escape rejection + credential deny-list.
                // Also require an EXISTING regular file (resolveSafePath already
                // rejects non-existent paths; the isFile() guard blocks a
                // directory canonicalizing cleanly). When no folder root is open
                // the root is empty and resolveSafePath rejects everything —
                // matching the git verbs' behavior.
                // Deliberately NOT the workspaceRoot fallback: csv sandbox root
                // stays folder-open-only.
                const QString wsRoot =
                    m_explorer ? m_explorer->workspaceRoot() : QString();
                QString csvCanon;
                if (!AiTools::resolveSafePath(csvPath, wsRoot, &csvCanon,
                                              nullptr)
                    || !QFileInfo(csvCanon).isFile()) {
                    if (err) *err = QStringLiteral("csv_path is not an allowed file");
                    return QJsonObject();
                }
#ifdef NOTEPATRA_HAVE_DUCKDB
                rec.driver = QStringLiteral("DUCKDB");
                rec.database = csvCanon;
                // Engine-level filesystem sandbox — the AUTHORITATIVE control
                // that stops this MCP path becoming an arbitrary-host-file-read
                // primitive. openDuckDbForRecord materializes the CSV into an
                // in-memory table (one read) then issues `SET
                // enable_external_access=false`, so the untrusted SQL can query
                // `data` but the DuckDB replacement scan (SELECT * FROM
                // '/etc/passwd') and read_text/read_csv_auto/read_blob/glob all
                // fail at the engine — the classifier denylist is now only
                // defense-in-depth.
                rec.sandboxFilesystem = true;
                engine = QStringLiteral("duckdb");
#else
                // v0.1.133: Lite answers from an in-memory SQLite copy (table
                // `data`, also `csv`); the read-only gate above already ran.
                return mcpQueryCsvSqlite(csvCanon, sql, err);
#endif
            } else {
                rec.driver = QStringLiteral("QSQLITE");
                rec.database = QStringLiteral(":memory:");
                engine = QStringLiteral("sqlite");
            }
            // Fetch one past the bridge's 200-row cap so truncation is exact;
            // allowMutation=false is the second, engine-level read-only gate.
            const DbConnections::QueryResult qr =
                DbConnections::runQuery(rec, sql, 201, false, nullptr);
            if (!qr.ok) {
                if (err)
                    *err = qr.error.isEmpty() ? QStringLiteral("query failed")
                                              : qr.error;
                return QJsonObject();
            }
            QJsonArray cols;
            for (const QString &c : qr.columns) cols.append(c);
            QJsonArray rows;
            for (const QVector<QString> &row : qr.rows) {
                QJsonArray jr;
                for (const QString &cell : row) jr.append(cell);
                rows.append(jr);
            }
            QJsonObject out;
            out[QStringLiteral("columns")] = cols;
            out[QStringLiteral("rows")] = rows;
            out[QStringLiteral("truncated")] = qr.truncated;
            out[QStringLiteral("engine")] = engine;
            return out;
        };
        // ACT: open a Noter note in the Noter tab (path already root-confined).
        host.openNote = [this](const QString &absFile,
                               QString *err) -> QString {
            NotesPanel *noter = ensureNoterTab();
            if (!noter) {
                if (err) *err = QStringLiteral("could not open Noter");
                return QString();
            }
            int idx = -1;
            findNoterPanel(&idx);
            if (idx >= 0) m_tabs->setCurrentIndex(idx);
            noter->openNoteFile(absFile);
            NotesStorage storage(NotesPanel::defaultNotesFolder());
            return storage.displayTitleForFile(absFile);
        };
        // WRITE: create a Noter note the way Noter does (Inbox, shell HTML).
        host.createNote = [this](const QString &title, const QString &body,
                                 QString *err) -> QString {
            const QString root = NotesPanel::defaultNotesFolder();
            const QString inbox = root + QStringLiteral("/Inbox");
            QDir().mkpath(inbox);
            NotesStorage storage(root);
            const QDateTime now = QDateTime::currentDateTime();
            QString html = storage.newNoteHtml(title, now, QStringList());
            html = mcpInjectNoteBody(html, body);
            html = NotesStorage::withTitleMeta(html, title);
            const QString stamp =
                now.toString(QStringLiteral("yyyy-MM-dd-hhmmss"));
            QString abs;
            for (int seq = 1; seq < 1000; ++seq) {
                abs = inbox + QLatin1Char('/') +
                      QStringLiteral("%1-noter-%2.html")
                          .arg(stamp)
                          .arg(seq, 2, 10, QLatin1Char('0'));
                if (!QFileInfo::exists(abs)) break;
            }
            QString saveErr;
            if (!storage.saveNote(abs, html, &saveErr)) {
                if (err)
                    *err = saveErr.isEmpty()
                               ? QStringLiteral("could not save note")
                               : saveErr;
                return QString();
            }
            if (NotesPanel *np = findNoterPanel()) np->refreshFromDisk();
            return QFileInfo(abs).absoluteFilePath();
        };
        // WRITE: append a paragraph to an existing note (root-confined).
        host.appendNote = [this](const QString &absFile, const QString &text,
                                 QString *err) -> bool {
            NotesStorage storage(NotesPanel::defaultNotesFolder());
            QString readErr;
            QString html = storage.readNote(absFile, &readErr);
            if (html.isEmpty()) {
                if (err)
                    *err = readErr.isEmpty()
                               ? QStringLiteral("could not read note")
                               : readErr;
                return false;
            }
            html = mcpInjectNoteBody(html, text);
            QString saveErr;
            if (!storage.saveNote(absFile, html, &saveErr)) {
                if (err)
                    *err = saveErr.isEmpty()
                               ? QStringLiteral("could not save note")
                               : saveErr;
                return false;
            }
            storage.invalidateTitleCache(absFile);
            if (NotesPanel *np = findNoterPanel()) np->refreshFromDisk();
            return true;
        };
        // WRITE: bind a reminder to a note exactly like the UI does.
        host.setReminder = [this](const QString &absFile, const QDateTime &due,
                                  QString *err) -> bool {
            ensureNoterReminderService();
            if (!m_noterTodos) {
                if (err) *err = QStringLiteral("reminder store unavailable");
                return false;
            }
            NotesStorage storage(NotesPanel::defaultNotesFolder());
            QString title = storage.displayTitleForFile(absFile);
            if (title.isEmpty()) title = QFileInfo(absFile).fileName();
            const QString rid =
                m_noterTodos->setNoteReminder(absFile, title, due);
            if (rid.isEmpty()) {
                if (err) *err = QStringLiteral("could not set reminder");
                return false;
            }
            if (NotesPanel *np = findNoterPanel()) np->refreshFromDisk();
            return true;
        };
        // WRITE: render an open .npd tab off-screen via DiagramView::exportTo.
        host.exportDiagram = [this](int i, const QString &path,
                                    const QString &format,
                                    QString *err) -> bool {
            auto *de = qobject_cast<DiagramEditor *>(m_tabs->widget(i));
            if (!de) {
                if (err) *err = QStringLiteral("not a diagram tab");
                return false;
            }
            DiagramView view; // off-screen; same route as npd_render_qt.cpp
            view.resize(1000, 800);
            view.setSource(de->npdText());
            // v0.1.133 (D13): render to a sibling temp file, then replace the
            // target in one step; the real DiagramView error is reported.
            QTemporaryFile tmp(path + QStringLiteral(".npexport-XXXXXX"));
            tmp.setAutoRemove(true);
            if (!tmp.open()) {
                if (err) *err = QStringLiteral("could not create a temporary "
                                               "file next to %1")
                                    .arg(QDir::toNativeSeparators(path));
                return false;
            }
            const QString tmpPath = tmp.fileName();
            tmp.close();
            // Empty placeholder only reserved the name; the PDF writer judges
            // success by existence, so let the exporter create it afresh.
            QFile::remove(tmpPath);
            QString viewErr;
            QObject::connect(&view, &DiagramView::renderError, &view,
                             [&viewErr](const QString &m) { viewErr = m; });
            if (!view.exportTo(format, tmpPath)) {
                if (err)
                    *err = viewErr.isEmpty()
                               ? QStringLiteral("could not export to %1")
                                     .arg(QDir::toNativeSeparators(path))
                               : QString(viewErr).replace(tmpPath, path);
                return false;
            }
            {
                QFile f(tmpPath);
                if (f.open(QIODevice::ReadWrite)) NpAtomic::syncData(f);
            }
            QString replaceErr;
            if (!NpAtomic::replaceFile(tmpPath, path, &replaceErr)) {
                if (err) *err = replaceErr;
                return false;
            }
            return true;
        };
        host.diagramExportFormats = [] {
            QStringList out;
            for (const QString &f : DiagramView::supportedExportFormats())
                out << f.toLower();
            return out;
        };
        // ACT: create a Diagram tab via the same helper the menu uses.
        host.createDiagram = [this](const QString &source, const QString &title) {
            return newDiagramTab(source, title);
        };
        // WRITE: replace a DiagramEditor's .npd source (canvas re-renders).
        host.setDiagramSource = [this](int i, const QString &src) -> bool {
            auto *de = qobject_cast<DiagramEditor *>(m_tabs->widget(i));
            if (!de) return false;
            de->setNpdText(src);
            return true;
        };
        // ACT: reveal/focus the Noter tab — same path as the "+ Noter" UI.
        host.openNoter = [this]() -> bool {
            return ensureNoterTab() != nullptr;
        };
        // ── Phase 2: Data-analyst + Charts ──
        // READ: sanitized saved-connection list — name/driver/database only,
        // never credentials.
        host.listConnections = [] {
            QJsonArray out;
            const QVector<DbConnections::Record> recs = DbConnections::loadAll();
            for (const DbConnections::Record &r : recs) {
                QJsonObject o;
                o[QStringLiteral("name")] = r.name;
                o[QStringLiteral("driver")] = r.driver;
                o[QStringLiteral("database")] = r.database;
                // The MCP surface is read-only by construction (allowMutation
                // is false everywhere it can reach a named connection).
                o[QStringLiteral("read_only")] = true;
                out.append(o);
            }
            return out;
        };
        // Pure classification for the bridge's export fail-fast.
        host.classifySqlReadOnly = [](const QString &name, const QString &sql,
                                      QString *reason) {
            DbConnections::Record known;  // its driver picks the engines' reading
            const QString driver =
                DbConnections::findByName(name, &known) ? known.driver : QString();
            const DbConnections::SqlVerdict v = DbConnections::classifySql(
                sql, /*restrictFilesystem=*/true, /*strictBatch=*/false, driver);
            if (v.singleStatement && v.readOnly) return true;
            if (reason)
                *reason = v.reason.isEmpty()
                              ? QStringLiteral("query is not read-only (SELECT only)")
                              : v.reason;
            return false;
        };
        // READ: SELECT-only query on a SAVED connection (what run_sql can't reach).
        host.runNamedQuery = [](const QString &name, const QString &sql,
                                int maxRows, QString *err) -> QJsonObject {
            DbConnections::Record known;  // its driver picks the engines' reading
            const QString driver =
                DbConnections::findByName(name, &known) ? known.driver : QString();
            const DbConnections::SqlVerdict v = DbConnections::classifySql(
                sql, /*restrictFilesystem=*/true, /*strictBatch=*/false, driver);
            if (!(v.singleStatement && v.readOnly)) {
                if (err)
                    *err = v.reason.isEmpty()
                               ? QStringLiteral("query is not read-only (SELECT only)")
                               : QStringLiteral("query rejected: %1").arg(v.reason);
                return QJsonObject();
            }
            DbConnections::Record rec;
            if (!DbConnections::findByName(name, &rec)) {
                if (err) *err = QStringLiteral("no connection named: %1").arg(name);
                return QJsonObject();
            }
            if (rec.driver.compare(QLatin1String("DUCKDB"), Qt::CaseInsensitive) == 0) {
#ifdef NOTEPATRA_HAVE_DUCKDB
                rec.sandboxFilesystem = true; // engine-level file-read lockdown
                rec.usedBy = QString::fromLatin1(QT_TRANSLATE_NOOP("DuckDb", "a query from an MCP client"));
#else
                if (err)
                    *err = QStringLiteral(
                        "this connection requires the Full edition (DuckDB)");
                return QJsonObject();
#endif
            }
            const DbConnections::QueryResult qr =
                DbConnections::runQuery(rec, sql, maxRows, /*allowMutation=*/false,
                                        nullptr);
            if (!qr.ok) {
                if (err)
                    *err = qr.error.isEmpty() ? QStringLiteral("query failed")
                                              : qr.error;
                return QJsonObject();
            }
            QJsonArray cols;
            for (const QString &c : qr.columns) cols.append(c);
            QJsonArray rows;
            for (const QVector<QString> &row : qr.rows) {
                QJsonArray jr;
                for (const QString &cell : row) jr.append(cell);
                rows.append(jr);
            }
            QString engine = QStringLiteral("odbc");
            if (rec.driver == QLatin1String("QSQLITE"))
                engine = QStringLiteral("sqlite");
            else if (rec.driver == QLatin1String("QPSQL"))
                engine = QStringLiteral("postgres");
            else if (rec.driver == QLatin1String("QMYSQL"))
                engine = QStringLiteral("mysql");
            else if (rec.driver == QLatin1String("DUCKDB"))
                engine = QStringLiteral("duckdb");
            QJsonObject out;
            out[QStringLiteral("columns")] = cols;
            out[QStringLiteral("rows")] = rows;
            out[QStringLiteral("truncated")] = qr.truncated;
            out[QStringLiteral("engine")] = engine;
            return out;
        };
        // READ: table list over a saved connection.
        host.listTables = [](const QString &name, QString *err) -> QJsonArray {
            DbConnections::Record rec;
            if (!DbConnections::findByName(name, &rec)) {
                if (err) *err = QStringLiteral("no connection named: %1").arg(name);
                return QJsonArray();
            }
            if (rec.driver.compare(QLatin1String("DUCKDB"), Qt::CaseInsensitive) == 0) {
#ifdef NOTEPATRA_HAVE_DUCKDB
                rec.sandboxFilesystem = true; // engine-level file-read lockdown
                rec.usedBy = QString::fromLatin1(QT_TRANSLATE_NOOP("DuckDb", "a query from an MCP client"));
#else
                if (err)
                    *err = QStringLiteral(
                        "this connection requires the Full edition (DuckDB)");
                return QJsonArray();
#endif
            }
            bool ok = true;
            const QStringList tables = DbConnections::listTables(rec, &ok);
            if (!ok) {
                if (err) *err = QStringLiteral("could not connect to: %1").arg(name);
                return QJsonArray();
            }
            QJsonArray out;
            for (const QString &t : tables) out.append(t);
            return out;
        };
        // ACT: reveal the AI dock in Data Analyst mode.
        host.openDataAnalyst = [this]() -> bool {
            if (!m_aiDockPanel) return false;
            showAiDockForInvocation();
            m_aiDockPanel->showDataMode();
            return true;
        };
#ifdef NOTEPATRA_WITH_WEBENGINE
        // ACT: inline chart card in the Data transcript (Full/WebEngine only).
        host.renderChart = [this](const QJsonObject &spec, const QString &title,
                                  QString *err) -> QJsonObject {
            const QJsonObject vl = mcpChartToVegaLite(spec, err);
            if (vl.isEmpty()) return QJsonObject();
            if (!m_aiDockPanel) {
                if (err) *err = QStringLiteral("AI panel unavailable");
                return QJsonObject();
            }
            showAiDockForInvocation();
            m_aiDockPanel->showDataMode();
            VegaChartRenderer *r = m_aiDockPanel->addChartCard(vl, title);
            QJsonObject out;
            out[QStringLiteral("chart_id")] = r->chartId();
            out[QStringLiteral("rendered")] = !r->isLiteStub();
            return out;
        };
        // WRITE: off-screen render + async export → file (Full/WebEngine only).
        host.exportChart = [this](const QJsonObject &spec, const QString &path,
                                  const QString &format, int scale,
                                  QString *err) -> bool {
            const QJsonObject vl = mcpChartToVegaLite(spec, err);
            if (vl.isEmpty()) return false;
            VegaChartRenderer renderer;
            renderer.setAttribute(Qt::WA_DontShowOnScreen);
            renderer.resize(900, 600);
            renderer.show(); // realizes the WebEngine page off-screen
            // Bounded wait for the first render before exporting.
            {
                QEventLoop loop;
                bool done = false;
                QObject::connect(&renderer, &VegaChartRenderer::renderReady,
                                 &loop, [&] { done = true; loop.quit(); });
                QObject::connect(&renderer, &VegaChartRenderer::renderError,
                                 &loop, [&](const QString &m) {
                                     if (err) *err = m;
                                     loop.quit();
                                 });
                QTimer::singleShot(20000, &loop, [&] { loop.quit(); });
                renderer.setSpec(vl);
                if (!done) loop.exec();
                if (!done) {
                    if (err && err->isEmpty())
                        *err = QStringLiteral("chart render timed out");
                    return false;
                }
            }
            QByteArray bytes;
            {
                QEventLoop loop;
                bool got = false;
                auto cb = [&](const QByteArray &b) {
                    bytes = b;
                    got = true;
                    loop.quit();
                };
                if (format == QLatin1String("png"))
                    renderer.exportPngAsync(scale, cb);
                else if (format == QLatin1String("svg"))
                    renderer.exportSvgAsync(cb);
                else if (format == QLatin1String("html"))
                    renderer.exportHtmlAsync(cb);
                else
                    renderer.exportSpecAsync(cb);
                QTimer::singleShot(20000, &loop, [&] { loop.quit(); });
                if (!got) loop.exec();
            }
            if (bytes.isEmpty()) {
                if (err && err->isEmpty())
                    *err = QStringLiteral("chart export produced no data");
                return false;
            }
            // v0.1.133 (D13): temp-then-replace; a failed write leaves the
            // old file intact instead of truncated.
            QSaveFile f(path);
            if (!f.open(QIODevice::WriteOnly) ||
                f.write(bytes) != bytes.size() || !f.commit()) {
                if (err) *err = QStringLiteral("could not write: %1 (%2)")
                                    .arg(QDir::toNativeSeparators(path),
                                         f.errorString());
                return false;
            }
            return true;
        };
#endif
        // ── v0.1.133: tabs, editing, view, pure tools. Every op calls the
        //    function the menu calls; nothing here opens a dialog. ──
        host.tabAction = [this, dirtyState](int i, const QString &op, const QJsonObject &a,
                                            QString *err) -> QJsonObject {
            QJsonObject r;
            QWidget *w = m_tabs->widget(i);
            auto *ed = m_tabs->editorAt(i);
            if (!w) {
                *err = QStringLiteral("no tab at index %1").arg(i);
                return r;
            }
            if (op == QLatin1String("activate_tab")) {
                m_tabs->setCurrentIndex(i);
                r[QStringLiteral("active")] = true;
            } else if (op == QLatin1String("set_title")) {
                m_tabs->setTabText(i, a.value(QLatin1String("title")).toString());
            } else if (op == QLatin1String("close_tab")) {
                // The card-less close: only a tab that provably loses nothing.
                // An open Noter note is written first (as closing it would).
                if (auto *np = qobject_cast<NotesPanel *>(w)) np->saveCurrentNote();
                if (const int d = dirtyState(i); d != 0) { // the bridge checked; never prompt
                    *err = d > 0 ? QStringLiteral("tab has unsaved changes")
                                 : QStringLiteral("this kind of tab cannot report unsaved "
                                                  "work; closing it needs approval");
                    return r;
                }
                closeTab(i);
            } else if (!ed && op != QLatin1String("set_preview")) {
                *err = QStringLiteral("tab %1 is not a text editor").arg(i);
            } else if (op == QLatin1String("set_read_only")) {
                ed->setReadOnly(a.value(QLatin1String("on")).toBool());
                r[QStringLiteral("read_only")] = ed->isReadOnly();
            } else if (op == QLatin1String("bookmarks")) {
                const QString act = a.value(QLatin1String("action")).toString();
                if (act == QLatin1String("toggle")) {
                    const int l = a.value(QLatin1String("line")).toInt() - 1;
                    if (l < 0 || l >= ed->lines()) {
                        *err = QStringLiteral("line %1 is past the end (%2 lines)")
                                   .arg(l + 1).arg(ed->lines());
                        return r;
                    }
                    // Search > Bookmarks > Toggle Bookmark, at a given line.
                    if (ed->markersAtLine(l) & 1) ed->markerDelete(l, 0);
                    else ed->markerAdd(l, 0);
                    r[QStringLiteral("line")] = l + 1;
                    r[QStringLiteral("bookmarked")] = bool(ed->markersAtLine(l) & 1);
                } else if (act == QLatin1String("clear")) {
                    ed->markerDeleteAll(0); // Clear All Bookmarks
                }
                QJsonArray lines;
                for (int l = ed->markerFindNext(0, 1); l >= 0;
                     l = ed->markerFindNext(l + 1, 1))
                    lines.append(l + 1);
                r[QStringLiteral("lines")] = lines;
            } else if (op == QLatin1String("fold")) {
                // View > Fold All toggles; MCP asks for a direction, so fold
                // contracts explicitly and unfold is the menu's clearFolds().
                if (a.value(QLatin1String("action")).toString() == QLatin1String("fold_all"))
                    ed->SendScintilla(QsciScintillaBase::SCI_FOLDALL,
                                      QsciScintillaBase::SC_FOLDACTION_CONTRACT);
                else
                    ed->clearFolds();
                r[QStringLiteral("action")] = a.value(QLatin1String("action"));
            } else if (op == QLatin1String("set_preview")) {
                if (!m_previewAct) {
                    *err = QStringLiteral("no preview pane in this window");
                    return r;
                }
                m_tabs->setCurrentIndex(i);
                const bool on = a.value(QLatin1String("on")).toBool();
                if (m_previewAct->isChecked() != on) m_previewAct->setChecked(on);
                else if (on && m_previewPane) m_previewPane->setSource(currentEditor());
                r[QStringLiteral("on")] = m_previewAct->isChecked();
            } else if (op == QLatin1String("compare_with_file")) {
                // Tools > Compare with File..., with the path given instead
                // of picked (the bridge has already deny-checked it).
                const QString path = a.value(QLatin1String("path")).toString();
                QFile file(path);
                if (!file.open(QIODevice::ReadOnly)) {
                    *err = QStringLiteral("could not read %1")
                               .arg(QDir::toNativeSeparators(path));
                    return r;
                }
                QString rightText = NpText::decodeTextFile(file.readAll());
                QString leftName = ed->filePath().isEmpty()
                                       ? QStringLiteral("Current")
                                       : QFileInfo(ed->filePath()).fileName();
                auto *dlg = new CompareDialog(ed->text(), leftName, rightText,
                                              QFileInfo(path).fileName(), this);
                dlg->setAttribute(Qt::WA_DeleteOnClose);
                dlg->show();
                r[QStringLiteral("opened")] = true;
            } else {
                *err = QStringLiteral("unknown tab action: %1").arg(op);
            }
            return r;
        };
        host.editTab = [this](int i, const QString &op, const QJsonObject &a,
                              QString *err) -> QJsonObject {
            QJsonObject r;
            auto *ed = m_tabs->editorAt(i);
            if (op == QLatin1String("close_tab") && m_tabs->widget(i)) {
                // Any tab type: the card carried the consent (unsaved edits,
                // or a tab that cannot report them), so closeTab must not
                // prompt again; a Noter panel writes its note on close.
                if (ed) ed->setModified(false);
                else if (auto *de = qobject_cast<DiagramEditor *>(m_tabs->widget(i)))
                    de->setModified(false);
                closeTab(i);
                return r;
            }
            if (!ed) {
                *err = QStringLiteral("tab %1 is not a text editor").arg(i);
                return r;
            }
            const auto replaceWhole = [ed](const QString &out) {
                ed->beginUndoAction();
                ed->selectAll();
                ed->replaceSelectedText(out);
                ed->endUndoAction();
            };
            // One transform over the selection or the whole document, one
            // undo step; changed:false when the text came out identical.
            const auto transform = [ed, err, replaceWhole](
                                       const QString &scope,
                                       const std::function<QString(const QString &)> &fn)
                -> QJsonObject {
                QJsonObject o;
                if (scope == QLatin1String("selection")) {
                    if (!ed->hasSelectedText()) {
                        *err = QStringLiteral("no selection");
                        return o;
                    }
                    const QString in = ed->selectedText();
                    const QString out = fn(in);
                    o[QStringLiteral("changed")] = out != in;
                    if (out != in) {
                        ed->beginUndoAction();
                        ed->replaceSelectedText(out);
                        ed->endUndoAction();
                    }
                } else {
                    const QString in = ed->text();
                    const QString out = fn(in);
                    o[QStringLiteral("changed")] = out != in;
                    if (out != in) replaceWhole(out);
                }
                return o;
            };
            if (op == QLatin1String("undo") || op == QLatin1String("redo")) {
                const bool undo = op == QLatin1String("undo");
                const int steps = a.value(QLatin1String("steps")).toInt(1);
                int done = 0;
                for (; done < steps; ++done) {
                    if (undo ? !ed->isUndoAvailable() : !ed->isRedoAvailable()) break;
                    if (undo) ed->undo(); else ed->redo();
                }
                if (done == 0) *err = QStringLiteral("nothing to %1").arg(op);
                r[QStringLiteral("steps")] = done;
            } else if (op == QLatin1String("transform_lines")) {
                // Edit > Line Operations / Blank Operations: same RustCore
                // call, same mode number, per menu item.
                const QString o = a.value(QLatin1String("op")).toString();
                const int tw = ed->tabWidth();
                std::function<QString(const QString &)> fn;
                static const QStringList sorts = {
                    QStringLiteral("sort_asc"),     QStringLiteral("sort_desc"),
                    QStringLiteral("sort_int_asc"), QStringLiteral("sort_int_desc"),
                    QStringLiteral("sort_len_asc"), QStringLiteral("sort_len_desc")};
                if (sorts.contains(o)) {
                    const int m = sorts.indexOf(o);
                    fn = [m](const QString &t) { return RustCore::sortLines(t, m); };
                } else if (o == QLatin1String("dedupe")) {
                    fn = [](const QString &t) { return RustCore::removeDuplicates(t, 0); };
                } else if (o == QLatin1String("dedupe_consecutive")) {
                    fn = [](const QString &t) { return RustCore::removeDuplicates(t, 1); };
                } else if (o == QLatin1String("remove_empty")) {
                    fn = [](const QString &t) { return RustCore::removeEmptyLines(t, 0); };
                } else if (o == QLatin1String("remove_blank")) {
                    fn = [](const QString &t) { return RustCore::removeEmptyLines(t, 1); };
                } else if (o == QLatin1String("join")) {
                    fn = [](const QString &t) { return RustCore::joinLines(t, " "); };
                } else if (o == QLatin1String("reverse")) {
                    fn = [](const QString &t) { return RustCore::reverseLines(t); };
                } else if (o == QLatin1String("trim_trailing")) {
                    fn = [](const QString &t) { return RustCore::trimLines(t, 0); };
                } else if (o == QLatin1String("trim_leading")) {
                    fn = [](const QString &t) { return RustCore::trimLines(t, 1); };
                } else if (o == QLatin1String("trim_both")) {
                    fn = [](const QString &t) { return RustCore::trimLines(t, 2); };
                } else if (o == QLatin1String("tab_to_space")) {
                    fn = [tw](const QString &t) { return RustCore::convertWhitespace(t, tw, 0); };
                } else if (o == QLatin1String("space_to_tab")) {
                    fn = [tw](const QString &t) { return RustCore::convertWhitespace(t, tw, 1); };
                } else {
                    *err = QStringLiteral("unknown op: %1").arg(o);
                    return r;
                }
                r = transform(a.value(QLatin1String("scope")).toString(), fn);
            } else if (op == QLatin1String("convert_case")) {
                // Edit > Convert Case to: modes 0..4 in menu order.
                static const QStringList modes = {
                    QStringLiteral("upper"), QStringLiteral("lower"),
                    QStringLiteral("proper"), QStringLiteral("sentence"),
                    QStringLiteral("invert")};
                const int m = modes.indexOf(a.value(QLatin1String("mode")).toString());
                if (m < 0) {
                    *err = QStringLiteral("unknown mode");
                    return r;
                }
                const QString scope = a.value(QLatin1String("scope")).toString();
                r = transform(scope.isEmpty() ? QStringLiteral("selection") : scope,
                              [m](const QString &t) { return RustCore::convertCase(t, m); });
            } else if (op == QLatin1String("comment_lines")) {
                const int from = a.value(QLatin1String("start_line")).toInt() - 1;
                const int to = a.value(QLatin1String("end_line")).toInt() - 1;
                if (from < 0 || to < from || to >= ed->lines()) {
                    *err = QStringLiteral("lines %1-%2 are outside the document (%3 lines)")
                               .arg(from + 1).arg(to + 1).arg(ed->lines());
                    return r;
                }
                const bool block = a.value(QLatin1String("kind")).toString() ==
                                   QLatin1String("block");
                const Editor::CommentSyntax cs = Editor::commentSyntaxFor(ed->language());
                if (block ? (cs.blockOpen.isEmpty() || cs.blockClose.isEmpty())
                          : cs.line.isEmpty()) {
                    *err = QStringLiteral("%1 has no %2 comment syntax")
                               .arg(ed->language(),
                                    block ? QStringLiteral("block") : QStringLiteral("line"));
                    return r;
                }
                // Select the lines, then the Comment/Uncomment menu item.
                QString last = ed->text(to);
                while (last.endsWith(QLatin1Char('\n')) || last.endsWith(QLatin1Char('\r')))
                    last.chop(1);
                const QString before = ed->text();
                // The end index counts code points (QScintilla), not UTF-16
                // units: with emoji on the last line, last.size() reached
                // into the next line and commented it too.
                ed->setSelection(from, 0, to,
                                 NpText::utf16ToCodePointIndex(last, last.size()));
                const QString action = a.value(QLatin1String("action")).toString();
                if (action == QLatin1String("comment")) block ? ed->commentBlock() : ed->commentLine();
                else if (action == QLatin1String("uncomment")) block ? ed->uncommentBlock() : ed->uncommentLine();
                else block ? ed->toggleBlockComment() : ed->toggleComment();
                r[QStringLiteral("changed")] = ed->text() != before;
            } else if (op == QLatin1String("line_edit")) {
                const int l = a.value(QLatin1String("line")).toInt() - 1;
                const QString o = a.value(QLatin1String("op")).toString();
                if (l < 0 || l >= ed->lines()) {
                    *err = QStringLiteral("line %1 is past the end (%2 lines)")
                               .arg(l + 1).arg(ed->lines());
                    return r;
                }
                if ((o == QLatin1String("move_up") && l == 0) ||
                    (o == QLatin1String("move_down") && l >= ed->lines() - 1)) {
                    *err = QStringLiteral("line %1 cannot move %2").arg(l + 1)
                               .arg(o == QLatin1String("move_up") ? QStringLiteral("up")
                                                                  : QStringLiteral("down"));
                    return r;
                }
                // Edit > Line Operations, at the given line.
                ed->setCursorPosition(l, 0);
                ed->beginUndoAction();
                if (o == QLatin1String("duplicate")) ed->duplicateLine();
                else if (o == QLatin1String("delete")) ed->deleteLine();
                else if (o == QLatin1String("move_up")) ed->moveLineUp();
                else ed->moveLineDown();
                ed->endUndoAction();
                r[QStringLiteral("line_count")] = ed->lines();
            } else if (op == QLatin1String("set_eol")) {
                // Edit > EOL Conversion (the menu always converts).
                const QString eol = a.value(QLatin1String("eol")).toString();
                const QString name = eol == QLatin1String("crlf") ? QStringLiteral("Windows (CR LF)")
                                     : eol == QLatin1String("cr") ? QStringLiteral("Macintosh (CR)")
                                                                  : QStringLiteral("Unix (LF)");
                ed->beginUndoAction();
                ed->setEolModeByName(name, a.value(QLatin1String("convert")).toBool(true));
                ed->endUndoAction();
                if (m_tabs->currentIndex() == i) m_statusBar->updateEol(name);
                r[QStringLiteral("eol")] = ed->eolModeName();
            } else if (op == QLatin1String("set_encoding")) {
                const QString enc = a.value(QLatin1String("encoding")).toString();
                if (a.value(QLatin1String("mode")).toString() == QLatin1String("reinterpret")) {
                    // Encoding > Reinterpret bytes as (the bridge's card
                    // carried the discard consent the menu asks for).
                    if (NpTypingFlush::modifiedAfterFlush(ed) && !a.value(QLatin1String("discard_unsaved")).toBool()) {
                        *err = QStringLiteral("tab has unsaved changes");
                        return r;
                    }
                    if (!ed->reloadWithEncoding(enc, /*force=*/true)) {
                        *err = QStringLiteral("could not reload the file as %1").arg(enc);
                        return r;
                    }
                } else {
                    QString problem; // Encoding > Convert to
                    if (!ed->convertEncoding(enc, &problem)) {
                        *err = problem;
                        return r;
                    }
                }
                if (m_tabs->currentIndex() == i) m_statusBar->updateEncoding(enc);
                r[QStringLiteral("encoding")] = ed->encoding();
            } else if (op == QLatin1String("reload_tab")) {
                QString lerr; // File > Reload from Disk
                if (ed->filePath().isEmpty() || !ed->loadFile(ed->filePath(), &lerr)) {
                    *err = lerr.isEmpty() ? QStringLiteral("could not reload") : lerr;
                    return r;
                }
                updateTabTitle(i);
                r[QStringLiteral("reloaded")] = true;
            } else if (op == QLatin1String("rename_file")) {
                QString rerr;
                switch (renameTabFile(i, a.value(QLatin1String("new_name")).toString(), &rerr)) {
                case RenameResult::Renamed:
                case RenameResult::Unchanged:
                    r[QStringLiteral("path")] = QDir::toNativeSeparators(ed->filePath());
                    break;
                case RenameResult::InvalidName:
                    *err = QStringLiteral("not a valid file name");
                    break;
                case RenameResult::TargetExists:
                    *err = QStringLiteral("a file with that name already exists; nothing was renamed");
                    break;
                case RenameResult::NoFile:
                    *err = QStringLiteral("the tab has no file on disk");
                    break;
                default:
                    *err = rerr.isEmpty() ? QStringLiteral("rename failed") : rerr;
                }
            } else if (op == QLatin1String("apply_edit")) {
                // Search > Replace: the dialog's Replace All engine.
                QString find = a.value(QLatin1String("find")).toString();
                QString repl = a.value(QLatin1String("replace")).toString();
                bool isRegex = a.value(QLatin1String("regex")).toBool();
                const bool cs = a.value(QLatin1String("match_case")).toBool(true);
                const bool ww = a.value(QLatin1String("whole_word")).toBool();
                const QString text = ed->text();
                if (isRegex && !QRegularExpression(find).isValid()) {
                    *err = QStringLiteral("invalid regex: %1")
                               .arg(QRegularExpression(find).errorString());
                    return r;
                }
                QString pattern = find;
                QString replAll = repl;
                bool patRegex = isRegex;
                if (ww) {
                    pattern = QStringLiteral("\\b(?:%1)\\b")
                                  .arg(isRegex ? find : RustCore::regexEscape(find));
                    // Literal promoted to regex: keep the caller's dollars literal.
                    if (!isRegex) replAll.replace(QLatin1String("$"), QLatin1String("$$"));
                    patRegex = true;
                }
                const int count = int(RustCore::countMatches(text, pattern, patRegex, cs));
                r[QStringLiteral("count")] = count;
                if (a.value(QLatin1String("dry_run")).toBool()) return r;
                if (count == 0) {
                    *err = QStringLiteral("no match");
                    return r;
                }
                if (a.value(QLatin1String("all")).toBool()) {
                    replaceWhole(RustCore::replaceAll(text, pattern, replAll, patRegex, cs));
                    return r;
                }
                // First match only: the byte range findAll reports, replaced
                // in place (Scintilla positions are UTF-8 bytes).
                const auto hits = RustCore::findAll(text, find, isRegex, cs, ww);
                if (hits.isEmpty()) {
                    *err = QStringLiteral("no match");
                    return r;
                }
                const QByteArray all8 = text.toUtf8();
                const QByteArray hit8 = all8.mid(int(hits[0].start), int(hits[0].length));
                QString out = repl;
                if (isRegex) {
                    const QString hit = QString::fromUtf8(hit8);
                    const auto self = RustCore::findAll(hit, find, true, cs, ww);
                    if (self.isEmpty() || self[0].start != 0 ||
                        self[0].length != size_t(hit8.size())) {
                        *err = QStringLiteral("the first match cannot be replaced on "
                                              "its own unambiguously; use all:true");
                        r[QStringLiteral("count")] = 0;
                        return r;
                    }
                    out = RustCore::replaceAll(hit, find, repl, true, cs);
                }
                const QByteArray out8 = out.toUtf8();
                ed->beginUndoAction();
                ed->SendScintilla(QsciScintillaBase::SCI_SETTARGETRANGE,
                                  (unsigned long)hits[0].start,
                                  (long)(hits[0].start + hits[0].length));
                ed->SendScintilla(QsciScintillaBase::SCI_REPLACETARGET,
                                  (uintptr_t)out8.size(), out8.constData());
                ed->endUndoAction();
                r[QStringLiteral("count")] = 1;
            } else {
                *err = QStringLiteral("unknown edit: %1").arg(op);
            }
            return r;
        };
        host.appAction = [this](const QString &op, const QJsonObject &a,
                                QString *err) -> QJsonObject {
            QJsonObject r;
            const auto action = [this](const QString &name) {
                return findChild<QAction *>(name);
            };
            if (op == QLatin1String("set_theme")) {
                // Settings > Theme: trigger the same checkable action.
                const QString t = a.value(QLatin1String("theme")).toString();
                QAction *act = action(QStringLiteral("theme") + t);
                if (!act) {
                    *err = QStringLiteral("no theme action for %1").arg(t);
                    return r;
                }
                act->trigger();
                r[QStringLiteral("theme")] = Config::instance().theme;
                return r;
            }
            // View menu toggles, by the objectName the menu already carries.
            static const struct { const char *key; const char *act; } kToggles[] = {
                {"word_wrap", "viewWordWrap"},
                {"show_whitespace", "viewShowWhitespace"},
                {"show_eol", "viewShowEol"},
                {"indent_guides", "viewShowIndentGuide"}};
            for (const auto &t : kToggles) {
                if (!a.contains(QLatin1String(t.key))) continue;
                QAction *act = action(QLatin1String(t.act));
                if (!act) {
                    *err = QStringLiteral("no View action %1").arg(QLatin1String(t.act));
                    return r;
                }
                act->setChecked(a.value(QLatin1String(t.key)).toBool());
                r[QLatin1String(t.key)] = act->isChecked();
            }
            if (a.contains(QLatin1String("zoom"))) {
                // View > Zoom: the persisted font size, applied everywhere.
                Config::instance().fontSize =
                    qBound(6, a.value(QLatin1String("zoom")).toInt(), 48);
                Config::instance().save();
                applyConfigEverywhere();
                r[QStringLiteral("zoom")] = Config::instance().fontSize;
            }
            return r;
        };
        host.computeText = [](const QString &op, const QJsonObject &a,
                              QString *err) -> QJsonObject {
            QJsonObject r;
            const QString text = a.value(QLatin1String("text")).toString();
            if (op == QLatin1String("check_brackets")) {
                r[QStringLiteral("report")] = RustCore::checkBrackets(text);
            } else if (op == QLatin1String("fix_brackets")) {
                const QString fixed = RustCore::fixBrackets(text);
                r[QStringLiteral("fixed")] = fixed;
                r[QStringLiteral("changed")] = fixed != text;
                // The fixer's own report: what it inserted or removed, at which
                // line:column (checkBrackets would only re-describe the input).
                r[QStringLiteral("report")] = RustCore::fixBracketsReport(text);
            } else if (op == QLatin1String("hash_text")) {
                static const QStringList algos = {
                    QStringLiteral("md5"), QStringLiteral("sha1"),
                    QStringLiteral("sha256"), QStringLiteral("sha512")};
                const QString algo = a.value(QLatin1String("algo")).toString();
                r[QStringLiteral("algo")] = algo;
                r[QStringLiteral("hash")] =
                    RustCore::computeHash(text.toUtf8(), algos.indexOf(algo));
            } else if (op == QLatin1String("encode_text")) {
                const QString o = a.value(QLatin1String("op")).toString();
                QString out; // Utilities > Base64 / URL, same calls
                if (o == QLatin1String("base64_encode")) out = RustCore::base64Encode(text.toUtf8());
                else if (o == QLatin1String("base64_decode")) out = RustCore::base64Decode(text.toUtf8());
                else if (o == QLatin1String("url_encode")) out = RustCore::urlEncode(text);
                else out = RustCore::urlDecode(text);
                r[QStringLiteral("text")] = out;
            } else if (op == QLatin1String("diff_text")) {
                const RustCore::DiffInfo d = RustCore::computeDiff(
                    a.value(QLatin1String("left")).toString(),
                    a.value(QLatin1String("right")).toString());
                // Consecutive non-equal entries form one hunk.
                QJsonArray hunks;
                QJsonObject cur;
                QJsonArray lines;
                int emitted = 0;
                bool truncated = false;
                const auto flush = [&]() {
                    if (lines.isEmpty()) return;
                    cur[QStringLiteral("lines")] = lines;
                    hunks.append(cur);
                    cur = QJsonObject();
                    lines = QJsonArray();
                };
                for (const RustCore::DiffEntry &en : d.entries) {
                    if (en.tag == 0) { flush(); continue; }
                    if (emitted >= 5000) { truncated = true; break; }
                    if (lines.isEmpty()) {
                        cur[QStringLiteral("left_line")] = en.leftLine;
                        cur[QStringLiteral("right_line")] = en.rightLine;
                    }
                    QJsonObject l;
                    l[QStringLiteral("op")] = en.tag == 1 ? QStringLiteral("+")
                                                          : QStringLiteral("-");
                    l[QStringLiteral("text")] = en.text;
                    lines.append(l);
                    ++emitted;
                }
                flush();
                r[QStringLiteral("identical")] = hunks.isEmpty() && !truncated;
                r[QStringLiteral("added")] = d.added;
                r[QStringLiteral("removed")] = d.removed;
                r[QStringLiteral("hunks")] = hunks;
                r[QStringLiteral("truncated")] = truncated;
            } else if (op == QLatin1String("format")) {
                const QString kind = a.value(QLatin1String("kind")).toString();
                const int indent = a.value(QLatin1String("indent")).toInt();
                QString out;
                if (kind == QLatin1String("json")) {
                    // Strict first, as format_json always has (NP-09): the
                    // formatter's own refusal (parse error or size limit),
                    // unprefixed, never a silent unchanged "success".
                    const QString refusal = RustCore::jsonFormatRefusal(
                        text, indent, a.value(QLatin1String("minify")).toBool());
                    if (!refusal.isEmpty()) {
                        *err = refusal;
                        return r;
                    }
                    out = a.value(QLatin1String("minify")).toBool()
                              ? RustCore::minifyJson(text)
                              : RustCore::formatJson(text, indent);
                } else if (kind == QLatin1String("sql")) {
                    out = RustCore::formatSql(
                        text, indent,
                        a.value(QLatin1String("keyword_case")).toString() != QLatin1String("lower"));
                } else {
                    // Declines (text unchanged + message) when it cannot prove the DOM safe.
                    QString msg;
                    out = a.value(QLatin1String("minify")).toBool()
                              ? RustCore::minifyHtml(text, &msg)
                              : RustCore::formatHtml(text, indent, &msg);
                    if (!msg.isEmpty()) {
                        *err = QStringLiteral("HTML formatter declined: %1").arg(msg);
                        return r;
                    }
                }
                if (out.isEmpty()) *err = QStringLiteral("formatter returned empty output");
                r[QStringLiteral("text")] = out;
            } else if (op == QLatin1String("repair_json")) {
                // JSON Tools > Fix + Format, as data: explicit opt-in only.
                const QString fixed = RustCore::fixJson(text);
                r[QStringLiteral("fixed")] = fixed;
                r[QStringLiteral("report")] = RustCore::fixJsonReport(text);
                // True only for a real repair that now parses; a decline is false.
                r[QStringLiteral("repaired")] =
                    fixed != text && RustCore::jsonParseError(fixed).isEmpty();
            } else if (op == QLatin1String("markdown_convert")) {
                const QString out =
                    markdownConvert(a.value(QLatin1String("op")).toString(), text);
                if (out.isNull()) *err = QStringLiteral("nothing to convert");
                r[QStringLiteral("text")] = out;
            } else if (op == QLatin1String("mermaid_to_npd")) {
                // Another Mermaid type (sequenceDiagram, ...) or nothing to
                // import is an error naming what is supported, not an empty
                // diagram reported as success.
                QString why;
                const QString npd = Npd::mermaidToNpd(text, &why);
                if (npd.isEmpty()) {
                    *err = why.isEmpty() ? QStringLiteral("nothing to import") : why;
                    return r;
                }
                r[QStringLiteral("source")] = npd;
            } else if (op == QLatin1String("list_symbols")) {
                const QString lang = a.value(QLatin1String("language")).toString();
                QJsonArray syms;
                for (const FunctionList::Symbol &s : FunctionList::parseSymbols(text, lang)) {
                    QJsonObject o;
                    o[QStringLiteral("name")] = s.name;
                    o[QStringLiteral("kind")] = s.kind;
                    o[QStringLiteral("line")] = s.line;
                    syms.append(o);
                }
                r[QStringLiteral("language")] = lang;
                r[QStringLiteral("symbols")] = syms;
            } else if (op == QLatin1String("generate_password")) {
                PasswordGen::Options o;
                o.mode = a.value(QLatin1String("mode")).toString() == QLatin1String("passphrase")
                             ? PasswordGen::Mode::Passphrase
                             : PasswordGen::Mode::Characters;
                o.length = a.value(QLatin1String("length")).toInt(20);
                if (a.contains(QLatin1String("classes"))) {
                    o.classes = 0;
                    for (const QJsonValue &c : a.value(QLatin1String("classes")).toArray()) {
                        const QString n = c.toString();
                        if (n == QLatin1String("lower")) o.classes |= PasswordGen::Lower;
                        else if (n == QLatin1String("upper")) o.classes |= PasswordGen::Upper;
                        else if (n == QLatin1String("digits")) o.classes |= PasswordGen::Digits;
                        else if (n == QLatin1String("symbols")) o.classes |= PasswordGen::Symbols;
                    }
                }
                o.excludeLookalikes = a.value(QLatin1String("exclude_lookalikes")).toBool();
                o.requireEachClass = a.value(QLatin1String("require_each")).toBool(true);
                o.words = a.value(QLatin1String("words")).toInt(6);
                if (a.contains(QLatin1String("separator")))
                    o.separator = a.value(QLatin1String("separator")).toString().at(0);
                o.capitalise = a.value(QLatin1String("capitalise")).toBool();
                o.appendDigits = a.value(QLatin1String("append_digits")).toBool();
                if (const QString v = PasswordGen::validate(o); !v.isEmpty()) {
                    *err = v;
                    return r;
                }
                QJsonArray out;
                for (const QString &p :
                     PasswordGen::generateMany(o, a.value(QLatin1String("count")).toInt(1)))
                    out.append(p);
                r[QStringLiteral("passwords")] = out;
            } else if (op == QLatin1String("diagram_template")) {
                r[QStringLiteral("source")] = DiagramEditor::templateSource(
                    a.value(QLatin1String("template")).toString());
            } else {
                *err = QStringLiteral("unknown operation: %1").arg(op);
            }
            return r;
        };
        installMcpControlHost(host); // v0.1.133 Phase 3 verbs
        // Before a verb reads positions or text, a pending phonetic word lands.
        host.beforeVerb = [](const QString &) { NpTypingFlush::before(nullptr); };
        new McpBridge(std::move(host), this);
    }
}

// The Tools > Markdown Converter transforms, moved verbatim out of the menu
// lambdas so MCP markdown_convert runs the same code. A null QString means
// "nothing to replace" (the table op on an empty selection).
QString MainWindow::markdownConvert(const QString &op, const QString &input) {
    if (op == QLatin1String("table")) {
        // Convert CSV/tab-separated to markdown table
        QStringList lines = input.split("\n", Qt::SkipEmptyParts);
        if (lines.isEmpty()) return QString();
        QString result;
        for (int i = 0; i < lines.size(); i++) {
            QStringList cols = lines[i].split(QRegularExpression("[,\t]"));
            result += "| " + cols.join(" | ") + " |\n";
            if (i == 0) {
                result += "|";
                for (int j = 0; j < cols.size(); j++) result += " --- |";
                result += "\n";
            }
        }
        return result;
    }
    if (op == QLatin1String("list")) {
        QStringList lines = input.split("\n", Qt::SkipEmptyParts);
        QString result;
        for (const auto &l : lines) result += "- " + l.trimmed() + "\n";
        return result;
    }
    if (op == QLatin1String("code_block")) return "```\n" + input + "\n```";
    if (op == QLatin1String("bold")) return "**" + input + "**";
    if (op == QLatin1String("italic")) return "*" + input + "*";
    if (op == QLatin1String("link")) return "[" + input + "](url)";
    if (op == QLatin1String("heading")) return "## " + input;
    if (op == QLatin1String("html_to_markdown")) {
        QString text = input;
        text.replace(QRegularExpression("<br\\s*/?>"), "\n");
        text.replace(QRegularExpression("<p>(.*?)</p>"), "\\1\n\n");
        text.replace(QRegularExpression("<strong>(.*?)</strong>"), "**\\1**");
        text.replace(QRegularExpression("<b>(.*?)</b>"), "**\\1**");
        text.replace(QRegularExpression("<em>(.*?)</em>"), "*\\1*");
        text.replace(QRegularExpression("<i>(.*?)</i>"), "*\\1*");
        text.replace(QRegularExpression("<h1>(.*?)</h1>"), "# \\1\n");
        text.replace(QRegularExpression("<h2>(.*?)</h2>"), "## \\1\n");
        text.replace(QRegularExpression("<h3>(.*?)</h3>"), "### \\1\n");
        text.replace(QRegularExpression("<a href=\"(.*?)\">(.*?)</a>"), "[\\2](\\1)");
        text.replace(QRegularExpression("<[^>]+>"), "");
        return text;
    }
    return QString();
}

Editor *MainWindow::currentEditor() {
    return m_tabs->currentEditor();
}

// See the header for why these are four functions and not one.

QString MainWindow::workspaceFolder() const {
    return m_explorer ? m_explorer->workspaceRoot() : QString();
}

QString MainWindow::firstOpenFileDir() const {
    for (int i = 0; m_tabs && i < m_tabs->count(); ++i)
        if (auto *ed = m_tabs->editorAt(i))
            if (!ed->filePath().isEmpty())
                return QFileInfo(ed->filePath()).absolutePath();
    return QString();
}

QString MainWindow::suggestedDialogFolder() const {
    const QString folder = workspaceFolder();
    if (!folder.isEmpty()) return folder;
    if (auto *ed = m_tabs ? m_tabs->currentEditor() : nullptr)
        if (!ed->filePath().isEmpty())
            return QFileInfo(ed->filePath()).absolutePath();
    return firstOpenFileDir();
}

QString MainWindow::aiWorkspaceRoot() {
    // An explicit folder always wins and re-latches — that IS the user saying
    // "this is my project now", and re-keying the conversation is correct there.
    const QString folder = workspaceFolder();
    if (!folder.isEmpty()) {
        m_aiWorkspaceLatched = folder;
        return folder;
    }
    // Otherwise keep whatever we first settled on. Deriving this from the
    // CURRENT tab made the root flap on every Ctrl+Tab.
    if (m_aiWorkspaceLatched.isEmpty())
        m_aiWorkspaceLatched = firstOpenFileDir();
    return m_aiWorkspaceLatched;
}

// ── File operations ──

Editor *MainWindow::newFile() {
    // Dynamically pick the next "new N" by scanning visible untitled tabs.
    // Replaces a plain `m_newCount++` that had two failure modes:
    //   (a) After session restore brought back "new 5", the fresh counter
    //       started at 1, so the next new tab would be "new 2" — lower than
    //       the visible saved tab.
    //   (b) See updateTabTitle below — closing a lower-indexed tab used to
    //       renumber every higher untitled tab from its current index.
    // The visible-tab scan is monotonic over what's on screen and self-heals
    // after close / restore / rename, without needing the counter persisted.
    int nextN = 1;
    static const QRegularExpression kNewNameRe(QStringLiteral("^new (\\d+)$"));
    for (int i = 0; i < m_tabs->count(); i++) {
        QString existing = m_tabs->tabText(i);
        existing.remove(QStringLiteral(" *"));
        existing.remove(QStringLiteral(" [recovered]"));
        const auto m = kNewNameRe.match(existing);
        if (m.hasMatch()) {
            nextN = qMax(nextN, m.captured(1).toInt() + 1);
        }
    }
    m_newCount = nextN;
    auto *editor = new Editor(this);
    editor->applyTheme(Config::instance().theme);
    int idx = m_tabs->addTab(editor, QString("new %1").arg(nextN));
    // v0.1.68 — preserve v0.1.61 background-tab UX: Ctrl+N while the AI dock
    // is fullscreen creates the new tab in the background (focus shifts but
    // the dock stays fullscreen so the user can keep using AI). The flag is
    // consumed by the currentChanged slot installed in createCentralWidget.
    m_skipAiAutoExitOnNextTabChange = true;
    m_tabs->setCurrentIndex(idx);

    connect(editor, &QsciScintilla::modificationChanged, this, [this, editor](bool) {
        updateTabTitle(m_tabs->indexOf(editor));
    });
    connect(editor, &Editor::cursorPositionUpdated, this, [this](int line, int col, int pos) {
        m_statusBar->updatePosition(line, col, pos);
    });
    connect(editor, &QsciScintilla::textChanged, this, &MainWindow::updateDocStats);
    connect(editor, &Editor::changeHistoryUpdated, this, [this, editor]() {
        if (currentEditor() == editor)
            m_statusBar->updateChangeHistory(editor->modifiedLineCount(), editor->savedLineCount());
    });
    attachJournal(editor);

    return editor;
}

void MainWindow::openFile(const QString &path) {
    if (path.isEmpty()) return;
    if (!QFileInfo(path).isFile()) {
        // Visible, non-modal. Silent return here was the last "open did
        // nothing" hole: forwarded not-found args, stale recent-files
        // entries and restored tabs whose file vanished all ended here.
        queueStartupNotice(tr("Could not open: %1 (not found or not a file)")
                               .arg(QDir::toNativeSeparators(path)));
        return;
    }

    // Check if already open
    for (int i = 0; i < m_tabs->count(); i++) {
        auto *ed = m_tabs->editorAt(i);
        if (ed && ed->filePath() == QFileInfo(path).absoluteFilePath()) {
            m_tabs->setCurrentIndex(i);
            return;
        }
    }

    auto *editor = new Editor(this);
    QString loadErr;
    if (!editor->loadFile(path, &loadErr)) {
        delete editor;
        if (!loadErr.isEmpty()) queueStartupNotice(loadErr);
        return;
    }
    addFileTab(editor, path);
}

Editor *MainWindow::openFileWithText(const QString &path, const QByteArray &utf8,
                                     const QString &encoding, const QString &eolName) {
    if (!QFileInfo(path).isFile()) return nullptr;
    const QString abs = QFileInfo(path).absoluteFilePath();
    for (int i = 0; i < m_tabs->count(); i++) {
        auto *ed = m_tabs->editorAt(i);
        if (ed && ed->filePath() == abs) return nullptr;  // already open
    }
    auto *editor = new Editor(this);
    editor->adoptFile(abs, encoding, eolName, utf8.constData(), utf8.size());
    addFileTab(editor, abs);
    return editor;
}

void MainWindow::addFileTab(Editor *editor, const QString &path) {
    editor->applyTheme(Config::instance().theme);

    int idx = m_tabs->addTab(editor, QFileInfo(path).fileName());
    m_tabs->setTabToolTip(idx, QDir::toNativeSeparators(path));
    m_tabs->setCurrentIndex(idx);

    connect(editor, &QsciScintilla::modificationChanged, this, [this, editor](bool) {
        updateTabTitle(m_tabs->indexOf(editor));
    });
    connect(editor, &Editor::cursorPositionUpdated, this, [this](int line, int col, int pos) {
        m_statusBar->updatePosition(line, col, pos);
    });
    connect(editor, &QsciScintilla::textChanged, this, &MainWindow::updateDocStats);
    connect(editor, &Editor::changeHistoryUpdated, this, [this, editor]() {
        if (currentEditor() == editor)
            m_statusBar->updateChangeHistory(editor->modifiedLineCount(), editor->savedLineCount());
    });
    attachJournal(editor);

    updateTitle();
    updateStatusBar();

    // Watch this file for external changes
    QString absPath = QFileInfo(path).absoluteFilePath();
    if (m_fileWatcher) {
        m_fileWatcher->addPath(absPath);
        m_fileTimestamps[absPath] = QFileInfo(absPath).lastModified();
    }

    // Add to recent files + remember this folder for the next dialog.
    // setLastDir() only mutates the member; the save() below persists both.
    Config::instance().addRecent(absPath);
    Config::instance().setLastDir(absPath);
    if (m_restoringSession) return;  // restoreSession() saves once at the end
    Config::instance().save();
    updateRecentMenu();
}

void MainWindow::handleRemoteOpen(const QStringList &paths, int gotoLine,
                                  const QByteArray &startupId) {
    // Un-minimize if needed, then bring to front. The second-instance
    // process called AllowSetForegroundWindow(ASFW_ANY) before exiting,
    // so SetForegroundWindow now succeeds instead of flashing the taskbar.
    if (isMinimized()) showNormal();
    else show();
    raise();
    activateWindow();
#ifdef Q_OS_WIN
    // Belt-and-braces: Qt's activateWindow() maps to SetForegroundWindow,
    // but a brief TOPMOST flip is the documented workaround when an app
    // wants to guarantee z-order on Windows even after focus succeeds.
    const HWND hwnd = reinterpret_cast<HWND>(winId());
    if (hwnd) {
        ::SetWindowPos(hwnd, HWND_TOPMOST,   0, 0, 0, 0,
                       SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        ::SetWindowPos(hwnd, HWND_NOTOPMOST, 0, 0, 0, 0,
                       SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        ::SetForegroundWindow(hwnd);
    }
#endif
#ifdef Q_OS_LINUX
    // X11 focus handoff. Faithful port of wmctrl's `activate_window`
    // sequence (verified by reading wmctrl source + ltrace), which is
    // the only pattern that consistently wins against Cinnamon/Muffin's
    // focus-stealing-prevention when the requesting client is not the
    // currently focused window — i.e. exactly our case (Nemo dispatches
    // the open, Notepatra is background, we want to come forward).
    //
    // The sequence has THREE parts and ALL THREE are required:
    //   (a) _NET_ACTIVE_WINDOW ClientMessage, source=2 (pager/user) +
    //       timestamp from the DESKTOP_STARTUP_ID's "_TIME<N>" suffix
    //       (or 0 when absent, which Muffin reads as CurrentTime).
    //   (b) xcb_map_window + xcb_configure_window STACK_MODE_ABOVE.
    //       This is wmctrl's XMapRaised. It goes to the WM as a
    //       ConfigureRequest, which is a DIFFERENT code path from
    //       activation ClientMessages and is NOT gated by FSP. Without
    //       (b), Muffin demotes (a) to _NET_WM_STATE_DEMANDS_ATTENTION
    //       and the window stays in the background. Adding (b) alone
    //       (no ClientMessage) also doesn't work because the WM won't
    //       give input focus without a corresponding activation hint.
    //   (c) Round-trip fence (xcb_get_input_focus + reply) before
    //       xcb_disconnect, otherwise queued async requests can be
    //       dropped on connection close.
    //
    // Earlier attempts also tried xcb_set_input_focus + _NET_WM_USER_TIME
    // updates; both are harmful: set_input_focus bypasses the WM which
    // then "corrects" by reverting focus, and aggressively bumping
    // user_time triggered FSP comparison failures.
    const xcb_window_t xwin = static_cast<xcb_window_t>(winId());
    if (xwin) {
        xcb_connection_t *conn = xcb_connect(nullptr, nullptr);
        if (conn && !xcb_connection_has_error(conn)) {
            auto intern = [&](const char *name) -> xcb_atom_t {
                xcb_intern_atom_cookie_t c =
                    xcb_intern_atom(conn, 0, std::strlen(name), name);
                xcb_intern_atom_reply_t *r =
                    xcb_intern_atom_reply(conn, c, nullptr);
                const xcb_atom_t a = r ? r->atom : XCB_ATOM_NONE;
                free(r);
                return a;
            };
            const xcb_atom_t aActiveWin = intern("_NET_ACTIVE_WINDOW");
            const xcb_atom_t aStartupId = intern("_NET_STARTUP_ID");
            const xcb_atom_t aUtf8      = intern("UTF8_STRING");
            const xcb_screen_t *screen =
                xcb_setup_roots_iterator(xcb_get_setup(conn)).data;

            uint32_t reqTimestamp = 0;
            if (!startupId.isEmpty()) {
                const int idx = startupId.lastIndexOf("_TIME");
                if (idx >= 0) {
                    bool ok = false;
                    const uint v =
                        startupId.mid(idx + 5).toUInt(&ok);
                    if (ok) reqTimestamp = static_cast<uint32_t>(v);
                }
                // Set _NET_STARTUP_ID on our window. Cinnamon's launch-
                // feedback tracker (and other compliant WMs) stops the
                // spinner when a window mapped with the matching ID
                // appears — REMOVE messages alone are not enough for
                // Cinnamon in practice. Setting the property after the
                // window is already mapped still works: the WM watches
                // PropertyNotify on managed windows and updates its
                // internal startup-id → window mapping.
                if (aStartupId != XCB_ATOM_NONE) {
                    xcb_change_property(
                        conn, XCB_PROP_MODE_REPLACE, xwin,
                        aStartupId,
                        aUtf8 != XCB_ATOM_NONE ? aUtf8 : XCB_ATOM_STRING,
                        8, startupId.size(), startupId.constData());
                }
            }

            if (aActiveWin != XCB_ATOM_NONE && screen) {
                // (a) _NET_ACTIVE_WINDOW ClientMessage
                xcb_client_message_event_t ev{};
                ev.response_type = XCB_CLIENT_MESSAGE;
                ev.format = 32;
                ev.window = xwin;
                ev.type = aActiveWin;
                ev.data.data32[0] = 2;  // source = pager/user
                ev.data.data32[1] = reqTimestamp;
                ev.data.data32[2] = 0;
                ev.data.data32[3] = 0;
                ev.data.data32[4] = 0;
                xcb_send_event(conn, false, screen->root,
                               XCB_EVENT_MASK_SUBSTRUCTURE_REDIRECT |
                               XCB_EVENT_MASK_SUBSTRUCTURE_NOTIFY,
                               reinterpret_cast<const char *>(&ev));

                // (b) Map + raise. This is the part that bypasses FSP.
                xcb_map_window(conn, xwin);
                const uint32_t stackVals[] = { XCB_STACK_MODE_ABOVE };
                xcb_configure_window(conn, xwin,
                                     XCB_CONFIG_WINDOW_STACK_MODE,
                                     stackVals);

                xcb_flush(conn);

                // (c) Round-trip fence before disconnect so the X
                // server processes everything before we close.
                xcb_get_input_focus_reply_t *fr =
                    xcb_get_input_focus_reply(
                        conn, xcb_get_input_focus(conn), nullptr);
                free(fr);
            }
        }
        if (conn) xcb_disconnect(conn);
    }
#endif
    // Loads are deferred one event-loop turn so the raise above paints first.
    m_pendingRemoteOpens.append({paths, gotoLine});
    scheduleRemoteOpenFlush();
}

void MainWindow::scheduleRemoteOpenFlush() {
    if (m_pendingRemoteOpens.isEmpty() || m_remoteFlushQueued || !m_startupDone)
        return;
    m_remoteFlushQueued = true;
    QTimer::singleShot(0, this, [this]() { flushPendingRemoteOpens(); });
}

void MainWindow::flushPendingRemoteOpens() {
    m_remoteFlushQueued = false;
    if (!m_startupDone) return;  // runStartupNow() re-schedules after restore
    // Re-entered through a load modal's nested event loop — the outer drain
    // below picks the new request up once the modal closes (see header).
    if (m_remoteFlushActive) return;
    m_remoteFlushActive = true;
    while (!m_pendingRemoteOpens.isEmpty()) {
        const RemoteOpenRequest req = m_pendingRemoteOpens.takeFirst();
        for (const QString &p : req.paths) openFile(p);
        if (req.gotoLine > 0) {
            // Same "first file" promise as runStartupNow(). If the first
            // file failed to open (notice already queued by openFile),
            // don't jump an unrelated surviving tab to that line.
            if (!req.paths.isEmpty()) {
                const int idx = tabIndexForPath(
                    QFileInfo(req.paths.first()).absoluteFilePath());
                if (idx >= 0) {
                    m_tabs->setCurrentIndex(idx);
                    if (auto *e = m_tabs->editorAt(idx))
                        e->gotoLine(req.gotoLine);
                }
            } else if (auto *e = currentEditor()) {
                e->gotoLine(req.gotoLine);  // bare `--line N` forward
            }
        }
    }
    m_remoteFlushActive = false;
}

// Save As dialog UX baseline:
//   * bigger geometry (960×640 vs Qt default 640×480)
//   * Detail view default (Name / Size / Type / Date Modified)
//   * sort by Date Modified descending (newest files first)
//
// v0.1.94 — Date Created column DROPPED. The v0.1.89 attempt shipped a
// QIdentityProxyModel that fabricated a synthetic column via direct
// createIndex(), which on Windows crashed File→Save / Save As / right-
// click Save reliably. The QFileSystemModel's async QFileInfoGatherer
// races the proxy's index/parent traversal, and setProxyModel called
// after setNameFilter leaks dangling QPersistentModelIndex into the
// completer. Saving the user's file is more important than a Date
// Created column — column gone, dialog is stable again.
namespace {
void configureSaveDialogUx(QFileDialog &dialog) {
    dialog.resize(QSize(960, 640));
    dialog.setViewMode(QFileDialog::Detail);

    auto applyView = [&dialog]() {
        if (auto *tv = dialog.findChild<QTreeView *>()) {
            tv->setSortingEnabled(true);
            tv->sortByColumn(3, Qt::DescendingOrder);  // 3 = Date Modified
            tv->header()->setSectionResizeMode(QHeaderView::Interactive);
            tv->header()->setStretchLastSection(false);
        }
    };
    QObject::connect(&dialog, &QFileDialog::directoryEntered,
                     [applyView](const QString &) { applyView(); });
    applyView();
}
}  // namespace

// A save refused because the encoding cannot hold some characters (Hindi
// in ANSI, emoji in ISO-8859-1): show which ones and offer to save in UTF-8.
// True when the user chose UTF-8; `*written` says whether that save worked.
bool MainWindow::offerSaveAsUtf8(Editor *e, const QString &path, bool *written) {
    if (written) *written = false;
    if (!e || e->lastSaveError().isEmpty()) return false;
    QMessageBox box(QMessageBox::Warning, tr("Save failed"), e->lastSaveErrorLocalized(),
                    QMessageBox::Cancel, this);
    QPushButton *utf8 = box.addButton(tr("Save as UTF-8"), QMessageBox::AcceptRole);
    box.setDefaultButton(utf8);
    box.exec();
    if (box.clickedButton() != utf8) return false;
    const bool ok = e->saveAsUtf8Instead(path);
    if (written) *written = ok;
    return true;
}

// Saves `e` (to `path`, or its own path when empty) and reports a failure:
// an encoding refusal offers a UTF-8 save, any write failure (including
// that UTF-8 save) names the file and `consequence`. True when the file was
// saved; the watcher then learns the new time stamp, so our own write is
// not reported as an outside change.
bool MainWindow::saveEditorOrReport(Editor *e, const QString &path, const QString &consequence) {
    if (!e) return false;
    const bool saved = path.isEmpty() ? e->saveFile() : e->saveFile(path);
    SaveReport::Next next = SaveReport::afterSave(saved, e->lastSaveError());
    if (next == SaveReport::Next::OfferUtf8) {
        bool written = false;
        const bool accepted = offerSaveAsUtf8(e, path, &written);
        next = SaveReport::afterUtf8Offer(accepted, written);
        if (next == SaveReport::Next::Done && !written) return false;  // declined
    }
    if (next == SaveReport::Next::ReportWriteError) {
        QMessageBox::warning(this, tr("Save failed"),
                             SaveReport::writeFailedText(path.isEmpty() ? e->filePath() : path,
                                                         consequence));
        return false;
    }
    if (m_fileWatcher && !e->filePath().isEmpty())
        m_fileTimestamps[e->filePath()] = QFileInfo(e->filePath()).lastModified();
    return true;
}

void MainWindow::saveFile() {
    auto *e = currentEditor();
    if (!e) return;
    if (!e->filePath().isEmpty()) {
        // v0.1.94 — surface failures. Pre-fix the bool return was ignored,
        // so a read-only / AV-locked / perms-denied file silently dropped
        // the user's edits while updateGitGutter + watcher timestamps ran
        // on stale data ("looked saved, wasn't").
        if (!saveEditorOrReport(e, QString(),
                                tr("The file may be read-only, locked by another "
                                   "application, or you may lack write permission.")))
            return;
        updateTabTitle(m_tabs->currentIndex());
        e->updateGitGutter();
        if (m_fileWatcher) {
            QString path = e->filePath();
            m_fileTimestamps[path] = QFileInfo(path).lastModified();
        }
    } else {
        saveFileAs();
    }
}

void MainWindow::saveFileAs() {
    auto *e = currentEditor();
    if (!e) return;

    // v0.1.87 — populate Save As file-type dropdown with ~72 language entries
    // (was a single "All Files (*)" pre-fix, which made the dropdown dead).
    // Pre-select the filter matching the current tab's language so the user's
    // intent ("save this Python file") is the default.
    QString preselected;
    const QString filters = buildSaveAsFilters(e->language(), &preselected);
    // The current tab's language extension ("py", may be "") — the reliable
    // default suffix, derived from what we KNOW the tab is, not from any
    // dialog filter selection.
    const QString defExt = firstExtensionFromFilter(preselected);

    // Start in the directory of the current file if there is one, else the
    // last directory a dialog used (falls back to home on a fresh install).
    const QString startDir = e->filePath().isEmpty()
        ? Config::instance().lastDirOrHome()
        : QFileInfo(e->filePath()).absolutePath();
    const QString startName = QFileInfo(e->filePath().isEmpty()
        ? m_tabs->tabText(m_tabs->currentIndex()).remove(" *")
        : e->filePath()).fileName();
    const QString startPath = startDir + QLatin1Char('/') + startName;

    QFileDialog dialog(this, tr("Save As"), startPath);
    dialog.setAcceptMode(QFileDialog::AcceptSave);
    // v0.1.123 — use the NATIVE OS Save dialog (Windows Explorer tree, native
    // GTK / macOS panels), matching Open and every other Notepatra dialog.
    // This replaces the Qt-own dialog forced since v0.1.88.1.
    //
    // v0.1.88.1's reason for going non-native was that native dialogs drop the
    // `filterSelected` signal and return a stale `selectedNameFilter()` after
    // Accept, so a mid-session filter change could save the wrong extension.
    // We now sidestep that WITHOUT ever reading the selected filter:
    //   * setDefaultSuffix(defExt) — native dialogs DO honour this; it supplies
    //     the current tab's language extension when the user types none. On
    //     Windows the native dialog also appends the picked filter's extension
    //     itself, so changing the type in the dropdown still works there.
    //   * a post-Accept net (below) appends defExt only if the path came back
    //     with NO extension — it never overrides an extension the user typed.
    dialog.setNameFilter(filters);
    if (!preselected.isEmpty()) dialog.selectNameFilter(preselected);
    if (!defExt.isEmpty()) dialog.setDefaultSuffix(defExt);

    // v0.1.88 UX — bigger geometry, detail view (no-ops on the native dialog,
    // which manages its own sizing; still applies if Qt falls back to non-native).
    configureSaveDialogUx(dialog);

    if (dialog.exec() != QDialog::Accepted) return;
    const QStringList chosen = dialog.selectedFiles();
    if (chosen.isEmpty()) return;
    QString path = chosen.first();
    if (path.isEmpty()) return;

    // Post-Accept safety net: some Linux GTK builds drop setDefaultSuffix and
    // return a bare path. Append the current tab's language extension ONLY when
    // the path has no extension at all — this can never turn "foo.js" into
    // "foo.js.py", and it does NOT consult the (unreliable-on-native)
    // selectedNameFilter().
    if (!defExt.isEmpty() && QFileInfo(path).suffix().isEmpty())
        path += QLatin1Char('.') + defExt;

    // v0.1.94 — surface failures. saveFile returns false on write/permission
    // errors and the user was previously left believing the file had saved.
    if (!saveEditorOrReport(e, path,
                            tr("The path may be invalid, the target drive read-only, "
                               "or you may lack write permission.")))
        return;
    Config::instance().noteLastDir(path);
    m_tabs->setTabText(m_tabs->currentIndex(), QFileInfo(path).fileName());
    m_tabs->setTabToolTip(m_tabs->currentIndex(), QDir::toNativeSeparators(path));
    updateTitle();
    updateStatusBar();
}

void MainWindow::closeTab(int index) {
    QWidget *widget = m_tabs->widget(index);
    if (!widget) return;
    NpTypingFlush::before(widget);  // a pending word makes the tab modified, so it asks

    // If it's an editor, check for unsaved changes
    auto *editor = qobject_cast<Editor *>(widget);
    if (editor && editor->isModified()) {
        // Defer watcher prompts while OUR prompt/dialog is up: a fileChanged
        // delivered into the nested event loop would stack its own modal,
        // and the File-Deleted "No" branch deletes the very editor this
        // frame holds across the prompt. Drained on scope exit.
        const bool prevGate = m_anyFileChangePromptOpen;
        m_anyFileChangePromptOpen = true;
        const auto watcherGate = qScopeGuard([this, prevGate]() {
            m_anyFileChangePromptOpen = prevGate;
            if (!prevGate) drainDeferredFileChanges();
        });
        QString name = m_tabs->tabText(index).remove(" *");
        auto result = QMessageBox::question(this, tr("Save"),
            tr("Save changes to %1?").arg(name),
            QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);

        if (result == QMessageBox::Save) {
            if (!editor->filePath().isEmpty()) {
                if (!saveEditorOrReport(editor, QString(),
                        tr("Close cancelled — your edits are still in the tab.")))
                    return;
            }
            else {
                // v0.1.87 — same filter-list treatment as saveFileAs().
                // v0.1.123 — native dialog (Explorer tree), same suffix strategy
                // as saveFileAs(): setDefaultSuffix + a bare-path-only net.
                QString preselected;
                const QString filters = buildSaveAsFilters(editor->language(), &preselected);
                const QString defExt = firstExtensionFromFilter(preselected);
                QFileDialog d(this, tr("Save File"), Config::instance().lastDirOrHome());
                d.setAcceptMode(QFileDialog::AcceptSave);
                d.setNameFilter(filters);
                if (!preselected.isEmpty()) d.selectNameFilter(preselected);
                if (!defExt.isEmpty()) d.setDefaultSuffix(defExt);
                configureSaveDialogUx(d);  // v0.1.88 UX (no-op on native)
                if (d.exec() != QDialog::Accepted) return;
                const QStringList chosen = d.selectedFiles();
                if (chosen.isEmpty() || chosen.first().isEmpty()) return;
                QString finalPath = chosen.first();
                if (!defExt.isEmpty() && QFileInfo(finalPath).suffix().isEmpty())
                    finalPath += QLatin1Char('.') + defExt;
                if (!saveEditorOrReport(editor, finalPath, tr("Close cancelled.")))
                    return;
                Config::instance().noteLastDir(finalPath);
            }
        } else if (result != QMessageBox::Discard) {
            // Cancel, and anything that is not an explicit click: a quit()
            // (SIGTERM) ends the prompt's event loop and it returns
            // NoButton. Treating that as Discard dropped the tab just before
            // the aboutToQuit saveSession() wrote session.json without it.
            return;
        }
    }

    // A modified Diagram tab gets the same Save / Discard / Cancel; it used
    // to close silently. Its saveFile() asks for a path when untitled and
    // shows its own message when the write fails (and then returns false).
    auto *diagram = qobject_cast<DiagramEditor *>(widget);
    if (diagram && diagram->isModified()) {
        const bool prevGate = m_anyFileChangePromptOpen;
        m_anyFileChangePromptOpen = true;
        const auto watcherGate = qScopeGuard([this, prevGate]() {
            m_anyFileChangePromptOpen = prevGate;
            if (!prevGate) drainDeferredFileChanges();
        });
        QPointer<DiagramEditor> alive(diagram);
        const QString name = m_tabs->tabText(index).remove(QStringLiteral(" •"));
        const auto result = QMessageBox::question(this, tr("Save"),
            tr("Save changes to %1?").arg(name),
            QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);
        // Only an explicit Save or Discard closes; NoButton (a quit() during
        // the prompt) keeps the tab, like Cancel.
        if ((result != QMessageBox::Save && result != QMessageBox::Discard) || !alive) return;
        if (result == QMessageBox::Save && !diagram->saveFile()) return;
    }

    // The prompt's nested event loop can add or reorder tabs (deferred
    // remote opens) — re-resolve before removing by index.
    index = m_tabs->indexOf(widget);
    if (index < 0) return;   // tab vanished while we prompted

    // Remove file from watcher if it's an editor
    if (editor && !editor->filePath().isEmpty() && m_fileWatcher) {
        m_fileWatcher->removePath(editor->filePath());
        m_fileTimestamps.remove(editor->filePath());
    }
    // Saved or discarded: its unsaved edits are not to come back.
    if (editor && m_journals) m_journals->discard(editor);

    m_tabs->removeTab(index);
    delete widget;
    if (m_tabs->count() == 0) newFile();
}

void MainWindow::closeAllTabs() {
    // Descending bounded sweep — `while (count() > 0) closeTab(0)` never
    // terminated: closing the last tab backfills a fresh untitled
    // (newFile-on-zero), and Cancel on a modified tab re-prompted forever.
    for (int i = m_tabs->count() - 1; i >= 0; i--) {
        QPointer<QWidget> alive(m_tabs->widget(i));
        closeTab(i);
        if (alive) return;   // Cancel / failed save — abort the sweep
    }
}

// ── UI updates ──

void MainWindow::updateTitle() {
    auto *e = currentEditor();
    if (e && !e->filePath().isEmpty())
        setWindowTitle(QDir::toNativeSeparators(e->filePath()) + " - " NOTEPATRA_FLAVOR_NAME);
    else if (e)
        setWindowTitle(m_tabs->tabText(m_tabs->currentIndex()) + " - " NOTEPATRA_FLAVOR_NAME);
    else
        setWindowTitle(NOTEPATRA_FLAVOR_NAME);
}

// D3 — O(1) doc stats: cached word count shows instantly, the debounce
// timer refreshes it async. No text() materialization, no regex.
void MainWindow::updateDocStats() {
    auto *e = currentEditor();
    if (!e) return;
    m_statusBar->updateLines(e->lines());
    m_statusBar->updateLength(e->length());
    m_statusBar->updateWords(e->lastWordCount());
    if (e->wordCountDirty()) m_wordCountTimer->start();
}

void MainWindow::updateStatusBar() {
    if (!m_statusBar) return;
    auto *e = currentEditor();
    if (!e) {
        // Welcome, REST Client, Noter, Terminal, a diagram, ...: no editor
        // fields (they described the last editor), just the tab's name.
        const int i = m_tabs->currentIndex();
        m_statusBar->showNonEditor(i >= 0 ? m_tabs->tabText(i) : QString());
        return;
    }
    m_statusBar->showEditor();
    int line, col;
    e->getCursorPosition(&line, &col);
    int pos = static_cast<int>(e->SendScintilla(QsciScintilla::SCI_GETCURRENTPOS));
    m_statusBar->updatePosition(line + 1, col + 1, pos);
    m_statusBar->updateLanguage(e->language());
    m_statusBar->updateEncoding(e->encoding());
    m_statusBar->updateEol(e->eolModeName());
    updateDocStats();
    m_statusBar->updateChangeHistory(e->modifiedLineCount(), e->savedLineCount());
}

// English wire text for a failed QFile operation: errorString() follows the
// UI language, a client reading the reply does not.
static QString fileErrorWire(const QFile &f) {
    // Qt's own words for the usual rename failures, with their contexts.
    static const char *const known[][2] = {
        {"QFile", "Source file does not exist."},
        {"QFile", "Destination file exists"},
        {"QFile", "Destination file is the same file."},
        {"QIODevice", "Permission denied"},
        {"QIODevice", "No such file or directory"},
        {"QIODevice", "No space left on device"},
        {"QIODevice", "Too many open files"},
    };
    const QString shown = f.errorString();
    for (const auto &k : known)
        if (shown == QLatin1String(k[1]) || shown == QCoreApplication::translate(k[0], k[1]))
            return QStringLiteral("could not rename the file: %1").arg(QLatin1String(k[1]));
    return QStringLiteral("could not rename the file (file error %1)").arg(int(f.error()));
}

MainWindow::RenameResult MainWindow::renameTabFile(int idx, const QString &newName,
                                                   QString *errorOut, QString *errorLocalized,
                                                   bool checkOnly) {
    auto *ed = m_tabs->editorAt(idx);
    if (!ed || ed->filePath().isEmpty()) return RenameResult::NoFile;
    const QString oldPath = ed->filePath();
    const QFileInfo oldFi(oldPath);
    if (newName == oldFi.fileName()) return RenameResult::Unchanged;
    if (newName.trimmed().isEmpty() || newName == QLatin1String(".") ||
        newName == QLatin1String("..") || newName.contains(QLatin1Char('/')) ||
        newName.contains(QLatin1Char('\\')))
        return RenameResult::InvalidName;
    const QString newPath = oldFi.dir().filePath(newName);
    // A case-only rename on a case-insensitive volume "exists" but is the same file.
    const bool caseOnly = newName.compare(oldFi.fileName(), Qt::CaseInsensitive) == 0;
    if (QFileInfo::exists(newPath) &&
        (!caseOnly || oldFi.dir()
                          .entryList(QDir::AllEntries | QDir::Hidden | QDir::System)
                          .contains(newName)))
        return RenameResult::TargetExists;
    if (checkOnly) return RenameResult::Renamed;
    // Save the buffer to the old path first, so a failed rename loses nothing.
    if (ed->isModified() && !ed->saveFile()) {
        if (errorOut)
            *errorOut = ed->lastSaveError().isEmpty()
                ? QStringLiteral("Could not save the current changes first.")
                : QStringLiteral("Could not save the current changes first: %1")
                      .arg(ed->lastSaveError());
        if (errorLocalized)
            *errorLocalized = ed->lastSaveErrorLocalized().isEmpty()
                ? tr("Could not save the current changes first.")
                : tr("Could not save the current changes first: %1")
                      .arg(ed->lastSaveErrorLocalized());
        return RenameResult::SaveFailed;
    }
    if (m_fileWatcher) m_fileTimestamps[oldPath] = QFileInfo(oldPath).lastModified();
    QFile f(oldPath);
    if (!f.rename(newPath)) {
        // errorString() is translated once Qt's catalogue is loaded: MCP
        // gets fixed English, the dialog keeps the system's words.
        if (errorOut) *errorOut = fileErrorWire(f);
        if (errorLocalized) *errorLocalized = f.errorString();
        return RenameResult::RenameFailed;
    }
    ed->retargetPath(newPath);  // the bytes already moved; rewriting would clobber external edits
    if (m_fileWatcher) {
        m_fileWatcher->removePath(oldPath);
        m_fileTimestamps.remove(oldPath);
        m_fileWatcher->addPath(newPath);
        m_fileTimestamps[newPath] = QFileInfo(newPath).lastModified();
    }
    m_tabs->setTabToolTip(idx, QDir::toNativeSeparators(newPath));
    updateTabTitle(idx);
    return RenameResult::Renamed;
}

void MainWindow::promptRenameTab(int idx) {
    auto *ed = m_tabs->editorAt(idx);
    if (!ed || ed->filePath().isEmpty()) return;
    const QString oldName = QFileInfo(ed->filePath()).fileName();
    bool ok = false;
    const QString name = QInputDialog::getText(this, tr("Rename"),
        tr("New filename:"), QLineEdit::Normal, oldName, &ok);
    if (!ok || name.isEmpty()) return;
    // The name is checked first: an invalid or taken name saves nothing.
    // Then unsaved changes are saved, reported like any other save (a
    // document its encoding cannot hold is offered as UTF-8).
    QString err;
    RenameResult result = renameTabFile(idx, name, nullptr, &err, /*checkOnly=*/true);
    if (result == RenameResult::Renamed) {
        if (ed->isModified() &&
            !saveEditorOrReport(ed, QString(), tr("Nothing was renamed.")))
            return;
        result = renameTabFile(idx, name, nullptr, &err);
    }
    switch (result) {
    case RenameResult::InvalidName:
        QMessageBox::warning(this, tr("Rename"),
            tr("\"%1\" is not a valid file name. A name cannot contain "
                           "a path separator.").arg(name));
        break;
    case RenameResult::TargetExists:
        QMessageBox::warning(this, tr("Rename"),
            tr("A file named \"%1\" already exists in this folder.\n\n"
                           "Nothing was renamed.").arg(name));
        break;
    case RenameResult::SaveFailed:
    case RenameResult::RenameFailed:
        QMessageBox::warning(this, tr("Rename failed"),
            tr("Could not rename \"%1\" to \"%2\".\n\n%3")
                .arg(oldName, name, err));
        break;
    default:
        break;
    }
}

void MainWindow::updateTabTitle(int index) {
    if (index < 0) return;
    auto *e = m_tabs->editorAt(index);
    if (!e) return;
    QString name;
    if (!e->filePath().isEmpty()) {
        name = QFileInfo(e->filePath()).fileName();
    } else {
        // Untitled tab — preserve the assigned name across tab close/reorder.
        // Previously this re-derived from `index + 1`, which made tabs appear
        // to "rename themselves" lower when a lower-indexed tab was closed
        // (e.g. close "new 1" → existing "new 2" became "new 1").
        name = m_tabs->tabText(index);
        name.remove(QStringLiteral(" *"));
    }
    if (e->isModified()) name += " *";
    m_tabs->setTabText(index, name);
    updateTitle();
}

// ── Menus ──

void MainWindow::buildMenus() {
    auto *mb = menuBar();
    const bool compact = compactMenuBar();
    // Compact layout: these go under Tools, after its own items (see WINDOW).
    QList<QMenu *> toolsSubmenus;
    auto toolsSubmenu = [&](const QString &title) {
        if (!compact) return mb->addMenu(title);
        auto *m = new QMenu(title, mb);
        toolsSubmenus << m;
        return m;
    };
    auto E = [this]() -> Editor* { return currentEditor(); };
    auto FD = [this]() -> FindReplaceDialog* {
        if (!m_findDialog) {
            m_findDialog = new FindReplaceDialog(this);
            if (m_typingAct) m_findDialog->addAction(m_typingAct);  // the key works there too
            if (m_typing) attachTypingTargets();
        }
        return m_findDialog;
    };

    // ═══ FILE ═══
    auto *file = mb->addMenu(tr("&File"));
    file->addAction(tr("&New"), this, [this]() { newFile(); }, QKeySequence("Ctrl+N"));
    file->addAction(tr("&Open..."), this, [this]() {
        // openFile() records lastDir for each file opened, seeding the next dialog.
        for (const auto &p : QFileDialog::getOpenFileNames(this, tr("Open"), Config::instance().lastDirOrHome(), tr("All Files (*)", "file dialog filter: translate the words only; keep (*) and add no other ASCII parentheses")))
            openFile(p);
    }, QKeySequence("Ctrl+O"));
    file->addAction(tr("Open Folder as Workspace..."), this, [this]() {
        QString p = QFileDialog::getExistingDirectory(this, tr("Open Folder"), Config::instance().lastDirOrHome());
        if (p.isEmpty()) return;
        Config::instance().noteLastDir(p);
        m_explorer->setRoot(p);
        // v0.1.70 — explorer does NOT auto-show even in Coding mode. Setting
        // the workspace folder here primes the root only; user manually
        // shows the sidebar via View > Files Explorer if they want it.
    });
    file->addAction(tr("Reload from Disk"), this, [E]() {
        if (auto *e = E(); e && !e->filePath().isEmpty()) e->loadFile(e->filePath());
    });
    file->addSeparator();
    file->addAction(tr("&Save"), this, [this]() { saveFile(); }, QKeySequence("Ctrl+S"));
    file->addAction(tr("Save &As..."), this, [this]() { saveFileAs(); }, QKeySequence("Ctrl+Shift+S"));
    file->addAction(tr("Save a Copy As..."), this, [E]() {
        if (auto *e = E()) {
            QString p = QFileDialog::getSaveFileName(nullptr, tr("Save a Copy As"), Config::instance().lastDirOrHome());
            if (!p.isEmpty()) { QFile f(p); if (f.open(QIODevice::WriteOnly)) { f.write(e->text().toUtf8()); Config::instance().noteLastDir(p); } }
        }
    });
    file->addAction(tr("Save All"), this, [this]() {
        NpTypingFlush::before(nullptr);  // before the modified check below
        for (int i = 0; i < m_tabs->count(); i++) {
            auto *ed = m_tabs->editorAt(i);
            if (ed && ed->isModified() && !ed->filePath().isEmpty() &&
                saveEditorOrReport(ed, QString(), tr("The other files are still saved."))) {
                updateTabTitle(i);
                // Our own write: the watcher must not offer to reload it.
                if (m_fileWatcher) m_fileTimestamps[ed->filePath()] = QFileInfo(ed->filePath()).lastModified();
            }
        }
    }, QKeySequence("Ctrl+Alt+S"));
    file->addSeparator();
    file->addAction(tr("Rename..."), this, [this]() { promptRenameTab(m_tabs->currentIndex()); });
    file->addSeparator();
    file->addAction(tr("&Close"), this, [this]() { closeTab(m_tabs->currentIndex()); }, QKeySequence("Ctrl+W"));
    file->addAction(tr("Close All"), this, [this]() { closeAllTabs(); });
    file->addAction(tr("Close All BUT This"), this, [this]() {
        int cur = m_tabs->currentIndex();
        for (int i = m_tabs->count()-1; i >= 0; i--) if (i != cur) closeTab(i);
    });
    file->addAction(tr("Close All to the Left"), this, [this]() {
        int cur = m_tabs->currentIndex();
        for (int i = cur-1; i >= 0; i--) closeTab(i);
    });
    file->addAction(tr("Close All to the Right"), this, [this]() {
        int cur = m_tabs->currentIndex();
        for (int i = m_tabs->count()-1; i > cur; i--) closeTab(i);
    });
    file->addSeparator();
    file->addAction(tr("&Print..."), this, [E]() {
        if (auto *e = E()) {
            QPrinter printer; QPrintDialog dlg(&printer);
            if (dlg.exec() == QPrintDialog::Accepted) {
                QTextDocument doc(e->text());
                doc.print(&printer);
            }
        }
    }, QKeySequence("Ctrl+P"));
    file->addSeparator();
    m_recentMenu = file->addMenu(tr("Recent &Files"));
    updateRecentMenu();
    file->addSeparator();
    auto *exitAct = file->addAction(tr("E&xit"), this, &QMainWindow::close, Shortcuts::quit());
    exitAct->setMenuRole(QAction::QuitRole);

    // ═══ EDIT ═══
    auto *edit = mb->addMenu(tr("&Edit"));
    edit->addAction(tr("&Undo"), this, [E]() { if (auto *e = E()) e->undo(); }, QKeySequence("Ctrl+Z"));
    edit->addAction(tr("&Redo"), this, [E]() { if (auto *e = E()) e->redo(); }, QKeySequence("Ctrl+Y"));
    edit->addSeparator();
    edit->addAction(tr("Cu&t"), this, [E]() { if (auto *e = E()) e->cut(); }, QKeySequence("Ctrl+X"));
    edit->addAction(tr("&Copy"), this, [E]() { if (auto *e = E()) e->copy(); }, QKeySequence("Ctrl+C"));
    edit->addAction(tr("&Paste"), this, [E]() { if (auto *e = E()) e->paste(); }, QKeySequence("Ctrl+V"));
    edit->addAction(tr("&Delete"), this, [E]() { if (auto *e = E(); e && e->hasSelectedText()) e->removeSelectedText(); });
    edit->addAction(tr("Select &All"), this, [E]() { if (auto *e = E()) e->selectAll(); }, QKeySequence("Ctrl+A"));
    edit->addSeparator();

    auto *copyClip = edit->addMenu(tr("Copy to Clipboard"));
    copyClip->addAction(tr("Copy Full Path"), this, [E]() {
        if (auto *e = E(); e && !e->filePath().isEmpty()) QApplication::clipboard()->setText(QDir::toNativeSeparators(e->filePath()));
    });
    copyClip->addAction(tr("Copy Filename"), this, [E]() {
        if (auto *e = E(); e && !e->filePath().isEmpty()) QApplication::clipboard()->setText(QFileInfo(e->filePath()).fileName());
    });
    copyClip->addAction(tr("Copy Directory"), this, [E]() {
        if (auto *e = E(); e && !e->filePath().isEmpty()) QApplication::clipboard()->setText(QDir::toNativeSeparators(QFileInfo(e->filePath()).path()));
    });
    edit->addSeparator();

    // Case
    auto *caseMenu = edit->addMenu(tr("Convert Case to"));
    caseMenu->addAction(tr("&UPPERCASE"), this, [E]() {
        if (auto *e = E(); e && e->hasSelectedText()) e->replaceSelectedText(RustCore::convertCase(e->selectedText(), 0));
    }, QKeySequence("Ctrl+Shift+U"));
    caseMenu->addAction(tr("&lowercase"), this, [E]() {
        if (auto *e = E(); e && e->hasSelectedText()) e->replaceSelectedText(RustCore::convertCase(e->selectedText(), 1));
    }, QKeySequence("Ctrl+U"));
    caseMenu->addAction(tr("&Proper Case"), this, [E]() {
        if (auto *e = E(); e && e->hasSelectedText()) e->replaceSelectedText(RustCore::convertCase(e->selectedText(), 2));
    });
    caseMenu->addAction(tr("&Sentence case"), this, [E]() {
        if (auto *e = E(); e && e->hasSelectedText()) e->replaceSelectedText(RustCore::convertCase(e->selectedText(), 3));
    });
    caseMenu->addAction(tr("&iNVERT cASE"), this, [E]() {
        if (auto *e = E(); e && e->hasSelectedText()) e->replaceSelectedText(RustCore::convertCase(e->selectedText(), 4));
    });
    // Text that looks the same can be stored two ways (फ़ as U+095E or as
    // फ + nukta, é composed or as e + accent). NFC gives one spelling.
    edit->addAction(tr("Normali&ze Unicode (NFC)"), this, [this, E]() {
        auto *e = E();
        if (!e) return;
        const bool sel = e->hasSelectedText();
        const bool changed = e->normalizeToNfc();
        statusBar()->showMessage(
            changed ? (sel ? tr("Unicode in the selection normalized to NFC")
                           : tr("Unicode in the document normalized to NFC"))
                    : (sel ? tr("The selection is already in NFC")
                           : tr("The document is already in NFC")),
            4000);
    });

    // Line operations
    auto *lineOps = edit->addMenu(tr("&Line Operations"));
    lineOps->addAction(tr("&Duplicate Current Line"), this, [E]() { if (auto *e = E()) e->duplicateLine(); }, QKeySequence("Ctrl+D"));
    lineOps->addAction(tr("D&elete Current Line"), this, [E]() { if (auto *e = E()) e->deleteLine(); }, QKeySequence("Ctrl+Shift+K"));
    lineOps->addAction(tr("Move Line &Up"), this, [E]() { if (auto *e = E()) e->moveLineUp(); }, QKeySequence("Ctrl+Shift+Up"));
    lineOps->addAction(tr("Move Line Do&wn"), this, [E]() { if (auto *e = E()) e->moveLineDown(); }, QKeySequence("Ctrl+Shift+Down"));
    lineOps->addSeparator();
    lineOps->addAction(tr("Sort Lexicographically &Ascending"), this, [E]() {
        if (auto *e = E()) { e->selectAll(); e->replaceSelectedText(RustCore::sortLines(e->text(), 0)); }
    });
    lineOps->addAction(tr("Sort Lexicographically Desce&nding"), this, [E]() {
        if (auto *e = E()) { e->selectAll(); e->replaceSelectedText(RustCore::sortLines(e->text(), 1)); }
    });
    lineOps->addAction(tr("Sort as &Integers Ascending"), this, [E]() {
        if (auto *e = E()) { e->selectAll(); e->replaceSelectedText(RustCore::sortLines(e->text(), 2)); }
    });
    lineOps->addAction(tr("Sort as Integers Descending"), this, [E]() {
        if (auto *e = E()) { e->selectAll(); e->replaceSelectedText(RustCore::sortLines(e->text(), 3)); }
    });
    lineOps->addAction(tr("Sort by &Length Ascending"), this, [E]() {
        if (auto *e = E()) { e->selectAll(); e->replaceSelectedText(RustCore::sortLines(e->text(), 4)); }
    });
    lineOps->addAction(tr("Sort by Length Descending"), this, [E]() {
        if (auto *e = E()) { e->selectAll(); e->replaceSelectedText(RustCore::sortLines(e->text(), 5)); }
    });
    lineOps->addSeparator();
    lineOps->addAction(tr("&Remove Duplicate Lines"), this, [E]() {
        if (auto *e = E()) { e->selectAll(); e->replaceSelectedText(RustCore::removeDuplicates(e->text(), 0)); }
    });
    lineOps->addAction(tr("Remove Consecutive Duplicate Lines"), this, [E]() {
        if (auto *e = E()) { e->selectAll(); e->replaceSelectedText(RustCore::removeDuplicates(e->text(), 1)); }
    });
    auto *removeEmptyAct = lineOps->addAction(tr("Remove Empty Lines"), this, [E]() {
        if (auto *e = E()) { e->selectAll(); e->replaceSelectedText(RustCore::removeEmptyLines(e->text(), 0)); }
    });
    removeEmptyAct->setStatusTip(tr("Delete lines that have no characters at all. "
                                    "Lines with only spaces or tabs stay."));
    removeEmptyAct->setToolTip(removeEmptyAct->statusTip());
    auto *removeBlankAct = lineOps->addAction(tr("Remove Blank Lines"), this, [E]() {
        if (auto *e = E()) { e->selectAll(); e->replaceSelectedText(RustCore::removeEmptyLines(e->text(), 1)); }
    });
    removeBlankAct->setStatusTip(tr("Delete empty lines and lines that have only "
                                    "whitespace (spaces, tabs)."));
    removeBlankAct->setToolTip(removeBlankAct->statusTip());
    lineOps->setToolTipsVisible(true);
    lineOps->addSeparator();
    lineOps->addAction(tr("&Join Lines"), this, [E]() {
        if (auto *e = E(); e && e->hasSelectedText()) e->replaceSelectedText(RustCore::joinLines(e->selectedText(), " "));
    });
    lineOps->addAction(tr("Re&verse Line Order"), this, [E]() {
        if (auto *e = E()) { e->selectAll(); e->replaceSelectedText(RustCore::reverseLines(e->text())); }
    });

    // Comment / Uncomment — v0.1.44 added Toggle Block Comment + the familiar
    // shortcuts (Ctrl+Q / Ctrl+Shift+Q). Both menu items are always present;
    // they no-op silently when the active language has no syntax for that
    // kind of comment (right-click context menu greys them out instead).
    auto *commentMenu = edit->addMenu(tr("Comment/Uncomment"));
    auto *lineCommentAct = commentMenu->addAction(tr("Toggle &Line Comment"), this,
        [E]() { if (auto *e = E()) e->toggleComment(); });
    // v0.1.70 — Ctrl+Q reassigned to AI dock toggle (user preference,
    // closer to left hand than Ctrl+Shift+A). Line Comment keeps Ctrl+/
    // only.
    lineCommentAct->setShortcuts({QKeySequence("Ctrl+/")});
    auto *blockCommentAct = commentMenu->addAction(tr("Toggle &Block Comment"), this,
        [E]() { if (auto *e = E()) e->toggleBlockComment(); });
    blockCommentAct->setShortcut(QKeySequence("Ctrl+Shift+Q"));
    // v0.1.45 — explicit Comment / Uncomment per kind.
    // Comment Line = Ctrl+K. Uncomment Line = Ctrl+Alt+U — Ctrl+Shift+K is
    // reserved for Delete Current Line (Line Operations above); binding both
    // to Ctrl+Shift+K shadowed Delete Line (fixed v0.1.107).
    commentMenu->addSeparator();
    auto *commentLineAct = commentMenu->addAction(tr("&Comment Line"), this,
        [E]() { if (auto *e = E()) e->commentLine(); });
    commentLineAct->setShortcut(QKeySequence("Ctrl+K"));
    auto *uncommentLineAct = commentMenu->addAction(tr("&Uncomment Line"), this,
        [E]() { if (auto *e = E()) e->uncommentLine(); });
    uncommentLineAct->setShortcut(QKeySequence("Ctrl+Alt+U"));
    commentMenu->addAction(tr("Co&mment Block"), this,
        [E]() { if (auto *e = E()) e->commentBlock(); });
    commentMenu->addAction(tr("Uncomment Bl&ock"), this,
        [E]() { if (auto *e = E()) e->uncommentBlock(); });

    // Blank operations
    auto *blankMenu = edit->addMenu(tr("Blank Operations"));
    blankMenu->addAction(tr("Trim &Trailing Space"), this, [E]() {
        if (auto *e = E()) { e->selectAll(); e->replaceSelectedText(RustCore::trimLines(e->text(), 0)); }
    });
    blankMenu->addAction(tr("Trim &Leading Space"), this, [E]() {
        if (auto *e = E()) { e->selectAll(); e->replaceSelectedText(RustCore::trimLines(e->text(), 1)); }
    });
    blankMenu->addAction(tr("Trim &Both"), this, [E]() {
        if (auto *e = E()) { e->selectAll(); e->replaceSelectedText(RustCore::trimLines(e->text(), 2)); }
    });
    blankMenu->addSeparator();
    blankMenu->addAction(tr("TAB to &Space"), this, [E]() {
        if (auto *e = E()) { e->selectAll(); e->replaceSelectedText(RustCore::convertWhitespace(e->text(), e->tabWidth(), 0)); }
    });
    blankMenu->addAction(tr("Space to T&AB"), this, [E]() {
        if (auto *e = E()) { e->selectAll(); e->replaceSelectedText(RustCore::convertWhitespace(e->text(), e->tabWidth(), 1)); }
    });

    // EOL conversion
    // v0.1.42 — uses Editor::setEolModeByName so the status-bar EOL pill
    // refreshes via the eolModeChanged signal (was stuck on the original
    // EOL after conversion pre-v0.1.42 because the menu only updated
    // QsciScintilla but not Editor::m_eolName).
    auto *eolMenu = edit->addMenu(tr("EOL Conversion"));
    eolMenu->setObjectName(QStringLiteral("menuEolConversion"));  // status-bar EOL click
    // The id (English) drives the editor; the text is the status bar's translation.
    for (const char *eolId : {QT_TRANSLATE_NOOP("NppStatusBar", "Windows (CR LF)"),
                              QT_TRANSLATE_NOOP("NppStatusBar", "Unix (LF)"),
                              QT_TRANSLATE_NOOP("NppStatusBar", "Macintosh (CR)")}) {
        const QString id = QString::fromLatin1(eolId);
        eolMenu->addAction(QCoreApplication::translate("NppStatusBar", eolId), this, [this, E, id]() {
            if (auto *e = E()) { e->setEolModeByName(id, true); m_statusBar->updateEol(id); }
        });
    }

    // ── Insert Date / Time ──
    // Edit → Insert. Users reach for these often
    // in logs/changelogs/readmes. Three formats cover the common cases.
    edit->addSeparator();
    auto *insertMenu = edit->addMenu(tr("Insert"));
    insertMenu->addAction(tr("Date &Time (short)  — 2026-04-20 13:45"), this, [E]() {
        if (auto *e = E()) e->insert(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm"));
    }, QKeySequence("Ctrl+F5"));
    insertMenu->addAction(tr("&Date (yyyy-MM-dd)"), this, [E]() {
        if (auto *e = E()) e->insert(QDate::currentDate().toString("yyyy-MM-dd"));
    });
    // The month name comes from the system locale; the example shows it the same way.
    //: %1 = an example long date (20 April 2026) as it will be inserted.
    insertMenu->addAction(tr("Date (long)  — %1").arg(QDate(2026, 4, 20).toString("MMMM d, yyyy")), this, [E]() {
        if (auto *e = E()) e->insert(QDate::currentDate().toString("MMMM d, yyyy"));
    });
    insertMenu->addAction(tr("T&ime (HH:mm:ss)"), this, [E]() {
        if (auto *e = E()) e->insert(QTime::currentTime().toString("hh:mm:ss"));
    });
    insertMenu->addAction(tr("ISO 8601 timestamp"), this, [E]() {
        if (auto *e = E()) e->insert(QDateTime::currentDateTime().toString(Qt::ISODate));
    });
    insertMenu->addSeparator();
    // Both act where the user is typing: the editor or a plain text field.
    // Focus in another window (a dialog): nothing; no text input here: the editor.
    auto textTarget = [this, E]() -> QWidget * {
        QWidget *fw = QApplication::focusWidget();
        if (fw && !fw->isVisible()) fw = nullptr;
        if (fw && fw->window() != this) return nullptr;
        return NpTextField::target(fw, E());
    };
    auto *emojiAct = insertMenu->addAction(tr("&Emoji && Symbols..."), this, [this, E, textTarget]() {
        QWidget *target = textTarget();
        if (!target) return;
        if (target != E() && !NpTextField::isPlainField(target)) {
            statusBar()->showMessage(tr("This field is read-only."), 5000);
            return;
        }
        if (!m_emojiPicker) m_emojiPicker = new EmojiPicker(this);
        m_emojiPicker->popupFor(target);
    }, Shortcuts::emojiPicker());
    emojiAct->setObjectName(QStringLiteral("actionEmojiPicker"));
    //: Shortcut Alt+X: no top-level menu (File, Edit, ...) may use X as its Alt letter.
    auto *unicodeAct = insertMenu->addAction(tr("Toggle &Unicode Code / Character"), this, [this, E, textTarget]() {
        Editor *e = E();
        QWidget *target = textTarget();
        if (!target) return;
        if (target != e && !NpTextField::isPlainField(target)) {
            statusBar()->showMessage(tr("This field is read-only."), 5000);
            return;
        }
        const QString problem = target == e ? e->toggleUnicodeAtCaret(&EmojiCatalog::knows)
                                            : NpTextField::toggleUnicode(target, &EmojiCatalog::knows);
        if (!problem.isEmpty()) statusBar()->showMessage(problem, 5000);
    }, Shortcuts::unicodeToggle());
    unicodeAct->setObjectName(QStringLiteral("actionUnicodeToggle"));
    unicodeAct->setStatusTip(tr("Hex code before the caret (1F525 or U+1F525) to its character, "
                                "or the character before the caret to its code"));

    // Phonetic typing: on/off for this window, then the (global) language.
    // The status-bar indicator pops up the same menu.
    edit->addSeparator();
    m_typingMenu = edit->addMenu(tr("Phonetic T&yping"));
    m_typingMenu->setObjectName(QStringLiteral("menuPhoneticTyping"));
    m_typingAct = m_typingMenu->addAction(tr("&Phonetic Typing"));
    m_typingAct->setObjectName(QStringLiteral("actionPhoneticTyping"));
    m_typingAct->setCheckable(true);
    m_typingAct->setShortcut(Shortcuts::phoneticTyping());
    m_typingAct->setEnabled(!npTypingSchemes().isEmpty());
    connect(m_typingAct, &QAction::triggered, this, [this](bool on) {
        // In automatic mode the key flips the focused field, whatever the action showed.
        if (m_typing && typingAutoActive()) on = !typingEnabled();
        setTypingEnabled(on);
    });
    m_typingMenu->addSeparator();
    m_typingLangGroup = new QActionGroup(this);
    m_typingLangGroup->setExclusive(true);
    for (const TypingScheme &sc : npTypingSchemes()) {
        // Native name on the left, English name in the shortcut column.
        const QString label = sc.native.isEmpty() || sc.native == sc.name
                                  ? sc.name : sc.native + QLatin1Char('\t') + sc.name;
        QAction *a = m_typingMenu->addAction(label);
        a->setCheckable(true);
        a->setData(sc.id);
        m_typingLangGroup->addAction(a);
        connect(a, &QAction::triggered, this, [this, id = sc.id]() {
            Config::instance().typingScheme = id;
            Config::instance().save();
            for (QWidget *top : QApplication::topLevelWidgets())
                if (auto *mw = qobject_cast<MainWindow *>(top)) mw->applyTypingSettings();
            setTypingEnabled(true);
        });
    }
    applyTypingSettings();

    // ═══ SEARCH ═══
    auto *search = mb->addMenu(tr("&Search"));
    search->addAction(tr("&Find..."), this, [FD]() { FD()->showFind(); }, QKeySequence("Ctrl+F"));
    search->addAction(tr("Find in Files..."), this, [FD]() { FD()->showFindInFiles(); }, QKeySequence("Ctrl+Shift+F"));
    search->addAction(tr("Find &Next"), this, [this, FD]() {
        if (m_findDialog && !m_findDialog->findInput()->currentText().isEmpty()) m_findDialog->findNext();
        else FD()->showFind();
    }, QKeySequence("F3"));
    search->addAction(tr("Find &Previous"), this, [this, FD]() {
        if (m_findDialog && !m_findDialog->findInput()->currentText().isEmpty()) m_findDialog->findPrevious();
        else FD()->showFind();
    }, QKeySequence("Shift+F3"));
    search->addSeparator();
    search->addAction(tr("&Replace..."), this, [FD]() { FD()->showReplace(); }, Shortcuts::replace());
    search->addAction(tr("&Mark..."), this, [FD]() { FD()->showMark(); });
    search->addSeparator();
    search->addAction(tr("&Go to Line..."), this, [FD]() { FD()->showGoto(); }, QKeySequence("Ctrl+G"));
    search->addAction(tr("Go to Matching &Brace"), this, [this, E]() {
        // Try our Editor first
        if (auto *e = E()) { e->goToMatchingBrace(); return; }
        // Try any focused QsciScintilla (formatter panels etc)
        auto *focused = QApplication::focusWidget();
        auto *sci = qobject_cast<QsciScintilla *>(focused);
        if (!sci) return;
        int pos = (int)sci->SendScintilla(QsciScintilla::SCI_GETCURRENTPOS);
        auto isBrace = [](int c) { return c=='('||c==')'||c=='['||c==']'||c=='{'||c=='}'||c=='<'||c=='>'; };
        int bp = -1;
        int ch = (int)sci->SendScintilla(QsciScintilla::SCI_GETCHARAT, (unsigned long)pos, (long)0);
        if (isBrace(ch)) bp = pos;
        else if (pos > 0) { ch = (int)sci->SendScintilla(QsciScintilla::SCI_GETCHARAT, (unsigned long)(pos-1), (long)0); if (isBrace(ch)) bp = pos-1; }
        if (bp < 0) return;
        int mp = (int)sci->SendScintilla(QsciScintilla::SCI_BRACEMATCH, (unsigned long)bp, (long)0);
        if (mp >= 0) {
            sci->SendScintilla(QsciScintilla::SCI_BRACEHIGHLIGHT, (unsigned long)bp, (long)mp);
            sci->SendScintilla(QsciScintilla::SCI_GOTOPOS, (unsigned long)mp);
        } else {
            sci->SendScintilla(QsciScintilla::SCI_BRACEBADLIGHT, (unsigned long)bp);
        }
    }, QKeySequence("Ctrl+B"));
    search->addSeparator();

    auto *bmMenu = search->addMenu(tr("Bookmarks"));
    bmMenu->addAction(tr("Toggle Bookmark"), this, [E]() {
        if (auto *e = E()) { int l, c; e->getCursorPosition(&l, &c);
            if (e->markersAtLine(l) & 1) e->markerDelete(l, 0); else e->markerAdd(l, 0); }
    }, QKeySequence("Ctrl+F2"));
    bmMenu->addAction(tr("Next Bookmark"), this, [E]() {
        if (auto *e = E()) { int l, c; e->getCursorPosition(&l, &c);
            int n = e->markerFindNext(l+1, 1); if (n < 0) n = e->markerFindNext(0, 1);
            if (n >= 0) e->gotoLine(n+1); }
    }, QKeySequence("F2"));
    bmMenu->addAction(tr("Previous Bookmark"), this, [E]() {
        if (auto *e = E()) { int l, c; e->getCursorPosition(&l, &c);
            int n = e->markerFindPrevious(l-1, 1); if (n < 0) n = e->markerFindPrevious(e->lines()-1, 1);
            if (n >= 0) e->gotoLine(n+1); }
    }, QKeySequence("Shift+F2"));
    bmMenu->addAction(tr("Clear All Bookmarks"), this, [E]() { if (auto *e = E()) e->markerDeleteAll(0); });

    // ═══ VIEW ═══
    auto *view = mb->addMenu(tr("&View"));
    view->addAction(tr("Always on Top"), this, [this]() {
        auto flags = windowFlags();
        setWindowFlags(flags ^ Qt::WindowStaysOnTopHint);
        show();
    })->setCheckable(true);
    auto *fullScreenAct = view->addAction(tr("Toggle Full-Screen Mode"), this, [this]() {
        isFullScreen() ? showNormal() : showFullScreen();
    }, QKeySequence("F11"));
    m_previewAct = view->addAction(tr("Preview Pane"));
    m_previewAct->setObjectName("actPreviewPane");
    m_previewAct->setCheckable(true);
    m_previewAct->setShortcut(QKeySequence("Ctrl+Shift+V"));
    connect(m_previewAct, &QAction::toggled, this, [this, sized = false](bool on) mutable {
        if (!m_previewPane || !m_editorSplit) return;
        if (!on) rememberPreviewPaneState();
        if (on) m_previewPane->setSource(currentEditor());
        m_previewPane->setVisible(on);
        if (on && !sized) {
            sized = true;
            const int total = qMax(m_editorSplit->width(), 2);
            m_editorSplit->setSizes({total * 55 / 100, total - total * 55 / 100});
        }
        if (!m_standaloneNoSession) {
            Config::instance().previewPaneVisible = on;
            Config::instance().save();
        }
    });
    connect(m_editorSplit, &QSplitter::splitterMoved, this, [this]() { rememberPreviewPaneState(); });
    // Ctrl+Return runs the SQL cell at the cursor, Ctrl+Shift+Return also moves to
    // the next cell; enabled only while the pane shows a SQL notebook so the keys
    // are never swallowed otherwise. The View-menu twins carry no shortcut (no ambiguity).
    auto runSqlAtCursor = [this](bool advance) {
        Editor *ed = currentEditor();
        if (!ed || !m_previewPane || !m_previewPane->isVisible()) return;
        if (m_previewPane->source() != ed) m_previewPane->setSource(ed);
        m_previewPane->refreshNow();
        if (m_previewPane->mode() != PreviewPane::Mode::SqlNotebook) return;
        int line = 0, col = 0;
        ed->getCursorPosition(&line, &col);
        SqlNotebookWidget *nb = m_previewPane->sqlNotebook();
        const QString text = ed->text();
        nb->runAtCursor(text, line, col);
        int nextLine = 0, nextCol = 0;
        if (!advance || !nb->nextRunTarget(text, line, col, &nextLine, &nextCol)) return;
        ed->setCursorPosition(nextLine, nextCol);
        ed->ensureLineVisible(nextLine);
    };
    QList<QAction *> sqlCellActs;
    const struct { const char *text; QKeySequence key; bool advance; } sqlCellDefs[] = {
        {QT_TR_NOOP("Run SQL Cell"), QKeySequence(Qt::CTRL | Qt::Key_Return), false},
        {QT_TR_NOOP("Run SQL Cell and Advance"), QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_Return), true}};
    for (const auto &d : sqlCellDefs) {
        auto *keyAct = new QAction(tr(d.text), this);
        keyAct->setShortcut(d.key);
        keyAct->setShortcutContext(Qt::WidgetWithChildrenShortcut);
        m_tabs->addAction(keyAct);
        auto *menuAct = view->addAction(QString());
        const char *source = d.text;
        const QKeySequence key = d.key;
        auto label = [menuAct, source, key]() {
            menuAct->setText(QStringLiteral("%1    %2").arg(tr(source), key.toString(QKeySequence::NativeText)));
        };
        label();
        UiRetranslate::onSwitch(menuAct, label);
        const bool advance = d.advance;
        for (QAction *a : {keyAct, menuAct}) {
            a->setEnabled(false);
            connect(a, &QAction::triggered, this, [runSqlAtCursor, advance]() { runSqlAtCursor(advance); });
            sqlCellActs << a;
        }
    }
    auto syncRunSqlCell = [this, sqlCellActs]() {
        const bool on = m_previewPane && m_previewPane->isVisible()
                        && m_previewPane->mode() == PreviewPane::Mode::SqlNotebook;
        for (QAction *a : sqlCellActs) a->setEnabled(on);
    };
    connect(m_previewPane, &PreviewPane::modeChanged, this, syncRunSqlCell);
    connect(m_previewAct, &QAction::toggled, this, syncRunSqlCell);
    view->addSeparator();

    // v0.1.42 — every View toggle now: (1) actually applies to the editor,
    // (2) reflects the editor's TRUE state via setChecked, (3) persists
    // its sticky-state config field, (4) propagates to all open tabs.
    // QActions are tagged with objectName so syncViewMenuToActiveEditor()
    // can refresh them on tab switch.
    // v0.1.124 — Show Symbol. The old menu had three items that poked the
    // editor directly, persisted nothing, and could not show a single
    // invisible Unicode character: a file containing U+200B looked identical
    // to one without it. All state now lives in Config and is applied through
    // Editor::applySymbolSettings(), so it propagates to every tab and
    // survives a restart. Which characters each item draws is
    // EditorSymbols::setsFor(), from tables generated out of Unicode's data.
    auto *symMenu = view->addMenu(tr("Show Symbol"));
    // QMenu swallows QAction tooltips unless this is set, and the two new
    // entries are the ones a user is least likely to guess from the label.
    symMenu->setToolTipsVisible(true);

    // Push the current Config to every open tab and refresh the checkmarks.
    auto applySymbolsEverywhere = [this]() {
        Config::instance().save();
        for (int i = 0; i < m_tabs->count(); ++i)
            if (auto *e = m_tabs->editorAt(i)) e->applySymbolSettings();

        // Secondary views are plain QsciScintilla, not Editor, so they never
        // see applySymbolSettings(). Sweeping every live widget catches the
        // Compare panes and the formatter output without this menu needing to
        // know they exist — and Compare is the one that matters, since two
        // files differing only by an invisible character would otherwise show
        // as two identical lines flagged as different.
        for (QWidget *w : QApplication::allWidgets())
            if (auto *sci = qobject_cast<QsciScintilla *>(w))
                if (!qobject_cast<Editor *>(w)) Editor::applySymbolsTo(sci);

        syncViewMenuToActiveEditor();
    };

    auto addSymbolToggle = [&](const char *label, const char *objName,
                               bool Config::*field) {
        auto *act = symMenu->addAction(tr(label));
        act->setObjectName(QString::fromLatin1(objName));
        act->setCheckable(true);
        act->setChecked(Config::instance().*field);
        QObject::connect(act, &QAction::toggled, this,
                         [applySymbolsEverywhere, field](bool on) {
            Config::instance().*field = on;
            applySymbolsEverywhere();
        });
        return act;
    };

    addSymbolToggle(QT_TR_NOOP("Show Space and Tab"), "viewShowWhitespace",
                    &Config::showWhitespace);
    addSymbolToggle(QT_TR_NOOP("Show End of Line"), "viewShowEol", &Config::showEol);
    // The three character toggles keep their original object names and Config
    // keys; their sets are documented in scripts/gen_invisible_chars.py.
    addSymbolToggle(QT_TR_NOOP("Show Control Characters and Line Breaks"), "viewShowControlChars",
                    &Config::showControlChars)
        ->setToolTip(tr("Control characters such as ESC and BEL, and the line breaks that are not "
                        "CR or LF: vertical tab, form feed, next line, line and paragraph separator"));
    addSymbolToggle(QT_TR_NOOP("Show Format Characters and Special Spaces"), "viewShowNonPrinting",
                    &Config::showNonPrintingChars)
        ->setToolTip(tr("Zero-width and bidirectional formatting characters, the byte order mark, "
                        "tag characters, and every space other than the plain one"));
    addSymbolToggle(QT_TR_NOOP("Show Default-Ignorable Characters"), "viewShowOtherInvisible",
                    &Config::showOtherInvisible)
        ->setToolTip(tr("Characters Unicode lets a font draw as nothing: variation selectors, "
                        "Hangul fillers, joiners and the format characters among them"));

    // "Show All Characters" is a fan-out, not another independent setting —
    // it drives the five above, so it means what it says. Its own checkmark is
    // derived in syncViewMenuToActiveEditor() and reads as checked only when
    // all five really are on.
    auto *actShowAll = symMenu->addAction(tr("Show All Characters"));
    actShowAll->setObjectName("viewShowAllCharacters");
    actShowAll->setCheckable(true);
    QObject::connect(actShowAll, &QAction::toggled, this,
                     [applySymbolsEverywhere](bool on) {
        auto &cfg = Config::instance();
        cfg.showWhitespace = cfg.showEol = on;
        cfg.showNonPrintingChars = cfg.showControlChars = on;
        cfg.showOtherInvisible = on;
        applySymbolsEverywhere();
    });

    // What the blobs above say: a short name ("ZWSP") or the code point
    // ("U+200B"), for pasting into a bug report or a regex.
    auto *labelMenu = symMenu->addMenu(tr("Symbol Labels"));
    auto *labelGroup = new QActionGroup(this);
    labelGroup->setExclusive(true);

    auto addLabelAction = [&](const char *label, const char *objName, const char *value) {
        auto *act = labelMenu->addAction(tr(label));
        act->setObjectName(QString::fromLatin1(objName));
        act->setCheckable(true);
        act->setActionGroup(labelGroup);
        // Checked BEFORE connecting: doing it after fires toggled() during
        // construction, which would write and save Config before the user has
        // touched anything.
        act->setChecked(Config::instance().symbolLabel == QLatin1String(value));
        QObject::connect(act, &QAction::toggled, this,
                         [applySymbolsEverywhere, value](bool on) {
            if (!on) return;   // the group also un-checks the previous action
            Config::instance().symbolLabel = QString::fromLatin1(value);
            applySymbolsEverywhere();
        });
        return act;
    };

    addLabelAction(QT_TR_NOOP("Short Name"), "viewSymbolLabelShortName",
                   Config::kSymbolLabelShortName)
        ->setToolTip(tr("Draw U+200B as \"ZWSP\""));
    addLabelAction(QT_TR_NOOP("Code Point"), "viewSymbolLabelCodePoint",
                   Config::kSymbolLabelCodePoint)
        ->setToolTip(tr("Draw U+200B as \"U+200B\""));

    symMenu->addSeparator();

    auto *actShowIndent = symMenu->addAction(tr("Show Indent Guide"));
    actShowIndent->setObjectName("viewShowIndentGuide");
    actShowIndent->setCheckable(true);
    actShowIndent->setChecked(Config::instance().showIndentGuides);
    QObject::connect(actShowIndent, &QAction::toggled, this, [this](bool on) {
        auto &cfg = Config::instance();
        cfg.showIndentGuides = on;
        cfg.save();
        for (int i = 0; i < m_tabs->count(); ++i) {
            if (auto *e = m_tabs->editorAt(i)) e->setIndentationGuides(on);
        }
    });

    addSymbolToggle(QT_TR_NOOP("Show Wrap Symbol"), "viewShowWrapSymbol",
                    &Config::showWrapSymbol);

    auto *zoomMenu = view->addMenu(tr("Zoom"));
    // v0.1.42 — zoom now persists to Config::fontSize via Editor's helpers
    // and propagates to every open tab through applyConfig().
    zoomMenu->addAction(tr("Zoom In"), this, [this]() {
        Config::instance().fontSize = qBound(6, Config::instance().fontSize + 1, 48);
        Config::instance().save();
        applyConfigEverywhere();
    }, QKeySequence("Ctrl+="));
    zoomMenu->addAction(tr("Zoom Out"), this, [this]() {
        Config::instance().fontSize = qBound(6, Config::instance().fontSize - 1, 48);
        Config::instance().save();
        applyConfigEverywhere();
    }, QKeySequence("Ctrl+-"));
    zoomMenu->addAction(tr("Restore Default Zoom"), this, [this]() {
        Config::instance().fontSize = 11;
        Config::instance().save();
        applyConfigEverywhere();
    }, QKeySequence("Ctrl+0"));

    view->addSeparator();
    auto *actWordWrap = view->addAction(tr("Word Wrap"));
    actWordWrap->setObjectName("viewWordWrap");
    actWordWrap->setCheckable(true);
    actWordWrap->setChecked(Config::instance().wordWrap);
    QObject::connect(actWordWrap, &QAction::toggled, this, [this](bool on) {
        auto &cfg = Config::instance();
        cfg.wordWrap = on;
        cfg.save();
        // Within each tab's size limits: wrapping a big file lays out every
        // line and froze the window for seconds to minutes.
        int heldOff = 0;
        for (int i = 0; i < m_tabs->count(); ++i) {
            if (auto *e = m_tabs->editorAt(i)) {
                e->applySizeLimits();
                if (e->wrapHeldOff()) ++heldOff;
            }
        }
        if (heldOff > 0)
            statusBar()->showMessage(
                tr("Word wrap stays off for files over %1 MB: wrapping them would make the "
                   "editor freeze.")
                    .arg(NpLargeDoc::kWrapMaxBytes / NpLargeDoc::kMiB),
                8000);
    });
    view->addSeparator();

    auto *foldMenu = view->addMenu(tr("Fold All"));
    foldMenu->addAction(tr("Fold All"), this, [E]() { if (auto *e = E()) e->foldAll(); }, QKeySequence("Alt+0"));
    foldMenu->addAction(tr("Unfold All"), this, [E]() { if (auto *e = E()) e->clearFolds(); }, QKeySequence("Alt+Shift+0"));

    view->addSeparator();
    QAction *summaryAct = view->addAction(tr("Summary..."), this, [E, this]() {
        auto *e = E(); if (!e) return;
        // Native digits at full size: rich text only when there are any.
        QMessageBox::information(this, tr("Summary"), npRichDigits(
            tr("Path: %1\nLines: %2\nLength: %3\nLanguage: %4\nEncoding: %5\nEOL: %6")
            .arg(e->filePath().isEmpty() ? tr("(unsaved)") : e->filePath())
            .arg(npDisplayNumber(e->lines())).arg(npDisplayNumber(e->text().length()))
            .arg(e->language()).arg(e->encoding()).arg(e->eolModeName()),
            QApplication::font("QMessageBox")));
    });
    summaryAct->setObjectName(QStringLiteral("actSummary"));
    view->addSeparator();

    auto *explorerAct = view->addAction(tr("Folder as Workspace"));
    explorerAct->setCheckable(true);
    explorerAct->setShortcut(QKeySequence("Ctrl+Shift+E"));
    // v0.1.61 — explorer is gated to Coding mode. The View toggle only
    // works while Coding mode is active in the AI dock; otherwise it's
    // a no-op so we preserve the "explorer == coding workspace" invariant.
    connect(explorerAct, &QAction::triggered, this, [this, explorerAct]() {
        const bool codingOn = m_aiDockPanel && m_aiDockPanel->isCodingMode()
                              && m_aiDockHost && m_aiDockHost->isVisible();
        if (!codingOn) {
            explorerAct->setChecked(false);
            statusBar()->showMessage(
                tr("Folder as Workspace requires Coding mode in the AI dock."), 4000);
            return;
        }
        m_explorer->setVisible(!m_explorer->isVisible());
        explorerAct->setChecked(m_explorer->isVisible());
    });

    auto *funcAct = view->addAction(tr("Function List"));
    funcAct->setCheckable(true);
    connect(funcAct, &QAction::triggered, this, [this, funcAct]() {
        m_funcList->setVisible(!m_funcList->isVisible());
        funcAct->setChecked(m_funcList->isVisible());
        if (m_funcList->isVisible()) if (auto *e = currentEditor()) m_funcList->updateSymbols(e->text(), e->language());
    });

    // ═══ TOOLS ═══
    // Primary power-tools menu. Ordered top-down by a marketing-first
    // hierarchy so the first thing users see is AI:
    //   1. ══ AI ══                (AI Assistant — the headline feature)
    //   2. ══ Search ══             (Project Search)
    //   3. ══ Workflow ══           (Terminal, Compare, Markdown)
    //   4. ══ Formatters ══         (JSON, HTML, SQL, Bracket)
    //   5. ══ Integrations ══       (REST Client, Git)
    // Section headers are rendered via disabled actions with unicode
    // horizontal lines so the groups visually separate.
    auto *feat = mb->addMenu(tr("&Tools"));

    auto sectionHeader = [feat](const char *title) {
        auto *s = feat->addAction(QString());
        auto label = [s, title]() { s->setText("── " + tr(title) + " ──────"); };
        label();
        UiRetranslate::onSwitch(s, label);
        s->setEnabled(false);
        QFont f = s->font(); f.setWeight(QFont::DemiBold); f.setPointSize(f.pointSize() - 1);
        s->setFont(f);
        return s;
    };

    sectionHeader(QT_TR_NOOP("AI"));

    // --- Dock AI on the right (Cursor-style 3-column layout) ---
    auto *aiDockAct = feat->addAction(tr("Dock AI Assistant on Right    Ctrl+Alt+A"));
    aiDockAct->setCheckable(true);
    aiDockAct->setShortcut(QKeySequence("Ctrl+Alt+A"));
    aiDockAct->setStatusTip(tr("Toggle the AI Assistant as a right-side panel — "
                            "3-column layout with file tree on left, editor in middle."));
    connect(aiDockAct, &QAction::triggered, this, [this, aiDockAct]() {
        toggleAiDock();
        if (aiDockAct) aiDockAct->setChecked(m_aiDockHost && m_aiDockHost->isVisible());
    });

    // --- AI Assistant ---
    // AI Assistant — toggles the persistent right-side dock instead of
    // spawning a new editor tab. One chat, always in the same place, so
    // switching between files doesn't reset the conversation. Matches
    // the Cursor / VS Code layout the user asked for.
    // v0.1.70 — Ctrl+Q + Ctrl+Shift+A; macOS keeps only the latter (Cmd+Q = Quit).
    auto *aiAct = feat->addAction(tr("AI Assistant"));
    aiAct->setProperty(kFeatureActionProp, QStringLiteral("AIAssistant"));
    aiAct->setObjectName("actAiAssistant");
    aiAct->setCheckable(true);
    aiAct->setShortcuts(Shortcuts::aiAssistant());
    aiAct->setStatusTip(tr("Toggle the AI Assistant dock (right side). Persistent chat that sees all your open files + workspace. Configure backends in Settings → Preferences → AI."));
    connect(aiAct, &QAction::triggered, this, [this, aiAct]() {
        toggleAiDock();
        aiAct->setChecked(isAiDockVisible());
    });

    // v0.1.71 — AI interaction log viewer. Opens a read-only dialog with
    // every request/response that has hit any cloud or local LLM over
    // the last 7 days. Filters by backend / model / mode and exports
    // JSON. Includes a toggle to opt out of logging entirely.
    auto *aiLogAct = feat->addAction(tr("AI Interaction Log…"));
    aiLogAct->setStatusTip(tr("Audit every request/response sent to cloud or local LLMs in the last 7 days. SQLite-backed, credential-scrubbed, opt-out-able."));
    connect(aiLogAct, &QAction::triggered, this, [this]() {
        AiLogDialog dlg(this);
        dlg.exec();
    });

    feat->addSeparator();
    sectionHeader(QT_TR_NOOP("Search"));

    // --- Project Search — fast folder-wide file-name + content search ---
    auto *projectSearchAct = feat->addAction(tr("Project Search      Ctrl+Shift+G"));
    projectSearchAct->setProperty(kFeatureActionProp, QStringLiteral("ProjectSearch"));
    projectSearchAct->setShortcut(QKeySequence("Ctrl+Shift+G"));
    projectSearchAct->setStatusTip(tr("Recursively search file names AND file contents across a folder tree, streamed to a clickable tree."));
    connect(projectSearchAct, &QAction::triggered, this, [this, E]() {
        auto *ps = new ProjectSearch;
        // Theme propagation — panel re-applies psearchPalette() styles
        // when the user flips themes.
        connect(this, &MainWindow::themeChanged, ps, &ProjectSearch::onThemeChanged);
        // Folder cascade: current file's folder → file-explorer workspace root
        // → $HOME as the last resort. Walking $HOME is ~always wrong (the
        // walker sees millions of files), so we prefer a narrower default
        // whenever one is available.
        QString defaultFolder;
        if (auto *e = E(); e && !e->filePath().isEmpty())
            defaultFolder = QFileInfo(e->filePath()).path();
        else if (m_explorer && !m_explorer->workspaceRoot().isEmpty())
            defaultFolder = m_explorer->workspaceRoot();
        if (!defaultFolder.isEmpty())
            ps->setFolder(defaultFolder);
        connect(ps, &ProjectSearch::openFileAtLine, this,
                [this](const QString &path, int line) {
            openFile(path);
            if (auto *ed = currentEditor()) ed->gotoLine(line);
        });
        connect(ps, &ProjectSearch::openFileAtLineCol, this,
                [this](const QString &path, int line, int col) {
            openFile(path);
            if (auto *ed = currentEditor()) {
                // setCursorPosition is 0-based; gotoLine is 1-based. The
                // search column counts UTF-16 units; QScintilla's index
                // counts code points.
                ed->setCursorPosition(line - 1, NpText::utf16ToCodePointIndex(
                                                    ed->text(line - 1), col - 1));
                ed->ensureLineVisible(line - 1);
            }
        });
        // v0.1.44 — close button inside the search panel header → drop the tab.
        connect(ps, &ProjectSearch::closeRequested, this, [this, ps]() {
            int i = m_tabs->indexOf(ps);
            if (i >= 0) m_tabs->removeTab(i);
            ps->deleteLater();
        });
        exitAiFullscreenIfActive();
        ps->setProperty(kToolKeyProp, QStringLiteral("Project Search"));
        int idx = m_tabs->addTab(ps, tr("Project Search"));
        m_tabs->setCurrentIndex(idx);
        ps->focusQuery();
    });

    feat->addSeparator();
    sectionHeader(QT_TR_NOOP("Workflow"));

    // --- Terminal ---
    // Not checkable — every trigger opens a NEW terminal tab, so a
    // checked state would lie about visibility.
    auto *termAct = feat->addAction(tr("Terminal"));
    termAct->setProperty(kFeatureActionProp, QStringLiteral("Terminal"));
    termAct->setShortcut(Shortcuts::terminal());
    termAct->setStatusTip(tr("Opens a terminal in a new tab."));
    connect(termAct, &QAction::triggered, this, [this, E]() {
        auto *term = new TerminalWidget;
        // Theme propagation — re-colour chrome when user flips themes.
        connect(this, &MainWindow::themeChanged, term, &TerminalWidget::onThemeChanged);
        if (auto *e = E(); e && !e->filePath().isEmpty())
            term->setWorkingDirectory(QFileInfo(e->filePath()).path());
        exitAiFullscreenIfActive();
        term->setProperty(kToolKeyProp, QStringLiteral("Terminal"));
        int idx = m_tabs->addTab(term, tr("Terminal"));
        m_tabs->setCurrentIndex(idx);
    });

    // --- Tahni, the git client (the toolbar's Tahni button triggers this
    // through the "Git" key; keys and object names stay as they were) ---
    auto *gitToolAct = feat->addAction(tr("Tahni"));
    gitToolAct->setObjectName(QStringLiteral("actGitTool"));
    gitToolAct->setProperty(kFeatureActionProp, QStringLiteral("Git"));
    gitToolAct->setShortcut(Shortcuts::gitTool());
    // "git" in the tips: whoever looks for git finds Tahni.
    gitToolAct->setStatusTip(tr("Opens Tahni, the built-in git client: save versions, branches, "
                                "history, push and pull, with Undo for every action."));
    gitToolAct->setToolTip(gitToolAct->statusTip());
    connect(gitToolAct, &QAction::triggered, this, &MainWindow::openGitToolTab);

    // --- Markdown Converter ---
    auto *mdMenu = feat->addMenu(tr("Markdown Converter"));
    // Bodies live in MainWindow::markdownConvert (shared with MCP).
    const struct { const char *label; const char *op; } mdItems[] = {
        {QT_TR_NOOP("Selection → Markdown Table"), "table"},
        {QT_TR_NOOP("Selection → Markdown List"), "list"},
        {QT_TR_NOOP("Selection → Markdown Code Block"), "code_block"},
        {QT_TR_NOOP("Selection → Bold"), "bold"},
        {QT_TR_NOOP("Selection → Italic"), "italic"},
        {QT_TR_NOOP("Selection → Link"), "link"},
        {QT_TR_NOOP("Selection → Heading"), "heading"},
        {QT_TR_NOOP("HTML → Markdown (strip tags)"), "html_to_markdown"},
    };
    for (const auto &it : mdItems) {
        const QString op = QString::fromLatin1(it.op);
        mdMenu->addAction(tr(it.label), this, [E, op]() {
            auto *e = E(); if (!e || !e->hasSelectedText()) return;
            const QString out = markdownConvert(op, e->selectedText());
            if (!out.isNull()) e->replaceSelectedText(out);
        });
    }

    // --- REST Client ---
    auto *restAct = feat->addAction(tr("REST Client (.http)"));
    restAct->setProperty(kFeatureActionProp, QStringLiteral("RESTClient"));
    restAct->setShortcut(QKeySequence("Ctrl+Shift+R"));
    restAct->setStatusTip(tr("Opens REST client in a new tab. Select HTTP request first."));
    auto newRestTab = [this]() {
        auto *rest = new RestClient;
        // Theme propagation — palette-driven stylesheets re-render.
        connect(this, &MainWindow::themeChanged, rest, &RestClient::onThemeChanged);
        connect(rest, &RestClient::openInTabRequested, this,
                [this](const QString &text, const QString &lang) {
                    Editor *ed = newFile();
                    if (!ed) return;
                    {
                        Editor::ScopedBulkLoad bulk(ed);
                        ed->setText(text);
                    }
                    ed->setLanguage(lang);
                    m_statusBar->updateLanguage(lang);
                });
        exitAiFullscreenIfActive();
        rest->setProperty(kToolKeyProp, QStringLiteral("REST Client"));
        int idx = m_tabs->addTab(rest, tr("REST Client"));
        m_tabs->setCurrentIndex(idx);
        return rest;
    };
    m_newRestTab = newRestTab;
    connect(restAct, &QAction::triggered, this, [E, newRestTab]() {
        Editor *src = E();
        const QString sel = src && src->hasSelectedText() ? src->selectedText() : QString();
        const QString path = src ? src->filePath() : QString();
        RestClient *rest = newRestTab();
        if (!sel.isEmpty()) rest->executeRequest(sel, path);
    });

    // Send Request: the .http request under the caret goes to the REST
    // Client tab (reused if one is open). Enabled only on .http/.rest tabs,
    // so Ctrl+Alt+R is never taken from anything else.
    auto *sendHttpAct = feat->addAction(tr("Send Request"));
    sendHttpAct->setObjectName(QStringLiteral("actSendHttpRequest"));
    sendHttpAct->setShortcut(Shortcuts::sendHttpRequest());
    sendHttpAct->setStatusTip(tr("Send the request under the caret in a .http or .rest file to the REST Client."));
    sendHttpAct->setEnabled(false);
    auto sendHttpAt = [this, newRestTab](Editor *ed, int line) {
        if (!ed) return;
        RestClient *rest = qobject_cast<RestClient *>(m_tabs->currentWidget());
        for (int i = m_tabs->count() - 1; !rest && i >= 0; --i)
            rest = qobject_cast<RestClient *>(m_tabs->widget(i));
        if (rest) {
            exitAiFullscreenIfActive();
            m_tabs->setCurrentWidget(rest);
        } else {
            rest = newRestTab();
        }
        rest->sendHttpRequest(ed->text(), line, ed->filePath());
    };
    connect(sendHttpAct, &QAction::triggered, this, [this, sendHttpAt]() {
        Editor *ed = m_tabs->currentEditor();
        auto *sup = HttpEditorSupport::ensure(ed);
        if (!sup || !sup->isActive()) return;
        int line = 0, col = 0;
        ed->getCursorPosition(&line, &col);
        sendHttpAt(ed, line);
    });
    auto syncHttpTab = [this, sendHttpAct, sendHttpAt]() {
        bool created = false;
        HttpEditorSupport *sup = HttpEditorSupport::ensure(m_tabs->currentEditor(), &created);
        if (sup && created) {
            connect(sup, &HttpEditorSupport::sendRequested, this, sendHttpAt);
            connect(sup, &HttpEditorSupport::activeChanged, sendHttpAct, [this, sendHttpAct, sup](bool on) {
                sendHttpAct->setEnabled(on && m_tabs->currentEditor() == sup->editor());
            });
        }
        if (sup) sup->refreshMarkerColors();
        sendHttpAct->setEnabled(sup && sup->isActive());
    };
    connect(m_tabs, &QTabWidget::currentChanged, this, syncHttpTab);
    connect(this, &MainWindow::themeChanged, this, syncHttpTab);

    // --- Noter (meeting thinkpad) ---
    // v0.1.112 — "(toggle)" in the label because triggering it CLOSES the
    // tab when Noter is already focused (see the connect below). The
    // feature toolbar and Welcome cards find it by its kFeatureActionProp key.
    m_noterAct = feat->addAction(tr("Noter — Meeting Thinkpad (toggle)        Ctrl+Alt+N"));
    m_noterAct->setProperty(kFeatureActionProp, QStringLiteral("Noter"));
    m_noterAct->setCheckable(true);
    m_noterAct->setShortcut(QKeySequence("Ctrl+Alt+N"));
    m_noterAct->setStatusTip(tr("Toggle Noter — meeting notes with AI Extract (summary + action items) and reminders that fire while Notepatra is running. New note: Ctrl+Alt+M."));
    connect(m_noterAct, &QAction::triggered, this, [this]() {
        // v0.1.97 — toggle behavior, matches the AI dock pattern (Ctrl+Q).
        // Three states:
        //   - Tab doesn't exist  → create + focus
        //   - Tab exists, NOT current → focus
        //   - Tab exists, IS current → close
        // This makes the toolbar/keybind a true on/off switch.
        int existingIdx = -1;
        NotesPanel *noter = findNoterPanel(&existingIdx);
        if (noter && existingIdx == m_tabs->currentIndex()) {
            // Currently focused → close. (The destroyed-connection wired in
            // ensureNoterTab also clears the checkmark — redundant but
            // harmless here; it exists for the generic closeTab path.)
            m_tabs->removeTab(existingIdx);
            delete noter;
            m_noterAct->setChecked(false);
            return;
        }
        ensureNoterTab();
    });

    // --- Diagram (flow / ER / system, .npd) ---
    auto *diagAct = feat->addAction(tr("Diagram — Flow / ER / System (.npd)"));
    diagAct->setProperty(kFeatureActionProp, QStringLiteral("Diagram"));
    diagAct->setCheckable(true);
    diagAct->setStatusTip(tr("Author flow charts, ER diagrams and system designs in .npd text with a "
                          "live canvas preview, AI generation, and PNG/SVG/PDF/HTML export."));
    connect(diagAct, &QAction::triggered, this, [this, diagAct]() {
        // Same on/off toggle as Noter: absent → create+focus; present-not-current
        // → focus; present-and-current → close.
        DiagramEditor *diag = nullptr;
        int existingIdx = -1;
        for (int i = 0; i < m_tabs->count(); ++i) {
            if (auto *de = qobject_cast<DiagramEditor*>(m_tabs->widget(i))) {
                diag = de;
                existingIdx = i;
                break;
            }
        }
        if (diag && existingIdx == m_tabs->currentIndex()) {
            // Through closeTab, so unsaved .npd edits get Save / Discard /
            // Cancel instead of being deleted silently.
            // Checked while any Diagram tab is open (Cancel kept this one, or
            // another one is still open).
            closeTab(existingIdx);
            bool anyDiagram = false;
            for (int i = 0; i < m_tabs->count() && !anyDiagram; ++i)
                anyDiagram = qobject_cast<DiagramEditor *>(m_tabs->widget(i)) != nullptr;
            diagAct->setChecked(anyDiagram);
            return;
        }
        if (!diag) existingIdx = newDiagramTab(QString(), QString());
        else m_tabs->setCurrentIndex(existingIdx);
        diagAct->setChecked(true);
    });

    // --- Password Generator ---
    m_passwordAct = feat->addAction(tr("Password Generator — Passwords / Passphrases / SSH keys"));
    m_passwordAct->setProperty(kFeatureActionProp, QStringLiteral("PasswordGenerator"));
    m_passwordAct->setCheckable(true);
    m_passwordAct->setStatusTip(tr("Generate random passwords, word passphrases or SSH key pairs "
                                "(Ed25519, ECDSA, RSA) from the OS random source, with a live "
                                "entropy readout. Nothing is written to disk until you save "
                                "a key, and the clipboard self-clears."));
    connect(m_passwordAct, &QAction::triggered, this, [this]() {
        // Same on/off toggle as Noter and Diagram: absent -> create+focus;
        // present-not-current -> focus; present-and-current -> close.
        PasswordGenPanel *gen = nullptr;
        int existingIdx = -1;
        for (int i = 0; i < m_tabs->count(); ++i) {
            if (auto *pg = qobject_cast<PasswordGenPanel*>(m_tabs->widget(i))) {
                gen = pg;
                existingIdx = i;
                break;
            }
        }
        if (gen && existingIdx == m_tabs->currentIndex()) {
            // The destroyed-connection wired in newPasswordTab() clears the
            // checkmark, so every close path agrees — this one, Ctrl+W, the
            // tab's X, and Close All.
            m_tabs->removeTab(existingIdx);
            delete gen;
            if (m_tabs->count() == 0) newFile();
            return;
        }
        if (!gen) {
            newPasswordTab();
            return;
        }
        // Focusing an already-open tab. trigger() has ALREADY flipped the
        // action to unchecked on the way in, so without this the button
        // sits dark next to an open tab.
        m_tabs->setCurrentIndex(existingIdx);
        m_passwordAct->setChecked(true);
    });

    // --- Hex Editor ---
    feat->addAction(tr("Hex Editor — View Binary"), this, [this, E]() {
        auto *e = E();
        if (e && !e->filePath().isEmpty()) {
            auto *dlg = new HexEditorDialog(e->filePath(), this);
            // Theme propagation — info-strip + canvas restyle on flip.
            connect(this, &MainWindow::themeChanged, dlg, &HexEditorDialog::onThemeChanged);
            dlg->show();
        } else {
            QMessageBox::information(this, tr("Hex Editor"), tr("Save the file first to view in hex mode."));
        }
    });

    // --- On-Screen Keyboard ---
    m_vkbAct = feat->addAction(tr("On-Screen Keyboard"));
    m_vkbAct->setObjectName(QStringLiteral("actionOnScreenKeyboard"));
    m_vkbAct->setCheckable(true);
    m_vkbAct->setShortcut(Shortcuts::onScreenKeyboard());
    m_vkbAct->setStatusTip(tr("A keyboard for every supported language that types into the editor: "
                              "click its keys, or type on yours through its layout."));
    connect(m_vkbAct, &QAction::triggered, this, [this](bool on) { setOnScreenKeyboardVisible(on); });

    feat->addSeparator();

    // --- How features work ---
    feat->addAction(tr("How AI Assistant Works..."), this, [this]() {
        QMessageBox::information(this, tr("AI Assistant — How It Works"),
            tr("AI ASSISTANT (Ollama Integration)\n\n"
            "Prerequisites:\n"
            "  1. Install Ollama:  curl -fsSL https://ollama.com/install.sh | sh\n"
            "  2. Pull a model:    ollama pull qwen2.5-coder:3b\n"
            "  3. Start server:    ollama serve\n\n"
            "Usage:\n"
            "  1. Select code in the editor\n"
            "  2. Open AI panel:  Ctrl+Shift+A\n"
            "  3. Click an action:\n"
            "       Explain     — explains what the code does\n"
            "       Find Bugs   — spots issues and suggests fixes\n"
            "       Refactor    — rewrites code cleaner\n"
            "       Write Tests — generates unit tests\n"
            "       Add Comments — annotates the code\n"
            "       Generate Docs — adds docstrings/JSDoc\n"
            "       Optimize    — performance improvements\n"
            "       Translate   — converts to another language\n"
            "  4. Or type any custom prompt\n"
            "  5. Click 'Insert at Cursor' or 'Replace Selection'\n\n"
            "Models: qwen2.5-coder:3b (default), llama3.2:3b, codellama:7b,\n"
            "        deepseek-coder:6.7b, mistral:7b, phi3:mini\n\n"
            "With Ollama, all processing is local. Nothing leaves your machine."));
    });

    feat->addAction(tr("How REST Client Works..."), this, [this]() {
        QMessageBox::information(this, tr("REST Client — How It Works"), tr(
            "REST CLIENT (.http files)\n\n"
            "Write HTTP requests in your editor:\n\n"
            "  GET https://api.github.com/users/octocat\n"
            "  Authorization: Bearer YOUR_TOKEN\n\n"
            "  ###\n\n"
            "  POST https://api.example.com/data\n"
            "  Content-Type: application/json\n\n"
            "  {\"name\": \"test\", \"value\": 42}\n\n"
            "Usage:\n"
            "  1. Save the file as .http or .rest\n"
            "  2. Put the caret in a request and press %1\n"
            "     (or click the green marker, or right-click > Send Request)\n"
            "  3. The REST Client tab shows status, body and headers\n\n"
            "Variables: @name = value lines, {{name}} anywhere, and\n"
            "environments from http-client.env.json next to the file.\n"
            "### separates multiple requests in one file")
            .arg(Shortcuts::nativeText(Shortcuts::sendHttpRequest())));
    });

    // ═══ ENCODING ═══
    // v0.1.42 — encoding menu now actually re-decodes file bytes when the
    // user picks a different codec, instead of just flipping a label.
    // For unmodified files: re-reads bytes from disk via QTextCodec.
    // For modified files: prompts before discarding edits, or just
    // updates the save-encoding label if the user cancels.
    QMenu *formatMenu = compact ? mb->addMenu(tr("F&ormat")) : nullptr;
    auto *enc = compact ? formatMenu->addMenu(tr("E&ncoding")) : mb->addMenu(tr("E&ncoding"));
    m_encodingMenu = enc;

    // Section 1 — "Reinterpret as ..." (re-decode from disk)
    auto *encReinterpretMenu = enc->addMenu(tr("Reinterpret bytes as"));
    const QStringList reinterpretEncs = {
        "UTF-8", "UTF-8 BOM",
        "UTF-16 LE", "UTF-16 LE BOM",
        "UTF-16 BE", "UTF-16 BE BOM",
        "UTF-32 LE BOM", "UTF-32 BE BOM",
        "ANSI (Windows-1252)", "ISO-8859-1"
    };
    for (const QString &encName : reinterpretEncs) {
        encReinterpretMenu->addAction(encName, this, [this, E, encName]() {
            auto *e = E(); if (!e) return;
            if (NpTypingFlush::modifiedAfterFlush(e)) {
                auto reply = QMessageBox::question(this, tr("Discard unsaved changes?"),
                    tr("Reinterpreting bytes as %1 will reload the file from disk and "
                            "discard your unsaved edits.\n\nContinue?").arg(encName),
                    QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
                if (reply != QMessageBox::Yes) return;
            }
            if (!e->reloadWithEncoding(encName, /*force=*/true)) {
                QMessageBox::warning(this, tr("Encoding error"),
                    tr("Could not reload the file as %1. The codec may not be available.")
                        .arg(encName));
                return;
            }
            m_statusBar->updateEncoding(encName);
        });
    }

    enc->addSeparator();

    // Section 2 — "Convert to ..." (keep current text, change save format)
    auto *encConvertMenu = enc->addMenu(tr("Convert to"));
    const QStringList convertEncs = {
        "UTF-8", "UTF-8 BOM",
        "UTF-16 LE", "UTF-16 LE BOM",
        "UTF-16 BE", "UTF-16 BE BOM",
        "UTF-32 LE BOM", "UTF-32 BE BOM",
        "ANSI (Windows-1252)", "ISO-8859-1"
    };
    for (const QString &encName : convertEncs) {
        encConvertMenu->addAction(encName, this, [this, E, encName]() {
            auto *e = E(); if (!e) return;
            QString problem;
            if (!e->convertEncoding(encName, nullptr, &problem)) {
                QMessageBox::warning(this, tr("Cannot convert"), problem);
                return;
            }
            m_statusBar->updateEncoding(encName);
        });
    }

    enc->addSeparator();
    enc->addAction(tr("Convert to UTF-8 (legacy shortcut)"), this, [this, E]() {
        auto *e = E(); if (!e) return;
        e->convertEncoding("UTF-8");
        m_statusBar->updateEncoding("UTF-8");
    });

    // ═══ LANGUAGE — narrow two-tier layout, 82 lexers / 238 file extensions ═══
    // v0.1.55 — keeps the original simple structure (Normal Text + Common
    // + SQL Dialects + More Languages submenu) the user is used to. The
    // 31 newly-added languages are folded into "More Languages" in one
    // alphabetical sweep so the top-level Language menu doesn't bloat.
    auto *lang = compact ? formatMenu->addMenu(tr("&Language")) : mb->addMenu(tr("&Language"));
    m_languageMenu = lang;
    lang->addAction("Normal Text", this, [this, E]() {
        if (auto *e = E()) { e->setLanguage("Plain Text"); m_statusBar->updateLanguage("Plain Text"); }
    });
    lang->addSeparator();

    // Common languages — flat, alphabetical for predictable scanning.
    // SSOT: commonLanguageTokens() (also feeds MCP list_languages).
    for (const QString &l : commonLanguageTokens()) {
        lang->addAction(l, this, [this, E, l]() {
            if (auto *e = E()) { e->setLanguage(l); m_statusBar->updateLanguage(l); }
        });
    }
    lang->addSeparator();

    // SQL dialect submenu — display-only labels (lexer is QsciLexerSQL).
    auto *sqlMenu = lang->addMenu(tr("SQL Dialects"));
    sqlMenu->addAction("SQL (ANSI / Generic)", this, [this, E]() {
        if (auto *e = E()) { e->setLanguage("SQL"); m_statusBar->updateLanguage("SQL"); }
    });
    sqlMenu->addAction("T-SQL (SQL Server)", this, [this, E]() {
        if (auto *e = E()) { e->setLanguage("SQL"); m_statusBar->updateLanguage("T-SQL (SQL Server)"); }
    });
    sqlMenu->addAction("PL/SQL (Oracle)", this, [this, E]() {
        if (auto *e = E()) { e->setLanguage("SQL"); m_statusBar->updateLanguage("PL/SQL (Oracle)"); }
    });
    sqlMenu->addAction("MySQL", this, [this, E]() {
        if (auto *e = E()) { e->setLanguage("SQL"); m_statusBar->updateLanguage("MySQL"); }
    });
    sqlMenu->addAction("PostgreSQL", this, [this, E]() {
        if (auto *e = E()) { e->setLanguage("SQL"); m_statusBar->updateLanguage("PostgreSQL"); }
    });
    sqlMenu->addAction("SQLite", this, [this, E]() {
        if (auto *e = E()) { e->setLanguage("SQL"); m_statusBar->updateLanguage("SQLite"); }
    });
    lang->addSeparator();

    // More Languages — the long tail. Single alphabetical submenu listing
    // everything else. Adding a new language is one line: append to
    // moreLanguageTokens() (pre-sorted; also feeds MCP list_languages).
    auto *moreLang = lang->addMenu(tr("More Languages"));
    const QStringList &more = moreLanguageTokens();
    for (const QString &l : more) {
        moreLang->addAction(l, this, [this, E, l]() {
            if (auto *e = E()) { e->setLanguage(l); m_statusBar->updateLanguage(l); }
        });
    }

    // ═══ SETTINGS ═══
    auto *settings = mb->addMenu(tr("Settin&gs"));
    auto *prefsAct = settings->addAction(tr("&Preferences..."), this, [this]() {
        PreferencesDialog dlg(this);
        // v0.1.42 — when the user clicks OK / Apply, propagate Config
        // to every editor + chrome (toolbar, tab bar, etc.). Pre-v0.1.42
        // the dialog wrote nothing to Config and nothing reapplied even
        // if it had — full theatre.
        QObject::connect(&dlg, &PreferencesDialog::uiLanguageChosen,
                         this, &MainWindow::applyUiLanguage);
        QObject::connect(&dlg, &PreferencesDialog::settingsApplied,
                         this, &MainWindow::applyConfigEverywhere);
        dlg.exec();
    });
    prefsAct->setMenuRole(QAction::PreferencesRole);
    // v0.1.75 — runtime font-pack installer. Lite binary stays lite;
    // ~27 premium fonts (JetBrains Mono / Fira Code / Cascadia / IBM
    // Plex / Geist / Inter / Source Serif …) are fetched on demand to
    // ~/.local/share/notepatra/fonts and picked up by Qt immediately.
    auto *manageFontsAct = settings->addAction(tr("Manage &Fonts..."));
    manageFontsAct->setStatusTip(tr("Download premium open-source fonts (JetBrains Mono, Fira Code, Cascadia Code, IBM Plex, Inter, Source Serif, …) to use as the editor or UI font."));
    connect(manageFontsAct, &QAction::triggered, this, [this]() {
        FontPackDialog dlg(this);
        dlg.exec();
        // After the dialog closes, refresh the editor font in case the
        // user installed the family their config points at.
        applyConfigEverywhere();
    });
    settings->addSeparator();

    // Theme selector. "System" picks up macOS AppleInterfaceStyle /
    // Windows AppsUseLightTheme / GNOME color-scheme and renders Light
    // or Dark accordingly. It's the default for fresh installs.
    auto *themeMenu = settings->addMenu(tr("&Theme"));
    // Exclusive action group so exactly ONE theme shows a checkmark at
    // any time — the user can see at a glance which theme is active,
    // matching standard Qt / GNOME / macOS menu conventions.
    auto *themeGroup = new QActionGroup(this);
    themeGroup->setExclusive(true);

    auto addTheme = [&](const QString &label, const QString &configKey,
                        const std::function<void()> &apply) {
        auto *act = themeMenu->addAction(label);
        act->setObjectName(QStringLiteral("theme") + configKey); // MCP set_theme
        act->setCheckable(true);
        themeGroup->addAction(act);
        if (Config::instance().theme.compare(configKey, Qt::CaseInsensitive) == 0)
            act->setChecked(true);
        connect(act, &QAction::triggered, this, [configKey, apply]() {
            Config::instance().theme = configKey;
            Config::instance().save();
            apply();
        });
    };

    addTheme(tr("System (follow OS)"), "System", [this]() {
        refreshSystemTheme();
        applyThemeToAll(resolveTheme("System"));
    });
    themeMenu->addSeparator();
    addTheme(tr("Light", "theme"), "Light",   [this]() { applyThemeToAll(lightTheme()); });
    addTheme(tr("Dark", "theme"), "Dark",    [this]() { applyThemeToAll(darkTheme()); });
    addTheme("Monokai", "Monokai", [this]() { applyThemeToAll(monokaiTheme()); });
    settings->addSeparator();
    // v0.1.42 — persists via Config + propagates to every open editor.
    // Pre-v0.1.42, these only affected the active tab and reset on next
    // launch because Config::useTabs / Config::tabWidth weren't being
    // written.
    auto *tabMenu = settings->addMenu(tr("Tab Settings"));
    tabMenu->addAction(tr("Use Spaces"), this, [this]() {
        Config::instance().useTabs = false;
        Config::instance().save();
        applyConfigEverywhere();
    });
    tabMenu->addAction(tr("Use Tabs"), this, [this]() {
        Config::instance().useTabs = true;
        Config::instance().save();
        applyConfigEverywhere();
    });
    tabMenu->addSeparator();
    for (int s : {2, 4, 8})
        tabMenu->addAction(tr("Tab Width: %1").arg(s), this, [this, s]() {
            Config::instance().tabWidth = s;
            Config::instance().save();
            applyConfigEverywhere();
        });

    // ═══ TOOLS ═══
    // "Utilities" menu — Hash, Measurement, etc. Renamed from "Tools" to
    // "Utilities" so the primary AI/Terminal/Markdown tools live under
    // "Tools" above and this menu clearly hosts the smaller specialised
    // helpers. Users looking for "Tools" no longer have to guess which of
    // two nearly-identically-named menus to open.
    auto *tools = toolsSubmenu(tr("Util&ities"));
    auto *measureMenu = tools->addMenu(tr("Measurement"));
    auto *rulersAct = measureMenu->addAction(tr("Document Rulers"), this, [this](bool checked) {
        Config::instance().showDocumentRulers = checked;
        Config::instance().save();
        for (int i = 0; i < m_tabs->count(); ++i) {
            if (auto *ed = m_tabs->editorAt(i)) ed->setDocumentRulersVisible(checked);
        }
    });
    rulersAct->setCheckable(true);
    rulersAct->setChecked(Config::instance().showDocumentRulers);

    auto *crosshairAct = measureMenu->addAction(tr("Crosshair Pixel Measure"), this, [this](bool checked) {
        Config::instance().showCrosshair = checked;
        Config::instance().save();
        for (int i = 0; i < m_tabs->count(); ++i) {
            if (auto *ed = m_tabs->editorAt(i)) ed->setCrosshairVisible(checked);
        }
    });
    crosshairAct->setCheckable(true);
    crosshairAct->setChecked(Config::instance().showCrosshair);

    tools->addSeparator();
    auto *hashMenu = tools->addMenu(tr("Hash"));
    struct HashEntry { const char *name; int algo; };
    for (const auto &h : {HashEntry{"MD5", 0}, HashEntry{"SHA-1", 1}, HashEntry{"SHA-256", 2}, HashEntry{"SHA-512", 3}}) {
        hashMenu->addAction(h.name, this, [this, E, algo = h.algo]() {
            if (auto *e = E()) {
                QByteArray d = e->hasSelectedText() ? e->selectedText().toUtf8() : e->text().toUtf8();
                QString h = RustCore::computeHash(d, algo);
                QMessageBox::information(this, tr("Hash"), h);
                QApplication::clipboard()->setText(h);
            }
        });
    }
    tools->addSeparator();
    tools->addAction(tr("Base64 Encode"), this, [E]() {
        if (auto *e = E(); e && e->hasSelectedText()) e->replaceSelectedText(RustCore::base64Encode(e->selectedText().toUtf8()));
    });
    tools->addAction(tr("Base64 Decode"), this, [E]() {
        if (auto *e = E(); e && e->hasSelectedText()) e->replaceSelectedText(RustCore::base64Decode(e->selectedText().toUtf8()));
    });
    tools->addSeparator();
    tools->addAction(tr("URL Encode"), this, [E]() {
        if (auto *e = E(); e && e->hasSelectedText()) e->replaceSelectedText(RustCore::urlEncode(e->selectedText()));
    });
    tools->addAction(tr("URL Decode"), this, [E]() {
        if (auto *e = E(); e && e->hasSelectedText()) e->replaceSelectedText(RustCore::urlDecode(e->selectedText()));
    });
    tools->addSeparator();

    // SQL Formatter
    tools->addAction(tr("Format SQL"), this, [E]() {
        if (auto *e = E()) {
            QString input = e->hasSelectedText() ? e->selectedText() : e->text();
            QString formatted = RustCore::formatSql(input, 4, true);
            if (e->hasSelectedText()) e->replaceSelectedText(formatted);
            else { e->selectAll(); e->replaceSelectedText(formatted); }
        }
    });
    tools->addAction(tr("Format SQL (lowercase)"), this, [E]() {
        if (auto *e = E()) {
            QString input = e->hasSelectedText() ? e->selectedText() : e->text();
            QString formatted = RustCore::formatSql(input, 4, false);
            if (e->hasSelectedText()) e->replaceSelectedText(formatted);
            else { e->selectAll(); e->replaceSelectedText(formatted); }
        }
    });
    tools->addSeparator();

    // Compare
    tools->addAction(tr("Compare with File..."), this, [this, E]() {
        auto *e = E(); if (!e) return;
        QString path = QFileDialog::getOpenFileName(this, tr("Select file to compare"), QDir::homePath());
        if (path.isEmpty()) return;
        QFile file(path);
        if (!file.open(QIODevice::ReadOnly)) return;
        QString rightText = NpText::decodeTextFile(file.readAll());
        QString leftName = e->filePath().isEmpty() ? tr("Current", "compare pane: the current tab") : QFileInfo(e->filePath()).fileName();
        auto *dlg = new CompareDialog(e->text(), leftName, rightText, QFileInfo(path).fileName(), this);
        dlg->setAttribute(Qt::WA_DeleteOnClose);
        dlg->show();
    });
    tools->addAction(tr("Compare Two Open Tabs..."), this, [this]() {
        if (m_tabs->count() < 2) {
            QMessageBox::information(this, tr("Compare"), tr("Need at least 2 open tabs to compare."));
            return;
        }
        // Compare current tab with next tab
        int cur = m_tabs->currentIndex();
        int other = (cur + 1) % m_tabs->count();
        auto *left = m_tabs->editorAt(cur);
        auto *right = m_tabs->editorAt(other);
        if (!left || !right) return;
        QString leftName = left->filePath().isEmpty() ? m_tabs->tabText(cur) : QFileInfo(left->filePath()).fileName();
        QString rightName = right->filePath().isEmpty() ? m_tabs->tabText(other) : QFileInfo(right->filePath()).fileName();
        auto *dlg = new CompareDialog(left->text(), leftName, right->text(), rightName, this);
        dlg->setAttribute(Qt::WA_DeleteOnClose);
        dlg->show();
    });

    // ═══ PLUGINS ═══
    // The Plugins menu holds formatters (JSON / HTML / SQL / Bracket), the
    // Compare widget, the Git panel, the REST client — everything that is
    // shipped inbuilt AND ANY user plugins loaded from
    // ~/.config/notepatra/plugins. Naming clarified via "(inbuilt)" suffix
    // on the built-in entries so users can tell them apart from third-party
    // ones. Terminal and AI Assistant live in the "Tools" menu above.
    // ═══ BUILT-IN TOOLS — appended to the Tools menu ═══
    // The "Plu&gins (inbuilt)" items (SQL Formatter, Compare, Git, JSON,
    // HTML, Bracket Tools, REST Client) used to live under a separate
    // "Plugins" top-level menu, which confused users ("are these plugins
    // I need to install? Or built-in?"). They're now appended directly
    // to the Tools menu so the mental model is:
    //    Tools   = everything that ships with Notepatra
    //    Plugins = third-party extensions YOU add
    // See the user-plugin block at the end of this function for the
    // dedicated Plugins menu that hosts user-installable .so/.dll/.dylib
    // extensions and the "How to write a plugin" documentation entry.
    feat->addSeparator();
    sectionHeader(QT_TR_NOOP("Formatters"));
    // v0.1.96 — platform-conventional config dir.
    QString pluginDir = Config::appConfigDir() + QStringLiteral("/plugins");
    m_pluginManager.loadPlugins(pluginDir);
    QMenu *pluginsMenu = feat;  // "inbuilt plugin" actions append to Tools

    // SQL Formatter (inbuilt) — opens in a new tab
    pluginsMenu->addAction(tr("SQL Formatter (inbuilt)"), this, [this, E]() {
        auto *panel = new SqlFmtPanel;
        // Theme propagation — SQL Formatter chrome + lexer colours track the
        // current theme on runtime flip.
        connect(this, &MainWindow::themeChanged, panel, &SqlFmtPanel::onThemeChanged);
        if (E()) panel->setInput(E()->hasSelectedText() ? E()->selectedText() : E()->text());
        exitAiFullscreenIfActive();
        panel->setProperty(kToolKeyProp, QStringLiteral("SQL Formatter"));
        int idx = m_tabs->addTab(panel, tr("SQL Formatter"));
        m_tabs->setCurrentIndex(idx);
    });

    pluginsMenu->actions().constLast()->setProperty(kFeatureActionProp, QStringLiteral("SQLFormatter"));

    // Compare (inbuilt) — built-in side-by-side compare (credits in
    // compare.h/.cpp).
    auto *compareAct = pluginsMenu->addAction(tr("Compare (inbuilt)"), this, [this]() {
        openComparePicker("Compare");
    });
    compareAct->setProperty(kFeatureActionProp, QStringLiteral("Compare"));
    compareAct->setToolTip(tr("Compare two files or tabs side by side, with every difference "
                              "marked."));

    // Git Integration (inbuilt) — opens Git panel in a new tab
    QAction *gitAct = pluginsMenu->addAction(tr("Git Integration (inbuilt)"), this, [this, E]() {
        auto *panel = new GitPanel;
        // Theme propagation — SCM chrome + changes tree rows restyle on flip.
        connect(this, &MainWindow::themeChanged, panel, &GitPanel::onThemeChanged);
        connect(panel, &GitPanel::fileClicked, this, &MainWindow::openFile);
        connect(panel, &GitPanel::repositoryOpened, this, [this](const QString &repoRoot) {
            if (repoRoot.isEmpty()) return;
            m_explorer->setRoot(repoRoot);
            // v0.1.70 — don't auto-show explorer; seed root only. User
            // shows it via View > Files Explorer if they want.
        });
        // New signals from the v2 GitPanel rewrite — `openFileInTab` opens a
        // plain-file tab, `openDiffInTab` opens a CompareWidget tab showing
        // HEAD-vs-working-copy (same pattern as the FormatterPanel diff path
        // a few dozen lines below).
        connect(panel, &GitPanel::openFileInTab, this, &MainWindow::openFile);
        // v0.1.62 — git-aware diff opener. The CompareWidget receives the
        // repo root + relative file path so it can render its per-hunk
        // Stage / Revert strip. Legacy openDiffInTab signal stays defined
        // for out-of-tree consumers but no longer fires from the panel.
        connect(panel, &GitPanel::openDiffInTabWithGit, this,
                [this](const QString &title, const QString &leftText,
                       const QString &rightText, const QString &repoRoot,
                       const QString &relPath) {
            auto *cmp = new CompareWidget;
            connect(this, &MainWindow::themeChanged, cmp, &CompareWidget::onThemeChanged);
            exitAiFullscreenIfActive();
            setWireTitle(cmp, QStringLiteral("Diff · %1").arg(QFileInfo(relPath).fileName()),
                         title);
            int idx = m_tabs->addTab(cmp, title);
            m_tabs->setCurrentIndex(idx);
            connect(cmp, &CompareWidget::closeRequested, this, [this, cmp]() {
                int i = m_tabs->indexOf(cmp);
                if (i >= 0) closeTab(i);
            });
            // setGitContext BEFORE compare(); compare() calls recompare()
            // which rebuilds the per-hunk strip. If we set context after,
            // the first paint would have an empty strip until the next
            // recompare cycle.
            cmp->setGitContext(repoRoot, relPath);
            cmp->compare(leftText, "HEAD", rightText, tr("Working copy"));
        });

        // v0.1.62 — conflict resolver. The user clicked the inline
        // "Resolve" button on a UU file row. Open the file in an editor
        // tab and dock a MergeHelperWidget at the bottom so the per-
        // region action buttons render alongside the buffer.
        connect(panel, &GitPanel::openMergeHelperRequested, this,
                [this](const QString &repoRoot, const QString &relPath) {
            const QString abs = QDir(repoRoot).filePath(relPath);
            openFile(abs);

            // Locate the editor we just opened. openFile() ends with the
            // new tab as current; the widget there is an Editor*.
            Editor *editor = nullptr;
            if (m_tabs && m_tabs->currentWidget()) {
                editor = qobject_cast<Editor *>(m_tabs->currentWidget());
            }
            if (!editor) return;

            // The merge helper is constructed as a top-level window so
            // it doesn't fight the tab layout (which is owned by m_tabs
            // and not easily augmented per-tab without invasive rewiring).
            auto *helper = new MergeHelperWidget;
            helper->setWindowFlags(Qt::Window);
            helper->setWindowTitle(tr("Resolve conflicts — %1")
                                       .arg(QFileInfo(relPath).fileName()));
            helper->resize(720, 240);
            // Auto-close on full resolution so the workflow ends cleanly.
            // Connected BEFORE attach() — attach() rescans and can emit
            // allConflictsResolved immediately when zero conflicts remain.
            connect(helper, &MergeHelperWidget::allConflictsResolved,
                    helper, [helper]() {
                        helper->close();
                        helper->deleteLater();
                    });
            helper->attach(editor, abs);
            helper->show();
        });
        if (auto *e = E(); e && !e->filePath().isEmpty()) {
            panel->refresh(e->filePath());
            e->updateGitGutter();
        }
        exitAiFullscreenIfActive();
        int idx = m_tabs->addTab(panel, "Git");
        m_tabs->setCurrentIndex(idx);
    });
    gitAct->setObjectName(QStringLiteral("actGitIntegration"));

    // JSON Tools (inbuilt) — opens as tab
    pluginsMenu->addAction(tr("JSON Tools (inbuilt)"), this, [this, E]() {
        auto *p = new FormatterPanel(tr("JSON Tools"), "JSON");
        connect(this, &MainWindow::themeChanged, p, &FormatterPanel::onThemeChanged);
        // Format / Minify / Fix + Format (formatter_tools.cpp). The output is
        // only JSON; what a fix changed (or why it declined) is in the banner
        // and its tooltip.
        FormatterTools::addJsonButtons(p);

        // Ollama status + model selector + AI Fix button
        auto *ollamaBar = new OllamaStatus(p);
        auto *panelLayout = p->layout();
        if (panelLayout) panelLayout->addWidget(ollamaBar);

        // "Show thinking" toggle — default OFF because thinking models break
        // the format pipeline. User can enable it if they want to see the
        // model's reasoning (the AI Assistant chat panel is a better place).
        auto *thinkingCheck = new QCheckBox(tr("Show thinking (slower, may break format)"));
        thinkingCheck->setChecked(false);
        thinkingCheck->setStyleSheet("padding: 4px 8px; font-size: 11px;");
        if (panelLayout) panelLayout->addWidget(thinkingCheck);

        auto *aiBtn = new QPushButton(tr("AI Fix (Ollama)"));
        aiBtn->setFixedHeight(26);
        auto *btnLayout = p->findChild<QHBoxLayout *>();
        if (btnLayout) btnLayout->insertWidget(btnLayout->count() - 3, aiBtn);

        // The Show Diff button is built into FormatterPanel itself —
        // works for ANY action (Format / Minify / Fix+Format / AI Fix).
        // Just pass the raw before/after to CompareWidget. The Myers diff
        // (RustCore::computeDiff) aligns line by line and the visual
        // markers show only the lines that actually differ. No
        // pre-formatting — that was over-engineering and made things
        // worse by changing content the user didn't want changed.
        connect(p, &FormatterPanel::showDiffRequested, this,
                [this](const QString &before, const QString &after, const QString &title,
                       const QString &wireTitle) {
            auto *cmp = new CompareWidget;
            // Theme propagation — diff markers re-render on theme flip.
            connect(this, &MainWindow::themeChanged, cmp, &CompareWidget::onThemeChanged);
            cmp->compare(before, tr("Before"), after, tr("After"));
            exitAiFullscreenIfActive();
            setWireTitle(cmp, wireTitle, title);
            int idx = m_tabs->addTab(cmp, title);
            m_tabs->setCurrentIndex(idx);
            connect(cmp, &CompareWidget::closeRequested, this, [this, cmp]() {
                int i = m_tabs->indexOf(cmp);
                if (i >= 0) closeTab(i);
            });
        });

        // Captured snapshot of the AI Fix input — used for status messages
        // and to call recordFix() so the built-in Show Diff button works
        // for AI Fix too.
        struct AiFixState {
            QString originalInput;
            QString fixedOutput;
            bool hasResult = false;
        };
        auto *fixState = new AiFixState;

        auto *ollama = new OllamaClient(p);

        connect(aiBtn, &QPushButton::clicked, p, [p, ollama, ollamaBar, thinkingCheck, fixState]() {
            QString input = p->inputText();
            if (input.isEmpty()) {
                p->setStatus(tr("Empty input — paste JSON into the panel below first"), true);
                return;
            }
            // Capture the input BEFORE generate() — this is what the diff
            // will compare against.
            fixState->originalInput = input;
            fixState->hasResult = false;

            // v0.1.48 — use OllamaStatus widget's cached probe (background
            // poll, non-blocking) instead of OllamaClient::isAvailable()
            // which spins a 3-second QEventLoop and froze the UI.
            if (!ollamaBar->isAvailable()) {
                p->setStatus(tr("Ollama not running — start it: ollama serve"), true);
                p->setOutput(tr("Ollama is not running.\n\n"
                             "Setup:\n"
                             "  1. Install:  curl -fsSL https://ollama.com/install.sh | sh\n"
                             "  2. Pull:     ollama pull qwen2.5:7b\n"
                             "  3. Start:    ollama serve\n"
                             "  4. Click AI Fix again"));
                return;
            }

            QString model = ollamaBar->selectedModel();
            if (model.isEmpty() || model.startsWith("(")) {
                // Force a refresh — maybe the dropdown was populated before
                // Ollama came up. Re-query and use the first model.
                ollamaBar->checkStatus();
                model = ollamaBar->selectedModel();
                if (model.isEmpty() || model.startsWith("(")) {
                    p->setStatus(tr("No models installed — run: ollama pull qwen2.5:7b"), true);
                    return;
                }
            }

            bool wantThinking = thinkingCheck->isChecked();
            ollama->setModel(model);
            p->setStatus((wantThinking ? tr("Asking %1 to fix the JSON (with reasoning)...")
                                       : tr("Asking %1 to fix the JSON..."))
                             .arg(model), false);
            p->setOutput(tr("Asking %1...\n").arg(model));

            // ─── Strict minimal-change prompt ─────────────────────────
            // CRITICAL: tell the model to ONLY patch broken parts and
            // PRESERVE original line order, key order, formatting. Without
            // this, models reorder keys alphabetically and reformat the
            // whole document, which makes Show Diff useless because every
            // line looks different even if only one comma was missing.
            const QString rules =
                "RULES (follow ALL of these):\n"
                "1. PRESERVE the original line structure and key order EXACTLY. "
                "Do NOT reformat. Do NOT reorder keys. Do NOT change indentation "
                "unless the original had no indentation.\n"
                "2. Make MINIMAL changes — only patch the broken parts. If a key "
                "is in line 5 of the input, it must be in line 5 of the output.\n"
                "3. PRESERVE ALL DATA. Never delete keys, values, array elements, "
                "or nested structures.\n"
                "4. Fix ONLY broken syntax:\n"
                "   - Add missing braces { } and brackets [ ]\n"
                "   - Add missing commas between fields and array elements\n"
                "   - Remove trailing commas (JSON spec forbids them)\n"
                "   - Wrap unquoted object keys in double quotes\n"
                "   - Convert single-quoted strings to double-quoted\n"
                "   - Convert Python True/False/None to true/false/null\n"
                "   - Strip // and /* */ comments\n"
                "5. Output ONLY the corrected JSON. No prose, no markdown ``` "
                "fences, no comments, no <think> blocks, no preamble.\n"
                "6. If the input is already valid JSON, output it UNCHANGED.\n";

            QString systemPrompt =
                "You are a minimal-change JSON patcher. Your job is to take broken JSON "
                "and return the SAME JSON with ONLY the broken parts fixed. Preserve "
                "everything else exactly — line order, key order, indentation, whitespace.\n\n"
                + rules;

            // For Gemma and other models that ignore system prompts, repeat
            // the rules at the start of the user message.
            QString modelLower = model.toLower();
            bool isGemmaLike = modelLower.contains("gemma") ||
                               modelLower.contains("phi") ||
                               modelLower.contains("tiny");

            QString userPrompt;
            if (isGemmaLike) {
                userPrompt = rules + "\n"
                    "Fix this broken JSON now with MINIMAL changes. Return ONLY the corrected JSON.\n\n"
                    "BROKEN JSON:\n" + input;
            } else {
                userPrompt =
                    "Fix ONLY the broken parts of this JSON. Make MINIMAL changes. "
                    "PRESERVE the original line order, key order, and formatting. "
                    "Do NOT reorder keys. Do NOT reformat. Return ONLY the corrected JSON.\n\n"
                    "BROKEN JSON:\n" + input;
            }

            ollama->generate(userPrompt, systemPrompt, wantThinking);
        });

        auto *firstToken = new bool(true);
        connect(ollama, &OllamaClient::tokenReceived, p, [p, aiBtn, firstToken](const QString &token) {
            if (*firstToken) { p->setOutput(""); *firstToken = false; }
            p->appendOutput(token);
            aiBtn->setText(tr("AI Fixing..."));
        });
        connect(ollama, &OllamaClient::finished, p, [p, aiBtn, firstToken, fixState](const QString &response) {
            aiBtn->setText(tr("AI Fix (Ollama)"));
            *firstToken = true;

            QString cleaned = response.trimmed();

            // 1. Strip <think>...</think> blocks (defensive — even with
            //    think=false, some models still emit them).
            QRegularExpression thinkRe("<think>.*?</think>",
                                       QRegularExpression::DotMatchesEverythingOption);
            cleaned.remove(thinkRe);
            cleaned = cleaned.trimmed();

            // 2. Strip markdown ``` code blocks
            if (cleaned.startsWith("```")) {
                int f = cleaned.indexOf('\n');
                int l = cleaned.lastIndexOf("```");
                if (f > 0 && l > f) cleaned = cleaned.mid(f + 1, l - f - 1).trimmed();
            }

            // 3. Some models prefix with "Here is the fixed JSON:" or similar.
            //    Find the first { or [ and trim everything before it.
            int firstBrace = cleaned.indexOf('{');
            int firstBracket = cleaned.indexOf('[');
            int firstStruct = -1;
            if (firstBrace >= 0 && firstBracket >= 0)
                firstStruct = qMin(firstBrace, firstBracket);
            else if (firstBrace >= 0)
                firstStruct = firstBrace;
            else if (firstBracket >= 0)
                firstStruct = firstBracket;
            if (firstStruct > 0) cleaned = cleaned.mid(firstStruct);

            // 4. The reply must be valid JSON to count as a fix. formatJson is
            //    strict (invalid input comes back unchanged), so validate
            //    first: an invalid reply is shown as is, with the parser's
            //    position, and is NOT recorded as a fix.
            if (cleaned.isEmpty()) {
                p->setOutput(tr("(model returned empty response after stripping)\n\nRaw response:\n%1").arg(response));
                p->setStatus(tr("Failed: AI Fix returned an empty reply — try a different model or enable Show thinking"), true);
                return;
            }
            const FormatterTools::AiJsonReply reply = FormatterTools::checkAiJsonReply(cleaned);
            if (!reply.ok) {
                p->setOutput(reply.text);
                p->setStatus(tr("Failed: AI Fix — the model's reply is not valid JSON: %1 "
                                     "(the reply is shown below)").arg(reply.error),
                             true);
                p->logAction(tr("AI Fix (Ollama)"), fixState->originalInput.length(),
                             reply.text.length(),
                             tr("reply is not valid JSON: %1").arg(reply.error));
                return;
            }
            const QString result = reply.text;
            p->setOutput(result);
            // Smart description of WHAT actually changed (commas, braces,
            // brackets, quotes etc.) — same helper Format / Minify use.
            QString desc = FormatterPanel::describeChanges(fixState->originalInput, result);
            int origChars = fixState->originalInput.length();
            int newChars = result.length();
            int newLines = result.count('\n') + 1;
            p->setStatus(tr("Done: AI Fix — %1 chars, %2 lines (%3). Click Show Diff to see changes.")
                         .arg(newChars).arg(newLines).arg(desc), false);
            // Log to session history with the change description
            p->logAction(tr("AI Fix (Ollama)"), origChars, newChars, desc);

            // Stash result + enable the FormatterPanel's built-in Show
            // Diff button via recordFix(). The panel emits
            // showDiffRequested() which we connected above to open a
            // CompareWidget tab — same code path as Format/Minify/Fix.
            fixState->fixedOutput = result;
            fixState->hasResult = true;
            p->recordFix(fixState->originalInput, result, tr("AI Fix (Ollama)"),
                         QStringLiteral("AI Fix (Ollama)"));
        });
        connect(ollama, &OllamaClient::error, p, [p, aiBtn, firstToken](const QString &msg) {
            aiBtn->setText(tr("AI Fix (Ollama)"));
            *firstToken = true;
            p->setStatus(tr("Failed: AI Fix — %1").arg(msg), true);
            p->setOutput(tr("Error: %1\n\nIs Ollama running? Try: ollama serve").arg(msg));
        });

        if (E()) p->setInput(E()->hasSelectedText() ? E()->selectedText() : E()->text());
        exitAiFullscreenIfActive();
        p->setProperty(kToolKeyProp, QStringLiteral("JSON Tools"));
        int idx = m_tabs->addTab(p, tr("JSON Tools"));
        m_tabs->setCurrentIndex(idx);
    });

    pluginsMenu->actions().constLast()->setProperty(kFeatureActionProp, QStringLiteral("JSONTools"));

    // HTML Tools (inbuilt) — format, minify, fix, AI fix
    pluginsMenu->addAction(tr("HTML Tools (inbuilt)"), this, [this, E]() {
        auto *p = new FormatterPanel(tr("HTML Tools"), "HTML");
        connect(this, &MainWindow::themeChanged, p, &FormatterPanel::onThemeChanged);
        // Format (2/4 spaces), Minify and Check + Format all go through the
        // DOM-preserving Rust formatter (formatter_tools.cpp): they change
        // only whitespace a browser does not render, and a document they
        // cannot follow is left unchanged with what and where in the banner.
        // (The old regex Minify / "Fix + Format" changed rendered text,
        // prepended a report comment and appended guessed end tags.)
        FormatterTools::addHtmlButtons(p);

        // Ollama status + AI Fix
        auto *ollamaBar = new OllamaStatus(p);
        auto *panelLayout = p->layout();
        if (panelLayout) panelLayout->addWidget(ollamaBar);

        // v0.1.48 — Show thinking toggle (was missing on HTML Tools).
        auto *thinkingCheckHtml = new QCheckBox(tr("Show thinking (slower, may break format)"));
        thinkingCheckHtml->setChecked(false);
        thinkingCheckHtml->setStyleSheet("padding: 4px 8px; font-size: 11px;");
        if (panelLayout) panelLayout->addWidget(thinkingCheckHtml);

        auto *aiBtn = new QPushButton(tr("AI Fix (Ollama)"));
        aiBtn->setFixedHeight(26);
        auto *btnLayout = p->findChild<QHBoxLayout *>();
        if (btnLayout) btnLayout->insertWidget(btnLayout->count() - 3, aiBtn);

        // v0.1.48 — wire Show Diff (was missing for HTML Tools)
        connect(p, &FormatterPanel::showDiffRequested, this,
                [this](const QString &before, const QString &after, const QString &title,
                       const QString &wireTitle) {
            auto *cmp = new CompareWidget;
            connect(this, &MainWindow::themeChanged, cmp, &CompareWidget::onThemeChanged);
            cmp->compare(before, tr("Before"), after, tr("After"));
            exitAiFullscreenIfActive();
            setWireTitle(cmp, wireTitle, title);
            int idx = m_tabs->addTab(cmp, title);
            m_tabs->setCurrentIndex(idx);
            connect(cmp, &CompareWidget::closeRequested, this, [this, cmp]() {
                int i = m_tabs->indexOf(cmp);
                if (i >= 0) closeTab(i);
            });
        });

        struct HtmlFixState { QString originalInput; bool hasResult = false; };
        auto *fixState = new HtmlFixState;

        auto *ollama = new OllamaClient(p);

        connect(aiBtn, &QPushButton::clicked, p, [p, ollama, ollamaBar, thinkingCheckHtml, fixState]() {
            QString input = p->inputText();
            if (input.isEmpty()) {
                p->setStatus(tr("Empty input — paste HTML into the panel below first"), true);
                return;
            }
            fixState->originalInput = input;
            fixState->hasResult = false;

            if (!ollamaBar->isAvailable()) {  // v0.1.48 — cached, non-blocking
                p->setStatus(tr("Ollama not running — start it: ollama serve"), true);
                p->setOutput(tr("Ollama is not running.\n\n"
                             "Setup:\n"
                             "  1. Install:  curl -fsSL https://ollama.com/install.sh | sh\n"
                             "  2. Pull:     ollama pull qwen2.5:7b\n"
                             "  3. Start:    ollama serve\n"
                             "  4. Click AI Fix again"));
                return;
            }

            QString model = ollamaBar->selectedModel();
            if (model.isEmpty() || model.startsWith("(")) {
                ollamaBar->checkStatus();
                model = ollamaBar->selectedModel();
                if (model.isEmpty() || model.startsWith("(")) {
                    p->setStatus(tr("No models installed — run: ollama pull qwen2.5:7b"), true);
                    return;
                }
            }

            bool wantThinking = thinkingCheckHtml->isChecked();
            ollama->setModel(model);
            p->setStatus((wantThinking ? tr("Asking %1 to fix the HTML (with reasoning)...")
                                       : tr("Asking %1 to fix the HTML..."))
                             .arg(model), false);
            p->setOutput(tr("Asking %1...\n").arg(model));

            // ─── Strict minimal-change prompt ─────────────────────────
            // Same framework JSON Tools uses — numbered rules, "preserve
            // everything", "do NOT add new content". v0.1.48 brought HTML
            // up to JSON parity after user reported the AI was occasionally
            // adding tags / restructuring documents.
            const QString rules =
                "RULES (follow ALL of these):\n"
                "1. PRESERVE the original element order, attribute order, content text, "
                "indentation, and whitespace EXACTLY where the input was already correct.\n"
                "2. Make MINIMAL changes — only patch the broken parts.\n"
                "3. PRESERVE ALL CONTENT. Never delete elements, attributes, text nodes, "
                "or comments. Never add new tags, attributes, or content the user didn't write.\n"
                "4. Fix ONLY broken syntax:\n"
                "   - Close unclosed tags\n"
                "   - Self-close void elements (br hr img input meta link area base col embed source track wbr) as ' />'\n"
                "   - Quote unquoted attribute values\n"
                "   - Lowercase tag names if the document is otherwise lowercase\n"
                "   - Remove stray < or > that aren't part of a valid tag\n"
                "5. Output ONLY the corrected HTML. No prose, no markdown ``` "
                "fences, no comments, no <think> blocks, no preamble.\n"
                "6. If the input is already valid HTML, output it UNCHANGED.\n";

            QString systemPrompt =
                "You are a minimal-change HTML patcher. Your job is to take broken HTML "
                "and return the SAME HTML with ONLY the broken parts fixed. Preserve "
                "everything else exactly — element order, attribute order, content text, "
                "indentation, whitespace.\n\n" + rules;

            QString modelLower = model.toLower();
            bool isGemmaLike = modelLower.contains("gemma") ||
                               modelLower.contains("phi") ||
                               modelLower.contains("tiny");

            QString userPrompt;
            if (isGemmaLike) {
                userPrompt = rules + "\n"
                    "Fix this broken HTML now with MINIMAL changes. Return ONLY the corrected HTML.\n\n"
                    "BROKEN HTML:\n" + input;
            } else {
                userPrompt =
                    "Fix ONLY the broken parts of this HTML. Make MINIMAL changes. "
                    "PRESERVE the original element order, attribute order, and content. "
                    "Do NOT add new tags. Do NOT remove content. Return ONLY the corrected HTML.\n\n"
                    "BROKEN HTML:\n" + input;
            }

            ollama->generate(userPrompt, systemPrompt, wantThinking);
        });

        auto *firstToken = new bool(true);
        connect(ollama, &OllamaClient::tokenReceived, p, [p, aiBtn, firstToken](const QString &token) {
            if (*firstToken) { p->setOutput(""); *firstToken = false; }
            p->appendOutput(token);
            aiBtn->setText(tr("AI Fixing..."));
        });
        connect(ollama, &OllamaClient::finished, p, [p, aiBtn, firstToken, fixState](const QString &response) {
            aiBtn->setText(tr("AI Fix (Ollama)"));
            *firstToken = true;

            QString cleaned = response.trimmed();

            // 1. Strip <think>...</think> blocks
            QRegularExpression thinkRe("<think>.*?</think>",
                                       QRegularExpression::DotMatchesEverythingOption);
            cleaned.remove(thinkRe);
            cleaned = cleaned.trimmed();

            // 2. Strip markdown ``` code blocks
            if (cleaned.startsWith("```")) {
                int f = cleaned.indexOf('\n');
                int l = cleaned.lastIndexOf("```");
                if (f > 0 && l > f) cleaned = cleaned.mid(f + 1, l - f - 1).trimmed();
            }

            // 3. Strip "Here is the fixed HTML:" prose prefix — find first <
            //    that looks like a real tag start.
            int firstAngle = cleaned.indexOf('<');
            if (firstAngle > 0) cleaned = cleaned.mid(firstAngle);

            // 4. Re-indent the reply with the DOM-preserving formatter. When
            //    it declines (the reply is still mis-nested, has stray end
            //    tags, ...) the reply is shown as is and the banner says
            //    what and where: that is not a successful fix.
            if (cleaned.isEmpty()) {
                p->setOutput(tr("(model returned empty response after stripping)\n\nRaw response:\n%1").arg(response));
                p->setStatus(tr("Failed: AI Fix returned an empty reply — try a different model or enable Show thinking"), true);
                return;
            }
            const FormatterTools::AiJsonReply reply = FormatterTools::checkAiHtmlReply(cleaned);
            const QString result = reply.text;
            p->setOutput(result);
            QString desc = FormatterPanel::describeChanges(fixState->originalInput, result);
            int origChars = fixState->originalInput.length();
            int newChars  = result.length();
            int newLines  = result.count('\n') + 1;
            if (reply.ok) {
                p->setStatus(tr("Done: AI Fix — %1 chars, %2 lines (%3). Click Show Diff to see changes.")
                             .arg(newChars).arg(newLines).arg(desc), false);
                p->logAction(tr("AI Fix (Ollama)"), origChars, newChars, desc);
            } else {
                // Still a candidate the user may want to compare, so Show
                // Diff stays available, but it is not reported as fixed.
                p->setStatus(tr("Not formatted: AI Fix — the formatter could not follow "
                                     "the model's HTML: %1 (the reply is shown below as is)")
                                 .arg(reply.error),
                             true);
                p->logAction(tr("AI Fix (Ollama)"), origChars, newChars,
                             tr("reply not formatted: %1").arg(reply.error));
            }
            fixState->hasResult = true;
            p->recordFix(fixState->originalInput, result, tr("AI Fix (Ollama)"),
                         QStringLiteral("AI Fix (Ollama)"));
        });
        connect(ollama, &OllamaClient::error, p, [p, aiBtn, firstToken](const QString &msg) {
            aiBtn->setText(tr("AI Fix (Ollama)"));
            *firstToken = true;
            p->setStatus(tr("Failed: AI Fix — %1").arg(msg), true);
            p->setOutput(tr("Error: %1\n\nIs Ollama running? Try: ollama serve").arg(msg));
        });

        if (E()) p->setInput(E()->hasSelectedText() ? E()->selectedText() : E()->text());
        exitAiFullscreenIfActive();
        p->setProperty(kToolKeyProp, QStringLiteral("HTML Tools"));
        int idx = m_tabs->addTab(p, tr("HTML Tools"));
        m_tabs->setCurrentIndex(idx);
    });

    pluginsMenu->actions().constLast()->setProperty(kFeatureActionProp, QStringLiteral("HTMLTools"));

    // Bracket Tools (inbuilt) — check, fix, AI fix
    pluginsMenu->addAction(tr("Bracket Tools (inbuilt)"), this, [this, E]() {
        // The Rust checker/fixer works out how to read the text itself
        // (C-style, script, SQL/Lua, plain text); the panel language only
        // picks the highlighting, so take it from the tab instead of
        // painting every file as JavaScript (no lexer when the panel has
        // none for that language).
        auto *p = new FormatterPanel(tr("Bracket Tools"),
                                     E() ? E()->language() : QStringLiteral("Plain Text"));
        connect(this, &MainWindow::themeChanged, p, &FormatterPanel::onThemeChanged);
        // Check reports in the banner and leaves the text alone; Auto-Fix
        // says what it inserted/removed and where (formatter_tools.cpp).
        FormatterTools::addBracketButtons(p);

        // Ollama status + AI Fix
        auto *ollamaBar = new OllamaStatus(p);
        auto *panelLayout = p->layout();
        if (panelLayout) panelLayout->addWidget(ollamaBar);

        // v0.1.48 — Show thinking toggle (was missing on Bracket Tools).
        auto *thinkingCheckBr = new QCheckBox(tr("Show thinking (slower, may break format)"));
        thinkingCheckBr->setChecked(false);
        thinkingCheckBr->setStyleSheet("padding: 4px 8px; font-size: 11px;");
        if (panelLayout) panelLayout->addWidget(thinkingCheckBr);

        auto *aiBtn = new QPushButton(tr("AI Fix (Ollama)"));
        aiBtn->setFixedHeight(26);
        auto *btnLayout = p->findChild<QHBoxLayout *>();
        if (btnLayout) btnLayout->insertWidget(btnLayout->count() - 3, aiBtn);

        // v0.1.48 — wire Show Diff (was missing for Bracket Tools)
        connect(p, &FormatterPanel::showDiffRequested, this,
                [this](const QString &before, const QString &after, const QString &title,
                       const QString &wireTitle) {
            auto *cmp = new CompareWidget;
            connect(this, &MainWindow::themeChanged, cmp, &CompareWidget::onThemeChanged);
            cmp->compare(before, tr("Before"), after, tr("After"));
            exitAiFullscreenIfActive();
            setWireTitle(cmp, wireTitle, title);
            int idx = m_tabs->addTab(cmp, title);
            m_tabs->setCurrentIndex(idx);
            connect(cmp, &CompareWidget::closeRequested, this, [this, cmp]() {
                int i = m_tabs->indexOf(cmp);
                if (i >= 0) closeTab(i);
            });
        });

        struct BrFixState { QString originalInput; bool hasResult = false; };
        auto *fixState = new BrFixState;

        auto *ollama = new OllamaClient(p);

        connect(aiBtn, &QPushButton::clicked, p, [p, ollama, ollamaBar, thinkingCheckBr, fixState]() {
            QString input = p->inputText();
            if (input.isEmpty()) {
                p->setStatus(tr("Empty input — paste code into the panel below first"), true);
                return;
            }
            fixState->originalInput = input;
            fixState->hasResult = false;

            if (!ollamaBar->isAvailable()) {  // v0.1.48 — cached, non-blocking
                p->setStatus(tr("Ollama not running — start it: ollama serve"), true);
                p->setOutput(tr("Ollama is not running.\n\n"
                             "Setup:\n"
                             "  1. Install:  curl -fsSL https://ollama.com/install.sh | sh\n"
                             "  2. Pull:     ollama pull qwen2.5:7b\n"
                             "  3. Start:    ollama serve\n"
                             "  4. Click AI Fix again"));
                return;
            }

            QString model = ollamaBar->selectedModel();
            if (model.isEmpty() || model.startsWith("(")) {
                ollamaBar->checkStatus();
                model = ollamaBar->selectedModel();
                if (model.isEmpty() || model.startsWith("(")) {
                    p->setStatus(tr("No models installed — run: ollama pull qwen2.5:7b"), true);
                    return;
                }
            }

            bool wantThinking = thinkingCheckBr->isChecked();
            ollama->setModel(model);
            p->setStatus((wantThinking ? tr("Asking %1 to fix brackets (with reasoning)...")
                                       : tr("Asking %1 to fix brackets..."))
                             .arg(model), false);
            p->setOutput(tr("Asking %1...\n").arg(model));

            // ─── Strict minimal-change prompt ─────────────────────────
            // The pre-v0.1.48 prompt said "Fix ALL bracket issues" — which
            // many models read as license to "improve" the code by adding
            // missing semicolons, fixing typos, renaming variables, etc.
            // The new prompt is laser-focused on bracket / paren / brace /
            // keyword-pair syntax ONLY. Same numbered-rules framework JSON
            // and HTML Tools use.
            const QString rules =
                "RULES (follow ALL of these):\n"
                "1. PRESERVE the code EXACTLY. Same line order, same indentation, "
                "same identifiers, same operators, same strings, same comments.\n"
                "2. Fix ONLY bracket / paren / brace / keyword-pair syntax:\n"
                "   - Add missing close brackets: )  ]  }\n"
                "   - Add missing open brackets: (  [  { (rare; only when clearly needed)\n"
                "   - Match shell/SQL keyword pairs: if/fi · do/done · case/esac · BEGIN/END\n"
                "   - Remove stray duplicate brackets that don't match anything\n"
                "3. Do NOT add, remove, or rename any code statements.\n"
                "4. Do NOT add semicolons, fix typos, change variable names, "
                "reformat indentation, or 'improve' the code in any way.\n"
                "5. Do NOT add new functions, imports, or comments.\n"
                "6. Output ONLY the corrected code. No prose, no markdown ``` "
                "fences, no explanation, no <think> blocks, no preamble.\n"
                "7. If the input has balanced brackets already, output it UNCHANGED.\n";

            QString systemPrompt =
                "You are a minimal-change bracket patcher. Your only job is to balance "
                "brackets, parentheses, braces, and keyword pairs (if/fi, do/done, BEGIN/END, etc.). "
                "Preserve EVERY other character of the source code exactly.\n\n" + rules;

            QString modelLower = model.toLower();
            bool isGemmaLike = modelLower.contains("gemma") ||
                               modelLower.contains("phi") ||
                               modelLower.contains("tiny");

            QString userPrompt;
            if (isGemmaLike) {
                userPrompt = rules + "\n"
                    "Fix ONLY bracket/paren/brace mismatches. Make NO other changes. "
                    "Return ONLY the corrected code.\n\n"
                    "BROKEN CODE:\n" + input;
            } else {
                userPrompt =
                    "Fix ONLY bracket / paren / brace / keyword-pair syntax. "
                    "Make MINIMAL changes. Do NOT 'improve' the code. "
                    "Return ONLY the corrected code.\n\n"
                    "BROKEN CODE:\n" + input;
            }

            ollama->generate(userPrompt, systemPrompt, wantThinking);
        });

        auto *firstToken = new bool(true);
        connect(ollama, &OllamaClient::tokenReceived, p, [p, aiBtn, firstToken](const QString &token) {
            if (*firstToken) { p->setOutput(""); *firstToken = false; }
            p->appendOutput(token);
            aiBtn->setText(tr("AI Fixing..."));
        });
        connect(ollama, &OllamaClient::finished, p, [p, aiBtn, firstToken, fixState](const QString &response) {
            aiBtn->setText(tr("AI Fix (Ollama)"));
            *firstToken = true;

            QString cleaned = response.trimmed();

            // 1. Strip <think>...</think> blocks
            QRegularExpression thinkRe("<think>.*?</think>",
                                       QRegularExpression::DotMatchesEverythingOption);
            cleaned.remove(thinkRe);
            cleaned = cleaned.trimmed();

            // 2. Strip markdown ``` code blocks
            if (cleaned.startsWith("```")) {
                int f = cleaned.indexOf('\n');
                int l = cleaned.lastIndexOf("```");
                if (f > 0 && l > f) cleaned = cleaned.mid(f + 1, l - f - 1).trimmed();
            }

            // 3. For brackets we don't strip a "Here is..." prose prefix —
            //    code can legitimately start with any character (including
            //    text in shell scripts that begin with comments). The
            //    fence-stripping above + <think> removal are usually enough.

            QString result = cleaned;

            if (result.isEmpty()) {
                p->setOutput(tr("(model returned empty response after stripping)\n\nRaw response:\n%1").arg(response));
                p->setStatus(tr("Failed: AI Fix returned an empty reply — try a different model or enable Show thinking"), true);
            } else {
                p->setOutput(result);
                QString desc = FormatterPanel::describeChanges(fixState->originalInput, result);
                int origChars = fixState->originalInput.length();
                int newChars  = result.length();
                int newLines  = result.count('\n') + 1;
                p->setStatus(tr("Done: AI Fix — %1 chars, %2 lines (%3). Click Show Diff to see changes.")
                             .arg(newChars).arg(newLines).arg(desc), false);
                p->logAction(tr("AI Fix (Ollama)"), origChars, newChars, desc);
                fixState->hasResult = true;
                p->recordFix(fixState->originalInput, result, tr("AI Fix (Ollama)"),
                             QStringLiteral("AI Fix (Ollama)"));
            }
        });
        connect(ollama, &OllamaClient::error, p, [p, aiBtn, firstToken](const QString &msg) {
            aiBtn->setText(tr("AI Fix (Ollama)"));
            *firstToken = true;
            p->setStatus(tr("Failed: AI Fix — %1").arg(msg), true);
            p->setOutput(tr("Error: %1\n\nIs Ollama running? Try: ollama serve").arg(msg));
        });

        if (E()) p->setInput(E()->hasSelectedText() ? E()->selectedText() : E()->text());
        exitAiFullscreenIfActive();
        p->setProperty(kToolKeyProp, QStringLiteral("Bracket Tools"));
        int idx = m_tabs->addTab(p, tr("Bracket Tools"));
        m_tabs->setCurrentIndex(idx);
    });

    pluginsMenu->actions().constLast()->setProperty(kFeatureActionProp, QStringLiteral("BracketTools"));

    // ═══ PLUGINS — user-installable extensions only ═══
    // Now a dedicated top-level menu containing ONLY user plugins loaded
    // from ~/.config/notepatra/plugins plus the helpers for installing /
    // writing them. The built-in plugin equivalents live under Tools
    // above (see the comment near pluginsMenu = feat).
    auto *userPluginsMenu = toolsSubmenu(tr("Pl&ugins"));

    if (m_pluginManager.plugins().isEmpty()) {
        auto *emptyAct = userPluginsMenu->addAction(tr("(no user plugins installed)"));
        emptyAct->setEnabled(false);
    }

    // User plugins — just click to run
    for (int i = 0; i < m_pluginManager.plugins().size(); i++) {
        const auto &p = m_pluginManager.plugins()[i];
        userPluginsMenu->addAction(tr("Run: %1 v%2").arg(p.name, p.version), this, [this, E, i]() {
            if (auto *e = E()) {
                QString input = e->hasSelectedText() ? e->selectedText() : e->text();
                QString output = m_pluginManager.runPlugin(i, input);
                if (e->hasSelectedText()) e->replaceSelectedText(output);
                else { e->selectAll(); e->replaceSelectedText(output); }
            }
        });
    }

    userPluginsMenu->addSeparator();

    userPluginsMenu->addAction(tr("Open Plugins Folder"), this, [pluginDir]() {
        QDir().mkpath(pluginDir);
        QDesktopServices::openUrl(QUrl::fromLocalFile(pluginDir));
    });
    userPluginsMenu->addAction(tr("How to Write a Plugin..."), this, [this, pluginDir]() {
        QString compileHint;
#ifdef Q_OS_WIN
        compileHint = QStringLiteral("cl /LD myplugin.cpp /Fe:myplugin.dll");
#elif defined(Q_OS_MAC)
        compileHint = QStringLiteral("g++ -shared -fPIC -o myplugin.dylib myplugin.cpp");
#else
        compileHint = QStringLiteral("g++ -shared -fPIC -o myplugin.so myplugin.cpp");
#endif
        QMessageBox::information(this, tr("Write a Plugin"),
            //: %1 = compiler command line, %2 = the plugins folder path.
            tr("Notepatra Plugin API\n\n"
            "Create myplugin.cpp:\n\n"
            "  extern \"C\" {\n"
            "    const char* notepatra_plugin_name() { return \"Name\"; }\n"
            "    char* notepatra_plugin_run(const char* text, int len) {\n"
            "      // transform text, return malloc'd result\n"
            "    }\n"
            "  }\n\n"
            "Compile:  %1\n"
            "Drop in:  %2/\n"
            "Restart Notepatra.").arg(compileHint, pluginDir));
    });

    // ═══ MACRO ═══
    auto *macro = toolsSubmenu(tr("&Macro"));

    m_macroStartAct = macro->addAction(tr("Start &Recording"), this, [this, E]() {
        auto *ed = E();
        if (!ed) return;
        // Create a fresh QsciMacro attached to the current editor
        delete m_macro;
        m_macro = new QsciMacro(ed);
        m_savedMacro.clear();
        m_macroRecording = true;
        m_macro->startRecording();
        macroUpdateActions();
        statusBar()->showMessage(tr("Macro recording started..."), 3000);
    }, QKeySequence("Ctrl+Shift+M"));
    // Note: Ctrl+Shift+R is taken by REST Client (above). Macro recording
    // uses Ctrl+Shift+M (M for Macro) to avoid the ambiguous-shortcut
    // conflict that made REST unreachable on Windows.

    m_macroStopAct = macro->addAction(tr("S&top Recording"), this, [this]() {
        if (!m_macro || !m_macroRecording) return;
        m_macro->endRecording();
        m_savedMacro = m_macro->save();
        m_macroRecording = false;
        macroUpdateActions();
        statusBar()->showMessage(tr("Macro recording stopped."), 3000);
    }, QKeySequence("Ctrl+Shift+T"));

    macro->addSeparator();

    m_macroPlayAct = macro->addAction(tr("&Playback"), this, [this, E]() {
        auto *ed = E();
        if (!ed) return;
        if (m_savedMacro.isEmpty() && (!m_macro || m_macro->save().isEmpty())) {
            statusBar()->showMessage(tr("No macro recorded."), 3000);
            return;
        }
        // Re-attach macro to current editor (may have switched tabs)
        macroEnsureObject();
        m_macro->play();
        statusBar()->showMessage(tr("Macro played."), 2000);
    }, QKeySequence("Ctrl+Shift+P"));

    m_macroRunMultiAct = macro->addAction(tr("Run &Multiple Times..."), this, [this, E]() {
        auto *ed = E();
        if (!ed) return;
        if (m_savedMacro.isEmpty() && (!m_macro || m_macro->save().isEmpty())) {
            statusBar()->showMessage(tr("No macro recorded."), 3000);
            return;
        }
        bool ok;
        int times = QInputDialog::getInt(this, tr("Run Macro Multiple Times"),
                        tr("Number of times to run:"), 1, 1, 10000, 1, &ok);
        if (!ok) return;
        macroEnsureObject();
        for (int i = 0; i < times; i++)
            m_macro->play();
        npShowStatusMessage(statusBar(), npDisplayTemplate(tr("Macro played %n time(s).", nullptr, times)), 3000);
    });
    m_macroRunMultiAct->setObjectName(QStringLiteral("actMacroRunMulti"));
    m_macroPlayAct->setObjectName(QStringLiteral("actMacroPlay"));
    m_macroStopAct->setObjectName(QStringLiteral("actMacroStop"));
    m_macroStartAct->setObjectName(QStringLiteral("actMacroStart"));

    macro->addSeparator();

    m_macroSaveAct = macro->addAction(tr("&Save Current Macro..."), this, [this]() {
        if (m_savedMacro.isEmpty() && (!m_macro || m_macro->save().isEmpty())) {
            statusBar()->showMessage(tr("No macro to save."), 3000);
            return;
        }
        QString data = m_savedMacro.isEmpty() ? m_macro->save() : m_savedMacro;
        QString path = QFileDialog::getSaveFileName(this, tr("Save Macro"), QDir::homePath(), tr("Macro Files (*.macro);;All Files (*)", "file dialog filters: translate the words only; keep the (*.macro) and (*) patterns, the ;; separator, and add no other ASCII parentheses"));
        if (path.isEmpty()) return;
        QFile f(path);
        if (f.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream out(&f);
            out.setCodec("UTF-8");  // not the system code page (ANSI on Windows)
            out << data;
            f.close();
            statusBar()->showMessage(tr("Macro saved to %1").arg(path), 3000);
        } else {
            QMessageBox::warning(this, tr("Save Macro"), tr("Could not write to %1").arg(path));
        }
    });

    m_macroLoadAct = macro->addAction(tr("&Load Macro..."), this, [this, E]() {
        auto *ed = E();
        if (!ed) return;
        QString path = QFileDialog::getOpenFileName(this, tr("Load Macro"), QDir::homePath(), tr("Macro Files (*.macro);;All Files (*)", "file dialog filters: translate the words only; keep the (*.macro) and (*) patterns, the ;; separator, and add no other ASCII parentheses"));
        if (path.isEmpty()) return;
        QFile f(path);
        if (!f.open(QIODevice::ReadOnly)) {
            QMessageBox::warning(this, tr("Load Macro"), tr("Could not read %1").arg(path));
            return;
        }
        const QString data = NpText::decodeTextFile(f.readAll());
        f.close();
        delete m_macro;
        m_macro = new QsciMacro(ed);
        if (m_macro->load(data)) {
            m_savedMacro = data;
            macroUpdateActions();
            statusBar()->showMessage(tr("Macro loaded from %1").arg(path), 3000);
        } else {
            QMessageBox::warning(this, tr("Load Macro"), tr("Invalid macro file."));
            delete m_macro;
            m_macro = nullptr;
        }
    });

    // Initial state: stop/playback/run disabled until a macro exists
    m_macroStopAct->setEnabled(false);
    m_macroPlayAct->setEnabled(false);
    m_macroRunMultiAct->setEnabled(false);
    m_macroSaveAct->setEnabled(false);

    // ═══ RUN ═══
    auto *run = toolsSubmenu(tr("&Run"));
    run->addAction(tr("Run..."), this, [this, E]() {
        bool ok; QString cmd = QInputDialog::getText(this, tr("Run"), tr("Command:"), QLineEdit::Normal, "", &ok);
        if (ok && !cmd.isEmpty()) {
            auto *e = E(); QString dir = (e && !e->filePath().isEmpty()) ? QFileInfo(e->filePath()).path() : QDir::homePath();
#ifdef Q_OS_WIN
            QProcess::startDetached("cmd.exe", {"/c", cmd}, dir);
#else
            QProcess::startDetached("sh", {"-c", cmd}, dir);
#endif
        }
    }, QKeySequence("F5"));
    run->addSeparator();
    run->addAction(tr("Open Containing Folder"), this, [E]() {
        if (auto *e = E(); e && !e->filePath().isEmpty())
            QDesktopServices::openUrl(QUrl::fromLocalFile(QFileInfo(e->filePath()).path()));
    });
    run->addAction(tr("Open in Terminal"), this, [E]() {
        if (auto *e = E(); e && !e->filePath().isEmpty()) {
            QString dir = QFileInfo(e->filePath()).path();
#ifdef Q_OS_WIN
            QProcess::startDetached("cmd.exe", {"/k", "cd /d " + dir}, dir);
#elif defined(Q_OS_MAC)
            QProcess::startDetached("open", {"-a", "Terminal", dir});
#else
            QProcess::startDetached("x-terminal-emulator", {}, dir);
#endif
        }
    });

    if (compact) {
        feat->addSeparator();
        for (QMenu *m : toolsSubmenus) feat->addMenu(m);
    }

    // ═══ WINDOW ═══
    auto *window = mb->addMenu(tr("&Window"));
    window->addAction(tr("Windows..."), this, [this]() {
        QStringList names;
        for (int i = 0; i < m_tabs->count(); i++) {
            auto *ed = m_tabs->editorAt(i);
            names << QString("%1. %2").arg(i+1).arg(ed && !ed->filePath().isEmpty() ? ed->filePath() : m_tabs->tabText(i));
        }
        QMessageBox::information(this, tr("Windows", "dialog title: list of open tabs"), names.join("\n"));
    });

    // ═══ HELP ═══
    // Some editors label this menu "?" for historical reasons,
    // but "Help" is what every modern app uses and what users actually
    // look for. Renamed for discoverability.
    auto *help = mb->addMenu(tr("&Help"));

    auto *guideAct = help->addAction(tr("Feature and Tool Guide..."), this, [this]() {
        showRichHelpDialog(this, tr("Notepatra Help Guide"), featureGuideHtml());
    });
    guideAct->setStatusTip(tr("Open the built-in help guide to Notepatra's features and tools"));
    auto *docsAct = help->addAction(tr("Documentation"), this, []() {
        QDesktopServices::openUrl(QUrl("https://notepatra.org/docs.html"));
    });
    docsAct->setObjectName("actHelpDocumentation");
    docsAct->setStatusTip(tr("Open the online documentation at notepatra.org/docs.html"));
    auto *welcomeAct = help->addAction(tr("Show Welcome Tab"), this, [this]() { showWelcomeTab(); });
    welcomeAct->setObjectName("actShowWelcomeTab");
    welcomeAct->setStatusTip(tr("Open the Welcome tab (or switch to it if it is already open)"));

    // AI help entry — explains the three supported backends in one
    // place so new users don't wonder "do I need Ollama? What's llama.cpp?"
    help->addAction(tr("How the AI Assistant works…"), this, [this]() {
        QMessageBox msg(this);
        msg.setWindowTitle(tr("How the AI Assistant works"));
        msg.setTextFormat(Qt::RichText);
        msg.setText(tr(
            "<h3>Notepatra AI is local-first</h3>"
            "<p>By default, your code <b>never leaves your machine</b>. No mandatory "
            "API key, no telemetry. The default backend is local (Ollama / llama.cpp).</p>"
            "<p style='color:#888; font-size:11px;'>You can <em>opt in</em> to cloud "
            "LLMs (OpenAI, OpenRouter, Anthropic-via-proxy, Gemini-via-OpenRouter, etc.) "
            "via the OpenAI-compatible backend — those requests leave your machine "
            "if you choose them.</p>"
            "<p>Pick a backend in <b>Settings → Preferences → AI</b>:</p>"
            "<ul>"
            "<li><b>Ollama</b> (easiest) — install from <a href='https://ollama.com'>ollama.com</a>, "
            "run <code>ollama serve</code>, pull a small model: "
            "<code>ollama pull qwen2.5-coder:3b</code>.</li>"
            "<li><b>llama.cpp</b> (most control) — grab any <code>.gguf</code> "
            "from <a href='https://huggingface.co'>huggingface.co</a> and run "
            "<code>llama-server -m model.gguf --port 8080</code>.</li>"
            "<li><b>OpenAI-compat</b> — works with LM Studio, Jan, vLLM, "
            "KoboldCpp, llamafile, text-generation-webui, OpenRouter, "
            "or OpenAI itself. Paste the base URL (and API key if needed).</li>"
            "</ul>"
            "<p>Once a backend is reachable, the AI panel model dropdown "
            "auto-populates and you can click <b>Explain / Find Bugs / "
            "Refactor / Write Tests</b> or type a custom prompt.</p>"
            "<p>For CPU-only / 16 GB laptops, Notepatra auto-picks the "
            "smallest installed model: qwen2.5-coder:3b → qwen2.5:3b → "
            "gemma2:2b → gemma3:4b → llama3.2:3b.</p>"
            "<p>Shortcut: <b>%1</b></p>"
            "<p>Full docs: <a href='https://notepatra.org/docs.html#ai-overview'>"
            "notepatra.org/docs.html#ai-overview</a></p>"
        ).arg(Shortcuts::aiAssistantHint().toHtmlEscaped()));
        msg.setStandardButtons(QMessageBox::Ok);
        msg.exec();
    })->setStatusTip(tr("Explains Notepatra's three AI backends: Ollama, llama.cpp, OpenAI-compat."));

    help->addSeparator();

    help->addAction(tr("Keyboard Shortcuts"), this, [this]() {
        const auto col = [](const QKeySequence &k) {
            return Shortcuts::nativeText(k).leftJustified(15) + QLatin1Char(' ');
        };
        QMessageBox::information(this, tr("Keyboard Shortcuts"), tr(
            "FILE\n"
            "  Ctrl+N          New\n"
            "  Ctrl+O          Open\n"
            "  Ctrl+S          Save\n"
            "  Ctrl+Shift+S    Save As\n"
            "  Ctrl+W          Close\n"
            "  Ctrl+P          Print\n\n"
            "EDIT\n"
            "  Ctrl+Z          Undo\n"
            "  Ctrl+Y          Redo\n"
            "  Ctrl+D          Duplicate Line\n"
            "  Ctrl+Shift+K    Delete Line\n"
            "  Ctrl+Shift+Up   Move Line Up\n"
            "  Ctrl+Shift+Down Move Line Down\n"
            "  Ctrl+/          Toggle Comment\n"
            "  Ctrl+Shift+U    UPPERCASE\n"
            "  Ctrl+U          lowercase\n\n"
            "SEARCH\n"
            "  Ctrl+F          Find\n"
            "  %1Replace\n"
            "  Ctrl+Shift+F    Find in Files\n"
            "  F3              Find Next\n"
            "  Shift+F3        Find Previous\n"
            "  Ctrl+G          Go to Line\n"
            "  Ctrl+B          Go to Matching Brace\n"
            "  Ctrl+F2         Toggle Bookmark\n"
            "  F2              Next Bookmark\n\n"
            "VIEW\n"
            "  %2Full Screen\n"
            "  Ctrl+=          Zoom In\n"
            "  Ctrl+-          Zoom Out\n"
            "  Ctrl+0          Zoom Reset\n"
            "  Alt+0           Fold All\n"
            "  Alt+Shift+0     Unfold All\n\n"
            "PANELS\n"
            "  %3Terminal\n"
            "  %4AI Assistant\n"
            "  Ctrl+Shift+R    REST Client\n"
            "  %5Send Request (.http)\n"
            "  Ctrl+Shift+E    File Explorer\n"
            "  Ctrl+Shift+M    Record Macro (Macro menu)\n\n"
            "TABS\n"
            "  Ctrl+Tab        Next Tab\n"
            "  Ctrl+Shift+Tab  Previous Tab\n"
            "  Middle-click    Close Tab\n"
            "  Double-click    New Tab (on empty area)")
            .arg(col(Shortcuts::replace()), col(Shortcuts::fullScreen()),
                 col(Shortcuts::terminal()),
                 Shortcuts::aiAssistantHint().leftJustified(15) + QLatin1Char(' '),
                 col(Shortcuts::sendHttpRequest()))
            //: Appended to the Keyboard Shortcuts list; %1 = the key, padded.
            + tr("\n\nTYPING\n  %1Phonetic Typing on/off").arg(col(Shortcuts::phoneticTyping()))
            //: Appended to the TYPING section of the Keyboard Shortcuts list; %1 = the key, padded.
            + tr("\n  %1On-Screen Keyboard").arg(col(Shortcuts::onScreenKeyboard()))
            + tr("\n\nINSERT\n"
                 "  %1Emoji & Symbols\n"
                 "  %2Hex code <-> character (as in Word)")
                  .arg(col(Shortcuts::emojiPicker()), col(Shortcuts::unicodeToggle()))
            //: Appended to the Keyboard Shortcuts list; %1 = the key, padded.
            + tr("\n\nGIT\n  %1Tahni (versions, branches, Undo)").arg(col(Shortcuts::gitTool())));
    });

    help->addSeparator();

    // Check for updates — hits GitHub Releases API. Notify-only, no
    // auto-install. See checkForUpdates() for the full flow.
    help->addAction(tr("Check for Updates..."), this, [this]() {
        checkForUpdates(/*silent=*/false);
    });

    help->addSeparator();

    // Quick links — one-click open in the user's browser. The repo URL
    // is the canonical source of truth; release page + issue tracker
    // are what users usually want access to from inside the app.
    help->addAction(tr("Notepatra on GitHub"), this, []() {
        QDesktopServices::openUrl(QUrl("https://github.com/singhpratech/notepatra"));
    });
    help->addAction(tr("Latest Release..."), this, []() {
        QDesktopServices::openUrl(QUrl("https://github.com/singhpratech/notepatra/releases/latest"));
    });
    help->addAction(tr("Report an Issue..."), this, []() {
        QDesktopServices::openUrl(QUrl("https://github.com/singhpratech/notepatra/issues/new"));
    });

    help->addSeparator();

    auto *aboutAct = help->addAction(tr("About Notepatra"), this, [this]() {
        // NOTEPATRA_VERSION is injected at compile time from CMakeLists.txt's
        // project(Notepatra VERSION X.Y.Z) so the About dialog never goes
        // stale. Rich-text format so the website + GitHub links are
        // actually clickable — not just visible strings.
        QString version = QApplication::applicationVersion();
        if (version.isEmpty()) version = NOTEPATRA_VERSION;
        QMessageBox box(this);
        box.setWindowTitle(tr("About %1").arg(QStringLiteral(NOTEPATRA_FLAVOR_NAME)));
        box.setIconPixmap(windowIcon().pixmap(64, 64));
        box.setTextFormat(Qt::RichText);
        box.setTextInteractionFlags(Qt::TextBrowserInteraction);
        //: %1 = product name, %2 = version number, %3 = file extension count, %4 = lexer count.
        box.setText(tr(
            "<h2 style='margin:0 0 6px 0;'>%1 v%2</h2>"
            "<p style='color:#888; margin:0 0 14px 0;'>The first editor built for the AI era.</p>"
            "<p>A blazing-fast native code editor for Linux, macOS, and Windows.<br>"
            "Native C++ + Rust. No Electron.<br>"
            "%3 file extensions · %4 language lexers. Plugin system. 2 GB files.<br>"
            "6 AI backends — Ollama / llama.cpp / OpenRouter / Ollama Cloud / OpenAI / Azure OpenAI. Zero telemetry.</p>"
            "<p>"
            "Website: <a href='https://notepatra.org'>notepatra.org</a><br>"
            "Source: <a href='https://github.com/singhpratech/notepatra'>github.com/singhpratech/notepatra</a>"
            "</p>"
            "<p style='color:#888; font-size:11px; margin-top:14px;'>"
            "Envisioned by <a href='https://theaivibe.org/about'>Prateek Singh</a>. Built with Claude."
            "</p>")
            .arg(QStringLiteral(NOTEPATRA_FLAVOR_NAME), version,
                 QString::number(NOTEPATRA_FILE_EXT_COUNT), QString::number(NOTEPATRA_LEXER_COUNT)));
        box.exec();
    });
    aboutAct->setMenuRole(QAction::AboutRole);

    // F11 elsewhere; macOS uses the standard Ctrl+Cmd+F.
    fullScreenAct->setShortcut(Shortcuts::fullScreen());

    // macOS moves a menu item into the application menu when its text starts
    // with "Config", "Setting", "Options", "About", "Quit"... (Qt's
    // TextHeuristicRole). Translated text trips it: Spanish/Portuguese
    // "Configuración de tabulación" (Tab Settings) would leave the Settings
    // menu. Only Quit, Preferences and About above go there, by explicit role.
    std::function<void(QMenu *)> noHeuristicRoles = [&](QMenu *menu) {
        for (QAction *a : menu->actions()) {
            if (a->menuRole() == QAction::TextHeuristicRole) a->setMenuRole(QAction::NoRole);
            if (a->menu()) noHeuristicRoles(a->menu());
        }
    };
    for (QAction *top : menuBar()->actions())
        if (top->menu()) noHeuristicRoles(top->menu());
}

// ── Noter app-lifetime reminder service ────────────────────────────────
// Audit fix: reminders used to die with the Noter tab (the engine lived
// inside NotesPanel). The service below is MainWindow-owned, so reminders
// fire whenever Notepatra is running — any tab, Noter open or not.
// Reminders missed while the app was CLOSED arrive as ONE catch-up digest
// shortly after launch (OS-level scheduling is explicitly out of scope).

NotesPanel *MainWindow::findNoterPanel(int *indexOut) const {
    for (int i = 0; i < m_tabs->count(); ++i)
        if (auto *np = qobject_cast<NotesPanel*>(m_tabs->widget(i))) {
            if (indexOut) *indexOut = i;
            return np;
        }
    if (indexOut) *indexOut = -1;
    return nullptr;
}

void MainWindow::ensureNoterReminderService() {
    if (m_noterReminderEngine) return;                      // idempotent
    // Every Noter use funnels through here; later launches start reminders.
    auto &cfg = Config::instance();
    if (cfg.noterInUse != 1) {
        cfg.noterInUse = 1;
        cfg.save();
    }
    m_noterTodos = new NotesTodos(NotesPanel::todosDbPath(), this);
    m_noterTodos->open(nullptr);
    m_noterReminderEngine = new NotesReminderEngine(m_noterTodos, this);
    // Live fire → desktop toast. EXACT body format from the old panel
    // handler (notes.cpp reminderDue lambda) so user-visible text is
    // unchanged.
    connect(m_noterReminderEngine, &NotesReminderEngine::reminderDue, this,
            [this](const TodoRow &r) {
        QString body = r.text;
        if (!r.owner.isEmpty()) body += QStringLiteral("  ") + r.owner;
        if (!r.meetingTitle.isEmpty())
            body += QStringLiteral("\n— from \"%1\"").arg(r.meetingTitle);
        m_noterToastNote    = r.sourceFile;
        m_noterToastShownMs = QDateTime::currentMSecsSinceEpoch();
        if (QSystemTrayIcon *tray = NotesPanel::notificationTray())
            connect(tray, &QSystemTrayIcon::messageClicked,
                    this, &MainWindow::onNoterTrayMessageClicked,
                    Qt::UniqueConnection);   // member-fn ptr → UniqueConnection valid
        const bool delivered =
            NotesPanel::fireDesktopNotification(tr("Noter reminder"), body);
        // Tray-less AND tab closed → stash for banner replay on next open.
        // (Panel open: its own banner already showed via reminderDue.)
        if (!delivered && !findNoterPanel()) m_noterUndelivered.append(r);
    });
    // Catch-up → ONE batched digest.
    connect(m_noterReminderEngine, &NotesReminderEngine::missedBatch, this,
            [this](const QVector<TodoRow> &batch) {
        const QString title =
            tr("Noter — %n reminder(s) fired while you were away", "", batch.size());
        QString body; int n = 0;
        for (const TodoRow &r : batch) {
            if (n++ >= 4) { body += tr("\n…and %1 more").arg(batch.size() - n + 1); break; }
            body += (n > 1 ? "\n" : "") + r.text;
        }
        m_noterToastNote    = (batch.size() == 1) ? batch.first().sourceFile : QString();
        m_noterToastShownMs = QDateTime::currentMSecsSinceEpoch();
        if (QSystemTrayIcon *tray = NotesPanel::notificationTray())
            connect(tray, &QSystemTrayIcon::messageClicked,
                    this, &MainWindow::onNoterTrayMessageClicked,
                    Qt::UniqueConnection);
        const bool delivered = NotesPanel::fireDesktopNotification(title, body);
        if (!delivered && !findNoterPanel()) m_noterUndelivered += batch;
    });
    // Synchronous catch-up BEFORE start(): rows are marked 'fired' before
    // the first 60s tick can see them — the N-popup leak is closed by
    // construction. Also preserves the invariant that missedBatch never
    // fires while a panel exists (panel creation ensures the service FIRST).
    m_noterReminderEngine->catchUpMissed();
    m_noterReminderEngine->start();
}

void MainWindow::onNoterTrayMessageClicked() {
    // messageClicked carries no payload and fires for ANY message from our
    // tray icon — only honor it within 60s of showing a Noter toast/digest.
    if (m_noterToastShownMs == 0 ||
        QDateTime::currentMSecsSinceEpoch() - m_noterToastShownMs > 60000) return;
    m_noterToastShownMs = 0;
    const QString note = m_noterToastNote;
    NotesPanel *noter = ensureNoterTab();
    if (noter && !note.isEmpty()) noter->openNoteFile(note);
}

NotesPanel *MainWindow::ensureNoterTab() {
    int idx = -1;
    NotesPanel *noter = findNoterPanel(&idx);
    if (!noter) {
        ensureNoterReminderService();   // idempotent; creates dirs now (user asked for Noter)
        noter = new NotesPanel(nullptr, m_noterTodos, m_noterReminderEngine);
        // A5 — theme parity. The constructor already applied the CURRENT
        // Config theme; this keeps a live switch (Settings → Theme) in
        // sync without reopening the tab, matching the AIPanel pattern.
        connect(this, &MainWindow::themeChanged,
                noter, &NotesPanel::onThemeChanged);
        // Truthful Features-menu indicator on EVERY deletion path (toggle-
        // close AND generic closeTab). Receiver = the action → connection
        // auto-dies with it at shutdown.
        if (m_noterAct)
            connect(noter, &QObject::destroyed, m_noterAct,
                    [act = m_noterAct]() { act->setChecked(false); });
        exitAiFullscreenIfActive();
        idx = m_tabs->addTab(noter, "Noter");
        // Replay reminders that fired tray-less while no panel existed.
        if (!m_noterUndelivered.isEmpty()) {
            noter->replayReminders(m_noterUndelivered);
            m_noterUndelivered.clear();
        }
    }
    m_tabs->setCurrentIndex(idx);
    if (m_noterAct) m_noterAct->setChecked(true);
    return noter;
}

// One diagram-tab creation path — the Features->Diagram menu action and the
// MCP create_diagram verb both call this (no duplicated creation logic).
int MainWindow::newDiagramTab(const QString &source, const QString &title) {
    auto *diag = new DiagramEditor;
    if (!source.isEmpty()) diag->setNpdText(source);
    exitAiFullscreenIfActive();
    // Only the default title carried the Diagram accent; keep it that way.
    if (title.isEmpty()) diag->setProperty(kToolKeyProp, QStringLiteral("Diagram"));
    const int idx = m_tabs->addTab(diag, title.isEmpty()
                                             ? tr("Diagram") : title);
    connect(diag, &DiagramEditor::titleChanged, this,
            [this, diag](const QString &t) {
        const int i = m_tabs->indexOf(diag);
        if (i >= 0) m_tabs->setTabText(i, t);
    });
    m_tabs->setCurrentIndex(idx);
    return idx;
}

// One password-tab creation path. The panel is a plain QWidget, never an
// Editor subclass — that is what keeps generated values out of
// session.json, out of the AI context sweep, and unreadable over MCP,
// all three of which gate on qobject_cast<Editor*>.
int MainWindow::newPasswordTab() {
    auto *gen = new PasswordGenPanel;
    // Live Settings > Theme switch, matching every other panel — the
    // app-wide stylesheet does not reach ordinary widgets.
    connect(this, &MainWindow::themeChanged, gen, &PasswordGenPanel::onThemeChanged);
    // Truthful menu/toolbar checked-state on EVERY close path, including
    // Ctrl+W and Close All, which route through the generic closeTab().
    if (m_passwordAct)
        connect(gen, &QObject::destroyed, m_passwordAct,
                [act = m_passwordAct]() { act->setChecked(false); });
    connect(gen, &PasswordGenPanel::insertRequested, this,
            [this](const QString &text) {
        // NOT currentEditor(): the Password panel is the current tab
        // whenever its own button is clickable, so that is always null.
        Editor *target = m_lastEditor;
        if (!target) {
            for (int i = 0; i < m_tabs->count(); ++i) {
                if (Editor *ed = m_tabs->editorAt(i)) { target = ed; break; }
            }
        }
        if (!target) {
            statusBar()->showMessage(tr("No editor tab to insert into — "
                                        "open a file first."), 4000);
            return;
        }
        target->insert(text);
        const int idx = m_tabs->indexOf(target);
        if (idx >= 0) m_tabs->setCurrentIndex(idx);
        statusBar()->showMessage(
            tr("Inserted into \"%1\". It is an editor buffer now — it will be "
               "written to the session file if you leave it open.")
                .arg(idx >= 0 ? m_tabs->tabText(idx) : QString()), 6000);
    });
    connect(gen, &PasswordGenPanel::newTabRequested, this,
            [this](const QString &text) {
        newFile();
        if (auto *e = currentEditor()) e->setText(text);
        statusBar()->showMessage(
            tr("Opened as an editor tab. This is no longer covered by the "
               "generator's guarantees — an unsaved buffer is written to the "
               "session file and its contents reach the AI context."), 8000);
    });
    connect(gen, &PasswordGenPanel::statusMessage, this,
            [this](const QString &text) { statusBar()->showMessage(text, 5000); });
    exitAiFullscreenIfActive();
    // The tab title is visible to any connected MCP client through
    // list_open_tabs, so it stays a constant label (per UI language) and
    // never carries a generated value.
    gen->setProperty(kToolKeyProp, QStringLiteral("Password Generator"));
    const int idx = m_tabs->addTab(gen, tr("Password Generator"));
    m_tabs->setCurrentIndex(idx);
    if (m_passwordAct) m_passwordAct->setChecked(true);
    return idx;
}

void MainWindow::buildToolbar() {
    auto *featureTb = addToolBar(tr("Built-in Tools"));
    featureTb->setObjectName("featureShortcutBar");
    featureTb->setMovable(false);
    featureTb->setFloatable(false);
    featureTb->setIconSize(QSize(32, 32));
    featureTb->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    // v0.1.70 — when a feature button is checkable AND checked (AI dock
    // open being the main case), render a subtle highlighted background +
    // accent border so the user sees the ON state at a glance.
    featureTb->setStyleSheet(
        "QToolButton#featureShortcutButton:checked { "
        "  background: rgba(78,201,176,0.18); "
        "  border: 1px solid rgba(78,201,176,0.55); "
        "  border-radius: 6px; "
        "}");

    // v0.1.94 — every accent here sources from notepatraToolAccent() in
    // tool_colors.cpp so the toolbar button, the tab strip, and the
    // Welcome card all paint the same colour for any given tool. To
    // shift a tool's brand colour, edit ONLY tool_colors.cpp.
    addFeatureShortcut(featureTb, findFeatureAction(this, QStringLiteral("ProjectSearch")),
                       notepatraToolAccent("ProjectSearch"), "search", tr("Search", "toolbar button"),
                       tr("Recursively search file names + contents (Ctrl+Shift+G)"));
    addFeatureShortcut(featureTb, findFeatureAction(this, QStringLiteral("AIAssistant")),
                       notepatraToolAccent("AI"), "ai", "AI",
                       tr("Toggle AI Assistant dock (%1) — ON / OFF")
                           .arg(Shortcuts::aiAssistantPrimary()),
                       /*showCheckedState=*/true);
    addFeatureShortcut(featureTb, findFeatureAction(this, QStringLiteral("PasswordGenerator")),
                       notepatraToolAccent("Password"), "password", tr("Password", "toolbar button"),
                       tr("Toggle Password Generator — passwords, passphrases "
                       "and SSH keys, offline — ON / OFF"),
                       /*showCheckedState=*/true);
    addFeatureShortcut(featureTb, findFeatureAction(this, QStringLiteral("Terminal")),
                       notepatraToolAccent("Terminal"), "terminal", tr("Terminal", "toolbar button"),
                       tr("Open the built-in terminal"));
    addFeatureShortcut(featureTb, findFeatureAction(this, QStringLiteral("Git")),
                       notepatraToolAccent("Git"), "git", QStringLiteral("Tahni"),
                       tr("Open Tahni, the git client: branches, history, commit, push and "
                          "pull"));
    addFeatureShortcut(featureTb, findFeatureAction(this, QStringLiteral("Compare")),
                       notepatraToolAccent("Compare"), "compare", tr("Compare", "toolbar button"),
                       tr("Open Compare"));
    addFeatureShortcut(featureTb, findFeatureAction(this, QStringLiteral("JSONTools")),
                       notepatraToolAccent("JSON"), "json", "JSON",
                       tr("Open JSON Tools"));
    addFeatureShortcut(featureTb, findFeatureAction(this, QStringLiteral("HTMLTools")),
                       notepatraToolAccent("HTML"), "html", "HTML",
                       tr("Open HTML Tools"));
    addFeatureShortcut(featureTb, findFeatureAction(this, QStringLiteral("SQLFormatter")),
                       notepatraToolAccent("SQL"), "sql", "SQL",
                       tr("Open SQL Formatter"));
    addFeatureShortcut(featureTb, findFeatureAction(this, QStringLiteral("BracketTools")),
                       notepatraToolAccent("Bracket"), "brackets", tr("Brackets", "toolbar button"),
                       tr("Open Bracket Tools"));
    addFeatureShortcut(featureTb, findFeatureAction(this, QStringLiteral("RESTClient")),
                       notepatraToolAccent("REST"), "rest", "REST",
                       tr("Open REST Client"));
    addFeatureShortcut(featureTb, findFeatureAction(this, QStringLiteral("Noter")),
                       notepatraToolAccent("Noter"), "noter", "Noter",
                       tr("Toggle Noter — meeting thinkpad (Ctrl+Alt+N) — ON / OFF"),
                       /*showCheckedState=*/true);
    addFeatureShortcut(featureTb, findFeatureAction(this, QStringLiteral("Diagram")),
                       notepatraToolAccent("Diagram"), "diagram", tr("Diagram", "toolbar button"),
                       tr("Toggle Diagram — flow / ER / system (.npd) — ON / OFF"),
                       /*showCheckedState=*/true);
    addFeatureShortcut(featureTb, m_previewAct,
                       notepatraToolAccent("PreviewPane"), "preview", tr("Preview", "toolbar button"),
                       tr("Toggle Preview — Markdown / HTML / .ipynb / SQL cells (%1) — ON / OFF")
                           .arg(Shortcuts::nativeText(m_previewAct->shortcut())),
                       /*showCheckedState=*/true);
}

void MainWindow::setupShortcuts() {
    new QShortcut(QKeySequence("Ctrl+Tab"), this, [this]() {
        int idx = (m_tabs->currentIndex() + 1) % qMax(m_tabs->count(), 1);
        m_tabs->setCurrentIndex(idx);
    });

    // v0.1.115 — jump straight to the AI chat input. Ctrl+Shift+A / Ctrl+Q
    // TOGGLE the dock (hiding it if already open), which is the wrong verb for
    // "let me type a prompt now". Ctrl+Shift+I ("AI Input") reveals the dock if
    // hidden, then focuses the prompt field. ApplicationShortcut so it fires
    // even when the editor is intercepting keys.
    auto *focusAiInputSc = new QShortcut(QKeySequence("Ctrl+Shift+I"), this);
    focusAiInputSc->setContext(Qt::ApplicationShortcut);
    connect(focusAiInputSc, &QShortcut::activated, this, [this]() {
        setAiDockVisible(true);
        if (m_aiDockPanel) m_aiDockPanel->focusInput();
    });
    new QShortcut(QKeySequence("Ctrl+Shift+Tab"), this, [this]() {
        int idx = (m_tabs->currentIndex() - 1 + m_tabs->count()) % qMax(m_tabs->count(), 1);
        m_tabs->setCurrentIndex(idx);
    });

    // Ctrl+I — inline AI rewrite. Grabs the current selection, opens
    // InlineEditDialog, on Apply replaces the selection in place. The
    // shortcut is registered on `this` (the MainWindow) and given
    // ApplicationShortcut context so it fires even when the editor
    // (a QsciScintilla subclass) has focus and is intercepting key
    // events from its own command map.
    auto *inlineEditSc = new QShortcut(QKeySequence("Ctrl+I"), this);
    inlineEditSc->setContext(Qt::ApplicationShortcut);
    connect(inlineEditSc, &QShortcut::activated, this, [this]() {
        auto *e = currentEditor();
        if (!e) {
            statusBar()->showMessage(tr("Open a file first"), 2500);
            return;
        }
        if (!e->hasSelectedText()) {
            statusBar()->showMessage(tr("Select code first, then press Ctrl+I"), 3000);
            return;
        }
        const QString sel  = e->selectedText();
        const QString path = e->filePath();
        const QString lang = e->language();
        // v0.1.110 — Ctrl+I uses the model the user selected in the AI dock
        // (not a hardcoded 3B default). Empty → InlineEditDialog falls back to
        // the OllamaClient default.
        const QString model = m_aiDockPanel ? m_aiDockPanel->currentModelName()
                                            : QString();
        auto *dlg = new InlineEditDialog(sel, path, lang, model, this);
        dlg->setAttribute(Qt::WA_DeleteOnClose);
        connect(dlg, &InlineEditDialog::applyRequested, this, [this](const QString &text) {
            if (auto *ed = currentEditor(); ed && ed->hasSelectedText()) {
                // v0.1.110 — group the AI rewrite as ONE undo action so a
                // single Ctrl+Z cleanly reverts the whole inline edit (the
                // "safe to try" contract), matching every other multi-step
                // edit in editor.cpp.
                ed->beginUndoAction();
                ed->replaceSelectedText(text);
                ed->endUndoAction();
            }
        });
        dlg->show();
    });
}

// ═══════════════════════════════════════
// Session persistence + crash recovery
// ═══════════════════════════════════════

// Marker liveness window: a live owner with a marker older than this is
// assumed to be PID reuse after a crash, not a concurrent restore.
static const qint64 kRestoringMarkerLiveWindowMs = 10 * 60 * 1000;

static bool notepatraPidAlive(qint64 pid) {
    if (pid <= 0) return false;
#ifdef Q_OS_WIN
    HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, (DWORD)pid);
    if (!h) return false;
    DWORD code = 0;
    const bool alive = GetExitCodeProcess(h, &code) && code == STILL_ACTIVE;
    CloseHandle(h);
    return alive;
#else
    return ::kill((pid_t)pid, 0) == 0 || errno == EPERM;
#endif
}

QString MainWindow::sessionFilePath() {
    // v0.1.96 — use the platform-conventional config dir from Config.
    // Linux: ~/.config/notepatra/session.json
    // macOS: ~/Library/Application Support/Notepatra/session.json
    // Windows: %APPDATA%\Notepatra\session.json
    return Config::appConfigDir() + QStringLiteral("/session.json");
}

QString MainWindow::recoveryDir() {
    return Config::appConfigDir() + QStringLiteral("/recovery");
}

void MainWindow::ensureJournals() {
    if (m_journals || m_standaloneNoSession || m_restoreSkippedLiveOwner) return;
    m_journals = new EditJournals(recoveryDir(), this);
    // What a journal restored without its session entry needs.
    m_journals->setMetaProvider([this](Editor *e) {
        QJsonObject meta;
        meta[QStringLiteral("path")] = e->filePath();
        const int i = m_tabs->indexOf(e);
        meta[QStringLiteral("tab")] =
            i >= 0 ? m_tabs->tabText(i).remove(QStringLiteral(" *")).remove(QStringLiteral(" [recovered]"))
                   : QString();
        meta[QStringLiteral("enc")] = e->encoding();
        meta[QStringLiteral("eol")] = e->eolModeName();
        return meta;
    });
    for (int i = 0; i < m_tabs->count(); ++i)
        if (Editor *e = m_tabs->editorAt(i)) attachJournal(e);
}

void MainWindow::attachJournal(Editor *e) {
    const JournalIdentity next = m_nextJournal;
    m_nextJournal = JournalIdentity();
    if (m_journals && e) m_journals->attach(e, next.id, next.generation, next.seq);
}

void MainWindow::restoreOrphanJournals(const QSet<QString> &claimed, qint64 sessionWriteMs) {
    if (!m_journals) return;
    const QString dir = recoveryDir();
    for (const QString &id : NpJournal::ids(dir)) {
        if (claimed.contains(id)) continue;
        // Not written since session.json was: a tab closed before that.
        if (sessionWriteMs >= 0 && NpJournal::newestWriteMs(dir, id) <= sessionWriteMs) {
            NpJournal::removeAll(dir, id);
            continue;
        }
        NpJournal::Recovered rec;
        if (!NpJournal::recover(dir, id, &rec)) {
            if (!rec.note.isEmpty())
                queueStartupNotice(
                    tr("Unsaved edits from the last session were not replayed: %1.").arg(rec.note));
            // Kept for a look by hand, never offered again.
            NpJournal::markAside(dir, QDateTime::currentMSecsSinceEpoch(), id);
            continue;
        }
        const QJsonObject meta = rec.header.meta;
        const QString path = meta.value(QStringLiteral("path")).toString();
        const QString tabName = meta.value(QStringLiteral("tab")).toString();
        const QString encoding = meta.value(QStringLiteral("enc")).toString();
        const QString eolName = meta.value(QStringLiteral("eol")).toString();
        const int open = path.isEmpty() ? -1 : tabIndexForPath(path);
        if (open >= 0) {
            // Restored as the file itself: the session was written before
            // its first edit. The edits go into that tab.
            Editor *ed = m_tabs->editorAt(open);
            if (ed && !ed->isModified()) {
                m_journals->reattach(ed, id, rec.maxGeneration + 1, rec.maxSeq + 1);
                Editor::ScopedBulkLoad bulk(ed);
                ed->loadText(rec.doc.constData(), rec.doc.size(), QString(), true);
            }
            continue;
        }
        m_nextJournal = {id, rec.maxGeneration + 1, rec.maxSeq + 1};
        Editor *e = nullptr;
        if (!path.isEmpty() && QFileInfo(path).isFile() && !encoding.isEmpty() &&
            !eolName.isEmpty())
            e = openFileWithText(path, rec.doc, encoding, eolName);
        if (!e) {
            e = newFile();
            if (e) {
                if (!eolName.isEmpty()) e->setEolModeByName(eolName, false);
                {
                    Editor::ScopedBulkLoad bulk(e);
                    e->loadText(rec.doc.constData(), rec.doc.size(), QString(), true);
                }
                if (!encoding.isEmpty()) e->setEncoding(encoding);
                const int idx = m_tabs->indexOf(e);
                if (idx >= 0 && !tabName.isEmpty()) m_tabs->setTabText(idx, tabName);
            }
        }
        m_nextJournal = JournalIdentity();
    }
}

void MainWindow::saveSessionOnAboutToQuit() {
    if (QCoreApplication *app = QCoreApplication::instance())
        connect(app, &QCoreApplication::aboutToQuit, this, [this]() { saveSession(true); });
}

void MainWindow::saveSession(bool closing) {
    if (m_standaloneNoSession) return;  // never clobber the primary's session.json
    // Never overwrite session.json before the deferred restore has run.
    if (!m_startupDone) return;
    // Live-owner skip (D8): another live instance is mid-restore and owns
    // session.json — writing here (autosave fires within ~5 s) clobbers the
    // very session it is restoring. Stay session-passive for our lifetime.
    if (m_restoreSkippedLiveOwner) return;
    if (m_journals) {
        m_journals->flush();
        // Quitting: every record on disk and synced before session.json
        // names the journals.
        if (closing) m_journals->waitForWriter(5000, false);
    }

    QJsonArray tabs;
    bool anyTextDirty = false;
    // A big buffer's first snapshot is still being written: session.json
    // waits for it (SessionSnapshots::committed() calls back here).
    bool snapshotPending = false;
    QVector<QPair<int, Editor*>> contentTabs;  // tabs[] index -> editor
    if (!m_snapshots) {
        m_snapshots = new SessionSnapshots(this);
        // Queued: never re-entered from inside saveSession(true).
        connect(m_snapshots, &SessionSnapshots::committed, this, [this]() { saveSession(); },
                Qt::QueuedConnection);
    }
    m_snapshots->setDirectory(recoveryDir());

    for (int i = 0; i < m_tabs->count(); i++) {
        auto *e = m_tabs->editorAt(i);
        if (!e) {
            // A Diagram tab holds unsaved .npd work exactly like an editor
            // does; it used to be skipped here, so it vanished on every quit.
            // "kind" tells restoreSession; a build without it restores the
            // entry as a plain editor tab holding the same text, so nothing is
            // lost either way. The source goes into the metadata itself (it
            // is small), so the fingerprint below sees every edit.
            auto *de = qobject_cast<DiagramEditor *>(m_tabs->widget(i));
            if (!de) continue;
            const QString dpath = de->filePath();
            const bool dmod = de->isModified();
            if (dpath.isEmpty() && !dmod) continue;   // untouched starter template
            QJsonObject tab;
            tab["kind"] = QStringLiteral("diagram");
            tab["path"] = dpath;
            tab["tabName"] = m_tabs->tabText(i);
            tab["line"] = 0;
            tab["col"] = 0;
            tab["active"] = (i == m_tabs->currentIndex());
            tab["modified"] = dmod;
            if (dmod) tab["unsavedContent"] = de->npdText();
            tabs.append(tab);
            continue;
        }

        const QString path = e->filePath();
        const bool modified = e->isModified();
        // Skip pristine empty untitled tabs — nothing to restore.
        // length()==0 replaces text().isEmpty() — O(1), no extraction.
        if (path.isEmpty() && !modified && e->length() == 0) continue;

        QJsonObject tab;
        tab["path"] = path;
        tab["tabName"] = m_tabs->tabText(i).remove(" *").remove(" [recovered]");
        int line, col;
        e->getCursorPosition(&line, &col);
        tab["line"] = line;
        tab["col"] = col;
        tab["active"] = (i == m_tabs->currentIndex());
        tab["modified"] = modified;
        // Unsaved content persists so the buffer survives
        // close → relaunch. Untitled tabs and modified file-backed tabs
        // store text; pristine file-backed tabs re-read from disk on restore.
        // Extraction is deferred until we know a write will happen.
        if (path.isEmpty() || modified) {
            // How to write the text back on restore without reading the
            // file first (it is replaced by the unsaved text anyway).
            tab["encoding"] = e->encoding();
            tab["eol"] = e->eolModeName();
            // The edit journal holds the text as it was a moment ago
            // (edit_journal.h); the copies below are the fallback.
            const QString journal = m_journals ? m_journals->idFor(e) : QString();
            if (!journal.isEmpty()) tab["journal"] = journal;
            if (e->length() > NpLargeDoc::kSessionInlineMaxBytes && !journal.isEmpty()) {
                // A big buffer: its journal alone (no copy of it here).
            } else if (e->length() > NpLargeDoc::kSessionInlineMaxBytes) {
                // Too big for JSON: a raw snapshot file, written off the GUI
                // thread when the text changed. The entry names the newest
                // one on disk.
                bool failed = false;
                const QJsonObject snap = m_snapshots->entryFor(e, closing, &failed);
                for (auto it = snap.begin(); it != snap.end(); ++it) tab[it.key()] = it.value();
                if (snap.isEmpty() && !failed) {
                    snapshotPending = true;
                } else if (snap.isEmpty()) {
                    // The snapshot could not be written: inline, as before.
                    anyTextDirty = anyTextDirty || e->sessionTextDirty();
                    contentTabs.append(qMakePair(tabs.size(), e));
                }
            } else {
                anyTextDirty = anyTextDirty || e->sessionTextDirty();
                contentTabs.append(qMakePair(tabs.size(), e));
            }
        }
        tabs.append(tab);
    }
    if (snapshotPending && !closing) return;

    QJsonObject session;
    session["tabs"] = tabs;
    session["windowX"] = x();
    session["windowY"] = y();
    session["windowW"] = width();
    session["windowH"] = height();
    session["maximized"] = isMaximized();

    // Cheap change detection: metadata fingerprint (no buffer text) + the
    // per-editor text-dirty flags. Idle app with a big modified buffer →
    // identical fingerprint, no dirty flag → zero work, zero disk write.
    // (Old code re-serialized every open buffer to disk every 5 s, forever.)
    const QByteArray metaBytes =
        QJsonDocument(session).toJson(QJsonDocument::Compact);
    if (!anyTextDirty && metaBytes == m_lastSessionMeta
        && QFileInfo::exists(sessionFilePath()))
        return;

    // Something changed — splice in the expensive buffer extractions.
    for (const auto &ct : contentTabs) {
        QJsonObject t = tabs[ct.first].toObject();
        t["unsavedContent"] = ct.second->text();
        tabs[ct.first] = t;
    }
    session["tabs"] = tabs;

    QDir().mkpath(QFileInfo(sessionFilePath()).path());
    // Atomic write — a uniquely named temp beside session.json, renamed over
    // it on commit, so a crash mid-write can never leave a truncated
    // session.json and a failed write leaves the previous one in place.
    // The temp is created exclusively: the old fixed `session.json.tmp` was
    // opened with Truncate, so a symlink planted there was followed and its
    // target overwritten with the session (which holds unsaved buffer text).
    // The rename replaces a symlink at session.json itself rather than
    // writing through it (QSaveFile would follow one).
    if (!NpAtomic::writeFileNoFollow(sessionFilePath(), QJsonDocument(session).toJson()))
        return;

    // Only after a successful rename — a failed write leaves the flags set
    // so the next tick retries.
    m_lastSessionMeta = metaBytes;
    for (int i = 0; i < m_tabs->count(); i++)
        if (auto *e = m_tabs->editorAt(i)) e->clearSessionTextDirty();
    // Snapshots the session no longer names (tab closed or saved) go now
    // that session.json no longer points at them.
    m_snapshots->dropUnreferenced(SessionSnapshots::namesIn(session));
}

void MainWindow::restoreSession() {
    // v0.1.96 — crash-safe restore.
    //
    // Pre-fix: a stale `.aws/config` entry in session.json caused a
    // Windows user's Notepatra to hang on every launch. session.json
    // never got rewritten — so the bad entry persisted across the
    // user killing the process via Task Manager, looping the hang.
    // Only a manual rename of session.json fixed it.
    //
    // Fix: write a `session.json.restoring` marker BEFORE doing any
    // restore work; delete it on success. On next launch, if the
    // marker still exists, the previous restore hung — move
    // session.json aside (preserving the data) and bail out without
    // restoring. User sees a deferred dialog ("Previous session
    // couldn't restore — your tabs are saved at …") AFTER the empty
    // editor is up, NOT during construction.
    // Belt-and-braces: the sole caller (runStartupNow) is already gated, but
    // this also guarantees a standalone window never creates the marker.
    if (m_standaloneNoSession) return;

    const QString sessionPath = sessionFilePath();
    const QString marker = sessionPath + QStringLiteral(".restoring");

    if (QFileInfo::exists(marker)) {
        QByteArray stage;
        { QFile mf(marker); if (mf.open(QIODevice::ReadOnly)) stage = mf.readAll(); }
        if (stage.startsWith("cliopen")) {
            // Previous hang was in the post-restore opens — session is fine.
            QFile::remove(marker);
        } else {
        // D8 — marker format: "<pid> <msecsSinceEpoch>" (legacy: stage tag
        // or msecs only — both parse as pid-unknown and take the stale path).
        qint64 ownerPid = -1, stampMs = -1;
        {
            const QList<QByteArray> parts = stage.trimmed().split(' ');
            if (parts.size() >= 2) {
                bool okP = false, okT = false;
                const qint64 p = parts.at(0).toLongLong(&okP);
                const qint64 t = parts.at(1).toLongLong(&okT);
                if (okP) ownerPid = p;
                if (okT) stampMs = t;
            }
        }
        const qint64 ageMs = stampMs > 0
            ? QDateTime::currentMSecsSinceEpoch() - stampMs : -1;
        if (ownerPid > 0
            && ownerPid != QCoreApplication::applicationPid()
            && notepatraPidAlive(ownerPid)
            && ageMs >= 0 && ageMs < kRestoringMarkerLiveWindowMs) {
            // Another live instance is restoring this session RIGHT NOW —
            // not a stale crash. Leave session.json and the marker alone
            // (the owner deletes it when its restore completes). The
            // pid != ours guard handles OS PID reuse handing us the crashed
            // owner's PID; the age window bounds reuse by unrelated processes.
            qWarning("notepatra: session restore skipped; instance %lld "
                     "is mid-restore", (long long)ownerPid);
            m_restoreSkippedLiveOwner = true;
            // Session-passive for our lifetime (saveSession no-ops; close
            // prompts per modified tab) — say so instead of failing silently.
            queueStartupNotice(tr("Another Notepatra window is restoring your "
                                  "saved session — this window opened separately "
                                  "and won't auto-save the session."));
            return;
        }
        // Previous restore was interrupted (likely a hang). Move
        // session.json aside so the next launch starts clean.
        const QString failedAside = sessionPath + QStringLiteral(".failed-%1")
                                        .arg(QDateTime::currentMSecsSinceEpoch());
        QFile::rename(sessionPath, failedAside);
        // Its tabs' edit journals stay beside it, but are not replayed.
        NpJournal::markAside(recoveryDir(), QDateTime::currentMSecsSinceEpoch());
        QFile::remove(marker);
        // D5 — joins the startup-notice queue: surfaces non-modally after
        // first show instead of racing show() with a deferred exec().
        queueStartupNotice(tr("The previous Notepatra session didn't finish restoring — likely a file "
                              "in your tab list hung on open.\nYour tab list is preserved at:\n%1\n"
                              "To retry, remove the problematic entry from that file, then rename it "
                              "back to session.json.").arg(QDir::toNativeSeparators(failedAside)));
        return;
        }
    }

    QFile f(sessionPath);
    QJsonDocument doc;
    if (f.open(QIODevice::ReadOnly)) {
        doc = QJsonDocument::fromJson(f.readAll());
        f.close();
    }
    if (doc.isNull()) {
        // No session to restore, but edit journals of tabs made before the
        // first one was written (a crash in the first seconds) come back.
        ensureJournals();
        m_restoringSession = true;
        restoreOrphanJournals(QSet<QString>(), -1);
        m_restoringSession = false;
        return;
    }
    QJsonObject session = doc.object();
    const qint64 sessionWriteMs = QFileInfo(sessionPath).lastModified().toMSecsSinceEpoch();

    // Drop the marker — if the restore loop below hangs, this file
    // persists and the next launch will hit the bail-out path above.
    // Format "<pid> <ms>" lets that launch tell a live concurrent restore
    // from a dead one (D8).
    {
        QFile m(marker);
        if (m.open(QIODevice::WriteOnly)) {
            m.write(QByteArray::number(
                        (qint64)QCoreApplication::applicationPid())
                    + ' '
                    + QByteArray::number(QDateTime::currentMSecsSinceEpoch()));
            m.close();
        }
    }

    // Restore window geometry. v0.1.94 — clamp to currently-connected
    // screens so a session captured on a disconnected monitor doesn't
    // restore the window off-screen.
    if (session.contains("windowW")) {
        int sw = session["windowW"].toInt();
        int sh = session["windowH"].toInt();
        if (sw > 100 && sh > 100) {
            // v0.1.100 — center on the saved SIZE (see centeredWindowRect):
            // restoring frame-coord x/y via setGeometry walked the title bar
            // off the top of the screen on Windows on every launch.
            setGeometry(centeredWindowRect(sw, sh));
        }
    }
    if (session["maximized"].toBool()) {
        showMaximized();
    }

    // Restore tabs
    QJsonArray tabs = session["tabs"].toArray();
    int activeIdx = 0;
    if (!m_snapshots) {
        m_snapshots = new SessionSnapshots(this);
        // Queued: never re-entered from inside saveSession(true).
        connect(m_snapshots, &SessionSnapshots::committed, this, [this]() { saveSession(); },
                Qt::QueuedConnection);
    }
    m_snapshots->setDirectory(recoveryDir());
    ensureJournals();
    m_restoringSession = true;
    QSet<QString> claimedJournals;

    for (int i = 0; i < tabs.size(); i++) {
        m_nextJournal = JournalIdentity();
        QJsonObject tab = tabs[i].toObject();
        QString path = tab["path"].toString();
        // Unsaved text: its edit journal (the newest), else in the entry
        // itself, or (a big buffer) in a raw snapshot file it names
        // (session_snapshot.h).
        const QString journalId = tab["journal"].toString();
        NpJournal::Recovered recovered;
        const bool hasJournal = !journalId.isEmpty() && m_journals &&
                                NpJournal::recover(recoveryDir(), journalId, &recovered);
        if (!journalId.isEmpty()) claimedJournals.insert(journalId);
        if (hasJournal)
            m_nextJournal = {journalId, recovered.maxGeneration + 1, recovered.maxSeq + 1};
        else if (!journalId.isEmpty() && m_journals) {
            if (!recovered.note.isEmpty())
                queueStartupNotice(tr("The latest edits of tab \"%1\" were not replayed: %2.")
                                       .arg(tab["tabName"].toString(), recovered.note));
            NpJournal::markAside(recoveryDir(), QDateTime::currentMSecsSinceEpoch(), journalId);
        }
        const QString snapName = hasJournal ? QString() : tab["unsavedFile"].toString();
        QByteArray snapBytes;
        const bool hasSnapshot =
            !snapName.isEmpty() && SessionSnapshots::read(recoveryDir(), snapName, &snapBytes);
        if (!snapName.isEmpty() && !hasSnapshot)
            queueStartupNotice(tr("The unsaved text of tab \"%1\" could not be restored: its "
                                  "recovery file is missing.")
                                   .arg(tab["tabName"].toString()));
        const bool hasUnsaved = hasJournal || tab.contains("unsavedContent") || hasSnapshot;
        const QString unsavedContent = tab["unsavedContent"].toString();
        const bool wasModified = tab["modified"].toBool();
        const QString tabName = tab["tabName"].toString();
        const QString encoding = tab["encoding"].toString();
        const QString eolName = tab["eol"].toString();
        // The unsaved text as UTF-8 bytes, into a tab, counted as modified.
        auto unsavedUtf8 = [&]() {
            if (hasJournal) return recovered.doc;
            return hasSnapshot ? snapBytes : unsavedContent.toUtf8();
        };
        auto fillUnsaved = [&](Editor *ed) {
            const QByteArray bytes = unsavedUtf8();
            Editor::ScopedBulkLoad bulk(ed);
            ed->loadText(bytes.constData(), bytes.size(), QString(), true);
        };

        if (tab["kind"].toString() == QLatin1String("diagram")) {
            // Same rules as an editor tab: unsaved text comes back as it was
            // (a vanished file leaves it untitled); a pristine file-backed
            // diagram is re-read from disk; a pristine one whose file is gone
            // is reported, not silently dropped.
            QString text = unsavedContent;
            const bool fileExists = !path.isEmpty() && QFileInfo(path).isFile();
            if (!hasUnsaved) {
                QFile df(path);
                if (!fileExists || !df.open(QIODevice::ReadOnly | QIODevice::Text)) {
                    if (!path.isEmpty())
                        queueStartupNotice(
                            (fileExists ? tr("Session tab dropped — file could not be "
                                             "read: %1")
                                        : tr("Session tab dropped — file no longer "
                                             "exists: %1"))
                                .arg(QDir::toNativeSeparators(path)));
                    continue;
                }
                text = QString::fromUtf8(df.readAll());
            }
            const int di = newDiagramTab(QString(), QString());
            auto *de = qobject_cast<DiagramEditor *>(m_tabs->widget(di));
            if (!de) continue;
            de->restoreDocument(text, fileExists ? path : QString(), hasUnsaved);
            if (!tabName.isEmpty()) m_tabs->setTabText(di, tabName);
            if (tab["active"].toBool()) activeIdx = di;
            continue;
        }

        Editor *e = nullptr;
        // v0.1.104 — openFile() does NOT always append a tab: it early-returns
        // without adding one when the file is unreadable (perms/replaced-by-dir
        // → loadFile fails) or is already open in an earlier-restored tab. In
        // those cases editorAt(count()-1) would alias the PREVIOUS restored
        // editor; the modified branch then overwrote that prior tab's buffer
        // and a later Save clobbered the wrong file. Capture the count before
        // the call and only reuse the appended editor if the count grew.
        if (!path.isEmpty() && QFileInfo(path).exists() && !wasModified) {
            // Pristine file-backed tab — re-read from disk.
            const int before = m_tabs->count();
            openFile(path);
            if (m_tabs->count() > before)
                e = m_tabs->editorAt(m_tabs->count() - 1);
        } else if (!path.isEmpty() && QFileInfo(path).exists() && wasModified && hasUnsaved) {
            // Modified file-backed tab. With the encoding and line endings
            // saved alongside, the unsaved text goes straight into a tab
            // bound to the file, which is never read (it used to be loaded
            // and then replaced: twice the work). An older session.json
            // without them still opens the file first for that.
            const int before = m_tabs->count();
            if (!encoding.isEmpty() && !eolName.isEmpty()) {
                e = openFileWithText(path, unsavedUtf8(), encoding, eolName);
            } else {
                openFile(path);
                if (m_tabs->count() > before) {
                    e = m_tabs->editorAt(m_tabs->count() - 1);
                    if (e) fillUnsaved(e);
                }
            }
            if (e) {
                if (hasSnapshot) m_snapshots->adopt(e, snapName, snapBytes.size());
            } else {
                // openFile() appended nothing (unreadable file, or already
                // open). Do NOT touch any existing tab — preserve the unsaved
                // buffer in a fresh untitled tab instead so a later Save can't
                // clobber the wrong file.
                e = newFile();
                if (e) {
                    fillUnsaved(e);
                    if (hasSnapshot) m_snapshots->adopt(e, snapName, snapBytes.size());
                    if (!tabName.isEmpty()) {
                        int idx = m_tabs->indexOf(e);
                        if (idx >= 0) m_tabs->setTabText(idx, tabName);
                    }
                }
            }
        } else if (hasUnsaved) {
            // Untitled tab or file-no-longer-exists — recreate as new buffer.
            e = newFile();
            if (e) {
                if (!eolName.isEmpty()) e->setEolModeByName(eolName, false);
                fillUnsaved(e);
                if (!encoding.isEmpty()) e->setEncoding(encoding);
                if (hasSnapshot) m_snapshots->adopt(e, snapName, snapBytes.size());
                if (!tabName.isEmpty()) {
                    int idx = m_tabs->indexOf(e);
                    if (idx >= 0) m_tabs->setTabText(idx, tabName);
                }
            }
        } else if (!path.isEmpty() && QFileInfo(path).exists() && wasModified) {
            // Its unsaved text is gone (notice queued above): the file as
            // it is on disk, rather than nothing.
            const int before = m_tabs->count();
            openFile(path);
            if (m_tabs->count() > before) e = m_tabs->editorAt(m_tabs->count() - 1);
        } else {
            // Pristine tab whose file vanished since the session was saved —
            // surface it instead of silently dropping the tab.
            if (!path.isEmpty())
                queueStartupNotice(tr("Session tab dropped — file no longer "
                                      "exists: %1")
                                       .arg(QDir::toNativeSeparators(path)));
            continue;
        }

        if (e) {
            e->setCursorPosition(tab["line"].toInt(), tab["col"].toInt());
        }
        // Only honour this entry's "active" flag if we actually materialised a
        // tab for it — otherwise (skipped unreadable pristine tab) leave the
        // active index pointing at a real, correctly-mapped tab.
        if (e && tab["active"].toBool()) {
            int idx = m_tabs->indexOf(e);
            if (idx >= 0) activeIdx = idx;
        }
    }

    m_nextJournal = JournalIdentity();
    restoreOrphanJournals(claimedJournals, sessionWriteMs);
    m_restoringSession = false;
    // openFile() left the recent-files list unsaved during the restore.
    Config::instance().save();
    updateRecentMenu();

    // Snapshot files no session refers to (a crash after their tab closed)
    // go; those of a session moved aside as .failed-* stay with it.
    QSet<QString> keep = SessionSnapshots::namesIn(session);
    const QFileInfo sessionInfo(sessionPath);
    for (const QFileInfo &aside : sessionInfo.dir().entryInfoList(
             {sessionInfo.fileName() + QStringLiteral(".failed-*")}, QDir::Files)) {
        QFile af(aside.absoluteFilePath());
        if (af.open(QIODevice::ReadOnly))
            keep += SessionSnapshots::namesIn(QJsonDocument::fromJson(af.readAll()).object());
    }
    SessionSnapshots::sweepOrphans(recoveryDir(), keep);

    if (m_tabs->count() > 1) {
        // Remove the initial empty "new 1" tab if we restored files
        auto *first = m_tabs->editorAt(0);
        if (first && first->filePath().isEmpty() && !first->isModified()
            && first->length() == 0) {
            m_tabs->removeTab(0);
            if (activeIdx > 0) activeIdx--;
        }
    }

    m_tabs->setCurrentIndex(activeIdx);
    // Marker is removed by runStartupNow() after the deferred opens complete.
}

void MainWindow::setStartupActions(const QStringList &files, int gotoLine) {
    m_startupFiles = files;
    m_startupGotoLine = gotoLine;
}

void MainWindow::runStartupNow() {
    if (m_startupDone) return;

    if (!m_standaloneNoSession) {
        // session.json IS the recovery mechanism (full unsaved-buffer
        // content on every autosave tick); restoring it needs no prompt.
        restoreSession();
        ensureJournals();  // also when there was no session to restore
        // Legacy recovery_*.txt residue from pre-v0.1.96 builds — nothing
        // writes these anymore (autoSaveRecovery is gone). .crash_flag is
        // owned by main(): surfaced on the statusbar post-show, THEN
        // cleared — the old code here wiped it silently before anyone saw it.
        QDir recovDir(recoveryDir());
        for (const QString &rf : recovDir.entryList({"recovery_*"}, QDir::Files))
            QFile::remove(recoveryDir() + "/" + rf);
    }

    // Marker now also covers the deferred CLI opens (kill-retry trap); stage
    // "cliopen" tells the next launch the session itself restored fine.
    // Queued remote opens run from their own flushed slot AFTER the marker is
    // removed — by then session.json is known-good and needs no protection.
    // Standalone windows never touch the marker — it belongs to the primary.
    // Live-owner skip: the marker belongs to ANOTHER live instance mid-restore;
    // neither overwrite nor remove it (the owner clears it itself).
    const QString marker = sessionFilePath() + QStringLiteral(".restoring");
    const bool markerIsOurs = !m_standaloneNoSession && !m_restoreSkippedLiveOwner;
    if (markerIsOurs && !m_startupFiles.isEmpty()) {
        QFile m(marker);
        if (m.open(QIODevice::WriteOnly)) m.write("cliopen");
    }

    const QStringList files = m_startupFiles;
    m_startupFiles.clear();
    for (const QString &path : files) openFile(path);
    if (m_startupGotoLine > 0) {
        // --help promises "the first file"; openFile leaves the LAST opened
        // tab active, so re-resolve the first by path. If the first file
        // failed to open (notice already queued), don't jump an unrelated
        // surviving tab to that line.
        if (!files.isEmpty()) {
            const int idx =
                tabIndexForPath(QFileInfo(files.first()).absoluteFilePath());
            if (idx >= 0) {
                m_tabs->setCurrentIndex(idx);
                if (auto *e = m_tabs->editorAt(idx))
                    e->gotoLine(m_startupGotoLine);
            }
        } else if (auto *e = currentEditor()) {
            e->gotoLine(m_startupGotoLine);
        }
    }

    m_startupDone = true;
    scheduleRemoteOpenFlush();

    // Phonetic typing comes back on only if it was on at the last quit
    // (window-wide mode; in automatic mode each field starts by its rule).
    if (!m_standaloneNoSession && !typingAutoActive() && Config::instance().typingOn)
        setTypingEnabled(true);

    // Clears BOTH marker stages (restoreSession's "<pid> <ms>" and the
    // "cliopen" overwrite above). Standalone windows and live-owner skips
    // never touch it — it belongs to the primary / the live owner.
    if (markerIsOurs) QFile::remove(marker);

    // Also replaces "Restoring session..." when a tool tab is current.
    updateStatusBar();
    updateTitle();
}

// ═══════════════════════════════════════
// File change watcher — detect external edits
// ═══════════════════════════════════════

void MainWindow::queueStartupNotice(const QString &msg) {
    if (msg.isEmpty()) return;
    m_startupNotices.append(msg);
    if (m_everShown && !m_startupNoticeFlushScheduled) {
        m_startupNoticeFlushScheduled = true;
        QTimer::singleShot(0, this, &MainWindow::flushStartupNotices);
    }
}

void MainWindow::flushStartupNotices() {
    m_startupNoticeFlushScheduled = false;
    if (m_startupNotices.isEmpty()) return;
    QStringList items = m_startupNotices;
    m_startupNotices.clear();
    const int extra = items.size() - 10;
    if (extra > 0) { items = items.mid(0, 10); items.append(tr("…and %1 more").arg(extra)); }
    // Title stays generic: besides open failures, main() routes the crash-
    // recovery and standalone-fallback notices through this queue too.
    auto *box = new QMessageBox(QMessageBox::Warning, tr("Notepatra — startup notices"),
                                items.join(QStringLiteral("\n\n")), QMessageBox::Ok, this);
    box->setAttribute(Qt::WA_DeleteOnClose);
    box->setModal(false);
    box->show();   // never exec() — non-blocking by contract
}

void MainWindow::showEvent(QShowEvent *event) {
    QMainWindow::showEvent(event);
    if (m_everShown) return;
    m_everShown = true;
    // Restore the Preview pane once the splitter has a real width (it is 0 in the ctor).
    QTimer::singleShot(0, this, [this]() {
        const Config &cfg = Config::instance();
        if (!cfg.previewPaneVisible || !m_previewAct || !m_editorSplit || m_previewAct->isChecked()) return;
        const QList<int> sizes = cfg.previewPaneSizes;
        m_previewAct->setChecked(true);
        if (sizes.size() == 2 && sizes.at(0) > 0 && sizes.at(1) > 0) m_editorSplit->setSizes(sizes);
        rememberPreviewPaneState();
    });
    if (!m_startupNotices.isEmpty() && !m_startupNoticeFlushScheduled) {
        m_startupNoticeFlushScheduled = true;
        QTimer::singleShot(0, this, &MainWindow::flushStartupNotices);
    }
    if (!m_deferredFileChangePaths.isEmpty()) {
        const QStringList deferred = m_deferredFileChangePaths.values();
        m_deferredFileChangePaths.clear();
        for (const QString &p : deferred)
            QTimer::singleShot(0, this, [this, p]() { onWatchedFileChanged(p); });
    }
}

void MainWindow::rememberPreviewPaneState() {
    if (m_standaloneNoSession || !m_previewPane || !m_editorSplit || !m_previewAct) return;
    Config &cfg = Config::instance();
    cfg.previewPaneVisible = m_previewAct->isChecked();
    const QList<int> sizes = m_editorSplit->sizes();
    if (m_previewPane->isVisible() && sizes.size() == 2 && sizes.at(0) > 0 && sizes.at(1) > 0)
        cfg.previewPaneSizes = sizes;
}

// With the "System" theme, probe the OS again and re-apply when its
// light/dark preference changed. Runs on events that can follow an OS switch
// (Qt's theme/palette change, the window becoming active), never while our
// own theme is being applied. Qt's ThemeChange probes at once. Activation and
// palette changes, at most once every 3 s, probe on a worker thread: the
// probe starts gsettings (up to 2 x 500 ms) or `defaults` (up to 800 ms),
// and the window must not freeze each time it is clicked into.
void MainWindow::followSystemTheme(bool force) {
    if (m_applyingTheme) return;
    if (Config::instance().theme.compare("System", Qt::CaseInsensitive) != 0) return;
    if (force) {
        m_systemThemeChecked.start();
        const QString before = systemThemeCache().valid ? systemThemeCache().value : QString();
        const QString now = refreshSystemTheme();
        if (now != before) applyThemeToAll(resolveTheme("System"));
        return;
    }
    if (!qgetenv("NOTEPATRA_THEME").isEmpty()) return;  // pinned: nothing to follow
    if (m_systemThemeProbing) return;
    if (m_systemThemeChecked.isValid() && m_systemThemeChecked.elapsed() < 3000) return;
    m_systemThemeChecked.start();
    m_systemThemeProbing = true;
    QString (*const probe)() = systemThemeCache().probe;
    const unsigned startedAt = systemThemeCache().generation;
    auto *watcher = new QFutureWatcher<QString>(this);
    connect(watcher, &QFutureWatcher<QString>::finished, this, [this, watcher, startedAt]() {
        watcher->deleteLater();
        m_systemThemeProbing = false;
        const QString now = watcher->result();
        const SystemThemeCache &cache = systemThemeCache();
        const QString before = cache.valid ? cache.value : QString();
        // Outdated if a ThemeChange or the menu probed while this ran.
        if (!storeSystemTheme(now, startedAt)) return;
        if (now != before && !m_applyingTheme
            && Config::instance().theme.compare("System", Qt::CaseInsensitive) == 0)
            applyThemeToAll(resolveTheme("System"));
    });
    watcher->setFuture(QtConcurrent::run(probe));
}

void MainWindow::applyUiLanguage(const QString &code) {
    const QString wanted = code.isEmpty() ? UiLanguage::englishCode() : code;
    const QString numerals = Config::instance().uiNumerals;
    if (wanted == UiLanguage::inEffect() &&
        npNativeDigitsWanted(wanted, numerals) == npNativeDigitsActive())
        return;
    UiRetranslate::switchTo(wanted, numerals);
}

// The texts this window computes from its state, rebuilt in the language now
// in effect (QEvent::LanguageChange; every fixed tr() text is replaced by
// UiRetranslate). A new interface language also brings its keyboard layout
// and typing language, unless one was chosen since (Preferences clears them).
void MainWindow::retranslateComputedTexts() {
    const QString language = UiLanguage::inEffect();
    const bool languageChanged = language != m_uiLanguageShown;
    m_uiLanguageShown = language;
    if (languageChanged && m_vkb && Config::instance().vkbLayout.isEmpty())
        m_vkb->setLayoutForLanguage(language);
    applyTypingSettings();  // the typing language follows the interface language
    updateStatusBar();
    updateTitle();
}

void MainWindow::changeEvent(QEvent *event) {
    QMainWindow::changeEvent(event);
    switch (event->type()) {
    case QEvent::LanguageChange:
        retranslateComputedTexts();
        return;
    case QEvent::ThemeChange:
        followSystemTheme(true);
        return;
    case QEvent::PaletteChange:  // also follows our own applyThemeToAll: throttled
        followSystemTheme(false);
        return;
    case QEvent::ActivationChange:
        if (isActiveWindow()) followSystemTheme(false);
        return;
    default:
        break;
    }
    if (event->type() != QEvent::WindowStateChange) return;
    if (isMinimized()) return;
    drainDeferredFileChanges();
}

void MainWindow::setupFileWatcher() {
    m_fileWatcher = new QFileSystemWatcher(this);
    connect(m_fileWatcher, &QFileSystemWatcher::fileChanged,
            this, &MainWindow::onWatchedFileChanged);
}

void MainWindow::onWatchedFileChanged(const QString &path) {
    // Before any deferral: an unsaved journal based on the file must stop
    // relying on it now, whatever the prompt below decides later.
    if (m_journals) m_journals->fileChanged(path);
    // Never-shown or minimized → defer until first show / un-minimize.
    if (!m_everShown || isMinimized()) {
        m_deferredFileChangePaths.insert(path);
        if (QFileInfo::exists(path)) m_fileWatcher->addPath(path);
        return;
    }
    // ANY prompt up (same path or not) → defer; processed after it closes.
    // Without this, a fileChanged for a DIFFERENT path delivered into the
    // open prompt's nested event loop stacked a second modal on top.
    if (m_anyFileChangePromptOpen) {
        m_deferredFileChangePaths.insert(path);
        if (QFileInfo::exists(path)) m_fileWatcher->addPath(path);
        return;
    }
    // Prompt already up for this path → coalesce; the post-dialog re-stat
    // absorbs whatever changed while it was open.
    if (m_fileChangePromptOpen.contains(path)) {
        if (QFileInfo::exists(path)) m_fileWatcher->addPath(path);
        return;
    }
    // Debounce: at most one prompt per path per 1500 ms; re-check later,
    // never drop.
    const qint64 now = QDateTime::currentMSecsSinceEpoch();
    const qint64 closed = m_fileChangePromptClosedMs.value(path, 0);
    if (closed && now - closed < 1500) {
        if (QFileInfo::exists(path)) m_fileWatcher->addPath(path);
        if (!m_fileChangeRecheckPending.contains(path)) {
            m_fileChangeRecheckPending.insert(path);
            QTimer::singleShot(int(1500 - (now - closed)) + 50, this, [this, path]() {
                m_fileChangeRecheckPending.remove(path);
                onWatchedFileChanged(path);
            });
        }
        return;
    }
    // The Git tool may be writing this file right now: decide once it is done.
    if (tabIndexForPath(path) < 0)
        m_gitChangeSeen.remove(path);
    else if (waitForGitAction(path))
        return;
    const bool ownGit = changedByOwnGitAction(path);
    for (int i = 0; i < m_tabs->count(); i++) {
        auto *e = m_tabs->editorAt(i);
        if (!e || e->filePath() != path) continue;

        QFileInfo fi(path);
        if (!fi.exists() && !m_fileGoneRechecked.contains(path)) {
            // git and many save tools replace a file by delete + create: look
            // again shortly instead of calling it deleted mid-replace.
            m_fileGoneRechecked.insert(path);
            QTimer::singleShot(400, this, [this, path]() {
                if (QFileInfo::exists(path)) m_fileWatcher->addPath(path);
                onWatchedFileChanged(path);
                m_fileGoneRechecked.remove(path);
            });
            return;
        }
        if (!fi.exists()) {
            // File was deleted; by the Git tool's own action, the user stays
            // in the Git tab while answering.
            if (!ownGit) m_tabs->setCurrentIndex(i);
            m_fileChangePromptOpen.insert(path);
            m_anyFileChangePromptOpen = true;
            const QString name = QFileInfo(path).fileName();
            auto result = QMessageBox::warning(this, tr("File Deleted"),
                ownGit ? tr("The Git action took \"%1\" out of the folder.\n\n"
                            "Keep this file in editor?").arg(name)
                       : tr("The file \"%1\" has been deleted by another program.\n\n"
                            "Keep this file in editor?").arg(name),
                QMessageBox::Yes | QMessageBox::No);
            m_fileChangePromptOpen.remove(path);
            m_fileChangePromptClosedMs[path] = QDateTime::currentMSecsSinceEpoch();
            if (result == QMessageBox::No) {
                // Re-resolve: the prompt's nested event loop may have
                // reordered or removed tabs — i and e can be stale.
                const int idx = tabIndexForPath(path);
                if (idx >= 0) {
                    auto *cur = m_tabs->editorAt(idx);
                    if (cur && m_journals) m_journals->discard(cur);
                    m_tabs->removeTab(idx);
                    delete cur;
                    if (m_tabs->count() == 0) newFile();
                }
            }
            // Gate stays up through the mutation above — cleared only when
            // this dispatch is fully done, so drained re-dispatches (and any
            // modal an inner call opens) see settled tab state.
            m_anyFileChangePromptOpen = false;
            drainDeferredFileChanges();
            return;
        }

        // File was modified — check if content actually changed
        QDateTime newTime = fi.lastModified();
        if (m_fileTimestamps.contains(path) && newTime == m_fileTimestamps[path])
            return;  // same timestamp, ignore

        if (ownGit && !e->isModified()) {
            // The Git tool changed a file the user has not edited: show the
            // new text, no question, cursor and bookmarks where they were.
            m_fileTimestamps[path] = newTime;
            m_fileWatcher->addPath(path);
            m_anyFileChangePromptOpen = true;  // loadFile can ask (large file)
            if (reloadKeepingPlace(e, path)) {
                const int idx = tabIndexForPath(path);
                if (idx >= 0) updateTabTitle(idx);
            }
            m_fileTimestamps[path] = QFileInfo(path).lastModified();
            m_anyFileChangePromptOpen = false;
            drainDeferredFileChanges();
            return;
        }
        if (!ownGit) m_tabs->setCurrentIndex(i);
        m_fileChangePromptOpen.insert(path);
        m_anyFileChangePromptOpen = true;
        const QString name = QFileInfo(path).fileName();
        auto result = QMessageBox::question(this, tr("File Changed"),
            ownGit ? tr("The Git action changed \"%1\", and its tab has changes you have "
                        "not saved.\n\n"
                        "Do you want to reload it?\n\n"
                        "  Yes = Reload from disk (lose your changes)\n"
                        "  No = Keep your version").arg(name)
                   : tr("The file \"%1\" has been modified by another program.\n\n"
                        "Do you want to reload it?\n\n"
                        "  Yes = Reload from disk (lose your changes)\n"
                        "  No = Keep your version").arg(name),
            QMessageBox::Yes | QMessageBox::No);
        m_fileChangePromptOpen.remove(path);
        m_fileChangePromptClosedMs[path] = QDateTime::currentMSecsSinceEpoch();

        // Re-stat AFTER the dialog: changes made while it was up are
        // absorbed by this one prompt instead of stacking another.
        const QFileInfo post(path);
        // Re-resolve by path — i and e can be stale after the nested loop.
        int idx = tabIndexForPath(path);
        if (result == QMessageBox::Yes && idx >= 0) {
            if (auto *cur = m_tabs->editorAt(idx)) {
                // loadFile can modal (large-file confirm, load-error) — the
                // gate is deliberately still up so nothing stacks on it.
                cur->loadFile(path);
                idx = tabIndexForPath(path);  // its nested loop can shift tabs
                if (idx >= 0) updateTabTitle(idx);
            }
        }
        m_fileTimestamps[path] = post.lastModified();

        // Re-add to watcher (Qt removes it after signal)
        m_fileWatcher->addPath(path);
        // Gate cleared only now — clearing before the reload let deferred
        // changes re-dispatch into loadFile's own modal and stack.
        m_anyFileChangePromptOpen = false;
        drainDeferredFileChanges();
        return;
    }
}

int MainWindow::tabIndexForPath(const QString &path) const {
    for (int i = 0; i < m_tabs->count(); i++) {
        auto *e = m_tabs->editorAt(i);
        if (e && e->filePath() == path) return i;
    }
    return -1;
}

void MainWindow::drainDeferredFileChanges() {
    if (m_deferredFileChangePaths.isEmpty()) return;
    const QStringList deferred = m_deferredFileChangePaths.values();
    m_deferredFileChangePaths.clear();
    for (const QString &p : deferred)
        QTimer::singleShot(0, this, [this, p]() { onWatchedFileChanged(p); });
}

void MainWindow::checkFileChanges() {
    // Called periodically to catch any missed changes
    for (int i = 0; i < m_tabs->count(); i++) {
        auto *e = m_tabs->editorAt(i);
        if (!e || e->filePath().isEmpty()) continue;

        QFileInfo fi(e->filePath());
        if (!fi.exists()) continue;

        QDateTime newTime = fi.lastModified();
        if (m_fileTimestamps.contains(e->filePath()) && newTime != m_fileTimestamps[e->filePath()]) {
            // Trigger the watcher manually
            m_fileWatcher->removePath(e->filePath());
            m_fileWatcher->addPath(e->filePath());
        }
    }
}

void MainWindow::closeEvent(QCloseEvent *event) {
    // Session persistence: app close NEVER prompts. All open tabs —
    // including unsaved buffers and untitled tabs — are serialised to
    // session.json so they reappear verbatim on next launch (with their
    // modified flag intact). The Save / Discard / Cancel dialog is reserved
    // for *individual* tab close (the X on a tab), where the user has
    // explicitly chosen to dismiss one buffer. See closeTab() for that path.
    //
    // EXCEPT when this window has no session backing (saveSession() no-ops):
    // --new / hung-primary-fallback standalone windows, and live-owner
    // restore-skip windows (another live instance owns session.json). There
    // the prompt-less contract would silently discard unsaved buffers —
    // route each modified tab through Save / Discard / Cancel instead.
    const bool sessionless = m_standaloneNoSession || m_restoreSkippedLiveOwner;
    if (sessionless) {
        for (int i = m_tabs->count() - 1; i >= 0; i--) {
            QWidget *w = m_tabs->widget(i);
            auto *e = m_tabs->editorAt(i);
            auto *de = qobject_cast<DiagramEditor *>(w);
            if (!NpTypingFlush::modifiedAfterFlush(e) && !(de && de->isModified())) continue;
            m_tabs->setCurrentIndex(i);
            QPointer<QWidget> alive(w);
            closeTab(i);
            if (alive) {   // Cancel (or a failed save) kept the tab open
                event->ignore();
                return;
            }
        }
    }

    // Save session including unsaved buffers and untitled tabs (big ones
    // written now, not by the background writer).
    saveSession(true);   // no-ops in both session-less modes
    if (m_vkb && m_vkb->isOpen()) m_vkb->saveState();
    if (!m_standaloneNoSession) {
        rememberPreviewPaneState();
        if (!typingAutoActive()) Config::instance().typingOn = typingEnabled();
        Config::instance().save();
    }

    // Session-less windows must not destroy the owner's crash evidence.
    if (!sessionless) {
        // Remove crash flag (clean exit) so next launch knows this was tidy.
        QFile::remove(recoveryDir() + "/.crash_flag");

        // Clean per-tab recovery files — session.json carries unsaved state.
        QDir recovDir(recoveryDir());
        for (const QString &rf : recovDir.entryList({"recovery_*"}, QDir::Files)) {
            QFile::remove(recoveryDir() + "/" + rf);
        }
    }

    event->accept();
}

// ═══════════════════════════════════════
// Drag and drop — open files by dragging onto window
// ═══════════════════════════════════════

void MainWindow::dragEnterEvent(QDragEnterEvent *event) {
    if (event->mimeData()->hasUrls()) event->acceptProposedAction();
}

void MainWindow::dropEvent(QDropEvent *event) {
    for (const QUrl &url : event->mimeData()->urls()) {
        if (!url.isLocalFile()) continue;
        const QString path = url.toLocalFile();
        // A dropped DIRECTORY opens as the workspace, matching what the Coding
        // Mode refusal has always told users to do ("drag a folder onto the
        // window"). Until v0.1.125 that instruction was false: every drop went
        // to openFile(), which rejects a directory — and the refusal only became
        // reachable in this release, so the advice had never been exercised.
        if (QFileInfo(path).isDir()) {
            if (m_explorer) {
                Config::instance().noteLastDir(path);
                m_explorer->setRoot(path);
            }
            continue;
        }
        openFile(path);
    }
}

// ═══════════════════════════════════════
// Recent files menu
// ═══════════════════════════════════════

void MainWindow::updateRecentMenu() {
    if (!m_recentMenu) return;
    m_recentMenu->clear();
    auto &cfg = Config::instance();
    for (int i = 0; i < cfg.recentFiles.size(); i++) {
        const QString &path = cfg.recentFiles[i];
        m_recentMenu->addAction(QString("&%1: %2").arg(i + 1).arg(QDir::toNativeSeparators(path)), this, [this, path]() {
            openFile(path);
        });
    }
    if (!cfg.recentFiles.isEmpty()) {
        m_recentMenu->addSeparator();
        m_recentMenu->addAction(tr("Clear Recent Files"), this, [this]() {
            Config::instance().recentFiles.clear();
            Config::instance().save();
            updateRecentMenu();
        });
    }
}

// ═══════════════════════════════════════
// Apply theme to entire application
// ═══════════════════════════════════════

void MainWindow::applyThemeToAll(const Theme &t) {
    // Our own palette changes must not look like an OS switch.
    const bool wasApplying = m_applyingTheme;
    m_applyingTheme = true;
    struct Restore {
        bool &flag;
        bool old;
        ~Restore() { flag = old; }
    } restore{m_applyingTheme, wasApplying};
    // Editor tabs
    if (m_tabs) for (int i = 0; i < m_tabs->count(); i++) {
        auto *ed = m_tabs->editorAt(i);
        if (ed) ed->applyTheme(t.name);
    }

    for (QsciScintilla *sci : findChildren<QsciScintilla *>()) {
        if (!sci) continue;
        sci->setPaper(t.editorBg);
        sci->setColor(t.editorFg);
        sci->setCaretLineBackgroundColor(t.caretLine);
        sci->setCaretForegroundColor(t.caret);
        sci->setSelectionBackgroundColor(t.selection);
        sci->setMarginsBackgroundColor(t.marginBg);
        sci->setMarginsForegroundColor(t.marginFg);
        sci->setFoldMarginColors(t.foldBg, t.foldBg);
        sci->setMatchedBraceBackgroundColor(t.matchedBraceBg);
        sci->setMatchedBraceForegroundColor(t.matchedBraceFg);
        if (auto *lex = sci->lexer()) {
            lex->setDefaultPaper(t.editorBg);
            lex->setDefaultColor(t.editorFg);
            applyNotepadPlusPalette(lex, sci->font(), t.name);
        }
    }

    // Status bar
    if (m_statusBar) {
        m_statusBar->applyColors(t.statusBg.name(), t.statusFg.name(),
                                  t.tabBorder.name());
        if (QToolButton *kbd = m_statusBar->keyboardToggle())
            kbd->setIcon(VirtualKeyboard::toggleIcon(t.statusFg, QColor(Qt::white)));
    }

    // Welcome tab doesn't listen for runtime theme changes — its child
    // widgets have baked-in stylesheets from welcomePalette() at
    // construction time. Rebuild any open Welcome tab in place so dark
    // mode actually looks dark on the Welcome screen.
    if (m_tabs) {
        for (int i = 0; i < m_tabs->count(); ++i) {
            if (qobject_cast<WelcomeWidget *>(m_tabs->widget(i))) {
                const QString label = m_tabs->tabText(i);
                const bool wasCurrent = (m_tabs->currentIndex() == i);
                auto *old = m_tabs->widget(i);
                // Same tab to an MCP client: keep its tab_id (it is stamped on
                // the widget, so the rebuilt one would otherwise get a new id).
                const QVariant mcpTabId = old->property(kMcpTabIdProp);
                m_tabs->removeTab(i);
                delete old;
                auto *fresh = new WelcomeWidget;
                if (mcpTabId.isValid()) fresh->setProperty(kMcpTabIdProp, mcpTabId);
                fresh->setProperty(kToolKeyProp, QStringLiteral("Welcome"));
                // Rewire signals to the same slots we connect in
                // showWelcomeTab() so the feature cards still work.
                connect(fresh, &WelcomeWidget::actionNewFile, this, [this]() { newFile(); });
                connect(fresh, &WelcomeWidget::actionOpenFile, this, [this]() {
                    QStringList paths = QFileDialog::getOpenFileNames(this, tr("Open file(s)"), QDir::homePath());
                    for (const QString &p : paths) openFile(p);
                });
                connect(fresh, &WelcomeWidget::actionOpenFolder, this, [this]() {
                    QString dir = QFileDialog::getExistingDirectory(this, tr("Open folder"), QDir::homePath());
                    if (!dir.isEmpty() && m_explorer) {
                        m_explorer->setRoot(dir);
                        // Visible feedback — the explorer is gated on Coding
                        // mode, so without this the pick looks like a no-op.
                        const bool codingOn = m_aiDockPanel && m_aiDockPanel->isCodingMode()
                                              && m_aiDockHost && m_aiDockHost->isVisible();
                        if (codingOn) {
                            m_explorer->setVisible(true);
                            if (m_explorerToggleBtn) m_explorerToggleBtn->setChecked(true);
                            statusBar()->showMessage(
                                tr("Workspace: %1").arg(QDir::toNativeSeparators(dir)), 4000);
                        } else {
                            statusBar()->showMessage(
                                tr("Workspace set to %1 — enable Coding mode in the AI dock (%2) to browse it.")
                                    .arg(QDir::toNativeSeparators(dir), Shortcuts::aiAssistantPrimary()), 6000);
                        }
                    }
                });
                connect(fresh, &WelcomeWidget::actionOpenRecent, this,
                        [this](const QString &path) { openFile(path); });
                connect(fresh, &WelcomeWidget::actionOpenMenu, this, &MainWindow::triggerMenuAction);
                connect(fresh, &WelcomeWidget::actionDismissForever, this, []() {
                    auto &cfg = Config::instance();
                    cfg.showWelcomeOnStartup = false;
                    cfg.save();
                });
                m_tabs->insertTab(i, fresh, label);
                if (wasCurrent) m_tabs->setCurrentIndex(i);
                break;   // only one Welcome tab at a time
            }
        }
    }

    // Window stylesheet
    setStyleSheet(QString(
        "QMainWindow { background-color: %1; }"
        "QMenuBar { background-color: %2; color: %3; border-bottom: 1px solid %4; }"
        "QMenuBar::item:selected { background-color: %5; }"
        "QMenu { background-color: %2; color: %3; border: 1px solid %4; }"
        "QMenu::item:selected { background-color: %5; }"
        "QToolBar { background-color: %6; border-bottom: 1px solid %4; }"
        "QToolBar QToolButton { color: %7; font-size: 11px; padding: 3px 4px; border: none; }"
        "QToolBar QToolButton:hover { background-color: %5; }"
        "QTabBar::tab { background-color: %8; color: %9; padding: 5px 12px; border-right: 1px solid %4; }"
        "QTabBar::tab:selected { background-color: %10; border-bottom: 2px solid #4A90D9; }"
        "QTabBar::tab:hover:!selected { background-color: %5; }"
        "QScrollBar:vertical { background: %11; width: 14px; }"
        "QScrollBar::handle:vertical { background: %12; min-height: 30px; border-radius: 4px; margin: 2px; }"
        "QScrollBar::handle:vertical:hover { background: %13; }"
        "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }"
        "QScrollBar:horizontal { background: %11; height: 14px; }"
        "QScrollBar::handle:horizontal { background: %12; min-width: 30px; border-radius: 4px; margin: 2px; }"
        "QScrollBar::handle:horizontal:hover { background: %13; }"
        "QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal { width: 0; }"
    ).arg(t.windowBg.name(), t.menuBg.name(), t.menuFg.name(), t.tabBorder.name(),
          t.menuHover.name(), t.toolbarBg.name(), t.windowFg.name(),
          t.tabBg.name(), t.tabFg.name(), t.tabActiveBg.name(),
          t.scrollBg.name(), t.scrollHandle.name(), t.scrollHover.name()));

    // Notify every connected panel (AIPanel, ProjectSearch, TerminalWidget,
    // RestClient, HexEditor, GitPanel, CompareWidget, …) that the palette
    // changed. Each panel's onThemeChanged() slot re-applies its palette-
    // dependent stylesheets so the user doesn't have to restart.
    emit themeChanged();
}

// ─── Compare picker — shared by every Compare menu entry ────────────────
//
// Pops a 2-step QInputDialog (LEFT, then RIGHT). Each step lets the user
// pick any open editor tab (with ● unsaved markers) or browse for a file
// on disk. Once both sides are resolved, opens a CompareWidget tab with
// the chosen pair using `tabLabel` as the tab title — so users can tell
// multiple compare tabs apart in the tab bar.
void MainWindow::openComparePicker(const QString &tabLabel) {
    // tabLabel is the English tool name (also the tab's accent key); what
    // the user reads is its translation.
    const QString shownLabel = tabLabel == QLatin1String("Compare") ? tr("Compare") : tabLabel;
    QStringList tabNames;
    QVector<int> tabIndices;
    for (int i = 0; i < m_tabs->count(); i++) {
        auto *ed = m_tabs->editorAt(i);
        if (ed) {
            // One whole string per marker, never a translated suffix glued on.
            //: Compare picker entry: %1 = tab number, %2 = tab or file name.
            QString entry = tr("Tab %1: %2");
            QString name;
            if (ed->filePath().isEmpty()) {
                name = m_tabs->tabText(i);
                entry = tr("Tab %1: %2 ● untitled");
            } else {
                name = QFileInfo(ed->filePath()).fileName();
                if (ed->isModified()) entry = tr("Tab %1: %2 ● unsaved");
            }
            tabNames << entry.arg(i + 1).arg(name);
            tabIndices << i;
        }
    }

    if (tabNames.size() < 1) {
        QMessageBox::information(this, shownLabel, tr("Open at least 1 file first."));
        return;
    }

    tabNames << tr("Browse file from disk...");

    bool ok1;
    QString leftPick = QInputDialog::getItem(this, tr("%1 — Select LEFT file").arg(shownLabel),
        tr("Left side:"), tabNames, 0, false, &ok1);
    if (!ok1) return;

    bool ok2;
    QString rightPick = QInputDialog::getItem(this, tr("%1 — Select RIGHT file").arg(shownLabel),
        tr("Right side:"), tabNames, tabNames.size() > 1 ? 1 : 0, false, &ok2);
    if (!ok2) return;

    QString leftText, leftName;
    int leftIdx = tabNames.indexOf(leftPick);
    if (leftIdx >= 0 && leftIdx < tabIndices.size()) {
        auto *ed = m_tabs->editorAt(tabIndices[leftIdx]);
        leftText = ed->text();
        leftName = ed->filePath().isEmpty() ? m_tabs->tabText(tabIndices[leftIdx])
                                             : QFileInfo(ed->filePath()).fileName();
    } else {
        QString path = QFileDialog::getOpenFileName(this, tr("Select LEFT file"), QDir::homePath());
        if (path.isEmpty()) return;
        QFile f(path);
        if (!f.open(QIODevice::ReadOnly)) return;
        leftText = NpText::decodeTextFile(f.readAll());
        leftName = QFileInfo(path).fileName();
    }

    QString rightText, rightName;
    int rightIdx = tabNames.indexOf(rightPick);
    if (rightIdx >= 0 && rightIdx < tabIndices.size()) {
        auto *ed = m_tabs->editorAt(tabIndices[rightIdx]);
        rightText = ed->text();
        rightName = ed->filePath().isEmpty() ? m_tabs->tabText(tabIndices[rightIdx])
                                              : QFileInfo(ed->filePath()).fileName();
    } else {
        QString path = QFileDialog::getOpenFileName(this, tr("Select RIGHT file"), QDir::homePath());
        if (path.isEmpty()) return;
        QFile f(path);
        if (!f.open(QIODevice::ReadOnly)) return;
        rightText = NpText::decodeTextFile(f.readAll());
        rightName = QFileInfo(path).fileName();
    }

    auto *cmp = new CompareWidget;
    // Theme propagation — diff markers re-render on theme flip.
    connect(this, &MainWindow::themeChanged, cmp, &CompareWidget::onThemeChanged);
    exitAiFullscreenIfActive();
    cmp->setProperty(kToolKeyProp, tabLabel);
    int idx = m_tabs->addTab(cmp, shownLabel);
    m_tabs->setCurrentIndex(idx);
    connect(cmp, &CompareWidget::closeRequested, this, [this, cmp]() {
        int i = m_tabs->indexOf(cmp);
        if (i >= 0) closeTab(i);
    });
    // compare() must run AFTER the closeRequested connection in case the
    // files are identical and the user clicks "Close comparison" in the
    // popup — that path emits closeRequested immediately.
    cmp->compare(leftText, leftName, rightText, rightName);
}

// ── Cursor-style AI dock toggle ────────────────────────────────────────────
// Push the current workspace state (selection + current file + every open
// editor tab + workspace root + full file-tree listing) into an AIPanel.
// AIPanel installs this as a ContextProvider so it gets called right before
// each Send — that keeps the model's awareness in sync with tab switches
// and edits without us having to wire up a torrent of signals.
void MainWindow::populateAiContext(AIPanel *panel) {
    if (!panel) return;

    QVector<AIPanel::OpenTabInfo> openTabs;
    Editor *cur = currentEditor();
    for (int i = 0; i < m_tabs->count(); ++i) {
        auto *ed = qobject_cast<Editor *>(m_tabs->widget(i));
        if (!ed) continue;   // skip Welcome / AI / REST / Compare / … panels
        AIPanel::OpenTabInfo info;
        info.filePath    = ed->filePath();
        info.displayName = m_tabs->tabText(i).remove('&');  // strip mnemonic
        info.language    = ed->language();
        info.text        = ed->fileText();
        info.isCurrent   = (ed == cur);
        openTabs.append(info);
    }

    QString selected, curPath, curLang, curText, workspace;
    if (cur) {
        selected = cur->hasSelectedText() ? cur->selectedFileText() : QString();
        curPath  = cur->filePath();
        curLang  = cur->language();
        curText  = cur->fileText();
    }

    // Workspace root priority:
    //   1. Explorer root (if user did "Open Folder as Workspace")
    //   2. Directory of the current file
    // This way the AI reasons about the project the user actually opened,
    // not just the folder containing whichever file happens to be active.
    // Sticky for the session — see aiWorkspaceRoot(). A per-tab root cancelled
    // pending write approvals and swapped the chat history on every tab switch.
    workspace = aiWorkspaceRoot();

    // Walk the workspace root (shallow-but-recursive) to hand the AI a
    // codebase file listing. Lets the model reference files the user
    // hasn't opened — "import from utils.py" even when utils.py isn't
    // in a tab. We cap entries so giant repos don't walk forever.
    QStringList workspaceFilePaths;
    if (!workspace.isEmpty()) {
        constexpr int kWalkCap = 800;
        const QDir rootDir(workspace);
        QDirIterator it(workspace,
                        QDir::Files | QDir::NoDotAndDotDot,
                        QDirIterator::Subdirectories);
        while (it.hasNext() && workspaceFilePaths.size() < kWalkCap) {
            const QString abs = it.next();
            // Filter out VCS / build / node_modules noise — those directories
            // contain thousands of files that dilute the listing and eat
            // the tree budget for no user benefit.
            const QString rel = rootDir.relativeFilePath(abs);
            if (rel.startsWith(QStringLiteral(".git/")) ||
                rel.contains(QStringLiteral("/.git/")) ||
                rel.startsWith(QStringLiteral("node_modules/")) ||
                rel.contains(QStringLiteral("/node_modules/")) ||
                rel.startsWith(QStringLiteral("build/")) ||
                rel.contains(QStringLiteral("/build/")) ||
                rel.startsWith(QStringLiteral("target/")) ||
                rel.contains(QStringLiteral("/target/")) ||
                rel.startsWith(QStringLiteral("dist/")) ||
                rel.contains(QStringLiteral("/dist/")) ||
                rel.startsWith(QStringLiteral(".venv/")) ||
                rel.contains(QStringLiteral("/.venv/")) ||
                rel.startsWith(QStringLiteral("__pycache__/")) ||
                rel.contains(QStringLiteral("/__pycache__/")))
                continue;
            workspaceFilePaths.append(rel);
        }
        workspaceFilePaths.sort();
    }

    panel->setWorkspaceContext(selected, curPath, curLang, curText,
                               openTabs, workspace, workspaceFilePaths);
}

// Shows the AIPanel on the right of the editor so the window reads
// left-to-right as: FileExplorer · EditorTabs · AIPanel. When toggled
// on, also auto-opens the file-tree sidebar so users get the full
// 3-column coding layout immediately.
//
// v0.1.70 — Now a thin wrapper around setAiDockVisible() which is the
// single source of truth for AI dock visibility. Config::aiDockVisible
// is persisted on every toggle so the layout survives quit/relaunch.
void MainWindow::toggleAiDock() {
    setAiDockVisible(!isAiDockVisible());
}

// A word picked from a typing popup (Enter, a click), the window's or the
// on-screen keyboard's: Hindi suggestions for it, counting the keys it took
// toward the completion threshold. (The word's own characters ask for none.)
static void suggestAfterPickedWord(QWidget *target, const QString &, const QString &typed) {
    if (auto *ed = qobject_cast<Editor *>(target)) ed->showUnicodeWordCompletion(true, int(typed.size()));
}

VirtualKeyboard *MainWindow::ensureOnScreenKeyboard() {
    if (!m_vkb) {
        m_vkb = new VirtualKeyboard(this);
        m_vkb->setTargetFallback([this]() -> QWidget * { return currentEditor(); });
        connect(this, &MainWindow::themeChanged, m_vkb, &VirtualKeyboard::applyTheme);
        connect(m_vkb, &VirtualKeyboard::wordPicked, this, &suggestAfterPickedWord);
        connect(m_vkb, &VirtualKeyboard::openChanged, this, [this](bool open) {
            if (m_vkbAct) m_vkbAct->setChecked(open);
            if (m_statusBar && m_statusBar->keyboardToggle())
                m_statusBar->keyboardToggle()->setChecked(open);
            if (m_vkbHooks) m_vkbHooks->syncToggles(open);
        });
    }
    return m_vkb;
}

void MainWindow::setOnScreenKeyboardVisible(bool show) {
    if (show) ensureOnScreenKeyboard();
    if (!m_vkb) return;
    if (show) m_vkb->open();
    else m_vkb->dismiss();
    if (m_vkbAct) m_vkbAct->setChecked(m_vkb->isOpen());
}

bool MainWindow::isAiDockVisible() const {
    return m_aiDockHost && m_aiDockHost->isVisible();
}

void MainWindow::setAiDockVisible(bool show) {
    if (!m_aiDockHost) return;
    if (show == m_aiDockHost->isVisible()) {
        // Idempotent — ensure Config + button state agree but don't churn
        // the splitter or kick off a re-populate.
        Config::instance().aiDockVisible = show;
        Config::instance().save();
        return;
    }

    if (!show) {
        // Closing — exit any fullscreen state first so siblings (editor,
        // explorer) come back. Without this the splitter stays squashed
        // and the user sees an empty window after closing.
        exitAiFullscreenIfActive();
    }

    m_aiDockHost->setVisible(show);
    Config::instance().aiDockVisible = show;
    Config::instance().save();

    if (show) {
        // v0.1.70 — DO NOT reset to Chat mode. The plan-mode design
        // explicitly chose "restore last sub-mode on re-entry" — the
        // AIPanel widget stayed alive while hidden so m_chatMode /
        // m_codingMode / m_dataMode button states + the per-mode chat
        // history are all intact. Just refresh workspace context.
        populateAiContext(m_aiDockPanel);
        rebalanceAiDockSplit();
    }

    // FileExplorer is gated on Coding mode + dock visible. Closing the
    // dock hides it; opening doesn't show it (user opts in via View menu).
    if (m_explorer && !show) {
        m_explorer->setVisible(false);
    }
}

void MainWindow::showAiDockForInvocation() {
    if (!isAiDockVisible()) {
        setAiDockVisible(true);
    }
}

void MainWindow::rebalanceAiDockSplit() {
    if (!m_splitter) return;
    // v0.1.70 — only force the 60/40 default on the FIRST open per session
    // so the user's mid-session splitter drag survives subsequent opens.
    //
    // v0.1.72 — but ALSO force the split when the dock slot has collapsed
    // to ~0 (after a full hide / show cycle).  Qt's QSplitter doesn't
    // restore a slot's width on setVisible(true) — it stays at 0px and
    // the user sees an empty-looking dock with no AI panel inside.
    // Caught when @user reported "ai toggle space goes out but the actual
    // AI assistant is not showing up at all".  After a hide-then-show the
    // user's last drag intent no longer applies; we must reset to the
    // 60/40 default.
    int aiSlotW = 0;
    if (m_aiDockHost) {
        const QList<int> cur = m_splitter->sizes();
        for (int i = 0; i < m_splitter->count() && i < cur.size(); ++i) {
            if (m_splitter->widget(i) == m_aiDockHost) {
                aiSlotW = cur.at(i);
                break;
            }
        }
    }
    // Threshold of 40 px: anything below that is "collapsed" — too small
    // to be a deliberate user drag (the AI dock has a 320 px minimum width
    // when actually rendered, see line ~840).
    if (m_aiDockSizedOnce && aiSlotW > 40) return;
    //
    // Apply via a lambda we can defer. Calling setSizes() before Qt's
    // layout pass has settled (e.g. right after setVisible(true) on the
    // host) silently no-ops because total width is 0 — so the splitter
    // falls back to its default 50/50 / 33/33/33 share. We invoke the
    // lambda immediately AND via QTimer::singleShot(0) so it runs after
    // the upcoming layout pass too. The second call is idempotent.
    auto apply = [this]() {
        if (!m_splitter) return;
        const QList<int> sizes = m_splitter->sizes();
        const int total = std::accumulate(sizes.begin(), sizes.end(), 0);
        if (total <= 0 || sizes.size() < 2) return;
        const int funcListW = sizes.size() >= 3 ? sizes.value(2, 0) : 0;
        const int usable = total - funcListW;
        // v0.1.70 — 60/40 split, AI dock gets the 60%. Notepatra is
        // AI-first: the dock is the headline surface, editor tabs are the
        // sidebar. Tried 80/20 and 70/30 along the way; settled on 60/40
        // as the most usable for both AI conversations and code visibility.
        const int aiW = (usable * 3) / 5;     // 60% AI dock
        const int tabsW = usable - aiW;       // 40% editor sidebar
        QList<int> next;
        next << tabsW << aiW;
        if (sizes.size() >= 3) next << funcListW;
        m_splitter->setSizes(next);
    };
    apply();
    QTimer::singleShot(0, this, apply);
    m_aiDockSizedOnce = true;  // kept for back-compat
}

// v0.1.67 — bail out of AI dock fullscreen if we're currently inside it,
// so a newly-opened tool tab is actually visible alongside the (now-
// shrunk) AI conversation. Called from every tool-action lambda that
// adds a tab via m_tabs->addTab(...). m_aiSavedSiblingVisibility is the
// canonical "are we in fullscreen?" signal: populated by the on-branch
// of the fullscreenToggled handler (see ~line 864 above) and emptied by
// the off-branch. Non-empty ⇒ we're fullscreened.
//
// We trigger the un-fullscreen path by asking AIPanel itself to flip its
// ⛶ toggle off — that fires the existing fullscreenToggled(false)
// signal, which the handler above already drives correctly (restores
// sibling visibility, restores saved splitter sizes). The AI session
// itself is preserved: AIPanel is not destroyed, only visually resized.
void MainWindow::exitAiFullscreenIfActive() {
    if (m_aiSavedSiblingVisibility.isEmpty()) return;   // not fullscreen
    if (m_aiDockPanel) m_aiDockPanel->forceExitFullscreen();
}

// ── Welcome tab ────────────────────────────────────────────────────────────

int MainWindow::showWelcomeTab() {
    // Reuse an existing Welcome tab if one's already open
    for (int i = 0; i < m_tabs->count(); ++i) {
        if (qobject_cast<WelcomeWidget *>(m_tabs->widget(i))) {
            m_tabs->setCurrentIndex(i);
            return i;
        }
    }

    auto *welcome = new WelcomeWidget;
    welcome->setProperty(kToolKeyProp, QStringLiteral("Welcome"));
    exitAiFullscreenIfActive();
    int idx = m_tabs->addTab(welcome, tr("Welcome"));
    m_tabs->setCurrentIndex(idx);

    connect(welcome, &WelcomeWidget::actionNewFile, this, [this]() { newFile(); });
    connect(welcome, &WelcomeWidget::actionOpenFile, this, [this]() {
        QStringList paths = QFileDialog::getOpenFileNames(this, tr("Open file(s)"), QDir::homePath());
        for (const QString &p : paths) openFile(p);
    });
    connect(welcome, &WelcomeWidget::actionOpenFolder, this, [this]() {
        QString dir = QFileDialog::getExistingDirectory(this, tr("Open folder"), QDir::homePath());
        if (!dir.isEmpty() && m_explorer) {
            m_explorer->setRoot(dir);
            // Visible feedback — the explorer is gated on Coding mode, so
            // without this the pick looks like a no-op.
            const bool codingOn = m_aiDockPanel && m_aiDockPanel->isCodingMode()
                                  && m_aiDockHost && m_aiDockHost->isVisible();
            if (codingOn) {
                m_explorer->setVisible(true);
                if (m_explorerToggleBtn) m_explorerToggleBtn->setChecked(true);
                statusBar()->showMessage(
                    tr("Workspace: %1").arg(QDir::toNativeSeparators(dir)), 4000);
            } else {
                statusBar()->showMessage(
                    tr("Workspace set to %1 — enable Coding mode in the AI dock (%2) to browse it.")
                        .arg(QDir::toNativeSeparators(dir), Shortcuts::aiAssistantPrimary()), 6000);
            }
        }
    });
    connect(welcome, &WelcomeWidget::actionOpenRecent, this,
            [this](const QString &path) { openFile(path); });
    connect(welcome, &WelcomeWidget::actionOpenMenu, this, &MainWindow::triggerMenuAction);
    connect(welcome, &WelcomeWidget::actionDismissForever, this, []() {
        auto &cfg = Config::instance();
        cfg.showWelcomeOnStartup = false;
        cfg.save();
    });
    return idx;
}

void MainWindow::triggerMenuAction(const QString &actionId) {
    // Welcome feature-card action IDs are the same keys the menu actions
    // carry in kFeatureActionProp, so the Welcome tab never depends on the
    // menu-label text (which is translated).
    if (actionId == QLatin1String("PreviewPane")) {
        if (m_previewAct) m_previewAct->setChecked(true);
        return;
    }
    if (actionId == QLatin1String("DataAnalyst")) {
        if (!m_aiDockPanel) return;
        showAiDockForInvocation();
        m_aiDockPanel->showDataMode();
        return;
    }
    if (actionId == QLatin1String("MCP")) {
        QDesktopServices::openUrl(QUrl("https://notepatra.org/mcp.html"));
        return;
    }
    if (actionId.isEmpty()) return;
    if (QAction *act = findFeatureAction(this, actionId)) act->trigger();
}

// ── Macro helpers ──────────────────────────────────────────────────────────

void MainWindow::macroUpdateActions() {
    bool hasMacro = !m_savedMacro.isEmpty() || (m_macro && !m_macro->save().isEmpty());
    m_macroStartAct->setEnabled(!m_macroRecording);
    m_macroStopAct->setEnabled(m_macroRecording);
    m_macroPlayAct->setEnabled(hasMacro && !m_macroRecording);
    m_macroRunMultiAct->setEnabled(hasMacro && !m_macroRecording);
    m_macroSaveAct->setEnabled(hasMacro && !m_macroRecording);
    m_macroLoadAct->setEnabled(!m_macroRecording);
}

void MainWindow::macroEnsureObject() {
    auto *ed = currentEditor();
    if (!ed) return;
    // If the macro is already attached to this editor, nothing to do
    if (m_macro && m_macro->parent() == ed) return;
    // Re-create the macro object on the current editor and load the saved data
    delete m_macro;
    m_macro = new QsciMacro(ed);
    if (!m_savedMacro.isEmpty())
        m_macro->load(m_savedMacro);
}

// ═══════════════════════════════════════════════════════════════════════
// Update check (notify-only)
// ═══════════════════════════════════════════════════════════════════════
//
// Flow:
//   1. GET https://api.github.com/repos/singhpratech/notepatra/releases/latest
//   2. Parse tag_name + html_url from the JSON response
//   3. Strip leading 'v' from tag_name, compare to NOTEPATRA_VERSION
//   4. If newer: QMessageBox with "Download" + "Release Notes" + "Later"
//      Download / Release Notes open the GitHub release page in the browser.
//   5. If up-to-date and silent=false: small "you're on the latest" dialog
//      If silent=true: say nothing (used by check-on-startup)
//
// Version comparison is a simple 3-tuple numeric compare (major.minor.patch).
// Anything non-numeric is treated as 0 so tags like "0.1.9-rc1" still work.
static int compareSemver(const QString &a, const QString &b) {
    auto parts = [](const QString &s) {
        QStringList out = s.split('.');
        QList<int> nums;
        for (const QString &p : out) {
            QString clean;
            for (QChar c : p) { if (c.isDigit()) clean += c; else break; }
            nums << clean.toInt();
        }
        while (nums.size() < 3) nums << 0;
        return nums;
    };
    QList<int> pa = parts(a), pb = parts(b);
    for (int i = 0; i < 3; ++i) {
        if (pa[i] != pb[i]) return pa[i] < pb[i] ? -1 : 1;
    }
    return 0;
}

void MainWindow::checkForUpdates(bool silent) {
    ++m_updateChecksStarted;
    if (m_updateCheckDryRunForTest) return;

    // ─── Early guard: SSL must be available. ─────────────────────────
    // Windows and macOS bundles without the OpenSSL DLLs / dylibs will
    // otherwise fail every https:// call with a cryptic "TLS
    // initialization failed". Instead, offer a one-click bailout that
    // opens the Releases page in the user's browser — they still get
    // to update, just not in-app.
    if (!QSslSocket::supportsSsl()) {
        if (silent) return;
        QMessageBox box(this);
        box.setWindowTitle(tr("Check for Updates"));
        box.setIcon(QMessageBox::Warning);
        box.setTextFormat(Qt::RichText);
        box.setText(
            tr("<b>Secure connection unavailable on this system.</b><br><br>"
            "Notepatra can't reach GitHub over HTTPS because the OpenSSL "
            "runtime isn't present. Open the release page in your browser "
            "to download the latest version manually."));
        QPushButton *open = box.addButton(tr("Open Releases Page"), QMessageBox::AcceptRole);
        box.addButton(tr("Close"), QMessageBox::RejectRole);
        box.exec();
        if (box.clickedButton() == open) {
            QDesktopServices::openUrl(QUrl(
                "https://github.com/singhpratech/notepatra/releases/latest"));
        }
        return;
    }

    static QNetworkAccessManager *nam = nullptr;
    if (!nam) nam = new QNetworkAccessManager(this);

    QNetworkRequest req(QUrl("https://api.github.com/repos/singhpratech/notepatra/releases/latest"));
    req.setRawHeader("Accept", "application/vnd.github+json");
    req.setRawHeader("User-Agent", "Notepatra-UpdateCheck");
    req.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::NoLessSafeRedirectPolicy);

    QNetworkReply *reply = nam->get(req);

    // Safety timeout — GitHub is usually fast but don't hang forever
    QTimer *killer = new QTimer(reply);
    killer->setSingleShot(true);
    killer->start(8000);
    connect(killer, &QTimer::timeout, reply, &QNetworkReply::abort);

    connect(reply, &QNetworkReply::finished, this, [this, reply, silent]() {
        reply->deleteLater();

        if (reply->error() != QNetworkReply::NoError) {
            if (!silent) {
                // Check if this looks like a TLS/SSL failure — give users
                // a helpful "open in browser" button instead of a raw
                // Qt error string they can't act on.
                const QString err = reply->errorString();
                // The error code first: Qt's own error strings can be translated.
                const bool tlsish = reply->error() == QNetworkReply::SslHandshakeFailedError ||
                                     err.contains("SSL", Qt::CaseInsensitive) ||
                                     err.contains("TLS", Qt::CaseInsensitive) ||
                                     err.contains("secure", Qt::CaseInsensitive) ||
                                     err.contains("certificate", Qt::CaseInsensitive);
                QMessageBox box(this);
                box.setWindowTitle(tr("Check for Updates"));
                box.setIcon(QMessageBox::Warning);
                box.setTextFormat(Qt::RichText);
                //: %1 = the network error, %2 = a one-sentence hint.
                box.setText(tr(
                    "<b>Could not reach GitHub.</b><br><br>"
                    "Reason: <code>%1</code><br><br>"
                    "%2")
                    .arg(err.toHtmlEscaped(),
                         tlsish
                             ? tr("This looks like a TLS/SSL problem — the OpenSSL runtime may be missing. Open the Releases page in your browser to download manually.")
                             : tr("Check your internet connection and try again.")));
                QPushButton *open = box.addButton(tr("Open Releases Page"), QMessageBox::AcceptRole);
                box.addButton(tr("Close"), QMessageBox::RejectRole);
                box.exec();
                if (box.clickedButton() == open) {
                    QDesktopServices::openUrl(QUrl(
                        "https://github.com/singhpratech/notepatra/releases/latest"));
                }
            }
            return;
        }

        const QByteArray body = reply->readAll();
        QJsonParseError parseErr;
        QJsonDocument doc = QJsonDocument::fromJson(body, &parseErr);
        if (parseErr.error != QJsonParseError::NoError || !doc.isObject()) {
            if (!silent) {
                QMessageBox::warning(this, tr("Check for Updates"),
                    tr("GitHub returned an unexpected response. Try again later."));
            }
            return;
        }

        const QJsonObject obj = doc.object();
        QString tag = obj.value("tag_name").toString();     // e.g. "v0.1.9"
        QString name = obj.value("name").toString();        // e.g. "v0.1.9"
        QString htmlUrl = obj.value("html_url").toString(); // release page
        QString body_md = obj.value("body").toString();     // release notes (markdown)
        QJsonArray assets = obj.value("assets").toArray();  // for Updater

        if (tag.isEmpty() || htmlUrl.isEmpty()) {
            if (!silent) {
                QMessageBox::warning(this, tr("Check for Updates"),
                    tr("GitHub returned a response with no release tag."));
            }
            return;
        }

        // Strip leading 'v' so "v0.1.9" → "0.1.9"
        QString latest = tag;
        if (latest.startsWith('v') || latest.startsWith('V')) latest = latest.mid(1);

        QString current = QApplication::applicationVersion();
        if (current.isEmpty()) current = NOTEPATRA_VERSION;

        int cmp = compareSemver(current, latest);

        if (cmp >= 0) {
            // Already on the latest (or ahead — e.g. dev build)
            if (!silent) {
                QMessageBox::information(this, tr("Check for Updates"),
                    tr("You're on the latest version.\n\nNotepatra v%1").arg(current));
            }
            return;
        }

        // A newer release is available — build a rich dialog with
        // Download, Release Notes, and Later buttons. "Download" opens
        // the release page — we deliberately do NOT
        // auto-install because that needs per-platform signature
        // verification and is easy to get wrong.
        QString msg = tr(
            "<b>A new version of Notepatra is available.</b><br><br>"
            "Installed: <code>v%1</code><br>"
            "Latest:&nbsp;&nbsp;&nbsp;&nbsp; <code>%2</code><br><br>"
            "Click <b>Download</b> to open the release page in your browser.")
            .arg(current, tag);

        QMessageBox box(this);
        box.setWindowTitle(tr("Update Available"));
        box.setIcon(QMessageBox::Information);
        box.setTextFormat(Qt::RichText);
        box.setText(msg);
        QPushButton *downloadBtn = box.addButton(tr("Download"), QMessageBox::AcceptRole);
        QPushButton *notesBtn = box.addButton(tr("Release Notes"), QMessageBox::ActionRole);
        QPushButton *laterBtn = box.addButton(tr("Later"), QMessageBox::RejectRole);
        box.setDefaultButton(downloadBtn);
        Q_UNUSED(laterBtn);
        box.exec();

        QAbstractButton *clicked = box.clickedButton();
        if (clicked == notesBtn) {
            // Release Notes — always just opens the release page.
            QDesktopServices::openUrl(QUrl(htmlUrl));
        } else if (clicked == downloadBtn) {
            // Safe, verified download + handoff to the OS installer.
            // Updater::installReleaseInteractive NEVER modifies the running
            // binary — if anything fails, the current install is intact.
            // See src/updater.h for the full safety contract.
            Updater::installReleaseInteractive(this, assets, tag, htmlUrl);
        }
    });
}

// ─── v0.1.42: Config propagation + View menu state sync ────────────────────

// Push every Config field to every open editor + every piece of chrome
// that depends on it. Called after Preferences OK/Apply, and at startup
// once the menus are built.
void MainWindow::applyConfigEverywhere() {
    const auto &cfg = Config::instance();

    // 1. Per-editor settings (font, caret, tabs, wrap, fold, etc.)
    if (m_tabs) {
        for (int i = 0; i < m_tabs->count(); ++i) {
            if (auto *ed = m_tabs->editorAt(i)) ed->applyConfig();
        }
    }

    // 2. Toolbar visibility — Hide toolbar checkbox in Preferences.
    if (auto *tb = findChild<QToolBar*>("featureShortcutBar")) {
        tb->setVisible(!cfg.hideToolbar);
    }

    // 3. Tab-bar settings.
    if (m_tabs) {
        m_tabs->setTabsClosable(cfg.tabsClosable);
    }

    // 4. View menu checkmarks reflect the new state.
    syncViewMenuToActiveEditor();

    // 5. Typing language and its digits.
    applyTypingSettings();

    // 6. Screen-reader support: Automatic or Always on (switches every
    // editor's accessible and change notifications when it changes).
    NpA11y::setMode(NpA11y::modeFromSetting(cfg.screenReaderSupport));
}

bool MainWindow::typingEnabled() const { return m_typing && m_typing->isEnabledFor(typingTarget()); }

// Automatic typing is on when the preference says so, or (never changed) for
// a Hindi interface. Read each time: the interface language may change.
bool MainWindow::typingAutoActive() const {
    return !npTypingSchemes().isEmpty() &&
           npTypingAutoOn(Config::instance().typingAuto, UiLanguage::inEffect());
}

// The field or editor typing acts on: the focused one when the composer
// filters it, else the current editor tab.
QWidget *MainWindow::typingTarget() const {
    if (m_typing)
        if (QWidget *w = m_typing->attachedOwner(QApplication::focusWidget())) return w;
    return m_tabs ? m_tabs->currentEditor() : nullptr;
}

// Whether typing starts on in `w` in automatic mode (nullopt: not automatic).
// Editors: plain text and Markdown on, every other language off. The Find
// dialog's search fields follow the current document (so "print" stays Latin
// over a Python file), Go To and other number fields are off. The AI prompt and
// a Noter note body are text.
std::optional<bool> MainWindow::typingAutoFor(QWidget *w) const {
    if (!w || !typingAutoActive()) return std::nullopt;
    if (auto *ed = qobject_cast<Editor *>(w)) return npTypingAutoLanguage(ed->language());
    if (!npTypingAutoField(w)) return false;
    if (m_findDialog && m_findDialog->typingFields().contains(w)) {
        Editor *doc = m_tabs ? m_tabs->currentEditor() : nullptr;
        return !doc || npTypingAutoLanguage(doc->language());
    }
    return true;
}

void MainWindow::ensureTypingComposer() {
    if (m_typing) return;
    m_typing = new TypingComposer(&typingConvert, this);
    m_typing->setAutoPolicy([this](QWidget *w) { return typingAutoFor(w); });
    attachTypingTargets();
    connect(m_typing, &TypingComposer::enabledChanged, this, [this](bool) { updateTypingIndicator(); });
    // The indicator follows the focused field.
    m_typingFocusConn =
        connect(qApp, &QApplication::focusChanged, this, [this]() { updateTypingIndicator(); });
    connect(m_typing, &TypingComposer::wordPicked, this, &suggestAfterPickedWord);
    applyTypingSettings();
}

// Every editor tab, a Noter tab's note body, the Find dialog's text fields and
// the AI prompt box.
void MainWindow::attachTypingTargets() {
    if (!m_typing) return;
    for (int i = 0; i < m_tabs->count(); ++i) {
        if (Editor *e = m_tabs->editorAt(i)) {
            m_typing->attach(e);
            // A language change can turn automatic typing on or off there.
            connect(e, &Editor::documentIdentityChanged, this, &MainWindow::updateTypingIndicator,
                    Qt::UniqueConnection);
        } else if (auto *noter = qobject_cast<NotesPanel *>(m_tabs->widget(i))) {
            if (noter->bodyEditor()) m_typing->attach(noter->bodyEditor());
        }
    }
    if (m_findDialog)
        for (QWidget *w : m_findDialog->typingFields()) m_typing->attach(w);
    if (m_aiDockPanel) m_typing->attach(m_aiDockPanel->promptInput());
}

// Widgets destroyed after ~MainWindow's body still send focus and hide events.
void MainWindow::stopTypingCallbacks() {
    disconnect(m_typingFocusConn);
    if (m_typing) m_typing->setAutoPolicy({});
}

void MainWindow::setTypingEnabled(bool on) {
    if (on && npTypingSchemes().isEmpty()) on = false;
    if (on || m_typing) {
        ensureTypingComposer();
        m_typing->setEnabledFor(typingTarget(), on);  // window-wide unless automatic there
    }
    updateTypingIndicator();
}

void MainWindow::applyTypingSettings() {
    const Config &cfg = Config::instance();
    const TypingScheme sc = npTypingSchemeFor(cfg.typingScheme, UiLanguage::inEffect());
    if (m_typingLangGroup)
        for (QAction *a : m_typingLangGroup->actions()) a->setChecked(a->data().toString() == sc.id);
    // Automatic typing needs the composer from the start; switching the mode
    // forgets the per-field choices of the last one.
    const bool automatic = typingAutoActive();
    if (automatic) ensureTypingComposer();  // re-enters once, with m_typing set
    if (automatic != m_typingAutoWas) {
        m_typingAutoWas = automatic;
        if (m_typing) m_typing->clearUserChoices();
    }
    if (m_typing) {
        m_typing->setScheme(sc.id);
        m_typing->setNativeDigits(sc.nativeDigits && cfg.uiNumerals != npNumeralsLatin());
        m_typing->setWordChars(sc.wordChars);
    }
    updateTypingIndicator();
}

// The indicator and the menu check show the state of the focused field or editor.
void MainWindow::updateTypingIndicator() {
    if (m_typingAct) m_typingAct->setChecked(typingEnabled());
    if (!m_statusBar) return;
    if (!typingEnabled()) {
        m_statusBar->updateTyping(QString());
        return;
    }
    const TypingScheme sc = npTypingSchemeFor(Config::instance().typingScheme, UiLanguage::inEffect());
    //: Status bar while phonetic typing is on; %1 = the language in its own script.
    m_statusBar->updateTyping(tr("Typing: %1").arg(sc.native.isEmpty() ? sc.name : sc.native));
}

// Pull editor state back into the View menu's checkable QActions so the
// menu reflects reality after a tab switch (or after applyConfig).
void MainWindow::syncViewMenuToActiveEditor() {
    Editor *e = m_tabs ? m_tabs->currentEditor() : nullptr;

    auto sync = [this](const char *name, bool on) {
        if (auto *act = findChild<QAction*>(QString::fromLatin1(name))) {
            const QSignalBlocker block(act);
            act->setChecked(on);
        }
    };

    // v0.1.124 — the Show Symbol toggles are Config-backed and global, so they
    // read from Config rather than from the active editor. Two of them
    // (non-printing and control characters) have no getter on QsciScintilla at
    // all, and deriving them from the editor was never possible.
    const auto &cfg = Config::instance();
    sync("viewShowWhitespace",    cfg.showWhitespace);
    sync("viewShowEol",           cfg.showEol);
    sync("viewShowNonPrinting",   cfg.showNonPrintingChars);
    sync("viewShowControlChars",  cfg.showControlChars);
    sync("viewShowOtherInvisible", cfg.showOtherInvisible);
    sync("viewShowIndentGuide",   cfg.showIndentGuides);
    sync("viewShowWrapSymbol",    cfg.showWrapSymbol);

    // Both are set explicitly: sync() blocks signals, so QActionGroup never
    // sees the change and will not un-check the other one for us.
    const bool codePointLabels = cfg.symbolLabel == QLatin1String(Config::kSymbolLabelCodePoint);
    sync("viewSymbolLabelShortName", !codePointLabels);
    sync("viewSymbolLabelCodePoint", codePointLabels);

    // Derived: checked only when all four it drives are on.
    sync("viewShowAllCharacters", cfg.showWhitespace && cfg.showEol
                                  && cfg.showNonPrintingChars
                                  && cfg.showControlChars
                                  && cfg.showOtherInvisible);

    // Word wrap stays per-editor — it is a property of the view, not a
    // global display preference.
    if (e) sync("viewWordWrap", e->wrapMode() != QsciScintilla::WrapNone);
    else   sync("viewWordWrap", cfg.wordWrap);
}
