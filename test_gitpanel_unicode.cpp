// SPDX-License-Identifier: GPL-3.0-or-later
//
// test_gitpanel_unicode — the Git panel with Hindi file names and content,
// driven against a real temporary repository.
//
// 1. Inline diff: git's default core.quotePath printed the header as
//    "diff --git "a/\340\244\260..."". The panel now runs git with
//    core.quotePath=false, so the header names the file.
// 2. Files read for the diff (working copy of a changed file, body of an
//    untracked file) went through a bare QTextStream, i.e. the system code
//    page: on Windows Hindi became "?". Checked with the locale codec forced
//    to windows-1252.

#include "src/gitpanel.h"

#include <QApplication>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QFileInfo>
#include <QPlainTextEdit>
#include <QProcess>
#include <QStandardPaths>
#include <QTextCodec>
#include <QPushButton>
#include <QTemporaryDir>
#include <QTreeWidget>
#include <cstdio>
#include <functional>

static int g_pass = 0, g_fail = 0;
static void check(const QString &what, bool ok, const QString &detail = QString()) {
    if (ok) {
        ++g_pass;
        std::printf("  [PASS] %s\n", qPrintable(what));
    } else {
        ++g_fail;
        std::printf("  [FAIL] %s\n", qPrintable(what));
        if (!detail.isEmpty()) std::printf("         %s\n", qPrintable(detail.left(1500)));
    }
}

static QString g_repo;

static bool git(const QStringList &args) {
    QProcess p;
    p.setWorkingDirectory(g_repo);
    p.start("git", args);
    const bool ok = p.waitForStarted(5000) && p.waitForFinished(15000) &&
                    p.exitStatus() == QProcess::NormalExit && p.exitCode() == 0;
    if (!ok) std::printf("  git %s failed: %s\n", qPrintable(args.join(' ')),
                         p.readAllStandardError().constData());
    return ok;
}

static void put(const QString &rel, const QByteArray &bytes) {
    const QString p = g_repo + "/" + rel;
    QDir().mkpath(QFileInfo(p).absolutePath());
    QFile f(p);
    f.open(QIODevice::WriteOnly);
    f.write(bytes);
}

static bool waitFor(const std::function<bool()> &cond, int ms = 10000) {
    QElapsedTimer t;
    t.start();
    while (t.elapsed() < ms) {
        if (cond()) return true;
        QApplication::processEvents(QEventLoop::AllEvents, 30);
    }
    return cond();
}

// Same roles as gitpanel.cpp's anonymous enum.
static const int kKindRole = Qt::UserRole + 1;
static const int kPathRole = Qt::UserRole + 2;
static const int kKindFile = 2;

static QTreeWidgetItem *findFileRow(GitPanel *panel, const QString &path, QTreeWidget **treeOut) {
    for (QTreeWidget *tree : panel->findChildren<QTreeWidget *>()) {
        QTreeWidgetItemIterator it(tree);
        for (; *it; ++it) {
            if ((*it)->data(0, kKindRole).toInt() == kKindFile &&
                (*it)->data(0, kPathRole).toString() == path) {
                if (treeOut) *treeOut = tree;
                return *it;
            }
        }
    }
    return nullptr;
}

static QPlainTextEdit *diffViewOf(GitPanel *panel) {
    for (QPlainTextEdit *e : panel->findChildren<QPlainTextEdit *>())
        if (e->isReadOnly()) return e;
    return nullptr;
}

static const QString kReport = QString::fromUtf8("रिपोर्ट २०२६.txt");
static const QByteArray kBodyV2 = QString::fromUtf8("नमस्ते दुनिया\nक्षत्रिय श्रम कर्म\n").toUtf8();

static void testInlineDiffHeader(GitPanel *panel) {
    std::printf("=== inline diff header names the Hindi file ===\n");
    QTreeWidget *tree = nullptr;
    QTreeWidgetItem *row = nullptr;
    check("changed Hindi file is listed",
          waitFor([&] { return (row = findFileRow(panel, kReport, &tree)) != nullptr; }));
    QPlainTextEdit *view = diffViewOf(panel);
    check("diff view exists", view != nullptr);
    if (!row || !view) return;
    tree->setCurrentItem(row);
    waitFor([&] { return view->toPlainText().contains("@@"); });
    const QString text = view->toPlainText();
    check("diff header names the file", text.contains("diff --git a/" + kReport + " b/" + kReport),
          text);
    check("no octal escapes in the header", !text.contains("\\340"), text);
    check("Hindi content line shown", text.contains(QString::fromUtf8("+नमस्ते दुनिया")), text);
}

// ASCII file names in this section: on Linux a forced locale codec also
// re-encodes file names and process arguments (Windows passes both as
// UTF-16), which is not what is under test here.
static void testWorkingCopyDecodedAsUtf8(GitPanel *panel) {
    std::printf("=== working copy read as UTF-8 under an ANSI locale ===\n");
    const QString changed = "hindi-body.txt";
    const QString fresh = "hindi-new.txt";
    const QString body = QString::fromUtf8("पहली पंक्ति\nदूसरी पंक्ति\n");
    put(fresh, body.toUtf8());
    put(changed, body.toUtf8());

    QTextCodec *const oldLocale = QTextCodec::codecForLocale();
    QTextCodec::setCodecForLocale(QTextCodec::codecForName("windows-1252"));
    panel->refresh(g_repo);

    QString right;
    auto conn = QObject::connect(panel, &GitPanel::openDiffInTabWithGit,
                     [&](const QString &, const QString &, const QString &r, const QString &,
                         const QString &) { right = r; });
    QTreeWidget *tree = nullptr;
    QTreeWidgetItem *row = nullptr;
    waitFor([&] { return (row = findFileRow(panel, changed, &tree)) != nullptr; });
    if (row) emit tree->itemDoubleClicked(row, 0);
    check("double-click: diff tab gets the Hindi working copy", right == body, right);

    // An untracked file: the inline diff shows its body as added lines.
    QTreeWidgetItem *newRow = findFileRow(panel, fresh, &tree);
    QPlainTextEdit *view = diffViewOf(panel);
    if (newRow && view) {
        tree->setCurrentItem(newRow);
        waitFor([&] { return view->toPlainText().contains("+++ b/" + fresh); });
    }
    const QString text = view ? view->toPlainText() : QString();
    check("untracked file: Hindi body shown as UTF-8",
          text.contains(QString::fromUtf8("+पहली पंक्ति")), text);
    QObject::disconnect(conn);
    QTextCodec::setCodecForLocale(oldLocale);
}

// History rows cut the subject at 60 UTF-16 units: mid-conjunct, mid-emoji,
// and with no sign that anything was cut.
static void testHistorySubjectElided(GitPanel *panel) {
    std::printf("=== history row: long Hindi subject elided between clusters ===\n");
    QString subject;
    while (subject.size() < 90) subject += QString::fromUtf8("क्षत्रिय श्रम 😀 ");
    subject = subject.trimmed();  // git drops trailing spaces from a subject
    put("history.txt", "h\n");
    git({"add", "history.txt"});
    git({"commit", "-q", "-m", subject});
    auto *toggle = panel->findChild<QPushButton *>(QStringLiteral("gitHistoryToggle"));
    check("the History toggle exists", toggle != nullptr);
    if (!toggle) return;
    toggle->click();
    QTreeWidgetItem *row = nullptr;
    waitFor([&] {
        for (QTreeWidget *t : panel->findChildren<QTreeWidget *>())
            for (int i = 0; i < t->topLevelItemCount(); ++i)
                if (t->topLevelItem(i)->toolTip(0).startsWith(subject)) row = t->topLevelItem(i);
        return row != nullptr;
    });
    check("history row found", row != nullptr);
    if (!row) return;
    const QString text = row->text(0);
    const int a = text.indexOf("  ") + 2;
    const int b = text.lastIndexOf(QString::fromUtf8("  ·  "));
    const QString shown = text.mid(a, b - a);
    check("history subject ends with an ellipsis", shown.endsWith(QChar(0x2026)), shown);
    const QString kept = shown.endsWith(QChar(0x2026)) ? shown.chopped(1) : shown;
    const QChar last = kept.isEmpty() ? QChar() : kept.at(kept.size() - 1);
    check("history subject is a clean prefix (no split emoji / virama / vowel sign)",
          subject.startsWith(kept) && shown.size() <= 60 && !last.isHighSurrogate() &&
              last.combiningClass() != 9 && !subject.at(kept.size()).isMark(),
          shown);
    toggle->click();
}

// UTF-16 files with CRLF. The working copy was read through a Text-mode
// QIODevice, which drops every 0x0D BYTE before decoding, and U+090D (ऍ),
// U+010D (č) and U+0D05 (അ) all contain one in UTF-16. The diff must show
// the text the old QTextStream read gave: decoded, then '\r' removed.
static QByteArray utf16(const QString &s, bool le) {
    QByteArray b(le ? "\xFF\xFE" : "\xFE\xFF");
    for (const QChar c : s) {
        const char hi = char(c.unicode() >> 8), lo = char(c.unicode() & 0xFF);
        b.append(le ? lo : hi);
        b.append(le ? hi : lo);
    }
    return b;
}

static void testUtf16CrlfWorkingCopy(GitPanel *panel) {
    std::printf("=== UTF-16 / CRLF working copy read intact ===\n");
    const QString text = QString::fromUtf8("a\r\nऍb č അ\r\nlast\r\n");
    const QString want = QString::fromUtf8("a\nऍb č അ\nlast\n");
    put("u16le-crlf.txt", utf16(text, true));
    put("u16be-crlf.txt", utf16(text, false));
    put("u8-crlf.txt", text.toUtf8());
    panel->refresh(g_repo);
    QString right;
    auto conn = QObject::connect(panel, &GitPanel::openDiffInTabWithGit,
                     [&](const QString &, const QString &, const QString &r, const QString &,
                         const QString &) { right = r; });
    for (const char *n : {"u16le-crlf.txt", "u16be-crlf.txt", "u8-crlf.txt"}) {
        QTreeWidget *tree = nullptr;
        QTreeWidgetItem *row = nullptr;
        waitFor([&] { return (row = findFileRow(panel, n, &tree)) != nullptr; });
        right.clear();
        if (row) emit tree->itemDoubleClicked(row, 0);
        check(QString("double-click %1: text decoded, CRs removed").arg(n), right == want, right);
    }
    QObject::disconnect(conn);
    // Untracked UTF-16LE CRLF file: the synthetic diff body.
    put("u16-new.txt", utf16(text, true));
    panel->refresh(g_repo);
    QTreeWidget *tree = nullptr;
    QTreeWidgetItem *row = nullptr;
    waitFor([&] { return (row = findFileRow(panel, "u16-new.txt", &tree)) != nullptr; });
    QPlainTextEdit *view = diffViewOf(panel);
    if (row && view) {
        tree->setCurrentItem(row);
        waitFor([&] { return view->toPlainText().contains("+++ b/u16-new.txt"); });
    }
    const QString diff = view ? view->toPlainText() : QString();
    check("untracked UTF-16LE CRLF file: body lines intact",
          diff.contains(QString::fromUtf8("+ऍb č അ")) && diff.contains("+last"), diff);
}

int main(int argc, char *argv[]) {
    QTemporaryDir home;
    qputenv("HOME", home.path().toUtf8());
    qputenv("XDG_CONFIG_HOME", (home.path() + "/.config").toUtf8());
    qputenv("APPDATA", (home.path() + "/AppData").toUtf8());
    qputenv("USERPROFILE", home.path().toUtf8());
    qputenv("GIT_CONFIG_GLOBAL", (home.path() + "/no-gitconfig").toUtf8());
    qputenv("GIT_CONFIG_NOSYSTEM", "1");
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QApplication app(argc, argv);
    setvbuf(stdout, nullptr, _IONBF, 0);

    if (QStandardPaths::findExecutable("git").isEmpty()) {
        std::printf("  [SKIP] git not found on PATH\n");
        return 0;
    }
    QTemporaryDir repo;
    g_repo = QDir(repo.path()).canonicalPath();
    if (!git({"init", "-q"})) return 1;
    git({"config", "user.email", "test@example.invalid"});
    git({"config", "user.name", "Notepatra Test"});
    git({"config", "commit.gpgsign", "false"});
    git({"config", "core.autocrlf", "false"});
    put(kReport, "v1\n");
    put("hindi-body.txt", "v1\n");
    for (const char *n : {"u16le-crlf.txt", "u16be-crlf.txt", "u8-crlf.txt"}) put(n, "v1\n");
    git({"add", "-A"});
    if (!git({"commit", "-q", "-m", "c1"})) return 1;
    put(kReport, kBodyV2);

    GitPanel *panel = new GitPanel;
    panel->resize(500, 700);
    panel->show();
    panel->refresh(g_repo);

    testInlineDiffHeader(panel);
    testWorkingCopyDecodedAsUtf8(panel);
    testHistorySubjectElided(panel);
    testUtf16CrlfWorkingCopy(panel);

    delete panel;
    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail ? 1 : 0;
}
