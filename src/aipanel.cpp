// SPDX-License-Identifier: GPL-3.0-or-later

#include "aipanel.h"
#include "ui_retranslate.h"
#include "theme_detect.h"
#include "ai_mention.h"
#include "unicode_text.h"

#include "atomic_write.h"
#include "ai_context.h"
#include "ai_intent.h"
#include "ai_systemprompt.h"
#include "path_denylist.h"
#include "ai_tools.h"
#include "ai_context_budget.h"
#include "network_policy.h"
#include <QSpinBox>
#include <QSignalBlocker>
#include "chartrender.h"
#include "charts/vega_chart_renderer.h"
#include "credscrub.h"
#include "csvanalyst.h"
#include "dbconnections.h"
#include "dbtree.h"
#include "diff_view.h"
#include "edit_plan.h"
#include "rustbridge.h"
#include "fonts.h"
#include "config.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPointer>
#include <QtMath>
#include <QLabel>
#include <QFont>
#include <QScrollBar>
#include <QMenu>
#include <QCompleter>
#include <QAbstractItemView>
#include <QSortFilterProxyModel>
#include <QStringListModel>
#include <QApplication>
#include <QStyle>
#include <QClipboard>
#include <QTimer>
#include <QEventLoop>
#include <QScopeGuard>
#include <QSaveFile>
#include <QtConcurrent>
#include <QFutureWatcher>
#include <QFuture>
#include <QFileDialog>
#include <QFileInfo>
#include <QFile>
#include <QDir>
#include <QMessageBox>
#include <QDesktopServices>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QMimeData>
#include <QTextBlock>
#include <QTextCursor>
#include <QTextDocument>
#include <QFrame>
#include <QButtonGroup>
#include <QStandardItemModel>
#include <QStandardItem>
#include <QAbstractButton>
#include <QScrollArea>
#include <QTabWidget>
#include <QTabBar>
#include <QProcess>
#include <QProcessEnvironment>
#include <QImage>
#include <QBuffer>
#include <QByteArray>
#include <QDateTime>
#include <QPainter>
#include <QPainterPath>
#include <QRegularExpression>
#include <QSet>
#include <QCryptographicHash>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QStandardPaths>
#include <QTextDocument>
#include <QUrl>
#include <QDialog>
#include <QFontDatabase>
#include <QDialogButtonBox>
#include <QHideEvent>

#include <memory>

#ifdef Q_OS_LINUX
#include <QDir>
#include <QElapsedTimer>
#include <QThread>
#include <signal.h>
#include <sys/types.h>
#endif

namespace {

#ifdef Q_OS_LINUX
// A live process's start time (and parent) from /proc/<pid>/stat; empty when
// it is gone or a zombie. With the pid it names one process: a pid freed and
// taken by another process meanwhile has another start time.
QByteArray procStartTime(qint64 pid, qint64 *parent = nullptr) {
    QFile f(QStringLiteral("/proc/%1/stat").arg(pid));
    if (!f.open(QIODevice::ReadOnly)) return QByteArray();
    const QByteArray st = f.readAll();
    const int rp = st.lastIndexOf(')');  // the name may hold spaces
    if (rp < 0) return QByteArray();
    const QList<QByteArray> rest = st.mid(rp + 2).split(' ');  // state, ppid, …
    if (rest.size() < 20 || rest.at(0) == "Z") return QByteArray();
    if (parent) *parent = rest.at(1).toLongLong();
    return rest.at(19);  // field 22, starttime
}
#endif

// Stops a speech-to-text child process and, on Linux, everything it started
// (whisper runs ffmpeg): those would otherwise outlive it, re-parented to init.
// The descendants are found before anything is signalled, from /proc. Gently:
// SIGTERM to all, a wait of up to 300 ms, then SIGKILL to whatever of the
// tree is still alive, also when the parent itself ended at once.
void stopProcessTree(QProcess *proc, bool gently) {
#ifdef Q_OS_LINUX
    QVector<QPair<qint64, QByteArray>> tree;  // descendants and their start times
    if (proc->processId() > 0) {
        QHash<qint64, QPair<qint64, QByteArray>> procs;  // pid -> parent, start time
        for (const QString &d : QDir(QStringLiteral("/proc")).entryList(QDir::Dirs)) {
            bool num = false;
            const qint64 pid = d.toLongLong(&num);
            qint64 parent = 0;
            const QByteArray start = num ? procStartTime(pid, &parent) : QByteArray();
            if (!start.isEmpty()) procs.insert(pid, qMakePair(parent, start));
        }
        QVector<qint64> ids{proc->processId()};
        for (int i = 0; i < ids.size(); ++i)
            for (auto it = procs.cbegin(); it != procs.cend(); ++it)
                if (it.value().first == ids.at(i)) {
                    ids.append(it.key());
                    tree.append(qMakePair(it.key(), it.value().second));
                }
    }
    const auto alive = [](const QPair<qint64, QByteArray> &m) {
        return procStartTime(m.first) == m.second;
    };
    for (const auto &m : qAsConst(tree))
        if (alive(m)) ::kill(pid_t(m.first), gently ? SIGTERM : SIGKILL);
    QElapsedTimer waited;
    waited.start();
#endif
    if (!gently) {
        proc->kill();
        return;
    }
    proc->terminate();
    if (!proc->waitForFinished(300)) proc->kill();
#ifdef Q_OS_LINUX
    const auto anyAlive = [&]() {
        for (const auto &m : qAsConst(tree))
            if (alive(m)) return true;
        return false;
    };
    while (waited.elapsed() < 300 && anyAlive()) QThread::msleep(10);
    for (const auto &m : qAsConst(tree))
        if (alive(m)) ::kill(pid_t(m.first), SIGKILL);
#endif
}

// ═══════════════════════════════════════════════════════════════════════
// Theme-aware palette for the AI Assistant panel — reads Config::theme
// at construction so Light mode looks Light (Clay palette) and Dark/
// Monokai get the familiar VS-Code-ish dark greys. Before this, the
// AI panel was hardcoded dark — looked out-of-place on Light theme.
// ═══════════════════════════════════════════════════════════════════════

struct AiPalette {
    // Chrome
    QString bg, chromeBg, headerFg;
    QString inputBg, inputBorder, inputText, inputFocus;
    QString btnBg, btnBorder, btnHover;
    QString recBtnBg, recBtnBorder, recBtnHover;
    // Bubbles
    QString chatBg, chatFg;
    QString userBg, userFg, userBorder, userLabel;
    QString assistBg, assistFg, assistBorder, assistAccent;
    QString assistAccentText;  // assistAccent as text: AA on assistBg
    QString errBg, errFg, errBorder;
    // Code blocks inside answers
    QString codeBg, codeFg, codeInline, codeInlineFg;
    // Accent
    QString accent, muted, linkFg;
    QString accentText;  // accent as text: AA on the panel's backgrounds
};

static bool aiIsDark() { return npIsDarkTheme(); }  // "System" resolved

static AiPalette aiPalette() {
    AiPalette p;
    if (aiIsDark()) {
        p.bg           = "#1E1E1E";
        p.chromeBg     = "#2D2D2D";
        p.headerFg     = "#4EC9B0";
        p.inputBg      = "#2D2D2D";
        p.inputBorder  = "#444";
        p.inputText    = "#E8E8E8";
        p.inputFocus   = "#4EC9B0";
        p.btnBg        = "#2D2D2D";
        p.btnBorder    = "#444";
        p.btnHover     = "#3D3D3D";
        p.recBtnBg     = "#8B2C2C";
        p.recBtnBorder = "#A03333";
        p.recBtnHover  = "#A03333";
        p.chatBg       = "#1E1E1E";
        p.chatFg       = "#D4D4D4";
        p.userBg       = "#0E639C";
        p.userFg       = "#FFFFFF";
        p.userBorder   = "#1177BB";
        p.userLabel    = "#B0D8E8";
        // Assistant card background is DELIBERATELY lifted ~15 %% above the
        // chat canvas (#1E1E1E) so the response visibly reads as a card,
        // not a transparent panel blending with the page. Text on top
        // stays at #E8E8E8 for high contrast (≈ 13:1).
        p.assistBg     = "#2E2E31";
        p.assistFg     = "#E8E8E8";
        p.assistBorder = "#3F3F42";
        p.assistAccent = "#4EC9B0";
        p.errBg        = "#3A1F22";
        p.errFg        = "#FFD7D7";
        p.errBorder    = "#7C3232";
        p.codeBg       = "#111315";
        p.codeFg       = "#F3F7FA";
        p.codeInline   = "#1A1D20";
        p.codeInlineFg = "#F7D774";
        p.accent       = "#4EC9B0";
        p.muted        = "#888";
        p.linkFg       = "#7EC8FF";
        p.accentText   = p.accent;        // teal is 7:1 on these
        p.assistAccentText = p.assistAccent;
    } else {
        // Light / Clay palette matching the rest of Notepatra on Light.
        p.bg           = "#FAF9F5";
        p.chromeBg     = "#F5F4EE";
        p.headerFg     = "#141413";
        p.inputBg      = "#FFFFFF";
        p.inputBorder  = "#D4D1C4";
        p.inputText    = "#141413";
        p.inputFocus   = npBrandOrange();
        p.btnBg        = "#FFFFFF";
        p.btnBorder    = "#D4D1C4";
        p.btnHover     = "#F5F4EE";
        p.recBtnBg     = "#D84B3E";
        p.recBtnBorder = "#B8362A";
        p.recBtnHover  = "#E56A5E";
        p.chatBg       = "#FAF9F5";
        p.chatFg       = "#141413";
        p.userBg       = npBrandOrange();
        p.userFg       = "#FFFFFF";
        p.userBorder   = "#B86A4E";
        p.userLabel    = "#FCE4D8";
        p.assistBg     = "#FFFFFF";
        p.assistFg     = "#141413";
        p.assistBorder = "#E5E4DF";
        p.assistAccent = npBrandOrange();
        p.errBg        = "#FBCBCB";
        p.errFg        = "#7D1D1D";
        p.errBorder    = "#E89B9B";
        p.codeBg       = "#F5F4EE";
        p.codeFg       = "#141413";
        p.codeInline   = "#EDEBE2";
        p.codeInlineFg = "#9A6A20";
        p.accent       = npBrandOrange();
        p.muted        = "#8E8C88";
        p.linkFg       = "#0B5BAF";
        p.accentText   = npBrandOrangeText();
        p.assistAccentText = p.accentText;
    }
    return p;
}

QString aiIconButtonStyle(const QColor &accent, bool active = false) {
    const AiPalette p = aiPalette();
    if (active) {
        return QString(
            "QPushButton { background: %1; border: 1px solid %2; border-radius: 18px; }"
            "QPushButton:hover:enabled { background: %3; border: 1px solid %2; }"
            "QPushButton:pressed:enabled { background: %2; border: 1px solid %2; }"
            "QPushButton:disabled { background: %1; border: 1px solid %2; }")
            .arg(p.recBtnBg, p.recBtnBorder, p.recBtnHover);
    }
    return QString(
        "QPushButton { background: %1; border: 1px solid %2; border-radius: 18px; }"
        "QPushButton:hover:enabled { background: %3; border: 1px solid %4; }"
        "QPushButton:pressed:enabled { background: %1; border: 1px solid %4; }"
        "QPushButton:disabled { background: %1; border: 1px solid %2; }")
        .arg(p.btnBg, p.btnBorder, p.btnHover, accent.name());
}

QIcon makePaperclipIcon(const QColor &stroke) {
    QPixmap pixmap(24, 24);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(QPen(stroke, 2.1, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    painter.setBrush(Qt::NoBrush);

    QPainterPath path;
    path.moveTo(14.5, 4.5);
    path.cubicTo(18.7, 4.5, 21.0, 7.2, 21.0, 11.0);
    path.lineTo(21.0, 15.8);
    path.cubicTo(21.0, 20.0, 17.8, 23.0, 13.6, 23.0);
    path.cubicTo(9.5, 23.0, 6.3, 20.0, 6.3, 15.8);
    path.lineTo(6.3, 8.8);
    path.cubicTo(6.3, 5.8, 8.7, 3.6, 11.7, 3.6);
    path.cubicTo(14.7, 3.6, 17.1, 5.9, 17.1, 8.8);
    path.lineTo(17.1, 15.0);
    path.cubicTo(17.1, 17.0, 15.5, 18.6, 13.5, 18.6);
    path.cubicTo(11.5, 18.6, 9.9, 17.0, 9.9, 15.0);
    path.lineTo(9.9, 9.5);
    painter.drawPath(path);

    return QIcon(pixmap);
}

QIcon makeMicrophoneIcon(const QColor &stroke) {
    QPixmap pixmap(24, 24);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(QPen(stroke, 2.0, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    painter.setBrush(Qt::NoBrush);

    painter.drawRoundedRect(QRectF(8.0, 3.5, 8.0, 10.5), 4.0, 4.0);

    QPainterPath arm;
    arm.moveTo(5.8, 11.0);
    arm.cubicTo(5.8, 15.7, 8.6, 18.6, 12.0, 18.6);
    arm.cubicTo(15.4, 18.6, 18.2, 15.7, 18.2, 11.0);
    painter.drawPath(arm);

    painter.drawLine(QPointF(12.0, 18.6), QPointF(12.0, 21.2));
    painter.drawLine(QPointF(8.5, 21.2), QPointF(15.5, 21.2));

    return QIcon(pixmap);
}

QIcon makeStopIcon(const QColor &fill) {
    QPixmap pixmap(24, 24);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(Qt::NoPen);
    painter.setBrush(fill);
    painter.drawRoundedRect(QRectF(6.0, 6.0, 12.0, 12.0), 3.0, 3.0);

    return QIcon(pixmap);
}

QString plainTextHtml(const QString &text) {
    return text.toHtmlEscaped().replace("\n", "<br>");
}

QString markdownBodyHtml(const QString &text, int messageIndex = -1) {
    QString body;
#if QT_VERSION >= QT_VERSION_CHECK(5, 14, 0)
    QTextDocument doc;
    doc.setMarkdown(text);
    QString html = doc.toHtml();
    QRegularExpression bodyRe(
        "<body[^>]*>(.*)</body>",
        QRegularExpression::CaseInsensitiveOption | QRegularExpression::DotMatchesEverythingOption);
    QRegularExpressionMatch m = bodyRe.match(html);
    body = m.hasMatch() ? m.captured(1) : plainTextHtml(text);
#else
    body = plainTextHtml(text);
#endif
    if (messageIndex < 0) return body;

    // Inject a ChatGPT-style "⧉ Copy" button at the top of every <pre>
    // block so the user can grab a specific snippet without selecting it
    // by hand. The URL scheme encodes the (message, block) pair; the
    // click handler re-parses the source markdown to find the exact
    // fenced block so the copied text is the raw source, not the
    // syntax-highlighted HTML.
    QRegularExpression preRe("<pre[^>]*>",
                             QRegularExpression::CaseInsensitiveOption);
    QRegularExpressionMatchIterator it = preRe.globalMatch(body);
    QString out;
    out.reserve(body.size() + 256);
    int cursor = 0, blockIdx = 0;
    while (it.hasNext()) {
        const auto match = it.next();
        out += body.mid(cursor, match.capturedStart() - cursor);
        out += match.captured(0);
        out += QCoreApplication::translate("AIPanel",
            "<div style='float:right;'>"
            "<a href='copy-code://message/%1/block/%2' "
            "style='color:#4EC9B0;font-size:10px;font-weight:600;"
            "text-decoration:none;padding:2px 8px;border-radius:8px;"
            "background:rgba(78,201,176,0.15);'>⧉ Copy code</a></div>")
            .arg(messageIndex).arg(blockIdx);
        cursor = match.capturedEnd();
        ++blockIdx;
    }
    out += body.mid(cursor);
    return out;
}

// Extract the Nth ``` fenced block (0-indexed) from a raw markdown
// message. Returns empty string if the block doesn't exist. Used by
// handleChatLink to copy the exact source of a clicked code block.
static QString extractFencedBlock(const QString &markdown, int index) {
    int pos = 0, found = 0;
    while (pos < markdown.size()) {
        const int open = markdown.indexOf("```", pos);
        if (open < 0) return {};
        // skip the optional language tag + newline
        int bodyStart = markdown.indexOf('\n', open + 3);
        if (bodyStart < 0) return {};
        ++bodyStart;
        const int close = markdown.indexOf("```", bodyStart);
        if (close < 0) return {};
        if (found == index) {
            return markdown.mid(bodyStart, close - bodyStart);
        }
        ++found;
        pos = close + 3;
    }
    return {};
}

QString messageTranscriptHtml(const QVector<AIPanel::ChatMessage> &messages,
                              bool codingMode = false) {
    const AiPalette pal = aiPalette();
    // Coding Mode = monospace body + visible "CODING MODE" badge. We
    // intentionally DON'T change the background — it must stay aligned
    // with the app theme (Light = warm paper, Dark = near-black). A
    // hand-picked bg always looked out-of-place in one theme or the other.
    const QString bodyFamily = codingMode
        ? notepatraCodeCssFamily()
        : notepatraUiCssFamily();
    const QString modeBadge = codingMode
        ? QStringLiteral(
            "<div style='background:rgba(78,201,176,0.12);color:#4EC9B0;"
            "font-size:10px;font-weight:bold;letter-spacing:1.5px;"
            "padding:4px 10px;border-radius:12px;display:inline-block;"
            "margin-bottom:10px;font-family:%1;'>CODING MODE · code-only replies</div>")
              .arg(notepatraCodeCssFamily())
        : QString();
    QString html = QString(
"<html>\n"
"<head>\n"
"<style>\n"
"body { font-family: %21; line-height: 1.7; color: %3; background: %4; margin: 0; padding: 20px 22px; }\n"
".assistant-content { font-family: %21; }\n"
"/* Each message gets a comfortable 24 px gap from the next so the eye can\n"
"   parse where one turn ends and the next begins. Previously bubbles were\n"
"   visually crowded with only 14 px breathing room. */\n"
"table.msg { width: 100%%; border-collapse: collapse; margin: 0 0 26px 0; }\n"
"/* USER — right-aligned pill, accent fill, white text. Roomier padding so\n"
"   short replies don't read as cramped chips. */\n"
".bubble-user { display: inline-block; max-width: 88%%; text-align: left; border-radius: 18px 18px 4px 18px; padding: 14px 20px; background: %5; color: %6; font-size: 13px; font-weight: 500; line-height: 1.6; }\n"
"/* ASSISTANT — distinct card background, generous interior padding. The\n"
"   bump from 14/16 → 22/24 buys the eye real space to land on prose and\n"
"   especially helps when responses include lists or code blocks. */\n"
".assistant-wrap { background: %8; color: %9; border-left: 3px solid %10; border-top: 1px solid %11; border-right: 1px solid %11; border-bottom: 1px solid %11; border-radius: 4px 12px 12px 4px; padding: 22px 24px; }\n"
".assistant-head { margin: 0 0 16px 0; padding-bottom: 10px; border-bottom: 1px solid %11; }\n"
".assistant-model { color: %22; font-size: 10px; font-weight: 700; letter-spacing: 1px; text-transform: uppercase; }\n"
".copy-btn { color: %16; font-size: 10px; font-weight: 600; padding: 2px 10px; border-radius: 10px; text-decoration: none; letter-spacing: 0.4px; background: transparent; border: 1px solid %11; }\n"
".copy-btn:hover { background: %16; color: #ffffff; }\n"
"/* ERROR — red accent stripe + tinted background */\n"
".error-wrap { background: %12; color: %13; border-left: 3px solid %14; border-top: 1px solid %14; border-right: 1px solid %14; border-bottom: 1px solid %14; border-radius: 4px 8px 8px 4px; padding: 14px 18px; }\n"
".error-label { color: %14; font-size: 10px; font-weight: bold; letter-spacing: 1px; margin-bottom: 6px; }\n"
".message-plain { white-space: pre-wrap; line-height: 1.6; }\n"
".assistant-content { color: %9; font-size: 13px; line-height: 1.7; }\n"
".assistant-content p { margin: 0 0 14px 0; }\n"
".assistant-content ul, .assistant-content ol { margin: 10px 0 16px 24px; padding-left: 4px; }\n"
".assistant-content li { margin: 6px 0; }\n"
".assistant-content h1, .assistant-content h2, .assistant-content h3, .assistant-content h4 { color: %9; margin: 22px 0 12px 0; font-weight: 600; }\n"
".assistant-content a { color: %16; }\n"
".assistant-content pre { background: %17; color: %18; border: 1px solid %11; border-radius: 8px; padding: 16px 18px; overflow-x: auto; white-space: pre-wrap; font-size: 12px; line-height: 1.55; margin: 16px 0; }\n"
".assistant-content code { background: %19; color: %20; border-radius: 4px; padding: 2px 6px; font-family: %2; font-size: 12px; }\n"
".assistant-content pre code { background: transparent; padding: 0; color: inherit; font-size: 12px; }\n"
".assistant-content table { border-collapse: collapse; margin: 14px 0; }\n"
".assistant-content th, .assistant-content td { border: 1px solid %11; padding: 8px 12px; }\n"
".assistant-content th { background: %19; font-weight: 600; }\n"
".assistant-content blockquote { border-left: 3px solid %11; margin: 14px 0; padding: 4px 14px; color: %18; }\n"
"</style>\n"
"</head>\n"
"<body>\n")
        .arg(notepatraUiCssFamily(), notepatraCodeCssFamily(),
             pal.chatFg, pal.chatBg,
             pal.userBg, pal.userFg, pal.userBorder,
             pal.assistBg, pal.assistFg, pal.assistAccent, pal.assistBorder,
             pal.errBg, pal.errFg, pal.errBorder,
             pal.userLabel, pal.linkFg,
             pal.codeBg, pal.codeFg,
             pal.codeInline, pal.codeInlineFg,
             bodyFamily, pal.assistAccentText);

    html += modeBadge;

    for (int i = 0; i < messages.size(); ++i) {
        const AIPanel::ChatMessage &message = messages.at(i);
        if (message.role == AIPanel::ChatMessage::User) {
            // User turn — right-aligned card with accent fill. Background
            // applied on the <td> via bgcolor for Qt rich-text reliability
            // (same reason as the assistant card below — nested-div bg in
            // Qt's CSS subset can drop).
            // v0.1.61 — copy anchor below the pill, matches the assistant
            // card's per-message ⧉ copy link. Routes through the same
            // copy://message/N handler in handleChatLink().
            html += QString(
                "<table class='msg' cellpadding='0' cellspacing='0' style='margin-bottom:14px;'>"
                "<tr><td align='right'>"
                "<table cellpadding='0' cellspacing='0'>"
                "<tr><td bgcolor='%2' style='padding:10px 16px; color:%3; font-size:13px; font-weight:500;'>"
                "<div class='message-plain'>%1</div>"
                "</td></tr>"
                "<tr><td align='right' style='padding:3px 4px 0 0;'>"
                "<a href='copy://message/%4' style='color:%5; font-size:10px; text-decoration:none; font-weight:600;'>⧉ copy</a>"
                "</td></tr>"
                "</table>"
                "</td></tr></table>")
                .arg(plainTextHtml(message.displayText.isEmpty() ? message.text
                                                                  : message.displayText),
                     pal.userBg, pal.userFg,
                     QString::number(i), pal.linkFg);
            continue;
        }

        if (message.role == AIPanel::ChatMessage::Error) {
            html += QString(
                "<table class='msg' cellpadding='0' cellspacing='0' style='margin-bottom:14px;'>"
                "<tr><td bgcolor='%2' style='padding:12px 14px; border-left:4px solid %3; color:%4;'>"
                "<div style='color:%3; font-size:10px; font-weight:bold; letter-spacing:1px; margin-bottom:4px;'>ERROR</div>"
                "<div class='message-plain'>%1</div>"
                "</td></tr></table>")
                .arg(plainTextHtml(message.text), pal.errBg, pal.errBorder, pal.errFg);
            continue;
        }

        // Assistant turn — card background applied DIRECTLY on the <td>.
        // Qt's QTextBrowser rich-text engine renders <td> backgrounds
        // reliably; nested-div backgrounds can silently drop in Qt's CSS
        // subset, which is why the response read as "all black" before.
        //
        // The header row carries: model name (left), token+timing stats
        // (middle, only if the backend reported them), Copy link (right).
        QString statsHtml;
        if (message.elapsedMs >= 0) {
            const double secs = message.elapsedMs / 1000.0;
            QString tokensPart;
            if (message.evalTokens > 0) {
                // Tokens-per-second is the metric users care about
                // (decoder throughput on their hardware). Only show it
                // for runs > 200 ms so we don't divide by tiny numbers.
                if (message.elapsedMs > 200) {
                    const double tps = message.evalTokens * 1000.0 / message.elapsedMs;
                    tokensPart = QString("%1 tok · %2 tok/s · ")
                                     .arg(message.evalTokens)
                                     .arg(QString::number(tps, 'f', 1));
                } else {
                    tokensPart = QString("%1 tok · ").arg(message.evalTokens);
                }
            }
            statsHtml = QString(
                "<span style='color:%1; font-size:10px; font-weight:500; "
                "letter-spacing:0.3px; opacity:0.75;'>%2%3 s</span>")
                .arg(pal.linkFg, tokensPart, QString::number(secs, 'f', 1));
        }
        html += QString(
            "<table class='msg' cellpadding='0' cellspacing='0' style='margin-bottom:14px;'>"
            "<tr><td bgcolor='%4' style='padding:16px 18px; border-left:4px solid %5; border-top:1px solid %6; border-right:1px solid %6; border-bottom:1px solid %6; color:%7;'>"
            "<table width='100%%' cellpadding='0' cellspacing='0'>"
            "<tr>"
            "<td><span style='color:%10; font-size:10px; font-weight:700; letter-spacing:1px; text-transform:uppercase;'>%1</span></td>"
            "<td align='center' style='padding:0 8px;'>%9</td>"
            "<td align='right'><a href='copy://message/%2' style='color:%8; font-size:10px; text-decoration:none; font-weight:600;'>⧉ copy</a></td>"
            "</tr>"
            "</table>"
            "<div class='assistant-content' style='margin-top:10px; padding-top:8px; border-top:1px solid %6; color:%7;'>%3</div>"
            "</td></tr></table>")
            .arg(message.model.toHtmlEscaped(),
                 QString::number(i),
                 markdownBodyHtml(message.text, i),
                 pal.assistBg, pal.assistAccent, pal.assistBorder, pal.assistFg, pal.linkFg,
                 statsHtml, pal.assistAccentText);
    }

    html += QStringLiteral("</body></html>");
    return html;
}

}  // namespace

// Forward declarations for the bubble-factory helpers — their definitions
// live further down near renderTranscript(). Declared here so earlier
// methods (clearChat, etc.) can call them.
static void aiClearChat(QVBoxLayout *layout);
// A widget of the chat column that is not a transcript row (the edit plan):
// it stays below the rows and survives aiClearChat.
static const char *const kChatPinnedProp = "npChatPinned";
static int aiChatInsertIndex(QVBoxLayout *layout);
static void aiAddUserBubble(QVBoxLayout *target, const QString &text,
                            const AiPalette &pal);
static QFrame *aiAddAssistantCard(QVBoxLayout *target,
                                  const AIPanel::ChatMessage &msg,
                                  int messageIndex,
                                  const AiPalette &pal,
                                  std::function<void(int)> copyCb,
                                  QTextBrowser **outBody = nullptr);
static void aiAddErrorCard(QVBoxLayout *target, const QString &text,
                           const AiPalette &pal);

// v0.1.114 (B1, item 1) — the write-tool predicate lives in the anonymous
// namespace further down (near handleToolCall); forward-declare it here so
// send()'s mode-aware tool filter (which runs earlier in the file) can call
// it. Same unnamed namespace of this TU → same entity, no linkage surprise.
namespace { bool isMutatingTool(const QString &name); }

// Model-box entries that are a state, not a model. The role says which, so no
// check reads the shown (translated) text.
namespace {
enum ModelPlaceholder { NotPlaceholder, Detecting, LoadingCatalog, NoModels, Offline };
constexpr int kPlaceholderRole = Qt::UserRole + 3;
void addModelPlaceholder(QComboBox *box, const QString &text, ModelPlaceholder kind) {
    // Marked before it is added: adding it can make it current, which re-checks the box.
    auto *item = new QStandardItem(text);
    item->setData(int(kind), kPlaceholderRole);
    if (auto *model = qobject_cast<QStandardItemModel *>(box->model())) {
        model->appendRow(item);
    } else {
        delete item;
        box->addItem(text);
        box->setItemData(box->count() - 1, int(kind), kPlaceholderRole);
    }
}
ModelPlaceholder currentPlaceholder(const QComboBox *box) {
    const int idx = box ? box->currentIndex() : -1;
    return idx < 0 ? NotPlaceholder : ModelPlaceholder(box->itemData(idx, kPlaceholderRole).toInt());
}
}  // namespace

AIPanel::AIPanel(QWidget *parent) : QWidget(parent) {
    // Quitting: approved changes that have not started do not run, and the
    // conversation records what happened to each.
    if (QCoreApplication::instance())
        connect(QCoreApplication::instance(), &QCoreApplication::aboutToQuit, this, [this]() {
            // A project command ends with the application: its whole tree.
            stopRunningCommands(QStringLiteral("quit"), /*now=*/true);
            closeApprovedChanges(/*record=*/true);
        });
    // Make the panel comfortably wide so chat bubbles render properly.
    // Like a real chat app — narrow chat looks cramped.
    setMinimumWidth(420);

    // v0.1.61 — drag-and-drop support: users can drop images / PDFs / DOCX
    // / PPTX directly onto the AI panel and they'll be attached as context.
    // dragEnterEvent / dropEvent below handle the heavy lifting. Any kind is
    // accepted for any model — if the backend can't read images it reports
    // an error, which we surface in the chat transcript.
    setAcceptDrops(true);

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(2);

    const AiPalette pal = aiPalette();

    // ─── TOP STRIP: Header + model selector + status ────────────────────
    // Single-letter brand mark in a compact header — "AI Assistant" was
    // routinely truncated in the 320 px-wide right dock. Full product
    // name lives on the welcome screen + the dock's content speaks for
    // itself. Height bumped so the underline for Coding Mode doesn't
    // clip the ascenders.
    // ── Header row: label on the left, close-dock (✕) on the right ──
    // Close hides the dock but PRESERVES the chat session (the per-mode
    // message vectors are not cleared). Reset (in the model row below)
    // still clears the active session. This mirrors how every real
    // chat app works — closing the window != starting over.
    auto *headerRow = new QWidget;
    headerRow->setFixedHeight(28);
    headerRow->setStyleSheet(QString("background: %1;").arg(pal.chromeBg));
    auto *headerLay = new QHBoxLayout(headerRow);
    headerLay->setContentsMargins(0, 0, 0, 0);
    headerLay->setSpacing(0);
    m_headerLabel = new QLabel("  AI");
    m_headerLabel->setStyleSheet(QString(
        "font-weight: 600; background: %1; color: %2; "
        "padding: 6px 10px; letter-spacing: 1px; font-size: 11px;")
        .arg(pal.chromeBg, pal.headerFg));
    headerLay->addWidget(m_headerLabel, 1);

    // Close button — use the OS-native close glyph via QStyle so we never
    // depend on a Unicode codepoint that might mojibake on Windows fonts.
    // v0.1.39 — theme-independent red close button. The previous
    // platform-icon variant (SP_TitleBarCloseButton over pal.chromeBg)
    // was tone-on-tone against the panel header on both Light and Dark
    // themes, so the X was effectively invisible at rest. Using the
    // U+00D7 MULTIPLICATION SIGN (×) — present in every font shipped on
    // every desktop OS, no tofu risk — and the Windows-canonical close-
    // button red (#E81123) at rest, red background + white X on hover.
    // Theme-independent on purpose: should be prominent on every chrome.
    // v0.1.56 — Expand-to-fullscreen button. Lets the user blow the AI dock
    // out to take the entire MainWindow client area for heavy data-analyst
    // and coding sessions where the chat is the primary surface. Works as
    // a toggle: first click hides every sibling widget in the splitter and
    // resizes the AI dock to fill it; second click restores the saved
    // splitter sizes + sibling visibility. Implemented as a signal here +
    // slot in MainWindow so this panel doesn't need to know about its
    // splitter parent. Keyboard shortcut F11 also works (registered in
    // MainWindow).
    m_aiExpandBtn = new QPushButton(QString::fromUtf8("\xE2\x9B\xB6")); // U+26F6 SQUARE FOUR CORNERS
    {
        QFont f = m_aiExpandBtn->font();
        f.setPointSize(f.pointSize() > 0 ? f.pointSize() + 4 : 14);
        f.setBold(true);
        m_aiExpandBtn->setFont(f);
    }
    m_aiExpandBtn->setFixedSize(36, 28);
    m_aiExpandBtn->setCursor(Qt::PointingHandCursor);
    m_aiExpandBtn->setFlat(true);
    m_aiExpandBtn->setCheckable(true);
    m_aiExpandBtn->setToolTip(tr("Expand the AI panel to take the full window. "
                             "Click again to restore. (F11)"));
    m_aiExpandBtn->setStyleSheet(
        QString("QPushButton { background: transparent; border: none; "
                "color: #888; padding: 0 0 2px 0; } "
                "QPushButton:hover { background: rgba(120,120,120,0.18); color: #444; } "
                "QPushButton:checked { background: %1; color: %2; }")
            .arg(npColorWithAlpha(npBrandOrange(), 0.18), npBrandOrangeText()));
    connect(m_aiExpandBtn, &QPushButton::toggled, this, [this](bool on) {
        emit fullscreenToggled(on);
    });
    headerLay->addWidget(m_aiExpandBtn, 0, Qt::AlignRight);

    auto *closeBtn = new QPushButton(QString::fromUtf8("\xC3\x97"));  // U+00D7 MULTIPLICATION SIGN
    {
        QFont closeFont = closeBtn->font();
        closeFont.setPointSize(closeFont.pointSize() > 0 ? closeFont.pointSize() + 6 : 18);
        closeFont.setBold(true);
        closeBtn->setFont(closeFont);
    }
    closeBtn->setFixedSize(36, 28);
    closeBtn->setCursor(Qt::PointingHandCursor);
    closeBtn->setFlat(true);
    closeBtn->setToolTip(tr("Close the AI dock (session stays — press Reset to clear chat)"));
    closeBtn->setStyleSheet(
        "QPushButton { background: transparent; border: none; "
        "color: #E81123; font-weight: 700; padding: 0 0 2px 0; } "
        "QPushButton:hover { background: #E81123; color: white; } "
        "QPushButton:pressed { background: #C41019; color: white; }");
    connect(closeBtn, &QPushButton::clicked, this, [this]() {
        // v0.1.73 — route through MainWindow's canonical hide handler
        // via a signal.  Pre-v0.1.73 this called
        // parentWidget()->setVisible(false) directly, which bypassed
        // Config persistence + toolbar button state + the splitter
        // rebalance bookkeeping in setAiDockVisible(false).  Net effect:
        // after × the toolbar button stayed "checked" (out of sync with
        // reality) AND a subsequent click sometimes left the dock at 0 px
        // width — user saw a blank dock.  Now MainWindow owns the hide;
        // we just ask for it.
        emit closeDockRequested();
        // Per-mode message vectors are NOT cleared — chat is preserved
        // for when the user reopens via the toolbar / Ctrl+Q.
    });
    headerLay->addWidget(closeBtn, 0, Qt::AlignRight);
    layout->addWidget(headerRow);

    auto *modelRow = new QHBoxLayout;
    modelRow->setContentsMargins(8, 4, 8, 2);
    modelRow->setSpacing(6);

    // ─── Backend picker — quick-switch Ollama / llama.cpp / OpenRouter
    // / custom OpenAI-compat without digging into Preferences. Selecting
    // an option auto-fills the corresponding default URL into Config and
    // refreshes the model list. Gear ⚙ opens full AI prefs for URL +
    // API key editing.
    // Header labels ("Backend:", "Model:") were removed for a Cursor-style
    // cleaner look — the dropdowns self-describe and the tooltips carry any
    // extra hint. The combos speak for themselves on screen.
    // v0.1.54 — backend dropdown trimmed to 4 entries. "Custom" was removed
    // earlier (no URL field in panel chrome). LM Studio + Jan are removed
    // here because they're just GUI wrappers around llama.cpp's HTTP
    // server — Ollama covers the easy local case, llama.cpp covers the
    // power-user case, and a curated catalog of 12 GGUF models is in the
    // model dropdown so users don't need a separate "GUI catalog" app.
    // Users who DO run LM Studio / Jan can still reach them by picking
    // "llama.cpp" + setting the port via Settings → Preferences → AI.
    // v0.1.72 — cloud-free build flavor (notepatra-local-ai).
    // Under NOTEPATRA_NO_CLOUD the four cloud presets vanish from the
    // dropdown: Ollama Cloud, OpenRouter, OpenAI, Azure OpenAI.  Local
    // backends (Ollama on :11434, llama.cpp on :8080) stay.  Stored config
    // pointing at any cloud backend is migrated back to plain "Ollama" so
    // the user isn't stuck with a stale invalid choice after upgrade.
#ifdef NOTEPATRA_NO_CLOUD
    {
        auto &cfg = Config::instance();
        static const QStringList kCloudBackends = {
            QStringLiteral("Ollama Cloud"),
            QStringLiteral("OpenRouter"),
            QStringLiteral("OpenAI"),
            QStringLiteral("Azure OpenAI"),
        };
        if (kCloudBackends.contains(cfg.aiBackend, Qt::CaseInsensitive)) {
            qWarning() << "[notepatra:no-cloud] migrating stored backend"
                       << cfg.aiBackend << "→ Ollama";
            cfg.aiBackend = QStringLiteral("Ollama");
            cfg.aiBaseUrl.clear();
            cfg.save();
        }
    }
#endif
    auto *backendCombo = new QComboBox;
    backendCombo->addItem("Ollama",             "Ollama");
    backendCombo->setItemData(backendCombo->count() - 1,
        tr("Local Ollama daemon · 11434"), Qt::ToolTipRole);
#ifndef NOTEPATRA_NO_CLOUD
    backendCombo->addItem("Ollama Cloud",       "Ollama Cloud");
    backendCombo->setItemData(backendCombo->count() - 1,
        tr("Hosted Ollama models · gpt-oss:120b · qwen3-coder:480b · deepseek-v3.1:671b"),
        Qt::ToolTipRole);
#endif
    backendCombo->addItem("llama.cpp (GGUF)",   "llama.cpp");
    backendCombo->setItemData(backendCombo->count() - 1,
        tr("Self-hosted GGUF · llama-server on 8080"), Qt::ToolTipRole);
#ifndef NOTEPATRA_NO_CLOUD
    backendCombo->addItem("OpenRouter",         "OpenRouter");
    backendCombo->setItemData(backendCombo->count() - 1,
        tr("367 models routed across providers · paste OpenRouter key in Settings"),
        Qt::ToolTipRole);
    backendCombo->addItem("OpenAI",             "OpenAI");
    backendCombo->setItemData(backendCombo->count() - 1,
        tr("OpenAI direct · GPT-4o / GPT-5 / o-series"), Qt::ToolTipRole);
    backendCombo->addItem("Azure OpenAI",       "Azure OpenAI");
    backendCombo->setItemData(backendCombo->count() - 1,
        tr("Azure OpenAI · enterprise Azure resource + deployment"), Qt::ToolTipRole);
#endif
    backendCombo->setFixedWidth(170);

    // Initialise from Config. blockSignals() prevents the
    // currentIndexChanged handler below from firing DURING construction
    // (before m_ollama exists) — which was silently eating the Ollama
    // default and breaking auto-detect on fresh launches.
    backendCombo->blockSignals(true);
    {
        const QString be = Config::instance().aiBackend;
        const QString url = Config::instance().aiBaseUrl;
        // findData by the userData string keeps us index-agnostic — the
        // cloud-free build omits 4 entries from this combo, so any code
        // that hard-coded "Ollama Cloud is index 1" would now point at the
        // wrong row.  Returns -1 when the key isn't present, which
        // QComboBox treats as a no-op (combo stays at its current index 0).
        int idx = -1;
        if (be.compare("Ollama Cloud", Qt::CaseInsensitive) == 0
            || url.contains("ollama.com")) {
            idx = backendCombo->findData("Ollama Cloud");
        } else if (be.compare("llama.cpp", Qt::CaseInsensitive) == 0) {
            idx = backendCombo->findData("llama.cpp");
        } else if (be.compare("OpenRouter", Qt::CaseInsensitive) == 0
                   || url.contains("openrouter")) {
            idx = backendCombo->findData("OpenRouter");
        } else if (be.compare("OpenAI", Qt::CaseInsensitive) == 0
                   || url.contains("api.openai.com")) {
            idx = backendCombo->findData("OpenAI");
        } else if (be.compare("Azure OpenAI", Qt::CaseInsensitive) == 0
                   || url.contains("openai.azure.com")) {
            idx = backendCombo->findData("Azure OpenAI");
        }
        // Fall through to default (Ollama) when the saved backend isn't
        // selectable — covers stale LM Studio / Jan configs AND the
        // post-upgrade cloud-free case where the user's cloud choice no
        // longer exists in the dropdown.
        backendCombo->setCurrentIndex(idx >= 0 ? idx : 0);
    }
    backendCombo->blockSignals(false);
    connect(backendCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, [this, backendCombo](int) {
        // A turn running on the old backend ends here, as on a mode switch:
        // none of it continues on the new one.
        if (turnActive()) endTurnNow(QStringLiteral("backend-switched"));
        const QString key = backendCombo->currentData().toString();
        auto &cfg = Config::instance();
        // v0.1.55 — preserve the per-provider distinction in cfg.aiBackend.
        // Pre-v0.1.55 we stored "OpenAI-compat" for both OpenRouter and
        // OpenAI, which made aiKeyForBackend() unable to tell them apart.
        // backendFromString() still maps "OpenRouter" / "OpenAI" → the
        // OpenAICompat enum so OllamaClient routing is unchanged.
        if (key == "Ollama")            { cfg.aiBackend = "Ollama";        cfg.aiBaseUrl.clear(); }
        else if (key == "Ollama Cloud") { cfg.aiBackend = "Ollama Cloud";  cfg.aiBaseUrl = "https://ollama.com/v1"; }
        else if (key == "llama.cpp")    { cfg.aiBackend = "llama.cpp";     cfg.aiBaseUrl.clear(); }
        else if (key == "OpenRouter")   { cfg.aiBackend = "OpenRouter";    cfg.aiBaseUrl = "https://openrouter.ai/api/v1"; }
        else if (key == "OpenAI")       { cfg.aiBackend = "OpenAI";        cfg.aiBaseUrl = "https://api.openai.com/v1"; }
        else if (key == "Azure OpenAI") {
            cfg.aiBackend = "Azure OpenAI";
            // Azure URL is reconstructed at request time from
            // aiAzureResource + aiAzureDeployment + aiAzureApiVersion;
            // aiBaseUrl carries the resource hostname for visibility.
            cfg.aiBaseUrl = cfg.aiAzureResource.isEmpty()
                ? QString("https://<resource>.openai.azure.com/")
                : QString("https://%1.openai.azure.com/").arg(cfg.aiAzureResource);
        }
        else                            { cfg.aiBackend = "Ollama";        cfg.aiBaseUrl.clear(); }
        cfg.save();
        // Reconfigure the client and refresh the model list.
        // v0.1.54 — ALWAYS reset the OllamaClient's base URL on every
        // backend switch. Pre-fix the call was only made when
        // cfg.aiBaseUrl was non-empty, so switching cloud → Ollama left
        // m_baseUrl pointing at openrouter.ai (or wherever the previous
        // cloud backend lived) and the /api/tags probe failed silently.
        if (m_ollama) {
            m_ollama->setBackend(OllamaClient::backendFromString(cfg.aiBackend));
            QString resolved = cfg.aiBaseUrl;
            if (resolved.isEmpty()) {
                // Fall back to the backend's documented default endpoint.
                if      (cfg.aiBackend == "Ollama")    resolved = "http://localhost:11434";
                else if (cfg.aiBackend == "llama.cpp") resolved = "http://localhost:8080";
                else                                    resolved = "http://localhost:8080";
            }
            m_ollama->setBaseUrl(resolved);
            refreshModels();
        }
    });
    modelRow->addWidget(backendCombo);

    // ─── Cloud-config banner (replaces the v0.1.54 inline API-key row) ──
    //
    // Pre-v0.1.55 the AI panel had an inline "API key:" QLineEdit + Save
    // button that appeared whenever a cloud backend was selected. That
    // worked for one provider at a time but a) cluttered the panel and
    // b) silently broke when users alternated between OpenRouter and
    // OpenAI because the single Config::aiApiKey field couldn't hold
    // both. Now: per-provider keys live in Config::aiOpenRouterKey /
    // aiOpenAIKey, and the AI panel just shows a one-line banner that
    // points users at the gear (⚙) icon when the active cloud backend
    // has no key saved yet.
    auto *cloudConfigBanner = new QLabel;
    cloudConfigBanner->setVisible(false);
    cloudConfigBanner->setWordWrap(true);
    cloudConfigBanner->setTextInteractionFlags(Qt::TextBrowserInteraction);
    cloudConfigBanner->setOpenExternalLinks(false);
    cloudConfigBanner->setContentsMargins(10, 6, 10, 6);
    auto refreshCloudConfigBanner = [cloudConfigBanner, backendCombo]() {
        const QString backend = backendCombo->currentData().toString();
        const auto &cfg = Config::instance();
        const QString key = cfg.aiKeyForBackend(backend);
        const bool isCloud = (backend == "OpenRouter" || backend == "OpenAI"
                              || backend == "Ollama Cloud"
                              || backend == "Azure OpenAI");
        if (!isCloud) {
            cloudConfigBanner->setVisible(false);
            return;
        }
        const AiPalette p = aiPalette();
        if (key.isEmpty()) {
            // Provider selected but no key — block the chat path and tell
            // the user exactly where to go.
            const QString warnBg = aiIsDark() ? "#3A2E1A" : "#FFF6DD";
            const QString warnFg = aiIsDark() ? "#F6D77A" : "#7A5A0E";
            const QString warnBorder = aiIsDark() ? "#7A5E2E" : "#E8C764";
            cloudConfigBanner->setStyleSheet(QString(
                "QLabel { background: %1; color: %2; border: 1px solid %3; "
                "border-radius: 4px; padding: 6px 10px; font-size: 12px; }")
                .arg(warnBg, warnFg, warnBorder));
            //: %1 = AI provider name (OpenRouter, OpenAI, ...)
            cloudConfigBanner->setText(tr(
                "⚠ No %1 API key saved. Click <b>⚙ Settings</b> next to the "
                "model dropdown to add one — both OpenRouter and OpenAI keys "
                "can be saved side by side.")
                .arg(backend));
        } else {
            // Key is present — show a friendly confirmation. Folded into
            // the same banner so users always see *some* signal about what
            // backend is active.
            const QString okBg     = aiIsDark() ? "#1F2D24" : "#EAF8EE";
            const QString okFg     = aiIsDark() ? "#9BD9A0" : "#1B5E20";
            const QString okBorder = aiIsDark() ? "#3F6B49" : "#B7D8B8";
            cloudConfigBanner->setStyleSheet(QString(
                "QLabel { background: %1; color: %2; border: 1px solid %3; "
                "border-radius: 4px; padding: 6px 10px; font-size: 12px; }")
                .arg(okBg, okFg, okBorder));
            // Show only the prefix + last 4 chars of the key, never the
            // middle. Even a quick screen capture won't expose enough to
            // make the secret usable.
            QString masked = key.length() > 12
                ? key.left(8) + "…" + key.right(4)
                : QString("•").repeated(key.length());
            //: %1 = AI provider name, %2 = masked API key
            cloudConfigBanner->setText(tr(
                "✓ %1 connected · key %2 · click <b>⚙</b> to change or remove")
                .arg(backend).arg(masked));
        }
        cloudConfigBanner->setVisible(true);
        Q_UNUSED(p);
    };
    connect(backendCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, [refreshCloudConfigBanner](int) { refreshCloudConfigBanner(); });

    m_modelCombo = new QComboBox;
    m_modelCombo->setEditable(true);
    //: AI panel model box while the model list is being fetched.
    addModelPlaceholder(m_modelCombo, tr("(detecting…)"), Detecting);
    m_modelCombo->setEnabled(false);
    // v0.1.61 — watch dropdown enable/disable transitions so the chat input
    // auto-enables the instant a probe completes (no Reset required).
    // Previously updateInputAvailability() only fired on currentTextChanged,
    // which races setEnabled(true) — the dropdown text changed while still
    // disabled, so `ready` was computed as false; then setEnabled(true) ran
    // silently. Net effect: user had to wiggle the dropdown (or hit Reset)
    // to coax the input on. EnabledChange catches every code path.
    m_modelCombo->installEventFilter(this);
    // v0.1.55 — searchable dropdown. The QCompleter searches against
    // Qt::EditRole on each item (a fused blob of label + provider key +
    // nice name + synonyms like "claude haiku sonnet opus anthropic …"
    // installed by renderGroupedModelTree) while the popup renders
    // Qt::DisplayRole (the pretty visible label). The custom subclass
    // below overrides pathFromIndex so picking an item from the
    // completer's popup writes the pretty label back into the lineEdit
    // instead of the gibberish blob.
    if (auto *le = m_modelCombo->lineEdit()) {
        class SearchCompleter : public QCompleter {
        public:
            using QCompleter::QCompleter;
        protected:
            QString pathFromIndex(const QModelIndex &idx) const override {
                if (!idx.isValid()) return QString();
                // Pretty label for the lineEdit; never the search blob.
                return idx.data(Qt::DisplayRole).toString();
            }
        };
        auto *completer = new SearchCompleter(m_modelCombo->model(), m_modelCombo);
        completer->setCaseSensitivity(Qt::CaseInsensitive);
        completer->setFilterMode(Qt::MatchContains);
        completer->setCompletionMode(QCompleter::PopupCompletion);
        completer->setCompletionRole(Qt::EditRole);  // search the blob
        m_modelCombo->setCompleter(completer);
        le->setPlaceholderText(tr("type to search (e.g. claude · xai · gpt · gemini)"));
    }
    modelRow->addWidget(m_modelCombo, 1);
    m_refreshBtn = new QPushButton("↻");
    m_refreshBtn->setFixedWidth(28);
    m_refreshBtn->setToolTip(tr("Refresh model list from the selected backend"));
    modelRow->addWidget(m_refreshBtn);

    // Gear ⚙ — opens a guided AI Settings dialog. The dialog lets users
    // save BOTH OpenRouter and OpenAI keys side-by-side, test each one
    // against the provider's /v1/models endpoint without leaving the
    // dialog, and forget either key independently. Pre-v0.1.55 this
    // button was a small popup menu against a single shared aiApiKey;
    // now it owns the whole cloud-config story.
    // Every build: the context limit. Cloud builds add the provider keys.
    auto *gearBtn = new QPushButton(tr("⚙ Settings"));
    gearBtn->setFixedHeight(26);
#ifndef NOTEPATRA_NO_CLOUD
    gearBtn->setToolTip(tr("AI Settings: the context limit and the OpenRouter and OpenAI keys"));
#else
    gearBtn->setToolTip(tr("AI Settings: the context limit"));
#endif
    gearBtn->setStyleSheet(QString(
        "QPushButton { background: %1; color: %2; border: 1px solid %3; "
        "border-radius: 4px; font-size: 11px; padding: 0 8px; }"
        "QPushButton:hover { background: %4; }")
        .arg(pal.btnBg, pal.inputText, pal.btnBorder, pal.btnHover));
    connect(gearBtn, &QPushButton::clicked, this,
        [this, refreshCloudConfigBanner]() {
            openAiSettingsDialog();
            refreshCloudConfigBanner();
        });
    modelRow->addWidget(gearBtn);

    // Reset session — moved here in v0.1.48 from the bottom of the row so
    // the top-bar shape is just [backend | model ↻ ⚙ Reset]. Mode toggles
    // (Chat/Coding/Data + Think) live on a dedicated second row below.
    m_clearBtn = new QPushButton(tr("Reset"));
    m_clearBtn->setObjectName("aiResetSessionButton");
    // At least the English width, wider when a translation needs it
    // ("Réinitialiser", "Zurücksetzen" were cut off at a fixed 56 px).
    m_clearBtn->setMinimumWidth(56);
    m_clearBtn->setStyleSheet("font-size: 11px; padding: 0 6px;");
    m_clearBtn->setToolTip(tr("Reset the AI Assistant session"));
    modelRow->addWidget(m_clearBtn);
    layout->addLayout(modelRow);
    layout->addWidget(cloudConfigBanner);
    // Reflect current backend / saved-key state on construction.
    refreshCloudConfigBanner();

    // ─── Mode row: 3-way segmented selector + Think checkbox ─────────────
    // v0.1.48 — Coding/Data are no longer two independent checkboxes that
    // had to ping-pong each other off (the previous wiring also had a
    // dead-code bug: connect(m_dataMode,…) ran before m_dataMode was
    // constructed, so toggling Data did nothing through that path). They
    // are now a 3-way mode group:
    //
    //   [ Chat ][ Coding ][ Data ]   ☐ Think
    //
    //   Chat   = general chat assistant (default; conversational prompt,
    //            quick actions visible, no agentic tools)
    //   Coding = full agentic coding agent (read/write files, search,
    //            apply diffs, run shell commands; code-only output;
    //            [Apply] button replaces selection)
    //   Data   = data analyst (query_sql / csv_query / chart_spec, prompt
    //            steered toward CSV + DB analysis, Manage Connections
    //            button + model-capability banner)
    //
    // Mutual exclusion is enforced by QButtonGroup::setExclusive(true).
    auto *modeRow = new QHBoxLayout;
    modeRow->setContentsMargins(8, 0, 8, 4);
    modeRow->setSpacing(0);

    auto *modeFrame = new QFrame;
    modeFrame->setStyleSheet(QString(
        "QFrame { background: %1; border: 1px solid %2; border-radius: 6px; }")
        .arg(pal.chromeBg, pal.btnBorder));
    auto *modeLay = new QHBoxLayout(modeFrame);
    modeLay->setContentsMargins(2, 2, 2, 2);
    modeLay->setSpacing(2);

    auto makeModeBtn = [&pal](const QString &label,
                              const QString &accentColor,
                              const QString &tip) {
        auto *btn = new QPushButton(label);
        btn->setCheckable(true);
        btn->setCursor(Qt::PointingHandCursor);
        btn->setFixedHeight(22);
        btn->setMinimumWidth(54);
        btn->setToolTip(tip);
        btn->setStyleSheet(QString(
            "QPushButton { background: transparent; border: none; "
            "color: %1; font-size: 11px; font-weight: 600; padding: 2px 10px; "
            "border-radius: 4px; } "
            "QPushButton:hover { background: %2; color: %3; } "
            "QPushButton:checked { background: %4; color: white; }")
            .arg(pal.muted, pal.btnHover, pal.inputText, accentColor));
        return btn;
    };

    auto *chatBtn   = makeModeBtn(tr("Chat", "AI mode"),   pal.accent,
        tr("General chat assistant — explain code, brainstorm, ask anything. "
        "Default mode. No agentic file edits, no DB tools."));
    auto *codingBtn = makeModeBtn(tr("Coding", "AI mode"), QStringLiteral("#4EC9B0"),
        tr("Coding Agent — full agentic mode: read/write files, search workspace, "
        "apply diffs, run shell commands. Returns code, applies changes."));
    auto *dataBtn   = makeModeBtn(tr("Data", "AI mode"),   QStringLiteral("#FF9F43"),
        tr("Data Analyst — query CSVs and saved DB connections, generate charts "
        "inline. Best with capable models (banner appears if a smaller model is loaded)."));

    auto *modeGroup = new QButtonGroup(this);
    modeGroup->setExclusive(true);
    modeGroup->addButton(chatBtn);
    modeGroup->addButton(codingBtn);
    modeGroup->addButton(dataBtn);

    modeLay->addWidget(chatBtn);
    modeLay->addWidget(codingBtn);
    modeLay->addWidget(dataBtn);

    m_chatMode   = chatBtn;
    m_codingMode = codingBtn;
    m_dataMode   = dataBtn;

    modeRow->addWidget(modeFrame);
    modeRow->addStretch();

    m_thinkingCheck = new QCheckBox(tr("Think", "checkbox: show the model's reasoning"));
    m_thinkingCheck->setChecked(false);
    m_thinkingCheck->setStyleSheet(QString(
        "font-size: 11px; color: %1; margin-left: 8px;").arg(pal.muted));
    m_thinkingCheck->setToolTip(tr("Show the model's reasoning blocks (Qwen3, DeepSeek-R1). "
                                "Off = faster, cleaner answers. On = see how the model thinks."));
    modeRow->addWidget(m_thinkingCheck);

    // v0.1.55 — privacy / safety toggle. Default off so the AI cannot see
    // the file you're editing unless you explicitly grant access. Lock
    // glyph + colored state make the toggle's privacy posture obvious at
    // a glance (red lock = AI is blind, green key = AI can see). Tooltip
    // explains the surface so users know what it controls.
    m_shareFileCheck = new QCheckBox(tr("Auto-attach open file"));
    m_shareFileCheck->setChecked(Config::instance().aiShareOpenFile);
    m_shareFileCheck->setCursor(Qt::PointingHandCursor);
    auto applyShareCheckStyle = [this, pal]() {
        const bool on = m_shareFileCheck->isChecked();
        m_shareFileCheck->setStyleSheet(QString(
            "QCheckBox { font-size: 11px; font-weight: 600; "
            "color: %1; margin-left: 12px; padding: 2px 6px; "
            "border-radius: 4px; }")
            .arg(on ? (aiIsDark() ? "#9BD9A0" : "#1B5E20")    // green = AI can see
                    : (aiIsDark() ? "#F48771" : "#B92E1B"))); // red = AI blind
        m_shareFileCheck->setText(on ? tr("Auto-attaching open file")
                                     : tr("Auto-attach open file"));
        m_shareFileCheck->setToolTip(on
            ? tr("ON — the AI can see your currently-open file (path, language, "
              "and content) and any other open editor tabs. Click to revoke.")
            : tr("OFF — your open file is not attached to your messages, and the "
              "AI is not told which file is open. With a workspace folder open "
              "and a model that supports tools, it can still read files in "
              "that folder with its read tools when it needs to. Click to "
              "attach the open file automatically."));
    };
    applyShareCheckStyle();
    connect(m_shareFileCheck, &QCheckBox::toggled, this,
        [this, applyShareCheckStyle](bool on) {
            Config::instance().aiShareOpenFile = on;
            Config::instance().save();
            applyShareCheckStyle();
            setStatus(on
                ? tr("Open file is now attached to AI messages")
                : tr("Open file is no longer attached to AI messages"),
                false);
        });
    modeRow->addWidget(m_shareFileCheck);

    layout->addLayout(modeRow);

    // ─── Mode toggled — single applier wired to all three buttons. ───────
    // Only fires when a button transitions to checked (the "off" toggle of
    // the previously-active button is ignored — applyMode reads the
    // current state of all three pointers, so handling the on-edge alone
    // is sufficient). All widget access is null-guarded because applyMode
    // is also called once at the end of the constructor before some
    // later-constructed widgets exist (m_customInput etc.).
    auto applyMode = [this]() {
        const bool coding = m_codingMode && m_codingMode->isChecked();
        const bool data   = m_dataMode   && m_dataMode->isChecked();

        Config::instance().aiDataMode = data;
        Config::instance().save();

        // v0.1.61 — chrome visibility per mode:
        //   * Coding/Data: committed AI-first workflow — hide the ⛶ expand
        //     toggle. Only the ✕ close button shows. To exit fullscreen the
        //     user switches back to Chat mode (mode-button click).
        //   * Coding only: 🔒 Share file toggle is meaningful (controls
        //     whether the open editor file ships with the prompt). In Chat
        //     and Data modes there's no current-file concept worth sharing,
        //     so the toggle disappears.
        // v0.1.70 final — Expand button visible in EVERY mode (Chat / Coding
        // / Data all stay at 50/50, no auto-fullscreen). The button is the
        // sole way to enter fullscreen on demand.
        if (m_aiExpandBtn) {
            m_aiExpandBtn->setVisible(true);
        }
        if (m_shareFileCheck) {
            m_shareFileCheck->setVisible(coding);
        }

        if (m_customInput) {
            m_customInput->setPlaceholderText(
                coding ? tr("Coding Mode · e.g. Refactor this function / Add types / Translate to TypeScript")
              : data   ? tr("Data Mode · e.g. summarize this CSV / show top 10 customers / chart revenue by month")
                       : tr("Type a message and press Enter to send…"));
        }

        if (m_thinkingCheck) {
            m_thinkingCheck->setEnabled(!coding);
            m_thinkingCheck->setToolTip(coding
                ? tr("Disabled while Coding Mode is on — Coding Mode forces code-only output, "
                  "so reasoning blocks would interfere with Insert at Cursor / Replace Selection. "
                  "Switch to Chat or Data to use thinking mode.")
                : tr("Show the model's reasoning blocks (Qwen3, DeepSeek-R1). "
                  "Off = faster, cleaner answers. On = see how the model thinks."));
        }

        // v0.1.55 — collapse quick actions on every mode change. User
        // explicitly asked for "always collapses on chat". Re-using the
        // chevron toggle here drives both the visibility AND the chevron's
        // own ▸/▾ glyph update so the UI stays consistent. Users can still
        // click ▸ Quick actions to reveal them after the mode change.
        if (auto *qa = findChild<QPushButton*>("aiQuickActionsToggle")) {
            if (qa->isChecked()) qa->setChecked(false);
        }
        if (m_quickActionsWrap)  m_quickActionsWrap->setVisible(false);
        if (m_resultActionsWrap) m_resultActionsWrap->setVisible(false);

        // v0.1.53 — show the welcome card whenever Data mode is on AND
        // the chat is empty AND the user hasn't dismissed it. Always
        // shown regardless of banner state.
        const bool showWelcome =
            data && activeMessages().isEmpty() && !Config::instance().aiHideDataWelcome;
        if (showWelcome) {
            renderDataWelcomeCard();
        } else {
            removeDataWelcomeCard();
        }
        // v0.1.57 — Coding-mode welcome card (parallel to the Data path).
        // Shown only when Coding is on AND the chat is empty AND the user
        // hasn't dismissed it. Removed whenever Coding is left.
        const bool showCodingWelcome =
            coding && activeMessages().isEmpty() && !Config::instance().aiHideCodingWelcome;
        if (showCodingWelcome) {
            renderCodingWelcomeCard();
        } else {
            removeCodingWelcomeCard();
        }
        // v0.1.70 — Manage Connections + Browse Schemas live in a
        // persistent action bar visible the WHOLE time the user is in
        // Data mode. Previously these hid when the welcome card was up
        // (since the card duplicated the buttons) and when the user
        // dismissed the welcome card they'd lose all DB-related
        // affordances. User asked: "manage connections + browse
        // schema should be persistent and not hidden — add it as a
        // bar visible only in data mode."
        if (m_manageConnsBtn) m_manageConnsBtn->setVisible(data);
        if (m_browseSchemasBtn) m_browseSchemasBtn->setVisible(data);
        if (data) refreshAttachedDbsChip();
        else if (m_attachedDbsChip) m_attachedDbsChip->setVisible(false);

        // Capability banner removed — Notepatra trusts the user's model
        // pick and no longer flashes "this model is too small" warnings.
        if (m_dataCapBanner) m_dataCapBanner->setVisible(false);

        // v0.1.110 — header label (intent + Coding segment) is set by
        // refreshModeHeader() below, AFTER the segment default is applied, so
        // it reflects Compose vs Agent. Single source of truth; segment toggles
        // and theme changes call the same method.

        // v0.1.61 (Item 8) — chat surface is one conversation surface,
        // controlled by the bottom 3-segment toggle (Chat / Compose / Agent).
        // Default segment by intent: Coding → Compose, otherwise Chat.
        // v0.1.110 — Coding now defaults to COMPOSE (review-before-write), not
        // Agent (autonomous disk writes). Safe-by-default: the path of least
        // resistance must not silently mutate the user's files. The user can
        // still pick Agent explicitly; this only changes the cold default so a
        // user who re-enters Coding never lands in autonomous-write mode
        // unawares.
        if (m_chatSegBtn && m_composeSegBtn && m_agentSegBtn) {
            // v0.1.115 (item 5) — Coding restores the persisted segment
            // (default Compose, the v0.1.110 safe cold default); Chat/Data have
            // no strip and stay on the read-only Ask segment.
            QAbstractButton *target = m_chatSegBtn;  // Ask
            if (coding) {
                switch (Config::instance().aiChatSegment) {
                    case static_cast<int>(ChatModeSegment::Agent):
                        target = m_agentSegBtn;   break;
                    case static_cast<int>(ChatModeSegment::Chat):
                        target = m_chatSegBtn;    break;
                    case static_cast<int>(ChatModeSegment::Compose):
                    default:
                        target = m_composeSegBtn; break;
                }
            }
            if (target && !target->isChecked()) {
                target->setChecked(true);
            }
        }

        // v0.1.70 — Chat/Compose/Agent strip only makes sense in Coding
        // mode (where Compose = review-then-apply and Agent = autonomous
        // edits are real workflows). In Chat top-level mode the inner
        // Chat tab duplicates the top-level chat; in Data mode Compose +
        // Agent don't apply (Data is query + chart, not file edits).
        // Hide the strip in both — the prompt input takes the freed space.
        if (m_chatModeSegFrame) {
            m_chatModeSegFrame->setVisible(coding);
        }

        // Reflect intent + segment in the chrome header now that both are set.
        refreshModeHeader();
        // v0.1.111 — the context strip only shows in Coding mode; refresh it
        // when the intent mode flips.
        refreshContextChips();

        if (m_chatLayout) renderTranscript();
        emit codingModeRequested(coding);
        emit codingModeChanged(coding);   // v0.1.61 — explorer-visibility gate
    };

    // v0.1.57 — Coding mode AUTO-EXPANDS the AI dock to fullscreen so the
    // user gets the dedicated coding surface (Composer, multi-file edits,
    // diff preview) at full size. Switching back to Chat / Data restores
    // the previous splitter layout. The user can still hit ⛶ to override
    // mid-session — if they do, that override stands until the next mode
    // change.
    //
    // hardening: mode-toggle mid-stream cancels the in-flight request first
    // so the response doesn't keep streaming into the now-rebuilt chat surface
    // (renderTranscript inside applyMode wipes m_streamingCard / m_streamingBody).
    //
    // v0.1.67 — the mode toggle now ALSO swaps the active conversation
    // vector (Chat / Coding / Data each get their own m_*Messages). The
    // renderTranscript call inside applyMode re-reads via activeMessages()
    // so the transcript repaints from scratch using the new mode's
    // history. We also persist before the swap so any unsaved bubbles in
    // the outgoing mode hit disk — the next mode toggle could otherwise
    // race the 2-second debounce.
    auto applyModeWithCancel = [this, applyMode]() {
        // hardening: kill the in-flight stream on mode swap. v0.1.114 (B1,
        // item 6) — a mode switch DISCARDS the outgoing mode's pending
        // approval (it belongs to a conversation we're leaving), BEFORE
        // applyMode()'s renderTranscript so the card isn't re-created in the
        // new mode. The turn ends with it, also when its stream had already
        // ended and only the card was left: bubble closed, Stop off.
        if (turnActive())
            endTurnNow(QStringLiteral("mode-switched"));
        // v0.1.115 — a truncation notice belongs to the conversation we're
        // leaving; drop it so it doesn't bleed into the incoming mode's empty
        // transcript. The retry snapshot is left intact but m_retryValid alone
        // is inert without an active notice.
        m_truncatedActive = false;
        m_truncatedReason.clear();
        m_refusedActive = m_refusedWholeTurn = m_refusedQuestionBack = false;
        m_refusedInput.clear();
        m_refusedFile.clear();
        saveChatHistoryNow();  // v0.1.67 — flush outgoing mode's pending bubbles
        applyMode();           // calls renderTranscript() which now reads activeMessages()
        decorateModelsByMode();
    };
    // v0.1.70 — Force-uncheck siblings before applyMode reads them.
    // QButtonGroup::setExclusive(true) ONLY enforces exclusivity on
    // user clicks, not on programmatic `setChecked(true)`. Without
    // explicit setChecked(false), applyMode (which polls
    // m_codingMode->isChecked() / m_dataMode->isChecked()) sees an
    // inconsistent state where two buttons are checked simultaneously.
    // Reproducer: test_ai_fullscreen_exit S9.
    //
    // Coding/Data mode auto-fullscreen behaviour is preserved (per
    // user request — the dedicated coding / data surface). Chat-mode
    // entry restores. Tool-button clicks while fullscreened call
    // exitAiFullscreenIfActive() which uses AIPanel::forceExitFullscreen
    // (v0.1.69 handled the Coding/Data path where the expand button is
    // hidden — emit fullscreenToggled(false) directly).
    connect(m_chatMode,   &QAbstractButton::toggled, this,
            [this, applyModeWithCancel](bool on) {
                if (on) {
                    if (m_codingMode) m_codingMode->setChecked(false);
                    if (m_dataMode)   m_dataMode->setChecked(false);
                    applyModeWithCancel();
                    emit fullscreenToggled(false);
                }
            });
    // v0.1.70 final — Chat / Coding / Data all stay at 50/50. No mode
    // auto-fullscreens. The ⛶ expand button is the single way to enter
    // fullscreen, visible in every mode. This kills the entire bug class
    // produced by v0.1.67 → v0.1.69 (auto-fullscreen + sibling-hide +
    // restore-on-mode-switch). Three orthogonal flags now: dock-visible,
    // sub-mode, fullscreen.
    connect(m_codingMode, &QAbstractButton::toggled, this,
            [this, applyModeWithCancel](bool on) {
                if (on) {
                    if (m_chatMode) m_chatMode->setChecked(false);
                    if (m_dataMode) m_dataMode->setChecked(false);
                    applyModeWithCancel();
                    emit fullscreenToggled(false);
                }
            });
    connect(m_dataMode,   &QAbstractButton::toggled, this,
            [this, applyModeWithCancel](bool on) {
                if (on) {
                    if (m_chatMode)   m_chatMode->setChecked(false);
                    if (m_codingMode) m_codingMode->setChecked(false);
                    applyModeWithCancel();
                    emit fullscreenToggled(false);
                }
            });

    // Refresh the data-mode capability banner when the user picks a
    // different model. v0.1.53: includes the local recommendation
    // (`qwen2.5-coder:14b`) — pre-fix the suggestion list was cloud-only,
    // which made local-Ollama users think the only fix was paying for a
    // cloud API.
    // v0.1.55 — Ollama capability probe. Whenever the user changes the
    // model dropdown AND the active backend is local Ollama, ask
    // /api/show for that model's capabilities. We cache the result
    // (m_ollamaModelCaps[name]) and consult it in sendPrompt before
    // falling back to the substring allowlist. This is what lets new
    // tool-capable Ollama models (Gemma 3 Instruct with function calling,
    // Phi-4, Magistral, Granite-3.3, etc.) actually work in Coding Mode
    // without needing a Notepatra release to update the allowlist.
    if (m_modelCombo) {
        connect(m_modelCombo, &QComboBox::currentTextChanged,
                this, [this](const QString &) {
            if (!m_ollama || m_ollama->backend() != OllamaClient::Ollama) return;
            const int idx = m_modelCombo->currentIndex();
            const QString id = (idx >= 0)
                ? m_modelCombo->itemData(idx, Qt::UserRole).toString()
                : QString();
            const QString name = id.isEmpty() ? m_modelCombo->currentText().trimmed() : id;
            if (name.isEmpty() || name.startsWith('(') || currentPlaceholder(m_modelCombo)) return;
            if (m_ollamaModelCaps.contains(m_ollama->capsKey(name))) return;  // cached
            m_ollama->showModel(name);
        });
        // The two connect(m_ollama, …) calls that pair with the probe above
        // are deferred until after m_ollama is constructed (search this
        // file for "modelCapabilitiesLoaded" later in the constructor).
    }

    if (m_modelCombo) {
        connect(m_modelCombo, &QComboBox::currentTextChanged,
                this, [this](const QString &) {
            if (!m_dataMode || !m_dataMode->isChecked()) return;
            // Capability banner is gone — keep the welcome card refresh
            // so the model name on the card stays in sync with the dropdown.
            if (m_dataCapBanner) m_dataCapBanner->setVisible(false);
            if (m_dataWelcomeFrame && activeMessages().isEmpty()) {
                removeDataWelcomeCard();
                renderDataWelcomeCard();
            }
        });
    }

    // v0.1.59 — gate input on model readiness. Whenever the dropdown text
    // changes (initial population, refresh, user pick, "(detecting…)" →
    // real model, etc.), re-check whether the input + Send button should be
    // active. The dropdown's own enabled state already reflects backend
    // health (set false on offline/no-models/api-key-required, true once a
    // probe returns at least one model), so we mirror that with a small
    // textual sanity-check (entries wrapped in parens like "(Ollama
    // offline)" never count as a real model even if the combo is enabled).
    if (m_modelCombo) {
        connect(m_modelCombo, &QComboBox::currentTextChanged,
                this, [this](const QString &) { updateInputAvailability(); });
        // A model picked while a turn runs ends that turn, as a mode switch
        // does: none of it continues on the new model. Only a pick by the
        // user counts (activated), not a refresh of the list.
        connect(m_modelCombo, QOverload<int>::of(&QComboBox::activated), this, [this](int idx) {
            if (!turnActive() || !m_ollama) return;
            const QString id = idx >= 0 ? m_modelCombo->itemData(idx, Qt::UserRole).toString() : QString();
            const QString picked = id.isEmpty() ? m_modelCombo->currentText().trimmed() : id;
            if (!picked.isEmpty() && !currentPlaceholder(m_modelCombo) && picked != m_ollama->model())
                endTurnNow(QStringLiteral("model-switched"));
        });
    }

    // Initial mode is set at the END of the constructor, once all
    // referenced widgets (m_customInput, m_quickActionsWrap, m_chatLayout,
    // etc.) are constructed. See the trailing applyMode() call below.

    // ─── Data Analyst row (v0.1.43, hidden until Data Mode is on) ────────
    // Manage Connections... button + capability banner. The banner is only
    // visible when (a) Data Mode is on AND (b) the active model is below
    // the recommended bar for SQL/chart work — see modelCapableOfDataAnalysis.
    {
        auto *dataRow = new QHBoxLayout();
        m_manageConnsBtn = new QPushButton(tr("Manage Connections…"));
        m_manageConnsBtn->setStyleSheet(
            "QPushButton { font-size: 11px; padding: 4px 10px; "
            "background: #FF9F43; color: white; border: none; border-radius: 4px; }"
            "QPushButton:hover { background: #FFA726; }");
        m_manageConnsBtn->setToolTip(tr(
            "Add, edit, and test database connections for the query_sql tool. "
            "SQLite ships built-in; install Qt SQL plugins for "
            "Postgres/MySQL/SQL Server."));
        dataRow->addWidget(m_manageConnsBtn);

        // v0.1.55 — "Browse Schemas" button opens the DbTreeDialog so the
        // user can drill into connections → schemas → tables → columns
        // and pin a table's schema for the next AI prompt without making
        // the agent do an introspection round-trip.
        m_browseSchemasBtn = new QPushButton(tr("Browse Schemas…"));
        m_browseSchemasBtn->setStyleSheet(
            "QPushButton { font-size: 11px; padding: 4px 10px; "
            "background: #4A6FA5; color: white; border: none; border-radius: 4px; }"
            "QPushButton:hover { background: #5A7FB5; }");
        m_browseSchemasBtn->setToolTip(tr(
            "Lazy-load tables/columns from any saved DB connection. "
            "Right-click a table to pin its schema for the next AI question."));
        dataRow->addWidget(m_browseSchemasBtn);
        connect(m_browseSchemasBtn, &QPushButton::clicked, this, [this]() {
            DbTreeDialog dlg(this);
            connect(&dlg, &DbTreeDialog::schemaForAi, this,
                [this](const QString &blob) {
                    m_pendingSchemaPin = blob;
                });
            dlg.exec();
            refreshAttachedDbsChip();
        });

        dataRow->addStretch();
        layout->addLayout(dataRow);

        // Attached-DB chip — visible confirmation of which saved
        // connections will reach the model in Data mode. Refreshes
        // whenever Manage Connections / Browse Schemas closes, and on
        // mode entry. User asked: "show somewhere the list of db
        // attached" + "why no confirmation showing the schema is
        // attached and then I can start QA on the data."
        m_attachedDbsChip = new QLabel;
        m_attachedDbsChip->setTextFormat(Qt::RichText);
        m_attachedDbsChip->setWordWrap(true);
        m_attachedDbsChip->setStyleSheet(
            "QLabel { color: #2c8c2c; font-size: 11px; padding: 2px 8px; "
            "background: rgba(46,160,67,0.08); border-radius: 3px; }");
        m_attachedDbsChip->setVisible(false);
        layout->addWidget(m_attachedDbsChip);

        // v0.1.56: banner moved to its OWN row below the button row so it
        // gets the full panel width to wrap into. Previously it shared a
        // QHBoxLayout with the buttons and any text past ~600 px clipped
        // off the right edge instead of wrapping to a second line.
        m_dataCapBanner = new QLabel;
        m_dataCapBanner->setWordWrap(true);
        m_dataCapBanner->setMinimumWidth(0);
        {
            QSizePolicy sp(QSizePolicy::Ignored, QSizePolicy::Minimum);
            sp.setHeightForWidth(true);
            m_dataCapBanner->setSizePolicy(sp);
        }
        const bool dark = aiIsDark();
        const QString bg = dark ? QStringLiteral("#3F2E16")
                                : QStringLiteral("#FFF1D6");
        const QString fg = dark ? QStringLiteral("#FFD49A")
                                : QStringLiteral("#7A4A0E");
        const QString border = dark ? QStringLiteral("#7A4A0E")
                                    : QStringLiteral("#E5A661");
        m_dataCapBanner->setStyleSheet(QString(
            "QLabel { background: %1; color: %2; border: 1px solid %3; "
            "padding: 6px 10px; border-radius: 6px; font-size: 12px; }")
            .arg(bg, fg, border));
        layout->addWidget(m_dataCapBanner);
        m_manageConnsBtn->setVisible(false);
        if (m_browseSchemasBtn) m_browseSchemasBtn->setVisible(false);
        m_dataCapBanner->setVisible(false);

        // Manage Connections… opens the connection-CRUD dialog. Wired here
        // (not earlier next to the mode-row connects) because m_manageConnsBtn
        // is created in this block — connecting before construction was a
        // dead-code bug in v0.1.43-v0.1.47.
        connect(m_manageConnsBtn, &QPushButton::clicked, this, [this]() {
            DbConnectionsDialog dlg(this);
            dlg.exec();
            refreshAttachedDbsChip();
        });
    }

    m_statusLabel = new QLabel("");
    m_statusLabel->setStyleSheet(QString(
        "color: %1; padding: 2px 8px; font-size: 11px;").arg(pal.muted));
    // wordWrap so long error messages like "Error transferring
    // https://api.openai.com/..." wrap instead of clipping at the right
    // panel edge. minimumHeight gives the label room for the typical
    // 1-line case, but it can grow to 2-3 lines for long URLs.
    m_statusLabel->setWordWrap(true);
    m_statusLabel->setMinimumHeight(18);
    // v0.1.56: Ignored horizontal + heightForWidth(true) makes the label
    // recompute its required height every time the panel width changes.
    // Without heightForWidth the layout caches the original sizeHint and
    // the label still clips when the user drags the dock narrower.
    {
        QSizePolicy sp(QSizePolicy::Ignored, QSizePolicy::Minimum);
        sp.setHeightForWidth(true);
        m_statusLabel->setSizePolicy(sp);
    }
    m_statusLabel->setMinimumWidth(0);
    layout->addWidget(m_statusLabel);

    // ─── MIDDLE: chat area — REAL Qt widgets, not HTML ─────────────────
    // Each turn is its own QFrame (see addUserBubble / addAssistantCard /
    // addErrorCard below). Widget-level stylesheets render reliably; HTML
    // + CSS through QTextBrowser kept silently dropping backgrounds on
    // nested divs, which is why responses read as "all dark" before.
    m_chatArea = new QScrollArea;
    m_chatArea->setWidgetResizable(true);
    m_chatArea->setFrameShape(QFrame::NoFrame);
    m_chatArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_chatArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    m_chatArea->setStyleSheet(QString(
        "QScrollArea { background: %1; border: none; } "
        "QScrollBar:vertical { background: %1; width: 10px; margin: 0; } "
        "QScrollBar::handle:vertical { background: %2; border-radius: 4px; min-height: 24px; } "
        "QScrollBar::handle:vertical:hover { background: %3; } "
        "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }")
        .arg(pal.chatBg, pal.assistBorder, pal.accent));

    m_chatContent = new QWidget;
    m_chatContent->setStyleSheet(QString("background: %1;").arg(pal.chatBg));
    m_chatLayout = new QVBoxLayout(m_chatContent);
    m_chatLayout->setContentsMargins(18, 18, 18, 18);
    m_chatLayout->setSpacing(0);

    // v0.1.61 (Item 8) — Edit Plan list lives INLINE inside the chat
    // scroll content (parented to m_chatContent), right after the last
    // transcript row. Hidden by default; addEdit() makes it visible.
    // Replaces the previous QTabWidget(Chat | Composer) split.
    // The column is [transcript rows..., edit plan, stretch]: rows go in
    // before the edit plan (aiChatInsertIndex) and the stretch takes the free
    // height of a short transcript, so no row is spread taller than it needs.
    m_editPlan = new EditPlanList(m_chatContent);
    m_editPlan->setVisible(false);
    m_editPlan->setProperty(kChatPinnedProp, true);
    m_chatLayout->addWidget(m_editPlan, 0);
    m_chatLayout->addStretch(1);

    // Apply pipeline — when the user clicks Apply All / Apply Selected
    // inside EditPlanList, write each (absPath, afterText) to disk and
    // open / reload the file in the editor.
    connect(m_editPlan, &EditPlanList::applyRequested,
            this,        &AIPanel::applyComposerEdits);
    // v0.1.111 — "Undo apply" reverts the last applied batch (drift-protected).
    connect(m_editPlan, &EditPlanList::undoApplyRequested,
            this,        &AIPanel::undoLastApply);
    // v0.1.61 (Item 8) — auto-hide the inline panel when the last row
    // is removed (Reject All / per-row [x] / Apply pipeline housekeeping).
    connect(m_editPlan, &EditPlanList::editRemoved, this,
            [this](const QString &) {
                if (m_editPlan && m_editPlan->count() == 0) {
                    m_editPlan->setVisible(false);
                    // v0.1.111 — the plan is empty (Reject All / last row removed);
                    // drop the stale rollback snapshot so it can't outlive its rows.
                    m_lastApplyBatch.clear();
                }
            });

    m_chatArea->setWidget(m_chatContent);
    layout->addWidget(m_chatArea, 1);

    // ─── BOTTOM STRIP: quick actions + input + send (like a real chat) ──
    // A thin chevron row always shows; clicking it reveals / hides the
    // 8-button quick-actions grid + the Insert/Replace/Copy row. Default
    // is hidden so the panel looks like a clean chat out of the box —
    // power users click to pin them open.
    auto *actionsToggleRow = new QHBoxLayout;
    actionsToggleRow->setContentsMargins(8, 2, 8, 0);
    actionsToggleRow->setSpacing(0);
    auto *actionsToggle = new QPushButton(tr("▸ Quick actions"));
    actionsToggle->setObjectName("aiQuickActionsToggle");
    actionsToggle->setCheckable(true);
    actionsToggle->setCursor(Qt::PointingHandCursor);
    actionsToggle->setStyleSheet(QString(
        "QPushButton { background: transparent; color: %1; border: none; "
        "padding: 2px 4px; font-size: 11px; text-align: left; }"
        "QPushButton:hover { color: %2; }"
        "QPushButton:checked { color: %2; }").arg(pal.muted, pal.accentText));
    actionsToggle->setToolTip(tr("Show/hide the 8 one-click prompt buttons (Explain · Find Bugs · Refactor · …) "
                              "and the Insert / Replace / Copy apply row."));
    actionsToggleRow->addWidget(actionsToggle);
    actionsToggleRow->addStretch();
    layout->addLayout(actionsToggleRow);

    m_quickActionsWrap = new QWidget;
    m_quickActionsWrap->setVisible(false);  // default hidden — chevron reveals
    auto *quickWrapV = new QVBoxLayout(m_quickActionsWrap);
    quickWrapV->setContentsMargins(0, 0, 0, 0);
    quickWrapV->setSpacing(0);

    // v0.1.55 — prominent quick-action buttons. Pre-v0.1.55 these were
    // 24 px tall flat text labels that read more like footer chrome than
    // primary affordances. Now: 32 px tall, accent border, hover lift,
    // sized to actually invite clicks. The user asked to make them
    // "proper prominent" once revealed.
    const QString quickActionStyle = QString(
        "QPushButton { background: %1; color: %2; border: 1px solid %3; "
        "border-radius: 5px; font-size: 12px; font-weight: 500; padding: 0 12px; }"
        "QPushButton:hover { background: %4; border-color: %5; color: %6; }"
        "QPushButton:pressed { background: %5; color: white; border-color: %5; }")
        .arg(pal.btnBg, pal.inputText, pal.btnBorder, pal.btnHover, pal.accent, pal.accentText);

    auto *actionsRow1 = new QHBoxLayout;
    actionsRow1->setContentsMargins(8, 4, 8, 4);
    actionsRow1->setSpacing(6);
    auto *explainBtn = new QPushButton(tr("Explain"));
    auto *fixBugsBtn = new QPushButton(tr("Find Bugs"));
    auto *refactorBtn = new QPushButton(tr("Refactor"));
    auto *testsBtn = new QPushButton(tr("Write Tests"));
    for (auto *b : {explainBtn, fixBugsBtn, refactorBtn, testsBtn}) {
        b->setFixedHeight(32);
        b->setStyleSheet(quickActionStyle);
        b->setCursor(Qt::PointingHandCursor);
        // v0.1.49 — guarantee min width fits the label + padding so Windows
        // (Segoe UI ~20 % wider than DejaVu) doesn't truncate "Write Tests"
        // / "Find Bugs" / "Add Comments" with "...".
        b->setMinimumWidth(b->fontMetrics().horizontalAdvance(b->text()) + 28);
        actionsRow1->addWidget(b);
    }
    quickWrapV->addLayout(actionsRow1);

    auto *actionsRow2 = new QHBoxLayout;
    actionsRow2->setContentsMargins(8, 0, 8, 4);
    actionsRow2->setSpacing(6);
    auto *commentBtn = new QPushButton(tr("Add Comments"));
    auto *docBtn = new QPushButton(tr("Generate Docs"));
    auto *optimizeBtn = new QPushButton(tr("Optimize"));
    auto *translateBtn = new QPushButton(tr("Translate", "quick action: translate code to another language"));
    for (auto *b : {commentBtn, docBtn, optimizeBtn, translateBtn}) {
        b->setFixedHeight(32);
        b->setStyleSheet(quickActionStyle);
        b->setCursor(Qt::PointingHandCursor);
        b->setMinimumWidth(b->fontMetrics().horizontalAdvance(b->text()) + 28);
        actionsRow2->addWidget(b);
    }
    quickWrapV->addLayout(actionsRow2);

    // v0.1.40 — third row of strict-prompt format-fix buttons. These route
    // to the same "minimal-change patcher" prompt that Tools → JSON Tools →
    // AI Fix uses (mainwindow.cpp:2209), so small models stop "improving"
    // the user's payload by adding fields, restructuring, hallucinating.
    auto *actionsRow3 = new QHBoxLayout;
    actionsRow3->setContentsMargins(8, 0, 8, 4);
    actionsRow3->setSpacing(4);
    auto *fixJsonBtn = new QPushButton(tr("Fix JSON"));
    auto *fixHtmlBtn = new QPushButton(tr("Fix HTML"));
    auto *fixSqlBtn  = new QPushButton(tr("Fix SQL"));
    for (auto *b : {fixJsonBtn, fixHtmlBtn, fixSqlBtn}) {
        b->setFixedHeight(32);
        b->setStyleSheet(quickActionStyle);
        b->setCursor(Qt::PointingHandCursor);
        b->setMinimumWidth(b->fontMetrics().horizontalAdvance(b->text()) + 28);
        b->setToolTip(tr("Strict minimal-change fix for the selection (or current file). "
                      "Won't add fields, won't reformat, won't restructure."));
        actionsRow3->addWidget(b);
    }
    actionsRow3->addStretch();
    quickWrapV->addLayout(actionsRow3);

    // v0.1.40 — tip line under the quick-action rows pointing users at the
    // dedicated panel for serious format-fixing work. Uses the existing
    // text-dim palette colour so it's visible without competing with the
    // buttons. Wraps to two lines on narrow docks.
    auto *fixTip = new QLabel(
        tr("Tip: For larger or repeated fixes, open Tools → JSON Tools "
        "(or HTML / SQL) — dedicated panel with side-by-side diff, "
        "regex-first repair, AI fallback."));
    fixTip->setWordWrap(true);
    fixTip->setStyleSheet(QString(
        "color: %1; font-size: 10px; padding: 2px 10px 4px;")
        .arg(pal.muted));
    quickWrapV->addWidget(fixTip);
    layout->addWidget(m_quickActionsWrap);

    // Insert/Replace/Copy mini row — also hidden by default, revealed
    // along with the quick-action grid by the same chevron toggle above.
    m_resultActionsWrap = new QWidget;
    m_resultActionsWrap->setVisible(false);
    auto *resultRow = new QHBoxLayout(m_resultActionsWrap);
    resultRow->setContentsMargins(8, 0, 8, 2);
    resultRow->setSpacing(4);
    auto *insertBtn = new QPushButton(tr("Insert at Cursor"));
    auto *replaceBtn = new QPushButton(tr("Replace Selection"));
    auto *copyBtn = new QPushButton(tr("Copy"));
    for (auto *b : {insertBtn, replaceBtn, copyBtn}) {
        b->setFixedHeight(22);
        b->setStyleSheet("font-size: 10px; color: #888; padding: 0 8px;");
        b->setMinimumWidth(b->fontMetrics().horizontalAdvance(b->text()) + 22);
        resultRow->addWidget(b);
    }
    resultRow->addStretch();
    layout->addWidget(m_resultActionsWrap);

    // Wire the chevron: ▸ → ▾ + reveal both wraps; reverse on uncheck.
    // Coding Mode's own handler still force-hides them; this toggle is
    // the user-controlled reveal when Coding Mode is off.
    connect(actionsToggle, &QPushButton::toggled, this, [this, actionsToggle](bool open) {
        actionsToggle->setText(open ? tr("▾ Quick actions") : tr("▸ Quick actions"));
        // Never unhide these when Coding Mode is on — Coding's whole point
        // is the minimal chat view. The chevron becomes a no-op visual
        // cue in that case.
        const bool coding = m_codingMode && m_codingMode->isChecked();
        if (m_quickActionsWrap)  m_quickActionsWrap->setVisible(open && !coding);
        if (m_resultActionsWrap) m_resultActionsWrap->setVisible(open && !coding);
    });

    // ─── ATTACHMENT CHIP (shown above input when a file is attached) ────
    m_attachmentChip = new QLabel("");
    m_attachmentChip->setStyleSheet(QString(
        "background: %1; color: %2; border-radius: 10px; "
        "padding: 4px 10px; margin: 0 8px; font-size: 11px;")
        .arg(pal.chromeBg, pal.accentText));
    m_attachmentChip->setFixedHeight(0);  // hidden until something attached
    m_attachmentChip->setVisible(false);
    layout->addWidget(m_attachmentChip);

    // ─── CONTEXT CHIP (v0.1.111) — shows what codebase context will be sent ─
    // A privacy/transparency strip above the input: a clickable summary of the
    // exact context block (current file + tabs + tree, with byte size) that
    // computeOutgoingContext will prepend, or "none sent" when the gates are
    // off. Clicking opens a popover with the literal bytes + per-source toggles.
    m_contextChipRow = new QWidget;
    auto *ctxLay = new QHBoxLayout(m_contextChipRow);
    ctxLay->setContentsMargins(8, 0, 8, 2);
    ctxLay->setSpacing(6);
    auto *ctxLabel = new QLabel(tr("Context:"));
    ctxLabel->setStyleSheet(QString("color:%1; background:transparent; font-size:11px;").arg(pal.muted));
    ctxLay->addWidget(ctxLabel);
    m_contextChip = new QPushButton(tr("none sent"));
    m_contextChip->setCursor(Qt::PointingHandCursor);
    m_contextChip->setStyleSheet(QString(
        "QPushButton{background:%1; color:%2; border:1px solid %3; border-radius:10px; "
        "padding:2px 10px; font-size:11px; text-align:left;} "
        "QPushButton:hover{border-color:%4;}")
        .arg(pal.chromeBg, pal.headerFg, pal.inputBorder, pal.accent));
    connect(m_contextChip, &QPushButton::clicked, this, &AIPanel::showContextPopover);
    ctxLay->addWidget(m_contextChip);
    ctxLay->addStretch(1);
    m_contextChipRow->setVisible(false);  // shown by refreshContextChips when relevant
    layout->addWidget(m_contextChipRow);

    // ─── INPUT BAR AT THE BOTTOM (like every real chat / SMS app) ───────
    auto *customRow = new QHBoxLayout;
    customRow->setContentsMargins(8, 6, 8, 8);
    customRow->setSpacing(6);

    // Attach button — accepts any file (images, PDF, DOCX, PPTX, text, code…)
    m_attachBtn = new QPushButton;
    m_attachBtn->setFixedSize(36, 36);
    m_attachBtn->setIcon(makePaperclipIcon(QColor("#D6DDD9")));
    m_attachBtn->setIconSize(QSize(20, 20));
    m_attachBtn->setText("");
    m_attachBtn->setStyleSheet(aiIconButtonStyle(QColor("#4EC9B0")));
    m_attachBtn->setToolTip(tr("Attach image, PDF, DOCX, PPTX, code, or any text file as context"));
    m_attachBtn->setAccessibleName(tr("Attach file"));
    customRow->addWidget(m_attachBtn);

    m_voiceBtn = new QPushButton;
    m_voiceBtn->setFixedSize(36, 36);
    m_voiceBtn->setAccessibleName(tr("Speech to text"));
    updateVoiceButtonVisual(false);
#ifdef Q_OS_LINUX
    // STT pipeline is arecord + whisper CLI — hide the button unless both exist.
    m_voiceBtn->setVisible(
        !QStandardPaths::findExecutable(QStringLiteral("arecord")).isEmpty() &&
        !QStandardPaths::findExecutable(QStringLiteral("whisper")).isEmpty());
#else
    m_voiceBtn->setVisible(false);
#endif
    customRow->addWidget(m_voiceBtn);

    // Multi-line, Cursor-style input — grows with content up to 6 lines,
    // scrolls after that. Enter sends, Shift+Enter inserts a newline
    // (standard chat-app semantics; handled in eventFilter below).
    m_customInput = new QPlainTextEdit;
    m_customInput->setPlaceholderText(tr("Ask anything about your code, or paste a snippet…"));
    m_customInput->setStyleSheet(QString(
        "QPlainTextEdit { background: %1; color: %2; border: 1px solid %3; "
        "border-radius: 12px; padding: 8px 14px; font-size: 13px; }"
        "QPlainTextEdit:focus { border: 1px solid %4; }")
        .arg(pal.inputBg, pal.inputText, pal.inputBorder, pal.inputFocus));
    m_customInput->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    m_customInput->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_customInput->setTabChangesFocus(true);
    m_customInput->setMinimumHeight(40);
    // v0.1.70 — bumped from 140 → 320. At 140 the first line of a 3-line
    // prompt scrolled out of view because the auto-grow path clamped at
    // 140 and the scrollbar took over. 320 fits ~14 lines comfortably
    // before the scrollbar kicks in.
    m_customInput->setMaximumHeight(320);
    // Suppress Qt's default scroll-area corner widget. Without this, the
    // Windows native style paints a small grey dot in the bottom-right
    // intersection where a horizontal scrollbar would sit (even though
    // we've set HorizontalScrollBarPolicy to AlwaysOff). Users reported
    // "what's that circle in the input box?" -- this kills it.
    m_customInput->setCornerWidget(nullptr);
    // Also disable the size-grip behaviour some Windows themes inherit
    // from the widget being inside a frame / dock.
    if (auto *vb = m_customInput->verticalScrollBar()) {
        vb->setStyleSheet("QScrollBar::add-line:vertical, "
                          "QScrollBar::sub-line:vertical { height: 0; }");
    }
    // Auto-grow: resize to fit content (including visually-wrapped long lines)
    // up to maximumHeight. Uses the document's rendered height rather than
    // blockCount() so a single typed line that wraps still triggers a grow.
    // Empty document collapses back to the 40px single-line default — that's
    // the post-Send / post-clear() behaviour the user expects.
    auto resizeInput = [this]() {
        m_customInput->document()->setTextWidth(
            m_customInput->viewport()->width());
        const int docH = qCeil(m_customInput->document()->size().height());
        const int padding = 18; // matches the 8px top/bottom padding + frame
        const int h = qBound(40, docH + padding, 320);
        m_customInput->setFixedHeight(h);
    };
    connect(m_customInput->document(), &QTextDocument::contentsChanged, this, resizeInput);
    // Enter = send, Shift+Enter = newline. The eventFilter() hook below
    // intercepts both Return key handling AND a Resize event so the
    // wrap-driven height recalculates when the dock is resized.
    m_customInput->installEventFilter(this);
    customRow->addWidget(m_customInput, 1);

    // v0.1.56 — `@file` mention picker. When the caret is in a word that
    // starts with `@` (and the `@` is on a word boundary, i.e. the char
    // before it is not alphanumeric), pop the completer. Picking inserts
    // `@<relative-path> ` into the input, replacing the typed `@xxx`.
    // Empty workspace → completer stays empty, no popup, no crash.
    {
        m_filementionCompleter = new QCompleter(this);
        m_filementionCompleter->setModel(new QStringListModel(m_filementionCompleter));
        m_filementionCompleter->setWidget(m_customInput);
        m_filementionCompleter->setCompletionMode(QCompleter::PopupCompletion);
        m_filementionCompleter->setCaseSensitivity(Qt::CaseInsensitive);
        m_filementionCompleter->setFilterMode(Qt::MatchContains);
        if (auto *popup = m_filementionCompleter->popup()) {
            popup->setObjectName("aiFileMentionPopup");
        }

        // Returns the `@…` token at the caret (without the leading `@`),
        // or an empty QString when the caret is not inside one. A token
        // is recognised when:
        //   * the previous non-token char is start-of-line or non-alnum
        //     (so "foo@bar" isn't treated as a mention)
        //   * the run of chars after `@` so far contains no whitespace
        auto mentionTokenAtCursor = [this]() -> QString {
            QTextCursor cur = m_customInput->textCursor();
            if (cur.hasSelection()) return QString();
            return aiMentionTokenAt(cur.block().text(), cur.positionInBlock());
        };

        // Open / refresh the completer popup when a mention token is
        // active at the caret. Closes silently when no token, no
        // workspace files, or no matches.
        auto refreshMentionPopup = [this, mentionTokenAtCursor]() {
            if (!m_filementionCompleter) return;
            const QString token = mentionTokenAtCursor();
            QAbstractItemView *popup = m_filementionCompleter->popup();
            if (token.isNull() || m_workspaceFilePaths.isEmpty()) {
                if (popup) popup->hide();
                return;
            }
            // Re-seed the model lazily — the workspace file list can
            // change between turns (e.g. user opened a different folder).
            auto *m = qobject_cast<QStringListModel*>(m_filementionCompleter->model());
            if (m) m->setStringList(m_workspaceFilePaths);
            m_filementionCompleter->setCompletionPrefix(token);
            // No matches → don't show the popup.
            if (m_filementionCompleter->completionCount() == 0) {
                if (popup) popup->hide();
                return;
            }
            // Anchor the popup to the caret, then size it to the input.
            QRect r = m_customInput->cursorRect();
            r.setWidth(qMax(220, m_customInput->width() - 20));
            m_filementionCompleter->complete(r);
        };

        connect(m_customInput->document(), &QTextDocument::contentsChanged,
                this, refreshMentionPopup);

        // Picking a file → replace the `@token` typed so far with
        // `@<path> ` and close the popup. The replacement is scoped to
        // the run from the active `@` up to the current caret.
        connect(m_filementionCompleter,
                QOverload<const QString &>::of(&QCompleter::activated),
                this, [this](const QString &chosen) {
            if (chosen.isEmpty()) return;
            QTextCursor cur = m_customInput->textCursor();
            const QString block = cur.block().text();
            const int pos = cur.positionInBlock();
            const int blockStart = cur.block().position();
            // Find the nearest `@` walking backwards.
            int i = pos - 1;
            while (i >= 0) {
                const QChar c = block.at(i);
                if (c == QLatin1Char('@')) break;
                if (c.isSpace()) { i = -1; break; }
                --i;
            }
            if (i < 0) {
                // Defensive: completer fired but we no longer see the
                // `@` (e.g. user backspaced). Just insert the token.
                cur.insertText(QString("@%1 ").arg(chosen));
                m_customInput->setTextCursor(cur);
                return;
            }
            cur.setPosition(blockStart + i);
            cur.setPosition(blockStart + pos, QTextCursor::KeepAnchor);
            cur.insertText(QString("@%1 ").arg(chosen));
            m_customInput->setTextCursor(cur);
        });
    }

    m_sendBtn = new QPushButton(tr("Send"));
    // Send and Stop: the English size at least, wider for a longer
    // translation ("Отправить", "Остановить" were cut off at fixed widths).
    m_sendBtn->setMinimumWidth(72);
    m_sendBtn->setFixedHeight(36);
    m_sendBtn->setStyleSheet(QString(
        "QPushButton { background: %1; color: white; border: none; "
        "border-radius: 18px; font-weight: bold; font-size: 13px; padding: 0 12px; }"
        "QPushButton:hover { background: %2; }"
        "QPushButton:pressed { background: %3; }"
        "QPushButton:disabled { background: %1; color: rgba(255,255,255,0.45); }")
        .arg(pal.userBg, pal.userBorder,
             aiIsDark() ? "#0A4F7C" : "#A55B40"));
    customRow->addWidget(m_sendBtn);

    m_stopBtn = new QPushButton(tr("Stop"));
    m_stopBtn->setMinimumWidth(56);
    m_stopBtn->setFixedHeight(36);
    m_stopBtn->setEnabled(false);
    m_stopBtn->setStyleSheet(QString(
        "QPushButton { background: %1; color: %2; border: 1px solid %3; border-radius: 18px; font-size: 12px; padding: 0 10px; }"
        "QPushButton:enabled { background: %4; color: white; border: 1px solid %5; }"
        "QPushButton:hover:enabled { background: %5; }")
        .arg(pal.btnBg, pal.muted, pal.btnBorder,
             pal.recBtnBg, pal.recBtnBorder));
    customRow->addWidget(m_stopBtn);
    layout->addLayout(customRow);

    // ─── v0.1.61 (Item 8) — Bottom 3-segment toggle ─────────────────────
    // Full-width row sitting BELOW the input bar. Replaces the previous
    // top-tabbed (Chat | Composer) split and brings the panel in line
    // with the iOS / Slack keyboard-accessory mental model: mode is a
    // property of the next message, not a destination. Works alongside
    // the existing Chat / Coding / Data intent selector at the top —
    // that one picks WHICH model gating + system-prompt layer applies;
    // this one picks how the CURRENT conversation should be presented
    // and which tool surface is active.
    //
    //   Chat    — plain conversation, no tools fire
    //   Compose — tools enabled but write_file / apply_diff are forced
    //             to dry_run → routed to the inline Edit Plan list
    //   Agent   — full autonomous loop (tools fire, edits hit disk)
    {
        auto *segWrap = new QHBoxLayout;
        segWrap->setContentsMargins(8, 0, 8, 8);
        segWrap->setSpacing(0);

        auto *segFrame = new QFrame;
        m_chatModeSegFrame = segFrame;
        segFrame->setStyleSheet(QString(
            "QFrame { background: %1; border: 1px solid %2; "
            "border-radius: 8px; }")
            .arg(pal.chromeBg, pal.btnBorder));
        auto *segLay = new QHBoxLayout(segFrame);
        segLay->setContentsMargins(2, 2, 2, 2);
        segLay->setSpacing(2);

        // Three segments share the same QSS but differ in corner radius
        // (rounded outer corners on the leftmost / rightmost only) and
        // accent colour while checked. Pattern mirrors the existing
        // Chat/Coding/Data row near line 875.
        auto makeSegBtn = [&pal](const QString &label,
                                 const QString &accentColor,
                                 const QString &tip,
                                 const QString &cornerRule) {
            auto *btn = new QPushButton(label);
            btn->setCheckable(true);
            btn->setCursor(Qt::PointingHandCursor);
            btn->setFixedHeight(26);
            btn->setToolTip(tip);
            btn->setStyleSheet(QString(
                "QPushButton { background: transparent; border: none; "
                "color: %1; font-size: 11px; font-weight: 600; padding: 4px 10px; "
                "%5 } "
                "QPushButton:hover { background: %2; color: %3; } "
                "QPushButton:checked { background: %4; color: white; }")
                .arg(pal.muted, pal.btnHover, pal.inputText,
                     accentColor, cornerRule));
            return btn;
        };

        m_chatSegBtn = makeSegBtn(tr("Ask", "AI segment: read-only"), pal.accent,
            tr("Ask — read-only. The AI can read workspace files on demand "
            "but never writes to disk. Picks how the CURRENT conversation "
            "behaves; the Chat / Coding / Data buttons above pick the AI INTENT."),
            "border-top-left-radius: 6px; border-bottom-left-radius: 6px;");
        m_composeSegBtn = makeSegBtn(tr("Compose", "AI segment: review edits"), QStringLiteral("#4EC9B0"),
            tr("Compose — tools enabled but write_file / apply_diff are "
            "forced to dry_run. Proposed edits land in the Edit Plan "
            "list (inline below the chat) for you to review + Apply."),
            "border-radius: 0;");
        m_agentSegBtn = makeSegBtn(tr("Agent", "AI segment: autonomous"), QStringLiteral("#E07B5A"),
            tr("Agent — the model runs tools in a loop. Reads run on "
            "their own; each write shows an Approve card before it "
            "touches disk."),
            "border-top-right-radius: 6px; border-bottom-right-radius: 6px;");

        auto *segGroup = new QButtonGroup(this);
        segGroup->setExclusive(true);
        segGroup->addButton(m_chatSegBtn,    static_cast<int>(ChatModeSegment::Chat));
        segGroup->addButton(m_composeSegBtn, static_cast<int>(ChatModeSegment::Compose));
        segGroup->addButton(m_agentSegBtn,   static_cast<int>(ChatModeSegment::Agent));

        segLay->addWidget(m_chatSegBtn,    1);
        segLay->addWidget(m_composeSegBtn, 1);
        segLay->addWidget(m_agentSegBtn,   1);

        segWrap->addWidget(segFrame, 1);

        // Default state — applyMode below will override based on the
        // active intent (Coding → Compose, Data → Chat, otherwise Chat).
        m_chatSegBtn->setChecked(true);

#if QT_VERSION >= QT_VERSION_CHECK(5, 15, 0)
        connect(segGroup, &QButtonGroup::idToggled, this,
                [this](int id, bool on) {
                    if (on) chatModeSelectorChanged(id);
                });
#else
        connect(segGroup,
                QOverload<int, bool>::of(&QButtonGroup::buttonToggled),
                this,
                [this](int id, bool on) {
                    if (on) chatModeSelectorChanged(id);
                });
#endif

        layout->addLayout(segWrap);
    }

    // Per-message anchorClicked connects are installed in aiAddAssistantCard
    // now (each assistant card has its own QTextBrowser body). The global
    // connect to m_output is obsolete — m_output is no longer used.

    // Wire attach button
    connect(m_attachBtn, &QPushButton::clicked, this, &AIPanel::attachFile);
    connect(m_voiceBtn, &QPushButton::clicked, this, &AIPanel::toggleSpeechToText);

    // Ollama client
    m_ollama = new OllamaClient(this);

    // v0.1.55 — capability-cache wiring (paired with the probe trigger
    // earlier in this constructor). Now that m_ollama exists, the two
    // signal connections are safe.
    connect(m_ollama, &OllamaClient::modelCapabilitiesLoaded, this,
        [this](const QString &, const QStringList &caps, const QString &key) {
            m_ollamaModelCaps.insert(key, caps);
            m_ollamaCapsFailed.remove(key);
            releaseHeldSend(key);
        });
    // A model replaced on the server under the same name: ask /api/show
    // again at the next send.
    connect(m_ollama, &OllamaClient::modelChangedOnServer, this,
        [this](const QString &, const QString &key) {
            m_ollamaModelCaps.remove(key);
            m_ollamaCapsFailed.remove(key);
        });
    connect(m_ollama, &OllamaClient::modelCapabilitiesError, this,
        [this](const QString &, const QString &, const QString &key) {
            // Cache an empty list so we don't hammer /api/show on every
            // keystroke when the model genuinely lacks capabilities
            // metadata. The substring allowlist still applies. A failed
            // re-probe keeps what an earlier answer said.
            if (!m_ollamaModelCaps.contains(key)) m_ollamaModelCaps.insert(key, QStringList());
            // ...but ask again at the next send: the probe also carries the
            // model's context window, and a failure is often transient.
            m_ollamaCapsFailed.insert(key);
            // A failure that took most of the wait is not waited for again; a
            // quick one (the usual HTTP error) costs the send nothing.
            if (key == m_heldSendKey && m_heldSendTimer
                    && m_heldSendTimer->remainingTime() < kProbeWaitMs / 2)
                m_probeWaitSpent.insert(key);
            releaseHeldSend(key);
        });

    connect(m_ollama, &OllamaClient::tokenReceived, this, [this](const QString &token) {
        if (!m_chatLayout) return;  // hardening: ignore tokens after panel teardown
        streamIntoAssistantBubble(token);
    });
    connect(m_ollama, &OllamaClient::finished, this, [this](const QString &response) {
        // The round's stream ended. Its tool calls may still be queued or
        // running: then the end is held and handled after them.
        if (roundToolsBusy()) {
            m_streamEndPending = true;
            m_streamEndSerial = m_turnSerial;
            m_streamEndText = response;
            return;
        }
        onRoundStreamEnded(response);
    });
    // v0.1.115 — mid-stream truncation. Per the wave-1 ORDER GUARANTEE,
    // finished(partial) has ALREADY run (endAssistantBubble finalized the
    // bubble) by the time this fires, and `partial` == what finished() carried,
    // so we neither re-append nor create a bubble — we mark the just-finalized
    // last assistant message and render a compact Retry notice under it.
    // We MUST mirror the finished() handler's own guards: if the turn is paused
    // on a write-approval card, or a tool-result flush is mid-flight, the turn
    // isn't really "done" for the user — defer (no-op) rather than nagging.
    // The request was trimmed to fit the context window: tell the user, and
    // let the model call an elided tool again without the repeat guard
    // refusing it.
    connect(m_ollama, &OllamaClient::contextTrimmed, this,
            [this](int elided, int dropped, int shrunk, int collapsed, int notShown,
                   int argsOmitted, const QJsonArray &calls) {
        for (const QJsonValue &v : calls) {
            const QJsonObject c = v.toObject();
            m_repeatGuard.forgetResult(AgentRepeatGuard::signature(
                c.value(QStringLiteral("name")).toString(), c.value(QStringLiteral("args")).toObject()));
        }
        int flags = 0;
        if (elided > 0) flags |= CtxElided;
        if (dropped > 0) flags |= CtxDropped;
        if (shrunk > 0) flags |= CtxShrunk;
        if (collapsed > 0) flags |= CtxCollapsed;
        if (notShown > 0) flags |= CtxNotShown;
        if (argsOmitted > 0) flags |= CtxArgsOmitted;
        noteContextEvent(flags);
    });
    // The turn no longer fits with tools: the request being sent is the
    // final, tool-less one, exactly like the one the call budget forces.
    connect(m_ollama, &OllamaClient::forcedFinalRound, this, [this]() {
        m_finalAnswerRound = true;
        noteContextEvent(CtxForcedFinal);
    });
    connect(m_ollama, &OllamaClient::promptTruncated, this, [this](int, int) {
        m_turnRaiseLimitHelps = m_ollama && m_ollama->windowLimitedBySettings();
        noteContextEvent(CtxPromptCut);
        // What we know of the model's window may be stale: ask again.
        if (m_ollama && m_ollama->backend() == OllamaClient::Ollama)
            m_ollamaCapsFailed.insert(m_ollama->capsKey(m_ollama->model()));
    });
    connect(m_ollama, &OllamaClient::finishedTruncated, this,
            [this](const QString &partial, const QString &reason) {
        Q_UNUSED(partial);
        // A reply cut by the window: what we know of it may be stale.
        if (reason.startsWith(QLatin1String("context-limit")) && m_ollama
                && m_ollama->backend() == OllamaClient::Ollama)
            m_ollamaCapsFailed.insert(m_ollama->capsKey(m_ollama->model()));
        if (m_pendingWriteApprovals > 0) return;                       // paused on user
        if (mutationsOfThisTurn() > 0) return;                         // an approved change runs
        if (roundToolsBusy() || m_streamEndPending) return;            // its tools still run
        if (m_toolsActiveThisTurn && !m_pendingToolResults.isEmpty())  // flush mid-flight
            return;
        m_truncatedActive = true;
        m_truncatedReason = reason;
        if (m_chatLayout) renderTranscript();  // hardening: only render if surface exists
    });
    // v0.1.35 — Tool-call from the model. Only recorded here: it runs from
    // the event loop (runQueuedToolCalls), never on the reply's call stack.
    connect(m_ollama, &OllamaClient::toolCallReceived, this, &AIPanel::queueToolCall);
    // Per-response stats: tokens + elapsed time. Wired to attach onto the
    // last Assistant message (the one we just finalised in endAssistantBubble)
    // and trigger a re-render so the bubble shows "1234 tokens · 2.3s".
    connect(m_ollama, &OllamaClient::responseStats, this,
            [this](int promptTokens, int evalTokens, qint64 elapsedMs) {
        QVector<ChatMessage> &msgs = activeMessages();
        if (msgs.isEmpty()) return;  // hardening: nothing to attach stats to
        for (int i = msgs.size() - 1; i >= 0; --i) {
            if (msgs[i].role == ChatMessage::Assistant) {
                msgs[i].promptTokens = promptTokens;
                msgs[i].evalTokens   = evalTokens;
                msgs[i].elapsedMs    = elapsedMs;
                break;
            }
        }
        scheduleChatSave();
        // v0.1.111 — responseStats fires synchronously right after finished().
        // If a write-approval card is pending, a re-render here would destroy
        // the just-created card (renderTranscript's teardown-guard) before the
        // user can click it — making the gate non-functional. Skip the render
        // while paused on the user; the stats are already stored on the message
        // and will show when the turn finalises (after Approve/Reject →
        // endAssistantBubble → renderTranscript). hardening: skip if surface gone.
        // The same while an approved change of this turn still runs (the
        // reply streamed so far would vanish until the turn ends).
        if (m_chatLayout && m_pendingWriteApprovals == 0 && mutationsOfThisTurn() == 0)
            renderTranscript();
    });
    connect(m_ollama, &OllamaClient::error, this, [this](const QString &msg) {
        // The turn ends here: its queued or running tools are dropped.
        abandonTurnWork();
        // v0.1.111 — a mid-stream error (e.g. dropped connection) after a write
        // tool-call must neutralise any open approval card too — otherwise it
        // stays clickable and a later Approve writes into a dead turn.
        cancelPendingWriteApprovals(QStringLiteral("stream-error"));
        // Nothing of this turn goes on: no results to send, no tool round.
        m_pendingToolResults = QJsonArray();
        m_toolsActiveThisTurn = false;
        m_toolCallsThisTurn = 0;
        m_toolCallsTotal = 0;
        m_toolRoundsThisTurn = 0;
        m_finalAnswerRound = false;
        m_turnWriteApprovalFile = false;
        endAssistantBubble();
        // hardening: surface even an empty error string with a generic notice
        // so a silent backend failure never becomes an invisible failure.
        appendErrorBubble(msg.isEmpty() ? tr("AI request failed.") : msg);
        settleStopButton();
    });
    connect(m_clearBtn, &QPushButton::clicked, this, &AIPanel::clearChat);

    // Dynamic model detection
    connect(m_ollama, &OllamaClient::modelsListed, this, [this](const QStringList &models) {
        if (!m_modelCombo) return;  // hardening: guard against teardown
        QString prev = m_modelCombo->currentText();
        m_modelCombo->clear();

        // v0.1.53 — when the user picks "llama.cpp (GGUF)" in the backend
        // dropdown, llama-server's /v1/models endpoint only returns the
        // single model that's currently loaded (or nothing if no server
        // is running). That's not a "list" the user can pick from. So we
        // augment the dropdown with a curated catalog of well-known GGUF
        // models — they pick one, then download + run llama-server with
        // that model. Each item's userData carries the HuggingFace direct-
        // download URL so a future "Download + start server" wizard can
        // pull the file. For now, the names + tooltips guide the user.
        const QString backendNow = Config::instance().aiBackend;
        const bool isLlamaCpp = backendNow.compare("llama.cpp", Qt::CaseInsensitive) == 0;

        if (isLlamaCpp) {
            // Group: actually-loaded model first (if any), then catalog.
            // When models.isEmpty() llama-server isn't running OR no GGUF
            // is loaded — make the dropdown items clearly read as
            // "download these to use", not "pick an available model".
            const bool serverDown = models.isEmpty();
            const bool serverInstalledHere =
                serverDown && (!QStandardPaths::findExecutable("llama-server").isEmpty() ||
                               !QStandardPaths::findExecutable("llamafile").isEmpty());
            if (!serverDown) {
                //: %1 = model name currently loaded in llama-server
                m_modelCombo->addItem(tr("● Loaded: %1").arg(models.first()));
                m_modelCombo->setItemData(0, models.first(), Qt::UserRole);
                m_modelCombo->insertSeparator(m_modelCombo->count());
            } else {
                // Disabled header reflects whether llama-server is on PATH
                // ("installed but not running") vs absent entirely.
                const QString header = serverInstalledHere
                    ? tr("— llama-server installed but not running · pick a GGUF below —")
                    : tr("— llama.cpp not installed · pick one to download a GGUF —");
                m_modelCombo->addItem(header);
                if (auto *m = qobject_cast<QStandardItemModel*>(m_modelCombo->model())) {
                    if (auto *it = m->item(0)) {
                        it->setFlags(it->flags() & ~Qt::ItemIsSelectable & ~Qt::ItemIsEnabled);
                    }
                }
                m_modelCombo->insertSeparator(m_modelCombo->count());
            }
            struct GgufEntry {
                const char *label;     // dropdown text
                const char *params;    // "1.5B" etc — for display
                const char *family;    // group separator
                const char *url;       // HuggingFace GGUF URL (Q4_K_M)
                const char *useCase;   // tooltip
            };
            static const GgufEntry CATALOG[] = {
                {"Qwen2.5-Coder 1.5B (Q4_K_M)", "1.5B", "Qwen — code",
                    "https://huggingface.co/Qwen/Qwen2.5-Coder-1.5B-Instruct-GGUF/resolve/main/qwen2.5-coder-1.5b-instruct-q4_k_m.gguf",
                    QT_TRANSLATE_NOOP("AIPanel", "Tiny code model — fast on CPU. ~1 GB. Great default.")},
                {"Qwen2.5-Coder 7B (Q4_K_M)", "7B", "Qwen — code",
                    "https://huggingface.co/Qwen/Qwen2.5-Coder-7B-Instruct-GGUF/resolve/main/qwen2.5-coder-7b-instruct-q4_k_m.gguf",
                    QT_TRANSLATE_NOOP("AIPanel", "Best small-model coding choice. ~4.7 GB.")},
                {"Qwen2.5-Coder 14B (Q4_K_M)", "14B", "Qwen — code",
                    "https://huggingface.co/Qwen/Qwen2.5-Coder-14B-Instruct-GGUF/resolve/main/qwen2.5-coder-14b-instruct-q4_k_m.gguf",
                    QT_TRANSLATE_NOOP("AIPanel", "Excellent code model — needs 16 GB+ RAM. ~8.4 GB.")},
                {"Qwen2.5 7B (Q4_K_M)", "7B", "Qwen — chat",
                    "https://huggingface.co/Qwen/Qwen2.5-7B-Instruct-GGUF/resolve/main/qwen2.5-7b-instruct-q4_k_m.gguf",
                    QT_TRANSLATE_NOOP("AIPanel", "General-purpose chat model from Alibaba.")},
                {"Llama 3.2 3B (Q4_K_M)", "3B", "Meta — small",
                    "https://huggingface.co/bartowski/Llama-3.2-3B-Instruct-GGUF/resolve/main/Llama-3.2-3B-Instruct-Q4_K_M.gguf",
                    QT_TRANSLATE_NOOP("AIPanel", "Small, fast Meta model. ~2 GB. Good for short chats.")},
                {"Llama 3.1 8B (Q4_K_M)", "8B", "Meta — chat",
                    "https://huggingface.co/bartowski/Meta-Llama-3.1-8B-Instruct-GGUF/resolve/main/Meta-Llama-3.1-8B-Instruct-Q4_K_M.gguf",
                    QT_TRANSLATE_NOOP("AIPanel", "Capable mid-size Meta model. ~4.9 GB.")},
                {"Phi-4 14B (Q4_K_M)", "14B", "Microsoft",
                    "https://huggingface.co/bartowski/phi-4-GGUF/resolve/main/phi-4-Q4_K_M.gguf",
                    QT_TRANSLATE_NOOP("AIPanel", "Microsoft's smart compact model. ~9 GB.")},
                {"Gemma 2 2B (Q4_K_M)", "2B", "Google",
                    "https://huggingface.co/bartowski/gemma-2-2b-it-GGUF/resolve/main/gemma-2-2b-it-Q4_K_M.gguf",
                    QT_TRANSLATE_NOOP("AIPanel", "Google's smallest Gemma — great on weak hardware. ~1.6 GB.")},
                {"Gemma 2 9B (Q4_K_M)", "9B", "Google",
                    "https://huggingface.co/bartowski/gemma-2-9b-it-GGUF/resolve/main/gemma-2-9b-it-Q4_K_M.gguf",
                    QT_TRANSLATE_NOOP("AIPanel", "Google's mid-size Gemma. ~5.8 GB.")},
                {"Mistral 7B Instruct v0.3 (Q4_K_M)", "7B", "Mistral",
                    "https://huggingface.co/bartowski/Mistral-7B-Instruct-v0.3-GGUF/resolve/main/Mistral-7B-Instruct-v0.3-Q4_K_M.gguf",
                    QT_TRANSLATE_NOOP("AIPanel", "Mistral's classic 7B chat model. ~4.4 GB.")},
                {"DeepSeek-Coder-V2-Lite (Q4_K_M)", "16B (MoE)", "DeepSeek",
                    "https://huggingface.co/bartowski/DeepSeek-Coder-V2-Lite-Instruct-GGUF/resolve/main/DeepSeek-Coder-V2-Lite-Instruct-Q4_K_M.gguf",
                    QT_TRANSLATE_NOOP("AIPanel", "MoE coding model — only 2.4B active params. ~10 GB.")},
                {"StarCoder2 3B (Q4_K_M)", "3B", "BigCode — code",
                    "https://huggingface.co/bartowski/starcoder2-3b-GGUF/resolve/main/starcoder2-3b-Q4_K_M.gguf",
                    QT_TRANSLATE_NOOP("AIPanel", "Compact code completion model. ~2 GB.")},
            };
            QString lastFamily;
            for (const auto &e : CATALOG) {
                const QString fam = QString::fromUtf8(e.family);
                if (fam != lastFamily) {
                    if (!lastFamily.isEmpty()) m_modelCombo->insertSeparator(m_modelCombo->count());
                    lastFamily = fam;
                }
                // Prefix with "↓ " when llama-server isn't running so each
                // dropdown row visually reads "download me" instead of
                // looking like an installed-and-ready option.
                const QString rawLabel = QString::fromUtf8(e.label);
                const QString label = serverDown
                    ? QStringLiteral("↓ ") + rawLabel
                    : rawLabel;
                m_modelCombo->addItem(label);
                const int idx = m_modelCombo->count() - 1;
                m_modelCombo->setItemData(idx, label, Qt::UserRole);
                m_modelCombo->setItemData(idx, QString::fromUtf8(e.url), Qt::UserRole + 1);
                m_modelCombo->setItemData(idx,
                    //: %1 = model, %2 = parameter count, %3 = RAM range, %4 = description, %5 = download URL
                    tr("%1 · %2 · %3 GB / RAM\n%4\n\nGGUF URL: %5")
                        .arg(QString::fromUtf8(e.label),
                             QString::fromUtf8(e.params),
                             QString::fromUtf8(e.params).startsWith("1") ? "1-2" :
                             QString::fromUtf8(e.params).startsWith("2") ? "2-3" :
                             QString::fromUtf8(e.params).startsWith("3") ? "3-4" :
                             QString::fromUtf8(e.params).startsWith("7") ? "5-8" : "8+",
                             tr(e.useCase),
                             QString::fromUtf8(e.url)),
                    Qt::ToolTipRole);
            }
            m_modelCombo->setEnabled(true);
            int restoreIdx = m_modelCombo->findText(prev);
            if (restoreIdx >= 0) m_modelCombo->setCurrentIndex(restoreIdx);
            // v0.1.56 — distinguish "not installed" from "installed but not
            // running". `which llama-server` is the cheap test; if the
            // binary is on PATH we can give a more accurate hint.
            const bool serverInstalled =
                !QStandardPaths::findExecutable("llama-server").isEmpty() ||
                !QStandardPaths::findExecutable("llamafile").isEmpty();
            QString status;
            if (!models.isEmpty()) {
                status = tr("llama.cpp · loaded %1 · plus %2 catalog options below")
                            .arg(models.first()).arg(sizeof(CATALOG)/sizeof(CATALOG[0]));
            } else if (serverInstalled) {
                status = tr("llama-server is installed but not running. "
                                 "Pick a GGUF below and run `llama-server -m <file>`, "
                                 "then click ↻.");
            } else {
                status = tr("llama.cpp not installed. Install it (brew install "
                                 "llama.cpp · or build from github.com/ggml-org/llama.cpp), "
                                 "pick a GGUF below, and run `llama-server -m <file>`.");
            }
            setStatus(status, false);
            decorateModelsByMode();
            return;
        }

        // v0.1.53 — curated catalogs for cloud + local OpenAI-compat backends.
        // Prepended ABOVE whatever the live /v1/models returned, so the user
        // sees the recommended picks without losing access to everything else
        // the server reports. Each entry's tooltip explains cost / capability
        // tradeoff so users don't have to memorise model slugs.
        const QString baseUrl = Config::instance().aiBaseUrl;
        const bool isOpenRouter = baseUrl.contains("openrouter", Qt::CaseInsensitive);
        const bool isOpenAI     = baseUrl.contains("openai.com", Qt::CaseInsensitive);

        // v0.1.55 — for cloud OpenAI-compat backends we DON'T render any
        // hardcoded catalog any more. The flat `models` list arriving here
        // (just IDs) is too sparse for a useful tree — we wait for the
        // richer data via modelsListedRich and group it there. If the
        // probe failed entirely (modelsError fires), the disk cache loader
        // populates the dropdown from a previous successful fetch.
        if (isOpenRouter || isOpenAI) {
            if (models.isEmpty()) {
                addModelPlaceholder(m_modelCombo, isOpenRouter
                    //: AI panel model box while the OpenRouter model list loads.
                    ? tr("(loading OpenRouter catalog…)")
                    //: AI panel model box while the OpenAI model list loads.
                    : tr("(loading OpenAI catalog…)"), LoadingCatalog);
                m_modelCombo->setEnabled(false);
            } else {
                m_modelCombo->addItems(models);
                m_modelCombo->setEnabled(true);
            }
            // Status will be set by the rich handler once the grouped tree
            // is rendered, OR by modelsError when the cache fallback kicks
            // in. Don't overwrite it here.
            decorateModelsByMode();
            return;
        }

        if (models.isEmpty()) {
            //: AI panel model box: Ollama runs but has no models.
            addModelPlaceholder(m_modelCombo, tr("(no models installed)"), NoModels);
            m_modelCombo->setEnabled(false);
            setStatus(tr("Ollama running but no models. Pull a small one: "
                      "ollama pull qwen2.5-coder:3b"), true);
        } else {
            m_modelCombo->addItems(models);
            m_modelCombo->setEnabled(true);
            // Auto-pick the most CPU-friendly small model on first run.
            // Priority: qwen2.5-coder:3b > qwen2.5:3b > gemma2:2b > llama3.2:3b
            // > gemma3:4b > qwen2.5:7b > anything else. This matters on CPU-
            // only / 16 GB RAM laptops where a 7B+ model will swap to disk.
            auto pickPreferred = [&models]() -> int {
                const QStringList priority = {
                    "qwen2.5-coder:3b", "qwen2.5-coder:1.5b",
                    "qwen2.5:3b", "qwen2.5:1.5b",
                    "gemma2:2b", "gemma3:4b", "gemma3:2b",
                    "llama3.2:3b", "llama3.2:1b",
                    "phi3.5:3.8b", "phi3:mini",
                    "qwen2.5-coder:7b", "qwen2.5:7b",
                    "codellama:7b", "mistral:7b"
                };
                for (const QString &p : priority) {
                    int idx = models.indexOf(p);
                    if (idx >= 0) return idx;
                }
                return 0;
            };
            int idx = m_modelCombo->findText(prev);
            if (idx < 0) idx = pickPreferred();
            m_modelCombo->setCurrentIndex(idx);
            //: %n = number of models, %1 = selected model
            setStatus(tr("Ollama: %n model(s) detected · using %1", nullptr, int(models.size()))
                          .arg(m_modelCombo->currentText()), false);
        }
        decorateModelsByMode();
    });
    // v0.1.54 — dispatch the offline message by backend AND keep the
    // curated catalog usable for backends where it makes sense even
    // without a live probe (llama.cpp catalog, OpenRouter / OpenAI
    // curated picks). Pre-fix this handler unconditionally cleared and
    // disabled the combo, killing the catalog logic added in v0.1.53.
    // v0.1.55 — live tree-grouped renderer for OpenRouter / OpenAI. Fires
    // when the rich /v1/models response arrives. Groups by provider prefix
    // (anthropic / openai / google / meta-llama / mistralai / qwen / x-ai
    // / minimax / moonshotai / deepseek / nvidia / others), renders
    // section headers + per-model entries with price suffix, caches the
    // raw array to disk so subsequent offline launches show the last
    // known catalog. The user can still type a custom model id in the
    // editable combo (setEditable(true) above) — that bypasses the tree
    // entirely.
    connect(m_ollama, &OllamaClient::modelsListedRich, this,
            [this](const QJsonArray &dataArr) {
        const QString baseUrl = Config::instance().aiBaseUrl;
        const bool isOpenRouter = baseUrl.contains("openrouter", Qt::CaseInsensitive);
        const bool isOpenAI     = baseUrl.contains("openai.com", Qt::CaseInsensitive);
        if (!isOpenRouter && !isOpenAI) return;

        renderGroupedModelTree(dataArr);
        // Cache the raw response so a future offline launch falls back to
        // the last successful fetch.
        const QString cacheDir = QStandardPaths::writableLocation(
            QStandardPaths::ConfigLocation) + "/notepatra/cache";
        QDir().mkpath(cacheDir);
        const QString cacheFile = cacheDir + "/" +
            (isOpenRouter ? "openrouter-models.json" : "openai-models.json");
        QJsonObject cache;
        cache["fetched"] = QDateTime::currentSecsSinceEpoch();
        cache["data"] = dataArr;
        QFile f(cacheFile);
        if (f.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
            f.write(QJsonDocument(cache).toJson(QJsonDocument::Compact));
            f.close();
        }
    });

    connect(m_ollama, &OllamaClient::modelsError, this, [this](const QString &reason) {
        Q_UNUSED(reason);
        if (!m_modelCombo) return;  // hardening: skip if dropdown gone
        const QString backend = Config::instance().aiBackend;
        const QString baseUrl = Config::instance().aiBaseUrl;
        const bool isLlamaCpp   = backend.compare("llama.cpp", Qt::CaseInsensitive) == 0;
        const bool isOpenRouter = baseUrl.contains("openrouter", Qt::CaseInsensitive);
        const bool isOpenAI     = baseUrl.contains("openai.com", Qt::CaseInsensitive);

        if (isOpenRouter || isOpenAI) {
            // v0.1.55 — for cloud backends, fall back to the last cached
            // /v1/models response if any (per the user's "only list if
            // API succeeds" rule, the cache only exists when a previous
            // fetch was successful, so this is safe). No hardcoded list.
            const QString cacheDir = QStandardPaths::writableLocation(
                QStandardPaths::ConfigLocation) + "/notepatra/cache";
            const QString cacheFile = cacheDir + "/" +
                (isOpenRouter ? "openrouter-models.json" : "openai-models.json");
            QFile f(cacheFile);
            if (f.exists() && f.open(QIODevice::ReadOnly)) {
                QJsonDocument doc = QJsonDocument::fromJson(f.readAll());
                f.close();
                const qint64 fetched = doc.object().value("fetched").toVariant().toLongLong();
                const QJsonArray dataArr = doc.object().value("data").toArray();
                if (!dataArr.isEmpty()) {
                    renderGroupedModelTree(dataArr);
                    const qint64 ageH = (QDateTime::currentSecsSinceEpoch() - fetched) / 3600;
                    //: %1 = provider, %2 = model count, %3 = age in hours, %4 = API host
                    setStatus(tr("Showing cached %1 catalog (%2 models, %3 h old). "
                                      "Click ↻ to refresh from %4 API.")
                                  .arg(isOpenRouter ? "OpenRouter" : "OpenAI")
                                  .arg(dataArr.size()).arg(ageH)
                                  .arg(isOpenRouter ? "openrouter.ai" : "api.openai.com"),
                              false);
                    return;
                }
            }
            // No cache and no live data → empty editable combo. User can
            // still type a custom model id by hand.
            m_modelCombo->clear();
            m_modelCombo->setEditable(true);
            m_modelCombo->setEnabled(true);
            setStatus(isOpenRouter
                  ? tr("OpenRouter API unreachable — paste API key + click ↻, "
                       "or type a custom model id (e.g. anthropic/claude-3.5-sonnet)")
                  : tr("OpenAI API unreachable — paste API key + click ↻, "
                       "or type a custom model id (e.g. gpt-4o)"),
                true);
            return;
        }

        if (isLlamaCpp) {
            // llama.cpp catalog stays usable when server is offline (those
            // models are downloadable via tooltip URL, server-independent).
            emit m_ollama->modelsListed(QStringList());
            setStatus(tr("llama.cpp not running — pick a model below and run "
                         "`llama-server -m <file>`"),
                      false);
            return;
        }

        // Default = Ollama offline. (LM Studio / Jan paths were removed in
        // v0.1.54 since those backends are no longer in the dropdown.)
        m_modelCombo->clear();
        //: AI panel model box: the Ollama server does not answer.
        addModelPlaceholder(m_modelCombo, tr("(Ollama offline)"), Offline);
        m_modelCombo->setEnabled(false);
        setStatus(tr("Run `ollama serve` (or start the Ollama app); then "
                     "click ↻ to refresh"), true);
    });
    connect(m_refreshBtn, &QPushButton::clicked, this, [this]() {
        // The user asks the server again: what its reports taught the size
        // estimate starts over (a model list may carry no digest to say a
        // model was replaced).
        if (m_ollama) m_ollama->forgetEstimateFactors();
        refreshModels();
    });

    // Kick off initial detection
    QTimer::singleShot(100, this, &AIPanel::refreshModels);

    // Connect buttons
    connect(explainBtn, &QPushButton::clicked, this, [this]() { sendPrompt("explain"); });
    connect(fixBugsBtn, &QPushButton::clicked, this, [this]() { sendPrompt("bugs"); });
    connect(refactorBtn, &QPushButton::clicked, this, [this]() { sendPrompt("refactor"); });
    connect(testsBtn, &QPushButton::clicked, this, [this]() { sendPrompt("tests"); });
    connect(commentBtn, &QPushButton::clicked, this, [this]() { sendPrompt("comment"); });
    connect(docBtn, &QPushButton::clicked, this, [this]() { sendPrompt("docs"); });
    connect(optimizeBtn, &QPushButton::clicked, this, [this]() { sendPrompt("optimize"); });
    connect(translateBtn, &QPushButton::clicked, this, [this]() { sendPrompt("translate"); });
    // v0.1.40 strict-prompt format-fix actions.
    connect(fixJsonBtn, &QPushButton::clicked, this, [this]() { sendPrompt("fix-json"); });
    connect(fixHtmlBtn, &QPushButton::clicked, this, [this]() { sendPrompt("fix-html"); });
    connect(fixSqlBtn,  &QPushButton::clicked, this, [this]() { sendPrompt("fix-sql"); });
    connect(m_sendBtn, &QPushButton::clicked, this, [this]() {
        if (!m_customInput->toPlainText().trimmed().isEmpty()) sendPrompt("custom");
    });
    // Enter-to-send wiring lives in eventFilter() — the event filter
    // intercepts Return (no modifier) on the QPlainTextEdit and fires
    // this click. Shift+Return falls through and inserts a newline.
    // OllamaClient::cancel() disconnects + aborts the reply silently — no
    // finished/error signal fires after that. So the streaming card would
    // stay active with the live-stats timer still ticking. stopActiveRun
    // cancels the reply and ends the bubble cleanly + stops the timer.
    connect(m_stopBtn, &QPushButton::clicked, this, &AIPanel::stopActiveRun);
    connect(insertBtn, &QPushButton::clicked, this, [this]() {
        if (!m_lastResponse.isEmpty()) emit insertText(m_lastResponse);
    });
    connect(replaceBtn, &QPushButton::clicked, this, [this]() {
        if (!m_lastResponse.isEmpty()) emit replaceSelection(m_lastResponse);
    });
    connect(copyBtn, &QPushButton::clicked, this, [this]() {
        if (!m_lastResponse.isEmpty()) QApplication::clipboard()->setText(m_lastResponse);
    });

    // ─── Initial mode (v0.1.48) ──────────────────────────────────────────
    // All UI is now constructed (m_customInput, m_quickActionsWrap,
    // m_chatLayout, etc.). Picking the initial mode here fires the
    // QButtonGroup::toggled handler, which calls the applyMode lambda that
    // syncs every dependent widget. Persisted aiDataMode wins; otherwise
    // Chat is the default.
    if (Config::instance().aiDataMode && m_dataMode) {
        m_dataMode->setChecked(true);
    } else if (m_chatMode) {
        m_chatMode->setChecked(true);
    }

    // v0.1.59 — initial state. The dropdown almost always says
    // "(detecting…)" at this point (Ollama probe is in flight, OpenAI/
    // OpenRouter catalog is loading, etc.), so the input should start
    // disabled. The currentTextChanged connect installed earlier will
    // re-fire and enable it once a real model name lands.
    updateInputAvailability();

    // A new interface language: the header, the context chips and the chat
    // cards are put together in code, so they are rebuilt as on a theme
    // change (the conversation, the typed prompt and any approval wait).
    UiRetranslate::onSwitch(this, [this]() {
        refreshModeHeader();
        refreshContextChips();
        renderTranscript();
    });
}

bool AIPanel::isCodingMode() const {
    return m_codingMode && m_codingMode->isChecked();
}

void AIPanel::setContext(const QString &selectedText, const QString &filePath, const QString &language) {
    // Legacy 3-arg path — keep working for callers that haven't moved to
    // setWorkspaceContext yet. We treat the passed selected text as both
    // the selection context AND the "current file text" so older call
    // sites still produce the same prompt as before.
    m_context = selectedText;
    m_contextIsSelection = !selectedText.isEmpty();
    m_language = language;
    m_currentFilePath = filePath;
    m_currentFileText = selectedText;
    m_openTabs.clear();
    m_workspaceRoot.clear();
}

void AIPanel::setWorkspaceContext(const QString &selectedText,
                                  const QString &currentFilePath,
                                  const QString &language,
                                  const QString &currentFileText,
                                  const QVector<OpenTabInfo> &openTabs,
                                  const QString &workspaceRoot,
                                  const QStringList &workspaceFilePaths) {
    // m_context is what the quick-action templates wrap in triple backticks
    // (Explain / Refactor / …). Prefer the live selection; otherwise fall
    // back to the whole current file so those actions still have something
    // to chew on.
    //
    // v0.1.38: track whether m_context is a real selection or a whole-file
    // fallback. The "custom" chat action uses m_contextIsSelection to
    // decide whether to inline m_context into the prompt — pre-v0.1.38 it
    // ALWAYS appended m_context, which meant a casual "hi" got the entire
    // current file dumped after it. Quick-action templates (Explain etc.)
    // still always inline m_context because they need code context to make
    // sense.
    m_contextIsSelection = !selectedText.isEmpty();
    m_context = m_contextIsSelection ? selectedText : currentFileText;
    m_language = language;
    m_currentFilePath = currentFilePath;
    m_currentFileText = currentFileText;
    m_openTabs = openTabs;
    const QString prevWorkspace = m_workspaceRoot;
    m_workspaceRoot = workspaceRoot;
    m_workspaceFilePaths = workspaceFilePaths;

    // Slice C — keep the Edit Plan's workspace root in sync so the per-row
    // path label renders relative to the project (instead of dumping a
    // full /home/.../project/src/foo.cpp on every row).
    if (m_editPlan) m_editPlan->setWorkspaceRoot(workspaceRoot);

    // v0.1.39 — when the workspace root changes, swap to the per-workspace
    // chat history file. (Re-)compute the on-disk path; if a saved file
    // exists, load it and re-render the transcript.
    if (workspaceRoot != prevWorkspace) {
        // v0.1.114 (B1, item 6) — a workspace change replaces the conversation
        // history; discard any open approval (belongs to the old workspace) with
        // a structured cancel BEFORE the transcript is reloaded/re-rendered.
        if (!m_openApprovals.isEmpty())
            cancelPendingWriteApprovals(QStringLiteral("workspace-changed"));
        // Project commands ran in the old folder: stopped, their cards and
        // "allow again" grants forgotten with that conversation.
        stopRunningCommands(QStringLiteral("turn-ended"));
        forgetCommandCards(nullptr);
        updateChatHistoryPath();
        if (!m_chatHistoryPath.isEmpty() && QFileInfo::exists(m_chatHistoryPath)) {
            loadChatHistory();
            renderTranscript();
        }
    }

    // v0.1.111 — the context chip reflects the freshest workspace state.
    refreshContextChips();
}

bool AIPanel::detectingModels() const {
    return m_modelCombo && currentPlaceholder(m_modelCombo) == Detecting;
}

void AIPanel::refreshModels() {
    if (!m_ollama) {  // hardening: guard m_ollama (refreshModels can fire from QTimer::singleShot before ctor wires it up)
        setStatus(tr("AI client not ready"), true);
        return;
    }
    setStatus(tr("Detecting Ollama models..."), false);
    m_ollama->listModels();
}

void AIPanel::setStatus(const QString &text, bool isError) {
    if (!m_statusLabel) return;  // hardening: guard m_statusLabel (status calls happen during teardown / early ctor)
    m_statusLabel->setText(text);
    // v0.1.54 — theme-aware status colours. The previous hard-coded
    // #4EC9B0 (mint/teal) and #F48771 (salmon) read fine on Dark but
    // washed out badly on Light theme — the user reported the
    // "llama.cpp not running" hint was barely visible.
    const bool dark = aiIsDark();
    const QString successFg = dark ? QStringLiteral("#4EC9B0")
                                   : QStringLiteral("#1B7A3E");
    const QString errorFg   = dark ? QStringLiteral("#F48771")
                                   : QStringLiteral("#B92E1B");
    m_statusLabel->setStyleSheet(QString(
        "color: %1; padding: 2px 8px; font-size: 12px; font-weight: 500;")
        .arg(isError ? errorFg : successFg));
}

// v0.1.56 — `@file` mention resolver. Scans `userText` (which is the
// outgoing prompt, NOT the visible bubble) for `@<path>` tokens at word
// boundaries, resolves each via AiTools::resolveSafePath against
// m_workspaceRoot, reads the file (cap 64 KB / file, 256 KB total
// across all mentions), and appends each as
//   \n\n[file: <relpath>]\n<content>\n[end file]
// to `userText`. The function is a no-op when:
//   * the workspace root is empty (no folder open), OR
//   * no `@<path>` tokens are found, OR
//   * resolveSafePath rejects every mention (e.g. user typed a path
//     outside the workspace, or the file disappeared between the time
//     the picker was shown and Send).
// Mentions that fail to resolve are silently dropped from the prompt
// payload but the bare `@<path>` token still ships in the visible bubble
// so the user can see what they tried to attach.
void AIPanel::resolveFileMentions(QString &userText) {
    if (m_workspaceRoot.isEmpty()) return;

    static const qint64 PER_FILE_CAP   = 64 * 1024;   // 64 KB / file
    static const qint64 TOTAL_CAP      = 256 * 1024;  // 256 KB across all

    // Match `@<path>` where the leading `@` is on a word boundary (start
    // of string OR preceded by whitespace / non-alnum). The path body
    // accepts characters that are typically legal in relative POSIX
    // paths: letters, digits, `_`, `-`, `.`, `/`. We deliberately stop
    // at whitespace and at most punctuation that is typically NOT in a
    // path (commas, parentheses, quotes), so trailing punctuation in
    // the user's sentence ("see @foo.py.") doesn't get sucked into the
    // token.
    static const QRegularExpression mentionRx(
        QStringLiteral("(?:^|[^A-Za-z0-9_])@([A-Za-z0-9_\\-./]+)"));

    QSet<QString> seen;          // dedupe — pasting "@foo.py @foo.py" reads once
    qint64 totalBytes = 0;

    auto it = mentionRx.globalMatch(userText);
    while (it.hasNext()) {
        const QRegularExpressionMatch m = it.next();
        const QString rel = m.captured(1);
        if (rel.isEmpty()) continue;
        if (seen.contains(rel)) continue;
        seen.insert(rel);

        // Workspace-anchor + symlink + deny-list checks.
        QString canonical;
        QString errorKind;
        if (!AiTools::resolveSafePath(rel, m_workspaceRoot, &canonical, &errorKind))
            continue;

        QFileInfo fi(canonical);
        if (!fi.isFile() || !fi.isReadable()) continue;

        QFile f(canonical);
        if (!f.open(QIODevice::ReadOnly)) continue;

        // Per-file cap. Reading PER_FILE_CAP+1 lets us know whether the
        // file was truncated, so we can flag it to the model.
        const QByteArray raw = f.read(PER_FILE_CAP + 1);
        f.close();

        QByteArray contentBytes = raw;
        bool truncated = false;
        if (contentBytes.size() > PER_FILE_CAP) {
            contentBytes.truncate(PER_FILE_CAP);
            truncated = true;
        }

        // Total-cap gate. If this file would push us over the global
        // budget, skip it entirely (better than silently truncating a
        // file the user explicitly mentioned to half its size).
        if (totalBytes + contentBytes.size() > TOTAL_CAP) continue;
        totalBytes += contentBytes.size();

        const QString content = QString::fromUtf8(contentBytes);
        userText += QStringLiteral("\n\n[file: %1]\n%2%3\n[end file]")
                        .arg(rel,
                             content,
                             truncated ? QStringLiteral("\n... (truncated)")
                                       : QString());
    }
}

static QString findFirstExecutable(const QStringList &candidates) {
    for (const QString &candidate : candidates) {
        const QString path = QStandardPaths::findExecutable(candidate);
        if (!path.isEmpty()) return path;
    }
    return QString();
}

// Read a file and return its content suitable for embedding in a chat
// prompt. For images, returns the base64 of the image (with imageOut set).
// For text-like files, returns plain text. For PDF/DOCX/PPTX/XLSX, tries
// to extract text using system tools (pdftotext, unzip+grep). Returns
// empty string + sets reasonOut on failure.
static QString extractFileContent(const QString &path, const QString &kind,
                                  QString &imageBase64Out, QString &reasonOut) {
    imageBase64Out.clear();
    reasonOut.clear();
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) {
        reasonOut = QCoreApplication::translate("AIPanel", "could not open file");
        return QString();
    }

    if (kind == "image") {
        // Load as QImage, re-encode as PNG (predictable format), base64
        QImage img;
        if (!img.loadFromData(f.readAll())) {
            reasonOut = QCoreApplication::translate("AIPanel", "image format not recognised by Qt");
            return QString();
        }
        // Downscale very large images so we don't blow Ollama's context
        if (img.width() > 1280 || img.height() > 1280) {
            img = img.scaled(1280, 1280, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        }
        QByteArray bytes;
        QBuffer buf(&bytes);
        buf.open(QIODevice::WriteOnly);
        img.save(&buf, "PNG");
        imageBase64Out = QString::fromLatin1(bytes.toBase64());
        return QString();   // image goes via images field, not the prompt
    }

    if (kind == "text") {
        const QByteArray data = f.readAll();
        // Decoded by its BOM (a UTF-16 file was read as UTF-8 and became
        // mojibake), then capped at 100 KB of UTF-8 on a character /
        // cluster boundary to avoid blowing the context window.
        bool cut = false;
        const QString text = NpText::decodeCapped(data, 100 * 1024, &cut);
        if (cut)
            reasonOut = QCoreApplication::translate("AIPanel", "file is %1 KB — truncated to 100 KB").arg(data.size() / 1024);
        return text;
    }

    if (kind == "pdf") {
        f.close();
        // pdftotext is part of poppler-utils, usually preinstalled on Linux
        QProcess p;
        p.start("pdftotext", {"-layout", path, "-"});
        if (!p.waitForStarted(1500)) {
            reasonOut = QCoreApplication::translate("AIPanel", "pdftotext not installed (apt install poppler-utils)");
            return QString();
        }
        p.waitForFinished(15000);
        QByteArray text = p.readAllStandardOutput();
        if (text.isEmpty()) {
            reasonOut = QCoreApplication::translate("AIPanel", "PDF text extraction returned empty (scanned PDF?)");
            return QString();
        }
        return QString::fromUtf8(NpText::utf8PrefixAtGrapheme(text, 100 * 1024));
    }

    if (kind == "docx" || kind == "pptx" || kind == "xlsx") {
        f.close();
        // Office files are zip archives — extract the main XML and strip tags
        QString innerPath;
        if (kind == "docx") innerPath = "word/document.xml";
        else if (kind == "pptx") innerPath = "ppt/slides/slide1.xml";  // simple: first slide only
        else innerPath = "xl/sharedStrings.xml";
        QProcess p;
        p.start("unzip", {"-p", path, innerPath});
        if (!p.waitForStarted(1500)) {
            reasonOut = QCoreApplication::translate("AIPanel", "unzip not installed (apt install unzip)");
            return QString();
        }
        p.waitForFinished(15000);
        QByteArray xml = p.readAllStandardOutput();
        if (xml.isEmpty()) {
            reasonOut = QCoreApplication::translate("AIPanel", "could not extract %1 from %2").arg(innerPath, path);
            return QString();
        }
        // Strip XML tags crudely — good enough for prompt context
        QString text = QString::fromUtf8(xml);
        text.replace(QRegularExpression("<[^>]+>"), " ");
        text.replace(QRegularExpression("\\s+"), " ");
        text = text.trimmed();
        return NpText::truncateAtGrapheme(text, 100 * 1024);
    }

    reasonOut = QCoreApplication::translate("AIPanel", "unsupported file kind: %1").arg(kind);
    return QString();
}

bool AIPanel::eventFilter(QObject *obj, QEvent *evt) {
    // v0.1.61 — model dropdown enable/disable transitions retrigger the
    // input gate. See the installEventFilter call where m_modelCombo is
    // created for the full rationale. Defer to next event-loop tick so any
    // currentText change that came along with the enable lands first.
    if (obj == m_modelCombo && evt->type() == QEvent::EnabledChange) {
        QTimer::singleShot(0, this, [this]() { updateInputAvailability(); });
        return false;  // don't swallow — let the widget process the event
    }
    if (obj == m_attachmentChip && evt->type() == QEvent::MouseButtonPress) {
        // Click on the chip → clear the attachment
        m_pendingFilePath.clear();
        m_pendingFileKind.clear();
        m_attachmentChip->setText("");
        m_attachmentChip->setVisible(false);
        m_attachmentChip->setFixedHeight(0);
        setStatus(tr("Attachment removed"), false);
        return true;
    }
    // Cursor / Copilot / ChatGPT semantics for the multi-line input:
    //   Enter          → send
    //   Shift+Enter    → insert a newline (default QPlainTextEdit behaviour)
    //   Ctrl+Enter     → send (alias, for people used to Slack / Linear)
    if (obj == m_customInput && evt->type() == QEvent::KeyPress) {
        auto *ke = static_cast<QKeyEvent*>(evt);
        const int key = ke->key();
        const Qt::KeyboardModifiers mods = ke->modifiers();
        const bool isEnter = (key == Qt::Key_Return || key == Qt::Key_Enter);
        if (isEnter && !(mods & Qt::ShiftModifier)) {
            if (!m_customInput->toPlainText().trimmed().isEmpty())
                sendPrompt("custom");
            return true;   // swallow the keypress; don't insert a newline
        }
        // v0.1.115 (item 2a) — Esc while the input is focused hides the whole
        // AI panel, BUT only when nothing more local wants the key first:
        //   * an open @file completion popup owns Esc (dismiss the popup)
        //   * a pending approval card must be decided, not bypassed
        //   * a live text selection: Esc should clear it, not hide the panel
        if (key == Qt::Key_Escape) {
            const bool popupOpen = m_filementionCompleter
                && m_filementionCompleter->popup()
                && m_filementionCompleter->popup()->isVisible();
            const bool hasSelection = m_customInput->textCursor().hasSelection();
            if (!popupOpen && !hasSelection && m_openApprovals.isEmpty()) {
                emit closeDockRequested();
                return true;
            }
        }
    }
    // v0.1.115 (item 2d) — inline write/SQL approval card keyboard control.
    // A key ignored by a focused child button propagates up to its parent
    // (the card), so an event filter on the card sees Enter/Esc regardless of
    // which of the three buttons currently holds focus: Enter = Approve,
    // Esc = Deny. The card is matched back to its record via the button's
    // parent so multiple open cards each resolve independently.
    // A project-command card: Esc = Don't run from anywhere in it; Enter runs
    // only from the Run button itself (Enter in the command field edits it).
    if (evt->type() == QEvent::KeyPress && obj->isWidgetType()
        && obj->objectName() == QLatin1String("commandApprovalCard")) {
        auto *ke = static_cast<QKeyEvent *>(evt);
        const int key = ke->key();
        for (const auto &pa : qAsConst(m_openApprovals)) {
            if (!pa || pa->kind != PendingApproval::Kind::Command || !pa->approveBtn
                || pa->approveBtn->parentWidget() != obj || !pa->decided || *pa->decided)
                continue;
            if (key == Qt::Key_Escape) {
                resolveCommandApproval(pa, false);
                return true;
            }
            if ((key == Qt::Key_Return || key == Qt::Key_Enter)
                && QApplication::focusWidget() == pa->approveBtn) {
                if (pa->approveBtn->isEnabled()) resolveCommandApproval(pa, true);
                return true;
            }
        }
    }
    if (evt->type() == QEvent::KeyPress && obj->isWidgetType()
        && obj->objectName() == QLatin1String("writeApprovalCard")) {
        auto *ke = static_cast<QKeyEvent*>(evt);
        const int key = ke->key();
        if (key == Qt::Key_Return || key == Qt::Key_Enter
            || key == Qt::Key_Escape) {
            for (const auto &pa : qAsConst(m_openApprovals)) {
                if (pa && pa->approveBtn && pa->approveBtn->parentWidget() == obj
                    && pa->decided && !*pa->decided) {
                    resolveApproval(pa, key != Qt::Key_Escape);
                    return true;
                }
            }
        }
    }
    return QWidget::eventFilter(obj, evt);
}

void AIPanel::toggleSpeechToText() {
    if (m_transcribeProcess) {
        setStatus(tr("Speech-to-text is still transcribing the last recording"), true);
        return;
    }

    if (m_recordProcess) {
        setStatus(tr("Stopping microphone capture…"), false);
        m_recordProcess->terminate();
        return;
    }

    const QString recorder = findFirstExecutable({"arecord"});
    if (recorder.isEmpty()) {
        setStatus(tr("STT unavailable: arecord not installed on this system"), true);
        return;
    }

    const QString whisper = findFirstExecutable({"whisper"});
    if (whisper.isEmpty()) {
        setStatus(tr("STT unavailable: install local whisper CLI first"), true);
        return;
    }

    const QString tempDir = QStandardPaths::writableLocation(QStandardPaths::TempLocation);
    if (tempDir.isEmpty()) {
        setStatus(tr("STT unavailable: no writable temp directory"), true);
        return;
    }

    m_recordedAudioPath = tempDir + "/notepatra-stt-" +
        QDateTime::currentDateTimeUtc().toString("yyyyMMdd-hhmmsszzz") + ".wav";

    auto *process = new QProcess(this);
    m_recordProcess = process;
    connect(process, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
            this, [this, process](int exitCode, QProcess::ExitStatus) {
                handleRecordFinished(exitCode, process);
            });

    process->start(recorder, {"-q", "-f", "S16_LE", "-r", "16000", "-c", "1", m_recordedAudioPath});
    if (!process->waitForStarted(1500)) {
        setStatus(tr("STT unavailable: could not start microphone recorder"), true);
        process->deleteLater();
        m_recordProcess = nullptr;
        return;
    }

    updateVoiceButtonVisual(true);
    setStatus(tr("Recording… click Stop to transcribe with local whisper"), false);
}

void AIPanel::handleRecordFinished(int exitCode, QProcess *process) {
    Q_UNUSED(exitCode);

    if (process != m_recordProcess) {
        if (process) process->deleteLater();
        return;
    }

    m_recordProcess = nullptr;
    process->deleteLater();

    updateVoiceButtonVisual(false);

    QFileInfo info(m_recordedAudioPath);
    if (!info.exists() || info.size() < 512) {
        setStatus(tr("STT recording failed or was too short"), true);
        return;
    }

    startTranscription(m_recordedAudioPath);
}

void AIPanel::startTranscription(const QString &audioPath) {
    const QString whisper = findFirstExecutable({"whisper"});
    if (whisper.isEmpty()) {
        setStatus(tr("STT unavailable: install local whisper CLI first"), true);
        return;
    }

    const QFileInfo info(audioPath);
    const QString outDir = info.absolutePath();

    auto *process = new QProcess(this);
    m_transcribeProcess = process;
    m_voiceBtn->setEnabled(false);
    setStatus(tr("Transcribing speech locally…"), false);

    connect(process, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
            this, [this, process, audioPath](int exitCode, QProcess::ExitStatus) {
                handleTranscriptionFinished(exitCode, process, audioPath);
            });

    process->start(whisper, {
        audioPath,
        "--model", "base",
        "--task", "transcribe",
        "--fp16", "False",
        "--output_format", "txt",
        "--output_dir", outDir
    });

    if (!process->waitForStarted(1500)) {
        setStatus(tr("STT unavailable: could not start whisper CLI"), true);
        m_voiceBtn->setEnabled(true);
        process->deleteLater();
        m_transcribeProcess = nullptr;
    }
}

void AIPanel::handleTranscriptionFinished(int exitCode, QProcess *process, const QString &audioPath) {
    if (process != m_transcribeProcess) {
        if (process) process->deleteLater();
        return;
    }

    m_transcribeProcess = nullptr;
    m_voiceBtn->setEnabled(true);
    process->deleteLater();

    const QFileInfo info(audioPath);
    const QString transcriptPath = info.absolutePath() + "/" + info.completeBaseName() + ".txt";
    QFile transcriptFile(transcriptPath);
    if (exitCode != 0 || !transcriptFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        setStatus(tr("STT transcription failed — whisper CLI did not return a transcript"), true);
        return;
    }

    QString transcript = QString::fromUtf8(transcriptFile.readAll()).trimmed();
    if (transcript.isEmpty()) {
        setStatus(tr("STT transcription returned empty text"), true);
        return;
    }

    const QString cur = m_customInput->toPlainText().trimmed();
    if (!cur.isEmpty())
        m_customInput->setPlainText(cur + " " + transcript);
    else
        m_customInput->setPlainText(transcript);

    m_customInput->setFocus();
    // Caret to end so the user keeps typing after the inserted transcript.
    QTextCursor c = m_customInput->textCursor();
    c.movePosition(QTextCursor::End);
    m_customInput->setTextCursor(c);
    setStatus(tr("✓ Speech transcribed into the AI prompt box"), false);
}

// Thin forwarder — the real implementation now lives in ai_context.cpp so
// it's testable without pulling in QtWidgets. Keeps the AIPanel::-scoped
// API stable for any existing caller that might reach in.
QString AIPanel::buildWorkspaceContextBlock(const QString &currentFilePath,
                                            const QString &currentFileText,
                                            const QVector<AIPanel::OpenTabInfo> &openTabs,
                                            const QString &workspaceRoot) {
    // OpenTabInfo is an alias for AiContext::OpenTabInfo — no conversion needed.
    return AiContext::buildWorkspaceContextBlock(
        currentFilePath, currentFileText, openTabs, workspaceRoot);
}

// v0.1.111 — Context transparency single source of truth. Assemble the exact
// codebase-context block that will be prepended to the prompt, honouring the
// privacy gates and the per-source exclude flags. sendPrompt and the chip
// preview BOTH call this over the same member state → preview == sent.
AIPanel::OutgoingContext AIPanel::computeOutgoingContext(bool attachWorkspace) {
    OutgoingContext c;
    const bool aiCanSeeFile =
        (m_codingMode && m_codingMode->isChecked()) && Config::instance().aiShareOpenFile;
    c.attached = attachWorkspace && aiCanSeeFile;
    if (!c.attached) return c;

    int red = 0;
    auto scrub = [&red](const QString &s) -> QString {
        int n = 0;
        const QString out = CredScrub::redact(s, &n);
        red += n;
        return out;
    };

    // Other open tabs (excludable). Track raw char totals for the chip sizes.
    QVector<AiContext::OpenTabInfo> acTabs;
    acTabs.reserve(m_openTabs.size());
    for (const auto &t : m_openTabs) {
        if (m_ctxExcludeOtherTabs && !t.isCurrent) continue;
        // Excluding the current file also drops it from the open-tab listing
        // header, not just the body section (consistent exclusion).
        if (m_ctxExcludeCurrentFile && t.isCurrent) continue;
        AiContext::OpenTabInfo n;
        n.filePath = t.filePath;
        n.displayName = t.displayName;
        n.language = t.language;
        n.text = scrub(t.text);
        n.isCurrent = t.isCurrent;
        if (!t.isCurrent) c.otherTabsChars += t.text.size();
        acTabs.append(n);
    }

    // Current file (excludable).
    const QString curPath = m_ctxExcludeCurrentFile ? QString() : m_currentFilePath;
    const QString curText = m_ctxExcludeCurrentFile ? QString() : scrub(m_currentFileText);
    if (!m_ctxExcludeCurrentFile) c.currentFileChars = m_currentFileText.size();

    // Workspace tree (excludable).
    const QStringList tree = m_ctxExcludeTree ? QStringList() : m_workspaceFilePaths;
    c.treeEntries = tree.size();

    c.text = AiContext::buildWorkspaceContextBlockWithTree(
        curPath, curText, acTabs, m_workspaceRoot, tree);
    c.redactions = red;
    return c;
}

// v0.1.111 — recompute the context-chip summary from the SSOT. The chip is an
// estimate that converges to truth; the authoritative assembly is on Send (and
// the popover, which renders the literal bytes). Cheap enough to call on
// tab/file/mode change and popover-open; deliberately NOT bound to keystrokes.
void AIPanel::refreshContextChips() {
    if (!m_contextChipRow || !m_contextChip) return;
    const bool codingMode = (m_codingMode && m_codingMode->isChecked());
    // The context strip is only meaningful in Coding mode (Chat/Data don't
    // attach workspace context). Hide it elsewhere to avoid clutter.
    if (!codingMode) { m_contextChipRow->setVisible(false); return; }
    m_contextChipRow->setVisible(true);

    const bool dataMode = (m_dataMode && m_dataMode->isChecked());
    const QString userText = m_customInput ? m_customInput->toPlainText() : QString();
    const AiSystemPrompt::Intent intent =
        AiSystemPrompt::classifyIntent(QStringLiteral("custom"), codingMode, dataMode);
    const bool attachWorkspace =
        AiSystemPrompt::shouldAttachWorkspace(intent, m_context, userText);
    const OutgoingContext oc = computeOutgoingContext(attachWorkspace);

    if (!oc.attached || oc.text.isEmpty()) {
        // No fixed context block is prepended for a typed coding message — but
        // that does NOT mean the AI is blind: in Coding mode it reads files on
        // demand via the read_file / search tools (a workspace + tools-capable
        // model). Be honest about that rather than misleadingly saying "none".
        const bool hasWorkspace = !m_workspaceRoot.isEmpty();
        // Every Coding segment (Ask included) carries the read tools.
        const bool toolMode = codingMode && hasWorkspace;
        if (toolMode) {
            m_contextChip->setText(tr("AI reads files on demand  ▸"));
            m_contextChip->setToolTip(tr("In Coding mode the AI reads your workspace "
                "files as it needs them (read_file / search tools). Click to see what, "
                "if anything, is prepended to this message."));
        } else if (hasWorkspace) {
            m_contextChip->setText(tr("workspace only  ▸"));
            m_contextChip->setToolTip(tr("Only the workspace location is shared; no file "
                                         "contents are prepended to this message."));
        } else {
            m_contextChip->setText(tr("none sent"));
            m_contextChip->setToolTip(tr("No workspace is open, so no codebase context "
                                         "is attached to this message."));
        }
        return;
    }

    QStringList parts;
    if (oc.currentFileChars > 0) {
        const QString base = m_currentFilePath.isEmpty()
            ? tr("this file") : QFileInfo(m_currentFilePath).fileName();
        parts << base;
    }
    int otherTabs = 0;
    for (const auto &t : m_openTabs) if (!t.isCurrent && !t.text.isEmpty()) ++otherTabs;
    if (!m_ctxExcludeOtherTabs && otherTabs > 0)
        parts << tr("%n tab(s)", nullptr, otherTabs);
    if (!m_ctxExcludeTree && oc.treeEntries > 0)
        parts << tr("%n file(s)", nullptr, oc.treeEntries);

    const int bytes = oc.text.toUtf8().size();
    const QString sizeStr = bytes >= 1024
        ? QStringLiteral("~%1 KB").arg(bytes / 1024.0, 0, 'f', 1)
        : QStringLiteral("%1 B").arg(bytes);
    QString summary = parts.join(QStringLiteral(" · "));
    if (summary.isEmpty()) summary = tr("workspace");
    summary += QStringLiteral("  ·  ") + sizeStr;
    if (oc.redactions > 0)
        summary += QStringLiteral("  ·  ") + tr("%n redacted", nullptr, oc.redactions);
    summary += QStringLiteral("  ▸");
    m_contextChip->setText(summary);
    m_contextChip->setToolTip(tr("Click to see exactly what's sent to the model "
                                 "(and exclude parts)."));
}

// v0.1.111 — the read-only popover: shows the LITERAL context bytes + per-source
// exclude toggles. Renders computeOutgoingContext().text directly so it is, by
// construction, exactly what Send will prepend.
void AIPanel::showContextPopover() {
    const bool codingMode = (m_codingMode && m_codingMode->isChecked());
    const bool dataMode   = (m_dataMode && m_dataMode->isChecked());
    const QString userText = m_customInput ? m_customInput->toPlainText() : QString();
    const AiSystemPrompt::Intent intent =
        AiSystemPrompt::classifyIntent(QStringLiteral("custom"), codingMode, dataMode);

    const AiPalette pal = aiPalette();
    auto *dlg = new QDialog(this);
    dlg->setAttribute(Qt::WA_DeleteOnClose);
    dlg->setWindowTitle(tr("Context sent to the model"));
    dlg->resize(560, 460);
    auto *lay = new QVBoxLayout(dlg);
    lay->setSpacing(8);

    auto *hdr = new QLabel(dlg);
    hdr->setWordWrap(true);
    lay->addWidget(hdr);

    // Per-source exclude toggles.
    auto *excCur  = new QCheckBox(tr("Current file"), dlg);
    auto *excTabs = new QCheckBox(tr("Other open tabs"), dlg);
    auto *excTree = new QCheckBox(tr("Workspace file tree"), dlg);
    excCur->setChecked(!m_ctxExcludeCurrentFile);
    excTabs->setChecked(!m_ctxExcludeOtherTabs);
    excTree->setChecked(!m_ctxExcludeTree);
    auto *togRow = new QHBoxLayout;
    togRow->addWidget(new QLabel(tr("Include:"), dlg));
    togRow->addWidget(excCur);
    togRow->addWidget(excTabs);
    togRow->addWidget(excTree);
    togRow->addStretch(1);
    lay->addLayout(togRow);

    auto *view = new QPlainTextEdit(dlg);
    view->setReadOnly(true);
    view->setLineWrapMode(QPlainTextEdit::NoWrap);
    view->setStyleSheet(QString(
        "background:%1; color:%2; border:1px solid %3; "
        "font-family:'JetBrains Mono','Cascadia Code','Consolas',monospace; font-size:11px;")
        .arg(pal.codeBg, pal.codeFg, pal.inputBorder));
    lay->addWidget(view, 1);

    auto rerender = [this, intent, userText, hdr, view]() {
        const bool attach =
            AiSystemPrompt::shouldAttachWorkspace(intent, m_context, userText);
        const OutgoingContext oc = computeOutgoingContext(attach);
        const int bytes = oc.text.toUtf8().size();
        const int approxTokens = (bytes + 3) / 4;
        QString h;
        if (!oc.attached || oc.text.isEmpty()) {
            const bool coding = (m_codingMode && m_codingMode->isChecked());
            const bool toolMode = coding && !m_workspaceRoot.isEmpty()
                && ((m_composeSegBtn && m_composeSegBtn->isChecked())
                    || (m_agentSegBtn && m_agentSegBtn->isChecked()));
            h = toolMode
                ? tr("No fixed context block is prepended to this message. In Coding "
                     "mode the AI reads your workspace files on demand via the "
                     "read_file / search tools (the Include toggles below apply when a "
                     "block IS prepended, e.g. for Explain / Refactor actions).")
                : tr("Nothing is prepended — Auto-attach open file is off, or this message "
                     "doesn't trigger workspace context.");
        } else {
            h = tr("~%1 KB · ~%2 tokens%3 prepended to your message.")
                    .arg(bytes / 1024.0, 0, 'f', 1).arg(approxTokens)
                    .arg(oc.redactions > 0
                         ? tr(" · %n credential(s) redacted", nullptr, oc.redactions)
                         : QString());
        }
        hdr->setText(h);
        view->setPlainText(oc.text.isEmpty()
            ? tr("(no context attached)") : oc.text);
    };

    auto onToggle = [this, excCur, excTabs, excTree, rerender]() {
        m_ctxExcludeCurrentFile = !excCur->isChecked();
        m_ctxExcludeOtherTabs   = !excTabs->isChecked();
        m_ctxExcludeTree        = !excTree->isChecked();
        rerender();
        refreshContextChips();
    };
    connect(excCur,  &QCheckBox::toggled, dlg, onToggle);
    connect(excTabs, &QCheckBox::toggled, dlg, onToggle);
    connect(excTree, &QCheckBox::toggled, dlg, onToggle);

    auto *btnRow = new QHBoxLayout;
    btnRow->addStretch(1);
    auto *closeBtn = new QPushButton(tr("Close"), dlg);
    connect(closeBtn, &QPushButton::clicked, dlg, &QDialog::accept);
    btnRow->addWidget(closeBtn);
    lay->addLayout(btnRow);

    rerender();
    dlg->exec();
    refreshContextChips();  // reflect any exclude changes back on the chip
}

void AIPanel::stopActiveRun() {
    // A send waiting for the server's answer about the model: Stop ends only
    // that wait (the question comes back). Approved changes of earlier turns
    // go on; Stop stays enabled while one can still be stopped, so pressing
    // it again reaches them.
    if (!m_heldSendKey.isEmpty()) {
        cancelHeldSend();
        setHoldOutcome(tr("Not sent: you stopped it while it waited for the server; your question "
                          "is back in the input.") + takeNotReattached(), false);
        if (!turnActive()) settleStopButton();
        return;
    }
    // A project command the agent runs ends with everything it started.
    stopRunningCommands(QStringLiteral("user"));
    if (m_ollama) m_ollama->cancel();
    endTurnNow(QStringLiteral("run-stopped"));
}

bool AIPanel::turnActive() const {
    return m_inAssistantBubble || m_toolsActiveThisTurn || !m_openApprovals.isEmpty()
           || m_streamFinishedAwaitingApproval || !m_queuedToolCalls.isEmpty()
           || mutationsOfThisTurn() > 0 || !m_heldSendKey.isEmpty();
}

void AIPanel::holdSendForProbe(const QString &action, const QString &key) {
    if (!m_heldSendTimer) {
        m_heldSendTimer = new QTimer(this);
        m_heldSendTimer->setSingleShot(true);
        connect(m_heldSendTimer, &QTimer::timeout, this, [this]() {
            m_probeWaitSpent.insert(m_heldSendKey);  // hung: not waited for again
            ++m_probeWaitsRunOut;
            releaseHeldSend(m_heldSendKey);
        });
    }
    // What an earlier wait's end said is not what the status comes back to.
    if (m_heldSendKey.isEmpty() && m_statusLabel
            && (m_holdOutcomeStatus.isEmpty() || m_statusLabel->text() != m_holdOutcomeStatus))
        m_statusBeforeHold = m_statusLabel->text();
    m_holdOutcomeStatus.clear();
    m_heldSendAction = action;
    m_heldSendKey = key;
    // The question is taken: it leaves the input now, not after the wait,
    // and its attachment with it.
    if (action == QLatin1String("custom") && m_customInput) {
        m_heldSendText = m_customInput->toPlainText();
        m_customInput->clear();
    }
    m_heldFilePath = m_pendingFilePath;
    m_heldFileKind = m_pendingFileKind;
    if (!m_heldFilePath.isEmpty()) restorePendingAttachment(QString(), QString());
    m_heldSendTimer->start(kProbeWaitMs);
    setStatus(tr("Asking the server about this model…"), false);
    // Stop ends the wait and gives the question back.
    if (m_stopBtn) m_stopBtn->setEnabled(true);
}

void AIPanel::releaseHeldSend(const QString &key) {
    if (m_heldSendKey.isEmpty() || key != m_heldSendKey) return;
    const QString heldKey = key;  // `key` may be m_heldSendKey itself, cleared below
    const QString action = m_heldSendAction;
    const QString text = m_heldSendText;
    m_heldSendText.clear();  // sent now, or given back below
    const QString heldFile = m_heldFilePath, heldKind = m_heldFileKind;
    m_heldFilePath.clear();
    m_heldFileKind.clear();
    cancelHeldSend();
    // The question goes with the attachment it was sent with; one attached
    // during the wait stays for the next question.
    const QString laterFile = m_pendingFilePath, laterKind = m_pendingFileKind;
    m_pendingFilePath = heldFile;
    m_pendingFileKind = heldKind;
    // The held question is sent as it was taken; what was typed in the
    // input meanwhile stays there, untouched.
    const bool custom = action == QLatin1String("custom");
    m_sendOverride = text;
    m_useSendOverride = custom;
    m_sendOverrideTaken = false;
    m_releasedKey = heldKey;
    m_probeReleased = true;
    sendPrompt(action);
    m_probeReleased = false;  // also when the send stopped before the probe check
    const bool taken = m_sendOverrideTaken;
    m_useSendOverride = m_sendOverrideTaken = false;
    m_sendOverride.clear();
    m_releasedKey.clear();
    // The send stopped before it took the question: it goes back, and so
    // does its attachment.
    if (custom && !taken) {
        const QString inserted = giveBackQuestion(text);
        if (m_refusedAwaitsGiveBack) m_refusedInput = inserted;  // refused: see takeBackRefusedRequest
    }
    m_refusedAwaitsGiveBack = false;
    const QString notTaken = m_pendingFilePath, notTakenKind = m_pendingFileKind;
    m_pendingFilePath.clear();
    m_pendingFileKind.clear();
    restorePendingAttachment(laterFile, laterKind);
    giveBackAttachment(notTaken, notTakenKind);
    if (!m_notReattached.isEmpty() && m_statusLabel)
        setStatus(m_statusLabel->text() + takeNotReattached(), false);
    if (!turnActive()) settleStopButton();
}

QString AIPanel::inputTextForSend() const {
    if (m_useSendOverride) return m_sendOverride;
    return m_customInput ? m_customInput->toPlainText() : QString();
}

// A question that was taken from the input and not sent goes back to it,
// before anything typed there since: inserted at the start, as an edit (it
// can be undone, the undo history is kept), and the user's cursor stays in
// the text it was in (it moves on by what was inserted before it).
QString AIPanel::giveBackQuestion(const QString &text) {
    if (text.isEmpty() || !m_customInput) return QString();
    QString insert = text;
    const QString typed = m_customInput->toPlainText();
    if (!typed.trimmed().isEmpty()) {
        // One blank line between the two, counting the newlines the question
        // ends with and those the typed text starts with.
        int have = 0;
        for (int i = text.size() - 1; i >= 0 && text.at(i) == QLatin1Char('\n') && have < 2; --i) ++have;
        for (int i = 0; i < typed.size() && typed.at(i) == QLatin1Char('\n') && have < 2; ++i) ++have;
        insert += QString(2 - have, QLatin1Char('\n'));
    }
    QTextCursor at(m_customInput->document());
    at.movePosition(QTextCursor::Start);
    at.insertText(insert);
    return insert;
}

void AIPanel::cancelHeldSend() {
    if (m_heldSendTimer) m_heldSendTimer->stop();
    // The wait's status (or what was said during it) goes; what was shown
    // before comes back.
    if (!m_heldSendKey.isEmpty() && m_statusLabel
            && (m_statusLabel->text() == tr("Asking the server about this model…")
                || (!m_holdOutcomeStatus.isEmpty() && m_statusLabel->text() == m_holdOutcomeStatus))) {
        setStatus(m_statusBeforeHold, false);
        m_holdOutcomeStatus.clear();
    }
    m_heldSendKey.clear();
    m_heldSendAction.clear();
    // A question that was waiting and is not sent goes back to the input,
    // with its attachment (unless another was attached meanwhile).
    const QString held = m_heldSendText;
    m_heldSendText.clear();
    giveBackQuestion(held);
    const QString heldFile = m_heldFilePath, heldKind = m_heldFileKind;
    m_heldFilePath.clear();
    m_heldFileKind.clear();
    giveBackAttachment(heldFile, heldKind);
}

void AIPanel::giveBackAttachment(const QString &path, const QString &kind) {
    if (path.isEmpty() || path == m_pendingFilePath) return;
    if (m_pendingFilePath.isEmpty()) {
        restorePendingAttachment(path, kind);
        return;
    }
    m_notReattached = tr("%1 was not attached again: %2 is attached now.")
                          .arg(QFileInfo(path).fileName(), QFileInfo(m_pendingFilePath).fileName());
}

// " <note>" when a given-back question's file was not attached again; once.
QString AIPanel::takeNotReattached() {
    const QString note = m_notReattached;
    m_notReattached.clear();
    return note.isEmpty() ? note : QLatin1Char(' ') + note;
}

void AIPanel::setHoldOutcome(const QString &text, bool isError) {
    setStatus(text, isError);
    m_holdOutcomeStatus = text;
}

void AIPanel::clearHoldOutcome() {
    if (!m_holdOutcomeStatus.isEmpty() && m_statusLabel && m_statusLabel->text() == m_holdOutcomeStatus)
        setStatus(m_statusBeforeHold, false);
    m_holdOutcomeStatus.clear();
}

// The attachment slot shows `path` (empty: none), as attaching it does.
void AIPanel::restorePendingAttachment(const QString &path, const QString &kind) {
    m_pendingFilePath = path;
    m_pendingFileKind = kind;
    if (!m_attachmentChip) return;
    if (path.isEmpty()) {
        m_attachmentChip->setText(QString());
        m_attachmentChip->setVisible(false);
        m_attachmentChip->setFixedHeight(0);
        return;
    }
    const QFileInfo fi(path);
    QString icon = QStringLiteral("[file]");
    if      (kind == QLatin1String("image")) icon = QStringLiteral("[img]");
    else if (kind == QLatin1String("pdf"))   icon = QStringLiteral("[pdf]");
    else if (kind == QLatin1String("docx"))  icon = QStringLiteral("[doc]");
    else if (kind == QLatin1String("pptx"))  icon = QStringLiteral("[ppt]");
    else if (kind == QLatin1String("xlsx"))  icon = QStringLiteral("[xls]");
    m_attachmentChip->setText(tr("%1 %2 (%3 KB) — will be included as context. Click chip to remove.")
                                  .arg(icon, fi.fileName()).arg(fi.size() / 1024));
    m_attachmentChip->setVisible(true);
    m_attachmentChip->setFixedHeight(24);
    m_attachmentChip->installEventFilter(this);
}

void AIPanel::endTurnNow(const QString &reason) {
    const bool wasHeld = !m_heldSendKey.isEmpty();
    cancelHeldSend();  // a send waiting on /api/show goes nowhere
    // A question that waited is not sent: the status says why.
    if (wasHeld) {
        const QString why =
            reason == QLatin1String("mode-switched")
                ? tr("Not sent: the mode changed while your question waited; it is back in the input.")
            : reason == QLatin1String("model-switched")
                ? tr("Not sent: another model was picked while your question waited; it is back in the "
                     "input.")
            : reason == QLatin1String("backend-switched")
                ? tr("Not sent: the backend changed while your question waited; it is back in the input.")
            : reason == QLatin1String("segment-switched")
                ? tr("Not sent: the segment changed while your question waited; it is back in the input.")
                : QString();
        const QString note = takeNotReattached();
        if (!why.isEmpty())
            setHoldOutcome(why + note, false);
        else if (!note.isEmpty())
            setHoldOutcome(note.trimmed(), false);
    }
    // The live request (if any) ends first: nothing of it may arrive later.
    if (m_ollama && (m_inAssistantBubble || m_toolsActiveThisTurn)) m_ollama->cancel();
    // An approved change still running goes on (its outcome is reported when
    // it ends); Stop interrupts it where the engine can be interrupted.
    markMutationsMovedOn(reason == QLatin1String("run-stopped"));
    // Stop stays enabled only for an approved change it can still stop.
    settleStopButton();
    abandonTurnWork();
    // hardening: also flush any half-built agent state so the next
    // turn doesn't carry stale tool-result fragments from the aborted run.
    m_pendingToolResults = QJsonArray();
    m_toolCallsThisTurn = 0;
    m_toolCallsTotal = 0;
    m_toolRoundsThisTurn = 0;
    m_finalAnswerRound = false;
    m_toolsActiveThisTurn = false;
    // v0.1.112 — Stop also drops the perseveration/force-finalize state.
    m_repeatGuard.reset();
    m_pendingSystemNudge.clear();
    m_lastToolErrorText.clear();
    m_turnToolActions.clear();
    // v0.1.111 — Stop means "cancel this run": neutralise any open write-
    // approval card so clicking Approve on it AFTER Stop can't still write
    // to disk, and reset the gate counters so the next turn isn't stranded.
    cancelPendingWriteApprovals(reason);
    // The cancelled cards' results belong to the turn that ended: none is
    // sent anywhere.
    m_pendingToolResults = QJsonArray();
    m_turnClientKey.clear();
    if (m_inAssistantBubble) {
        endAssistantBubble();
    }
    updateInputAvailability();
}

void AIPanel::sendPrompt(const QString &action) {
    // hardening: bail early if core widgets were never built or m_ollama is null.
    // sendPrompt can be reached via QButtonGroup activation that fires before
    // ctor fully wires every member, or after a teardown signal storm.
    if (!m_ollama || !m_customInput || !m_modelCombo) {
        setStatus(tr("AI panel not ready — try again in a moment"), true);
        return;
    }
    // A send already waits for /api/show: it goes first, unchanged; this one
    // neither restarts the wait nor replaces it.
    if (!m_heldSendKey.isEmpty() && !m_probeReleased) {
        setStatus(tr("Asking the server about this model…"), false);
        return;
    }
    // Pull the freshest workspace state right before we send. The provider
    // lets MainWindow push the current editor text + open-tab list without
    // us having to subscribe to every edit signal.
    if (m_contextProvider) m_contextProvider(this);

    // v0.1.55 — resolve the model id from the dropdown. For tree-grouped
    // dropdowns (OpenRouter), the visible text is a decorated label like
    // "    claude-opus-4-5  ·  $15/$75 per M" — we don't want to send THAT
    // verbatim to the API. The actual model id ("anthropic/claude-opus-4-5")
    // is stashed at Qt::UserRole on each item by renderGroupedModelTree.
    // Fall back to currentText for editable / Ollama / llama.cpp dropdowns
    // where the visible text IS the id.
    QString model;
    {
        const int idx = m_modelCombo->currentIndex();
        const QString userRoleId = (idx >= 0)
            ? m_modelCombo->itemData(idx, Qt::UserRole).toString()
            : QString();
        const QString typed = m_modelCombo->currentText().trimmed();
        // If the user typed a custom id (one that's not in the dropdown),
        // currentText differs from the visible label of the highlighted
        // item — prefer the typed text in that case so paste-a-custom-id
        // still works.
        const QString visible = (idx >= 0) ? m_modelCombo->itemText(idx) : QString();
        if (!userRoleId.isEmpty() && typed == visible.trimmed())
            model = userRoleId;
        else
            model = typed;
    }
    if (model.startsWith("(") || currentPlaceholder(m_modelCombo) || !m_modelCombo->isEnabled()) {
        setStatus(tr("No Ollama model selected"), true);
        appendErrorBubble(tr(
            "No Ollama model selected.\n\n"
            "1. Install Ollama: https://ollama.com\n"
            "2. Start it: ollama serve\n"
            "3. Pull a model. On CPU-only / 16 GB RAM laptops, small\n"
            "   models run fast and don't swap. Pick one:\n\n"
            "     ollama pull qwen2.5-coder:3b   (~2 GB, best for code)\n"
            "     ollama pull qwen2.5:3b         (~2 GB, general)\n"
            "     ollama pull gemma2:2b          (~1.6 GB, smallest)\n"
            "     ollama pull gemma3:4b          (~3 GB, newer)\n"
            "     ollama pull llama3.2:3b        (~2 GB, Meta)\n\n"
            "4. Click the refresh button above"));
        return;
    }

    // Workspace-relative path of the open tab when it is a CSV (a Data-mode source).
    QString openCsvRel;
    if (!m_workspaceRoot.isEmpty() && CsvAnalyst::looksLikeCsv(m_currentFilePath)) {
        const QString rel = QDir(m_workspaceRoot).relativeFilePath(m_currentFilePath);
        if (!rel.startsWith(QLatin1String(".."))) openCsvRel = rel;
    }

    // v0.1.61 — pre-send capability + context guard. Refuse politely BEFORE
    // dispatching when the selected model can't do what's needed (no tool
    // calls) OR the prerequisite workspace/DB context hasn't been wired
    // (Coding without an open file/folder, Data without a configured
    // connection). Otherwise the model generates plausible prose that
    // fails silently, and the failure mode is invisible to a new user.
    // Skip for the plain Chat path — chat doesn't need workspace/DB.
    {
        const bool codingNow = (m_codingMode && m_codingMode->isChecked());
        const bool dataNow   = (m_dataMode   && m_dataMode->isChecked());

        // Context gate: Coding needs a workspace root. Data needs at least
        // one saved DB connection. Refuse with a one-click setup pointer.
        if (codingNow && m_workspaceRoot.isEmpty()) {
            appendErrorBubble(tr(
                "Coding Mode needs an open folder so I can read/edit your "
                "files. Open one via File → Open Folder as Workspace... (or "
                "drag a folder onto the window), then ask again. If you just "
                "want to chat about code in general (no file ops), switch to "
                "Chat mode."));
            return;
        }
        const bool csvSource = CsvAnalyst::looksLikeCsv(m_pendingFilePath)
                               || !openCsvRel.isEmpty();
        if (dataNow && !csvSource && DbConnections::loadAll().isEmpty()) {
            appendErrorBubble(tr(
                "Data Mode needs something to analyse. Open or attach a CSV / "
                "TSV file (paperclip button next to the input), or click Manage "
                "Connections… in the Data row above to add a database "
                "connection, then ask again."));
            return;
        }

        // Model-capability gates removed — Notepatra no longer pre-judges
        // whether the selected model "is strong enough" for Coding or Data
        // mode. Hand-maintained substring allowlists rotted with every new
        // release (gemma3 → gemma4 → ... user calling capable models too
        // small), and the model itself / the backend will refuse if it
        // genuinely can't comply. Trust the user's choice. Context gates
        // (folder for Coding, connection for Data) above are kept because
        // those are about workspace state, not model identity.
    }
    // Quick actions send only the selection unless the AI may see the whole file.
    if (action != QLatin1String("custom") && !m_contextIsSelection
        && !(isCodingMode() && Config::instance().aiShareOpenFile
             && !m_currentFileText.isEmpty())) {
        appendErrorBubble(tr(
            "Select the code you want this action to work on, then try again. "
            "The AI can't see the rest of your file unless you switch to Coding "
            "mode and turn on Auto-attach open file."));
        return;
    }

    // Sending mid-reply ends the current reply, keeping its partial text. It
    // is not Stop: an approved change still running or waiting goes on.
    if (m_inAssistantBubble) {
        m_ollama->cancel();
        endTurnNow(QStringLiteral("new-question"));
    }
    m_ollama->setModel(model);
    // /api/show failed for this model earlier, was never asked of this
    // server (the base URL changed), or its answer went stale (the model
    // changed on the server, or a reply was cut by the window): ask now (it
    // also carries the model's context window), and send when it answers or
    // fails, or after kProbeWaitMs, so this request uses the answer.
    // The backend, server or model changed while the send waited, without a
    // pick in the list (a refresh of the list, a backend switch): the
    // question was for the model it waited for, so it is not sent.
    if (m_probeReleased && m_ollama->capsKey(model) != m_releasedKey) {
        m_probeReleased = false;
        setHoldOutcome(tr("The model changed while your question waited; nothing was sent. "
                          "Your question is back in the input."), true);
        return;
    }
    if (m_ollama->backend() == OllamaClient::Ollama) {
        const QString key = m_ollama->capsKey(model);
        if (m_probeReleased) {
            m_probeReleased = false;  // asked just now: send with what came
        } else if (m_ollamaCapsFailed.remove(key) || !m_ollamaModelCaps.contains(key)) {
            if (m_probeWaitSpent.contains(key)) {
                // Its wait ran out (or failed slowly) before: ask, but send
                // now; the answer serves the next send.
                m_ollama->showModel(model);
            } else {
                holdSendForProbe(action, key);
                m_ollama->showModel(model);
                return;
            }
        }
    }
    m_probeReleased = false;

    // Build the system prompt via the layered builder in ai_systemprompt.cpp.
    // The builder composes: identity + anti-tool-call + mode-specific +
    // language hint. Coding Mode -> CodingStrict intent which preserves the
    // legacy code-only prompt verbatim. The anti-tool-call layer is what
    // suppresses the {"command":...,"output":...} drift that tool-calling
    // models (Qwen3, Qwen3.5, Hermes-3, Llama 3.1+) produce by default
    // when they see anything that looks like an agent frame.
    const bool codingMode = (m_codingMode && m_codingMode->isChecked());
    const bool dataMode   = (m_dataMode   && m_dataMode->isChecked());
    const AiSystemPrompt::Intent intent =
        AiSystemPrompt::classifyIntent(action, codingMode, dataMode);
    // Predict whether tools will fire so the system prompt swaps in the
    // tool-mode preamble (instead of the anti-tool-call layer that
    // would otherwise contradict the tools we're about to attach).
    // v0.1.43 — Data Mode also uses tools (csv_query, query_sql); the
    // tool decision is the same model-allowlist test.
    const bool toolModeActive = (codingMode || dataMode);
    const bool willUseTools = toolModeActive && !m_workspaceRoot.isEmpty()
        && currentModelSupportsTools();
    // v0.1.61 (Item 8) — Compose mode flips on when the user has the
    // bottom segment toggle set to "Compose" while Coding intent is
    // active. The composerModeLayer in the system prompt instructs the
    // model to ALWAYS pass dry_run:true on write_file / apply_diff,
    // which AIPanel::handleToolCall then routes to the inline Edit Plan
    // list instead of touching disk directly.
    const bool composerActive = (intent == AiSystemPrompt::Intent::CodingStrict)
        && m_chatModeSegment == ChatModeSegment::Compose;
    // The Ask segment (and Data mode) get a read-only tool list (the write tools
    // are stripped below); the prompt must not document write tools there.
    const bool promptWriteTools =
        codingMode && (m_chatModeSegment == ChatModeSegment::Compose
                       || m_chatModeSegment == ChatModeSegment::Agent);
    // run_project_command: the Agent segment only, with tools and a project
    // folder (willUseTools needs the folder).
    const bool commandToolOffered =
        codingMode && m_chatModeSegment == ChatModeSegment::Agent && willUseTools;
    QString systemPrompt;
    if (intent == AiSystemPrompt::Intent::DataAnalyst) {
        // Pull .notepatra/data-analyst.md (if present) so the model gets
        // project-specific instructions automatically.
        QString projectCtx =
            AiSystemPrompt::readDataAnalystInstructions(m_workspaceRoot);

        // Attached-data context: list every saved connection by name +
        // first ~30 tables each. Without this, the model has no idea
        // what `connection_name` to pass to query_sql and falls back to
        // hallucinating about workspace files. The user explicitly asked:
        // "show somewhere the list of db attached" + "Data section
        // should strictly do data analysis, no nonsense from CSV files."
        // We answer both by binding the prompt directly to the attached
        // sources so the model has no excuse to talk about the editor tree.
        const auto records = DbConnections::loadAll();
        if (!records.isEmpty()) {
            QString attached =
                "\n\n## Attached database connections\n"
                "These are the ONLY data sources available via `query_sql`. "
                "Use the exact `name` as `connection_name`. Do NOT speculate "
                "about other data sources or the editor workspace — your job "
                "in Data Mode is to answer with SQL against these.\n\n";
            for (const auto &r : records) {
                bool listed = false;
                QString listError;
                QStringList tables = DbConnections::listTables(r, &listed, &listError);
                attached += QStringLiteral("- **%1** (%2, db=`%3`)")
                    .arg(r.name, r.driver, r.database.isEmpty()
                            ? QStringLiteral("(default)") : r.database);
                // Busy, not broken: its queries wait until it is free.
                if (!listed && listError == QLatin1String("file_in_use"))
                    attached += QStringLiteral(" — it is in use elsewhere in the app just now "
                                               "(its file, or DuckDB itself), so its tables are not "
                                               "listed; a query on it waits until that ends");
                if (!tables.isEmpty()) {
                    const int cap = qMin(30, tables.size());
                    attached += QStringLiteral(" — tables: %1")
                        .arg(QStringList(tables.mid(0, cap)).join(", "));
                    if (tables.size() > cap) {
                        attached += QStringLiteral(", … (+%1 more)")
                            .arg(tables.size() - cap);
                    }
                }
                attached += "\n";
            }
            attached +=
                "\nRun `SELECT TOP 5 * FROM <table>` (or `LIMIT 5` for "
                "Postgres/MySQL/SQLite) to peek at schema before drafting "
                "the real query. Multi-DB joins are not supported — query "
                "each connection separately and combine in prose.\n";
            projectCtx = projectCtx.isEmpty() ? attached : projectCtx + attached;
        }
        if (!openCsvRel.isEmpty()) {
            const QString csvCtx = QStringLiteral(
                "\n\n## Open CSV file\nThe user has `%1` open. Query it with "
                "`csv_query` using file_path `%1`.\n").arg(openCsvRel);
            projectCtx = projectCtx.isEmpty() ? csvCtx : projectCtx + csvCtx;
        }

        systemPrompt = AiSystemPrompt::buildWithProjectContext(
            intent, m_language, willUseTools, projectCtx, composerActive, promptWriteTools);
    } else {
        systemPrompt = AiSystemPrompt::build(intent, m_language, willUseTools, composerActive,
                                             promptWriteTools, commandToolOffered);
    }

    // v0.1.40 — JSON / HTML / SQL "fix my X" intent detection. When the
    // user types "fix my json" (etc.) in the chat input, swap in the
    // strict-patcher system prompt so small models stop "improving" the
    // payload (adding fields, restructuring, hallucinating). Only fires
    // for the "custom" action (i.e. user-typed prompts, not quick
    // actions); doesn't run when Coding-Mode tools are active because
    // the agent loop handles file edits itself.
    if (action == "custom" && !willUseTools) {
        const QString chatText = inputTextForSend();
        AiIntent::FixKind fixKind = AiIntent::detectFixIntent(chatText);
        if (fixKind != AiIntent::FixKind::None) {
            systemPrompt = AiIntent::strictFixSystemPrompt(fixKind);
        }
    } else if (action == "fix-json") {
        systemPrompt = AiIntent::strictFixSystemPrompt(AiIntent::FixKind::Json);
    } else if (action == "fix-html") {
        systemPrompt = AiIntent::strictFixSystemPrompt(AiIntent::FixKind::Html);
    } else if (action == "fix-sql") {
        systemPrompt = AiIntent::strictFixSystemPrompt(AiIntent::FixKind::Sql);
    }

    // v0.1.55 — consume any pending schema pin from the DB tree dialog.
    // The user clicked "Send schema to AI" on a table; we staged the
    // blob in m_pendingSchemaPin. Prepend it to the system prompt for
    // THIS turn only, then clear so it doesn't bleed into future turns.
    if (!m_pendingSchemaPin.isEmpty()) {
        systemPrompt += "\n\n--- Pinned table schema (from DB tree) ---\n"
                      + m_pendingSchemaPin;
        m_pendingSchemaPin.clear();
    }

    // v0.1.55 — file-access policy (defined here so all downstream
    // gates — system-prompt pin, quick-action fallback, workspace block —
    // share the same answer). Chat and Data modes are HARD-blocked from
    // file access; Coding mode is gated on the privacy toggle (default
    // off). Selection is implicit consent and stays unaffected.
    const bool codingModeOn    = (m_codingMode && m_codingMode->isChecked());
    const bool shareFileToggle = Config::instance().aiShareOpenFile;
    const bool aiCanSeeFile    = codingModeOn && shareFileToggle;

    // File awareness in the system prompt: AiSystemPrompt::fileAccessLayer
    // (pure; see there for the cases). With workspace read tools attached the
    // model is told it can read workspace files, never that it is "blind".
    {
        AiSystemPrompt::FileAccess fa;
        fa.toolsActive  = willUseTools;
        fa.codingMode   = codingModeOn;
        fa.shareToggle  = shareFileToggle;
        fa.hasFile      = !m_currentFilePath.isEmpty() || !m_currentFileText.isEmpty();
        if (!m_currentFilePath.isEmpty()) {
            QString shown = m_currentFilePath;
            if (!m_workspaceRoot.isEmpty() && shown.startsWith(m_workspaceRoot)) {
                shown = shown.mid(m_workspaceRoot.size());
                if (shown.startsWith('/')) shown.remove(0, 1);
            } else {
                shown = QFileInfo(m_currentFilePath).fileName();
            }
            fa.shownPath = shown;
        }
        fa.language     = m_language;
        fa.lineCount    = m_currentFileText.count('\n') + 1;
        fa.byteSize     = m_currentFileText.toUtf8().size();
        fa.hasSelection = m_contextIsSelection && !m_context.isEmpty();
        systemPrompt += AiSystemPrompt::fileAccessLayer(fa);
    }

    // Build the prompt + the user-visible prompt label (just the action name
    // + the code snippet for context — no need to dump the verbose template
    // text into the user bubble). customUserText captures just the raw text
    // the user typed for the "custom" action; the workspace-gate heuristic
    // reads it without the appended code context.
    // v0.1.55 — Credential leak prevention. Anything we forward to a remote
    // backend (cloud OR a llama.cpp / Ollama server, since "local" can still
    // be reached over LAN) must be scrubbed of credential-shaped strings
    // first. The 2026-05 incident: a user pasted their OpenRouter key into
    // an editor buffer, then asked the AI Assistant a casual question. The
    // selected-text inlining at action="custom" plus the workspace-context
    // block both forwarded the key to OpenRouter, where it landed in their
    // server-side logs. CredScrub::redact() rewrites the key as
    // "[REDACTED-OPENROUTER-KEY]" before it leaves the machine.
    //
    // We track an aggregate count across all four sources (selection,
    // workspace, attached file, user-typed) so the status bar can warn the
    // user that something was scrubbed — both reassurance ("we caught it")
    // and an action prompt ("you should rotate it anyway").
    int redactionCount = 0;
    auto scrubAndCount = [&redactionCount](const QString &in) -> QString {
        int n = 0;
        QString out = CredScrub::redact(in, &n);
        redactionCount += n;
        return out;
    };
    // Quick-action context fallback. Only fires when the AI is allowed
    // to see the file in the first place. The aiCanSeeFile / codingModeOn
    // / shareFileToggle locals are defined earlier in this function (the
    // unified file-access policy).
    QString contextForActions = m_contextIsSelection ? m_context : QString();
    if (contextForActions.isEmpty() && aiCanSeeFile && !m_currentFileText.isEmpty()) {
        contextForActions = m_currentFileText;
    }
    const QString safeContext = scrubAndCount(contextForActions);

    QString prompt;
    // The user turn as the model gets it and the history keeps it (sent
    // again as an earlier turn, saved, logged): a quick action's fixed
    // English instruction plus the code. userBubbleDisplay is the same turn
    // in the UI language, for the chat bubble only; empty = show
    // userBubbleText (typed text is shown as typed).
    QString userBubbleText;
    QString userBubbleDisplay;
    QString customUserText;
    const auto quickActionTurn = [&](const QString &english, const QString &shown) {
        userBubbleText = english + "\n\n" + safeContext;
        userBubbleDisplay = shown + "\n\n" + safeContext;
    };
    if (action == "explain") {
        prompt = "Explain this code clearly and concisely:\n\n```\n" + safeContext + "\n```";
        //: AI chat: the user's bubble for the Explain quick action; the code follows.
        quickActionTurn(QStringLiteral("Explain this code:"), tr("Explain this code:"));
    } else if (action == "bugs") {
        prompt = "Find bugs and potential issues in this code. List each bug with a fix:\n\n```\n" + safeContext + "\n```";
        //: AI chat: the user's bubble for the Find Bugs quick action; the code follows.
        quickActionTurn(QStringLiteral("Find bugs in:"), tr("Find bugs in:"));
    } else if (action == "refactor") {
        prompt = "Refactor this code to be cleaner and more readable. Output only the refactored code:\n\n```\n" + safeContext + "\n```";
        //: AI chat: the user's bubble for the Refactor quick action; the code follows.
        quickActionTurn(QStringLiteral("Refactor:"), tr("Refactor:"));
    } else if (action == "tests") {
        prompt = "Write unit tests for this code:\n\n```\n" + safeContext + "\n```";
        //: AI chat: the user's bubble for the Write Tests quick action; the code follows.
        quickActionTurn(QStringLiteral("Write unit tests for:"), tr("Write unit tests for:"));
    } else if (action == "comment") {
        prompt = "Add clear comments to this code. Output the code with comments:\n\n```\n" + safeContext + "\n```";
        //: AI chat: the user's bubble for the Add Comments quick action; the code follows.
        quickActionTurn(QStringLiteral("Add comments to:"), tr("Add comments to:"));
    } else if (action == "docs") {
        prompt = "Generate documentation (docstrings/JSDoc/etc) for this code. Output the code with docs:\n\n```\n" + safeContext + "\n```";
        //: AI chat: the user's bubble for the Generate Docs quick action; the code follows.
        quickActionTurn(QStringLiteral("Generate docs for:"), tr("Generate docs for:"));
    } else if (action == "optimize") {
        prompt = "Optimize this code for performance. Explain what you changed and output the optimized code:\n\n```\n" + safeContext + "\n```";
        //: AI chat: the user's bubble for the Optimize quick action; the code follows.
        quickActionTurn(QStringLiteral("Optimize:"), tr("Optimize:"));
    } else if (action == "translate") {
        prompt = "Translate this code to Python (if not already Python) or to JavaScript (if already Python). Output only the translated code:\n\n```\n" + safeContext + "\n```";
        //: AI chat: the user's bubble for the Translate quick action; the code follows.
        quickActionTurn(QStringLiteral("Translate Python ↔ JavaScript:"), tr("Translate Python ↔ JavaScript:"));
    } else if (action == "fix-json" || action == "fix-html" || action == "fix-sql") {
        // v0.1.40 strict format fix. The system prompt is overridden a
        // few lines below to AiIntent::strictFixSystemPrompt so the
        // model gets the same minimal-change rules as Tools → JSON Tools.
        QString format = (action == "fix-json") ? "JSON"
                       : (action == "fix-html") ? "HTML" : "SQL";
        prompt = "Fix ONLY the broken parts of this " + format
               + ". Make MINIMAL changes. PRESERVE the original line order, "
                 "key/element order, and formatting. Do NOT reorder, do NOT "
                 "reformat, do NOT add new content. Return ONLY the corrected "
                 + format + ".\n\nBROKEN " + format + ":\n" + safeContext;
        //: AI chat: the user's bubble for Fix JSON / HTML / SQL; %1 = JSON, HTML or SQL; the code follows.
        quickActionTurn("Fix " + format + " (minimal change):", tr("Fix %1 (minimal change):").arg(format));
    } else if (action == "custom") {
        // Scrub the user-typed text too, in case they pasted a key directly
        // into the chat input.
        m_sentQuestion = inputTextForSend();  // given back as typed if refused unsent
        const QString userText = scrubAndCount(m_sentQuestion);
        customUserText = userText;
        // v0.1.38 — only inline m_context if it's a REAL user selection.
        // Pre-v0.1.38 every casual chat appended the entire open file
        // (because m_context falls back to the full file when there's no
        // selection). Now: selection → inline as fenced code; no selection
        // → just the user's text. Workspace-level questions about the
        // file still benefit from the workspace-context block via the
        // shouldAttachWorkspace gate; or use Coding Mode's read_file tool
        // for explicit file access.
        if (m_contextIsSelection && !safeContext.isEmpty()) {
            prompt = userText + "\n\n```\n" + safeContext + "\n```";
            userBubbleText = userText + "\n\n" + safeContext;
        } else {
            prompt = userText;
            userBubbleText = userText;
        }
        // v0.1.56 — `@file` mentions. Scan the user's typed text for
        // `@<path>` tokens, resolve each via AiTools::resolveSafePath,
        // read the file (cap 64 KB / file, 256 KB total), and append
        // each as `[file: <relpath>]\n<content>\n[end file]` to the
        // outgoing prompt. The visible bubble keeps the bare `@<path>`
        // tokens — only the request body gets the inlined contents.
        resolveFileMentions(prompt);
        // A released held question came from m_sendOverride: the input keeps
        // what was typed meanwhile.
        if (m_useSendOverride) m_sendOverrideTaken = true;
        else m_customInput->clear();
    }

    // ─── Resolve attached file (if any) → image base64 OR appended text ──
    QStringList imagesBase64;
    if (!m_pendingFilePath.isEmpty()) {
        QString imageB64;
        QString reason;
        // v0.1.43 — when Data Mode is on AND the attachment is a CSV, swap
        // the raw-text dump for a compact schema-aware preview so a 50 MB
        // CSV doesn't blow the model's context window. The model can still
        // query the full file via the csv_query tool.
        QString fileText;
        if (dataMode && CsvAnalyst::looksLikeCsv(m_pendingFilePath)) {
            fileText = CsvAnalyst::buildPreviewText(m_pendingFilePath);
        } else {
            fileText = extractFileContent(m_pendingFilePath, m_pendingFileKind, imageB64, reason);
        }
        if (!imageB64.isEmpty()) {
            // Vision-model image attachment
            imagesBase64 << imageB64;
            QFileInfo fi(m_pendingFilePath);
            userBubbleText = QString("[image: %1]\n%2").arg(fi.fileName()).arg(userBubbleText);
            if (!userBubbleDisplay.isEmpty())
                userBubbleDisplay = QString("[image: %1]\n%2").arg(fi.fileName()).arg(userBubbleDisplay);
        } else if (!fileText.isEmpty()) {
            // Text-extracted attachment — embed in the prompt as context.
            // Scrub credentials before forwarding (a user could attach a
            // .env file with secrets without thinking about it).
            const QString safeFileText = scrubAndCount(fileText);
            QFileInfo fi(m_pendingFilePath);
            QString header = QString("\n\n--- Attached file: %1 ---\n").arg(fi.fileName());
            prompt = prompt + header + safeFileText + "\n--- end file ---\n";
            const QString tag = (dataMode && CsvAnalyst::looksLikeCsv(m_pendingFilePath))
                                  ? QStringLiteral("csv") : QStringLiteral("file");
            userBubbleText = QString("[%1: %2]\n%3").arg(tag, fi.fileName(), userBubbleText);
            if (!userBubbleDisplay.isEmpty())
                userBubbleDisplay = QString("[%1: %2]\n%3").arg(tag, fi.fileName(), userBubbleDisplay);
        } else if (!reason.isEmpty()) {
            setStatus(tr("✗ attachment error: %1").arg(reason), true);
        }

        // Clear the attachment after sending so the next message is fresh
        m_sentFile = m_pendingFilePath;
        m_sentFileKind = m_pendingFileKind;
        m_pendingFilePath.clear();
        m_pendingFileKind.clear();
        m_attachmentChip->setVisible(false);
        m_attachmentChip->setFixedHeight(0);
    }

    // Prepend the workspace-awareness block IF this scenario actually
    // benefits from it. The gating function says no for:
    //   * Coding Mode (code-only output, workspace just bloats prompt)
    //   * Explain / Transform with a non-empty selection (selection IS context)
    //   * Chat with a casual greeting ("hi", "thanks") -- the load-bearing
    //     fix for the qwen3.5:0.8b / 2b "{"command":...}" hallucination
    //
    // It still attaches workspace context for project-level questions
    // like "show me my files" and code-shaped chat ("how do I import X?").
    const bool attachWorkspace =
        AiSystemPrompt::shouldAttachWorkspace(intent, m_context, customUserText);
    // v0.1.55 — workspace attachment is gated on the privacy toggle AND on
    // the mode being Coding. Without the gate, Chat-mode questions like
    // "what's a closure?" (when there's a `.py` open) would still attach
    // the file because hasOpenFileKeyword fires on "the file" buried in
    // a model's tone. Now: blind unless Coding+Share are both green.
    // v0.1.111 — assemble the workspace block via the SINGLE source of truth
    // (computeOutgoingContext), the same call the context-chip preview uses, so
    // what the user saw in the chip/popover is exactly what we send. The per-
    // source exclude flags are applied inside it. Its internal CredScrub count
    // is folded into the outer redactionCount so the status warning stays right.
    const OutgoingContext oc = computeOutgoingContext(attachWorkspace);
    if (oc.attached && !oc.text.isEmpty()) {
        prompt = oc.text + "\n---\n\n" + prompt;
    }
    redactionCount += oc.redactions;
    // Exclude flags are an in-the-moment gesture — reset after each send and
    // refresh the chip so the next turn starts from the full context.
    m_ctxExcludeCurrentFile = m_ctxExcludeOtherTabs = m_ctxExcludeTree = false;
    refreshContextChips();

    // Surface the redaction in the status bar so the user knows we caught
    // something and can decide whether to rotate the secret. We do this
    // BEFORE rendering the user bubble so the warning is the first thing
    // they see; setStatus is overwritten by streaming-stats milliseconds
    // later, but it persists long enough for the warning to register.
    if (redactionCount > 0) {
        setStatus(tr("⚠ Redacted %n credential(s) from outgoing prompt — rotate any real secrets",
                     nullptr, int(redactionCount)), true);
    }

    // Opt-in debug sink for end-to-end verification of the context pipeline.
    // Enable with NOTEPATRA_AI_DEBUG=1 to dump the exact prompt going to the
    // model. Never left on by default — writes nothing when the env is unset.
    if (qEnvironmentVariableIntValue("NOTEPATRA_AI_DEBUG") == 1) {
        QFile f("/tmp/notepatra-ai-prompt.log");
        if (f.open(QIODevice::WriteOnly | QIODevice::Append)) {
            f.write(("=== " + QDateTime::currentDateTime().toString(Qt::ISODate)
                     + " ===\n").toUtf8());
            f.write("[SYSTEM]\n"); f.write(systemPrompt.toUtf8()); f.write("\n");
            f.write("[USER]\n");   f.write(prompt.toUtf8());       f.write("\n\n");
            f.close();
        }
    }

    // v0.1.114 (B1, item 6) — a NEW user turn discards any approval left open
    // from a prior turn: resolve the held tool call with a structured cancel and
    // neutralise the card BEFORE the render below, so a stale card can't be
    // re-created and no zombie tool call is left unanswered.
    if (!m_openApprovals.isEmpty())
        cancelPendingWriteApprovals(QStringLiteral("new-turn-started"));

    dropUnsentQuestion();  // a question refused before sending is replaced by this one
    appendUserBubble(userBubbleText, userBubbleDisplay);
    beginTurnContextNotice();

    // v0.1.70 — state-injection for the no-file-open case. When the user
    // is in Coding mode with Auto-attach ON but no editor file is open,
    // earlier chat-history turns may still contain "turn on Share file"
    // advice from when the toggle was OFF. Even a 26B-parameter model
    // (gemma4:26b, qwen3:27b) will sometimes copy that pattern from
    // history despite a corrected system prompt — models weight recent
    // conversational context heavily.
    //
    // Pre-v0.1.70: I shipped a hard short-circuit that returned a fixed
    // reply for any user message in this state. That was too aggressive
    // — a casual "hi" got the file-open prompt as if it were a code
    // question.
    //
    // Current fix: prepend a state marker DIRECTLY to the user prompt
    // sent to the model. The user's visible chat bubble (already
    // appended via appendUserBubble above) is untouched — only the API
    // payload carries the prefix. The model sees state info in-turn,
    // which it honours far more reliably than a system prompt that
    // contradicts older chat history.
    {
        const bool codingNow = (m_codingMode && m_codingMode->isChecked());
        const bool shareNow  = Config::instance().aiShareOpenFile;
        const bool noFile    = m_currentFilePath.isEmpty() && m_currentFileText.isEmpty();
        if (codingNow && shareNow && noFile) {
            const QString stateMarker = QStringLiteral(
                "[Current state: the Auto-attach-open-file toggle is "
                "ALREADY ON. The user has NO editor file open right now "
                "(the active tab is Welcome or an empty new buffer). "
                "Do NOT advise enabling the toggle — it is already on. "
                "If the user's question requires file content, tell them "
                "to open a file with Ctrl+O or File > Open. Otherwise "
                "respond normally to whatever they asked.]\n\n");
            prompt = stateMarker + prompt;
        }
    }

    clearHoldOutcome();  // the send goes out: a wait's "Not sent" is over
    beginAssistantBubble();
    if (m_stopBtn) m_stopBtn->setEnabled(true);  // hardening: guard m_stopBtn

    // v0.1.35 — agent-loop activation. Tools fire when:
    //   1. Coding Mode is on (the user has explicitly opted into agent
    //      behaviour — read_file in non-coding chat would be jarring), AND
    //   2. EITHER the active model is in the Ollama tool-allowlist
    //      (qwen3, llama3.1+, hermes3, mistral-nemo, granite3, gpt-oss,
    //      etc.) OR the backend is OpenAI-compat (in which case we
    //      always send tools — OpenRouter / OpenAI / Anthropic / vLLM /
    //      LM Studio handle support detection server-side and ignore
    //      the field for non-tool models).
    //   3. The user actually has a workspace root open (no point
    //      offering file tools without a workspace).
    QJsonArray toolsForRequest;
    abandonTurnWork();  // nothing of an earlier turn may land in this one
    m_pendingToolResults = QJsonArray();
    m_toolCallsThisTurn = 0;
    m_toolCallsTotal = 0;
    m_toolRoundsThisTurn = 0;
    m_finalAnswerRound = false;
    m_toolsActiveThisTurn = false;
    // v0.1.112 — perseveration breaker + force-finalize are per-turn state.
    m_repeatGuard.reset();
    m_pendingSystemNudge.clear();
    m_lastToolErrorText.clear();
    m_turnToolActions.clear();
    // v0.1.111 — each new user turn re-arms the write gate; "approve all this
    // turn" is deliberately turn-scoped (never session-wide). Any still-open
    // approval from a prior turn was already discarded before appendUserBubble
    // above (structured cancel); clear the members as belt.
    m_turnWriteApprovalFile = false;
    m_pendingWriteApprovals = 0;
    m_streamFinishedAwaitingApproval = false;
    m_openApprovals.clear();
    // v0.1.115 — a fresh user turn supersedes any prior truncation notice.
    m_truncatedActive = false;
    m_truncatedReason.clear();
    if (toolModeActive && !m_workspaceRoot.isEmpty()) {
        if (currentModelSupportsTools()) {
            toolsForRequest = AiTools::availableTools();
            // v0.1.114 (B1, item 1) — HOST-side write-tool gating. availableTools()
            // hands the FULL registry to every mode; only the Compose and Agent
            // segments (which are Coding-only) may see write-capable tools. The
            // coding-Chat segment and Data mode are read-only tool surfaces, so we
            // strip every mutating tool (write_file / apply_diff / anything
            // isMutatingTool() flags) BEFORE it reaches the model. This makes the
            // "Chat has no write tools" contract TRUE at the host, not merely a
            // request in the system prompt a model could ignore. query_sql /
            // csv_query are NOT mutating tools and stay available to Data mode.
            const bool writeCapableSegment =
                codingMode && (m_chatModeSegment == ChatModeSegment::Compose
                            || m_chatModeSegment == ChatModeSegment::Agent);
            if (!writeCapableSegment) {
                QJsonArray filtered;
                for (const QJsonValue &tv : qAsConst(toolsForRequest)) {
                    const QString tname = tv.toObject()
                                              .value(QStringLiteral("function")).toObject()
                                              .value(QStringLiteral("name")).toString();
                    if (isMutatingTool(tname)) continue;   // drop write_file / apply_diff
                    filtered.append(tv);
                }
                toolsForRequest = filtered;
            }
            // The Agent segment also offers run_project_command (approved
            // per command on its card). No other surface has it.
            if (codingMode && m_chatModeSegment == ChatModeSegment::Agent)
                toolsForRequest.append(AgentCommand::toolDefinition());
            m_toolsActiveThisTurn = true;
            m_lastSystemPromptForTools = systemPrompt;
            m_lastToolsArray = toolsForRequest;
        }
    }

    // v0.1.70 — build the prior-turns JSON array so the model actually
    // sees conversation history. Pre-v0.1.70 each send() to ollama.cpp
    // reset m_messages to [system, currentUser] — turn N landed as if it
    // were turn 1, and the user reported "context lost" in Coding mode.
    // Skip the last entry (= current user message just appended by
    // appendUserBubble) and skip Error roles (those aren't real turns,
    // just UI surface for stream/network failures).
    QJsonArray priorJson;
    {
        const QVector<ChatMessage> &history = activeMessages();
        const int historyTail = history.size() - 1;   // exclude current user msg
        for (int i = 0; i < historyTail; ++i) {
            const ChatMessage &m = history.at(i);
            if (m.role == ChatMessage::Error) continue;
            QJsonObject obj;
            obj["role"] = (m.role == ChatMessage::User)
                              ? QStringLiteral("user")
                              : QStringLiteral("assistant");
            obj["content"] = m.text;
            priorJson.append(obj);
        }
    }
    // v0.1.71 — tag the request with the active mode so AiInteractionLog
    // can filter by chat/coding/data. The setter is cheap; no protocol
    // change to the actual HTTP payload.
    {
        const bool isCoding = (m_codingMode && m_codingMode->isChecked());
        const bool isData   = (m_dataMode && m_dataMode->isChecked());
        m_ollama->setMode(isCoding ? "coding" : isData ? "data" : "chat");
    }

    // v0.1.115 — snapshot this exact turn so a truncation Retry re-issues an
    // identical generate() (same prompt/system/tools/history) instead of
    // re-deriving it from input + context state that may have since mutated.
    m_retryValid       = true;
    m_retryPrompt      = prompt;
    m_retryModel       = m_ollama->model();
    m_retryKey         = m_ollama->capsKey(m_retryModel);
    m_retrySystemPrompt = systemPrompt;
    m_retryThinking    = m_thinkingCheck->isChecked();
    m_retryImages      = imagesBase64;
    m_retryTools       = toolsForRequest;
    m_retryPriorJson   = priorJson;

    m_ollama->generate(prompt, systemPrompt, m_thinkingCheck->isChecked(),
                       imagesBase64, toolsForRequest, priorJson);
    m_turnClientKey = m_ollama->capsKey(m_ollama->model());
    if (m_ollama->refusedUnsent()) takeBackRefusedRequest(action);
    m_sentQuestion.clear();
    m_sentFile.clear();
    m_sentFileKind.clear();
}

// Nothing of the request reached the model: the question goes back into the
// input and its file back into the attachment slot, as a held question that
// is not sent does, and the refusal offers Retry.
void AIPanel::takeBackRefusedRequest(const QString &action) {
    m_refusedActive = true;
    m_refusedWholeTurn = true;
    m_refusedInput.clear();
    m_refusedFile = m_sentFile;
    m_refusedQuestionBack = action == QLatin1String("custom") && !m_sentQuestion.isEmpty();
    m_refusedAwaitsGiveBack = false;
    if (m_refusedQuestionBack) {
        if (m_useSendOverride) {
            // A released held question: releaseHeldSend gives it back, once.
            m_sendOverrideTaken = false;
            m_refusedAwaitsGiveBack = true;
        } else {
            m_refusedInput = giveBackQuestion(m_sentQuestion);
        }
    }
    giveBackAttachment(m_sentFile, m_sentFileKind);
    renderRefusedNotice();
}

// The previous question was refused before it was sent and is not retried:
// it and its refusal leave the conversation (they were never a turn).
void AIPanel::dropUnsentQuestion() {
    if (!m_refusedActive) return;
    QVector<ChatMessage> &msgs = activeMessages();
    if (m_refusedWholeTurn && msgs.size() >= 2 && msgs.last().role == ChatMessage::Error
        && msgs.at(msgs.size() - 2).role == ChatMessage::User) {
        msgs.removeLast();
        msgs.removeLast();
        scheduleChatSave();
    }
    m_refusedActive = m_refusedWholeTurn = m_refusedQuestionBack = false;
    m_refusedInput.clear();
    m_refusedFile.clear();
}

// ───── Chat-bubble rendering ──────────────────────────────────────────

void AIPanel::clearChat() {
    // During a held send the input holds what was typed while it waited:
    // Clear keeps it (and its Undo), as Stop does.
    const bool wasHeld = !m_heldSendKey.isEmpty();
    if (m_ollama) m_ollama->cancel();  // hardening: guard m_ollama (clearChat can be invoked during teardown)
    abandonTurnWork();
    // A question waiting to be sent is not part of the chat: it comes back
    // to the input, after the input is cleared below.
    const QString heldQuestion = m_heldSendText;
    m_heldSendText.clear();
    const QString heldFile = m_heldFilePath, heldKind = m_heldFileKind;
    m_heldFilePath.clear();
    m_heldFileKind.clear();
    cancelHeldSend();
    for (int i = m_lateNotices.size() - 1; i >= 0; --i)
        if (m_lateNotices[i].first == &activeMessages()) m_lateNotices.remove(i);
    // An approved change still running reports in a notice: its conversation
    // is gone.
    for (const auto &run : qAsConst(m_runningMutations))
        if (run && run->history == &activeMessages()) run->history = nullptr;
    // An outcome held for the reply being written again goes with that
    // reply: it becomes a notice of the cleared conversation.
    QStringList heldNotices;
    for (int i = 0; i < m_heldLateNotes.size();) {
        const auto &h = m_heldLateNotes.at(i);
        if (h.first && h.first->conversation == &activeMessages()) {
            h.first->history = nullptr;
            heldNotices << h.second.shown;
            m_heldLateNotes.remove(i);
        } else {
            ++i;
        }
    }
    // The cleared conversation's project-command cards and "allow again"
    // grants go with it (abandonTurnWork above stopped a running command).
    forgetCommandCards(&activeMessages());
    settleStopButton();
    // v0.1.111 — clearing the chat deletes any open approval card; trip its
    // decided flag + reset the gate counters so nothing strands.
    cancelPendingWriteApprovals(QStringLiteral("chat-cleared"));
    // The cleared turn is over, as after Stop: no tool round goes on and no
    // result is sent (a change still running reports in a notice). Its reply
    // had often ended already, so no stream handler resets this.
    m_pendingToolResults = QJsonArray();
    m_toolsActiveThisTurn = false;
    m_toolCallsThisTurn = 0;
    m_toolCallsTotal = 0;
    m_toolRoundsThisTurn = 0;
    m_finalAnswerRound = false;
    m_turnClientKey.clear();

    if (m_recordProcess) {
        QProcess *recordProcess = m_recordProcess;
        m_recordProcess = nullptr;
        disconnect(recordProcess, nullptr, this, nullptr);
        stopProcessTree(recordProcess, /*gently=*/true);  // waits, then kills what is left
        recordProcess->deleteLater();
    }

    if (m_transcribeProcess) {
        QProcess *transcribeProcess = m_transcribeProcess;
        m_transcribeProcess = nullptr;
        disconnect(transcribeProcess, nullptr, this, nullptr);
        stopProcessTree(transcribeProcess, /*gently=*/true);  // waits, then kills what is left
        transcribeProcess->deleteLater();
    }

    if (m_voiceBtn) m_voiceBtn->setEnabled(true);  // hardening: guard m_voiceBtn
    updateVoiceButtonVisual(false);

    if (m_chatLayout) aiClearChat(m_chatLayout);
    m_dataWelcomeFrame = nullptr;  // wiped by aiClearChat above; clear our pointer to avoid use-after-free
    m_codingWelcomeFrame = nullptr;  // ditto for the v0.1.57 Coding welcome card
    // v0.1.112 — clearing the chat also drops the perseveration state.
    m_repeatGuard.reset();
    m_pendingSystemNudge.clear();
    m_lastToolErrorText.clear();
    m_turnToolActions.clear();
    m_currentAssistantText.clear();
    m_inAssistantBubble = false;
    m_streamingCard = nullptr;
    m_streamingBody = nullptr;
    m_lastResponse.clear();
    // v0.1.115 — a reset drops any pending truncation notice + retry snapshot.
    m_truncatedActive = false;
    m_truncatedReason.clear();
    m_refusedActive = m_refusedWholeTurn = m_refusedQuestionBack = false;
    m_refusedInput.clear();
    m_refusedFile.clear();
    m_turnMessages = nullptr;
    m_turnUserIndex = -1;
    m_turnNoticeFlags = 0;
    m_retryValid = false;
    if (!wasHeld) {
        // Clear empties the input and drops its attachment.
        if (m_customInput) m_customInput->clear();  // hardening: guard m_customInput
        restorePendingAttachment(QString(), QString());
    }
    giveBackQuestion(heldQuestion);
    // The held question's attachment comes back with it, unless the user
    // attached another file during the wait (that one stays).
    giveBackAttachment(heldFile, heldKind);

    if (!m_recordedAudioPath.isEmpty()) {
        QFileInfo audioInfo(m_recordedAudioPath);
        QFile::remove(m_recordedAudioPath);
        QFile::remove(audioInfo.absolutePath() + "/" + audioInfo.completeBaseName() + ".txt");
        m_recordedAudioPath.clear();
    }

    // v0.1.67 — Reset clears ONLY the active mode's transcript, not all
    // three. The other two modes keep their independent history. Persist
    // the new state (the active vector is now empty; the others are
    // unchanged) immediately to disk so a kill-and-restart doesn't bring
    // the cleared bubbles back.
    activeMessages().clear();
    saveChatHistoryNow();
    for (const QString &n : qAsConst(heldNotices)) {
        m_lateNotices.append(qMakePair(static_cast<const void *>(&activeMessages()), n));
        if (m_chatLayout) renderContextNotice(n);
    }
    const QString notReattached = takeNotReattached();
    setStatus(notReattached.isEmpty() ? tr("AI Assistant session reset (active mode only)")
                                      : tr("AI Assistant session reset (active mode only).") + notReattached,
              false);
}

void AIPanel::updateVoiceButtonVisual(bool recording) {
    if (!m_voiceBtn) return;

    if (recording) {
        m_voiceBtn->setIcon(makeStopIcon(Qt::white));
        m_voiceBtn->setIconSize(QSize(18, 18));
        m_voiceBtn->setToolTip(tr("Stop recording and transcribe the captured speech locally"));
        m_voiceBtn->setStyleSheet(aiIconButtonStyle(QColor("#C54A4A"), true));
    } else {
        m_voiceBtn->setIcon(makeMicrophoneIcon(QColor("#F2C14E")));
        m_voiceBtn->setIconSize(QSize(18, 18));
        m_voiceBtn->setToolTip(tr("Record speech and transcribe it locally with whisper CLI"));
        m_voiceBtn->setStyleSheet(aiIconButtonStyle(QColor("#F2C14E")));
    }
    m_voiceBtn->setText("");
}

// ───────────────────────────────────────────────────────────────────────
// Widget-based chat rendering — bulletproof bubbles
// ───────────────────────────────────────────────────────────────────────
//
// Each message is a standalone QFrame styled via widget QSS (which Qt
// renders fully and reliably), not HTML-CSS in a QTextBrowser (which
// silently drops nested backgrounds). The rendering cost is comparable
// for our message volumes; the visual certainty is the whole point.

// Where the next transcript row goes: after the last row, before the pinned
// widgets and the stretch that end the column.
static int aiChatInsertIndex(QVBoxLayout *layout) {
    int i = layout->count();
    while (i > 0) {
        QLayoutItem *it = layout->itemAt(i - 1);
        QWidget *w = it->widget();
        if (!it->spacerItem() && !(w && w->property(kChatPinnedProp).toBool())) break;
        --i;
    }
    return i;
}

static void aiClearChat(QVBoxLayout *layout) {
    if (!layout) return;
    // Remove the transcript rows; the pinned widgets and the stretch stay.
    // (This used to keep only the last item, which dropped the stretch on
    // the first re-render: every row then shared the free height and a
    // short reply showed it as blank space inside its bubble.)
    for (int n = aiChatInsertIndex(layout); n > 0; --n) {
        QLayoutItem *it = layout->takeAt(0);
        if (QWidget *w = it->widget()) w->deleteLater();
        delete it;
    }
}

// User bubble — right-aligned, accent fill, rounded pill. Uses an outer
// QHBoxLayout with stretch-on-left to push the bubble to the right edge.
static void aiAddUserBubble(QVBoxLayout *target, const QString &text,
                            const AiPalette &pal) {
    auto *row = new QWidget;
    row->setStyleSheet("background: transparent;");
    auto *rowLay = new QHBoxLayout(row);
    rowLay->setContentsMargins(0, 0, 0, 10);
    rowLay->addStretch(1);

    // v0.1.61 — wrap pill + copy button in a vertical stack so the copy
    // icon sits just under the pill, right-aligned. Users have been asking
    // to copy their own prompt back (re-edit, paste elsewhere) and the
    // assistant card has had a copy button forever — now both sides match.
    auto *stack = new QWidget;
    stack->setStyleSheet("background: transparent;");
    auto *stackLay = new QVBoxLayout(stack);
    stackLay->setContentsMargins(0, 0, 0, 0);
    stackLay->setSpacing(2);

    auto *pill = new QFrame;
    pill->setObjectName("userPill");
    pill->setStyleSheet(QString(
        "#userPill { background: %1; border-radius: 14px; }")
        .arg(pal.userBg));
    auto *pillLay = new QVBoxLayout(pill);
    pillLay->setContentsMargins(14, 10, 14, 10);
    pillLay->setSpacing(0);
    auto *msg = new QLabel(text);
    msg->setWordWrap(true);
    msg->setTextInteractionFlags(Qt::TextSelectableByMouse);
    msg->setStyleSheet(QString(
        "color: %1; font-size: 13px; font-weight: 500; background: transparent;")
        .arg(pal.userFg));
    msg->setMaximumWidth(480);
    pillLay->addWidget(msg);
    stackLay->addWidget(pill, 0, Qt::AlignRight);

    auto *copyBtn = new QPushButton(QCoreApplication::translate("AIPanel", "⧉ copy"));
    copyBtn->setCursor(Qt::PointingHandCursor);
    copyBtn->setFlat(true);
    copyBtn->setToolTip(QCoreApplication::translate("AIPanel", "Copy this message to the clipboard"));
    copyBtn->setStyleSheet(QString(
        "QPushButton { "
        "  color: %1; font-size: 10px; font-weight: 600; "
        "  padding: 2px 8px; border: none; "
        "  background: transparent; "
        "} "
        "QPushButton:hover { color: %2; text-decoration: underline; }")
        .arg(pal.muted, pal.accentText));
    QObject::connect(copyBtn, &QPushButton::clicked, copyBtn, [text]() {
        QApplication::clipboard()->setText(text);
    });
    stackLay->addWidget(copyBtn, 0, Qt::AlignRight);

    rowLay->addWidget(stack, 0, Qt::AlignRight);

    target->insertWidget(aiChatInsertIndex(target), row);
}

// Assistant card — distinct background, accent left stripe, model label,
// copy button, QTextBrowser body with markdown rendering.
static QFrame *aiAddAssistantCard(QVBoxLayout *target,
                                  const AIPanel::ChatMessage &msg,
                                  int messageIndex,
                                  const AiPalette &pal,
                                  std::function<void(int)> copyCb,
                                  QTextBrowser **outBody) {
    auto *card = new QFrame;
    card->setObjectName("assistantCard");
    card->setStyleSheet(QString(
        "#assistantCard { "
        "  background: %1; "
        "  border: 1px solid %2; "
        "  border-left: 4px solid %3; "
        "  border-radius: 8px; "
        "} "
        "QLabel { background: transparent; }")
        .arg(pal.assistBg, pal.assistBorder, pal.assistAccent));

    auto *outer = new QVBoxLayout(card);
    outer->setContentsMargins(20, 18, 20, 18);
    outer->setSpacing(12);

    auto *headerRow = new QHBoxLayout;
    headerRow->setContentsMargins(0, 0, 0, 4);
    headerRow->setSpacing(10);
    auto *modelLbl = new QLabel(msg.model.isEmpty() ? QStringLiteral("AI") : msg.model.toUpper());
    modelLbl->setStyleSheet(QString(
        "color: %1; font-size: 10px; font-weight: 700; letter-spacing: 1.2px;")
        .arg(pal.assistAccentText));
    headerRow->addWidget(modelLbl);
    // v0.1.70 — stats now sit INLINE in the header row right after the
    // model name (saves a whole row of vertical chrome). User asked:
    // "on the same level so this will give us enough space". Format
    // matches the live streaming label: "⏱ N tok · X tok/s · Y s".
    if (msg.elapsedMs >= 0 || msg.evalTokens > 0) {
        const qint64 ms = msg.elapsedMs >= 0 ? msg.elapsedMs : 0;
        const double secs = ms / 1000.0;
        QString inlineStats;
        if (msg.evalTokens > 0 && ms > 200) {
            const double tps = msg.evalTokens * 1000.0 / ms;
            inlineStats = QCoreApplication::translate("AIPanel", "⏱ %1 tok · %2 tok/s · %3 s")
                              .arg(msg.evalTokens)
                              .arg(QString::number(tps, 'f', 1))
                              .arg(QString::number(secs, 'f', 1));
        } else if (msg.evalTokens > 0) {
            inlineStats = QCoreApplication::translate("AIPanel", "⏱ %1 tok · %2 s")
                              .arg(msg.evalTokens)
                              .arg(QString::number(secs, 'f', 1));
        } else {
            inlineStats = QCoreApplication::translate("AIPanel", "⏱ %1 s").arg(QString::number(secs, 'f', 1));
        }
        auto *inlineStatsLbl = new QLabel(inlineStats);
        inlineStatsLbl->setStyleSheet(QString(
            "color: %1; font-size: 10px; font-weight: 500; "
            "letter-spacing: 0.3px; padding: 0; opacity: 0.75;")
            .arg(pal.linkFg));
        headerRow->addWidget(inlineStatsLbl);
    }
    headerRow->addStretch(1);
    auto *copyBtn = new QPushButton(QCoreApplication::translate("AIPanel", "⧉ copy"));
    copyBtn->setCursor(Qt::PointingHandCursor);
    copyBtn->setFlat(true);
    copyBtn->setStyleSheet(QString(
        "QPushButton { "
        "  color: %3; font-size: 10px; font-weight: 600; "
        "  padding: 3px 10px; border: 1px solid %2; border-radius: 10px; "
        "  background: transparent; "
        "} "
        "QPushButton:hover { background: %1; color: white; border: 1px solid %1; }")
        .arg(pal.accent, pal.assistBorder, pal.accentText));
    QObject::connect(copyBtn, &QPushButton::clicked, card, [copyCb, messageIndex]() {
        copyCb(messageIndex);
    });
    headerRow->addWidget(copyBtn);
    outer->addLayout(headerRow);

    auto *divider = new QFrame;
    divider->setFrameShape(QFrame::HLine);
    divider->setStyleSheet(QString(
        "background: %1; border: none; max-height: 1px;")
        .arg(pal.assistBorder));
    outer->addWidget(divider);

    // v0.1.70 — the standalone stats row below the divider was moved
    // INTO the header row (next to the model name) for vertical density.
    // See the headerRow construction above.

    auto *body = new QTextBrowser;
    body->setReadOnly(true);
    body->setOpenLinks(false);
    body->setFrameShape(QFrame::NoFrame);
    body->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    body->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    // v0.1.90 — explicit QMenu rules so the right-click context menu
    // (Copy / Select All / etc.) renders with proper bg/fg contrast.
    // Without these, the menu inherits a dark cascade with no foreground
    // colour set and items look like an all-black rectangle.
    body->setStyleSheet(QString(
        "QTextBrowser { background: transparent; color: %1; border: none; padding: 0; }"
        "QMenu { background-color: %2; color: %1; border: 1px solid %3; }"
        "QMenu::item { padding: 5px 22px 5px 22px; }"
        "QMenu::item:selected { background-color: %3; color: %1; }"
        "QMenu::separator { height: 1px; background: %3; margin: 4px 8px; }")
        .arg(pal.assistFg, pal.assistBg, pal.assistBorder));
    // Kill QTextDocument's default 4 px frame margin so the rendered HTML
    // sits flush with the QTextBrowser edges. Without this, the auto-sized
    // height kept growing extra pixels per render and leaving white space
    // under short replies.
    body->document()->setDocumentMargin(0);

    // Render the message — markdown for assistant text.
    const QString bodyHtml = markdownBodyHtml(msg.text, messageIndex);
    body->setHtml(bodyHtml);

    // Auto-fit height to content. Re-runs on:
    //   1. contentsChanged — every new token streams in
    //   2. viewport resize — when the panel/splitter changes width, the
    //      text reflows so document.size().height changes; without this
    //      hook the body kept its old height and left a tall empty band.
    auto refit = [body]() {
        const int w = body->viewport()->width();
        if (w <= 0) return;
        body->document()->setTextWidth(w);
        // No +N slop — the document's own size() is the exact content
        // height with documentMargin(0). Anything extra shows as empty
        // space at the bottom of the bubble, which is the bug the user
        // flagged ("a lot of white space at the end").
        const int h = int(body->document()->size().height());
        body->setFixedHeight(qMax(20, h));
    };
    QObject::connect(body->document(), &QTextDocument::contentsChanged,
                     card, refit);

    // Install an event filter on the viewport so width changes (panel
    // resize, splitter drag, fullscreen toggle) trigger an immediate
    // re-fit instead of relying on a future content change.
    class ResizeRefitter : public QObject {
    public:
        ResizeRefitter(QObject *parent, std::function<void()> fn)
            : QObject(parent), m_fn(std::move(fn)) {}
        bool eventFilter(QObject *, QEvent *e) override {
            if (e->type() == QEvent::Resize && m_fn) m_fn();
            return false;
        }
    private:
        std::function<void()> m_fn;
    };
    body->viewport()->installEventFilter(new ResizeRefitter(body, refit));

    // First-paint sizing. Use a reasonable initial width so the document
    // wraps and we get a non-trivial first height; the viewport-resize
    // hook above will tighten it once the real width is known.
    body->document()->setTextWidth(420);
    refit();
    outer->addWidget(body);

    // ── v0.1.43 — render any ```chart fenced JSON specs as real QCharts ──
    // The model is instructed (via the DataAnalyst system prompt) to emit
    // a fenced ```chart {...} block when a visualization helps. We parse
    // each one and append a QChartView widget under the prose body so the
    // user sees a real interactive chart alongside the explanation.
    //
    // Layout breathing room: outer->setContentsMargins(14) gives the chart
    // visible padding inside the card. Each chart widget is wrapped in a
    // small spacer so consecutive charts (or chart + prose) don't touch.
    {
        static const QRegularExpression kChartFence(
            QStringLiteral("```chart\\s*\\n([\\s\\S]*?)```"));
        QRegularExpressionMatchIterator it = kChartFence.globalMatch(msg.text);
        while (it.hasNext()) {
            const QRegularExpressionMatch m = it.next();
            const QString json = m.captured(1).trimmed();
            QString chartErr;
            QWidget *chart = ChartRender::renderFromSpec(json, card, &chartErr);
            if (chart) {
                auto *spacer = new QWidget(card);
                spacer->setFixedHeight(14);
                spacer->setStyleSheet("background: transparent;");
                outer->addWidget(spacer);
                chart->setMinimumHeight(280);  // give charts real estate
                outer->addWidget(chart);
                auto *afterSpacer = new QWidget(card);
                afterSpacer->setFixedHeight(10);
                afterSpacer->setStyleSheet("background: transparent;");
                outer->addWidget(afterSpacer);
            } else if (!chartErr.isEmpty()) {
                auto *errLbl = new QLabel(QCoreApplication::translate("AIPanel", "⚠ Chart spec error: %1").arg(chartErr));
                errLbl->setStyleSheet(
                    "color: #c0392b; font-size: 11px; font-style: italic; "
                    "padding: 10px 0; margin: 6px 0;");
                errLbl->setWordWrap(true);
                outer->addWidget(errLbl);
            }
        }
    }

    // Bottom margin between cards — bumped 12 → 22 so successive assistant
    // turns get clear breathing room instead of crowding into a wall of text.
    auto *row = new QWidget;
    row->setStyleSheet("background: transparent;");
    auto *rowLay = new QVBoxLayout(row);
    rowLay->setContentsMargins(0, 0, 0, 22);
    rowLay->setSpacing(0);
    rowLay->addWidget(card);

    target->insertWidget(aiChatInsertIndex(target), row);
    if (outBody) *outBody = body;
    return card;
}

static void aiAddErrorCard(QVBoxLayout *target, const QString &text,
                           const AiPalette &pal) {
    auto *card = new QFrame;
    card->setObjectName("errorCard");
    card->setStyleSheet(QString(
        "#errorCard { "
        "  background: %1; color: %2; "
        "  border: 1px solid %3; border-left: 4px solid %3; "
        "  border-radius: 8px; "
        "} "
        "QLabel { background: transparent; color: %2; }")
        .arg(pal.errBg, pal.errFg, pal.errBorder));
    auto *lay = new QVBoxLayout(card);
    lay->setContentsMargins(14, 12, 14, 12);
    lay->setSpacing(4);
    auto *lbl = new QLabel(QCoreApplication::translate("AIPanel", "ERROR"));
    lbl->setStyleSheet(QString(
        "color: %1; font-size: 10px; font-weight: 700; letter-spacing: 1.2px;")
        .arg(pal.errBorder));
    lay->addWidget(lbl);
    auto *body = new QLabel(text);
    body->setWordWrap(true);
    body->setTextInteractionFlags(Qt::TextSelectableByMouse);
    lay->addWidget(body);

    auto *row = new QWidget;
    row->setStyleSheet("background: transparent;");
    auto *rowLay = new QVBoxLayout(row);
    rowLay->setContentsMargins(0, 0, 0, 12);
    rowLay->setSpacing(0);
    rowLay->addWidget(card);
    target->insertWidget(aiChatInsertIndex(target), row);
}

void AIPanel::renderTranscript() {
    if (!m_chatLayout) return;
    // v0.1.114 (B1, item 6) — a re-render (theme/mode switch, apply, history
    // load) deletes the write-approval card widget (it lives in m_chatLayout and
    // is NOT part of activeMessages()). We DO NOT cancel the held tool call here:
    // the pending-approval RECORD lives in m_openApprovals and survives; the card
    // is simply re-created at the bottom of this render (see the tail of this
    // function). This is the load-bearing fix — the v0.1.111 attempt cancelled
    // the card on every re-render, and because responseStats fires renderTranscript
    // synchronously right after finished(), the card was destroyed before the user
    // could ever click it, making the whole gate non-functional. A genuine discard
    // (mode switch, new turn, Stop, clearChat, stream error) is done by those paths
    // calling cancelPendingWriteApprovals() BEFORE they re-render, so m_openApprovals
    // is already empty here and nothing stale is re-created.
    // v0.1.38 crash fix: stop the live streaming-stats timer + nullify the
    // QLabel pointer BEFORE we delete the streaming card. aiClearChat
    // deleteLater()s every widget in m_chatLayout including m_streamingCard
    // and its child m_streamingStats. Without this stop+nullify, the
    // 250ms timer kept firing on the dangling QLabel pointer (the
    // existing `if (!m_streamingStats) return` check doesn't catch a
    // dangling-but-non-null pointer) → use-after-free crash on
    // setText(). Reproduces by clicking Coding Mode mid-stream.
    if (m_streamingStatsTimer) m_streamingStatsTimer->stop();
    m_streamingStats = nullptr;
    m_streamingTokenCount = 0;
    m_streamingStartMs = 0;
    aiClearChat(m_chatLayout);
    m_dataWelcomeFrame = nullptr;  // pointed at a now-deleteLater'd widget
    m_codingWelcomeFrame = nullptr;  // ditto for the v0.1.57 Coding welcome card
    m_streamingCard = nullptr;
    m_streamingBody = nullptr;

    const AiPalette pal = aiPalette();
    const QVector<ChatMessage> &msgs = activeMessages();
    auto copyCb = [this](int index) {
        const QVector<ChatMessage> &cbMsgs = activeMessages();
        if (index >= 0 && index < cbMsgs.size()) {
            QApplication::clipboard()->setText(cbMsgs.at(index).text);
            setStatus(tr("✓ Response copied to clipboard"), false);
        }
    };
    // A turn's context notice comes after the turn (before the next user
    // message, or at the end).
    // Project commands that ran: each card follows its turn's question (one
    // whose question is gone goes to the end).
    QHash<int, QVector<QSharedPointer<PendingApproval>>> commandsAt;
    for (const auto &pa : qAsConst(m_commandCards)) {
        if (!pa || !pa->command || pa->command->conversation != &msgs) continue;
        const CommandRun &cr = *pa->command;
        int at = -1;
        if (cr.userIndex >= 0 && cr.userIndex < msgs.size()
            && msgs.at(cr.userIndex).role == ChatMessage::User && msgs.at(cr.userIndex).text == cr.userText)
            at = cr.userIndex;
        for (int i = msgs.size() - 1; at < 0 && i >= 0; --i)
            if (msgs.at(i).role == ChatMessage::User && msgs.at(i).text == cr.userText) at = i;
        commandsAt[at].append(pa);
    }
    QString pendingNote;
    int pendingNoteIndex = -1;
    auto flushNote = [&]() {
        if (pendingNote.isEmpty()) return;
        QLabel *l = renderContextNotice(pendingNote);
        if (m_turnMessages == &msgs && pendingNoteIndex == m_turnUserIndex)
            m_turnNoticeLabel = l;
        pendingNote.clear();
    };
    for (int i = 0; i < msgs.size(); ++i) {
        const ChatMessage &m = msgs.at(i);
        if (m.role == ChatMessage::User) {
            flushNote();
            aiAddUserBubble(m_chatLayout, m.displayText.isEmpty() ? m.text : m.displayText, pal);
            for (const auto &pa : commandsAt.value(i)) renderCommandCard(pa);
            pendingNote = m.contextNote;
            pendingNoteIndex = i;
        } else if (m.role == ChatMessage::Error) {
            aiAddErrorCard(m_chatLayout, m.text, pal);
        } else {
            QTextBrowser *body = nullptr;
            aiAddAssistantCard(m_chatLayout, m, i, pal, copyCb, &body);
            if (body) {
                connect(body, &QTextBrowser::anchorClicked,
                        this, &AIPanel::handleChatLink);
            }
        }
    }
    flushNote();
    // v0.1.53 — re-render the Data Analyst welcome card if we're in Data
    // mode with an empty chat and the user hasn't dismissed it. Covers the
    // "Reset" path (active vector cleared → renderTranscript) and the initial
    // first-mode-toggle path.
    if (msgs.isEmpty()
        && m_dataMode && m_dataMode->isChecked()
        && !Config::instance().aiHideDataWelcome) {
        renderDataWelcomeCard();
    }
    // v0.1.57 — same idea for the Coding welcome card.
    if (msgs.isEmpty()
        && m_codingMode && m_codingMode->isChecked()
        && !Config::instance().aiHideCodingWelcome) {
        renderCodingWelcomeCard();
    }
    // v0.1.115 — plain Chat intent has no welcome card of its own; give its
    // empty transcript a lightweight placeholder (example prompts + a truthful
    // capability line). Only when neither Coding nor Data owns the empty state.
    {
        const bool coding = m_codingMode && m_codingMode->isChecked();
        const bool data   = m_dataMode   && m_dataMode->isChecked();
        if (msgs.isEmpty() && !coding && !data)
            renderChatEmptyState();
    }

    // v0.1.115 — re-create the truncation notice from the ephemeral flag so a
    // theme/mode re-render keeps it under the last assistant bubble. Comes
    // AFTER the message loop (tail insert) so it reads as attached to the reply.
    if (m_truncatedActive)
        renderTruncationNotice(m_truncatedReason);
    if (m_refusedActive)
        renderRefusedNotice();

    // v0.1.114 (B1, item 6) — re-create the card for every STILL-OPEN approval
    // so a held mutating tool call survives this re-render (theme/mode/history)
    // and the user can still decide. Resolved approvals were removed from
    // m_openApprovals; genuine discards emptied it before re-rendering — so this
    // only re-creates cards that are legitimately still awaiting the user.
    for (const auto &pa : qAsConst(m_openApprovals))
        if (pa && pa->decided && !*pa->decided) renderApprovalCard(pa);
    // An approved change still running keeps its card ("Applying…") in the
    // conversation it belongs to.
    for (const auto &run : qAsConst(m_runningMutations))
        if (run && run->history == &activeMessages())
            renderApprovalCard(run->pa);
    for (const auto &pa : commandsAt.value(-1)) renderCommandCard(pa);
    for (const auto &n : qAsConst(m_lateNotices))
        if (n.first == &activeMessages()) renderContextNotice(n.second);

    // Scroll to bottom after layout settles
    QTimer::singleShot(0, m_chatArea, [this]() {
        if (m_chatArea) {
            m_chatArea->verticalScrollBar()->setValue(
                m_chatArea->verticalScrollBar()->maximum());
        }
    });
}

void AIPanel::appendErrorBubble(const QString &text) {
    ChatMessage message;
    message.role = ChatMessage::Error;
    // hardening: never push a totally empty error — the user must see SOMETHING.
    message.text = text.isEmpty() ? tr("AI request failed.") : text;
    activeMessages().push_back(message);
    scheduleChatSave();
    if (m_chatLayout) renderTranscript();  // hardening: skip render when chat surface not built yet
}

// ─────────────────────────────────────────────────────────────────────────────
// Data Analyst welcome card (v0.1.53)
//
// When the user toggles into Data mode for the first time on a fresh chat,
// pop a rich card at the top of the chat area that explains what Data mode
// does, shows the current model's capability check, lists saved DB
// connections, and offers three clickable example prompts to seed the input.
//
// The card is removed automatically once any chat content exists or the
// user clicks "Hide". The "Hide" choice is sticky via Config::aiHideDataWelcome.
// ─────────────────────────────────────────────────────────────────────────────
// ─────────────────────────────────────────────────────────────────────────────
// renderGroupedModelTree — v0.1.55 live cloud-catalog dropdown for
// OpenRouter / OpenAI. Takes the raw `/v1/models` array, groups by provider
// prefix (id format = "<provider>/<model>"), sorts groups by a curated
// importance order, then writes the dropdown as section headers + indented
// model entries with a "<provider>/<model>  ·  $in/$out" price suffix.
// ─────────────────────────────────────────────────────────────────────────────
QString AIPanel::currentModelName() const {
    // m_ollama->model() is the model of the last request sent (set in
    // sendPrompt). Returns empty for a placeholder like "(detecting…)" so
    // callers can fall back gracefully.
    if (!m_ollama) return QString();
    const QString m = m_ollama->model().trimmed();
    if (m.isEmpty() || m.startsWith('(')) return QString();
    return m;
}

bool AIPanel::currentModelSupportsTools() const {
    if (!m_ollama) return false;
    const QString model = m_ollama->model();
    if (model.isEmpty()) return false;

    // For non-Ollama backends, the server decides — always send tools.
    if (m_ollama->backend() != OllamaClient::Ollama) return true;

    // For Ollama: prefer the /api/show capabilities cache. "tools" in the
    // capabilities array is Ollama's own ground-truth answer to the
    // function-calling question. Falls back to the substring allowlist
    // when the cache hasn't been populated yet (first turn after model
    // selection, or /api/show failed).
    auto it = m_ollamaModelCaps.constFind(m_ollama->capsKey(model));
    if (it != m_ollamaModelCaps.constEnd() && !it.value().isEmpty()) {
        return it.value().contains(QStringLiteral("tools"), Qt::CaseInsensitive);
    }
    return AiTools::modelLikelySupportsTools(model);
}

// ─────────────────────────────────────────────────────────────────────────────
// dragEnterEvent / dropEvent — accept file drops onto the AI panel.
//
// Drop semantics mirror attachFile(): the first dropped local file is staged
// as m_pendingFilePath / m_pendingFileKind, the attachment chip appears, and
// extractFileContent runs at send time. Every kind is accepted regardless of
// model — an unsupported image is the backend's error to report, and that
// error lands in the chat transcript. Drops with no local file
// are silently ignored — same behaviour as MainWindow's drop handler.
// ─────────────────────────────────────────────────────────────────────────────
void AIPanel::dragEnterEvent(QDragEnterEvent *event) {
    if (event->mimeData()->hasUrls()) event->acceptProposedAction();
}

void AIPanel::dropEvent(QDropEvent *event) {
    const QList<QUrl> urls = event->mimeData()->urls();
    if (urls.isEmpty()) return;

    // Only handle the first file — the AI panel attaches one file at a time.
    // Future improvement: stack multiple chips. For now, drop[0] wins.
    QString path;
    for (const QUrl &u : urls) {
        if (u.isLocalFile()) { path = u.toLocalFile(); break; }
    }
    if (path.isEmpty()) return;  // remote URLs / non-file drops aren't supported

    // Mirror attachFile()'s extension → kind detection so the chip / icon /
    // send-time extraction behaves identically regardless of how the file
    // landed in m_pendingFilePath.
    QFileInfo fi(path);
    const QString ext = fi.suffix().toLower();
    QString kind;
    static const QStringList imageExts = {"png", "jpg", "jpeg", "webp", "gif", "bmp"};
    if (imageExts.contains(ext))                       kind = QStringLiteral("image");
    else if (ext == QLatin1String("pdf"))              kind = QStringLiteral("pdf");
    else if (ext == QLatin1String("docx") || ext == QLatin1String("doc"))   kind = QStringLiteral("docx");
    else if (ext == QLatin1String("pptx") || ext == QLatin1String("ppt"))   kind = QStringLiteral("pptx");
    else if (ext == QLatin1String("xlsx") || ext == QLatin1String("xls"))   kind = QStringLiteral("xlsx");
    else                                               kind = QStringLiteral("text");

    // Same as attachFile() body from m_pendingFilePath onward.
    m_pendingFilePath = path;
    m_pendingFileKind = kind;

    const QString name   = fi.fileName();
    const qint64  sizeKb = fi.size() / 1024;
    // v0.1.70 — emoji file-type badges replaced with plain ASCII so
    // attachment chips don't tofu on systems without color-emoji fonts.
    QString icon = QStringLiteral("[file]");
    if      (kind == QLatin1String("image")) icon = QStringLiteral("[img]");
    else if (kind == QLatin1String("pdf"))   icon = QStringLiteral("[pdf]");
    else if (kind == QLatin1String("docx"))  icon = QStringLiteral("[doc]");
    else if (kind == QLatin1String("pptx"))  icon = QStringLiteral("[ppt]");
    else if (kind == QLatin1String("xlsx"))  icon = QStringLiteral("[xls]");

    if (m_attachmentChip) {
        //: %1 = file-type badge such as [pdf], %2 = file name, %3 = size in KB
        m_attachmentChip->setText(tr("%1 %2 (%3 KB) — will be included as context. Click chip to remove.")
                                  .arg(icon).arg(name).arg(sizeKb));
        m_attachmentChip->setVisible(true);
        m_attachmentChip->setFixedHeight(24);
        m_attachmentChip->installEventFilter(this);
    }

    //: %2 = attachment kind keyword (image, pdf, docx, pptx, xlsx, text)
    setStatus(tr("✓ Attached (drop): %1 (%2)").arg(name).arg(kind), false);
    event->acceptProposedAction();
}

// Visible "Attached: X · Y" chip in Data mode. Walks the saved
// db-connections.json, counts tables per connection (best-effort —
// shows the count only when listTables succeeded), and renders a tight
// one-line summary so the user can see at a glance which databases the
// model will actually see. Without this chip the user had no way to
// know whether the system prompt picked up their connection — the
// failure mode was a silent "I see workspace files instead" answer.
void AIPanel::refreshAttachedDbsChip() {
    if (!m_attachedDbsChip) return;
    if (!m_dataMode || !m_dataMode->isChecked()) {
        m_attachedDbsChip->setVisible(false);
        return;
    }
    const auto records = DbConnections::loadAll();
    if (records.isEmpty()) {
        m_attachedDbsChip->setText(
            tr("No databases attached. Click <b>Manage Connections…</b> "
               "to add one — the model only sees data sources listed here."));
        m_attachedDbsChip->setStyleSheet(
            "QLabel { color: #B07A1F; font-size: 11px; padding: 2px 8px; "
            "background: rgba(255,159,67,0.10); border-radius: 3px; }");
        m_attachedDbsChip->setVisible(true);
        return;
    }
    QStringList parts;
    for (const auto &r : records) {
        bool ok = false;
        QString errorKind;
        const QStringList tables = DbConnections::listTables(r, &ok, &errorKind);
        const QString safeName = r.name.toHtmlEscaped();
        if (ok) {
            parts << tr("<b>%1</b> (%2 tables)")
                .arg(safeName).arg(tables.size());
        } else if (errorKind == QLatin1String("file_in_use")) {
            // Busy, not broken: another part of the app has the file open.
            parts << tr("<b>%1</b> (in use elsewhere in Notepatra just now)").arg(safeName);
        } else {
            parts << tr("<b>%1</b> <span style='color:#c0392b'>"
                "(can't connect)</span>").arg(safeName);
        }
    }
    m_attachedDbsChip->setText(
        tr("✓ Attached: %1 — visible to the model via <code>query_sql</code>.")
            .arg(parts.join(" · ")));
    m_attachedDbsChip->setStyleSheet(
        "QLabel { color: #2c8c2c; font-size: 11px; padding: 2px 8px; "
        "background: rgba(46,160,67,0.08); border-radius: 3px; }");
    m_attachedDbsChip->setVisible(true);
}

// Dropdown row decoration removed — Notepatra no longer paints models
// amber/green based on hand-maintained "is this model strong enough"
// substring lists. Every row reads in the default foreground colour,
// no second-guessing tooltips. The user picks; the backend decides.
void AIPanel::decorateModelsByMode() {
    if (!m_modelCombo) return;
    auto *m = qobject_cast<QStandardItemModel*>(m_modelCombo->model());
    if (!m) return;
    const QBrush defaultBrush;
    for (int i = 0; i < m_modelCombo->count(); ++i) {
        QStandardItem *item = m->item(i);
        if (!item) continue;
        if (!(item->flags() & Qt::ItemIsSelectable)) continue;
        item->setForeground(defaultBrush);
        item->setToolTip(QString());
    }
}

void AIPanel::renderGroupedModelTree(const QJsonArray &dataArr) {
    if (!m_modelCombo) return;
    QSignalBlocker blockSignals(m_modelCombo);
    const QString prev = m_modelCombo->currentText();
    m_modelCombo->clear();

    // Group by provider prefix (the part before "/" in the id).
    QMap<QString, QVector<QJsonObject>> grouped;
    for (const QJsonValue &v : dataArr) {
        const QJsonObject obj = v.toObject();
        const QString id = obj.value("id").toString();
        if (id.isEmpty()) continue;
        const QString prov = id.contains('/') ? id.section('/', 0, 0) : "other";
        grouped[prov].append(obj);
    }

    // Curated provider order — flagships first, then mid-tier, then long
    // tail alphabetised. Anything not listed falls into "Other".
    static const QStringList CURATED_ORDER = {
        "anthropic",      // Claude
        "openai",         // GPT
        "google",         // Gemini
        "deepseek",       // R1, V3
        "meta-llama",     // Llama
        "mistralai",      // Mistral
        "qwen",           // Qwen / Qwen-Coder
        "x-ai",           // Grok
        "minimax",        // MiniMax
        "moonshotai",     // Kimi
        "z-ai",           // GLM
        "nvidia",         // Nemotron
        "amazon",         // Nova
        "cohere",         // Command R
        "perplexity",     // Sonar
        "nousresearch",   // Hermes
        "01-ai",          // Yi
        "baidu",          // ERNIE
    };

    auto formatPrice = [](const QJsonObject &obj) -> QString {
        const QJsonObject p = obj.value("pricing").toObject();
        const double inP  = p.value("prompt").toString().toDouble();
        const double outP = p.value("completion").toString().toDouble();
        if (inP == 0.0 && outP == 0.0) return tr("free", "model price");
        // OpenRouter prices are per-token; convert to per-M-tokens.
        const double inM = inP * 1'000'000.0;
        const double outM = outP * 1'000'000.0;
        //: Price per million tokens: %1 = input, %2 = output
        return tr("$%1/$%2 per M")
            .arg(inM, 0, 'g', 3).arg(outM, 0, 'g', 3);
    };

    auto pretty = [](const QString &id) -> QString {
        // Strip provider prefix; keep tag suffix (":free" / ":beta" / etc).
        return id.contains('/') ? id.section('/', 1) : id;
    };

    auto *qsim = qobject_cast<QStandardItemModel *>(m_modelCombo->model());
    auto addHeader = [this, qsim](const QString &text) {
        if (m_modelCombo->count() > 0) m_modelCombo->insertSeparator(m_modelCombo->count());
        m_modelCombo->addItem(text);
        if (qsim) qsim->item(m_modelCombo->count() - 1)->setEnabled(false);
    };

    // v0.1.55 — provider synonyms / aliases users actually type. Users
    // search "claude" or "anthropic" interchangeably, "xai" without a dash
    // for x-ai/grok, "gemini" for google. Each item gets these merged
    // into its Qt::UserRole+2 search blob so the QCompleter can match on
    // them.
    static const QMap<QString, QString> PROVIDER_SYNONYMS = {
        {"anthropic",    "claude haiku sonnet opus"},
        {"openai",       "gpt o1 o3 chatgpt"},
        {"google",       "gemini bard palm"},
        {"deepseek",     "deepseek r1 v3"},
        {"meta-llama",   "llama meta facebook"},
        {"mistralai",    "mistral codestral"},
        {"qwen",         "alibaba"},
        {"x-ai",         "xai grok elon"},
        {"minimax",      "abab"},
        {"moonshotai",   "kimi moonshot"},
        {"z-ai",         "glm zai zhipu"},
        {"nvidia",       "nemotron"},
        {"amazon",       "aws nova bedrock"},
        {"cohere",       "command"},
        {"perplexity",   "sonar pplx"},
        {"nousresearch", "hermes nous"},
        {"01-ai",        "yi zeroone"},
        {"baidu",        "ernie"},
    };

    auto addProviderGroup = [&](const QString &provKey,
                                const QString &headerText) {
        if (!grouped.contains(provKey)) return;
        const QVector<QJsonObject> models = grouped.take(provKey);
        addHeader(tr("── %1  (%2 models) ──")
                  .arg(headerText).arg(models.size()));
        const QString synonyms = PROVIDER_SYNONYMS.value(provKey);
        for (const QJsonObject &m : models) {
            const QString id = m.value("id").toString();
            const QString name = m.value("name").toString();
            const QString priceStr = formatPrice(m);
            const QString label = QString("    %1  ·  %2")
                                    .arg(pretty(id))
                                    .arg(priceStr);
            m_modelCombo->addItem(label);
            const int idx = m_modelCombo->count() - 1;
            m_modelCombo->setItemData(idx, id, Qt::UserRole);
            // v0.1.55 — search blob in Qt::EditRole. QCompleter reads
            // EditRole when matching the typed text, while the popup
            // renders DisplayRole. So typing "xai" / "claude" / "gpt"
            // matches the blob even though the visible label is just
            // "claude-opus-4-5 · $15/$75 per M". The blob fuses:
            //   * full id (so "anthropic/claude-…" matches)
            //   * model's friendly name ("GPT-5 Codex")
            //   * curated header ("Anthropic — Claude")
            //   * raw provider key ("x-ai")
            //   * synonyms ("xai", "grok", "elon" for x-ai;
            //     "claude haiku sonnet opus" for anthropic; etc.)
            //   * the visible label itself
            const QString blob = QStringList{
                label, id, name, headerText, provKey, synonyms
            }.join(' ').toLower();
            m_modelCombo->setItemData(idx, blob, Qt::EditRole);
            // Keep UserRole+2 around for any tooling that wants the raw
            // blob without round-tripping through EditRole.
            m_modelCombo->setItemData(idx, blob, Qt::UserRole + 2);
            // Tooltip = full id + name + description (truncated).
            const QString desc = m.value("description").toString().left(280);
            const qint64 ctx   = m.value("context_length").toVariant().toLongLong();
            m_modelCombo->setItemData(idx,
                tr("%1\n\n%2\n\nContext: %3 tokens · Pricing: %4")
                    .arg(name.isEmpty() ? id : name, desc)
                    .arg(ctx).arg(priceStr),
                Qt::ToolTipRole);
        }
    };

    static const QMap<QString, QString> NICE_NAMES = {
        {"anthropic",    "Anthropic — Claude"},
        {"openai",       "OpenAI — GPT / o1 / o3"},
        {"google",       "Google — Gemini"},
        {"deepseek",     "DeepSeek"},
        {"meta-llama",   "Meta — Llama"},
        {"mistralai",    "Mistral AI"},
        {"qwen",         "Alibaba — Qwen"},
        {"x-ai",         "xAI — Grok"},
        {"minimax",      "MiniMax"},
        {"moonshotai",   "Moonshot AI — Kimi"},
        {"z-ai",         "Z.ai — GLM"},
        {"nvidia",       "NVIDIA"},
        {"amazon",       "Amazon — Nova"},
        {"cohere",       "Cohere"},
        {"perplexity",   "Perplexity"},
        {"nousresearch", "NousResearch — Hermes"},
        {"01-ai",        "01.AI — Yi"},
        {"baidu",        "Baidu — ERNIE"},
    };

    for (const QString &provKey : CURATED_ORDER) {
        if (NICE_NAMES.contains(provKey))
            addProviderGroup(provKey, NICE_NAMES.value(provKey));
        else
            addProviderGroup(provKey, provKey);
    }
    // Any remaining providers — long tail, alphabetised.
    QStringList rest = grouped.keys();
    rest.sort(Qt::CaseInsensitive);
    for (const QString &k : rest) {
        addProviderGroup(k, k.toUpper().left(1) + k.mid(1));
    }

    m_modelCombo->setEnabled(true);
    int restoreIdx = m_modelCombo->findText(prev);
    if (restoreIdx >= 0) m_modelCombo->setCurrentIndex(restoreIdx);
    else if (m_modelCombo->count() > 1) m_modelCombo->setCurrentIndex(1);

    const QString backendName =
        Config::instance().aiBaseUrl.contains("openrouter", Qt::CaseInsensitive)
            ? "OpenRouter" : "OpenAI";
    setStatus(tr("%1 — %2 models from live API · grouped by provider · "
                      "type a custom id to override")
                  .arg(backendName).arg(dataArr.size()),
              false);
    decorateModelsByMode();
}

void AIPanel::renderDataWelcomeCard() {
    if (!m_chatLayout) return;
    if (m_dataWelcomeFrame) return;  // already shown

    const AiPalette pal = aiPalette();
    const QString modelName = m_modelCombo ? m_modelCombo->currentText() : QString();
    const bool capable = AiTools::modelCapableOfDataAnalysis(modelName);
    const int connCount = DbConnections::loadAll().size();

    auto *card = new QFrame;
    card->setFrameShape(QFrame::StyledPanel);
    card->setStyleSheet(QString(
        "QFrame { background: %1; border: 1px solid #FF9F43; border-radius: 10px; }"
        "QLabel { background: transparent; color: %2; }")
        .arg(pal.assistBg, pal.chatFg));

    auto *cardLay = new QVBoxLayout(card);
    cardLay->setContentsMargins(16, 14, 16, 14);
    cardLay->setSpacing(10);

    // Title row
    auto *titleRow = new QHBoxLayout;
    titleRow->setSpacing(8);
    auto *title = new QLabel(tr("Data Analyst Mode"));
    {
        QFont f = title->font();
        f.setPointSize(f.pointSize() + 2);
        f.setBold(true);
        title->setFont(f);
        title->setStyleSheet("color: #FF9F43;");
    }
    titleRow->addWidget(title, 1);
    auto *hideBtn = new QPushButton(tr("Hide"));
    hideBtn->setFlat(true);
    hideBtn->setCursor(Qt::PointingHandCursor);
    hideBtn->setToolTip(tr("Don't show this card again — you can re-enable it from Preferences"));
    hideBtn->setStyleSheet(QString(
        "QPushButton { color: %1; background: transparent; border: none; "
        "padding: 2px 8px; font-size: 11px; }"
        "QPushButton:hover { color: %2; }")
        .arg(pal.muted, pal.accentText));
    connect(hideBtn, &QPushButton::clicked, this, [this]() {
        Config::instance().aiHideDataWelcome = true;
        Config::instance().save();
        removeDataWelcomeCard();
    });
    titleRow->addWidget(hideBtn);
    cardLay->addLayout(titleRow);

    // v0.1.70 Medium cleanup — blurb + example chip rows + multi-row status
    // block all removed. Data mode is a "drop in a DB / CSV, ask questions"
    // workflow — the welcome card just needs to show: connection count,
    // model capability, and a Manage Connections shortcut. Tips below.

    // Compact horizontal status row: DB · Model ✓ · [Manage]
    // v0.1.70 — emoji icons (🔌 🤖) replaced with plain-ASCII labels so the
    // row renders on systems without a color-emoji font (Linux + some
    // Windows). Cross-platform safe.
    auto *statusRow = new QHBoxLayout;
    statusRow->setSpacing(8);

    auto *connLabel = new QLabel(connCount == 0
        ? tr(
            "<img src=':/icons/database.svg' width='13' height='13' style='vertical-align:middle;'>"
            "  <i>no connections</i>")
        : tr(
            "<img src=':/icons/database.svg' width='13' height='13' style='vertical-align:middle;'>"
            "  <b>%n conn(s)</b>", nullptr, int(connCount)));
    connLabel->setTextFormat(Qt::RichText);
    connLabel->setStyleSheet(QString("color: %1; font-size: 11px;").arg(pal.muted));
    statusRow->addWidget(connLabel);

    auto *sep1 = new QLabel(QStringLiteral("·"));
    sep1->setStyleSheet(QString("color: %1; font-size: 11px;").arg(pal.muted));
    statusRow->addWidget(sep1);

    auto *modelLabel = new QLabel(capable
        ? QString::fromUtf8(
            "<img src=':/icons/bot.svg' width='13' height='13' style='vertical-align:middle;'>"
            "  <b>%1</b>  "
            "<img src=':/icons/check.svg' width='13' height='13' style='vertical-align:middle;'>")
              .arg(modelName.isEmpty() ? tr("(no model)") : modelName)
        : QString::fromUtf8(
            "<img src=':/icons/bot.svg' width='13' height='13' style='vertical-align:middle;'>"
            "  <b>%1</b>  "
            "<img src=':/icons/alert-triangle.svg' width='13' height='13' style='vertical-align:middle;'>")
              .arg(modelName.isEmpty() ? tr("(no model)") : modelName));
    modelLabel->setTextFormat(Qt::RichText);
    modelLabel->setStyleSheet(QString("color: %1; font-size: 11px;").arg(pal.muted));
    statusRow->addWidget(modelLabel);

    statusRow->addStretch(1);

    auto *manageBtn = new QPushButton(tr("Manage…"));
    manageBtn->setCursor(Qt::PointingHandCursor);
    manageBtn->setStyleSheet(QString(
        "QPushButton { background: #FF9F43; color: white; border: none; "
        "border-radius: 4px; padding: 3px 10px; font-size: 11px; font-weight: 600; }"
        "QPushButton:hover { background: #FFA94D; }"));
    connect(manageBtn, &QPushButton::clicked, this, [this]() {
        DbConnectionsDialog dlg(this);
        dlg.exec();
        if (m_dataWelcomeFrame) {
            removeDataWelcomeCard();
            renderDataWelcomeCard();
        }
    });
    statusRow->addWidget(manageBtn);
    cardLay->addLayout(statusRow);

    // Tools-incapable hint only when needed (rare).
    if (!capable) {
        auto *fix = new QLabel(tr(
            "<i>Model too small for multi-table SQL. Try "
            "<code>ollama pull qwen2.5-coder:14b</code> or a cloud model "
            "(Claude Sonnet · GPT-5 · Gemini 2.5 Pro · DeepSeek-V3).</i>"));
        fix->setTextFormat(Qt::RichText);
        fix->setWordWrap(true);
        fix->setStyleSheet(QString("color: %1; font-size: 11px;").arg(pal.muted));
        cardLay->addWidget(fix);
    }

    // Tips footer — compact one-liner.
    auto *tipsFooter = new QLabel(tr(
        "<i>Tips: drop a CSV in editor · ask about saved DBs · charts render inline</i>"));
    tipsFooter->setTextFormat(Qt::RichText);
    tipsFooter->setWordWrap(true);
    tipsFooter->setStyleSheet(QString("color: %1; font-size: 11px;").arg(pal.muted));
    cardLay->addWidget(tipsFooter);

    // Insert at the top of m_chatLayout (above the trailing stretch).
    // m_chatLayout last item is the stretch (added in ctor at line ~979).
    m_chatLayout->insertWidget(0, card);
    m_dataWelcomeFrame = card;
}

void AIPanel::removeDataWelcomeCard() {
    if (!m_dataWelcomeFrame) return;
    m_dataWelcomeFrame->setParent(nullptr);
    m_dataWelcomeFrame->deleteLater();
    m_dataWelcomeFrame = nullptr;
}

// v0.1.57 — Coding-mode welcome card. Mirrors the Data welcome card pattern
// (renderDataWelcomeCard above) so users entering Coding mode for the first
// time see a quick tour of the new agentic features (Composer tab, @file
// mention, Ctrl+I inline edit, agentic git tools). Uses the same teal accent
// (#4EC9B0) as the Coding mode header. The git status pill is computed via
// QProcess with a 1s timeout so the card never blocks the UI; if git is
// missing, slow, or the workspace isn't a repo, the pill degrades gracefully.
void AIPanel::renderCodingWelcomeCard() {
    if (!m_chatLayout) return;
    if (m_codingWelcomeFrame) return;  // already shown

    const AiPalette pal = aiPalette();
    const QString modelName = m_modelCombo ? m_modelCombo->currentText() : QString();
    const bool toolsCapable = currentModelSupportsTools();

    auto *card = new QFrame;
    card->setFrameShape(QFrame::StyledPanel);
    card->setStyleSheet(QString(
        "QFrame { background: %1; border: 1px solid #4EC9B0; border-radius: 10px; }"
        "QLabel { background: transparent; color: %2; }")
        .arg(pal.assistBg, pal.chatFg));

    auto *cardLay = new QVBoxLayout(card);
    cardLay->setContentsMargins(16, 14, 16, 14);
    cardLay->setSpacing(10);

    // Title row + Hide button
    auto *titleRow = new QHBoxLayout;
    titleRow->setSpacing(8);
    auto *title = new QLabel(tr("Coding Mode"));
    {
        QFont f = title->font();
        f.setPointSize(f.pointSize() + 2);
        f.setBold(true);
        title->setFont(f);
        title->setStyleSheet("color: #4EC9B0;");
    }
    titleRow->addWidget(title, 1);
    auto *hideBtn = new QPushButton(tr("Hide"));
    hideBtn->setFlat(true);
    hideBtn->setCursor(Qt::PointingHandCursor);
    hideBtn->setToolTip(tr("Don't show this card again — you can re-enable it from Preferences"));
    hideBtn->setStyleSheet(QString(
        "QPushButton { color: %1; background: transparent; border: none; "
        "padding: 2px 8px; font-size: 11px; }"
        "QPushButton:hover { color: %2; }")
        .arg(pal.muted, pal.accentText));
    connect(hideBtn, &QPushButton::clicked, this, [this]() {
        Config::instance().aiHideCodingWelcome = true;
        Config::instance().save();
        removeCodingWelcomeCard();
    });
    titleRow->addWidget(hideBtn);
    cardLay->addLayout(titleRow);

    // v0.1.70 — blurb + Quick start chip rows removed for Medium cleanup
    // (user preferred a compact single-status-row design). The remaining
    // model + git status row + Tips footer below carry the essential info.

    // v0.1.70 Medium cleanup — model + git in a single horizontal status
    // row. Title row + this row + Tips footer = three lines total, vs the
    // pre-cleanup ~8 lines.
    auto *statusRow = new QHBoxLayout;
    statusRow->setSpacing(8);

    // v0.1.70 — inline SVG icons via Qt resources. Replaces the previous
    // ✓ / ⚠ Unicode glyphs with bundled icons that render identically on
    // Linux / macOS / Windows (Qt's runtime SVG plugin decodes them).
    auto *modelLabel = new QLabel(toolsCapable
        ? tr(
            "<img src=':/icons/bot.svg' width='13' height='13' style='vertical-align:middle;'>"
            "  Model:  <b>%1</b>  "
            "<img src=':/icons/check.svg' width='13' height='13' style='vertical-align:middle;'>")
              .arg(modelName.isEmpty() ? tr("(no model)") : modelName)
        : tr(
            "<img src=':/icons/bot.svg' width='13' height='13' style='vertical-align:middle;'>"
            "  Model:  <b>%1</b>  "
            "<img src=':/icons/alert-triangle.svg' width='13' height='13' style='vertical-align:middle;'>")
              .arg(modelName.isEmpty() ? tr("(no model)") : modelName));
    modelLabel->setTextFormat(Qt::RichText);
    modelLabel->setStyleSheet(QString("color: %1; font-size: 11px;").arg(pal.muted));
    statusRow->addWidget(modelLabel);

    auto *statusSep = new QLabel(QStringLiteral("·"));
    statusSep->setStyleSheet(QString("color: %1; font-size: 11px;").arg(pal.muted));
    statusRow->addWidget(statusSep);

    // Git status pill — uses QProcess with 1s timeout so render never blocks.
    // If the workspace is missing, not a git repo, or git times out, we fall
    // back to a friendly "not a repo / couldn't read state" line.
    auto *gitLabel = new QLabel;
    gitLabel->setTextFormat(Qt::RichText);
    gitLabel->setStyleSheet(QString("color: %1; font-size: 11px;").arg(pal.muted));
    gitLabel->setWordWrap(true);

    QString branch;
    int modifiedCount = 0;
    int aheadCount = 0;
    int behindCount = 0;
    bool isRepo = false;
    bool gitOk = true;

    if (!m_workspaceRoot.isEmpty()) {
        // Check if it's a git repo via rev-parse.
        QProcess pBranch;
        pBranch.start("git", { "-C", m_workspaceRoot, "rev-parse",
                               "--abbrev-ref", "HEAD" });
        if (pBranch.waitForStarted(500) && pBranch.waitForFinished(1000)
            && pBranch.exitCode() == 0) {
            branch = QString::fromUtf8(pBranch.readAllStandardOutput()).trimmed();
            isRepo = !branch.isEmpty();
        } else if (pBranch.state() != QProcess::NotRunning) {
            pBranch.kill();
            pBranch.waitForFinished(200);
            gitOk = false;
        }

        if (isRepo) {
            QProcess pStatus;
            // No .git/index.lock for a status: a terminal git at that
            // moment would fail on it.
            QProcessEnvironment statusEnv = QProcessEnvironment::systemEnvironment();
            statusEnv.insert(QStringLiteral("GIT_OPTIONAL_LOCKS"), QStringLiteral("0"));
            pStatus.setProcessEnvironment(statusEnv);
            pStatus.start("git", { "-c", "core.quotePath=false",
                                   "-C", m_workspaceRoot, "status",
                                   "--porcelain=v2", "-b" });
            if (pStatus.waitForStarted(500) && pStatus.waitForFinished(1000)
                && pStatus.exitCode() == 0) {
                const QString out = QString::fromUtf8(pStatus.readAllStandardOutput());
                const QStringList lines = out.split('\n', Qt::SkipEmptyParts);
                for (const QString &ln : lines) {
                    if (ln.startsWith("# branch.ab ")) {
                        // Format: "# branch.ab +N -M"
                        const QStringList parts = ln.split(' ', Qt::SkipEmptyParts);
                        for (const QString &p : parts) {
                            if (p.startsWith('+')) aheadCount = p.mid(1).toInt();
                            else if (p.startsWith('-')) behindCount = p.mid(1).toInt();
                        }
                    } else if (!ln.startsWith('#')) {
                        // Any non-header line is a tracked-change entry.
                        ++modifiedCount;
                    }
                }
            } else if (pStatus.state() != QProcess::NotRunning) {
                pStatus.kill();
                pStatus.waitForFinished(200);
                gitOk = false;
            }
        }
    }

    if (!gitOk) {
        gitLabel->setText(tr(
            "<img src=':/icons/git-branch.svg' width='13' height='13' style='vertical-align:middle;'>"
            "  <i>(couldn't read git)</i>"));
    } else if (isRepo) {
        QStringList parts;
        parts << QString("<b>%1</b>").arg(branch.toHtmlEscaped());
        if (modifiedCount > 0)
            parts << tr("%1 modified").arg(modifiedCount);
        if (aheadCount > 0)
            parts << tr("%1 ahead").arg(aheadCount);
        if (behindCount > 0)
            parts << tr("%1 behind").arg(behindCount);
        if (modifiedCount == 0 && aheadCount == 0 && behindCount == 0)
            parts << tr("clean", "git status: no changes");
        gitLabel->setText(QStringLiteral(
            "<img src=':/icons/git-branch.svg' width='13' height='13' style='vertical-align:middle;'>  ")
            + parts.join(" · "));
    } else if (m_workspaceRoot.isEmpty()) {
        gitLabel->setText(tr(
            "<img src=':/icons/git-branch.svg' width='13' height='13' style='vertical-align:middle;'>"
            "  <i>no workspace</i>"));
    } else {
        gitLabel->setText(tr(
            "<img src=':/icons/git-branch.svg' width='13' height='13' style='vertical-align:middle;'>"
            "  <i>not a repo</i>"));
    }
    gitLabel->setTextFormat(Qt::RichText);
    gitLabel->setStyleSheet(QString("color: %1; font-size: 11px;").arg(pal.muted));
    statusRow->addWidget(gitLabel);

    // Initialize-repo button appears INLINE in the status row only when
    // the workspace exists but is not a git repo.
    if (gitOk && !isRepo && !m_workspaceRoot.isEmpty()) {
        auto *initBtn = new QPushButton(tr("Initialize repo"));
        initBtn->setCursor(Qt::PointingHandCursor);
        initBtn->setStyleSheet(QString(
            "QPushButton { background: #4EC9B0; color: white; border: none; "
            "border-radius: 4px; padding: 3px 9px; font-size: 11px; font-weight: 600; }"
            "QPushButton:hover { background: #6FD9C2; }"));
        connect(initBtn, &QPushButton::clicked, this, [this]() {
            if (m_workspaceRoot.isEmpty()) return;
            const auto reply = QMessageBox::question(this,
                tr("Initialize git repository?"),
                tr("Run <code>git init</code> in:<br><b>%1</b><br><br>"
                   "This creates a <code>.git/</code> folder so the AI can "
                   "use git tools (log, diff, blame, status) on this "
                   "workspace.")
                    .arg(m_workspaceRoot.toHtmlEscaped()),
                QMessageBox::Ok | QMessageBox::Cancel,
                QMessageBox::Cancel);
            if (reply != QMessageBox::Ok) return;
            QProcess p;
            p.start("git", { "-C", m_workspaceRoot, "init" });
            if (!p.waitForStarted(1500)) {
                setStatus(tr("git not installed (apt install git)"), true);
                return;
            }
            p.waitForFinished(5000);
            if (p.exitCode() == 0) {
                setStatus(tr("✓ Initialized git repo in %1").arg(m_workspaceRoot), false);
            } else {
                const QString err = QString::fromUtf8(p.readAllStandardError()).trimmed();
                setStatus(tr("git init failed: %1").arg(err.isEmpty() ? tr("unknown error") : err), true);
            }
            // Refresh the card so the pill updates to the new branch state.
            if (m_codingWelcomeFrame) {
                removeCodingWelcomeCard();
                renderCodingWelcomeCard();
            }
        });
        statusRow->addWidget(initBtn);
    }
    statusRow->addStretch(1);
    cardLay->addLayout(statusRow);

    // Tools-hint only appears when the current model isn't tool-capable
    // (rare but important — the user needs to know AI tools won't work).
    if (!toolsCapable) {
        auto *toolsHint = new QLabel(tr(
            "<i>For agentic git / file edits, use a tool-capable model: "
            "Claude Sonnet · GPT-4o / GPT-5 · Gemini 2.5 Pro · qwen2.5-coder.</i>"));
        toolsHint->setTextFormat(Qt::RichText);
        toolsHint->setWordWrap(true);
        toolsHint->setStyleSheet(QString("color: %1; font-size: 11px;").arg(pal.muted));
        cardLay->addWidget(toolsHint);
    }

    // Tips footer — compact one-liner replacing the old Quick start chips.
    auto *tipsFooter = new QLabel(tr(
        "<i>Tips: <b>Ctrl+I</b> in editor · <b>@path/to/file.py</b> · "
        "<b>Compose</b> (Coding mode) for multi-file edits</i>"));
    tipsFooter->setTextFormat(Qt::RichText);
    tipsFooter->setWordWrap(true);
    tipsFooter->setStyleSheet(QString("color: %1; font-size: 11px;").arg(pal.muted));
    cardLay->addWidget(tipsFooter);

    // Insert at the top of m_chatLayout (above the trailing stretch).
    m_chatLayout->insertWidget(0, card);
    m_codingWelcomeFrame = card;
}

void AIPanel::removeCodingWelcomeCard() {
    if (!m_codingWelcomeFrame) return;
    m_codingWelcomeFrame->setParent(nullptr);
    m_codingWelcomeFrame->deleteLater();
    m_codingWelcomeFrame = nullptr;
}

void AIPanel::handleChatLink(const QUrl &url) {
    // copy://message/N  — copy the entire Nth message verbatim.
    if (url.scheme() == "copy") {
        const QString path = url.path();
        bool ok = false;
        const int index = path.section('/', -1).toInt(&ok);
        const QVector<ChatMessage> &msgs = activeMessages();
        if (ok && index >= 0 && index < msgs.size()) {
            // A user turn copies what its bubble shows.
            const ChatMessage &m = msgs.at(index);
            QApplication::clipboard()->setText(m.displayText.isEmpty() ? m.text : m.displayText);
            setStatus(tr("Assistant reply copied"), false);
        }
        return;
    }

    // copy-code://message/N/block/B  — copy just the raw source of the Bth
    // fenced code block in the Nth message. Gives users the ChatGPT /
    // Cursor-style per-snippet copy they expect.
    if (url.scheme() == "copy-code") {
        const QString path = url.path();  // /N/block/B  (leading / from URL)
        const QStringList parts = path.split('/', Qt::SkipEmptyParts);
        if (parts.size() >= 3 && parts[1] == "block") {
            bool okMsg = false, okBlk = false;
            const int msgIdx = parts[0].toInt(&okMsg);
            const int blkIdx = parts[2].toInt(&okBlk);
            const QVector<ChatMessage> &msgs = activeMessages();
            if (okMsg && okBlk && msgIdx >= 0 && msgIdx < msgs.size()) {
                const QString block = extractFencedBlock(msgs.at(msgIdx).text, blkIdx);
                if (!block.isEmpty()) {
                    QApplication::clipboard()->setText(block);
                    setStatus(tr("Code block copied"), false);
                    return;
                }
            }
        }
        setStatus(tr("Could not copy that code block"), true);
        return;
    }

    QDesktopServices::openUrl(url);
}

void AIPanel::appendUserBubble(const QString &text, const QString &displayText) {
    ChatMessage message;
    message.role = ChatMessage::User;
    message.text = text;
    if (displayText != text) message.displayText = displayText;
    activeMessages().push_back(message);
    // v0.1.67 — user submit is a key transition; force-save right away so a
    // crash mid-stream doesn't lose the prompt. The 2-second debounce stays
    // wired (via scheduleChatSave inside the assistant + stats paths) as a
    // backstop for the streaming chunk flurry.
    saveChatHistoryNow();
    renderTranscript();
}

void AIPanel::beginAssistantBubble() {
    // Live assistant card. During streaming we show plain text in the
    // body for speed (no incremental markdown reparsing). On end we
    // replace with the full markdown-rendered card.
    m_currentAssistantText.clear();
    m_inAssistantBubble = true;
    if (!m_chatLayout) return;
    const AiPalette pal = aiPalette();

    ChatMessage placeholder;
    placeholder.role = ChatMessage::Assistant;
    placeholder.model = m_ollama ? m_ollama->model() : QStringLiteral("AI");
    placeholder.text.clear();

    auto copyCb = [this](int) {
        if (!m_currentAssistantText.isEmpty()) {
            QApplication::clipboard()->setText(m_currentAssistantText);
        }
    };
    // Render the card with an empty body; we'll stream into it.
    m_streamingCard = aiAddAssistantCard(m_chatLayout, placeholder,
                                         activeMessages().size(), pal,
                                         copyCb, &m_streamingBody);
    if (m_streamingBody) {
        m_streamingBody->setPlainText("");
        connect(m_streamingBody, &QTextBrowser::anchorClicked,
                this, &AIPanel::handleChatLink, Qt::UniqueConnection);
    }

    // ─── Live streaming-stats label ──────────────────────────────────────
    // Sits between the card frame and the body, showing token count +
    // tokens/sec + elapsed wall-clock time, refreshed every 250 ms during
    // generation. Disappears when the stream ends (responseStats then bakes
    // the FINAL counts into the bubble header via renderTranscript).
    if (m_streamingCard) {
        m_streamingStats = new QLabel(m_streamingCard);
        m_streamingStats->setStyleSheet(QString(
            "color: %1; font-size: 10px; font-weight: 500; "
            "letter-spacing: 0.3px; padding: 2px 18px; opacity: 0.8;")
            .arg(pal.linkFg));
        m_streamingStats->setText(tr("⏱ generating…"));
        if (auto *cardLayout = qobject_cast<QVBoxLayout*>(m_streamingCard->layout())) {
            // Insert as the second item — right after the card header so
            // the stats sit between header and body.
            cardLayout->insertWidget(1, m_streamingStats);
        }
    }
    m_streamingTokenCount = 0;
    m_streamingStartMs = QDateTime::currentMSecsSinceEpoch();
    if (!m_streamingStatsTimer) {
        m_streamingStatsTimer = new QTimer(this);
        m_streamingStatsTimer->setInterval(250); // 4 Hz refresh — feels
                                                  // live but doesn't burn CPU
        connect(m_streamingStatsTimer, &QTimer::timeout, this, [this]() {
            if (!m_streamingStats) return;
            const qint64 elapsedMs = QDateTime::currentMSecsSinceEpoch()
                                     - m_streamingStartMs;
            const double secs = elapsedMs / 1000.0;
            QString text;
            if (m_streamingTokenCount > 0 && elapsedMs > 200) {
                const double tps = m_streamingTokenCount * 1000.0 / elapsedMs;
                text = tr("⏱ %1 tok · %2 tok/s · %3 s")
                           .arg(m_streamingTokenCount)
                           .arg(QString::number(tps, 'f', 1))
                           .arg(QString::number(secs, 'f', 1));
            } else if (m_streamingTokenCount > 0) {
                text = tr("⏱ %1 tok · %2 s")
                           .arg(m_streamingTokenCount)
                           .arg(QString::number(secs, 'f', 1));
            } else {
                text = tr("⏱ generating… %1 s").arg(QString::number(secs, 'f', 1));
            }
            m_streamingStats->setText(text);
        });
    }
    m_streamingStatsTimer->start();
    if (m_chatArea) {
        QTimer::singleShot(0, m_chatArea, [this]() {
            // hardening: re-check m_chatArea inside the deferred lambda — the
            // panel could be destroyed between the singleShot post and fire.
            if (!m_chatArea) return;
            QScrollBar *sb = m_chatArea->verticalScrollBar();
            if (sb) sb->setValue(sb->maximum());
        });
    }
}

void AIPanel::streamIntoAssistantBubble(const QString &token) {
    if (!m_chatLayout) return;  // hardening: drop tokens if chat surface is gone
    if (!m_inAssistantBubble) beginAssistantBubble();

    // Count this token for the live streaming-stats display. Ollama emits
    // one streamed chunk per token (ish) so this is roughly the eval-token
    // count by the time the stream ends. The final canonical count comes
    // from responseStats() and overwrites this estimate.
    ++m_streamingTokenCount;
    // The first text after a tool round is a new paragraph: the text the
    // model sent with its calls and its answer must not run together.
    QString piece = token;
    if (m_roundBreakPending && !token.isEmpty()) {
        m_roundBreakPending = false;
        if (!m_currentAssistantText.isEmpty() && !m_currentAssistantText.endsWith(QLatin1String("\n\n"))
                && !token.startsWith(QLatin1String("\n\n")))
            piece = (m_currentAssistantText.endsWith(QLatin1Char('\n')) ? QStringLiteral("\n")
                                                                         : QStringLiteral("\n\n"))
                    + token;
    }
    m_currentAssistantText += piece;
    if (m_streamingBody) {
        // Append plain text — fast, preserves whitespace, no HTML escape
        // headaches mid-stream. Markdown rendering happens on end.
        QTextCursor c = m_streamingBody->textCursor();
        c.movePosition(QTextCursor::End);
        c.insertText(piece);
        m_streamingBody->setTextCursor(c);
        // Nudge height + scroll so new tokens stay visible.
        m_streamingBody->document()->setTextWidth(m_streamingBody->viewport()->width());
        const int h = int(m_streamingBody->document()->size().height()) + 8;
        m_streamingBody->setFixedHeight(qMax(30, h));
    }
    if (m_chatArea) {
        m_chatArea->verticalScrollBar()->setValue(
            m_chatArea->verticalScrollBar()->maximum());
    }
}

void AIPanel::endAssistantBubble() {
    if (!m_inAssistantBubble) return;
    m_inAssistantBubble = false;

    // Stop the live streaming-stats timer + drop the label. The final
    // counts get persisted onto the ChatMessage below so the post-
    // completion bubble keeps showing "⏱ N tok · X tok/s · Y s" via
    // aiAddAssistantCard. responseStats may later overwrite with the
    // canonical Ollama / OpenAI-compat token counts.
    const int    finalTokens   = m_streamingTokenCount;
    const qint64 finalElapsedMs = m_streamingStartMs > 0
        ? (QDateTime::currentMSecsSinceEpoch() - m_streamingStartMs)
        : -1;
    if (m_streamingStatsTimer) m_streamingStatsTimer->stop();
    if (m_streamingStats) {
        m_streamingStats->deleteLater();
        m_streamingStats = nullptr;
    }
    m_streamingTokenCount = 0;
    m_streamingStartMs = 0;

    m_streamingCard = nullptr;
    m_streamingBody = nullptr;
    if (!m_currentAssistantText.isEmpty()) {
        ChatMessage message;
        message.role = ChatMessage::Assistant;
        message.text = m_currentAssistantText;
        message.model = m_ollama ? m_ollama->model() : QStringLiteral("AI");
        // Seed stats from the live streaming counters so the bubble keeps
        // showing the same "⏱ N tok · X tok/s · Y s" line after the stream
        // ends. responseStats will replace these with canonical counts.
        if (finalTokens > 0)       message.evalTokens = finalTokens;
        if (finalElapsedMs >= 0)   message.elapsedMs  = finalElapsedMs;
        // The reply belongs to the conversation its turn began in, also when
        // the turn ends because the user switched to another mode.
        (m_turnMessages ? *m_turnMessages : activeMessages()).push_back(message);
        // v0.1.67 — stream end is a key transition; persist immediately so a
        // crash on the next user prompt doesn't lose the assistant's reply.
        saveChatHistoryNow();
    }
    flushLateOutcomes();
    // Full re-render with markdown now that we have the complete text.
    renderTranscript();
}

// ═══════════════════════════════════════════════════════════════════════
// v0.1.115 — mid-stream truncation retry UI
// ═══════════════════════════════════════════════════════════════════════

// Map a wave-1 truncation reason token to a human sentence. The token is the
// part before the first ':'; network-drop carries an optional detail suffix.
static QString humanTruncationReason(const QString &reason) {
    const QString token  = reason.section(':', 0, 0).trimmed();
    const QString detail = reason.section(':', 1).trimmed();
    if (token == QLatin1String("network-drop")) {
        QString base = QCoreApplication::translate("AIPanel", "Connection lost mid-response");
        if (!detail.isEmpty())
            base += QStringLiteral(" (") + detail + QStringLiteral(")");
        return base;
    }
    if (token == QLatin1String("backend-abort"))
        return QCoreApplication::translate("AIPanel", "The model stopped unexpectedly");
    if (token == QLatin1String("context-limit"))
        return QCoreApplication::translate("AIPanel", "Hit the model's output/context limit");
    if (token == QLatin1String("content-filter"))
        return QCoreApplication::translate("AIPanel", "Blocked by the provider's content filter");
    // Unknown/future token — show it verbatim rather than an empty notice.
    return reason.isEmpty() ? QCoreApplication::translate("AIPanel", "Response cut off") : reason;
}

// Start of a turn: the notice belongs to the user message just appended.
void AIPanel::beginTurnContextNotice() {
    QVector<ChatMessage> &msgs = activeMessages();
    m_turnMessages = &msgs;
    m_turnUserIndex = -1;
    for (int i = msgs.size() - 1; i >= 0; --i) {
        if (msgs[i].role == ChatMessage::User) {
            m_turnUserIndex = i;
            break;
        }
    }
    m_turnNoticeFlags = 0;
    m_turnRaiseLimitHelps = false;
    m_turnNoticeLabel = nullptr;
}

QString AIPanel::contextNoticeText(int flags, bool raiseLimitHelps) {
    // Whole sentences only (translators reorder words within them).
    QStringList cuts;
    if (flags & CtxElided) cuts << tr("Older tool results in this turn were replaced by a short note.");
    if (flags & CtxCollapsed) cuts << tr("Earlier steps of this turn were reduced to one line each.");
    if (flags & CtxShrunk) cuts << tr("Large tool results were cut.");
    if (flags & CtxNotShown) cuts << tr("Some results of the last step did not fit and were left out.");
    if (flags & CtxArgsOmitted) cuts << tr("Long arguments of the last step's tool calls were left out.");
    if (flags & CtxDropped) cuts << tr("Earlier messages of this chat were left out.");
    QStringList sentences;
    if (!cuts.isEmpty()) sentences << tr("Context shortened to fit the model's context window.") << cuts;
    if (flags & CtxForcedFinal)
        sentences << tr("The turn grew too long to keep using tools, so the assistant was "
                        "asked to answer with what it has.");
    else if (!cuts.isEmpty())
        sentences << tr("The assistant may need to read something again.");
    if (flags & CtxPromptCut) {
        sentences << tr("Context truncated: a request filled the model's context window, so "
                        "Ollama dropped its start and the model did not see all of it.");
        sentences << (raiseLimitHelps
                          ? tr("Start a new chat, or raise the Context limit in AI Settings if "
                               "your machine has the memory.")
                          : tr("Start a new chat, or use a model with a larger context window."));
    }
    return sentences.join(QLatin1Char(' '));
}

// Something was cut for the context window: update this turn's one notice
// in place (or show it), and keep it on the turn's user message.
void AIPanel::noteContextEvent(int flags) {
    if (flags == 0) return;
    m_turnNoticeFlags |= flags;
    const QString text = contextNoticeText(m_turnNoticeFlags, m_turnRaiseLimitHelps);
    if (m_turnMessages && m_turnUserIndex >= 0 && m_turnUserIndex < m_turnMessages->size()
        && (*m_turnMessages)[m_turnUserIndex].role == ChatMessage::User)
        (*m_turnMessages)[m_turnUserIndex].contextNote = text;
    if (m_turnNoticeLabel)
        m_turnNoticeLabel->setText(text);
    else
        m_turnNoticeLabel = renderContextNotice(text);
}

QLabel *AIPanel::renderContextNotice(const QString &text) {
    if (!m_chatLayout) return nullptr;
    const AiPalette pal = aiPalette();
    auto *card = new QFrame(m_chatContent);
    card->setObjectName(QStringLiteral("contextNotice"));
    card->setStyleSheet(QString(
        "#contextNotice { background:%1; border:1px solid %2; "
        "border-left:3px solid %3; border-radius:8px; }")
        .arg(pal.assistBg, pal.assistBorder, pal.accent));
    auto *lay = new QHBoxLayout(card);
    lay->setContentsMargins(10, 6, 10, 6);
    auto *lbl = new QLabel(text, card);
    lbl->setWordWrap(true);
    lbl->setStyleSheet(QString("color:%1; background:transparent; font-size:11px;")
                           .arg(pal.muted));
    lay->addWidget(lbl, 1);
    m_chatLayout->insertWidget(aiChatInsertIndex(m_chatLayout), card);
    return lbl;
}

void AIPanel::renderTruncationNotice(const QString &reason) {
    if (!m_chatLayout) return;
    const AiPalette pal = aiPalette();

    auto *card = new QFrame(m_chatContent);
    card->setObjectName(QStringLiteral("truncationNotice"));
    card->setStyleSheet(QString(
        "#truncationNotice { background:%1; border:1px solid %2; "
        "border-left:3px solid %3; border-radius:8px; }")
        .arg(pal.assistBg, pal.assistBorder, pal.errFg));
    auto *lay = new QHBoxLayout(card);
    lay->setContentsMargins(10, 6, 10, 6);
    lay->setSpacing(8);

    auto *lbl = new QLabel(
        tr("Response cut off — %1").arg(humanTruncationReason(reason)), card);
    lbl->setWordWrap(true);
    lbl->setStyleSheet(QString("color:%1; background:transparent; font-size:11px;")
                           .arg(pal.muted));
    lay->addWidget(lbl, 1);

    auto *retryBtn = new QPushButton(tr("Retry"), card);
    retryBtn->setIcon(style()->standardIcon(QStyle::SP_BrowserReload));
    retryBtn->setCursor(Qt::PointingHandCursor);
    retryBtn->setEnabled(m_retryValid);
    retryBtn->setStyleSheet(QString(
        "QPushButton{background:%1;color:%2;border:1px solid %3;border-radius:6px;"
        "padding:4px 10px;font-weight:600;} QPushButton:hover{background:%4;}")
        .arg(pal.btnBg, pal.inputText, pal.btnBorder, pal.btnHover));
    connect(retryBtn, &QPushButton::clicked, this, [this]() { retryLastTurn(); });
    lay->addWidget(retryBtn);

    auto *row = new QWidget(m_chatContent);
    row->setStyleSheet(QStringLiteral("background:transparent;"));
    auto *rowLay = new QVBoxLayout(row);
    rowLay->setContentsMargins(0, 0, 0, 12);
    rowLay->setSpacing(0);
    rowLay->addWidget(card);
    m_chatLayout->insertWidget(aiChatInsertIndex(m_chatLayout), row);
}

void AIPanel::renderRefusedNotice() {
    if (!m_chatLayout) return;
    const AiPalette pal = aiPalette();
    auto *card = new QFrame(m_chatContent);
    card->setObjectName(QStringLiteral("refusedNotice"));
    card->setStyleSheet(QString(
        "#refusedNotice { background:%1; border:1px solid %2; "
        "border-left:3px solid %3; border-radius:8px; }")
        .arg(pal.assistBg, pal.assistBorder, pal.errFg));
    auto *lay = new QHBoxLayout(card);
    lay->setContentsMargins(10, 6, 10, 6);
    lay->setSpacing(8);
    //: Under a request that was not sent because it does not fit the model's
    //: window; the question the user typed is back in the input box.
    auto *lbl = new QLabel(m_refusedQuestionBack ? tr("Your question is back in the input.")
                                                 : QString(), card);
    lbl->setWordWrap(true);
    lbl->setStyleSheet(QString("color:%1; background:transparent; font-size:11px;")
                           .arg(pal.muted));
    lay->addWidget(lbl, 1);
    auto *retryBtn = new QPushButton(tr("Retry"), card);
    retryBtn->setObjectName(QStringLiteral("refusedRetry"));
    retryBtn->setIcon(style()->standardIcon(QStyle::SP_BrowserReload));
    retryBtn->setCursor(Qt::PointingHandCursor);
    retryBtn->setEnabled(m_retryValid);
    retryBtn->setStyleSheet(QString(
        "QPushButton{background:%1;color:%2;border:1px solid %3;border-radius:6px;"
        "padding:4px 10px;font-weight:600;} QPushButton:hover{background:%4;}")
        .arg(pal.btnBg, pal.inputText, pal.btnBorder, pal.btnHover));
    connect(retryBtn, &QPushButton::clicked, this, [this]() { retryLastTurn(); });
    lay->addWidget(retryBtn);
    m_chatLayout->insertWidget(aiChatInsertIndex(m_chatLayout), card);
}

void AIPanel::retryLastTurn() {
    if (!m_retryValid || !m_ollama) return;
    // A question waits to be sent: its release would end the retried reply.
    if (!m_heldSendKey.isEmpty()) {
        setHoldOutcome(tr("A question is waiting to be sent; Retry works once it is sent, or "
                          "after Stop."), false);
        return;
    }
    if (m_inAssistantBubble) return;          // a stream is already running
    if (m_pendingWriteApprovals > 0) return;  // paused on the user
    if (mutationsOfThisTurn() > 0) return;    // waits on an approved change
    // The request was built for one model on one server: it is retried
    // there, or not at all.
    if (m_ollama->capsKey(m_retryModel) != m_retryKey) {
        setStatus(tr("Retry sends the same request to %1 on the server it went to; the backend "
                     "or server has changed since. Send the question again instead.")
                      .arg(m_retryModel), true);
        return;
    }

    // Drop the truncated partial so the retry replaces it rather than
    // appending a second assistant bubble; likewise a refusal before sending.
    QVector<ChatMessage> &msgs = activeMessages();
    const bool wasRefused = m_refusedActive;
    m_refusedActive = false;
    if (!msgs.isEmpty() && msgs.last().role == ChatMessage::Assistant)
        msgs.removeLast();
    else if (wasRefused && !msgs.isEmpty() && msgs.last().role == ChatMessage::Error)
        msgs.removeLast();
    m_truncatedActive = false;
    m_truncatedReason.clear();
    // The retried turn gets a fresh notice.
    for (int i = msgs.size() - 1; i >= 0; --i) {
        if (msgs[i].role != ChatMessage::User) continue;
        msgs[i].contextNote.clear();
        m_turnMessages = &msgs;
        m_turnUserIndex = i;
        break;
    }
    m_turnNoticeFlags = 0;
    m_turnRaiseLimitHelps = false;
    m_turnNoticeLabel = nullptr;

    // Re-establish the per-turn tool loop state (mirrors sendPrompt) so the
    // replayed generate() drives the agent loop exactly as the first attempt.
    abandonTurnWork();
    m_pendingToolResults = QJsonArray();
    m_toolCallsThisTurn = 0;
    m_toolCallsTotal = 0;
    m_toolRoundsThisTurn = 0;
    m_finalAnswerRound = false;
    m_repeatGuard.reset();
    m_pendingSystemNudge.clear();
    m_lastToolErrorText.clear();
    m_turnToolActions.clear();
    m_turnWriteApprovalFile = false;
    m_pendingWriteApprovals = 0;
    m_streamFinishedAwaitingApproval = false;
    m_openApprovals.clear();
    m_toolsActiveThisTurn = !m_retryTools.isEmpty();
    if (m_toolsActiveThisTurn) {
        m_lastSystemPromptForTools = m_retrySystemPrompt;
        m_lastToolsArray = m_retryTools;
    }

    // Repaint without the partial/notice, THEN open a fresh streaming bubble.
    renderTranscript();
    clearHoldOutcome();
    // The same request goes to the model it went to, also when another was
    // selected since (a send that waited and was stopped leaves it selected).
    if (!m_retryModel.isEmpty()) m_ollama->setModel(m_retryModel);
    beginAssistantBubble();
    if (m_stopBtn) m_stopBtn->setEnabled(true);
    {
        const bool isCoding = (m_codingMode && m_codingMode->isChecked());
        const bool isData   = (m_dataMode && m_dataMode->isChecked());
        m_ollama->setMode(isCoding ? "coding" : isData ? "data" : "chat");
    }
    m_ollama->generate(m_retryPrompt, m_retrySystemPrompt, m_retryThinking,
                       m_retryImages, m_retryTools, m_retryPriorJson);
    m_turnClientKey = m_ollama->capsKey(m_ollama->model());
    if (m_ollama->refusedUnsent()) {
        // Still too large: the refusal stands, with its Retry; what was
        // given back stays where it is.
        if (!wasRefused) {
            m_refusedWholeTurn = m_refusedQuestionBack = false;
            m_refusedInput.clear();
            m_refusedFile.clear();
        }
        m_refusedActive = true;
        renderRefusedNotice();
        return;
    }
    if (wasRefused) {
        // Sent now: what was given back for it leaves the input again, when
        // it is still there as it was put back.
        if (!m_refusedInput.isEmpty() && m_customInput
            && m_customInput->toPlainText().startsWith(m_refusedInput)) {
            QTextCursor at(m_customInput->document());
            at.movePosition(QTextCursor::Start);
            at.setPosition(m_refusedInput.size(), QTextCursor::KeepAnchor);
            at.removeSelectedText();
        }
        if (!m_refusedFile.isEmpty() && m_pendingFilePath == m_refusedFile)
            restorePendingAttachment(QString(), QString());
        m_refusedWholeTurn = m_refusedQuestionBack = false;
        m_refusedInput.clear();
        m_refusedFile.clear();
    }
}

// ═══════════════════════════════════════════════════════════════════════
// v0.1.115 — plain Chat intent empty-state placeholder
// ═══════════════════════════════════════════════════════════════════════

void AIPanel::renderChatEmptyState() {
    if (!m_chatLayout) return;
    const AiPalette pal = aiPalette();

    auto *card = new QFrame;
    card->setFrameShape(QFrame::StyledPanel);
    card->setStyleSheet(QString(
        "QFrame { background: %1; border: 1px solid %2; border-radius: 10px; }"
        "QLabel { background: transparent; color: %3; }")
        .arg(pal.assistBg, pal.assistBorder, pal.chatFg));
    auto *cardLay = new QVBoxLayout(card);
    cardLay->setContentsMargins(16, 14, 16, 14);
    cardLay->setSpacing(10);

    auto *title = new QLabel(tr("Ask Notepatra"));
    {
        QFont f = title->font();
        f.setPointSize(f.pointSize() + 2);
        f.setBold(true);
        title->setFont(f);
        title->setStyleSheet(QString("color: %1;").arg(pal.accentText));
    }
    cardLay->addWidget(title);

    // Mode-truthful capability line (reflects B1's real host-side tool gating).
    // Chat intent runs NO tools and never touches disk; the segment strip only
    // exists in Coding mode, so here the line is always the Chat one — but the
    // wording stays honest about how to get file access.
    auto *cap = new QLabel(tr("General assistant — it can't read your files or "
                              "write to disk. Switch to Coding mode to work on "
                              "the workspace."), card);
    cap->setWordWrap(true);
    cap->setStyleSheet(QString("color: %1; font-size: 11px;").arg(pal.muted));
    cardLay->addWidget(cap);

    auto *examplesHdr = new QLabel(tr("Try:"), card);
    examplesHdr->setStyleSheet(QString("color: %1; font-size: 11px; font-weight: 600;")
                                   .arg(pal.muted));
    cardLay->addWidget(examplesHdr);

    const QStringList examples = {
        tr("Explain this error message and how to fix it"),
        tr("Write a regular expression that matches an email address"),
        tr("Summarize the text I'm about to paste"),
    };
    for (const QString &ex : examples) {
        auto *chip = new QPushButton(ex, card);
        chip->setCursor(Qt::PointingHandCursor);
        chip->setToolTip(tr("Click to put this prompt in the input"));
        chip->setStyleSheet(QString(
            "QPushButton { text-align: left; background: %1; color: %2; "
            "border: 1px solid %3; border-radius: 6px; padding: 6px 10px; "
            "font-size: 11px; } QPushButton:hover { background: %4; }")
            .arg(pal.btnBg, pal.inputText, pal.btnBorder, pal.btnHover));
        connect(chip, &QPushButton::clicked, this, [this, ex]() {
            if (!m_customInput) return;
            m_customInput->setPlainText(ex);
            QTextCursor c = m_customInput->textCursor();
            c.movePosition(QTextCursor::End);
            m_customInput->setTextCursor(c);
            m_customInput->setFocus(Qt::OtherFocusReason);
        });
        cardLay->addWidget(chip);
    }

    // Insert at the top of the chat layout (above the trailing stretch), the
    // same slot the welcome cards use.
    m_chatLayout->insertWidget(0, card);
}

// ═══════════════════════════════════════════════════════════════════════
// v0.1.35 — Agent-loop tool-call handling
//
// When Coding Mode is on AND the active model is in the tool-allowlist,
// sendPrompt attaches `tools: [read_file, list_dir]` to the request.
// The model can call them; OllamaClient parses the tool_calls frames
// out of the response stream and emits toolCallReceived. We execute
// the call against m_workspaceRoot via AiTools::execute, queue the
// result, and render a 🔧 card inline. When the stream finishes (with
// finish_reason=tool_calls), we call continueWithToolResults to feed
// the results back and continue the conversation.
// ═══════════════════════════════════════════════════════════════════════

namespace {
// v0.1.111 — the only tools that mutate disk. The Agent-mode confirmation
// gate fires on exactly these; every read-only tool (read_file, list_dir,
// search, git_*, generate_chart) executes immediately and is never gated
// (gating reads = the "nags on every read" anti-pattern that kills agent flow).
bool isMutatingTool(const QString &name) {
    return name == QLatin1String("write_file")
        || name == QLatin1String("apply_diff");
}

// Render a transient inline tool-call card. Goes into m_chatLayout
// just before the streaming card so the user sees "🔧 read_file …"
// while the model decides what to do next. Style is muted compared to
// real chat bubbles — the tool call is process metadata, not content.
QFrame *aiAddToolCallCard(QVBoxLayout *target,
                          const QString &toolName,
                          const QString &argsSummary,
                          const QString &resultSummary,
                          bool isError,
                          const AiPalette &pal) {
    auto *card = new QFrame;
    card->setObjectName("toolCallCard");
    const QString accent = isError ? pal.errBorder : pal.accent;
    card->setStyleSheet(QString(
        "#toolCallCard { "
        "  background: %1; "
        "  border: 1px solid %2; "
        "  border-left: 3px solid %3; "
        "  border-radius: 6px; "
        "} "
        "QLabel { background: transparent; color: %4; font-size: 11px; }")
        .arg(pal.assistBg, pal.assistBorder, accent, pal.muted));
    auto *outer = new QHBoxLayout(card);
    outer->setContentsMargins(10, 6, 10, 6);
    outer->setSpacing(8);
    auto *icon = new QLabel(isError ? "x" : "*");
    icon->setStyleSheet(QString("color: %1; font-weight: 600;")
                            .arg(isError ? pal.errBorder : pal.accentText));
    outer->addWidget(icon);
    auto *body = new QLabel(QString("<b>%1</b> %2 %3 <span style='color:%4;'>%5</span>")
        .arg(toolName.toHtmlEscaped(),
             argsSummary.toHtmlEscaped(),
             resultSummary.isEmpty() ? "" : "→",
             pal.muted,
             resultSummary.toHtmlEscaped()));
    body->setTextFormat(Qt::RichText);
    body->setWordWrap(true);
    body->setTextInteractionFlags(Qt::TextSelectableByMouse);
    outer->addWidget(body, 1);

    auto *row = new QWidget;
    row->setStyleSheet("background: transparent;");
    auto *rowLay = new QVBoxLayout(row);
    rowLay->setContentsMargins(0, 0, 0, 6);
    rowLay->setSpacing(0);
    rowLay->addWidget(card);
    target->insertWidget(aiChatInsertIndex(target), row);
    return card;
}
} // anon

void AIPanel::handleToolCall(const QString &id, const QString &name,
                             const QJsonObject &args) {
    if (!m_chatLayout) return;  // hardening: drop tool calls if chat surface is gone
    const quint64 serial = m_turnSerial;  // a wait below may see the turn end
    // The final, tool-less request of a turn offers no tools. A call that
    // arrives anyway is not run and gets no result: the turn ends with this
    // reply.
    if (m_finalAnswerRound) {
        const AiPalette pal = aiPalette();
        aiAddToolCallCard(m_chatLayout, name, tr("(tool budget used up)"),
                          tr("not run"), true, pal);
        m_turnToolActions.append(name + QStringLiteral(" — not run (tool budget used up)"));
        return;
    }
    // Hard cap: AgentTurnBudget::kMaxToolCalls tool calls per user turn. Past
    // it each call gets an error result; the next round trip is the final
    // tool-less one (flushPendingToolResults).
    const int kHardCap = AgentTurnBudget::kMaxToolCalls;
    auto queueRefusal = [this, &id, &name, &args](const QString &kind, const QString &msg) {
        QJsonObject body;
        body[QStringLiteral("ok")] = false;
        body[QStringLiteral("error_kind")] = kind;
        body[QStringLiteral("message")] = msg;
        QJsonObject payload;
        payload["id"] = id;
        payload["name"] = name;
        payload["args"] = args;
        payload["content"] =
            QString::fromUtf8(QJsonDocument(body).toJson(QJsonDocument::Compact));
        m_pendingToolResults.append(payload);
    };
    if (m_toolCallsTotal >= kHardCap) {
        queueRefusal(QStringLiteral("io_error"),
                     QStringLiteral("Tool-call budget exhausted (%1 calls this turn). "
                                    "Stop and summarise what you've found.").arg(kHardCap));
        const AiPalette pal = aiPalette();
        aiAddToolCallCard(m_chatLayout, name, tr("(budget exhausted)"), tr("skipped"), true, pal);
        m_turnToolActions.append(name + QStringLiteral(" — skipped (budget exhausted)"));
        return;
    }
    ++m_toolCallsThisTurn;
    ++m_toolCallsTotal;

    // ── v0.1.112 — perseveration breaker ─────────────────────────────────
    // The same (tool, args) signature has already failed twice in a row;
    // executing it a third time cannot succeed either. Refuse it with a
    // structured error so the model gets an unambiguous "change strategy"
    // signal instead of burning the whole round budget on identical calls.
    const QString repeatSig = AgentRepeatGuard::signature(name, args);
    if (m_repeatGuard.shouldRefuse(repeatSig)) {
        m_repeatGuard.recordFailure(repeatSig);
        queueRefusal(QStringLiteral("repeated_call"),
                     AgentRepeatGuard::repeatedFailureMessage(toolSurface(),
                                                              AgentCommand::isCommandTool(name)));
        m_lastToolErrorText = name + QStringLiteral(
            " — repeated_call: identical call already failed twice; not executed again");
        m_turnToolActions.append(name + QStringLiteral(" — refused (repeated_call)"));
        const AiPalette pal = aiPalette();
        aiAddToolCallCard(m_chatLayout, name, tr("(repeated call)"), "✗ repeated_call", true, pal);
        return;
    }
    // The same call already returned the same output kMaxIdenticalResults
    // times and nothing changed since: the model has that output already.
    if (m_repeatGuard.shouldRefuseRepeatedResult(repeatSig)) {
        queueRefusal(QStringLiteral("repeated_call"),
                     AgentRepeatGuard::repeatedResultMessage(
                         m_repeatGuard.identicalResultCount(repeatSig)));
        m_turnToolActions.append(name + QStringLiteral(" — refused (same result already returned)"));
        const AiPalette pal = aiPalette();
        aiAddToolCallCard(m_chatLayout, name, tr("(repeated call)"),
                          tr("✗ already returned this output"), true, pal);
        return;
    }

    // v0.1.40: detect the malformed-args marker that ollama.cpp stuffs
    // into args when the model emits invalid JSON in tool-call arguments.
    // Surface it as a structured tool result so the model gets a clear
    // signal to retry with valid JSON, instead of silently executing
    // with empty args (which used to surface as confusing downstream
    // errors like "hunks array is empty").
    if (args.contains("_notepatra_parse_error")) {
        const QString perr = args.value("_notepatra_parse_error").toString();
        const QString rawArgs = args.value("_notepatra_raw_args").toString();
        QString rawPreview = rawArgs;
        if (rawPreview.size() > 240) rawPreview = rawPreview.left(240) + "…";
        // Escape for JSON content embedding.
        QString escapedPreview = rawPreview;
        escapedPreview.replace('\\', "\\\\").replace('"', "\\\"")
                      .replace('\n', "\\n").replace('\t', "\\t");
        QString escapedErr = perr;
        escapedErr.replace('\\', "\\\\").replace('"', "\\\"");
        AiTools::ToolResult r;
        r.id = id;
        r.name = name;
        r.isError = true;
        r.errorKind = "malformed_args";
        r.content = QString(
            "{\"ok\":false,\"error_kind\":\"malformed_args\",\"message\":"
            "\"Tool-call arguments JSON failed to parse: %1. "
            "Re-emit the call with valid JSON. Make sure quotes inside "
            "string values are escaped (\\\\\\\") and that nested objects "
            "are well-formed. Raw args preview: %2\"}")
            .arg(escapedErr, escapedPreview);
        QJsonObject payload;
        payload["id"] = r.id;
        payload["name"] = r.name;
        payload["args"] = args;
        payload["content"] = r.content;
        m_pendingToolResults.append(payload);
        const AiPalette palErr = aiPalette();
        aiAddToolCallCard(m_chatLayout, name, tr("(malformed args)"), "✗ malformed_args", true, palErr);
        // v0.1.112 — identical malformed calls are perseveration too: the
        // parse-error marker rides in args, so byte-identical raw args give
        // a byte-identical signature for the repeat guard.
        noteToolOutcome(repeatSig, true,
                        name + QStringLiteral(" — malformed_args: ") + perr);
        m_turnToolActions.append(name + QStringLiteral(" — ✗ malformed_args"));
        return;
    }

    // A project command: approved on its own card, run asynchronously; its
    // result is queued when it ends (handleCommandToolCall).
    if (AgentCommand::isCommandTool(name)) {
        handleCommandToolCall(id, args, repeatSig);
        return;
    }

    // Build a short user-facing summary of the args. Keeps the card
    // readable without dumping full JSON. search uses 'pattern' as its
    // primary arg (path is optional + workspace-root by default), so
    // surface that instead of '(...)'.
    QString argsSummary;
    if (name == "search") {
        const QString pattern = args.value("pattern").toString();
        argsSummary = "(\"" + pattern + "\")";
    } else if (args.contains("path")) {
        argsSummary = "(" + args.value("path").toString() + ")";
    } else {
        argsSummary = "(...)";
    }

    // Execute. AiTools::execute never throws — failures come back as
    // structured ToolResult with isError=true.
    AiTools::ToolCall call;
    call.id = id;
    call.name = name;
    call.args = args;

    // ── v0.1.114 (B1, item 1) — read-only-segment write refusal ─────────
    // Mutating tools are stripped from the registry for the coding-Chat segment
    // and Data mode (send() above), so a well-behaved model never sees them. But
    // enforcement can't rely on the model: if one emits a write_file / apply_diff
    // anyway, REFUSE to execute it on any surface that isn't Compose or Agent.
    // This is the host contract that makes "Chat has no write tools" actually true.
    {
        const bool codingNow = m_codingMode && m_codingMode->isChecked();
        const bool writeSeg = codingNow
            && ((m_composeSegBtn && m_composeSegBtn->isChecked())
             || (m_agentSegBtn   && m_agentSegBtn->isChecked()));
        if (isMutatingTool(name) && !writeSeg) {
            const QString content = QStringLiteral(
                "{\"ok\":false,\"error_kind\":\"denied\",\"message\":\"Write tools "
                "are disabled in this mode. Switch to the Compose or Agent segment "
                "of Coding mode to edit files. This call was not executed.\"}");
            QJsonObject payload;
            payload["id"] = id; payload["name"] = name; payload["args"] = args;
            payload["content"] = content;
            m_pendingToolResults.append(payload);
            const AiPalette palDenied = aiPalette();
            aiAddToolCallCard(m_chatLayout, name, argsSummary,
                              tr("✗ denied (read-only mode)"), true, palDenied);
            noteToolOutcome(repeatSig, true,
                            name + argsSummary + QStringLiteral(" — denied: write tools off in this mode"));
            m_turnToolActions.append(name + argsSummary + QStringLiteral(" — ✗ denied (read-only mode)"));
            return;
        }
    }

    // ── v0.1.111 — Agent-mode write confirmation gate ───────────────────
    // In the Agent segment, a mutating tool must be user-approved before it
    // touches disk. We hold the write, render an inline Approve/Reject card,
    // and resume the turn when the user decides. Guards:
    //   • Agent segment only (Compose forces dry_run below → routed to the Edit
    //     Plan; the coding-Chat segment + Data mode never receive write tools at
    //     all — item 1 strips them host-side before they reach the model).
    //   • mutating tool only (reads are never gated).
    //   • not already "approve all writes this turn" (file writes only).
    //   • not a dry_run call (belt — those never hit disk anyway).
    // Use the canonical agent-mode test (coding + Agent segment), matching
    // refreshModeHeader — the segment buttons are only meaningful in Coding mode.
    const bool agentSegment = (m_codingMode && m_codingMode->isChecked())
                              && m_agentSegBtn && m_agentSegBtn->isChecked();
    if (agentSegment && isMutatingTool(name)
            && !m_turnWriteApprovalFile
            && !args.value(QStringLiteral("dry_run")).toBool(false)) {
        enqueueWriteApproval(id, name, args, argsSummary);
        return;  // result is withheld until a card button resolves it
    }

    // ── v0.1.114 (B1, item 2) — HOST-enforced Compose dry-run ───────────
    // In the Compose segment the model is ASKED (via the composerModeLayer
    // system prompt) to pass dry_run:true on write_file / apply_diff, but a
    // prompt is a request, not a guarantee. Force dry_run server-side so a
    // Compose-segment write can NEVER bypass the Edit-Plan review queue,
    // regardless of what the model actually sent. The forced flag is surfaced
    // in the tool result (host_enforced_dry_run) so the model knows the write
    // was queued, not applied.
    const bool composeSegment = (m_codingMode && m_codingMode->isChecked())
                              && m_composeSegBtn && m_composeSegBtn->isChecked();
    bool hostForcedDryRun = false;
    if (composeSegment && isMutatingTool(name)
            && !args.value(QStringLiteral("dry_run")).toBool(false)) {
        QJsonObject forced = args;
        forced[QStringLiteral("dry_run")] = true;
        call.args = forced;
        hostForcedDryRun = true;
    }

    // ── v0.1.114 (B1, items 3 + 5) — DB tools: human SQL gate + async exec ──
    // query_sql / csv_query are not "mutating tools" in the write-file sense,
    // but a mutating SQL statement (INSERT/UPDATE/DELETE/DDL) is exactly as
    // dangerous. The old escape hatch was a MODEL-SUPPLIED "confirm":true, which
    // let the model self-approve a mutation — removed. Instead:
    //   • strip any model-forged host-approval flag (defense in depth), then
    //   • if the SQL mutates, route it through the SAME human approval gate as
    //     write tools (preview shows the SQL); it executes only on Approve.
    //   • a read-only query flows WITHOUT approval friction.
    // Either way the actual execution goes through runDbToolGuarded(), which
    // runs the query on a worker with a 30 s timeout + cancel so a slow/hung
    // server can never freeze the GUI thread (item 5).
    AiTools::ToolResult result;
    if (name == QLatin1String("query_sql") || name == QLatin1String("csv_query")) {
        QJsonObject sanitized = args;
        // The ONLY authority for a mutation is this host after a human Approve;
        // never trust a model-supplied approval token.
        sanitized.remove(QStringLiteral("_notepatra_host_approved"));
        call.args = sanitized;
        const QString sql = sanitized.value(QStringLiteral("sql")).toString();
        // Same verdict the executors use (driver-aware: T-SQL batches on QODBC).
        const bool mutation = AiTools::sqlToolVerdict(name, sanitized).mutation;
        // A mutation the approved-write gate would refuse anyway (COPY, ATTACH,
        // LOAD, SET, several statements, file reads, ...) gets no card: there is
        // nothing the user could approve. Same gate as MCP execute_sql.
        const QString refusal =
            mutation ? AiTools::approvedSqlWriteRefusal(name, sanitized) : QString();
        if (mutation && !refusal.isEmpty()) {
            result.id = id;
            result.name = name;
            result.isError = true;
            result.errorKind = QStringLiteral("refused");
            QJsonObject body;
            body[QStringLiteral("ok")] = false;
            body[QStringLiteral("error_kind")] = QStringLiteral("refused");
            body[QStringLiteral("message")] = QStringLiteral(
                "Refused by the SQL write gate (%1). This statement cannot run "
                "from the assistant, even with the user's approval. It was not "
                "executed.").arg(refusal);
            result.content = QString::fromUtf8(QJsonDocument(body).toJson(QJsonDocument::Compact));
        } else if (mutation) {
            // Every mutating statement gets its own card showing the exact SQL;
            // there is no turn-wide grant for SQL.
            QString sqlContext;
            if (name == QLatin1String("query_sql"))
                sqlContext = QStringLiteral("connection '%1'")
                                 .arg(sanitized.value(QStringLiteral("connection_name")).toString());
            else
                sqlContext = QStringLiteral("CSV file '%1'")
                                 .arg(sanitized.value(QStringLiteral("file_path")).toString());
            enqueueSqlApproval(id, name, sanitized, argsSummary, sql, sqlContext);
            return;  // withheld until the user approves the mutation
        } else {
            // Read-only — run guarded through the read gate, never as approved.
            const QPointer<AIPanel> self(this);
            result = runDbToolGuarded(call, /*approvedMutation=*/false);
            if (!self) return;  // the panel was deleted during the wait
            // While it waited the turn may have been stopped, failed or
            // replaced by a new question: then its result belongs nowhere.
            if (!m_chatLayout || serial != m_turnSerial) return;
        }
    } else if (name == QLatin1String("read_file")) {
        // Cut read_file at a line boundary to what the model's context window
        // can take, so the result keeps its next_offset / hint instead of
        // being cut again later. Host-only arg: the model's value is replaced.
        AiTools::ToolCall capped = call;
        capped.args.remove(QStringLiteral("_notepatra_max_tokens"));
        const int cap = m_ollama ? m_ollama->readFileTokenCap() : 0;
        if (cap > 0) capped.args[QStringLiteral("_notepatra_max_tokens")] = cap;
        result = AiTools::execute(capped, m_workspaceRoot);
    } else {
        result = AiTools::execute(call, m_workspaceRoot);
    }

    // Surface the host-forced Compose dry-run to the model so it treats the
    // write as queued-for-review, not applied.
    if (hostForcedDryRun && !result.isError) {
        QJsonParseError hpe{};
        QJsonDocument hjd = QJsonDocument::fromJson(result.content.toUtf8(), &hpe);
        if (hpe.error == QJsonParseError::NoError && hjd.isObject()) {
            QJsonObject ho = hjd.object();
            ho[QStringLiteral("host_enforced_dry_run")] = true;
            ho[QStringLiteral("host_note")] = QStringLiteral(
                "Compose mode: the host forced dry_run=true. Nothing was written "
                "to disk — the change was queued in the Edit Plan for the user to "
                "review and Apply.");
            result.content = QString::fromUtf8(
                QJsonDocument(ho).toJson(QJsonDocument::Compact));
        }
    }

    // hardening: shared JSON-parse helper. AiTools::execute always returns
    // valid compact JSON, but if a future change returns garbage (or the
    // content gets truncated/corrupted across some IPC layer) we don't
    // want to crash on .toObject() of a non-object QJsonValue.
    auto parseResultBody = [](const QString &content) -> QJsonObject {
        QJsonParseError perr{};
        const QJsonDocument jd = QJsonDocument::fromJson(content.toUtf8(), &perr);
        if (perr.error != QJsonParseError::NoError || !jd.isObject()) return QJsonObject();
        const QJsonValue rv = jd.object().value("result");
        return rv.isObject() ? rv.toObject() : QJsonObject();
    };

    // Build a one-line result summary for the card UI.
    QString resultSummary;
    if (result.isError) {
        resultSummary = "✗ " + result.errorKind;
    } else if (name == "read_file") {
        // Pull lines/truncated from the JSON content for a tight summary.
        const QJsonObject body = parseResultBody(result.content);  // hardening: shared safe-parse
        const int n = body.value("lines_emitted").toInt();
        const bool tr = body.value("truncated").toBool();
        resultSummary = QString("%1 lines%2").arg(n).arg(tr ? " (truncated)" : "");
    } else if (name == "list_dir") {
        const QJsonObject body = parseResultBody(result.content);  // hardening: shared safe-parse
        const int n = body.value("entries").toArray().size();
        resultSummary = QString("%1 entries").arg(n);
    } else if (name == "write_file") {
        const QJsonObject body = parseResultBody(result.content);  // hardening: shared safe-parse
        // Slice D — dry_run interception. Composer-mode write_file calls
        // come back with {dry_run:true, proposed:{path, before, after,
        // mode}} instead of touching disk. Route them to the Edit Plan
        // list so the user can review + click Apply per file.
        if (body.value("dry_run").toBool() && m_editPlan) {
            const QJsonObject proposed = body.value("proposed").toObject();
            // v0.1.104 fix: queue the ABSOLUTE target path, not the
            // workspace-relative `proposed.path`. applyComposerEdits writes
            // this string directly, and a relative path resolves against the
            // process CWD ($HOME on a normal launch) — misplacing edits and
            // clobbering $HOME files. The executor sets `abs_path` at the
            // result top level for exactly this purpose.
            const QString absPath = body.value("abs_path").toString();
            const QString before  = proposed.value("before").toString();
            const QString after   = proposed.value("after").toString();
            if (!absPath.isEmpty()) {
                m_editPlan->addEdit(absPath, before, after);
                // v0.1.61: Edit Plan is now inline in the chat scroll;
                // show it so the user sees the queued edit at the
                // bottom of the transcript.
                m_editPlan->setVisible(true);
            }
            resultSummary = QString("queued for review (%1 chars)").arg(after.size());
            if (hostForcedDryRun) resultSummary += QStringLiteral(" [Compose]");
        } else {
            const int bytes = body.value("bytes_written").toInt();
            const QString mode = body.value("mode").toString();
            const bool created = body.value("created").toBool();
            resultSummary = QString("%1 %2 (%3 bytes)")
                                .arg(created ? "created" : "wrote", mode).arg(bytes);
            // Auto-open / reload the file in the editor.
            const QString absPath = body.value("abs_path").toString();
            if (!absPath.isEmpty()) emit fileWrittenByAgent(absPath, created);
        }
    } else if (name == "search") {
        const QJsonObject body = parseResultBody(result.content);  // hardening: shared safe-parse
        const int total = body.value("total_matches").toInt();
        const int files = body.value("files_scanned").toInt();
        const bool tr = body.value("truncated").toBool();
        resultSummary = QString("%1 matches in %2 files%3")
                            .arg(total).arg(files).arg(tr ? " (truncated)" : "");
    } else if (name == "apply_diff") {
        const QJsonObject body = parseResultBody(result.content);  // hardening: shared safe-parse
        // Slice D — same dry_run interception as write_file. The
        // ai_tools layer composes proposed.before/after by reading the
        // file then materialising the post-hunk text in memory, so the
        // EditPlan side doesn't need to know about hunks.
        if (body.value("dry_run").toBool() && m_editPlan) {
            const QJsonObject proposed = body.value("proposed").toObject();
            // v0.1.104 fix: queue the ABSOLUTE target path (see write_file
            // branch above). `proposed.path` is workspace-relative and would
            // resolve against the process CWD at Apply time.
            const QString absPath = body.value("abs_path").toString();
            const QString before  = proposed.value("before").toString();
            const QString after   = proposed.value("after").toString();
            if (!absPath.isEmpty()) {
                m_editPlan->addEdit(absPath, before, after);
                // v0.1.61: same inline-EditPlan reveal as write_file.
                m_editPlan->setVisible(true);
            }
            resultSummary = QString("queued for review (%1 hunk%2)")
                                .arg(args.value("hunks").toArray().size())
                                .arg(args.value("hunks").toArray().size() == 1 ? "" : "s");
            if (hostForcedDryRun) resultSummary += QStringLiteral(" [Compose]");
        } else {
            const int hunks = body.value("hunks_applied").toInt();
            resultSummary = QString("%1 hunk%2 applied").arg(hunks).arg(hunks == 1 ? "" : "s");
            // Reload the editor for the modified file.
            const QString absPath = body.value("abs_path").toString();
            if (!absPath.isEmpty()) emit fileWrittenByAgent(absPath, false);
        }
    } else if (name == "generate_chart" && !result.isError) {
        // v0.1.63 — Data Analyst Mode chart inline. The executor echoed
        // the Vega-Lite spec back on the result body; instantiate a
        // VegaChartRenderer and slot it into the chat layout above the
        // bottom stretch, mirroring how aiAddToolCallCard / aiAddBubble
        // insert their widgets.
        const QJsonObject body = parseResultBody(result.content);
        const QJsonObject spec = body.value("spec").toObject();
        const QString chartId = body.value("chart_id").toString();
        const QString title   = body.value("title").toString();
        VegaChartRenderer *renderer = addChartCard(spec, title);
#if defined(Q_OS_MACOS)
        // No macOS build (Lite or Full) has WebEngine: no pack would help.
        const QString stubSummary = QStringLiteral("not available in the macOS build (id=");
#else
        const QString stubSummary = QStringLiteral("charts pack required (id=");
#endif
        resultSummary = renderer->isLiteStub()
                            ? stubSummary + chartId + ")"
                            : QStringLiteral("rendered (id=") + chartId + ")";
    }

    const AiPalette pal = aiPalette();
    aiAddToolCallCard(m_chatLayout, name, argsSummary, resultSummary,
                      result.isError, pal);

    // v0.1.112 — feed the repeat guard + force-finalize bookkeeping.
    if (result.isError) {
        // Pull the human-readable message out of the structured error body
        // so the force-finalize summary can quote it verbatim.
        QString emsg;
        {
            QJsonParseError jpe{};
            const QJsonDocument jd = QJsonDocument::fromJson(result.content.toUtf8(), &jpe);
            if (jpe.error == QJsonParseError::NoError && jd.isObject())
                emsg = jd.object().value(QStringLiteral("message")).toString();
        }
        noteToolOutcome(repeatSig, true,
                        name + argsSummary + QStringLiteral(" — ") + result.errorKind
                        + (emsg.isEmpty() ? QString() : QStringLiteral(": ") + emsg));
    } else {
        noteToolOutcome(repeatSig, false, QString(), result.content);
        // A real write changed the workspace: earlier identical reads may now
        // return something new.
        if (isMutatingTool(name) && !hostForcedDryRun
            && !call.args.value(QStringLiteral("dry_run")).toBool(false))
            m_repeatGuard.stateChanged();
    }
    m_turnToolActions.append(name + argsSummary + QStringLiteral(" — ")
                             + (resultSummary.isEmpty()
                                    ? (result.isError ? result.errorKind
                                                      : QStringLiteral("ok"))
                                    : resultSummary));

    // Queue for flush when the stream finishes.
    //
    // v0.1.104 SECURITY fix: the tool-result channel was the one path that
    // bypassed the v0.1.55 CredScrub. read_file(".env") / search / git_diff /
    // git_show bodies were forwarded VERBATIM to the (possibly cloud) backend
    // in continueWithToolResults. Run the SAME CredScrub::redact() the
    // prompt-build path uses over the content-bearing read tools before the
    // result is queued / forwarded. Write tools (write_file / apply_diff /
    // generate_chart) return structured JSON the next round must parse exactly,
    // and they don't echo arbitrary user bytes, so they are left untouched.
    QString content = result.content;
    if (!result.isError
        && (name == "read_file" || name == "search"
            || name == "git_diff" || name == "git_show")) {
        content = CredScrub::redact(content);
    }

    QJsonObject payload;
    payload["id"] = id;
    payload["name"] = name;
    payload["args"] = args;
    payload["content"] = content;
    m_pendingToolResults.append(payload);
}

// v0.1.111 / v0.1.114 (B1) — Agent-mode write confirmation gate. Build the held
// approval RECORD (via a forced dry-run preview so disk is untouched) and render
// its card. The record — not the widget — is the source of truth: it lives in
// m_openApprovals and survives a renderTranscript (which destroys the widget and
// re-creates it). The turn is paused until the user decides (the flush is
// withheld in the OllamaClient::finished lambda while m_pendingWriteApprovals>0).
void AIPanel::enqueueWriteApproval(const QString &id, const QString &name,
                                   const QJsonObject &args, const QString &argsSummary) {
    if (!m_chatLayout) return;
    const AiPalette pal = aiPalette();

    // Build the preview through a forced dry-run — identical safety + path
    // resolution as the real write, but nothing touches disk.
    AiTools::ToolCall preview;
    preview.id = id;
    preview.name = name;
    QJsonObject dryArgs = args;
    dryArgs[QStringLiteral("dry_run")] = true;
    preview.args = dryArgs;
    const AiTools::ToolResult pr = AiTools::execute(preview, m_workspaceRoot);

    // Parse proposed before/after/abs_path out of the dry-run result.
    QString before, after, absPath, errKind;
    {
        QJsonParseError perr{};
        const QJsonDocument jd = QJsonDocument::fromJson(pr.content.toUtf8(), &perr);
        const QJsonObject root = jd.isObject() ? jd.object() : QJsonObject();
        const QJsonObject body = root.value("result").toObject();
        const QJsonObject proposed = body.value("proposed").toObject();
        before  = proposed.value("before").toString();
        after   = proposed.value("after").toString();
        absPath = body.value("abs_path").toString();
        errKind = root.value("error_kind").toString();
        if (errKind.isEmpty()) errKind = body.value("error_kind").toString();
    }

    // If the executor would refuse the write anyway (outside workspace, deny
    // list, etc.), there's nothing to approve — queue the error so the model
    // gets the signal and render a plain error card, no buttons.
    if (pr.isError) {
        QJsonObject payload;
        payload["id"] = id; payload["name"] = name; payload["args"] = args;
        payload["content"] = pr.content;
        m_pendingToolResults.append(payload);
        aiAddToolCallCard(m_chatLayout, name, argsSummary,
                          QStringLiteral("✗ ") + (errKind.isEmpty()
                              ? QStringLiteral("refused") : errKind),
                          true, pal);
        // v0.1.112 — this auto-failure (no user in the loop) feeds the
        // repeat guard too, so an identically-failing gated write is
        // nudged after 2 and refused on the 3rd just like direct calls.
        noteToolOutcome(AgentRepeatGuard::signature(name, args), true,
                        name + argsSummary + QStringLiteral(" — ")
                        + (errKind.isEmpty() ? pr.errorKind : errKind));
        m_turnToolActions.append(name + argsSummary + QStringLiteral(" — ✗ ")
                                 + (errKind.isEmpty() ? pr.errorKind : errKind));
        return;
    }

    QString shown = absPath;
    if (!m_workspaceRoot.isEmpty()) {
        const QString rel = QDir(m_workspaceRoot).relativeFilePath(absPath);
        if (!rel.startsWith("..")) shown = rel;
    }

    auto pa = QSharedPointer<PendingApproval>::create();
    pa->serial = m_turnSerial;
    pa->kind        = PendingApproval::Kind::FileWrite;
    pa->id          = id;
    pa->name        = name;
    pa->args        = args;
    pa->argsSummary = argsSummary;
    pa->before      = before;
    pa->after       = after;
    pa->absPath     = absPath;
    pa->shown       = shown;
    pa->decided     = QSharedPointer<bool>::create(false);
    m_openApprovals.append(pa);
    m_pendingWriteApprovals = m_openApprovals.size();
    renderApprovalCard(pa);
    // v0.1.115 (item 2d) — a freshly-enqueued card grabs focus so Enter/Esc
    // resolve it without the user reaching for the mouse. Deferred so the
    // widget is laid out first; guarded by a QPointer against teardown. Only
    // on enqueue, never on re-render (that would steal focus mid-typing).
    if (pa->approveBtn) {
        QPointer<QPushButton> wp(pa->approveBtn);
        QTimer::singleShot(0, this, [wp]() { if (wp) wp->setFocus(Qt::OtherFocusReason); });
    }
}

// v0.1.114 (B1, item 3) — human approval gate for a MUTATING query_sql /
// csv_query. Model-supplied "confirm" no longer executes a mutation; instead we
// preview the SQL and only run it (with the host-only approval flag) on Approve.
void AIPanel::enqueueSqlApproval(const QString &id, const QString &name,
                                 const QJsonObject &args, const QString &argsSummary,
                                 const QString &sql, const QString &sqlContext) {
    if (!m_chatLayout) return;
    auto pa = QSharedPointer<PendingApproval>::create();
    pa->serial = m_turnSerial;
    pa->kind        = PendingApproval::Kind::SqlMutation;
    pa->id          = id;
    pa->name        = name;
    pa->args        = args;
    pa->argsSummary = argsSummary;
    pa->sql         = sql;
    pa->sqlContext  = sqlContext;
    pa->decided     = QSharedPointer<bool>::create(false);
    m_openApprovals.append(pa);
    m_pendingWriteApprovals = m_openApprovals.size();
    renderApprovalCard(pa);
    // v0.1.115 (item 2d) — focus the fresh card's Approve button (see the
    // FileWrite path above for rationale).
    if (pa->approveBtn) {
        QPointer<QPushButton> wp(pa->approveBtn);
        QTimer::singleShot(0, this, [wp]() { if (wp) wp->setFocus(Qt::OtherFocusReason); });
    }
}

// v0.1.114 (B1) — (re)build the inline Approve/Reject/Approve-all card for an
// open approval record and bind its buttons to the record. Called by enqueue*
// AND by renderTranscript, so the card survives a normal re-render: the record
// (with its stable `decided` flag) persists; only the widget is rebuilt.
void AIPanel::renderApprovalCard(const QSharedPointer<PendingApproval> &pa) {
    if (!m_chatLayout || !pa) return;
    if (pa->kind == PendingApproval::Kind::Command) {
        renderCommandCard(pa);
        return;
    }
    // A decided card is shown again only while its approved change runs.
    if (pa->decided && *pa->decided && pa->liveStatus.isEmpty()) return;
    const AiPalette pal = aiPalette();
    const bool sqlKind = (pa->kind == PendingApproval::Kind::SqlMutation);

    auto *card = new QFrame(m_chatContent);
    card->setObjectName(QStringLiteral("writeApprovalCard"));
    card->setStyleSheet(QString(
        "#writeApprovalCard { background:%1; border:1px solid %2; "
        "border-left:3px solid %3; border-radius:8px; }")
        .arg(pal.assistBg, pal.assistBorder, pal.accent));
    auto *lay = new QVBoxLayout(card);
    lay->setContentsMargins(10, 8, 10, 8);
    lay->setSpacing(6);

    auto *hdr = new QLabel(card);
    hdr->setTextFormat(Qt::RichText);
    hdr->setWordWrap(true);
    if (sqlKind) {
        //: %1 = tool name, %3 = connection or CSV file; %2/%4 are colours
        hdr->setText(tr("<b>%1</b> &nbsp; <span style='color:%2;'>%3</span> "
                             "&nbsp; <span style='color:%4;'>modifies data</span>")
                         .arg(pa->name.toHtmlEscaped()).arg(pal.muted)
                         .arg(pa->sqlContext.toHtmlEscaped()).arg(pal.errFg));
    } else {
        // di.added / di.removed already count a modified line once on each side
        // (similar emits delete+insert); adding di.changed would double-count.
        const RustCore::DiffInfo di = RustCore::computeDiff(pa->before, pa->after);
        hdr->setText(QString("<b>%1</b> &nbsp; <span style='color:%2;'>%3</span> "
                             "&nbsp; <span style='color:%2;'>+%4 -%5</span>")
                         .arg(pa->name).arg(pal.muted).arg(pa->shown.toHtmlEscaped())
                         .arg(di.added).arg(di.removed));
    }
    hdr->setStyleSheet(QString("color:%1; background:transparent;").arg(pal.headerFg));
    lay->addWidget(hdr);

    auto *sub = new QLabel(sqlKind
        ? tr("This query changes data. Review the SQL before it runs.")
        : tr("Agent wants to write this file. Review before it hits disk."), card);
    sub->setStyleSheet(QString("color:%1; background:transparent; font-size:11px;").arg(pal.muted));
    sub->setWordWrap(true);
    lay->addWidget(sub);

    if (sqlKind) {
        // Show the SQL in the preview area (reusing the code-block styling).
        auto *sqlBlock = new QLabel(card);
        sqlBlock->setTextFormat(Qt::PlainText);
        sqlBlock->setText(pa->sql);
        sqlBlock->setWordWrap(true);
        sqlBlock->setTextInteractionFlags(Qt::TextSelectableByMouse);
        sqlBlock->setStyleSheet(QString(
            "background:%1; color:%2; border:1px solid %3; border-radius:4px; "
            "padding:6px 8px; font-family:'JetBrains Mono','Cascadia Code',"
            "'Consolas',monospace; font-size:11px;")
            .arg(pal.codeBg, pal.codeFg, pal.assistBorder));
        lay->addWidget(sqlBlock);
    } else {
        auto *diff = new DiffView(pa->before, pa->after, card);
        diff->setMinimumHeight(110);
        diff->setMaximumHeight(280);
        lay->addWidget(diff);
    }

    auto *status = new QLabel(card);
    status->setStyleSheet(QStringLiteral("background:transparent; font-weight:600;"));
    status->setVisible(false);
    lay->addWidget(status);

    auto *btnRow = new QHBoxLayout;
    btnRow->setSpacing(6);
    auto *approveBtn = new QPushButton(sqlKind ? tr("✓ Run query") : tr("✓ Approve"), card);
    // "Approve all writes this turn" exists for FILE writes only. An SQL card
    // approves exactly the statement it shows; the next one gets its own card.
    QPushButton *allBtn = sqlKind ? nullptr
                                  : new QPushButton(tr("Approve all writes this turn"), card);
    auto *rejectBtn  = new QPushButton(tr("Reject"), card);
    const QString plainBtn = QString(
        "QPushButton{background:%1;color:%2;border:1px solid %3;border-radius:6px;"
        "padding:4px 10px;} QPushButton:hover{background:%4;}")
        .arg(pal.btnBg, pal.inputText, pal.btnBorder, pal.btnHover);
    if (allBtn) allBtn->setStyleSheet(plainBtn);
    rejectBtn->setStyleSheet(plainBtn);
    approveBtn->setStyleSheet(QString(
        "QPushButton{background:%1;color:#ffffff;border:1px solid %1;border-radius:6px;"
        "padding:4px 10px;font-weight:600;} QPushButton:hover{background:%2;}")
        .arg(pal.accent, pal.accent));
    btnRow->addWidget(approveBtn);
    if (allBtn) btnRow->addWidget(allBtn);
    btnRow->addStretch(1);
    btnRow->addWidget(rejectBtn);
    lay->addLayout(btnRow);

    auto *row = new QWidget(m_chatContent);
    row->setStyleSheet(QStringLiteral("background:transparent;"));
    auto *rowLay = new QVBoxLayout(row);
    rowLay->setContentsMargins(0, 0, 0, 12);
    rowLay->setSpacing(0);
    rowLay->addWidget(card);
    m_chatLayout->insertWidget(aiChatInsertIndex(m_chatLayout), row);

    // Refresh the record's live-widget handles so a later resolution updates
    // whichever card instance is currently on screen.
    pa->statusLbl  = status;
    pa->approveBtn = approveBtn;
    pa->allBtn     = allBtn;
    pa->rejectBtn  = rejectBtn;
    if (pa->decided && *pa->decided) setApprovalLiveStatus(pa, pa->liveStatus);

    connect(approveBtn, &QPushButton::clicked, this, [this, pa]() { resolveApproval(pa, true); });
    connect(rejectBtn,  &QPushButton::clicked, this, [this, pa]() { resolveApproval(pa, false); });
    if (allBtn)
        connect(allBtn, &QPushButton::clicked, this, [this]() { approveAllOpenFileWrites(); });

    // v0.1.115 (item 2d) — keyboard-operable card. Buttons in a sane tab order
    // (Approve -> Approve-all -> Reject); the card itself filters Enter/Esc (see
    // AIPanel::eventFilter) so those shortcuts work from any of the three.
    approveBtn->setFocusPolicy(Qt::StrongFocus);
    rejectBtn->setFocusPolicy(Qt::StrongFocus);
    if (allBtn) {
        allBtn->setFocusPolicy(Qt::StrongFocus);
        QWidget::setTabOrder(approveBtn, allBtn);
        QWidget::setTabOrder(allBtn, rejectBtn);
    } else {
        QWidget::setTabOrder(approveBtn, rejectBtn);
    }
    card->installEventFilter(this);
}

// v0.1.114 (B1) — execute (Approve) or decline (Reject) one held approval, queue
// its tool result, drop it from the open set, and resume the loop if idle.
void AIPanel::resolveApproval(const QSharedPointer<PendingApproval> &pa, bool approve) {
    if (!pa || !pa->decided || *pa->decided) return;
    if (pa->serial != m_turnSerial) return;  // its turn is over (the card was cancelled)
    *pa->decided = true;
    if (pa->approveBtn) pa->approveBtn->setEnabled(false);
    if (pa->allBtn)     pa->allBtn->setEnabled(false);
    if (pa->rejectBtn)  pa->rejectBtn->setEnabled(false);

    // An approved SQL change runs off the GUI thread; its turn waits for it
    // (finishApprovedMutation reports the outcome and resumes the turn).
    if (approve && pa->kind == PendingApproval::Kind::SqlMutation) {
        m_openApprovals.removeOne(pa);
        startApprovedMutation(pa);
        m_pendingWriteApprovals = m_openApprovals.size();
        return;
    }

    const QString sig = AgentRepeatGuard::signature(pa->name, pa->args);
    const AiPalette p = aiPalette();
    const QString okFg = aiIsDark() ? QStringLiteral("#9BD9A0") : QStringLiteral("#1B5E20");
    QString resultContent;

    if (approve) {
        // Execute for real: a file write runs the tool directly (no
        // dry_run). An approved SQL change never gets here (see above).
        AiTools::ToolCall realCall;
        realCall.id = pa->id; realCall.name = pa->name; realCall.args = pa->args;
        AiTools::ToolResult real;
        QString realAbsPath; bool created = false;
        {
            real = AiTools::execute(realCall, m_workspaceRoot);
            QJsonParseError perr{};
            const QJsonDocument jd = QJsonDocument::fromJson(real.content.toUtf8(), &perr);
            const QJsonObject rootObj = jd.isObject() ? jd.object() : QJsonObject();
            const QJsonObject body = rootObj.value("result").toObject();
            realAbsPath = body.value("abs_path").toString();
            created  = body.value("created").toBool();
        }
        resultContent = real.content;
        const QString label = pa->kind == PendingApproval::Kind::SqlMutation
                                  ? pa->sqlContext : pa->shown;
        if (pa->statusLbl) {
            pa->statusLbl->setVisible(true);
            pa->statusLbl->setText(real.isError
                ? (pa->kind == PendingApproval::Kind::SqlMutation
                      ? tr("<span style='color:%1;'>✗ Query failed.</span>")
                      : tr("<span style='color:%1;'>✗ Write failed.</span>")).arg(p.errFg)
                : (pa->kind == PendingApproval::Kind::SqlMutation
                      ? tr("<span style='color:%1;'>✓ Approved — query executed.</span>").arg(okFg)
                      : tr("<span style='color:%1;'>✓ Approved — written to disk.</span>").arg(okFg)));
        }
        if (pa->kind == PendingApproval::Kind::FileWrite
                && !real.isError && !realAbsPath.isEmpty())
            emit fileWrittenByAgent(realAbsPath, created);
        // The query wait may have seen the turn stopped or replaced: the
        // card says what happened, the result goes to no turn.
        if (pa->serial != m_turnSerial) return;
        // Mirror the direct-execute path's post-tool bookkeeping.
        if (real.isError) {
            QString emsg;
            QJsonParseError jpe{};
            const QJsonDocument ejd = QJsonDocument::fromJson(real.content.toUtf8(), &jpe);
            if (jpe.error == QJsonParseError::NoError && ejd.isObject())
                emsg = ejd.object().value(QStringLiteral("message")).toString();
            noteToolOutcome(sig, true,
                pa->name + QStringLiteral(" (") + label + QStringLiteral(") — ")
                + real.errorKind
                + (emsg.isEmpty() ? QString() : QStringLiteral(": ") + emsg));
            m_turnToolActions.append(pa->name + QStringLiteral(" (") + label
                + QStringLiteral(") — failed: ") + real.errorKind);
        } else {
            noteToolOutcome(sig, false, QString());
            m_repeatGuard.stateChanged();  // an approved write / data change
            m_turnToolActions.append(pa->name + QStringLiteral(" (") + label
                + QStringLiteral(") — ")
                + (pa->kind == PendingApproval::Kind::SqlMutation
                       ? QStringLiteral("query executed") : QStringLiteral("written to disk")));
        }
    } else {
        const QString label = pa->kind == PendingApproval::Kind::SqlMutation
                                  ? pa->sqlContext : pa->shown;
        if (pa->statusLbl) {
            pa->statusLbl->setVisible(true);
            pa->statusLbl->setText(
                tr("<span style='color:%1;'>✗ Rejected — not run.</span>").arg(p.errFg));
        }
        const QString what = pa->kind == PendingApproval::Kind::SqlMutation
                                 ? QStringLiteral("mutation") : QStringLiteral("write");
        resultContent = QStringLiteral(
            "{\"ok\":false,\"error_kind\":\"user_rejected\",\"message\":"
            "\"The user rejected this %1 (%2). Do not retry it. Ask what they'd "
            "prefer, or stop.\"}")
            .arg(what, QString(label).replace('"', "'"));
        m_turnToolActions.append(pa->name + QStringLiteral(" (") + label
            + QStringLiteral(") — rejected by user"));
    }

    // Drop from the open set, keep the counter in sync, queue the result, and
    // resume the loop if the stream already finished awaiting us.
    m_openApprovals.removeOne(pa);
    m_pendingWriteApprovals = m_openApprovals.size();
    QJsonObject payload;
    payload["id"] = pa->id; payload["name"] = pa->name; payload["args"] = pa->args;
    payload["content"] = resultContent;
    m_pendingToolResults.append(payload);
    maybeResumeAfterApprovals();
}

// "Approve all writes this turn": grant FILE writes for the rest of the turn and
// resolve every still-open file-write card as approved. Open SQL cards are left
// for the user to decide one by one (each shows the exact statement it runs).
// Iterate a snapshot because each resolveApproval() mutates m_openApprovals.
void AIPanel::approveAllOpenFileWrites() {
    m_turnWriteApprovalFile = true;
    const QVector<QSharedPointer<PendingApproval>> snapshot = m_openApprovals;
    for (const auto &pa : snapshot)
        if (pa && pa->kind == PendingApproval::Kind::FileWrite && pa->decided
            && !*pa->decided)
            resolveApproval(pa, true);
}

// v0.1.111 — once the last pending write-approval resolves, resume the agent
// loop if the stream already finished while we were waiting.
void AIPanel::maybeResumeAfterApprovals() {
    if (m_pendingWriteApprovals > 0) return;            // other cards still open
    if (mutationsOfThisTurn() > 0) return;              // an approved change still runs
    if (!m_streamFinishedAwaitingApproval) return;      // stream still live; its
                                                        // finished handler will flush
    m_streamFinishedAwaitingApproval = false;
    if (m_toolsActiveThisTurn && !m_pendingToolResults.isEmpty()) {
        flushPendingToolResults();
        return;
    }
    // Nothing to send back — finalise the turn cleanly. Same force-finalize
    // as the finished() path: tool activity must never end as empty output.
    forceFinalizeEmptyToolTurn();
    m_toolsActiveThisTurn = false;
    m_toolCallsThisTurn = 0;
    m_toolCallsTotal = 0;
    m_toolRoundsThisTurn = 0;
    m_finalAnswerRound = false;
    m_turnWriteApprovalFile = false;
    settleStopButton();
    endAssistantBubble();
}

// v0.1.111 / v0.1.114 (B1, item 6) — DISCARD every open approval. This is the
// single safety valve invoked by every genuine turn-teardown path (Stop, stream
// error, clearChat, mode switch, workspace change, new turn). Unlike a normal
// re-render — which RE-CREATES the card so the user can still decide — a discard
// means the held tool call will never be answered by a click, so we resolve each
// one with a structured cancel (Deny-shape, `reason`) so the model never waits
// forever. Trips each record's one-shot decided flag first, so a stale click on
// a torn-down card widget can NEVER still execute the write.
void AIPanel::cancelPendingWriteApprovals(const QString &reason) {
    const QVector<QSharedPointer<PendingApproval>> snapshot = m_openApprovals;
    m_openApprovals.clear();
    for (const auto &pa : snapshot) {
        if (!pa || !pa->decided || *pa->decided) continue;
        *pa->decided = true;
        if (pa->approveBtn) pa->approveBtn->setEnabled(false);
        if (pa->allBtn)     pa->allBtn->setEnabled(false);
        if (pa->rejectBtn)  pa->rejectBtn->setEnabled(false);
        if (pa->statusLbl) {
            pa->statusLbl->setVisible(true);
            pa->statusLbl->setText(tr("Cancelled."));
        }
        // Resolve the held tool call so the conversation never hangs.
        QJsonObject payload;
        payload["id"] = pa->id; payload["name"] = pa->name; payload["args"] = pa->args;
        payload["content"] = QStringLiteral(
            "{\"ok\":false,\"error_kind\":\"user_cancelled\",\"message\":"
            "\"This pending action was cancelled (%1) before the user decided. "
            "It was NOT executed.\"}").arg(reason);
        m_pendingToolResults.append(payload);
    }
    m_pendingWriteApprovals = 0;
    m_streamFinishedAwaitingApproval = false;
    m_turnWriteApprovalFile = false;
}

// v0.1.114 (B1, item 5) / v0.1.115 (F1) — run a query_sql / csv_query call OFF
// the synchronous GUI path so a slow or hung database can never freeze the
// editor. The old code called AiTools::execute (→ DbConnections::runQuery /
// QSqlQuery::exec) directly on the GUI thread with no timeout and no cancel.
// Here AiTools::execute is dispatched to a QtConcurrent worker and awaited in a
// local event loop (tool calls are queued, so the streaming socket cannot
// re-enter handleToolCall mid-wait), bounded by a 30 s timeout, cancellable via
// the Stop button and ended by abandonTurnWork() (Stop, error, new question).
//
// F1 — on timeout/Stop we now GENUINELY interrupt the query via a shared
// QueryInterruptToken: the worker binds the live DuckDb::Client to it, and
// requestInterrupt() reaches duckdb_interrupt on that connection so the engine
// unwinds and returns its worker thread to the pool. The pre-fix behaviour just
// abandoned the future, leaving the DuckDB query churning to completion in the
// background — a wasted core and, on repeated timeouts, thread-pool saturation.
// (A blocking QSql exec still can't be interrupted mid-flight; for those drivers
// the token is best-effort, same as before.) The token is a shared_ptr captured
// by the worker lambda too, so it outlives this call for the still-running task.
//
// m_inDbQueryLoop is the re-entrancy gate: a nested DB call (rare — a second
// query arriving during the wait) runs inline rather than spinning a second
// nested event loop. AiTools::execute stays the single source of truth for
// connection resolution + result formatting.
AiTools::ToolResult AIPanel::runDbToolGuarded(const AiTools::ToolCall &call,
                                              bool approvedMutation) {
    AiTools::ToolCall c = call;
    if (approvedMutation) {
        QJsonObject a = c.args;
        a[QStringLiteral("_notepatra_host_approved")] = true;  // host-only grant
        c.args = a;
    }
    const QString ws = m_workspaceRoot;
    auto token = std::make_shared<DbConnections::QueryInterruptToken>();

    // Re-entrancy: never spin a nested event loop inside another DB wait.
    if (m_inDbQueryLoop)
        return AiTools::execute(c, ws, token.get());

    m_inDbQueryLoop = true;
    // The wait processes events: the panel may be deleted in it.
    const QPointer<AIPanel> self(this);
    const quint64 serialAtStart = m_turnSerial;
    // The wait was ended from outside (the application is quitting): a
    // change approved during it is not started; the quit records it as not
    // run (closeApprovedChanges).
    bool endedFromOutside = false;
    const auto gate = qScopeGuard([this, self, &endedFromOutside]() {
        if (!self) return;
        m_inDbQueryLoop = false;
        if (endedFromOutside) return;
        // A change approved during this wait is queued now; approved
        // changes run in the order approved.
        launchWaitingMutations();
    });

    const std::function<void()> hook = s_queryWorkerTestHook;
    QFuture<AiTools::ToolResult> fut = QtConcurrent::run([c, ws, token, hook]() {
        if (hook) hook();
        return AiTools::execute(c, ws, token.get());
    });
    QFutureWatcher<AiTools::ToolResult> watcher;
    QEventLoop loop;
    QTimer timer;
    timer.setSingleShot(true);
    connect(&watcher, &QFutureWatcher<AiTools::ToolResult>::finished,
            &loop, &QEventLoop::quit);
    bool timedOut = false, stopClicked = false;
    connect(&timer, &QTimer::timeout, &loop, [&loop, &timedOut]() {
        timedOut = true;
        loop.quit();
    });
    // Visible Cancel affordance: the Stop button interrupts the query.
    QMetaObject::Connection stopConn;
    if (m_stopBtn)
        stopConn = connect(m_stopBtn, &QPushButton::clicked, &loop, [&loop, &stopClicked]() {
            stopClicked = true;
            loop.quit();
        });
    watcher.setFuture(fut);
    timer.start(30000);
    // A query waiting for its database file or for DuckDB says who holds it;
    // once it runs (or the wait ends) the status line shows again what it
    // showed before.
    QTimer waitPoll;
    QString shownHolder, shownText, statusBefore;
    auto clearWaitStatus = [this, &shownHolder, &shownText, &statusBefore]() {
        if (!shownHolder.isEmpty() && m_statusLabel && m_statusLabel->text() == shownText)
            setStatus(statusBefore, false);
        shownHolder.clear();
        shownText.clear();
    };
    waitPoll.setInterval(150);
    connect(&waitPoll, &QTimer::timeout, &loop, [this, self, token, &shownHolder, &shownText,
                                                 &statusBefore, &clearWaitStatus]() {
        if (!self) return;  // the panel was deleted during the wait
        const QString w = token->started() ? QString() : token->waitingForShown();
        if (w == shownHolder) return;
        if (w.isEmpty()) {
            clearWaitStatus();
            return;
        }
        if (shownHolder.isEmpty() && m_statusLabel) statusBefore = m_statusLabel->text();
        shownHolder = w;
        shownText = tr("Waiting for %1…").arg(w);
        setStatus(shownText, false);
    });
    waitPoll.start();
    // Tool calls never run on a reply's call stack (they are queued), so the
    // wait can process network events: the stream goes on, and a new
    // question sent meanwhile is answered at once (abandonTurnWork() ends
    // this wait and the result is dropped).
    m_dbWaitLoop = &loop;
    loop.exec();
    if (!self) {
        // The panel was deleted during the wait: touch nothing of it. The
        // worker keeps its own copies and the token; its result is dropped.
        token->requestInterrupt();
        AiTools::ToolResult gone;
        gone.id = call.id;
        gone.name = call.name;
        gone.isError = true;
        gone.errorKind = QStringLiteral("cancelled");
        return gone;
    }
    m_dbWaitLoop = nullptr;
    if (stopConn) disconnect(stopConn);
    waitPoll.stop();
    clearWaitStatus();

    if (watcher.isFinished())
        return fut.result();
    // The loop was ended from outside (the application is quitting: every
    // event loop is told to exit): the turn sends nothing more, and no
    // change approved meanwhile is started.
    if (!timedOut && !stopClicked && m_turnSerial == serialAtStart) {
        endedFromOutside = true;
        abandonTurnWork();
    }

    // Timed out or user-cancelled — GENUINELY abort the running query so the
    // engine unwinds and frees its worker thread (F1), then return a readable,
    // model-actionable error. requestInterrupt() is a no-op if the query already
    // finished, and best-effort for non-DuckDB blocking drivers. A query that
    // never started (it waited for its database file) is not "too slow":
    // it did not run, and nothing about it needs to change.
    const bool neverStarted = token->cancelIfNotStarted();
    const QString holder = token->waitingFor();
    const QString holderShown = token->waitingForShown();
    token->requestInterrupt();

    AiTools::ToolResult r;
    r.id = call.id;
    r.name = call.name;
    r.isError = true;
    if (neverStarted) {
        r.errorKind = holder.isEmpty() ? QStringLiteral("not_started") : QStringLiteral("file_in_use");
        const QString why = holder.isEmpty()
            ? QStringLiteral("The query did not start (it was stopped, or its database did not "
                             "open within 30 seconds) and did not run.")
            : QStringLiteral("The query waited for %1, and did not run (it was stopped, or "
                             "waited 30 seconds). Try it again when that has finished; the query "
                             "itself needs no change.")
                  .arg(holder);
        r.content = QString::fromUtf8(
            QJsonDocument(QJsonObject{{"ok", false}, {"error_kind", r.errorKind}, {"message", why}})
                .toJson(QJsonDocument::Compact));
        if (!holder.isEmpty()) setStatus(tr("A query waited for %1, and did not run.").arg(holderShown), true);
        return r;
    }
    r.errorKind = QStringLiteral("timeout");
    r.content = QStringLiteral(
        "{\"ok\":false,\"error_kind\":\"timeout\",\"message\":\"The query did not "
        "finish within the 30-second limit and was abandoned (or you cancelled "
        "it). Narrow it (add filters / a LIMIT) and try again.\"}");
    return r;
}

// ─── Approved SQL changes ─────────────────────────────────────────────────
// Approving a statement that changes data queues it for the one worker
// thread kept for approved changes: they run ONE AT A TIME, in the order the
// user approved them, whatever their connection, and never wait behind other
// work of the thread pool. The card says it waits for the change approved
// before it, then "Applying…", then the real outcome (rows changed, or the
// engine's error). Its turn waits for it like for an open card. Leaving the
// turn (Send, Clear, a mode, backend or model switch) does not abandon it:
// the card says it still applies, and the outcome, when it comes, is written
// into that conversation as a short note the next request carries (an
// assistant message, never a tool result of another turn), or, after Clear,
// shown as a notice. Only Stop stops it: a change that has not started does
// not run; a running DuckDB statement is interrupted and the card says what
// the engine reports; a running statement of an engine that cannot be
// interrupted finishes and the card says so. A change approved while a query
// of the same turn is still awaited is queued when that wait ends, in
// approval order.

// The approved changes' own worker: one thread, first in first out.
static QThreadPool *approvedChangePool() {
    static QThreadPool *pool = []() {
        // A child of the application: quitting waits for a running change
        // to finish (a write is never cut off), within the bound kept by
        // AIPanel::closeApprovedChanges, which detaches it past that bound.
        auto *p = new QThreadPool(QCoreApplication::instance());
        p->setMaxThreadCount(1);
        return p;
    }();
    return pool;
}

// How long quitting (or closing the panel) waits for a running approved
// change before interrupting it, and then before leaving it behind.
int AIPanel::s_changeCloseWaitMs = 15000;
std::function<void()> AIPanel::s_changeWorkerTestHook;
std::function<void()> AIPanel::s_queryWorkerTestHook;

AIPanel::~AIPanel() {
    // A recording or transcription still running would call its finished
    // handler (which can start whisper) on a half-destroyed panel: cut each
    // child process loose and stop it first.
    for (QProcess *proc : findChildren<QProcess *>(QString(), Qt::FindDirectChildrenOnly)) {
        QObject::disconnect(proc, nullptr, this, nullptr);
        if (proc->state() != QProcess::NotRunning) {
            stopProcessTree(proc, /*gently=*/false);
            proc->waitForFinished(2000);
        }
    }
    m_recordProcess = nullptr;
    m_transcribeProcess = nullptr;
    // A project command still running: its whole tree is killed now, and
    // its runner reports to nobody.
    for (const auto &pa : qAsConst(m_commandCards)) {
        if (!pa || !pa->command || !pa->command->runner) continue;
        AgentCommand::ProcessRunner *r = pa->command->runner;
        QObject::disconnect(r, nullptr, this, nullptr);
        delete r;
    }
    // A query's wait ends now; it touches nothing of the panel after this.
    if (m_dbWaitLoop) m_dbWaitLoop->quit();
    closeApprovedChanges(/*record=*/false);
}

bool AIPanel::stoppableMutations() const {
    for (const auto &run : m_runningMutations)
        if (run && !run->stopRequested) return true;
    return commandsStoppable();
}

void AIPanel::settleStopButton() {
    if (m_stopBtn) m_stopBtn->setEnabled(stoppableMutations());
}

// The worker pool left behind at quit, while its change still ran.
static QThreadPool *s_leftBehindPool = nullptr;

bool AIPanel::approvedChangeLeftRunning() {
    return s_leftBehindPool && s_leftBehindPool->activeThreadCount() > 0;
}

void AIPanel::closeApprovedChanges(bool record) {
    if (m_runningMutations.isEmpty()) return;
    m_closingChanges = true;
    const QVector<QSharedPointer<ApprovedMutation>> snapshot = m_runningMutations;
    // Nothing that has not started runs: not queued, not waiting in the
    // worker's queue, not waiting for its database file. One the worker has
    // taken but whose statement has not started (it opens its database) is
    // cancelled atomically (cancelIfNotStarted): it never runs either,
    // however long the worker takes to give up.
    QVector<QSharedPointer<ApprovedMutation>> notStarted, started;
    bool workerBusy = false;
    for (const auto &run : snapshot) {
        if (!run) continue;
        run->movedOn = true;  // its turn sends nothing more
        int waiting = 0;
        if (!run->launched || run->phase->compare_exchange_strong(waiting, 2)) {
            notStarted.append(run);
        } else if (run->token->cancelIfNotStarted()) {
            run->stopRequested = true;
            workerBusy = true;
            notStarted.append(run);
        } else {
            workerBusy = true;
            started.append(run);
        }
    }
    // One may be running: it gets a bounded time to finish, then is
    // interrupted where the engine can be, then is left behind (the pool is
    // detached so the application's exit does not wait for it; the worker
    // holds only its own copies and the token, nothing of this panel). With
    // a worker left behind the process ends without static destruction
    // (main.cpp, approvedChangeLeftRunning).
    if (workerBusy) {
        QThreadPool *pool = approvedChangePool();
        bool done = pool->waitForDone(s_changeCloseWaitMs);
        if (!done) {
            for (const auto &run : started) {
                run->stopRequested = true;
                run->token->requestInterrupt();
            }
            done = pool->waitForDone(qMax(1000, s_changeCloseWaitMs / 3));
        }
        if (!done) {
            pool->setParent(nullptr);
            s_leftBehindPool = pool;
        }
    }
    if (!record) return;  // the panel is going: no widget is touched
    for (const auto &run : notStarted) {
        AiTools::ToolResult r;
        r.id = run->pa->id;
        r.name = run->pa->name;
        r.isError = true;
        r.errorKind = QStringLiteral("not_started");
        finishApprovedMutation(run, r);
    }
    for (const auto &run : started) {
        if (run->future.isFinished()) {
            finishApprovedMutation(run, run->future.result());
            continue;
        }
        AiTools::ToolResult r;
        r.id = run->pa->id;
        r.name = run->pa->name;
        r.isError = true;
        r.errorKind = QStringLiteral("unknown_at_quit");
        finishApprovedMutation(run, r);
    }
    saveChatHistoryNow();
}

// Approved work of this turn still running: data changes and project
// commands. The turn waits for each (its outcome is the tool result).
int AIPanel::mutationsOfThisTurn() const {
    int n = 0;
    for (const auto &run : m_runningMutations)
        if (run && !run->movedOn && run->serial == m_turnSerial) ++n;
    return n + commandsRunningOfThisTurn();
}

void AIPanel::setApprovalLiveStatus(const QSharedPointer<PendingApproval> &pa,
                                    const QString &text) {
    if (!pa || !pa->statusLbl) return;
    pa->statusLbl->setVisible(!text.isEmpty());
    pa->statusLbl->setText(text);
    if (pa->approveBtn) pa->approveBtn->setEnabled(false);
    if (pa->allBtn)     pa->allBtn->setEnabled(false);
    if (pa->rejectBtn)  pa->rejectBtn->setEnabled(false);
}

// What each change's card says while it waits or runs. The first change of
// the queue runs (or waits for the query being read); the others wait for
// the one before them.
void AIPanel::refreshMutationCards() {
    bool first = true;
    for (const auto &run : qAsConst(m_runningMutations)) {
        if (!run) continue;
        QString text;
        if (run->stopRequested) {
            text = run->engineInterruptible
                ? tr("Stopping… waiting for the database to report what happened.")
                : tr("Stop requested, but this database cannot cancel a statement that is "
                     "already running. The outcome will be shown here when it ends.");
        } else if (first && !run->waitingFor.isEmpty()) {
            text = tr("Waiting for %1; it starts when that ends. Stop cancels it.").arg(run->waitingFor);
        } else if (first) {
            text = run->movedOn ? tr("Still applying after you moved on. The outcome will be "
                                     "shown here when it ends.")
                                : tr("Applying…");
        } else {
            text = run->movedOn ? tr("Waiting for the change approved before it; it still runs "
                                     "after you moved on, and the outcome will be shown here.")
                                : tr("Waiting for the change approved before it…");
        }
        first = false;
        run->pa->liveStatus = text;
        setApprovalLiveStatus(run->pa, text);
    }
}

void AIPanel::startApprovedMutation(const QSharedPointer<PendingApproval> &pa) {
    auto run = QSharedPointer<ApprovedMutation>::create();
    run->pa = pa;
    run->serial = pa->serial;
    run->history = m_turnMessages ? m_turnMessages : &activeMessages();
    run->conversation = run->history;
    run->userIndex = m_turnMessages ? m_turnUserIndex : -1;
    if (run->userIndex >= 0 && run->userIndex < run->history->size())
        run->userText = run->history->at(run->userIndex).text;
    run->token = std::make_shared<DbConnections::QueryInterruptToken>();
    run->phase = std::make_shared<std::atomic<int>>(0);
    run->sig = AgentRepeatGuard::signature(pa->name, pa->args);
    if (pa->name == QLatin1String("query_sql")) {
        DbConnections::Record rec;
        if (DbConnections::findByName(pa->args.value(QStringLiteral("connection_name")).toString(), &rec))
            run->bound = std::make_shared<const DbConnections::Record>(rec);
        run->engineInterruptible =
            run->bound && rec.driver.compare(QLatin1String("DUCKDB"), Qt::CaseInsensitive) == 0;
    }
    m_runningMutations.append(run);
    refreshMutationCards();
    // Stop ends the turn while it waits on the change.
    if (m_stopBtn) m_stopBtn->setEnabled(true);
    // Queued when the query being awaited is done; else it starts now, after
    // any change approved before it that still waits.
    launchWaitingMutations();
}

void AIPanel::launchWaitingMutations() {
    if (m_inDbQueryLoop) return;
    const QVector<QSharedPointer<ApprovedMutation>> snapshot = m_runningMutations;
    for (const auto &run : snapshot)  // approval order
        if (run && !run->launched && m_runningMutations.contains(run))
            launchApprovedMutation(run);
}

void AIPanel::launchApprovedMutation(const QSharedPointer<ApprovedMutation> &run) {
    run->launched = true;
    AiTools::ToolCall c;
    c.id = run->pa->id;
    c.name = run->pa->name;
    c.args = run->pa->args;
    c.args[QStringLiteral("_notepatra_host_approved")] = true;  // host-only grant
    const QString ws = m_workspaceRoot;
    const std::shared_ptr<DbConnections::QueryInterruptToken> token = run->token;
    const std::shared_ptr<std::atomic<int>> phase = run->phase;
    const std::shared_ptr<const DbConnections::Record> bound = run->bound;
    // The watcher is the panel's child: if the panel goes, the handler goes
    // with it and the worker's result is dropped (the card's widgets are
    // QPointers either way).
    auto *watcher = new QFutureWatcher<AiTools::ToolResult>(this);
    connect(watcher, &QFutureWatcher<AiTools::ToolResult>::finished, this, [this, watcher, run]() {
        const AiTools::ToolResult real = watcher->result();
        watcher->deleteLater();
        finishApprovedMutation(run, real);
    });
    run->future = QtConcurrent::run(approvedChangePool(), [c, ws, token, phase, bound]() {
        int waiting = 0;
        if (!phase->compare_exchange_strong(waiting, 1)) {  // cancelled before it started
            AiTools::ToolResult r;
            r.id = c.id;
            r.name = c.name;
            r.isError = true;
            r.errorKind = QStringLiteral("not_started");
            return r;
        }
        // Tests only: the worker is held here, as one opening a database
        // that is slow to answer is, before its statement starts.
        if (s_changeWorkerTestHook) s_changeWorkerTestHook();
        // The connection the user approved it for, not one edited since
        // under the same name, nor one added under a name that named none
        // when it was approved.
        if (!bound && c.name == QLatin1String("query_sql")) {
            AiTools::ToolResult r;
            r.id = c.id;
            r.name = c.name;
            r.isError = true;
            r.errorKind = QStringLiteral("connection_unknown");
            r.content = QString::fromUtf8(QJsonDocument(QJsonObject{
                {"ok", false}, {"error_kind", r.errorKind},
                {"message", QStringLiteral("Not run: no connection had the name %1 when the user approved "
                                           "this statement; nothing was changed. Ask the user before "
                                           "proposing it again.")
                                .arg(c.args.value(QStringLiteral("connection_name")).toString())}})
                                              .toJson(QJsonDocument::Compact));
            return r;
        }
        if (bound) {
            DbConnections::Record now;
            const bool same = DbConnections::findByName(bound->name, &now) && now.driver == bound->driver
                              && now.host == bound->host && now.port == bound->port
                              && now.database == bound->database && now.username == bound->username
                              && now.password == bound->password && now.options == bound->options;
            if (!same) {
                AiTools::ToolResult r;
                r.id = c.id;
                r.name = c.name;
                r.isError = true;
                r.errorKind = QStringLiteral("connection_changed");
                r.content = QString::fromUtf8(QJsonDocument(QJsonObject{
                    {"ok", false}, {"error_kind", r.errorKind},
                    {"message", QStringLiteral("Not run: the connection %1 was changed after the user approved "
                                               "this statement; nothing was changed. Ask the user before "
                                               "proposing it again.").arg(bound->name)}})
                                                  .toJson(QJsonDocument::Compact));
                return r;
            }
        }
        // Runs on the approved record itself: no lookup by name after the
        // check above.
        return AiTools::execute(c, ws, token.get(), bound.get());
    });
    watcher->setFuture(run->future);
    // While it waits for its database file or for DuckDB, its card says who
    // holds it.
    if (!m_mutationWaitPoll) {
        m_mutationWaitPoll = new QTimer(this);
        m_mutationWaitPoll->setInterval(150);
        connect(m_mutationWaitPoll, &QTimer::timeout, this, [this]() {
            bool changed = false, any = false;
            for (const auto &r : qAsConst(m_runningMutations)) {
                if (!r || !r->launched) continue;
                any = true;
                const QString w = r->token->started() ? QString() : r->token->waitingForShown();
                if (w != r->waitingFor) {
                    r->waitingFor = w;
                    changed = true;
                }
            }
            if (changed) refreshMutationCards();
            if (!any) m_mutationWaitPoll->stop();
        });
    }
    m_mutationWaitPoll->start();
}

void AIPanel::markMutationsMovedOn(bool stop) {
    const QVector<QSharedPointer<ApprovedMutation>> snapshot = m_runningMutations;
    for (const auto &run : snapshot) {
        if (!run) continue;
        if (!run->movedOn && run->serial == m_turnSerial) run->movedOn = true;
        else if (!stop) continue;  // another turn's change: only Stop reaches it
        if (!stop || run->stopRequested) continue;
        int waiting = 0;
        if (!run->launched || run->phase->compare_exchange_strong(waiting, 2)) {
            // Stopped before it started: it never runs.
            AiTools::ToolResult r;
            r.id = run->pa->id;
            r.name = run->pa->name;
            r.isError = true;
            r.errorKind = QStringLiteral("not_started");
            r.content = QStringLiteral(
                "{\"ok\":false,\"error_kind\":\"not_started\",\"message\":\"Stopped before "
                "it started; nothing was changed.\"}");
            finishApprovedMutation(run, r);
            continue;
        }
        // Running (or opening its database): a statement not yet executing
        // does not start; a running one is interrupted where the engine can.
        run->stopRequested = true;
        run->engineInterruptible = run->engineInterruptible || run->token->interruptible();
        run->token->requestInterrupt();
    }
    refreshMutationCards();
}

// The statement, shortened for a note.
static QString shortSqlForNote(const QString &sql) {
    QString s = sql.simplified();
    if (s.size() > 120) s = s.left(117) + QStringLiteral("...");
    return s;
}

// What happened, in the engine's own terms: `forModel` in English (the
// tool result's words, history, MCP), else as shown in the UI.
static QString mutationOutcome(const AiTools::ToolResult &real, const QString &sql,
                               bool interruptRequested, bool *ok, bool forModel) {
    QJsonParseError perr{};
    const QJsonDocument jd = QJsonDocument::fromJson(real.content.toUtf8(), &perr);
    const QJsonObject rootObj = jd.isObject() ? jd.object() : QJsonObject();
    *ok = !real.isError;
    if (real.isError) {
        const QString msg = rootObj.value(QStringLiteral("message")).toString().trimmed();
        const QString said = msg.isEmpty() ? real.errorKind : msg;
        if (real.errorKind == QLatin1String("not_started"))
            return forModel ? QStringLiteral("not run: stopped before it started, nothing was changed")
                            : AIPanel::tr("not run: stopped before it started, nothing was changed");
        if (real.errorKind == QLatin1String("connection_changed"))
            return forModel ? QStringLiteral("not run: its connection was changed after it was approved; "
                                             "nothing was changed")
                            : AIPanel::tr("not run: its connection was changed after you approved it; "
                                          "nothing was changed");
        if (real.errorKind == QLatin1String("connection_unknown"))
            return forModel ? QStringLiteral("not run: no connection had this name when it was approved; "
                                             "nothing was changed")
                            : AIPanel::tr("not run: no connection had this name when you approved it; "
                                          "nothing was changed");
        if (real.errorKind == QLatin1String("unknown_at_quit"))
            return forModel ? QStringLiteral("still running when Notepatra closed; its outcome is not known")
                            : AIPanel::tr("still running when Notepatra closed; its outcome is not known");
        if (real.errorKind == QLatin1String("cancelled") || interruptRequested)
            return (forModel ? QStringLiteral("interrupted; the database rolled it back (it reports: %1)")
                             : AIPanel::tr("interrupted; the database rolled it back (it reports: %1)"))
                .arg(said);
        return (forModel ? QStringLiteral("failed; the database reports: %1")
                         : AIPanel::tr("failed; the database reports: %1"))
            .arg(said);
    }
    const QJsonObject body = rootObj.value(QStringLiteral("result")).toObject();
    int rows = body.contains(QStringLiteral("rows_affected"))
                   ? body.value(QStringLiteral("rows_affected")).toInt(-1) : -1;
    // DuckDB reports the rows a change touched as a one-cell "Count" result.
    if (rows < 0) {
        const QJsonArray cols = body.value(QStringLiteral("columns")).toArray();
        const QJsonArray rs = body.value(QStringLiteral("rows")).toArray();
        if (cols.size() == 1 && cols.at(0).toString() == QLatin1String("Count") && rs.size() == 1) {
            bool okNum = false;
            const QJsonValue cell = rs.at(0).toArray().at(0);
            const int n = cell.isString() ? cell.toString().toInt(&okNum) : cell.toInt(-1);
            if (cell.isString() ? okNum : n >= 0) rows = n;
        }
    }
    static const QRegularExpression dml(QStringLiteral(
        "^\\s*(INSERT|UPDATE|DELETE|REPLACE|MERGE|UPSERT)\\b"),
        QRegularExpression::CaseInsensitiveOption);
    if (rows >= 0 && (rows > 0 || dml.match(sql).hasMatch())) {
        if (!forModel) return AIPanel::tr("applied, %n row(s) changed", nullptr, rows);
        return rows == 1 ? QStringLiteral("applied, 1 row changed")
                         : QStringLiteral("applied, %1 rows changed").arg(rows);
    }
    return forModel ? QStringLiteral("applied") : AIPanel::tr("applied");
}

void AIPanel::finishApprovedMutation(const QSharedPointer<ApprovedMutation> &run,
                                     const AiTools::ToolResult &real) {
    if (!m_runningMutations.removeOne(run)) return;
    const QSharedPointer<PendingApproval> pa = run->pa;
    bool ok = false;
    const bool interrupted = run->stopRequested && run->engineInterruptible;
    const QString outcome = mutationOutcome(real, pa->sql, interrupted, &ok, /*forModel=*/false);
    const QString outcomeEn = mutationOutcome(real, pa->sql, interrupted, &ok, /*forModel=*/true);
    const AiPalette p = aiPalette();
    const QString okFg = aiIsDark() ? QStringLiteral("#9BD9A0") : QStringLiteral("#1B5E20");
    QString first = outcome;
    if (!first.isEmpty()) first[0] = first[0].toUpper();
    pa->liveStatus.clear();
    pa->outcome = first;
    //: The outcome line on an approved data change's card. %1 = a check mark
    //: (it worked) or a cross (it did not); %2 = the outcome, such as "Applied,
    //: 3 row(s) changed" or "Not run: …". End it with your language's own full stop.
    const QString sentence = tr("%1 %2.").arg(ok ? QStringLiteral("✓") : QStringLiteral("✗"),
                                              first.toHtmlEscaped());
    setApprovalLiveStatus(pa, QStringLiteral("<span style='color:%1;'>%2</span>")
                                  .arg(ok ? okFg : p.errFg, sentence));
    if (ok) m_repeatGuard.stateChanged();  // the data changed

    // Its turn still waits for it: the outcome is the tool result.
    if (!run->movedOn && run->serial == m_turnSerial) {
        const QString label = pa->sqlContext;
        if (!ok) {
            noteToolOutcome(run->sig, true,
                            pa->name + QStringLiteral(" (") + label + QStringLiteral(") — ")
                                + real.errorKind + QStringLiteral(": ") + outcomeEn);
            m_turnToolActions.append(pa->name + QStringLiteral(" (") + label
                                     + QStringLiteral(") — failed: ") + real.errorKind);
        } else {
            noteToolOutcome(run->sig, false, QString());
            m_turnToolActions.append(pa->name + QStringLiteral(" (") + label
                                     + QStringLiteral(") — query executed"));
        }
        QJsonObject payload;
        payload["id"] = pa->id;
        payload["name"] = pa->name;
        payload["args"] = pa->args;
        payload["content"] = real.content;
        m_pendingToolResults.append(payload);
        refreshMutationCards();  // the next change in the queue runs now
        maybeResumeAfterApprovals();
        if (!turnActive()) settleStopButton();
        return;
    }
    refreshMutationCards();

    // Its turn was left meanwhile: the conversation learns the outcome.
    // The conversation gets it in English (it is sent to the model); the
    // status line and a notice show it translated.
    const bool notStarted = real.errorKind == QLatin1String("not_started");
    const QString sqlShort = shortSqlForNote(pa->sql);
    LateNote note;
    if (m_closingChanges && notStarted) {
        note.en = QStringLiteral("An approved statement was not run: Notepatra was closing before it "
                                 "started (%1). Nothing was changed.").arg(sqlShort);
        note.shown = tr("An approved statement was not run: Notepatra was closing before it started "
                        "(%1). Nothing was changed.").arg(sqlShort);
    } else if (m_closingChanges && real.errorKind == QLatin1String("unknown_at_quit")) {
        note.en = QStringLiteral("An approved statement was still running when Notepatra closed (%1); "
                                 "its outcome is not known.").arg(sqlShort);
        note.shown = tr("An approved statement was still running when Notepatra closed (%1); its "
                        "outcome is not known.").arg(sqlShort);
    } else if (notStarted) {
        note.en = QStringLiteral("An approved statement from an earlier step was not run: Stop came "
                                 "before it started (%1). Nothing was changed.").arg(sqlShort);
        note.shown = tr("An approved statement from an earlier step was not run: Stop came before it "
                        "started (%1). Nothing was changed.").arg(sqlShort);
    } else {
        note.en = QStringLiteral("An approved statement from an earlier step finished after you moved "
                                 "on: %1 : %2.").arg(sqlShort, outcomeEn);
        note.shown = tr("An approved statement from an earlier step finished after you moved on: "
                        "%1 : %2.").arg(sqlShort, outcome);
    }
    // Another mode's conversation: the status line does not show its outcome
    // here; that conversation does.
    setStatus(run->conversation == &activeMessages()
                  ? note.shown
                  : tr("An approved change of a conversation in another mode has ended; its "
                       "outcome is shown there."),
              !ok);
    // Its conversation was cleared: a notice in that conversation's chat.
    if (!recordLateOutcome(run, note)) addLateNotice(run, note.shown);
    // No request in flight: Stop is on only while another change can be stopped.
    if (!m_inAssistantBubble && m_heldSendKey.isEmpty() && !m_inDbQueryLoop) settleStopButton();
}

// Late notes held back while their turn was being answered again.
void AIPanel::flushLateOutcomes() {
    const auto held = m_heldLateNotes;
    m_heldLateNotes.clear();
    for (const auto &h : held)
        if (!recordLateOutcome(h.first, h.second)) addLateNotice(h.first, h.second.shown);
}

// Kept across re-renders until the next Clear of that conversation; drawn at
// once when it is shown and no reply streams (else with the next re-render).
void AIPanel::addLateNotice(const QSharedPointer<ApprovedMutation> &run, const QString &shown) {
    const void *key = run && run->conversation ? run->conversation : &activeMessages();
    m_lateNotices.append(qMakePair(key, shown));
    if (key == &activeMessages() && m_chatLayout && !m_inAssistantBubble) renderContextNotice(shown);
}

bool AIPanel::recordLateOutcome(const QSharedPointer<ApprovedMutation> &run, const LateNote &note) {
    QVector<ChatMessage> *h = run->history;
    if (!h) return false;
    // Find the turn's user message again (later turns may have been added).
    int u = -1;
    if (run->userIndex >= 0 && run->userIndex < h->size()
            && h->at(run->userIndex).role == ChatMessage::User
            && h->at(run->userIndex).text == run->userText)
        u = run->userIndex;
    for (int i = h->size() - 1; u < 0 && i >= 0; --i)
        if (h->at(i).role == ChatMessage::User && h->at(i).text == run->userText) u = i;
    if (u < 0) return false;
    // The turn's reply (the last assistant message before the next user
    // message) gets the note; a turn with no reply text gets one, so the
    // roles still alternate and the next request carries it as the
    // assistant's own words.
    int next = u + 1;
    while (next < h->size() && h->at(next).role != ChatMessage::User) ++next;
    int reply = -1;
    for (int i = next - 1; i > u; --i)
        if (h->at(i).role == ChatMessage::Assistant) { reply = i; break; }
    if (reply < 0 && m_inAssistantBubble && h == m_turnMessages && u == m_turnUserIndex) {
        // That turn is being answered again (Retry): the note joins its
        // reply when it ends, never as a second assistant message.
        m_heldLateNotes.append(qMakePair(run, note));
        return true;
    }
    if (reply >= 0) {
        (*h)[reply].text += QStringLiteral("\n\n") + note.en;
    } else {
        ChatMessage m;
        m.role = ChatMessage::Assistant;
        m.text = note.en;
        h->insert(next, m);
        if (m_turnMessages == h && m_turnUserIndex >= next) ++m_turnUserIndex;
        for (const auto &other : m_runningMutations)
            if (other && other->history == h && other->userIndex >= next) ++other->userIndex;
    }
    saveChatHistoryNow();
    // Shown at once, unless the card already shows the outcome or a reply is
    // streaming into the chat (then the next re-render shows it).
    if (h == &activeMessages() && m_chatLayout && !m_inAssistantBubble && !run->pa->statusLbl)
        renderTranscript();
    return true;
}

// v0.1.112 — single bookkeeping point for one executed tool outcome. On
// failure it advances the repeat guard's consecutive-identical streak and,
// exactly when the 2nd identical failure lands, arms the one-time system
// nudge that rides out with the next tool-result flush. On success it
// resets the streak (the calls are no longer consecutive failures).
void AIPanel::noteToolOutcome(const QString &sig, bool isError,
                              const QString &errorText, const QString &resultContent) {
    if (!isError) {
        if (resultContent.isEmpty()) m_repeatGuard.recordSuccess();
        else m_repeatGuard.recordSuccessResult(sig, resultContent);
        return;
    }
    m_lastToolErrorText = errorText;
    if (m_repeatGuard.recordFailure(sig) == AgentRepeatGuard::Note::NudgeOnce)
        m_pendingSystemNudge = AgentRepeatGuard::repeatedFailureNudge(
            toolSurface(), sig.startsWith(QLatin1String(AgentCommand::kToolName) + QLatin1Char('\n')));
}

AgentRepeatGuard::Surface AIPanel::toolSurface() const {
    if (m_dataMode && m_dataMode->isChecked()) return AgentRepeatGuard::Surface::Data;
    const bool coding = m_codingMode && m_codingMode->isChecked();
    if (coding && (m_chatModeSegment == ChatModeSegment::Compose
                   || m_chatModeSegment == ChatModeSegment::Agent))
        return AgentRepeatGuard::Surface::CodingWrite;
    return AgentRepeatGuard::Surface::CodingReadOnly;
}

// v0.1.112 — force-finalize. A turn that executed tool calls must never end
// as a silent empty assistant reply (perseverating models burn the budget
// then emit nothing). If the model's accumulated text is empty, synthesize
// a summary from the last tool error / per-turn action log and stream it
// into the bubble so endAssistantBubble() persists + renders it.
void AIPanel::forceFinalizeEmptyToolTurn() {
    if (m_toolCallsTotal <= 0) return;                       // no tool activity
    if (!m_currentAssistantText.trimmed().isEmpty()) return; // model said something
    const QString forced = AgentRepeatGuard::forcedFinalText(
        m_lastToolErrorText, m_turnToolActions);
    if (!forced.isEmpty()) streamIntoAssistantBubble(forced);
}

// The round's stream ended and its tool calls (if any) have run.
void AIPanel::onRoundStreamEnded(const QString &response) {
    m_lastResponse = response;
    // v0.1.111 — if Agent write-approval cards are still awaiting the
    // user, DON'T flush or finalise: the turn is paused on the user, not
    // the model. The card's button (maybeResumeAfterApprovals) flushes
    // once the last approval resolves. Leave the bubble in its streaming
    // state ("agent paused, awaiting you").
    if (m_pendingWriteApprovals > 0 || mutationsOfThisTurn() > 0) {
        m_streamFinishedAwaitingApproval = true;
        // Stop stays available while an approved change runs: it ends the
        // turn (and interrupts an engine that can be interrupted).
        settleStopButton();
        return;
    }
    // v0.1.35 — agent loop: if any tool calls landed during this
    // stream, flush them back to the model BEFORE finalising the
    // bubble. flushPendingToolResults handles the round-trip and
    // re-opens the assistant bubble for the next response chunk.
    if (m_toolsActiveThisTurn && !m_pendingToolResults.isEmpty()
        && !m_finalAnswerRound) {
        flushPendingToolResults();
        return;
    }
    // The final tool-less round ends the turn whatever the model sent.
    m_pendingToolResults = QJsonArray();
    // v0.1.112 — never end a tool-active turn with an empty reply:
    // surface the last tool error / action log instead.
    forceFinalizeEmptyToolTurn();
    m_toolsActiveThisTurn = false;
    m_toolCallsThisTurn = 0;
    m_toolCallsTotal = 0;
    m_toolRoundsThisTurn = 0;
    m_finalAnswerRound = false;
    m_turnWriteApprovalFile = false;  // re-arm the file-write gate each new turn
    settleStopButton();
    endAssistantBubble();
}

void AIPanel::queueToolCall(const QString &id, const QString &name,
                            const QJsonObject &args) {
    m_queuedToolCalls.append(QueuedToolCall{id, name, args, m_turnSerial});
    QMetaObject::invokeMethod(this, &AIPanel::runQueuedToolCalls, Qt::QueuedConnection);
}

bool AIPanel::roundToolsBusy() const {
    if (m_toolExecRunning && m_toolExecSerial == m_turnSerial) return true;
    for (const QueuedToolCall &c : m_queuedToolCalls)
        if (c.serial == m_turnSerial) return true;
    return false;
}

// Runs the recorded calls in arrival order, from the event loop. A call may
// wait (query_sql / csv_query) in a local event loop; calls recorded during
// that wait are picked up by this same drain. Then the held stream end, if
// it is the current turn's, continues or ends the round.
void AIPanel::runQueuedToolCalls() {
    if (m_toolExecRunning) return;  // the drain below picks new calls up
    m_toolExecRunning = true;
    const QPointer<AIPanel> self(this);
    while (!m_queuedToolCalls.isEmpty()) {
        const QueuedToolCall c = m_queuedToolCalls.takeFirst();
        if (c.serial != m_turnSerial) continue;  // its turn was stopped or replaced
        m_toolExecSerial = c.serial;
        handleToolCall(c.id, c.name, c.args);
        if (!self) return;  // the panel was deleted while a call waited
    }
    m_toolExecRunning = false;
    if (!m_streamEndPending) return;
    m_streamEndPending = false;
    const QString text = m_streamEndText;
    m_streamEndText.clear();
    if (m_streamEndSerial == m_turnSerial) onRoundStreamEnded(text);
}

void AIPanel::abandonTurnWork() {
    markMutationsMovedOn(false);
    // A project command belongs to its turn: leaving the turn (Stop, a new
    // question, Clear, a switch, an error) stops it and all it started.
    stopRunningCommands(QStringLiteral("turn-ended"));
    m_commandsThisTurn = 0;
    m_roundBreakPending = false;
    ++m_turnSerial;
    m_queuedToolCalls.clear();
    m_streamEndPending = false;
    m_streamEndText.clear();
    if (m_dbWaitLoop) m_dbWaitLoop->quit();
}

void AIPanel::flushPendingToolResults() {
    if (m_pendingToolResults.isEmpty()) return;
    if (!m_ollama) {  // hardening: guard m_ollama (continueWithToolResults would deref a null nam)
        m_pendingToolResults = QJsonArray();
        appendErrorBubble(tr("AI client unavailable — tool-call results dropped."));
        return;
    }

    // The backend, server or model changed since the turn began: its
    // results go nowhere (never to another server), and the turn ends.
    if (!m_turnClientKey.isEmpty() && m_ollama->capsKey(m_ollama->model()) != m_turnClientKey) {
        endTurnNow(QStringLiteral("backend-switched"));
        setStatus(tr("The turn ended: the backend or model changed while it ran."), true);
        return;
    }

    const QJsonArray batch = m_pendingToolResults;
    m_pendingToolResults = QJsonArray();
    // A request goes out (also the continuation after an approval card):
    // Stop can end it.
    if (m_stopBtn) m_stopBtn->setEnabled(true);

    // v0.1.112 — one-shot perseveration nudge: armed by noteToolOutcome on
    // the 2nd identical failure, delivered as a role:system note appended
    // AFTER this batch's tool results, then cleared.
    const QString nudge = m_pendingSystemNudge;
    m_pendingSystemNudge.clear();

    // Every turn ends: once the call budget or the round cap is used up, this
    // round trip is the final one. It carries no tools and a note asking for
    // the answer from what was gathered; its reply ends the turn.
    ++m_toolRoundsThisTurn;
    if (AgentTurnBudget::exhausted(m_toolCallsTotal, m_toolRoundsThisTurn)) {
        m_finalAnswerRound = true;
        QString note = AgentTurnBudget::finalAnswerNote(m_toolCallsTotal, m_toolRoundsThisTurn);
        if (!nudge.isEmpty()) note = nudge + QStringLiteral("\n\n") + note;
        m_roundBreakPending = true;
        m_ollama->continueWithToolResults(batch, m_lastSystemPromptForTools, m_lastToolsArray,
                                          note, /*offerTools=*/false);
        return;
    }

    // Continue the conversation: feed the tool results back, the model
    // will keep streaming text or call more tools.
    m_roundBreakPending = true;
    m_ollama->continueWithToolResults(batch, m_lastSystemPromptForTools,
                                      m_lastToolsArray, nudge);
    // The streaming-bubble flow continues into the same body — token
    // streaming will resume in the existing card.
}

// ─── File attachment ──────────────────────────────────────────────────
//
// Open a file picker, accept ANY file (image, PDF, DOCX, PPTX, code, text).
// Stash the path + a kind hint. The actual content extraction happens at
// send time so the user can attach a file, type a message, then hit Send.
void AIPanel::attachFile() {
    QString path = QFileDialog::getOpenFileName(this,
        tr("Attach file as context"),
        QDir::homePath(),
        //: File-dialog filters: translate the names only, keep every (*.ext) pattern and ;; unchanged
        tr("All files (*);;"
        "Images (*.png *.jpg *.jpeg *.webp *.gif *.bmp);;"
        "Documents (*.pdf *.docx *.pptx *.xlsx *.odt);;"
        "Text (*.txt *.md *.json *.yaml *.toml *.csv *.xml *.html *.css);;"
        "Code (*.py *.js *.ts *.cpp *.h *.c *.rs *.go *.java *.sql *.sh)"));
    if (path.isEmpty()) return;

    QFileInfo fi(path);
    QString ext = fi.suffix().toLower();
    QString kind;
    static const QStringList imageExts = {"png", "jpg", "jpeg", "webp", "gif", "bmp"};
    if (imageExts.contains(ext)) {
        kind = "image";
    } else if (ext == "pdf") {
        kind = "pdf";
    } else if (ext == "docx" || ext == "doc") {
        kind = "docx";
    } else if (ext == "pptx" || ext == "ppt") {
        kind = "pptx";
    } else if (ext == "xlsx" || ext == "xls") {
        kind = "xlsx";
    } else {
        kind = "text";
    }

    m_pendingFilePath = path;
    m_pendingFileKind = kind;

    // Show a chip above the input bar with the file name + kind + a remove [×]
    QString name = fi.fileName();
    qint64 sizeKb = fi.size() / 1024;
    QString icon = "[file]";
    if (kind == "image") icon = "[img]";
    else if (kind == "pdf") icon = "[pdf]";
    else if (kind == "docx") icon = "[doc]";
    else if (kind == "pptx") icon = "[ppt]";
    else if (kind == "xlsx") icon = "[xls]";

    if (m_attachmentChip) {  // hardening: guard m_attachmentChip
        //: %1 = file-type badge such as [pdf], %2 = file name, %3 = size in KB
        m_attachmentChip->setText(tr("%1 %2 (%3 KB) — will be included as context. Click chip to remove.")
                                  .arg(icon).arg(name).arg(sizeKb));
        m_attachmentChip->setVisible(true);
        m_attachmentChip->setFixedHeight(24);
        m_attachmentChip->installEventFilter(this);  // catch click → clear
    }

    //: %2 = attachment kind keyword (image, pdf, docx, pptx, xlsx, text)
    setStatus(tr("✓ Attached: %1 (%2)").arg(name).arg(kind), false);
}

// v0.1.67 — un-check the ⛶ expand button so its toggled(false) connect
// fires fullscreenToggled(false) — same path the user takes when they
// click the button themselves. MainWindow's existing handler restores
// the splitter sizes + sibling visibility.
//
// v0.1.69 — Coding Mode and Data Mode auto-fullscreen the dock by
// emitting fullscreenToggled(true) DIRECTLY from the mode-toggle slot
// (see the m_codingMode / m_dataMode connect blocks above) without
// setting m_aiExpandBtn->setChecked(true). The expand button is also
// hidden in those modes (see applyMode ~line 1031), so the user has
// no way to un-fullscreen it themselves. Before this fix, clicking
// a tool button (Project Search, Terminal, JSON, etc.) while in
// Coding/Data mode added the tool tab but left m_tabs hidden behind
// the squashed splitter — the app looked frozen. The reproducer is
// test_ai_fullscreen_exit S5/S6.
//
// Fix: if the button isn't checked but we may still be in the
// auto-fullscreened state (only the parent MainWindow knows for sure
// via m_aiSavedSiblingVisibility), emit fullscreenToggled(false)
// directly. MainWindow's handler is idempotent — if there's no saved
// state to restore, the off-branch is a no-op.
void AIPanel::forceExitFullscreen() {
    if (!m_aiExpandBtn) return;
    if (m_aiExpandBtn->isChecked()) {
        m_aiExpandBtn->setChecked(false);
    } else {
        emit fullscreenToggled(false);
    }
}

// v0.1.115 (item 2b) — move keyboard focus into the chat input. The host makes
// the dock visible first; here we just raise + focus the prompt field and put
// the cursor at the end so the user can start typing immediately.
void AIPanel::focusInput() {
    if (!m_customInput) return;
    m_customInput->setFocus(Qt::ShortcutFocusReason);
    QTextCursor c = m_customInput->textCursor();
    c.movePosition(QTextCursor::End);
    m_customInput->setTextCursor(c);
}

// v0.1.70 — see header doc. Force Chat mode whenever the dock is freshly
// opened from hidden. Sets m_chatMode checked, which fires its toggled
// signal and runs applyModeWithCancel — the same path the user takes
// clicking the Chat button themselves.
void AIPanel::refreshModeHeader() {
    if (!m_headerLabel) return;
    const AiPalette p = aiPalette();
    const bool coding  = m_codingMode && m_codingMode->isChecked();
    const bool data    = m_dataMode   && m_dataMode->isChecked();
    const bool agent   = coding && m_agentSegBtn   && m_agentSegBtn->isChecked();
    const bool compose = coding && m_composeSegBtn && m_composeSegBtn->isChecked();

    // Plain-ASCII glyphs + middot only (no emoji → no Linux tofu). Accent
    // colours are hardcoded on purpose — the same theme-independent pattern the
    // teal/orange header already used; a saturated red reads on every chrome.
    QString text, fg, rule, tip;
    if (coding && agent) {
        text = tr("  AI  ·  CODING  ·  AGENT");
        fg = rule = QStringLiteral("#E5534B");   // red — autonomous writes hit disk
        tip = tr("Agent mode — the AI writes files directly to disk.");
    } else if (coding && compose) {
        text = tr("  AI  ·  CODING  ·  COMPOSE");
        fg = rule = QStringLiteral("#4EC9B0");    // teal — review before any write
        tip = tr("Compose mode — edits are proposed for your review before any write.");
    } else if (coding) {
        text = tr("  AI  ·  CODING  ·  ASK");
        fg = rule = QStringLiteral("#4EC9B0");
        tip = tr("Ask mode — read-only. Reads files on demand; no file edits.");
    } else if (data) {
        text = tr("  AI  ·  DATA");
        fg = rule = QStringLiteral("#FF9F43");
        tip = tr("Data analyst — queries your CSV files / database connections.");
    } else {
        text = QStringLiteral("  AI");
        fg   = p.headerFg;
        rule = QStringLiteral("transparent");
        tip  = tr("Chat — plain conversation; no file tools.");
    }
    m_headerLabel->setText(text);
    m_headerLabel->setToolTip(tip);
    m_headerLabel->setStyleSheet(QString(
        "font-weight: 600; background: %1; color: %2; "
        "padding: 6px 10px; letter-spacing: 1px; font-size: 11px;"
        "border-bottom: 2px solid %3;")
        .arg(p.chromeBg, fg, rule));
}

void AIPanel::onThemeChanged() {
    // The bubble HTML (user / assistant / error cards) embeds per-theme
    // colours inline; renderTranscript() rebuilds every bubble by
    // calling aiPalette() fresh, which is the cheapest way to swap
    // themes on a live chat. Do that first so the chat view flips,
    // then restyle the persistent chrome widgets (header label + chat
    // area + inputs that live for the lifetime of the widget).
    const AiPalette pal = aiPalette();

    // v0.1.110 — re-render the mode/segment-aware header so a theme switch
    // keeps "AI · CODING · AGENT" (and its accent) instead of resetting to a
    // plain "AI". refreshModeHeader() re-reads the fresh palette itself.
    refreshModeHeader();

    // v0.1.111 — re-style the context chip + its label with the fresh palette
    // (their stylesheets were captured at build time → would keep stale-theme
    // colours otherwise). Theme parity for the transparency strip.
    if (m_contextChip) {
        m_contextChip->setStyleSheet(QString(
            "QPushButton{background:%1; color:%2; border:1px solid %3; border-radius:10px; "
            "padding:2px 10px; font-size:11px; text-align:left;} "
            "QPushButton:hover{border-color:%4;}")
            .arg(pal.chromeBg, pal.headerFg, pal.inputBorder, pal.accent));
    }
    if (m_contextChipRow) {
        if (auto *lbl = m_contextChipRow->findChild<QLabel *>())
            lbl->setStyleSheet(QString("color:%1; background:transparent; font-size:11px;")
                                   .arg(pal.muted));
    }
    refreshContextChips();

    if (m_chatArea) {
        // Match the original ctor stylesheet for the chat scroll area so
        // the background + scroll-bar handles pick up the new theme.
        m_chatArea->setStyleSheet(QString(
            "QScrollArea { background: %1; border: none; } "
            "QScrollBar:vertical { background: %1; width: 10px; } "
            "QScrollBar::handle:vertical { background: %2; border-radius: 5px; "
            "min-height: 30px; margin: 2px; } "
            "QScrollBar::handle:vertical:hover { background: %3; } "
            "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }")
            .arg(pal.chatBg, pal.inputBorder, pal.muted));
    }
    if (m_chatContent) {
        m_chatContent->setStyleSheet(QString("background: %1;").arg(pal.chatBg));
    }
    if (m_customInput) {
        m_customInput->setStyleSheet(QString(
            "QPlainTextEdit { background: %1; color: %2; border: 1px solid %3; "
            "border-radius: 6px; padding: 8px 10px; font-size: 13px; "
            "selection-background-color: %4; selection-color: #FFFFFF; } "
            "QPlainTextEdit:focus { border-color: %5; }")
            .arg(pal.inputBg, pal.inputText, pal.inputBorder,
                 pal.accent, pal.inputFocus));
    }

    // Re-render the chat — this is the heavy lifter. aiPalette() is
    // consulted once at the top of renderTranscript() and all bubble /
    // error / assistant cards are rebuilt with the new colours.
    renderTranscript();
    update();
}

// ═══════════════════════════════════════════════════════════════════════
// v0.1.39 — persistent chat history (per-workspace JSON).
// v0.1.67 — schema bumped to version 2; three independent conversations.
//
// Path:    ~/.config/notepatra/chat-history/<sha1-of-workspace>.json
// Schema (v2): { "version": 2, "workspace": "<absPath>",
//                "chat":   [{role, text, model?, promptTokens?, evalTokens?, elapsedMs?}, ...],
//                "coding": [...],
//                "data":   [...] }
// Schema (v1, migration): flat top-level array of messages → loaded into
//          m_chatMessages; coding/data start empty.
// Limit:   1 MB on disk per workspace; older messages roll off the
//          front of each vector if the next save would exceed.
//
// Only User / Assistant / Error roles are persisted — transient tool-
// call cards (rendered inline by handleToolCall) aren't part of the
// vectors and aren't saved. Saves are debounced 2s for streaming chunk
// flurries, with saveChatHistoryNow() at key transitions (user submit,
// stream end, mode switch).
// ═══════════════════════════════════════════════════════════════════════

void AIPanel::updateChatHistoryPath() {
    if (m_workspaceRoot.isEmpty()) {
        m_chatHistoryPath.clear();
        return;
    }
    const QString configDir =
        QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation);
    if (configDir.isEmpty()) {
        m_chatHistoryPath.clear();
        return;
    }
    const QString historyDir = configDir + "/chat-history";
    QDir().mkpath(historyDir);
    const QByteArray hash = QCryptographicHash::hash(
        m_workspaceRoot.toUtf8(), QCryptographicHash::Sha1).toHex();
    m_chatHistoryPath = historyDir + "/" + QString::fromLatin1(hash) + ".json";

    // v0.1.125 migration — adopt history stranded under sha1($HOME).
    //
    // Until this release the workspace root silently fell back to the file
    // tree's display folder, which defaults to the home directory. So for every
    // user who never opened a folder, their entire conversation history was
    // written under sha1($HOME). Now that the root is derived correctly, that
    // file is unreachable and the AI panel looks like it forgot everything.
    //
    // Adopt it ONCE, and only when the new location does not already exist, so
    // this can never overwrite a real conversation. Copy rather than move: if
    // anything here is wrong the original is still on disk, and a stale extra
    // file costs the user nothing while a deleted one costs them their history.
    if (QFileInfo::exists(m_chatHistoryPath)) return;

    const QString homeRoot = QDir::homePath();
    if (m_workspaceRoot == homeRoot) return;  // already the legacy key

    const QByteArray legacyHash = QCryptographicHash::hash(
        homeRoot.toUtf8(), QCryptographicHash::Sha1).toHex();
    const QString legacyPath =
        historyDir + "/" + QString::fromLatin1(legacyHash) + ".json";
    if (!QFileInfo::exists(legacyPath)) return;

    if (QFile::copy(legacyPath, m_chatHistoryPath)) {
        qInfo("chat history: adopted pre-v0.1.125 history from %s",
              qUtf8Printable(QFileInfo(legacyPath).fileName()));
    }
}

void AIPanel::scheduleChatSave() {
    if (m_chatHistoryPath.isEmpty()) return;  // no workspace open → no persistence
    if (!m_chatSaveTimer) {
        m_chatSaveTimer = new QTimer(this);
        m_chatSaveTimer->setSingleShot(true);
        m_chatSaveTimer->setInterval(2000);
        connect(m_chatSaveTimer, &QTimer::timeout, this, &AIPanel::saveChatHistory);
    }
    m_chatSaveTimer->start();
}

// v0.1.67 — synchronous save. Cancels the pending debounce timer and
// writes immediately. Called at every key transition (user submit,
// stream end, mode switch, Reset) so we never lose more than the
// current streaming chunk on a crash. The 2 s debounce stays as a
// backstop for the streaming chunk flurry.
void AIPanel::saveChatHistoryNow() {
    if (m_chatSaveTimer) m_chatSaveTimer->stop();
    saveChatHistory();
}

// v0.1.67 — return the conversation vector for the currently selected
// mode. The three QAbstractButton pointers may all be null in tests
// that construct an AIPanel before its constructor wires the toggle
// row; treat that as Chat mode (the v0.1.66 default).
QVector<AIPanel::ChatMessage> &AIPanel::activeMessages() {
    if (m_codingMode && m_codingMode->isChecked()) return m_codingMessages;
    if (m_dataMode   && m_dataMode->isChecked())   return m_dataMessages;
    return m_chatMessages;
}
const QVector<AIPanel::ChatMessage> &AIPanel::activeMessages() const {
    if (m_codingMode && m_codingMode->isChecked()) return m_codingMessages;
    if (m_dataMode   && m_dataMode->isChecked())   return m_dataMessages;
    return m_chatMessages;
}

// v0.1.67 — helpers for (de)serialising one ChatMessage vector. Pulled
// out of saveChatHistory / loadChatHistory so the three-vector body
// stays uncluttered.
namespace {
QJsonArray chatVectorToJson(const QVector<AIPanel::ChatMessage> &vec) {
    QJsonArray arr;
    for (const AIPanel::ChatMessage &m : vec) {
        QJsonObject o;
        const char *roleStr = "user";
        if (m.role == AIPanel::ChatMessage::Assistant) roleStr = "assistant";
        else if (m.role == AIPanel::ChatMessage::Error) roleStr = "error";
        o["role"] = QString::fromLatin1(roleStr);
        o["text"] = m.text;
        if (!m.displayText.isEmpty()) o["displayText"] = m.displayText;
        if (!m.model.isEmpty())   o["model"]        = m.model;
        if (m.promptTokens >= 0)  o["promptTokens"] = m.promptTokens;
        if (m.evalTokens >= 0)    o["evalTokens"]   = m.evalTokens;
        if (m.elapsedMs >= 0)     o["elapsedMs"]    = m.elapsedMs;
        arr.append(o);
    }
    return arr;
}
void chatVectorFromJson(const QJsonArray &arr,
                        QVector<AIPanel::ChatMessage> &out) {
    out.clear();
    out.reserve(arr.size());
    for (const QJsonValue &v : arr) {
        if (!v.isObject()) continue;
        const QJsonObject o = v.toObject();
        AIPanel::ChatMessage m;
        const QString role = o.value("role").toString();
        if      (role == "assistant") m.role = AIPanel::ChatMessage::Assistant;
        else if (role == "error")     m.role = AIPanel::ChatMessage::Error;
        else                          m.role = AIPanel::ChatMessage::User;
        m.text         = o.value("text").toString();
        m.displayText  = o.value("displayText").toString();
        m.model        = o.value("model").toString();
        m.promptTokens = o.value("promptTokens").toInt(-1);
        m.evalTokens   = o.value("evalTokens").toInt(-1);
        m.elapsedMs    = static_cast<qint64>(o.value("elapsedMs").toDouble(-1));
        out.push_back(m);
    }
}
}  // namespace

void AIPanel::saveChatHistory() {
    if (m_chatHistoryPath.isEmpty()) return;

    QJsonObject root;
    root["version"]   = 2;     // v0.1.67 — three independent conversations
    root["workspace"] = m_workspaceRoot;
    root["chat"]      = chatVectorToJson(m_chatMessages);
    root["coding"]    = chatVectorToJson(m_codingMessages);
    root["data"]      = chatVectorToJson(m_dataMessages);

    QByteArray bytes = QJsonDocument(root).toJson(QJsonDocument::Compact);

    // Roll-off oldest messages until under the 1 MB cap. We rotate
    // through chat → coding → data so heavy use of one mode doesn't
    // starve the other two.
    constexpr int kMaxBytes = 1 * 1024 * 1024;
    int rot = 0;
    while (bytes.size() > kMaxBytes) {
        QJsonArray arr;
        const char *key = nullptr;
        switch (rot % 3) {
        case 0: key = "chat";   arr = root.value("chat").toArray();   break;
        case 1: key = "coding"; arr = root.value("coding").toArray(); break;
        case 2: key = "data";   arr = root.value("data").toArray();   break;
        }
        if (arr.isEmpty()) {
            // If the next victim vector is already empty, try the next
            // one. If all three are empty but the bytes are still over
            // budget (impossible in practice — overhead is ~100 B), bail.
            if (root.value("chat").toArray().isEmpty()
                && root.value("coding").toArray().isEmpty()
                && root.value("data").toArray().isEmpty()) break;
            ++rot;
            continue;
        }
        arr.removeFirst();
        root[QString::fromLatin1(key)] = arr;
        ++rot;
        bytes = QJsonDocument(root).toJson(QJsonDocument::Compact);
    }

    // Atomic write: a uniquely named temp beside the history file, fsynced
    // and renamed over it, so a kill mid-save never leaves a half-written
    // history. The temp is created exclusively (a symlink planted at the old
    // fixed `<history>.tmp` name is never followed) and the rename replaces a
    // symlink at the history's own name rather than writing through it. On
    // any failure the previous history file is left intact.
    QString writeErr;
    if (!NpAtomic::writeFileNoFollow(m_chatHistoryPath, bytes, &writeErr))
        qWarning("[ai] chat history not saved: %s", qPrintable(writeErr));
}

void AIPanel::loadChatHistory() {
    // Reset all three vectors up front so a partial / unreadable file
    // doesn't leave stale data in the panel.
    m_chatMessages.clear();
    m_codingMessages.clear();
    m_dataMessages.clear();

    if (m_chatHistoryPath.isEmpty()) return;
    QFile f(m_chatHistoryPath);
    if (!f.open(QIODevice::ReadOnly)) return;
    const QByteArray bytes = f.readAll();
    f.close();

    QJsonParseError err{};
    const QJsonDocument doc = QJsonDocument::fromJson(bytes, &err);
    if (err.error != QJsonParseError::NoError) return;

    // v0.1.67 — migration path. Pre-v0.1.67 files stored a flat array at
    // the top level (or a {version:1, messages:[...]} object). v0.1.67
    // files use {version:2, chat:[...], coding:[...], data:[...]}.
    //
    //   - Top-level array → v0.0 single-vector dump (shouldn't actually
    //     exist in the wild — v0.1.39+ wrote {version:1, messages:[]} —
    //     but cheap to handle and matches the spec ask). Treated as
    //     chat.
    //   - {version:1, messages:[...]} → v0.1.39-v0.1.66 single-mode
    //     history. Migrate to m_chatMessages; coding+data start empty.
    //   - {version:2, chat:[...], coding:[...], data:[...]} → v0.1.67+
    //     three-mode history. Split into the three vectors verbatim.
    if (doc.isArray()) {
        // v0.0 migration: flat-array dump → chat vector.
        chatVectorFromJson(doc.array(), m_chatMessages);
        return;
    }
    if (!doc.isObject()) return;
    const QJsonObject root = doc.object();
    const int version = root.value("version").toInt(1);

    if (version >= 2) {
        chatVectorFromJson(root.value("chat").toArray(),   m_chatMessages);
        chatVectorFromJson(root.value("coding").toArray(), m_codingMessages);
        chatVectorFromJson(root.value("data").toArray(),   m_dataMessages);
    } else {
        // v1 migration: single "messages" array → chat vector; the
        // coding/data vectors stay empty since pre-v0.1.67 didn't
        // partition by mode.
        chatVectorFromJson(root.value("messages").toArray(), m_chatMessages);
    }
}

// ─── Guided AI Settings dialog ──────────────────────────────────────────
//
// Two provider sections (OpenRouter, OpenAI), each with a numbered
// step-by-step layout:
//
//   1. Get your key →  hyperlink to provider's keys page
//   2. Paste it here  →  password-masked QLineEdit
//   3. Test / Save / Forget buttons + inline status label
//
// The dialog can save both keys at once — no need to switch backends to
// configure them, no shared aiApiKey field that gets clobbered.
//
// Keys are validated by hitting the provider's /v1/models endpoint with
// a fresh QNetworkAccessManager (we don't reuse m_ollama here because
// that would disrupt the panel's current backend state mid-test). If
// the request returns 200 the key is saved; on 401/403 we tell the user
// the key was rejected without persisting it.
#include <QDialog>
#include <QGroupBox>
#include <QFormLayout>
#include <QGridLayout>
#include <QDialogButtonBox>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>

namespace {

// One per-provider section inside the AI Settings dialog. Self-contained
// so the dialog body is just two of these stacked vertically.
class ProviderSection : public QGroupBox {
public:
    enum Provider { OpenRouter, OpenAI, OllamaCloud, AzureOpenAI };
    ProviderSection(Provider provider, QWidget *parent)
        : QGroupBox(parent), m_provider(provider) {
        QString title, keysUrl, prefix, hint;
        switch (provider) {
        case OpenRouter:
            title   = QCoreApplication::translate("AIPanel", "OpenRouter  ·  recommended for variety");
            keysUrl = "https://openrouter.ai/keys";
            prefix  = "sk-or-v1-…";
            hint    = QCoreApplication::translate("AIPanel", "367+ models — Claude, GPT, Gemini, DeepSeek, Llama, Qwen — one key");
            break;
        case OpenAI:
            title   = "OpenAI";
            keysUrl = "https://platform.openai.com/api-keys";
            prefix  = "sk-…";
            hint    = QCoreApplication::translate("AIPanel", "Direct OpenAI access — GPT-4o, GPT-5, o-series reasoning");
            break;
        case OllamaCloud:
            title   = QCoreApplication::translate("AIPanel", "Ollama Cloud  ·  hosted big models");
            keysUrl = "https://ollama.com/settings/keys";
            prefix  = QCoreApplication::translate("AIPanel", "your Ollama Cloud key");
            hint    = QCoreApplication::translate("AIPanel", "gpt-oss:120b · qwen3-coder:480b · deepseek-v3.1:671b — subscription based");
            break;
        case AzureOpenAI:
            title   = QCoreApplication::translate("AIPanel", "Azure OpenAI  ·  enterprise");
            keysUrl = "https://portal.azure.com";
            prefix  = QCoreApplication::translate("AIPanel", "your Azure OpenAI key");
            hint    = QCoreApplication::translate("AIPanel", "Resource + deployment routing · uses api-key header (not Bearer)");
            break;
        }
        setTitle(title);
        setStyleSheet(
            "QGroupBox { font-weight: 600; font-size: 13px; "
            "  margin-top: 12px; padding-top: 14px; "
            "  border: 1px solid #D4D1C4; border-radius: 6px; }"
            "QGroupBox::title { subcontrol-origin: margin; "
            "  left: 12px; padding: 0 6px; }");

        auto *form = new QVBoxLayout(this);
        form->setContentsMargins(14, 18, 14, 14);
        form->setSpacing(10);

        // Single guidance line — replaces the previous numbered Step 1 / 2 / 3
        // chrome that ate vertical space and competed with the input itself.
        auto *hintLabel = new QLabel(QString("<span style=\"color:#444;\">%1</span>").arg(hint));
        hintLabel->setWordWrap(true);
        hintLabel->setStyleSheet("font-size: 11px;");
        form->addWidget(hintLabel);

        auto *guide = new QLabel(QCoreApplication::translate("AIPanel",
            "Get a key at "
            "<a href=\"%1\" style=\"color:#0B5BAF; text-decoration:none;\"><b>%1</b></a>"
            ", paste it below, then click <b>Test</b> or <b>Save</b>.")
            .arg(keysUrl));
        guide->setOpenExternalLinks(true);
        guide->setTextInteractionFlags(Qt::TextBrowserInteraction);
        guide->setWordWrap(true);
        guide->setStyleSheet("font-size: 11px; color: #666; font-weight: 400;");
        form->addWidget(guide);

        if (provider == OllamaCloud) {
            // Smart UX hint: many users will already have run `ollama signin`
            // and don't need the explicit Bearer key path. Make this obvious.
            auto *signinHint = new QLabel(QCoreApplication::translate("AIPanel",
                "<i style=\"color:#777;\">Already ran "
                "<code style=\"background:#EFEDE3; padding:1px 4px; border-radius:2px;\">"
                "ollama signin</code>? Pick the <b>Ollama</b> backend instead — your local "
                "daemon proxies <code>:cloud</code> models automatically. This section is "
                "for using Ollama Cloud without the local CLI.</i>"));
            signinHint->setWordWrap(true);
            signinHint->setStyleSheet("font-size: 11px; padding: 4px 0;");
            form->addWidget(signinHint);
        }

        if (provider == AzureOpenAI) {
            // Azure has three extra fields beyond the API key: resource
            // name (subdomain of openai.azure.com), deployment name (the
            // user's named deployment of e.g. gpt-4o), and API version.
            auto *grid = new QGridLayout;
            grid->setHorizontalSpacing(8);
            grid->setVerticalSpacing(6);

            const auto &cfg = Config::instance();

            auto *resLabel = new QLabel(QCoreApplication::translate("AIPanel", "Resource name:"));
            m_azureResource = new QLineEdit;
            m_azureResource->setText(cfg.aiAzureResource);
            m_azureResource->setPlaceholderText(QCoreApplication::translate("AIPanel", "e.g. my-org-gpt"));
            auto *resSuffix = new QLabel("<span style=\"color:#888;\">.openai.azure.com</span>");
            resSuffix->setTextFormat(Qt::RichText);
            grid->addWidget(resLabel, 0, 0);
            grid->addWidget(m_azureResource, 0, 1);
            grid->addWidget(resSuffix, 0, 2);

            auto *depLabel = new QLabel(QCoreApplication::translate("AIPanel", "Deployment:"));
            m_azureDeployment = new QLineEdit;
            m_azureDeployment->setText(cfg.aiAzureDeployment);
            m_azureDeployment->setPlaceholderText(QCoreApplication::translate("AIPanel", "e.g. gpt-4o-prod"));
            grid->addWidget(depLabel, 1, 0);
            grid->addWidget(m_azureDeployment, 1, 1, 1, 2);

            auto *verLabel = new QLabel(QCoreApplication::translate("AIPanel", "API version:"));
            m_azureApiVersion = new QLineEdit;
            m_azureApiVersion->setText(cfg.aiAzureApiVersion.isEmpty()
                                        ? QStringLiteral("2024-10-21")
                                        : cfg.aiAzureApiVersion);
            grid->addWidget(verLabel, 2, 0);
            grid->addWidget(m_azureApiVersion, 2, 1);

            for (auto *e : {m_azureResource, m_azureDeployment, m_azureApiVersion}) {
                e->setMinimumHeight(28);
                e->setStyleSheet(QString(
                    "QLineEdit { font-size: 12px; padding: 4px 8px; "
                    "  border: 1px solid #C7C4B7; border-radius: 4px; }"
                    "QLineEdit:focus { border: 1px solid %1; }").arg(npBrandOrange()));
            }

            form->addLayout(grid);
        }

        // Input on its own row — so it gets the full dialog width and never
        // gets squeezed by the buttons next to it.
        m_input = new QLineEdit;
        m_input->setEchoMode(QLineEdit::Password);
        m_input->setPlaceholderText(QCoreApplication::translate("AIPanel", "Paste your %1 key here").arg(prefix));
        m_input->setMinimumHeight(30);
        m_input->setStyleSheet(QString(
            "QLineEdit { font-size: 12px; padding: 5px 10px; "
            "  border: 1px solid #C7C4B7; border-radius: 4px; }"
            "QLineEdit:focus { border: 1px solid %1; }").arg(npBrandOrange()));
        form->addWidget(m_input);

        // Buttons + status on a second row, with the status label taking the
        // remaining space and elide-on-overflow behavior so long error
        // messages from the provider don't blow out the layout.
        auto *actionRow = new QHBoxLayout;
        actionRow->setSpacing(8);

        m_testBtn = new QPushButton(QCoreApplication::translate("AIPanel", "Test", "verb: test the API key"));
        m_testBtn->setToolTip(QCoreApplication::translate("AIPanel", "Send a /v1/models probe with this key without saving it"));
        m_testBtn->setMinimumWidth(72);
        m_testBtn->setMinimumHeight(28);

        m_saveBtn = new QPushButton(QCoreApplication::translate("AIPanel", "Save"));
        m_saveBtn->setToolTip(QCoreApplication::translate("AIPanel", "Validate, then save locally"));
        m_saveBtn->setMinimumWidth(72);
        m_saveBtn->setMinimumHeight(28);
        m_saveBtn->setStyleSheet(QString(
            "QPushButton { background: %1; color: white; border: none; "
            "  border-radius: 4px; font-weight: 600; padding: 0 12px; }"
            "QPushButton:hover { background: #B86A4E; }"
            "QPushButton:disabled { background: #E0DDD2; color: #999; }").arg(npBrandOrange()));

        m_forgetBtn = new QPushButton(QCoreApplication::translate("AIPanel", "Forget"));
        m_forgetBtn->setToolTip(QCoreApplication::translate("AIPanel", "Remove this key from your local config"));
        m_forgetBtn->setMinimumWidth(72);
        m_forgetBtn->setMinimumHeight(28);

        actionRow->addWidget(m_testBtn);
        actionRow->addWidget(m_saveBtn);
        actionRow->addWidget(m_forgetBtn);

        m_status = new QLabel;
        m_status->setMinimumHeight(20);
        m_status->setWordWrap(false);
        m_status->setTextInteractionFlags(Qt::TextSelectableByMouse);
        m_status->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
        m_status->setText(currentKey().isEmpty()
            ? QCoreApplication::translate("AIPanel", "<i style=\"color:#888;\">No key saved yet.</i>")
            : QCoreApplication::translate("AIPanel", "<i style=\"color:#666;\">Saved key: <code>%1</code></i>").arg(maskedSavedKey()));
        m_status->setStyleSheet("font-size: 11px; padding-left: 8px;");
        actionRow->addWidget(m_status, 1);

        form->addLayout(actionRow);

        connect(m_input, &QLineEdit::textChanged, this, [this](const QString &t) {
            m_testBtn->setEnabled(!t.trimmed().isEmpty());
            m_saveBtn->setEnabled(!t.trimmed().isEmpty());
        });
        m_testBtn->setEnabled(false);
        m_saveBtn->setEnabled(false);
        m_forgetBtn->setEnabled(!currentKey().isEmpty());

        connect(m_testBtn,   &QPushButton::clicked, this, [this]() { runValidation(false); });
        connect(m_saveBtn,   &QPushButton::clicked, this, [this]() { runValidation(true); });
        connect(m_forgetBtn, &QPushButton::clicked, this, [this]() { forgetKey(); });
    }

    QString currentKey() const {
        const auto &cfg = Config::instance();
        switch (m_provider) {
        case OpenRouter:  return cfg.aiOpenRouterKey;
        case OpenAI:      return cfg.aiOpenAIKey;
        case OllamaCloud: return cfg.aiOllamaCloudKey;
        case AzureOpenAI: return cfg.aiAzureKey;
        }
        return QString();
    }

    QString maskedSavedKey() const {
        const QString k = currentKey();
        if (k.length() > 12) return k.left(8) + "…" + k.right(4);
        return QString("•").repeated(k.length());
    }

    void writeKey(const QString &k) {
        auto &cfg = Config::instance();
        switch (m_provider) {
        case OpenRouter:  cfg.aiOpenRouterKey  = k; break;
        case OpenAI:      cfg.aiOpenAIKey      = k; break;
        case OllamaCloud: cfg.aiOllamaCloudKey = k; break;
        case AzureOpenAI:
            cfg.aiAzureKey = k;
            // Persist the three extra Azure fields too — they only mean
            // anything in conjunction with the key.
            if (m_azureResource)    cfg.aiAzureResource   = m_azureResource->text().trimmed();
            if (m_azureDeployment)  cfg.aiAzureDeployment = m_azureDeployment->text().trimmed();
            if (m_azureApiVersion)  cfg.aiAzureApiVersion = m_azureApiVersion->text().trimmed();
            break;
        }
        cfg.save();
    }

    void forgetKey() {
        writeKey(QString());
        m_input->clear();
        m_forgetBtn->setEnabled(false);
        m_status->setText(QCoreApplication::translate("AIPanel", "<i>(no key saved)</i>"));
        m_status->setStyleSheet("font-size: 11px; color: #666;");
    }

    // GET /v1/models with the candidate key. If `commitOnSuccess` is true,
    // a 200 response also persists the key to Config; otherwise it's
    // purely a connectivity / authentication probe (Test button).
    void runValidation(bool commitOnSuccess) {
        const QString candidate = m_input->text().trimmed();
        if (candidate.isEmpty()) return;

        m_testBtn->setEnabled(false);
        m_saveBtn->setEnabled(false);
        m_status->setStyleSheet("font-size: 11px; color: #666;");
        m_status->setText(QCoreApplication::translate("AIPanel", "<i>Validating against the provider…</i>"));

        QString endpoint;
        bool azureAuth = false;
        switch (m_provider) {
        case OpenRouter:  endpoint = "https://openrouter.ai/api/v1/models"; break;
        case OpenAI:      endpoint = "https://api.openai.com/v1/models";    break;
        case OllamaCloud: endpoint = "https://ollama.com/v1/models";        break;
        case AzureOpenAI: {
            // Azure validation: list deployments under the configured
            // resource. Requires resource name + API version; deployment
            // name is not used here (it'd narrow to one model).
            const QString resource = m_azureResource
                ? m_azureResource->text().trimmed() : QString();
            const QString version  = m_azureApiVersion
                ? m_azureApiVersion->text().trimmed() : QStringLiteral("2024-10-21");
            if (resource.isEmpty()) {
                m_status->setStyleSheet("font-size: 11px; color: #B92E1B; font-weight: 600;");
                m_status->setText(QCoreApplication::translate("AIPanel", "✗ Resource name required"));
                m_testBtn->setEnabled(true); m_saveBtn->setEnabled(true);
                return;
            }
            endpoint = QString("https://%1.openai.azure.com/openai/deployments?api-version=%2")
                          .arg(resource, version.isEmpty() ? "2024-10-21" : version);
            azureAuth = true;
            break;
        }
        }

        QNetworkRequest req((QUrl(endpoint)));
        if (azureAuth) {
            req.setRawHeader("api-key", candidate.toUtf8());
        } else {
            req.setRawHeader("Authorization", ("Bearer " + candidate).toUtf8());
        }
        req.setRawHeader("User-Agent", "Notepatra/0.1.55");

        // Lazy-create a NAM owned by this section so it lives as long as
        // the dialog. Replies are auto-cleaned via deleteLater().
        if (!m_nam) m_nam = new QNetworkAccessManager(this);
        QNetworkReply *reply = m_nam->get(req);

        connect(reply, &QNetworkReply::finished, this,
            [this, reply, candidate, commitOnSuccess]() {
                const int httpCode = reply->attribute(
                    QNetworkRequest::HttpStatusCodeAttribute).toInt();
                const QNetworkReply::NetworkError err = reply->error();
                const QByteArray body = reply->readAll();
                reply->deleteLater();

                m_testBtn->setEnabled(true);
                m_saveBtn->setEnabled(true);

                if (err == QNetworkReply::NoError && httpCode == 200) {
                    // Count returned models for an informative success line.
                    int modelCount = 0;
                    QJsonDocument doc = QJsonDocument::fromJson(body);
                    if (doc.isObject())
                        modelCount = doc.object().value("data").toArray().size();

                    if (commitOnSuccess) {
                        writeKey(candidate);
                        m_forgetBtn->setEnabled(true);
                        m_status->setStyleSheet(
                            "font-size: 11px; color: #1B7A3E; font-weight: 600;");
                        m_status->setText(QCoreApplication::translate("AIPanel",
                            "✓ Valid &amp; saved · %1 models reachable").arg(modelCount));
                    } else {
                        m_status->setStyleSheet(
                            "font-size: 11px; color: #1B7A3E; font-weight: 600;");
                        m_status->setText(QCoreApplication::translate("AIPanel",
                            "✓ Test passed · %1 models reachable · click Save to persist")
                            .arg(modelCount));
                    }
                } else {
                    QString reason;
                    if (httpCode == 401) reason = QCoreApplication::translate("AIPanel", "Invalid key (HTTP 401)");
                    else if (httpCode == 403) reason = QCoreApplication::translate("AIPanel", "Forbidden (HTTP 403)");
                    else if (httpCode == 429) reason = QCoreApplication::translate("AIPanel", "Rate limited (HTTP 429)");
                    else if (httpCode > 0)    reason = QString("HTTP %1").arg(httpCode);
                    else                      reason = reply->errorString();
                    m_status->setStyleSheet(
                        "font-size: 11px; color: #B92E1B; font-weight: 600;");
                    m_status->setText(QCoreApplication::translate("AIPanel", "✗ %1 — key not saved").arg(reason));
                }
            });
    }

private:
    Provider m_provider;
    QLineEdit *m_input;
    QPushButton *m_testBtn;
    QPushButton *m_saveBtn;
    QPushButton *m_forgetBtn;
    QLabel *m_status;
    QNetworkAccessManager *m_nam = nullptr;
    // Azure-only — three extra inputs above the API key row.
    QLineEdit *m_azureResource    = nullptr;
    QLineEdit *m_azureDeployment  = nullptr;
    QLineEdit *m_azureApiVersion  = nullptr;
};

}  // namespace

void AIPanel::openAiSettingsDialog() {
    QDialog dlg(this);
#ifndef NOTEPATRA_NO_CLOUD  // cloud-free build: no cloud keys, no Test request
    dlg.setWindowTitle(tr("AI Settings — Cloud Providers"));
    dlg.setMinimumWidth(640);
    dlg.setMinimumHeight(460);
    dlg.resize(720, 500);

    auto *root = new QVBoxLayout(&dlg);
    root->setContentsMargins(20, 18, 20, 14);
    root->setSpacing(14);

    root->addWidget(buildContextCapSection(&dlg));

    auto *intro = new QLabel(tr(
        "<b>Configure cloud AI providers.</b><br>"
        "Both keys can be saved at once — Notepatra picks the right one "
        "based on which backend you select in the panel. Keys are stored "
        "locally only (in <code>~/.config/notepatra/notepatra.conf</code>) "
        "and never synced or transmitted except as the <code>Authorization: "
        "Bearer</code> header on requests to the provider you chose."));
    intro->setWordWrap(true);
    intro->setStyleSheet("font-size: 12px;");
    root->addWidget(intro);

    // Wrap sections in a scroll area — three providers + intro + footer is
    // taller than a typical first-time dialog screen, and we want every
    // setting reachable without resizing.
    auto *scroll = new QScrollArea(&dlg);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    auto *scrollHost = new QWidget;
    auto *scrollBox = new QVBoxLayout(scrollHost);
    scrollBox->setContentsMargins(0, 0, 0, 0);
    scrollBox->setSpacing(12);
    auto *or_section = new ProviderSection(ProviderSection::OpenRouter, scrollHost);
    auto *oa_section = new ProviderSection(ProviderSection::OpenAI, scrollHost);
    auto *oc_section = new ProviderSection(ProviderSection::OllamaCloud, scrollHost);
    auto *az_section = new ProviderSection(ProviderSection::AzureOpenAI, scrollHost);
    scrollBox->addWidget(or_section);
    scrollBox->addWidget(oa_section);
    scrollBox->addWidget(oc_section);
    scrollBox->addWidget(az_section);
    scrollBox->addStretch(1);
    scroll->setWidget(scrollHost);
    root->addWidget(scroll, 1);

    auto *btnBox = new QDialogButtonBox(QDialogButtonBox::Close);
    connect(btnBox, &QDialogButtonBox::rejected, &dlg, &QDialog::accept);
    connect(btnBox, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
    root->addWidget(btnBox);
#else
    // Cloud-free build: only the context limit.
    dlg.setWindowTitle(tr("AI Settings"));
    auto *root = new QVBoxLayout(&dlg);
    root->setContentsMargins(20, 18, 20, 14);
    root->addWidget(buildContextCapSection(&dlg));
    auto *btnBox = new QDialogButtonBox(QDialogButtonBox::Close);
    connect(btnBox, &QDialogButtonBox::rejected, &dlg, &QDialog::accept);
    root->addWidget(btnBox);
#endif

    dlg.exec();
}

// AI Settings: the user's cap on the context window. The window the
// assistant uses is what the backend reports for the model (Ollama
// /api/show, OpenAI-compatible /v1/models), never more than this cap.
namespace {
// The Context limit box. 0 is "Default (8192)" and sits in the step sequence
// where its size belongs (after 4096, before 16384), so one step up from
// Default never lowers the window. Values 1..2047 are shown as 2048, the
// value that applies. Steps (arrows, wheel, keys) save at once; typed
// values save on editingFinished, and when the box goes away.
class ContextCapSpinBox : public QSpinBox {
public:
    explicit ContextCapSpinBox(QWidget *parent) : QSpinBox(parent) {}
    ~ContextCapSpinBox() override { commit(false); }

    static int effective(int v) {
        return v <= 0 ? AiContextBudget::kOllamaChatDefault : qMax(v, AiContextBudget::kMinWindow);
    }
    static const QVector<int> &sequence() {
        static const QVector<int> seq{2048, 4096, 0, 16384, 32768, 65536, 131072,
                                      262144, 524288, AiContextBudget::kMaxUserCap};
        return seq;
    }
    static int stepFrom(int v, bool up) {
        const int e = effective(v);
        const QVector<int> &seq = sequence();
        if (up) {
            for (int s : seq)
                if (effective(s) > e) return s;
        } else {
            for (int i = seq.size() - 1; i >= 0; --i)
                if (effective(seq[i]) < e) return seq[i];
        }
        return v;
    }
    void stepBy(int steps) override {
        int v = value();
        for (int i = 0; i < qAbs(steps); ++i) v = stepFrom(v, steps > 0);
        setValue(v);
        commit(true);
    }
    void commit(bool updateDisplay) {
        int v = value();
        if (v > 0 && v < AiContextBudget::kMinWindow) {
            v = AiContextBudget::kMinWindow;
            if (updateDisplay) {
                const QSignalBlocker block(this);
                setValue(v);
            }
        }
        if (Config::instance().aiContextCap != v) {
            Config::instance().aiContextCap = v;
            Config::instance().save();
        }
    }

protected:
    StepEnabled stepEnabled() const override {
        StepEnabled e = StepNone;
        if (stepFrom(value(), true) != value()) e |= StepUpEnabled;
        if (stepFrom(value(), false) != value()) e |= StepDownEnabled;
        return e;
    }
    QString textFromValue(int v) const override {
        if (v > 0 && v < AiContextBudget::kMinWindow)
            return QSpinBox::textFromValue(AiContextBudget::kMinWindow);
        return QSpinBox::textFromValue(v);
    }
};
}  // namespace

QWidget *AIPanel::buildContextCapSection(QWidget *parent) {
    auto *box = new QWidget(parent);
    box->setObjectName(QStringLiteral("aiContextCapSection"));
    auto *lay = new QHBoxLayout(box);
    lay->setContentsMargins(0, 0, 0, 0);
    auto *lbl = new QLabel(tr("Context limit (tokens):"), box);
    auto *spin = new ContextCapSpinBox(box);
    spin->setObjectName(QStringLiteral("aiContextCapSpin"));
    spin->setRange(0, AiContextBudget::kMaxUserCap);
    // 0 = default: today's window, no extra local memory.
    spin->setSpecialValueText(tr("Default (%1)").arg(AiContextBudget::kOllamaChatDefault));
    spin->setValue(qBound(0, Config::instance().aiContextCap, AiContextBudget::kMaxUserCap));
    spin->setToolTip(tr(
        "Local Ollama models only. Default: %1 tokens, or the model's own smaller trained "
        "window; a larger Modelfile num_ctx is used too. Set a value to let the assistant use "
        "the model's window up to this limit. A larger window lets the model see more and "
        "uses more memory. A Modelfile num_ctx smaller than the default does not lower it: "
        "set a smaller limit here for that. Cloud and other servers use the window they "
        "report.").arg(AiContextBudget::kOllamaChatDefault));
    connect(spin, &QSpinBox::editingFinished, spin, [spin]() { spin->commit(true); });
    lbl->setBuddy(spin);
    lay->addWidget(lbl);
    lay->addWidget(spin);
    lay->addStretch(1);
    return box;
}

// v0.1.61 (Item 8) — handler for the bottom 3-segment toggle.
// Stores the new value and refreshes the input placeholder hint so
// the user knows what the next message will do. Purely internal
// state — the host MainWindow doesn't get a signal.
void AIPanel::chatModeSelectorChanged(int segment) {
    const ChatModeSegment prevSegment = m_chatModeSegment;
    switch (segment) {
        case static_cast<int>(ChatModeSegment::Chat):
            m_chatModeSegment = ChatModeSegment::Chat;
            break;
        case static_cast<int>(ChatModeSegment::Compose):
            m_chatModeSegment = ChatModeSegment::Compose;
            break;
        case static_cast<int>(ChatModeSegment::Agent):
            m_chatModeSegment = ChatModeSegment::Agent;
            break;
        default:
            return;
    }

    // v0.1.115 (F13) — leaving a write-capable segment (Compose/Agent) for the
    // read-only Ask (Chat) segment DISCARDS any pending write/SQL approval: it
    // belongs to the write posture we're leaving, and letting it be Approved
    // while the UI shows read-only Ask would be a spoof (the diff/SQL the user
    // reviewed no longer matches the surface). Mirrors applyModeWithCancel's
    // intent-mode discard — the held tool call is resolved with a structured
    // cancel so the model never hangs waiting on it.
    // The turn that waited on the card ends with it.
    if (m_chatModeSegment == ChatModeSegment::Chat
            && (prevSegment == ChatModeSegment::Compose
                || prevSegment == ChatModeSegment::Agent)
            && !m_openApprovals.isEmpty())
        endTurnNow(QStringLiteral("segment-switched"));
    // Project commands exist in the Agent segment only: leaving it ends a
    // turn that waits on a command card or a running command.
    if (prevSegment == ChatModeSegment::Agent && m_chatModeSegment != ChatModeSegment::Agent) {
        bool commandOpen = commandsRunningOfThisTurn() > 0;
        for (const auto &pa : qAsConst(m_openApprovals))
            commandOpen = commandOpen || (pa && pa->kind == PendingApproval::Kind::Command);
        if (commandOpen) endTurnNow(QStringLiteral("segment-switched"));
    }
    // A question waiting to be sent was asked in the segment just left: as
    // on a mode switch, it is not sent and comes back to the input.
    if (m_chatModeSegment != prevSegment && !m_heldSendKey.isEmpty()) {
        cancelHeldSend();
        setHoldOutcome(tr("Not sent: the segment changed while your question waited; it is back "
                          "in the input.") + takeNotReattached(), false);
        if (!turnActive()) settleStopButton();
    }

    // v0.1.115 (item 5) — persist the segment so a re-entered Coding session
    // (or the next launch) restores it. Guarded to Coding mode: the strip only
    // applies there, and applyMode forces Chat/Data to the Ask segment — saving
    // in those modes would clobber the user's real Coding choice.
    if (m_codingMode && m_codingMode->isChecked()) {
        Config::instance().aiChatSegment = static_cast<int>(m_chatModeSegment);
        Config::instance().save();
    }

    // Refresh the input placeholder so the affordance stays consistent
    // with the active intent + segment combo. The intent layer's
    // existing placeholder is a fine baseline for Chat; Compose / Agent
    // append a hint about the tool surface.
    if (m_customInput) {
        const bool coding = m_codingMode && m_codingMode->isChecked();
        const bool data   = m_dataMode   && m_dataMode->isChecked();
        QString base =
              coding ? tr("Coding Mode · e.g. Refactor this function / Add types / Translate to TypeScript")
            : data   ? tr("Data Mode · e.g. summarize this CSV / show top 10 customers / chart revenue by month")
                     : tr("Type a message and press Enter to send…");
        switch (m_chatModeSegment) {
            case ChatModeSegment::Compose:
                base = tr("Compose · proposed edits land in the Edit Plan for review");
                break;
            case ChatModeSegment::Agent:
                if (coding) base = tr("Agent · autonomous loop · edits hit disk on the fly");
                break;
            case ChatModeSegment::Chat:
            default:
                break;
        }
        m_customInput->setPlaceholderText(base);
    }

    // v0.1.110 — keep the chrome header's Compose/Agent label in sync the
    // instant the user flips segment (so the posture is always readable).
    refreshModeHeader();
    // v0.1.111 — segment can change whether context attaches; refresh the chip.
    refreshContextChips();
}

// ─── Slice D — apply Edit Plan rows ─────────────────────────────────
//
// Called when EditPlanList::applyRequested fires. Each pair is the
// absolute file path + the post-edit text the user approved. We write
// each one with the same atomic .tmp + rename pattern AiTools uses for
// the non-dry path, then emit fileWrittenByAgent so the open editor
// picks up the change (or opens the file if it wasn't open). Failures
// surface as a single error bubble listing the bad paths — partial
// success still counts as success for the rows that wrote cleanly.
//
// The Edit Plan list keeps the failed rows so the user can retry; the
// successful rows are removed by EditPlanList itself when applyRequested
// completes (it removes whatever it sent us, then the host can re-add
// any failures via addEdit if needed). For now we just log failures.
void AIPanel::applyComposerEdits(const QList<QPair<QString, QString>> &edits) {
    if (edits.isEmpty()) return;

    QStringList failures;
    QStringList writtenPaths;
    QVector<AppliedSnapshot> batchSnapshots;  // v0.1.111 — rollback record
    int wrote = 0;
    for (const auto &pair : edits) {
        QString absPath      = pair.first;
        const QString &after = pair.second;
        if (absPath.isEmpty()) {
            failures << tr("(empty path)");
            continue;
        }

        // v0.1.104 defense-in-depth: NEVER write a non-absolute path. A
        // relative string would resolve against the process CWD ($HOME on a
        // normal launch) and clobber e.g. $HOME/README.md. If we somehow
        // received a relative path, re-anchor it under the workspace using
        // the same canonical + deny-list safety as the write tools; refuse
        // the edit outright if it can't be resolved safely.
        if (!QDir::isAbsolutePath(absPath)) {
            QString resolved, errorKind;
            if (AiTools::resolveSafeWritePath(absPath, m_workspaceRoot,
                                              &resolved, &errorKind)) {
                absPath = resolved;
            } else {
                failures << tr("%1 (refused: non-absolute path, %2)")
                                .arg(pair.first, errorKind);
                continue;
            }
        }

        // Re-check the write deny-list at Apply time (path and symlink target).
        {
            const QString clean = QDir::cleanPath(absPath);
            const QString real = QFileInfo(clean).canonicalFilePath();
            auto denied = [](const QString &p) {
                return !p.isEmpty() &&
                       (AiTools::isHardDenied(p) || PathDenylist::isWriteDangerous(p));
            };
            if (denied(clean) || denied(real)) {
                failures << tr("%1 (refused: protected path)").arg(pair.first);
                continue;
            }
        }

        // v0.1.111 — capture the pre-edit disk content BEFORE we overwrite,
        // so "Undo apply" can restore it. Read disk (the row's before-text is
        // the model's view; disk is ground truth for what we're replacing).
        QByteArray beforeBytes;
        bool beforeRead = false;
        {
            QFile in(absPath);
            if (in.open(QIODevice::ReadOnly)) {
                beforeBytes = in.readAll();
                beforeRead = true;
                in.close();
            }
        }
        if (!beforeRead && QFileInfo::exists(absPath)) {
            failures << tr("%1 (not written: the current file could not be read)").arg(absPath);
            continue;
        }

        // An existing text file is written back in its own encoding, BOM and line
        // endings; an undecodable one is replaced wholesale as UTF-8 (as write_file does).
        QByteArray bytes = after.toUtf8();
        AiTools::TextFileFormat fmt;
        QString beforeText, why;
        if (beforeRead && AiTools::decodeTextFile(beforeBytes, &fmt, &beforeText, &why)) {
            QString text = after;
            if (!fmt.bom.isEmpty() && text.startsWith(QChar(0xFEFF))) text.remove(0, 1);
            if (!text.contains(QLatin1String("\r\n")))
                text = AiTools::withEol(text, AiTools::dominantEol(beforeText));
            bool encOk = false;
            const QByteArray encoded = AiTools::encodeWithCodec(fmt.codec, text, &encOk);
            if (!encOk) {
                //: %1 = file path, %2 = encoding name
                failures << tr("%1 (not written: the new text has characters %2 "
                                              "cannot encode; the file was not changed)")
                                          .arg(absPath, fmt.label);
                continue;
            }
            bytes = fmt.bom + encoded;
        }

        // Atomic write via the shared helper (same .tmp+rename used by undo).
        bool wasNew = false;
        QString werr;
        if (!writeFileAtomic(absPath, bytes, &wasNew, &werr)) {
            failures << absPath + " (" + werr + ")";
            continue;
        }

        ++wrote;
        writtenPaths << absPath;
        // Snapshot for rollback: revert target = pre-edit content, drift
        // baseline = exactly the bytes we just wrote, wasNew → revert deletes.
        AppliedSnapshot snap;
        snap.absPath     = absPath;
        snap.beforeBytes = beforeBytes;   // raw bytes — revert is byte-exact
        snap.afterBytes  = bytes;
        snap.wasNew      = wasNew;
        batchSnapshots.append(snap);
        emit fileWrittenByAgent(absPath, wasNew);
    }

    // v0.1.110 — make a successful Apply UNMISSABLE. Previously successful
    // rows were silent, so the user couldn't tell the write landed and could
    // re-click Apply and silently re-write every file. Now: mark the applied
    // rows (green ✓, unchecked, disabled, excluded from re-apply) and drop one
    // confirmation bubble so system state matches what's on disk.
    if (wrote > 0) {
        if (m_editPlan) m_editPlan->markApplied(writtenPaths);
        // v0.1.111 — retain ONLY this batch (single-level undo) and reveal the
        // "Undo apply" affordance so the write is reversible.
        m_lastApplyBatch = batchSnapshots;
        ++m_applyBatchGen;   // F10 — mark this as a distinct undo record
        if (m_editPlan) m_editPlan->showUndoButton(true);
        ChatMessage done;
        done.role = ChatMessage::Assistant;
        done.text = (wrote == 1)
            ? QStringLiteral("✓ Applied 1 file to disk.  ·  Undo apply available below.")
            : QStringLiteral("✓ Applied %1 files to disk.  ·  Undo apply available below.").arg(wrote);
        activeMessages().push_back(done);
        scheduleChatSave();
        if (m_chatLayout) renderTranscript();
    }

    // Any failures get a single grouped error message.
    if (!failures.isEmpty()) {
        QString msg = tr("Compose Apply: %1 wrote, %2 failed:")
                        .arg(wrote).arg(failures.size());
        for (const QString &f : failures) msg += "\n  • " + f;
        appendErrorBubble(msg);
    }
}

// v0.1.111 — shared atomic .tmp+rename write. Single source of truth for both
// applyComposerEdits and undoLastApply so the write semantics (and the
// rename-can't-overwrite workaround) stay identical between apply and revert.
bool AIPanel::writeFileAtomic(const QString &absPath, const QByteArray &bytes,
                              bool *wasNew, QString *err) {
    auto fail = [&](const QString &m) { if (err) *err = m; return false; };

    // Ensure the parent directory exists (the AI tool layer already
    // canonicalised + workspace-anchored the path).
    QFileInfo fi(absPath);
    QDir parent = fi.dir();
    if (!parent.exists() && !parent.mkpath("."))
        return fail(QStringLiteral("parent dir creation failed"));

    // Report create-vs-overwrite BEFORE the write so the snapshot/rollback
    // caller (applyComposerEdits) learns whether a revert must delete the file.
    const bool isNew = !QFile::exists(absPath);
    if (wasNew) *wasNew = isNew;

    // v0.1.114 (B1, item 4) — correct-by-construction atomic replace.
    //
    // The old implementation wrote a sibling `.notepatra.tmp`, then — when the
    // target already existed — did `QFile::remove(absPath)` FOLLOWED BY
    // `QFile::rename(tmp, absPath)`. If that rename failed, the original was
    // ALREADY gone and the temp was then removed too: BOTH the pre-edit content
    // AND the new content were destroyed. QSaveFile does the right thing — it
    // writes to a sibling temp, flushes + fsyncs on commit(), then performs an
    // atomic rename that overwrites the target in place. On ANY failure it drops
    // its temp and leaves the original file completely untouched. This preserves
    // the byte-snapshot rollback contract (we still take + report `wasNew` and
    // write the exact bytes; the caller's before/after snapshot is unaffected).
    QSaveFile out(absPath);
    if (!out.open(QIODevice::WriteOnly | QIODevice::Truncate))
        return fail(QStringLiteral("open failed: %1").arg(out.errorString()));
    const qint64 written = out.write(bytes);
    if (written != bytes.size()) {
        out.cancelWriting();   // original untouched
        return fail(QStringLiteral("short write: %1/%2")
                        .arg(written).arg(bytes.size()));
    }
    if (!out.commit())         // fsync + atomic rename; original kept on failure
        return fail(QStringLiteral("atomic commit failed: %1").arg(out.errorString()));
    return true;
}

// v0.1.111 — Composer rollback. Restore the files written by the LAST
// applyComposerEdits to their pre-edit content. Drift-protected: a file whose
// on-disk bytes no longer match what we wrote was edited since the apply, so
// reverting would silently destroy that work — we ask the user first and skip
// by default. Single-level (only the last apply is undoable).
void AIPanel::undoLastApply() {
    if (m_lastApplyBatch.isEmpty()) return;

    // F10 — remember which batch we're reverting. The drift QMessageBox below
    // spins a nested event loop; a Composer Apply that lands while it is open
    // replaces m_lastApplyBatch with a NEWER undo record. We must not clear/hide
    // that newer record when we finish reverting the old one.
    const quint64 revertGen = m_applyBatchGen;

    // Classify each snapshot against current disk state.
    QVector<AppliedSnapshot> clean;     // disk == what we wrote → safe revert
    QVector<AppliedSnapshot> drifted;   // disk changed since apply → needs consent
    QStringList alreadyReverted;        // disk already == before → no-op
    for (const AppliedSnapshot &s : m_lastApplyBatch) {
        QByteArray disk;
        bool exists = false;
        {
            QFile in(s.absPath);
            if (in.open(QIODevice::ReadOnly)) { disk = in.readAll(); in.close(); exists = true; }
        }
        if (s.wasNew) {
            // A create's revert is a delete. Clean only if the file still
            // holds exactly what we wrote; otherwise it drifted.
            if (!exists)                       alreadyReverted << s.absPath;  // already gone
            else if (disk == s.afterBytes)     clean << s;
            else                               drifted << s;
        } else {
            if (!exists)                       drifted << s;                  // vanished → treat as drift
            else if (disk == s.afterBytes)     clean << s;
            else if (disk == s.beforeBytes)    alreadyReverted << s.absPath;  // user already reverted
            else                               drifted << s;
        }
    }

    // If anything drifted, ask before clobbering. Default-safe (Skip).
    bool revertDrifted = false;
    if (!drifted.isEmpty()) {
        QString list;
        for (const AppliedSnapshot &s : drifted) {
            QString shown = s.absPath;
            if (!m_workspaceRoot.isEmpty()) {
                const QString rel = QDir(m_workspaceRoot).relativeFilePath(s.absPath);
                if (!rel.startsWith("..")) shown = rel;
            }
            list += "\n  • " + shown;
        }
        QMessageBox box(this);
        box.setIcon(QMessageBox::Warning);
        box.setWindowTitle(tr("Undo apply — files changed since apply"));
        box.setText(tr("These files changed since you applied them. Reverting "
                       "will discard those changes:%1").arg(list));
        box.setInformativeText(tr("Revert them anyway, or skip them and revert "
                                  "only the unchanged files?"));
        QPushButton *anyway = box.addButton(tr("Revert anyway"), QMessageBox::DestructiveRole);
        QPushButton *skip   = box.addButton(tr("Skip changed files"), QMessageBox::AcceptRole);
        QPushButton *cancel = box.addButton(QMessageBox::Cancel);
        box.setDefaultButton(skip);
        box.exec();
        if (box.clickedButton() == cancel) return;             // abort entirely
        revertDrifted = (box.clickedButton() == anyway);
        Q_UNUSED(skip);
    }

    // Build the revert set.
    QVector<AppliedSnapshot> toRevert = clean;
    if (revertDrifted) toRevert += drifted;

    // If nothing is actionable — every file drifted and the user chose Skip,
    // and none were already reverted — do NOT silently consume the undo. Keep
    // the batch + the Undo button and tell the user why nothing happened.
    if (toRevert.isEmpty() && alreadyReverted.isEmpty()) {
        ChatMessage note;
        note.role = ChatMessage::Assistant;
        // Assistant-role text is sent back to the model as history: keep it English.
        note.text = QStringLiteral("↶ Nothing reverted — all %1 file(s) changed since they were "
                       "applied. Undo is still available.").arg(drifted.size());
        activeMessages().push_back(note);
        scheduleChatSave();
        if (m_chatLayout) renderTranscript();
        return;  // batch + Undo button intentionally retained
    }

    QStringList revertedPaths;
    QStringList failures;
    int deleted = 0;
    for (const AppliedSnapshot &s : toRevert) {
        if (s.wasNew) {
            // Revert a create → delete the file. Do NOT emit fileWrittenByAgent
            // for a delete: the host's reload handler would try to loadFile a
            // now-missing path and pop a "Cannot open" dialog. If the file is
            // open, its buffer is left intact (content preserved; the user can
            // re-save or close).
            if (QFile::exists(s.absPath) && !QFile::remove(s.absPath)) {
                failures << tr("%1 (delete failed)").arg(s.absPath);
                continue;
            }
            revertedPaths << s.absPath;
            ++deleted;
        } else {
            bool wn = false;
            QString werr;
            // Byte-exact revert — write the raw pre-edit bytes (never a lossy
            // QString round-trip, which would corrupt non-UTF-8 files).
            if (!writeFileAtomic(s.absPath, s.beforeBytes, &wn, &werr)) {
                failures << s.absPath + " (" + werr + ")";
                continue;
            }
            revertedPaths << s.absPath;
            emit fileWrittenByAgent(s.absPath, false);
        }
    }

    // Flip reverted rows back to pending (re-appliable); also count rows that
    // were already at their before-state as resolved.
    QStringList pendingAgain = revertedPaths;
    pendingAgain += alreadyReverted;
    if (m_editPlan) m_editPlan->markPending(pendingAgain);
    // F10 — only consume the undo record + hide the button if it is STILL the
    // batch we just reverted. If a Composer Apply landed while the drift prompt
    // was open, m_lastApplyBatch now holds that newer record; clearing it here
    // would silently discard its rollback. Leave it (and its Undo button) intact.
    if (revertGen == m_applyBatchGen) {
        if (m_editPlan) m_editPlan->showUndoButton(false);
        m_lastApplyBatch.clear();  // single-level: the batch is consumed
    }

    // Report symmetric to apply.
    const int reverted = revertedPaths.size();
    const int skipped = revertDrifted ? 0 : drifted.size();
    if (reverted > 0 || !alreadyReverted.isEmpty()) {
        ChatMessage done;
        done.role = ChatMessage::Assistant;
        QString txt;
        if (reverted > 0) {
            txt = (reverted == 1)
                ? QStringLiteral("↶ Reverted 1 file to its previous content.")
                : QStringLiteral("↶ Reverted %1 files to their previous content.").arg(reverted);
        } else {
            txt = QStringLiteral("↶ Nothing to revert — already at the original content.");
        }
        if (deleted > 0)
            txt += QStringLiteral("  (%1 newly-created file%2 removed.)")
                       .arg(deleted).arg(deleted == 1 ? "" : "s");
        if (skipped > 0)
            txt += QStringLiteral("  (%1 changed file%2 left untouched.)")
                       .arg(skipped).arg(skipped == 1 ? "" : "s");
        done.text = txt;
        activeMessages().push_back(done);
        scheduleChatSave();
        if (m_chatLayout) renderTranscript();
    }
    if (!failures.isEmpty()) {
        QString msg = tr("Undo apply: %1 reverted, %2 failed:")
                          .arg(reverted).arg(failures.size());
        for (const QString &f : failures) msg += "\n  • " + f;
        appendErrorBubble(msg);
    }
}

// v0.1.59 — Gate the chat input + Send button on whether a real model is
// currently selected. Behavior:
//   • Dropdown disabled OR text empty OR a state entry ("(detecting…)",
//     "(Ollama offline)", "(no models installed)") → input + Send
//     disabled, placeholder explains why.
//   • Real model name selected → input + Send enabled, mode-appropriate
//     placeholder restored.
// Called from m_modelCombo currentTextChanged AND from any code path that
// flips the dropdown's enabled state (ollama probe complete, openai key
// changed, backend switch). Safe to call before m_customInput / m_sendBtn
// exist (early-construction path) — every member access is guarded.
void AIPanel::updateInputAvailability() {
    if (!m_customInput && !m_sendBtn) return;

    bool ready = false;
    if (m_modelCombo) {
        const QString text = m_modelCombo->currentText().trimmed();
        // Real model = dropdown is interactive AND the entry is not a state
        // entry (marked by role) or a typed "(...)".
        ready = m_modelCombo->isEnabled()
             && !text.isEmpty()
             && !currentPlaceholder(m_modelCombo)
             && !(text.startsWith('(') && text.endsWith(')'));
    }

    if (m_customInput) {
        m_customInput->setEnabled(ready);
        if (!ready) {
            // v0.1.61 — placeholders now teach the user how to fix the
            // disabled state. The prior copy ("Select a model…") was
            // accurate but didn't help a first-time user who had no idea
            // where to find a model in the first place. Each state gives
            // a concrete next action with the exact command to run.
#ifndef NOTEPATRA_NO_CLOUD
            QString why = tr(
                "Please select a model to start chatting. "
                "Pick one from the dropdown above — Ollama runs locally on your machine, "
                "or click ⚙ to add an API key for OpenRouter / OpenAI / Azure / Ollama Cloud.");
#else
            QString why = tr(
                "Please select a model to start chatting. "
                "Pick one from the dropdown above — Ollama runs locally on your machine.");
#endif
            if (m_modelCombo) {
                const ModelPlaceholder state = currentPlaceholder(m_modelCombo);
                if (state == Offline)
                    why = tr(
                        "Ollama is offline. Open a terminal and run `ollama serve`, "
                        "then click ↻ Refresh above. Alternatively, switch the backend "
                        "dropdown to llama.cpp / OpenRouter / OpenAI / Azure to use a "
                        "different runner.");
                else if (state == NoModels)
                    why = tr(
                        "Ollama is running but has no models installed yet. Run "
                        "`ollama pull qwen2.5-coder:7b` for code work (~5 GB), or "
                        "`ollama pull llama3.2:3b` for a lightweight chat model "
                        "(~2 GB). Then click ↻ Refresh above.");
                else if (state == Detecting)
                    why = tr(
                        "Detecting available models… "
                        "If this hangs, click ↻ Refresh or switch the backend dropdown.");
            }
            m_customInput->setPlaceholderText(why);
        }
        // When ready, leave the placeholder as whatever applyMode last
        // set (Chat / Coding / Data appropriate) — don't overwrite it.
    }

    if (m_sendBtn) {
        m_sendBtn->setEnabled(ready);
        m_sendBtn->setToolTip(ready
            ? QString()
            : tr("Pick a model first — see the dropdown above"));
    }
}

// v0.1.64 — Charts Pack install hand-off.
//
// The lite-mode VegaChartRenderer emits installRequested() when the user
// clicks [Install charts pack]. We route them to the GitHub Releases page
// for the current Notepatra version with a one-shot QMessageBox explaining
// which asset to grab. Two flavors ship per platform:
//
//   notepatra-X.Y.Z-{linux-x64|linux-arm64|macos|windows-x64}-lite.{tar.gz|dmg|zip}
//     → bare binary, no charts (default)
//   notepatra-X.Y.Z-{...}-full.{...}
//     → bundles QtWebEngine, charts render inline
//
// In-app HTTP download + dynamic-load ships in v0.1.65 once we have the
// Qt plugin shim + macOS/Windows CI runner test coverage that's the only
// reliable way to verify the install actually works across platforms.
// v0.1.120 (MCP phase 2) — reveal Data Analyst mode. The m_dataMode toggled
// handler unchecks Chat/Coding and runs applyModeWithCancel(); just set it.
void AIPanel::showDataMode() {
    if (m_dataMode && !m_dataMode->isChecked()) m_dataMode->setChecked(true);
}

// v0.1.120 (MCP phase 2) — factored out of the generate_chart tool-result
// path so the MCP render_chart verb reuses the exact same inline card.
VegaChartRenderer *AIPanel::addChartCard(const QJsonObject &vegaLiteSpec,
                                         const QString &title) {
    const AiPalette palChart = aiPalette();

    // Outer card frame: 1px border + 8px padding per the v0.1.63 spec.
    auto *card = new QFrame(m_chatContent);
    card->setObjectName("chartCard");
    card->setStyleSheet(QString(
        "#chartCard { background: %1; border: 1px solid %2; "
        "border-radius: 8px; padding: 0px; }"
        "QLabel#chartTitle { color: %3; font-size: 11px; "
        "font-weight: 600; letter-spacing: 0.4px; "
        "padding: 6px 10px 0px 10px; background: transparent; }")
        .arg(palChart.assistBg, palChart.assistBorder, palChart.muted));
    auto *cardLay = new QVBoxLayout(card);
    cardLay->setContentsMargins(8, 8, 8, 8);
    cardLay->setSpacing(4);

    if (!title.isEmpty()) {
        auto *titleLbl = new QLabel(title, card);
        titleLbl->setObjectName("chartTitle");
        titleLbl->setWordWrap(true);
        cardLay->addWidget(titleLbl);
    }

    auto *renderer = new VegaChartRenderer(card);
    cardLay->addWidget(renderer);

    // Error row sits hidden until the JS shell reports a parse / runtime
    // failure. Connecting the lambda by-value to `card` means it survives.
    auto *errLbl = new QLabel(card);
    errLbl->setStyleSheet(QString(
        "color: %1; font-size: 10px; font-style: italic;").arg(palChart.errBorder));
    errLbl->setWordWrap(true);
    errLbl->setVisible(false);
    cardLay->addWidget(errLbl);
    QObject::connect(renderer, &VegaChartRenderer::renderError, errLbl,
                     [errLbl](const QString &msg) {
                         errLbl->setText(tr("⚠ Chart error: %1").arg(msg));
                         errLbl->setVisible(true);
                     });

    // v0.1.64 — lite-mode (no WebEngine) "Charts Pack required" actions.
    QObject::connect(renderer, &VegaChartRenderer::installRequested,
                     this, &AIPanel::openChartsPackInstall);
    QObject::connect(renderer, &VegaChartRenderer::viewJsonRequested,
                     this, [this, cardLay](const QJsonObject &liteSpec) {
        const QString json = QString::fromUtf8(
            QJsonDocument(liteSpec).toJson(QJsonDocument::Indented));
        const AiPalette p = aiPalette();
        auto *jsonBlock = new QLabel(cardLay->parentWidget());
        jsonBlock->setTextFormat(Qt::PlainText);
        jsonBlock->setTextInteractionFlags(Qt::TextSelectableByMouse);
        jsonBlock->setText(json);
        jsonBlock->setWordWrap(false);
        jsonBlock->setStyleSheet(QString(
            "background: %1; color: %2; border: 1px solid %3; "
            "border-radius: 4px; padding: 6px 8px; "
            "font-family: 'JetBrains Mono', 'Cascadia Code', "
            "'Consolas', monospace; font-size: 11px;")
            .arg(p.codeBg, p.codeFg, p.assistBorder));
        cardLay->addWidget(jsonBlock);
    });

    // Wrap in a margin row, matching the bubble cadence.
    auto *row = new QWidget(m_chatContent);
    row->setStyleSheet(QStringLiteral("background: transparent;"));
    auto *rowLay = new QVBoxLayout(row);
    rowLay->setContentsMargins(0, 0, 0, 12);
    rowLay->setSpacing(0);
    rowLay->addWidget(card);
    m_chatLayout->insertWidget(aiChatInsertIndex(m_chatLayout), row);

    // Feed the spec in. setSpec stashes it if the WebEngine page isn't ready
    // yet and replays on loadFinished; in lite-mode the stub just stashes it.
    renderer->setSpec(vegaLiteSpec);
    return renderer;
}

void AIPanel::openChartsPackInstall() {
    // Compose the canonical Releases-tag URL. The user lands on a page
    // that lists both flavors side by side; they pick the "full" one.
    // We prefer the tag-specific URL over /releases/latest so users on
    // older Notepatra installs don't get sent to an even-newer pack
    // they're not ready for.
    const QString version = QStringLiteral(NOTEPATRA_VERSION);
    const QString releasesUrl =
        QStringLiteral("https://github.com/singhpratech/notepatra/releases/tag/v") + version;

    // Platform-specific instruction line. Detected via Qt's compile-time
    // OS macros — matches what the CI release artifacts are named after.
    // As of v0.1.107 Linux + Windows ship Full builds WITH the WebEngine Vega
    // renderer; macOS Full is DuckDB-only (Homebrew qt@5 dropped QtWebEngine and
    // there is no Apple-Silicon Qt5 WebEngine), so on macOS we tell the truth:
    // inline Vega charts are unavailable — use View JSON / the native QtCharts
    // fenced ```chart fallback. Never promise a macOS download that can't deliver.
    QString platformInstruction;
#if defined(Q_OS_WIN)
    platformInstruction = tr(
        "On Windows: download <code>notepatra-windows-x64-full.zip</code> "
        "(or the <code>notepatra-full-*.msi</code>) from the Releases page below "
        "and run it in place of your current install.");
#elif defined(Q_OS_MACOS)
    platformInstruction = tr(
        "<b>Inline Vega-Lite charts aren't available on macOS.</b> Homebrew's "
        "<code>qt@5</code> no longer ships QtWebEngine and there is no "
        "Apple-Silicon Qt5 WebEngine, so the macOS Full build is DuckDB-only. "
        "You can still copy this chart's spec with <b>View JSON instead</b>, and "
        "the model's fenced <code>```chart</code> blocks already render inline "
        "natively (QtCharts) on macOS.");
#else
    platformInstruction = tr(
        "On Linux: download the file named "
        "<code>notepatra-linux-x64-full</code> "
        "(or <code>-linux-arm64-full</code> for ARM), make it executable, "
        "and replace your existing <code>notepatra</code> binary "
        "(typically <code>~/.local/bin/notepatra</code> or "
        "<code>/usr/local/bin/notepatra</code>).");
#endif

    QMessageBox box(this);
    box.setWindowTitle(tr("Install Charts Pack"));
    box.setTextFormat(Qt::RichText);
    box.setIcon(QMessageBox::Information);
    //: %1 = platform-specific install instruction
    box.setText(tr(
        "<p><b>Inline Vega-Lite charts ship in the \"full\" build flavor "
        "(Linux and Windows).</b></p>"
        "<p>Notepatra ships two binaries per release:</p>"
        "<ul>"
        "<li><b>Lite</b> — what you're running now. The native <code>chart</code> "
        "renderer (QtCharts) works everywhere; inline Vega-Lite "
        "(<code>generate_chart</code>) charts do not.</li>"
        "<li><b>Full</b> — bundles the DuckDB engine on every platform, plus "
        "QtWebEngine for inline Vega-Lite charts on <b>Linux and Windows</b> "
        "(macOS Full is DuckDB-only).</li>"
        "</ul>"
        "<p>%1</p>"
        "<p>Your settings, chat history, and connections are preserved when "
        "you swap binaries — they live in your config folder, not the binary "
        "itself.</p>")
        .arg(platformInstruction));
    auto *openBtn = box.addButton(tr("Open Releases Page"),
                                  QMessageBox::AcceptRole);
    box.addButton(tr("Cancel"), QMessageBox::RejectRole);
    box.setDefaultButton(openBtn);
    box.exec();
    if (box.clickedButton() == openBtn) {
        QDesktopServices::openUrl(QUrl(releasesUrl));
    }
}

// ═══════════════════════════════════════════════════════════════════════
// Project commands (run_project_command, Agent segment only)
//
// The model asks; the user decides on a card that shows the exact command
// (editable), its folder, its timeout, what it may do that deserves a second
// look and where its output goes. Nothing runs before Run is pressed, unless
// the user ticked "allow this exact command again in this conversation" for
// that same command and folder earlier (and nothing in it warns). It runs
// asynchronously; its turn waits for it (mutationsOfThisTurn); Stop, leaving
// the turn, closing the panel and quitting end it with its whole tree.
// ═══════════════════════════════════════════════════════════════════════

namespace {
// The live view keeps at most this much text; past it, the start goes.
constexpr int kCommandShownMax = 1 << 20;
constexpr int kCommandShownKeep = 1 << 19;
// Cards of commands that ran, kept across every conversation.
constexpr int kCommandCardsKept = 40;

QString commandSummary(const QString &command) {
    QString c = command.simplified();
    if (c.size() > 80) c = c.left(77) + QStringLiteral("...");
    return QStringLiteral("(") + c + QStringLiteral(")");
}

QString monoStyle(const AiPalette &pal) {
    return QStringLiteral(
               "background:%1; color:%2; border:1px solid %3; border-radius:4px; "
               "font-family:'JetBrains Mono','Cascadia Code','Consolas',monospace; font-size:11px;")
        .arg(pal.codeBg, pal.codeFg, pal.assistBorder);
}
}  // namespace

QString AIPanel::commandAllowKey(const void *conversation, const QString &folderAbs,
                                 const QString &command) const {
    return QString::number(quintptr(conversation), 16) + QLatin1Char('\n') + folderAbs
           + QLatin1Char('\n') + command.trimmed();
}

QString AIPanel::commandCloudNote() const {
    if (!m_ollama) return QString();
    const QUrl url(m_ollama->baseUrl());
    if (!url.host().isEmpty() && !NotepatraNetworkPolicy::isPrivateNetworkHost(url))
        //: %1 = host name of the AI service, such as openrouter.ai
        return tr("Its output will be sent to the AI service at %1.").arg(url.host());
    const QString model = m_ollama->model();
    if (model.endsWith(QLatin1String(":cloud")) || model.endsWith(QLatin1String("-cloud")))
        //: %1 = model name
        return tr("Its output will be sent to Ollama's cloud service, where the model %1 runs.")
            .arg(model);
    return QString();
}

void AIPanel::handleCommandToolCall(const QString &id, const QJsonObject &args, const QString &sig) {
    const QString name = QString::fromLatin1(AgentCommand::kToolName);
    const QString summary = commandSummary(args.value(QStringLiteral("command")).toString());
    const AiPalette pal = aiPalette();
    // A call that gets no card: its result says why, and nothing runs.
    auto refuse = [&](const QString &kind, const QString &msg, const QString &shown, bool failure) {
        QJsonObject body{{QStringLiteral("ok"), false},
                         {QStringLiteral("error_kind"), kind},
                         {QStringLiteral("message"), msg}};
        QJsonObject payload;
        payload["id"] = id;
        payload["name"] = name;
        payload["args"] = args;
        payload["content"] = QString::fromUtf8(QJsonDocument(body).toJson(QJsonDocument::Compact));
        m_pendingToolResults.append(payload);
        aiAddToolCallCard(m_chatLayout, name, summary, shown, true, pal);
        if (failure) noteToolOutcome(sig, true, name + summary + QStringLiteral(" — ") + kind + QStringLiteral(": ") + msg);
        m_turnToolActions.append(name + summary + QStringLiteral(" — not run (") + kind + QStringLiteral(")"));
    };
    const bool agentSegment = m_codingMode && m_codingMode->isChecked()
                              && m_chatModeSegment == ChatModeSegment::Agent;
    if (!agentSegment || m_workspaceRoot.isEmpty()) {
        refuse(QStringLiteral("denied"),
               QStringLiteral("run_project_command is available only in the Agent segment of Coding "
                              "mode with a project folder open. Nothing was run."),
               tr("✗ not available in this mode"), true);
        return;
    }
    if (m_repeatGuard.commandDeclined(sig)) {
        refuse(QStringLiteral("repeated_call"), AgentRepeatGuard::declinedCommandMessage(),
               tr("✗ already declined"), false);
        return;
    }
    const AgentRepeatGuard::CommandRepeat again = m_repeatGuard.commandRepeat(sig);
    if (again != AgentRepeatGuard::CommandRepeat::None) {
        refuse(QStringLiteral("repeated_call"),
               AgentRepeatGuard::repeatedCommandMessage(again == AgentRepeatGuard::CommandRepeat::Failed),
               tr("✗ already ran; nothing changed since"), true);
        return;
    }
    if (m_commandsThisTurn >= AgentCommand::kMaxCommandsPerTurn) {
        refuse(QStringLiteral("command_limit"),
               QStringLiteral("This turn already asked for %1 commands, the most one turn may ask for. "
                              "Nothing was run. Answer from the results you have and say what you "
                              "would run next.")
                   .arg(AgentCommand::kMaxCommandsPerTurn),
               tr("✗ command limit for this turn"), false);
        return;
    }
    AgentCommand::Request req;
    QString kind, msg;
    if (!AgentCommand::parseRequest(args, m_workspaceRoot, &req, &kind, &msg)) {
        refuse(kind, msg, QStringLiteral("✗ ") + kind, true);
        return;
    }
    ++m_commandsThisTurn;

    auto run = QSharedPointer<CommandRun>::create();
    run->req = req;
    run->requested = req.command;
    run->ran = req.command;
    run->sig = sig;
    run->cloudNote = commandCloudNote();
    QVector<ChatMessage> *history = m_turnMessages ? m_turnMessages : &activeMessages();
    run->conversation = history;
    run->userIndex = m_turnMessages ? m_turnUserIndex : -1;
    if (run->userIndex >= 0 && run->userIndex < history->size())
        run->userText = history->at(run->userIndex).text;

    auto pa = QSharedPointer<PendingApproval>::create();
    pa->kind = PendingApproval::Kind::Command;
    pa->serial = m_turnSerial;
    pa->id = id;
    pa->name = name;
    pa->args = args;
    pa->argsSummary = summary;
    pa->decided = QSharedPointer<bool>::create(false);
    pa->command = run;

    // The user allowed this exact command in this folder again earlier in
    // this conversation, and nothing in it warns: it runs, on a card with
    // Stop, without asking again.
    if (m_allowedCommands.contains(commandAllowKey(run->conversation, req.folderAbs, req.command))
        && AgentCommand::assessRisk(req.command, req.workspace, req.folderAbs).isEmpty()) {
        *pa->decided = true;
        run->autoAllowed = true;
        startCommandRun(pa);
        return;
    }
    m_openApprovals.append(pa);
    m_pendingWriteApprovals = m_openApprovals.size();
    renderCommandCard(pa);
}

void AIPanel::renderCommandCard(const QSharedPointer<PendingApproval> &pa) {
    if (!m_chatLayout || !pa || !pa->command) return;
    const QSharedPointer<CommandRun> run = pa->command;
    using State = CommandRun::State;
    const bool waiting = run->state == State::Waiting && pa->decided && !*pa->decided;
    const AiPalette pal = aiPalette();

    // A card already on screen is replaced in place.
    int insertAt = aiChatInsertIndex(m_chatLayout);
    if (pa->statusLbl) {
        QWidget *oldRow = pa->statusLbl->parentWidget() ? pa->statusLbl->parentWidget()->parentWidget()
                                                        : nullptr;
        const int idx = oldRow ? m_chatLayout->indexOf(oldRow) : -1;
        if (idx >= 0) {
            insertAt = idx;
            m_chatLayout->removeWidget(oldRow);
            oldRow->hide();
            oldRow->deleteLater();
        }
    }

    auto *card = new QFrame(m_chatContent);
    card->setObjectName(QStringLiteral("commandApprovalCard"));
    // Never taller than its content: the text boxes inside are Expanding, which
    // would otherwise make the card take the free height of a short
    // conversation and spread it as gaps between its lines. Its row takes
    // that height instead, below the card (see the row further down).
    card->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Maximum);
    card->setStyleSheet(QString("#commandApprovalCard { background:%1; border:1px solid %2; "
                                "border-left:3px solid %3; border-radius:8px; }")
                            .arg(pal.assistBg, pal.assistBorder, pal.accent));
    auto *lay = new QVBoxLayout(card);
    lay->setContentsMargins(10, 8, 10, 8);
    lay->setSpacing(6);

    auto *hdr = new QLabel(card);
    hdr->setObjectName(QStringLiteral("commandTitle"));
    hdr->setTextFormat(Qt::RichText);
    hdr->setWordWrap(true);
    // The folder by name: the project's own name for its top folder, else
    // project/sub/folder.
    const QString project = QFileInfo(run->req.workspace).fileName();
    const QString folder = run->req.folderShown == QLatin1String(".")
                               ? project
                               : project + QLatin1Char('/') + QDir::fromNativeSeparators(run->req.folderShown);
    const int limit = run->req.timeoutSec;
    //: Time limit of a project command, shown after "time limit"
    const QString limitText = limit % 60 == 0 ? tr("%n min", nullptr, limit / 60) : tr("%n s", nullptr, limit);
    //: Heading of a project-command card, after its title. %1 = folder name
    //: (the project's name for its top folder); %2 = time limit, such as "2 min"
    const QString where = tr("in %1 · time limit %2").arg(folder, limitText);
    //: Title of the card where the user approves a command the AI agent wants to run
    hdr->setText(QStringLiteral("<b>%1</b> &nbsp; <span style='color:%2;'>%3</span>")
                     .arg(tr("Run a command").toHtmlEscaped(), pal.muted, where.toHtmlEscaped()));
    hdr->setStyleSheet(QString("color:%1; background:transparent;").arg(pal.headerFg));
    lay->addWidget(hdr);

    QString subText;
    if (waiting)
        subText = tr("The agent wants to run this command in your project. Check it, edit it if "
                     "needed, then choose Run or Don't run.");
    else if (run->autoAllowed)
        subText = tr("Ran without asking: you allowed this exact command again in this conversation.");
    else if (run->ran != run->requested && run->state != State::Declined)
        subText = tr("You edited the command before it ran.");
    if (!subText.isEmpty()) {
        auto *sub = new QLabel(subText, card);
        sub->setStyleSheet(QString("color:%1; background:transparent; font-size:11px;").arg(pal.muted));
        sub->setWordWrap(true);
        lay->addWidget(sub);
    }

    auto *edit = new QPlainTextEdit(card);
    edit->setObjectName(QStringLiteral("commandText"));
    edit->setPlainText(run->ran);
    edit->setReadOnly(!waiting);
    edit->setTabChangesFocus(true);
    edit->setStyleSheet(QStringLiteral("QPlainTextEdit{") + monoStyle(pal) + QStringLiteral("padding:2px 4px;}"));
    edit->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    {
        const int lines = qBound(1, run->ran.count(QLatin1Char('\n')) + 1, 4);
        edit->setFixedHeight(edit->fontMetrics().lineSpacing() * lines + 16);
    }
    lay->addWidget(edit);

    auto *shellLbl = new QLabel(card);
    shellLbl->setWordWrap(true);
    shellLbl->setTextFormat(Qt::PlainText);
    //: %1 = shell name (bash, zsh, pwsh, cmd...); %2 = full folder path
    shellLbl->setText(tr("Runs with %1 in %2. It gets no keyboard input.")
                          .arg(run->runner ? run->runner->shell().display : npDetectShell().display,
                               QDir::toNativeSeparators(run->req.folderAbs)));
    shellLbl->setStyleSheet(QString("color:%1; background:transparent; font-size:11px;").arg(pal.muted));
    lay->addWidget(shellLbl);

    auto *warn = new QLabel(card);
    warn->setWordWrap(true);
    warn->setTextFormat(Qt::PlainText);
    warn->setObjectName(QStringLiteral("commandWarning"));
    warn->setStyleSheet(QString("color:%1; background:transparent; font-weight:600;").arg(pal.errFg));
    lay->addWidget(warn);

    if (!run->cloudNote.isEmpty()) {
        auto *cloud = new QLabel(run->cloudNote, card);
        cloud->setWordWrap(true);
        cloud->setObjectName(QStringLiteral("commandCloudNote"));
        cloud->setStyleSheet(QString("color:%1; background:transparent; font-size:11px;").arg(pal.muted));
        lay->addWidget(cloud);
    }

    QCheckBox *allow = nullptr;
    if (waiting) {
        allow = new QCheckBox(tr("Allow this exact command again in this conversation"), card);
        allow->setObjectName(QStringLiteral("commandAllowAgain"));
        allow->setChecked(run->allowAgain);
        allow->setStyleSheet(QString("color:%1; background:transparent;").arg(pal.inputText));
        lay->addWidget(allow);
        connect(allow, &QCheckBox::toggled, this, [run](bool on) { run->allowAgain = on; });
    }

    auto *status = new QLabel(card);
    status->setObjectName(QStringLiteral("commandStatus"));
    status->setTextFormat(Qt::RichText);
    status->setWordWrap(true);
    status->setStyleSheet(QStringLiteral("background:transparent; font-weight:600;"));
    lay->addWidget(status);

    QPlainTextEdit *view = nullptr;
    if (run->state == State::Running || run->state == State::Done) {
        view = new QPlainTextEdit(card);
        view->setObjectName(QStringLiteral("commandOutput"));
        view->setReadOnly(true);
        view->setLineWrapMode(QPlainTextEdit::NoWrap);
        view->setMaximumBlockCount(5000);
        view->setUndoRedoEnabled(false);
        view->setStyleSheet(QStringLiteral("QPlainTextEdit{") + monoStyle(pal) + QStringLiteral("}"));
        view->setMinimumHeight(90);
        view->setMaximumHeight(240);
        QString text = run->shown;
        if (run->shownCut)
            text.prepend(tr("[earlier output is not shown here; Open full output has all of it]")
                         + QLatin1Char('\n'));
        view->setPlainText(text);
        view->moveCursor(QTextCursor::End);
        lay->addWidget(view);
    }

    auto *btnRow = new QHBoxLayout;
    btnRow->setSpacing(6);
    const QString plainBtn = QString("QPushButton{background:%1;color:%2;border:1px solid %3;border-radius:6px;"
                                     "padding:4px 10px;} QPushButton:hover{background:%4;}")
                                 .arg(pal.btnBg, pal.inputText, pal.btnBorder, pal.btnHover);
    QPushButton *runBtn = nullptr, *noBtn = nullptr, *stopBtn = nullptr, *logBtn = nullptr;
    if (waiting) {
        runBtn = new QPushButton(tr("Run"), card);
        runBtn->setObjectName(QStringLiteral("commandRun"));
        runBtn->setStyleSheet(QString("QPushButton{background:%1;color:#ffffff;border:1px solid %1;"
                                      "border-radius:6px;padding:4px 10px;font-weight:600;} "
                                      "QPushButton:hover{background:%1;} QPushButton:disabled{background:%2;"
                                      "border-color:%2;}")
                                  .arg(pal.accent, pal.muted));
        noBtn = new QPushButton(tr("Don't run"), card);
        noBtn->setObjectName(QStringLiteral("commandDontRun"));
        noBtn->setStyleSheet(plainBtn);
        runBtn->setFocusPolicy(Qt::StrongFocus);
        noBtn->setFocusPolicy(Qt::StrongFocus);
        btnRow->addWidget(runBtn);
        btnRow->addStretch(1);
        btnRow->addWidget(noBtn);
        QWidget::setTabOrder(edit, runBtn);
        QWidget::setTabOrder(runBtn, noBtn);
        connect(runBtn, &QPushButton::clicked, this, [this, pa]() { resolveCommandApproval(pa, true); });
        connect(noBtn, &QPushButton::clicked, this, [this, pa]() { resolveCommandApproval(pa, false); });
        connect(edit, &QPlainTextEdit::textChanged, this, [this, pa, edit]() {
            if (!pa->command || !pa->decided || *pa->decided) return;
            pa->command->ran = edit->toPlainText();
            refreshCommandCardWidgets(pa);
        });
    } else if (run->state == State::Running) {
        stopBtn = new QPushButton(tr("Stop"), card);
        stopBtn->setObjectName(QStringLiteral("commandStop"));
        stopBtn->setStyleSheet(plainBtn);
        btnRow->addWidget(stopBtn);
        btnRow->addStretch(1);
        connect(stopBtn, &QPushButton::clicked, this, [this, pa]() {
            if (!pa->command || !pa->command->runner) return;
            pa->command->runner->stop(QStringLiteral("user"));
            refreshCommandCardWidgets(pa);
        });
    } else if (run->state == State::Done && !run->logPath.isEmpty() && QFileInfo::exists(run->logPath)) {
        logBtn = new QPushButton(tr("Open full output"), card);
        logBtn->setObjectName(QStringLiteral("commandOpenLog"));
        logBtn->setStyleSheet(plainBtn);
        btnRow->addWidget(logBtn);
        btnRow->addStretch(1);
        const QString path = run->logPath;
        connect(logBtn, &QPushButton::clicked, this, [this, path]() { showCommandLog(path); });
    }
    if (btnRow->count() > 0) lay->addLayout(btnRow);
    else delete btnRow;

    // A short transcript's free height goes to the chat column's stretch,
    // below the last row (see aiChatInsertIndex).
    auto *row = new QWidget(m_chatContent);
    row->setStyleSheet(QStringLiteral("background:transparent;"));
    auto *rowLay = new QVBoxLayout(row);
    rowLay->setContentsMargins(0, 0, 0, 12);
    rowLay->setSpacing(0);
    rowLay->addWidget(card);
    m_chatLayout->insertWidget(qBound(0, insertAt, aiChatInsertIndex(m_chatLayout)), row);

    pa->statusLbl = status;
    pa->approveBtn = runBtn;
    pa->rejectBtn = noBtn;
    pa->allBtn = nullptr;
    run->edit = edit;
    run->view = view;
    run->warnLbl = warn;
    run->allowBox = allow;
    run->stopBtn = stopBtn;
    run->logBtn = logBtn;
    refreshCommandCardWidgets(pa);
    card->installEventFilter(this);
}

// The parts of a command card that follow its state and its text: the
// warning line, the "allow again" tick, Run, and the status line.
void AIPanel::refreshCommandCardWidgets(const QSharedPointer<PendingApproval> &pa) {
    if (!pa || !pa->command) return;
    const QSharedPointer<CommandRun> run = pa->command;
    using State = CommandRun::State;
    const bool waiting = run->state == State::Waiting && pa->decided && !*pa->decided;
    const AiPalette pal = aiPalette();
    const QString okFg = aiIsDark() ? QStringLiteral("#9BD9A0") : QStringLiteral("#1B5E20");
    const QVector<AgentCommand::Risk> risks =
        AgentCommand::assessRisk(run->ran, run->req.workspace, run->req.folderAbs);
    if (run->warnLbl) {
        QStringList parts;
        for (const AgentCommand::Risk &r : risks) parts << r.text;
        //: %1 = what the command may do, such as "deletes files outside the project folder"
        //: (several are separated by semicolons)
        run->warnLbl->setText(parts.isEmpty() ? QString()
                                              : tr("Look closely before running it: this command %1.")
                                                    .arg(parts.join(QStringLiteral("; "))));
        run->warnLbl->setVisible(!parts.isEmpty());
    }
    if (run->allowBox) {
        // A command with a warning is never allowed to run unasked.
        run->allowBox->setVisible(waiting && risks.isEmpty());
        if (!risks.isEmpty()) run->allowBox->setChecked(false);
    }
    QString why;
    const bool usable = AgentCommand::commandTextUsable(run->ran, &why);
    if (pa->approveBtn) {
        pa->approveBtn->setEnabled(waiting && usable);
        pa->approveBtn->setToolTip(usable ? QString() : tr("Type a command to run."));
    }
    if (pa->rejectBtn) pa->rejectBtn->setEnabled(waiting);
    if (!pa->statusLbl) return;
    QString text;
    switch (run->state) {
    case State::Waiting:
        break;
    case State::Running:
        text = run->runner && run->runner->stopRequested()
                   ? tr("Stopping… (ending it and everything it started)")
                   : tr("Running… Stop ends it and everything it started.");
        break;
    case State::Done:
        text = run->outcome;
        break;
    case State::Declined:
        text = QStringLiteral("<span style='color:%1;'>%2</span>")
                   .arg(pal.errFg, tr("✗ Not run: you chose Don't run.").toHtmlEscaped());
        break;
    case State::Cancelled:
        text = tr("Cancelled.");
        break;
    }
    Q_UNUSED(okFg);
    pa->statusLbl->setText(text);
    pa->statusLbl->setVisible(!text.isEmpty());
}

void AIPanel::resolveCommandApproval(const QSharedPointer<PendingApproval> &pa, bool runIt) {
    if (!pa || !pa->command || !pa->decided || *pa->decided) return;
    if (pa->serial != m_turnSerial) return;  // its turn is over (the card was cancelled)
    const QSharedPointer<CommandRun> run = pa->command;
    if (runIt) {
        if (run->edit) run->ran = run->edit->toPlainText();
        run->ran = run->ran.trimmed();
        if (!AgentCommand::commandTextUsable(run->ran)) return;  // Run is disabled then
    }
    *pa->decided = true;
    m_openApprovals.removeOne(pa);
    m_pendingWriteApprovals = m_openApprovals.size();
    if (!runIt) {
        run->state = CommandRun::State::Declined;
        if (run->edit) run->edit->setReadOnly(true);
        if (run->allowBox) run->allowBox->setVisible(false);
        rememberCommandCard(pa);  // the transcript keeps what was declined
        refreshCommandCardWidgets(pa);
        m_repeatGuard.recordCommandDeclined(run->sig);
        QJsonObject body{{QStringLiteral("ok"), false},
                         {QStringLiteral("error_kind"), QStringLiteral("user_rejected")},
                         {QStringLiteral("message"),
                          QStringLiteral("The user declined to run this command (%1). Nothing was run. "
                                         "Continue without it and do not ask for it again; if its "
                                         "result matters, tell the user what you wanted to check.")
                              .arg(run->requested)}};
        m_turnToolActions.append(pa->name + pa->argsSummary + QStringLiteral(" — declined by the user"));
        QJsonObject payload;
        payload["id"] = pa->id;
        payload["name"] = pa->name;
        payload["args"] = pa->args;
        payload["content"] = QString::fromUtf8(QJsonDocument(body).toJson(QJsonDocument::Compact));
        m_pendingToolResults.append(payload);
        maybeResumeAfterApprovals();
        return;
    }
    const bool warned =
        !AgentCommand::assessRisk(run->ran, run->req.workspace, run->req.folderAbs).isEmpty();
    run->allowAgain = run->allowBox && run->allowBox->isChecked() && !warned;
    if (run->allowAgain)
        m_allowedCommands.insert(commandAllowKey(run->conversation, run->req.folderAbs, run->ran));
    startCommandRun(pa);
}

void AIPanel::rememberCommandCard(const QSharedPointer<PendingApproval> &pa) {
    if (!m_commandCards.contains(pa)) m_commandCards.append(pa);
    // Bounded: the oldest ended cards go first.
    for (int i = 0; m_commandCards.size() > kCommandCardsKept && i < m_commandCards.size();) {
        const auto &old = m_commandCards.at(i);
        if (old && old->command && old->command->state == CommandRun::State::Running) {
            ++i;
            continue;
        }
        m_commandCards.remove(i);
    }
}

void AIPanel::startCommandRun(const QSharedPointer<PendingApproval> &pa) {
    const QSharedPointer<CommandRun> run = pa->command;
    run->state = CommandRun::State::Running;
    rememberCommandCard(pa);
    auto *runner = new AgentCommand::ProcessRunner(this);
    run->runner = runner;
    connect(runner, &AgentCommand::ProcessRunner::outputAvailable, this,
            [this, pa]() { takeCommandOutput(pa); });
    connect(runner, &AgentCommand::ProcessRunner::finished, this, [this, pa]() { finishCommandRun(pa); });
    runner->start(run->ran, run->req.folderAbs, run->req.timeoutSec);
    renderCommandCard(pa);  // the card now shows the live output and Stop
    // Stop ends the turn (and the command) while the turn waits on it.
    if (m_stopBtn) m_stopBtn->setEnabled(true);
}

void AIPanel::takeCommandOutput(const QSharedPointer<PendingApproval> &pa) {
    if (!pa || !pa->command || !pa->command->runner) return;
    const QSharedPointer<CommandRun> run = pa->command;
    const QString chunk = run->runner->takePendingDisplay();
    if (chunk.isEmpty()) return;
    run->shown += chunk;
    bool reset = false;
    if (run->shown.size() > kCommandShownMax) {
        int cut = run->shown.size() - kCommandShownKeep;
        const int nl = run->shown.indexOf(QLatin1Char('\n'), cut);
        if (nl >= 0 && nl - cut < 4096) cut = nl + 1;
        run->shown.remove(0, cut);
        run->shownCut = true;
        reset = true;
    }
    QPlainTextEdit *view = run->view;
    if (!view) return;
    QScrollBar *bar = view->verticalScrollBar();
    const bool atEnd = !bar || bar->value() >= bar->maximum() - 2;
    if (reset) {
        view->setPlainText(tr("[earlier output is not shown here; Open full output has all of it]")
                           + QLatin1Char('\n') + run->shown);
    } else {
        QTextCursor c(view->document());
        c.movePosition(QTextCursor::End);
        c.insertText(chunk);
    }
    if (atEnd && bar) bar->setValue(bar->maximum());
}

void AIPanel::finishCommandRun(const QSharedPointer<PendingApproval> &pa) {
    if (!pa || !pa->command) return;
    const QSharedPointer<CommandRun> run = pa->command;
    if (run->state != CommandRun::State::Running || !run->runner) return;
    takeCommandOutput(pa);
    AgentCommand::ProcessRunner *runner = run->runner;
    const AgentCommand::Outcome o = runner->outcome();
    run->state = CommandRun::State::Done;
    run->logPath = o.logPath;
    run->runner = nullptr;
    runner->deleteLater();

    const AiPalette pal = aiPalette();
    const QString okFg = aiIsDark() ? QStringLiteral("#9BD9A0") : QStringLiteral("#1B5E20");
    const bool ok = o.started && !o.timedOut && !o.stopped && !o.crashed && o.exitCode == 0;
    const QString secs = QString::number(o.durationMs / 1000.0, 'f', 1);
    QString line;
    if (!o.started)
        //: %1 = shell name, %2 = the system's reason
        line = tr("✗ Could not start %1: %2").arg(o.shell, o.startError);
    else if (o.timedOut)
        line = tr("✗ Timed out after %n s; it was stopped with everything it started.", nullptr,
                  run->req.timeoutSec);
    else if (o.stopped && o.stopReason == QLatin1String("panel-closed"))
        line = tr("Stopped after %1 s: the AI panel was closed.").arg(secs);
    else if (o.stopped)
        line = tr("Stopped after %1 s.").arg(secs);
    else if (o.crashed)
        line = tr("✗ Ended abnormally after %1 s.").arg(secs);
    else if (o.exitCode == 0)
        line = tr("✓ Finished in %1 s (exit code 0).").arg(secs);
    else
        line = tr("✗ Exit code %1 after %2 s.").arg(o.exitCode).arg(secs);
    run->outcome = QStringLiteral("<span style='color:%1;'>%2</span>")
                       .arg(ok ? okFg : pal.errFg, line.toHtmlEscaped());
    if (run->conversation == &activeMessages() && run->view) renderCommandCard(pa);

    // Its turn still waits for it: the outcome is the tool result.
    if (pa->serial == m_turnSerial) {
        const int cap = m_ollama ? m_ollama->toolResultTokenCap() : 0;
        const QString content = AgentCommand::resultContent(
            run->req, run->requested, run->ran, o,
            cap > 0 ? qMax(AiContextBudget::kMinToolResultTokens, cap - 16) : 0);
        m_repeatGuard.recordCommandRun(run->sig, ok);
        QString what;
        if (!o.started) what = QStringLiteral("could not start");
        else if (o.timedOut) what = QStringLiteral("timed out");
        else if (o.stopped) what = QStringLiteral("stopped");
        else what = QStringLiteral("exit code %1").arg(o.exitCode);
        if (ok) noteToolOutcome(run->sig, false, QString());
        else noteToolOutcome(run->sig, true, pa->name + pa->argsSummary + QStringLiteral(" — ") + what);
        m_turnToolActions.append(pa->name + pa->argsSummary + QStringLiteral(" — ") + what);
        QJsonObject payload;
        payload["id"] = pa->id;
        payload["name"] = pa->name;
        payload["args"] = pa->args;
        payload["content"] = content;
        m_pendingToolResults.append(payload);
        maybeResumeAfterApprovals();
    }
    if (!turnActive()) settleStopButton();
}

void AIPanel::stopRunningCommands(const QString &reason, bool now) {
    for (const auto &pa : qAsConst(m_commandCards)) {
        if (!pa || !pa->command || pa->command->state != CommandRun::State::Running) continue;
        AgentCommand::ProcessRunner *r = pa->command->runner;
        if (!r || !r->isRunning()) continue;
        if (now) r->killNow(reason);
        else r->stop(reason);
        refreshCommandCardWidgets(pa);
    }
}

int AIPanel::commandsRunningOfThisTurn() const {
    int n = 0;
    for (const auto &pa : m_commandCards)
        if (pa && pa->command && pa->command->state == CommandRun::State::Running
            && pa->serial == m_turnSerial)
            ++n;
    return n;
}

bool AIPanel::commandsStoppable() const {
    for (const auto &pa : m_commandCards)
        if (pa && pa->command && pa->command->state == CommandRun::State::Running
            && pa->command->runner && !pa->command->runner->stopRequested())
            return true;
    return false;
}

void AIPanel::forgetCommandCards(const void *conversation) {
    for (int i = m_commandCards.size() - 1; i >= 0; --i) {
        const auto &pa = m_commandCards.at(i);
        if (!pa || !pa->command) {
            m_commandCards.remove(i);
            continue;
        }
        if (conversation && pa->command->conversation != conversation) continue;
        if (pa->command->state == CommandRun::State::Running) {
            // Still ending (it was stopped): kept until it has, drawn nowhere.
            pa->command->conversation = nullptr;
            continue;
        }
        m_commandCards.remove(i);
    }
    if (!conversation) {
        m_allowedCommands.clear();
        return;
    }
    const QString prefix = QString::number(quintptr(conversation), 16) + QLatin1Char('\n');
    for (auto it = m_allowedCommands.begin(); it != m_allowedCommands.end();) {
        if (it->startsWith(prefix)) it = m_allowedCommands.erase(it);
        else ++it;
    }
}

void AIPanel::showCommandLog(const QString &path) {
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) {
        setStatus(tr("The saved output could not be opened: %1").arg(QDir::toNativeSeparators(path)), true);
        return;
    }
    const QString text = QString::fromUtf8(f.readAll());
    auto *dlg = new QDialog(this);
    dlg->setAttribute(Qt::WA_DeleteOnClose);
    dlg->setObjectName(QStringLiteral("commandLogViewer"));
    dlg->setWindowTitle(tr("Command output"));
    auto *lay = new QVBoxLayout(dlg);
    auto *pathLbl = new QLabel(QDir::toNativeSeparators(path), dlg);
    pathLbl->setTextInteractionFlags(Qt::TextSelectableByMouse);
    lay->addWidget(pathLbl);
    auto *view = new QPlainTextEdit(dlg);
    view->setReadOnly(true);
    view->setLineWrapMode(QPlainTextEdit::NoWrap);
    view->setUndoRedoEnabled(false);
    view->setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));
    view->setPlainText(text);
    lay->addWidget(view, 1);
    auto *buttons = new QDialogButtonBox(QDialogButtonBox::Close, dlg);
    connect(buttons, &QDialogButtonBox::rejected, dlg, &QDialog::close);
    lay->addWidget(buttons);
    dlg->resize(820, 560);
    dlg->setModal(false);
    dlg->show();
}

void AIPanel::hideEvent(QHideEvent *event) {
    QWidget::hideEvent(event);
    if (event->spontaneous() || !commandsStoppable()) return;
    // Decided once the hide has settled: the panel itself is closed while
    // its window still shows (a minimised or closing window is not a close
    // of the panel; quitting is handled on its own).
    QTimer::singleShot(0, this, [this]() {
        if (isVisible()) return;
        QWidget *top = window();
        if (top && top != this && (!top->isVisible() || top->isMinimized())) return;
        stopRunningCommands(QStringLiteral("panel-closed"));
    });
}
