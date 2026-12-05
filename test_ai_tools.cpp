// test_ai_tools.cpp — verify agentic file-reading tools are wired safely
// against the workspace root. Catches regressions in the path-safety
// layer (workspace anchor, symlink resolve, hardcoded deny-list) and
// verifies tool execution returns properly-shaped JSON results.
//
// Three layers tested:
//   1. AiTools::isHardDenied — hardcoded credential-path filter
//   2. AiTools::resolveSafePath — workspace anchor + canonicalize
//   3. AiTools::execute — read_file / list_dir end-to-end
//
// v0.1.35 ship requirement.

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QString>
#include <QTemporaryDir>
#include <cstdio>

#include "agent_repeat_guard.h"
#include "ai_tools.h"
#include "ai_context_budget.h"
#include "git_tools.h"

static int g_pass = 0;
static int g_fail = 0;

static void check(const char *label, bool ok) {
    if (ok) { ++g_pass; fprintf(stdout, "  ok   %s\n", label); }
    else    { ++g_fail; fprintf(stderr, "  FAIL %s\n", label); }
}

static void writeFile(const QString &path, const QByteArray &content) {
    QFile f(path);
    f.open(QFile::WriteOnly);
    f.write(content);
    f.close();
}

int main(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);

    // ── Layer 1: isHardDenied — credential pattern matching ──────────
    {
        check("denies ~/.ssh/id_rsa",       AiTools::isHardDenied("/home/u/.ssh/id_rsa"));
        check("denies ~/.ssh/id_ed25519",   AiTools::isHardDenied("/home/u/.ssh/id_ed25519"));
        check("denies ~/.ssh/id_rsa.pub",   AiTools::isHardDenied("/home/u/.ssh/id_rsa.pub"));
        check("denies ~/.gnupg/pubring.kbx",AiTools::isHardDenied("/home/u/.gnupg/pubring.kbx"));
        check("denies ~/.aws/credentials",  AiTools::isHardDenied("/home/u/.aws/credentials"));
        check("denies ~/.netrc",            AiTools::isHardDenied("/home/u/.netrc"));
        check("denies /etc/passwd",         AiTools::isHardDenied("/etc/passwd"));
        check("denies /etc/shadow",         AiTools::isHardDenied("/etc/shadow"));
        check("denies *.pem",               AiTools::isHardDenied("/home/u/cert.pem"));
        check("denies *.key",               AiTools::isHardDenied("/home/u/server.key"));
        check("denies authorized_keys",     AiTools::isHardDenied("/home/u/.ssh/authorized_keys"));
        check("denies known_hosts",         AiTools::isHardDenied("/home/u/.ssh/known_hosts"));
        check("denies .npmrc",              AiTools::isHardDenied("/home/u/.npmrc"));
        check("denies docker config.json",  AiTools::isHardDenied("/home/u/.docker/config.json"));
        // v0.1.106 SECURITY — dotenv / secrets / Terraform credential files.
        // isHardDenied gates read_file BEFORE it reads, so these never leak.
        check("denies .env",                AiTools::isHardDenied("/home/u/myproj/.env"));
        check("denies .env.local",          AiTools::isHardDenied("/home/u/myproj/.env.local"));
        check("denies .env.production",     AiTools::isHardDenied("/home/u/myproj/.env.production"));
        // <name>.env convention — the leading-"/.env" match misses these.
        check("denies app.env",             AiTools::isHardDenied("/home/u/myproj/app.env"));
        check("denies database.env",        AiTools::isHardDenied("/home/u/myproj/config/database.env"));
        check("denies app.env.bak",         AiTools::isHardDenied("/home/u/myproj/app.env.bak"));
        check("denies secrets.json",        AiTools::isHardDenied("/home/u/myproj/secrets.json"));
        check("denies *.tfvars",            AiTools::isHardDenied("/home/u/myproj/prod.tfvars"));
        check("denies *.tfstate",           AiTools::isHardDenied("/home/u/myproj/terraform.tfstate"));

        // Negatives — these should NOT be denied
        check("allows project README.md",   !AiTools::isHardDenied("/home/u/myproj/README.md"));
        check("allows project src/main.rs", !AiTools::isHardDenied("/home/u/myproj/src/main.rs"));
        check("allows project assh.txt",    !AiTools::isHardDenied("/home/u/myproj/assh.txt"));
        check("allows non-cred .pem-named-dir/file.txt",
              !AiTools::isHardDenied("/home/u/myproj/test.pem.txt"));
    }

    // ── Layer 2: resolveSafePath — workspace anchor ──────────────────
    QTemporaryDir tmp;
    if (!tmp.isValid()) {
        fprintf(stderr, "FAIL: couldn't create temp workspace\n");
        return 1;
    }
    const QString ws = tmp.path();
    QDir(ws).mkpath("src");
    writeFile(ws + "/README.md", "# Hello\nThis is a project.\n");
    writeFile(ws + "/src/main.rs", "fn main() { println!(\"hi\"); }\n");

    {
        QString out;
        QString err;
        check("resolves README.md inside workspace",
              AiTools::resolveSafePath("README.md", ws, &out, &err)
              && out.endsWith("README.md"));
        check("resolves src/main.rs inside workspace",
              AiTools::resolveSafePath("src/main.rs", ws, &out, &err)
              && out.endsWith("main.rs"));
        check("resolves \".\" to workspace root",
              AiTools::resolveSafePath(".", ws, &out, &err)
              && QDir(out).canonicalPath() == QDir(ws).canonicalPath());

        out.clear(); err.clear();
        check("REJECTS ../../etc/passwd traversal",
              !AiTools::resolveSafePath("../../etc/passwd", ws, &out, &err));
        check("  errorKind = outside_workspace or not_found",
              err == "outside_workspace" || err == "not_found");

        out.clear(); err.clear();
        check("REJECTS absolute path outside workspace",
              !AiTools::resolveSafePath("/etc/passwd", ws, &out, &err));

        out.clear(); err.clear();
        check("REJECTS empty path",
              !AiTools::resolveSafePath("", ws, &out, &err));

        out.clear(); err.clear();
        check("REJECTS missing file (not_found)",
              !AiTools::resolveSafePath("nonexistent.txt", ws, &out, &err)
              && err == "not_found");
    }

    // ── run_sql csv_path confinement (v0.1.119 MCP fix) ──────────────
    // The MCP run_sql host lambda confines csv_path with the SAME predicate:
    //   AiTools::resolveSafePath(csvPath, wsRoot, ...) && QFileInfo(c).isFile()
    // Pin that exact contract so csv_path can't become a file-read escape.
    {
        writeFile(ws + "/data.csv", "id,name\n1,a\n");
        QDir(ws).mkpath("subdir");
        auto csvAllowed = [&](const QString &p) {
            QString c, e;
            return AiTools::resolveSafePath(p, ws, &c, &e)
                   && QFileInfo(c).isFile();
        };
        check("csv_path: in-workspace regular file allowed",
              csvAllowed("data.csv"));
        check("csv_path: ../../etc/passwd traversal rejected",
              !csvAllowed("../../etc/passwd"));
        check("csv_path: absolute /etc/passwd rejected",
              !csvAllowed("/etc/passwd"));
        check("csv_path: a directory (not a regular file) rejected",
              !csvAllowed("subdir"));
        check("csv_path: empty-workspace-root rejects everything",
              [&] { QString c, e;
                    return !(AiTools::resolveSafePath("data.csv", QString(),
                                                      &c, &e)
                             && QFileInfo(c).isFile()); }());
    }

    // ── Layer 3: execute — read_file end-to-end ──────────────────────
    {
        AiTools::ToolCall call;
        call.id = "t1";
        call.name = "read_file";
        QJsonObject args;
        args["path"] = "README.md";
        call.args = args;

        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("read_file: ok=true on README.md", !r.isError);
        QJsonDocument jd = QJsonDocument::fromJson(r.content.toUtf8());
        QJsonObject body = jd.object();
        check("  body.ok == true", body.value("ok").toBool());
        QJsonObject result = body.value("result").toObject();
        check("  result.path == README.md", result.value("path").toString() == "README.md");
        check("  result.content contains '# Hello'",
              result.value("content").toString().contains("# Hello"));
        check("  result.content has line numbers",
              result.value("content").toString().contains("\t# Hello"));
        check("  result.lines_emitted >= 2", result.value("lines_emitted").toInt() >= 2);
    }

    // Read with offset/limit pagination
    {
        // Write a 50-line file, ask for lines 10-15
        QString path = ws + "/log.txt";
        QString text;
        for (int i = 1; i <= 50; ++i)
            text += QString("line %1\n").arg(i);
        writeFile(path, text.toUtf8());

        AiTools::ToolCall call;
        call.name = "read_file";
        QJsonObject args;
        args["path"] = "log.txt";
        args["offset"] = 10;
        args["limit"] = 5;
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("read_file with offset+limit: ok=true", !r.isError);
        QJsonObject result = QJsonDocument::fromJson(r.content.toUtf8())
                                .object().value("result").toObject();
        check("  lines_emitted == 5", result.value("lines_emitted").toInt() == 5);
        check("  total_lines == 50", result.value("total_lines").toInt() == 50);
        check("  truncated == true", result.value("truncated").toBool());
        check("  content includes 'line 10'",
              result.value("content").toString().contains("line 10"));
        check("  content does NOT include 'line 9'",
              !result.value("content").toString().contains("line 9\n"));
        check("  next_offset == 15", result.value("next_offset").toInt() == 15);
        check("  hint says continue with offset=15",
              result.value("hint").toString().contains("offset=15"));
    }

    // read_file byte cap: a wide file stops at 32 KB on a line boundary and
    // says where to continue; reading from next_offset picks up from there.
    {
        const QString path = ws + "/wide.txt";
        QByteArray text;
        for (int i = 1; i <= 1000; ++i)
            text += QByteArray("row ") + QByteArray::number(i) + " " + QByteArray(200, 'w') + "\n";
        writeFile(path, text);
        AiTools::ToolCall call;
        call.name = "read_file";
        call.args = QJsonObject{{"path", "wide.txt"}};
        const AiTools::ToolResult r = AiTools::execute(call, ws);
        const QJsonObject res = QJsonDocument::fromJson(r.content.toUtf8())
                                    .object().value("result").toObject();
        const QString content = res.value("content").toString();
        const int next = res.value("next_offset").toInt();
        check("read_file byte cap: ok", !r.isError);
        check("read_file byte cap: output within 32 KB", content.toUtf8().size() <= 32 * 1024);
        check("read_file byte cap: truncated with next_offset",
              res.value("truncated").toBool() && next > 1 && next < 1000);
        check("read_file byte cap: emitted lines end right before next_offset",
              res.value("lines_emitted").toInt() == next - 1 && content.endsWith("\n"));
        check("read_file byte cap: hint names the byte cap and offset",
              res.value("hint").toString().contains("bytes")
                  && res.value("hint").toString().contains(QString("offset=%1").arg(next)));
        call.args = QJsonObject{{"path", "wide.txt"}, {"offset", next}};
        const QJsonObject res2 = QJsonDocument::fromJson(AiTools::execute(call, ws).content.toUtf8())
                                     .object().value("result").toObject();
        check("read_file byte cap: continuing from next_offset starts at that row",
              res2.value("content").toString().contains(QString("\trow %1 ").arg(next)));
        // The host passes the window-derived cap on the whole result as
        // sent, in tokens; the result is measured, so it is never cut again
        // when it is inserted.
        call.args = QJsonObject{{"path", "wide.txt"}, {"_notepatra_max_tokens", 1500}};
        const AiTools::ToolResult r3 = AiTools::execute(call, ws);
        const QJsonObject res3 = QJsonDocument::fromJson(r3.content.toUtf8())
                                     .object().value("result").toObject();
        const QString c3 = res3.value("content").toString();
        const int next3 = res3.value("next_offset").toInt();
        check("read_file host cap: the result as sent is within the cap",
              AiContextBudget::resultTokens(r3.content) <= 1500);
        check("read_file host cap: a result at the cap passes the insertion cap unchanged",
              AiContextBudget::shrinkToolResult(r3.content, 1500) == r3.content);
        check("read_file host cap: line boundary + next_offset + hint",
              c3.endsWith("\n") && next3 == 1 + res3.value("lines_emitted").toInt()
                  && res3.value("hint").toString().contains(QString("offset=%1").arg(next3)));
        call.args = QJsonObject{{"path", "wide.txt"}, {"_notepatra_max_tokens", 10000000}};
        const QJsonObject res4 = QJsonDocument::fromJson(AiTools::execute(call, ws).content.toUtf8())
                                     .object().value("result").toObject();
        check("read_file host cap: cannot be raised above 32 KB",
              res4.value("content").toString().toUtf8().size() <= 32 * 1024);
    }

    // read_file where not even one line fits the window cap: the first line
    // is kept (cut and marked) and next_offset always moves on.
    {
        // ASCII: a 2000-character line 10.
        QByteArray text;
        for (int i = 1; i <= 12; ++i)
            text += (i >= 10 ? QByteArray(2000, 'x') : QByteArray("short line")) + "\n";
        writeFile(QDir(ws).filePath("longline.txt"), text);
        AiTools::ToolCall call;
        call.name = "read_file";
        call.args = QJsonObject{{"path", "longline.txt"}, {"offset", 10},
                                {"_notepatra_max_tokens", 300}};
        const AiTools::ToolResult r = AiTools::execute(call, ws);
        const QJsonObject res = QJsonDocument::fromJson(r.content.toUtf8())
                                    .object().value("result").toObject();
        std::printf("  [info] ASCII long line: lines_emitted=%d next_offset=%d\n",
                    res.value("lines_emitted").toInt(), res.value("next_offset").toInt());
        check("read_file zero-line ASCII: the first line is kept, cut and marked",
              res.value("lines_emitted").toInt() == 1 && res.value("line_cut").toBool()
                  && res.value("content").toString().startsWith(QString("%1\txxxx").arg(10, 6)));
        check("read_file zero-line ASCII: next_offset is 11, not 10",
              res.value("next_offset").toInt() == 11
                  && res.value("hint").toString().contains("offset=11")
                  && res.value("hint").toString().contains("too long"));
        check("read_file zero-line ASCII: within the cap",
              AiContextBudget::resultTokens(r.content) <= 300);
        // CJK: line 3 is 1990 characters; the cap a 4096 window gives.
        QByteArray cjk = "one\ntwo\n";
        for (int i = 0; i < 1990; ++i) cjk += "\xE6\xBC\xA2";
        cjk += "\nfour\n";
        writeFile(QDir(ws).filePath("cjk.txt"), cjk);
        call.args = QJsonObject{{"path", "cjk.txt"}, {"offset", 3},
                                {"_notepatra_max_tokens", AiContextBudget::readFileTokenCap(4096)}};
        const AiTools::ToolResult rc = AiTools::execute(call, ws);
        const QJsonObject resc = QJsonDocument::fromJson(rc.content.toUtf8())
                                     .object().value("result").toObject();
        std::printf("  [info] CJK long line: lines_emitted=%d next_offset=%d\n",
                    resc.value("lines_emitted").toInt(), resc.value("next_offset").toInt());
        check("read_file zero-line CJK: the first line is kept, cut and marked",
              resc.value("lines_emitted").toInt() == 1 && resc.value("line_cut").toBool()
                  && resc.value("content").toString().contains(QString::fromUtf8("\xE6\xBC\xA2")));
        check("read_file zero-line CJK: next_offset is 4, not 3", resc.value("next_offset").toInt() == 4);
        call.args = QJsonObject{{"path", "cjk.txt"}, {"offset", 4},
                                {"_notepatra_max_tokens", AiContextBudget::readFileTokenCap(4096)}};
        check("read_file zero-line CJK: continuing shows line 4",
              QJsonDocument::fromJson(AiTools::execute(call, ws).content.toUtf8()).object()
                  .value("result").toObject().value("content").toString().contains("\tfour"));
    }

    // A call that copies a shortened history entry ("_omitted") is refused
    // before it can, e.g., write a file without its content.
    {
        writeFile(QDir(ws).filePath("keep.txt"), "precious\n");
        AiTools::ToolCall call;
        call.name = "write_file";
        call.args = QJsonObject{{"path", "keep.txt"}, {"_omitted", "content, 3000 chars"}};
        const AiTools::ToolResult r = AiTools::execute(call, ws);
        QFile f(QDir(ws).filePath("keep.txt"));
        f.open(QIODevice::ReadOnly);
        check("_omitted call: refused", r.isError && r.errorKind == "invalid_args");
        check("_omitted call: the file is untouched", f.readAll() == "precious\n");
    }

    // Read outside workspace → error.
    // On Linux: /etc/passwd exists; canonicalize succeeds; workspace
    //   anchor check fails → "outside_workspace" (or "denied" via
    //   the hardcoded /etc/passwd entry in the deny-list).
    // On Windows: /etc/passwd doesn't exist; canonicalFilePath()
    //   returns empty → "not_found" before workspace check.
    // Both are correct refusals — test accepts all three.
    {
        AiTools::ToolCall call;
        call.id = "t-deny";
        call.name = "read_file";
        QJsonObject args;
        args["path"] = "/etc/passwd";
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("read_file('/etc/passwd'): isError=true", r.isError);
        check("  errorKind is a refusal (outside_workspace / denied / not_found)",
              r.errorKind == "outside_workspace"
              || r.errorKind == "denied"
              || r.errorKind == "not_found");
    }

    // Binary file → error_kind: binary
    {
        QString path = ws + "/blob.bin";
        QByteArray bin;
        for (int i = 0; i < 1000; ++i) {
            bin.append(char(i % 256));
        }
        writeFile(path, bin);

        AiTools::ToolCall call;
        call.name = "read_file";
        QJsonObject args;
        args["path"] = "blob.bin";
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("read_file(binary): isError=true", r.isError);
        check("  errorKind == binary", r.errorKind == "binary");
    }

    // Layer 3: list_dir
    {
        AiTools::ToolCall call;
        call.id = "ld1";
        call.name = "list_dir";
        QJsonObject args;
        args["path"] = ".";
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("list_dir('.'): ok=true", !r.isError);
        QJsonObject result = QJsonDocument::fromJson(r.content.toUtf8())
                                .object().value("result").toObject();
        const QJsonArray entries = result.value("entries").toArray();
        // Expect README.md, src dir, log.txt, blob.bin = 4 entries
        check("  entries >= 4", entries.size() >= 4);

        // Check every entry has name + type
        bool allShaped = true;
        for (const QJsonValue &ev : entries) {
            QJsonObject e = ev.toObject();
            if (!e.contains("name") || !e.contains("type")) {
                allShaped = false;
                break;
            }
        }
        check("  all entries have name + type", allShaped);
    }

    // list_dir on a subdir
    {
        AiTools::ToolCall call;
        call.name = "list_dir";
        QJsonObject args;
        args["path"] = "src";
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("list_dir('src'): ok=true", !r.isError);
        QJsonObject result = QJsonDocument::fromJson(r.content.toUtf8())
                                .object().value("result").toObject();
        check("  src has 1 entry (main.rs)",
              result.value("entries").toArray().size() == 1);
    }

    // Filter junk dirs (.git, node_modules, etc.) from list_dir output
    {
        QDir(ws).mkpath(".git");
        QDir(ws).mkpath("node_modules");
        AiTools::ToolCall call;
        call.name = "list_dir";
        QJsonObject args;
        args["path"] = ".";
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        QJsonObject result = QJsonDocument::fromJson(r.content.toUtf8())
                                .object().value("result").toObject();
        const QJsonArray entries = result.value("entries").toArray();
        bool sawGit = false;
        bool sawNodeModules = false;
        for (const QJsonValue &ev : entries) {
            const QString n = ev.toObject().value("name").toString();
            if (n == ".git") sawGit = true;
            if (n == "node_modules") sawNodeModules = true;
        }
        check("list_dir filters .git",        !sawGit);
        check("list_dir filters node_modules", !sawNodeModules);
    }

    // ── v0.1.39: write_file ───────────────────────────────────────────
    {
        AiTools::ToolCall call;
        call.name = "write_file";
        QJsonObject args;
        args["path"]    = "new/hello.py";
        args["content"] = "print('hi')\n";
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("write_file: creates new file (default overwrite)", !r.isError);
        QJsonObject result = QJsonDocument::fromJson(r.content.toUtf8())
                                .object().value("result").toObject();
        check("  result.created == true (new file)", result.value("created").toBool());
        check("  result.bytes_written == 12", result.value("bytes_written").toInt() == 12);
        check("  result.mode == overwrite", result.value("mode").toString() == "overwrite");
        check("  result.abs_path is absolute",
              QDir::isAbsolutePath(result.value("abs_path").toString()));
        // Verify the file actually exists with correct content.
        QFile fread(ws + "/new/hello.py");
        fread.open(QFile::ReadOnly);
        check("  file on disk has expected content",
              fread.readAll() == QByteArray("print('hi')\n"));
        fread.close();
    }

    // write_file mode=create with a new path → ok, created=true
    {
        AiTools::ToolCall call;
        call.name = "write_file";
        QJsonObject args;
        args["path"]    = "fresh.txt";
        args["content"] = "fresh\n";
        args["mode"]    = "create";
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("write_file mode=create on new path: ok", !r.isError);
    }

    // write_file mode=create on existing path → error_kind:exists
    {
        AiTools::ToolCall call;
        call.name = "write_file";
        QJsonObject args;
        args["path"]    = "fresh.txt";
        args["content"] = "different\n";
        args["mode"]    = "create";
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("write_file mode=create on existing: errors", r.isError);
        check("  errorKind == exists", r.errorKind == "exists");
    }

    // write_file mode=overwrite → succeeds, created=false
    {
        AiTools::ToolCall call;
        call.name = "write_file";
        QJsonObject args;
        args["path"]    = "fresh.txt";
        args["content"] = "v2\n";
        args["mode"]    = "overwrite";
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("write_file mode=overwrite: ok", !r.isError);
        QJsonObject result = QJsonDocument::fromJson(r.content.toUtf8())
                                .object().value("result").toObject();
        check("  result.created == false (was already there)",
              !result.value("created").toBool());
    }

    // write_file mode=append → adds to end
    {
        AiTools::ToolCall call;
        call.name = "write_file";
        QJsonObject args;
        args["path"]    = "fresh.txt";
        args["content"] = "tail\n";
        args["mode"]    = "append";
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("write_file mode=append: ok", !r.isError);
        QFile fread(ws + "/fresh.txt");
        fread.open(QFile::ReadOnly);
        check("  on-disk content is concatenation",
              fread.readAll() == QByteArray("v2\ntail\n"));
        fread.close();
    }

    // write_file traversal attempt → denied / outside_workspace
    {
        AiTools::ToolCall call;
        call.name = "write_file";
        QJsonObject args;
        args["path"]    = "../escape.txt";
        args["content"] = "x";
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("write_file('../escape.txt'): refused", r.isError);
        check("  errorKind is a refusal",
              r.errorKind == "outside_workspace"
              || r.errorKind == "denied"
              || r.errorKind == "not_found");
    }

    // write_file to deny-listed path inside workspace → denied
    // (Simulate a hardcoded-deny path: a .pem file inside the workspace.
    //  The deny-list catches *.pem regardless of where it is.)
    {
        AiTools::ToolCall call;
        call.name = "write_file";
        QJsonObject args;
        args["path"]    = "creds.pem";
        args["content"] = "-----BEGIN PRIVATE KEY-----\n";
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("write_file('creds.pem'): refused by deny-list", r.isError);
        check("  errorKind == denied", r.errorKind == "denied");
    }

    // ── v0.1.39: search ──────────────────────────────────────────────
    {
        // Seed some content to search against.
        writeFile(ws + "/src/util.rs", "fn util() { println!(\"hi\"); }\n");
        AiTools::ToolCall call;
        call.name = "search";
        QJsonObject args;
        args["pattern"] = "println";
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("search('println'): ok", !r.isError);
        QJsonObject result = QJsonDocument::fromJson(r.content.toUtf8())
                                .object().value("result").toObject();
        check("  total_matches >= 2 (main.rs + util.rs)",
              result.value("total_matches").toInt() >= 2);
        check("  matches array shape: each entry has path + line",
              result.value("matches").toArray().first().toObject().contains("path")
              && result.value("matches").toArray().first().toObject().contains("line"));
    }

    // search with glob filter
    {
        AiTools::ToolCall call;
        call.name = "search";
        QJsonObject args;
        args["pattern"] = "println";
        args["glob"]    = "*.txt";
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("search with glob='*.txt': no .rs matches", !r.isError);
        QJsonObject result = QJsonDocument::fromJson(r.content.toUtf8())
                                .object().value("result").toObject();
        check("  total_matches == 0 (only .txt scanned)",
              result.value("total_matches").toInt() == 0);
    }

    // search with regex
    {
        AiTools::ToolCall call;
        call.name = "search";
        QJsonObject args;
        args["pattern"] = "fn\\s+\\w+\\(\\)";
        args["regex"]   = true;
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("search regex: ok", !r.isError);
        QJsonObject result = QJsonDocument::fromJson(r.content.toUtf8())
                                .object().value("result").toObject();
        check("  matches >= 2 (main + util)",
              result.value("total_matches").toInt() >= 2);
    }

    // search with empty pattern → error
    {
        AiTools::ToolCall call;
        call.name = "search";
        QJsonObject args;
        args["pattern"] = "";
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("search(''): rejects empty pattern", r.isError);
    }

    // ── v0.1.39: apply_diff ──────────────────────────────────────────
    {
        // Set up: 5-line file we'll edit.
        writeFile(ws + "/diff_target.txt",
                  "line A\nline B\nline C\nline D\nline E\n");
        AiTools::ToolCall call;
        call.name = "apply_diff";
        QJsonObject args;
        args["path"] = "diff_target.txt";
        QJsonArray hunks;
        QJsonObject h1;
        h1["old_start_line"] = 2;
        h1["old_lines"]      = "line B\n";
        h1["new_lines"]      = "line B (edited)\n";
        hunks.append(h1);
        args["hunks"] = hunks;
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("apply_diff: single-hunk success", !r.isError);
        QFile fread(ws + "/diff_target.txt");
        fread.open(QFile::ReadOnly);
        const QByteArray after = fread.readAll();
        fread.close();
        check("  file content contains 'line B (edited)'",
              after.contains("line B (edited)"));
        check("  unchanged lines preserved",
              after.contains("line A\n") && after.contains("line E\n"));
    }

    // apply_diff with conflict (old_lines doesn't match) → file untouched
    {
        // First reset target.
        writeFile(ws + "/diff_target.txt",
                  "line A\nline B\nline C\nline D\nline E\n");
        AiTools::ToolCall call;
        call.name = "apply_diff";
        QJsonObject args;
        args["path"] = "diff_target.txt";
        QJsonArray hunks;
        QJsonObject h1;
        h1["old_start_line"] = 2;
        h1["old_lines"]      = "line WRONG\n";  // doesn't match!
        h1["new_lines"]      = "should never appear\n";
        hunks.append(h1);
        args["hunks"] = hunks;
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("apply_diff conflict: errors", r.isError);
        check("  errorKind == conflict", r.errorKind == "conflict");
        QFile fread(ws + "/diff_target.txt");
        fread.open(QFile::ReadOnly);
        const QByteArray after = fread.readAll();
        fread.close();
        check("  file is UNCHANGED on conflict (atomic)",
              !after.contains("should never appear")
              && after.contains("line B\n"));
    }

    // apply_diff multiple hunks (must be applied in REVERSE order so
    // earlier line numbers stay stable). Test: edit lines 2 and 4.
    {
        writeFile(ws + "/diff_target.txt",
                  "line A\nline B\nline C\nline D\nline E\n");
        AiTools::ToolCall call;
        call.name = "apply_diff";
        QJsonObject args;
        args["path"] = "diff_target.txt";
        QJsonArray hunks;
        QJsonObject h1;
        h1["old_start_line"] = 2;
        h1["old_lines"]      = "line B\n";
        h1["new_lines"]      = "BB\n";
        QJsonObject h2;
        h2["old_start_line"] = 4;
        h2["old_lines"]      = "line D\n";
        h2["new_lines"]      = "DD\n";
        hunks.append(h1);
        hunks.append(h2);
        args["hunks"] = hunks;
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("apply_diff multi-hunk: ok", !r.isError);
        QFile fread(ws + "/diff_target.txt");
        fread.open(QFile::ReadOnly);
        const QByteArray after = fread.readAll();
        fread.close();
        check("  result is 'line A\\nBB\\nline C\\nDD\\nline E\\n'",
              after == QByteArray("line A\nBB\nline C\nDD\nline E\n"));
    }

    // apply_diff on missing file → not_found
    {
        AiTools::ToolCall call;
        call.name = "apply_diff";
        QJsonObject args;
        args["path"] = "nonexistent.txt";
        QJsonArray hunks;
        QJsonObject h1;
        h1["old_start_line"] = 1;
        h1["old_lines"]      = "x\n";
        h1["new_lines"]      = "y\n";
        hunks.append(h1);
        args["hunks"] = hunks;
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("apply_diff on missing file: errors", r.isError);
    }

    // ── v0.1.39 deeper edge cases ────────────────────────────────────

    // write_file: empty content (zero-length file is legitimate)
    {
        AiTools::ToolCall call;
        call.name = "write_file";
        QJsonObject args;
        args["path"]    = "empty.txt";
        args["content"] = "";
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("write_file: empty content writes 0-byte file", !r.isError);
        QJsonObject res = QJsonDocument::fromJson(r.content.toUtf8())
                              .object().value("result").toObject();
        check("  bytes_written == 0", res.value("bytes_written").toInt() == 0);
    }

    // write_file: invalid mode → error (defensive — rejects unknown modes)
    {
        AiTools::ToolCall call;
        call.name = "write_file";
        QJsonObject args;
        args["path"]    = "weird.txt";
        args["content"] = "x";
        args["mode"]    = "totally-not-a-mode";
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("write_file: unknown mode rejected", r.isError);
    }

    // search case-sensitivity respected
    {
        writeFile(ws + "/case.txt", "Apple\napple\nAPPLE\n");
        AiTools::ToolCall call;
        call.name = "search";
        QJsonObject args;
        args["pattern"]        = "apple";
        args["case_sensitive"] = true;
        args["glob"]           = "case.txt";
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("search case_sensitive=true: ok", !r.isError);
        QJsonObject res = QJsonDocument::fromJson(r.content.toUtf8())
                              .object().value("result").toObject();
        check("  finds exactly 1 lowercase match",
              res.value("total_matches").toInt() == 1);
    }

    // search case_sensitive=false (default) finds all 3
    {
        AiTools::ToolCall call;
        call.name = "search";
        QJsonObject args;
        args["pattern"] = "apple";
        args["glob"]    = "case.txt";
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        QJsonObject res = QJsonDocument::fromJson(r.content.toUtf8())
                              .object().value("result").toObject();
        check("search case-insensitive (default): finds all 3 cases",
              res.value("total_matches").toInt() == 3);
    }

    // apply_diff with hunks supplied OUT OF ORDER — internal sort
    // should fix this and apply correctly.
    {
        writeFile(ws + "/diff_target.txt",
                  "line A\nline B\nline C\nline D\nline E\n");
        AiTools::ToolCall call;
        call.name = "apply_diff";
        QJsonObject args;
        args["path"] = "diff_target.txt";
        QJsonArray hunks;
        // Submit out of order: line 4 BEFORE line 2.
        QJsonObject h2; h2["old_start_line"] = 4;
        h2["old_lines"] = "line D\n"; h2["new_lines"] = "DD2\n";
        QJsonObject h1; h1["old_start_line"] = 2;
        h1["old_lines"] = "line B\n"; h1["new_lines"] = "BB2\n";
        hunks.append(h2);
        hunks.append(h1);
        args["hunks"] = hunks;
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("apply_diff: hunks supplied out-of-order still apply correctly", !r.isError);
        QFile fread(ws + "/diff_target.txt");
        fread.open(QFile::ReadOnly);
        const QByteArray after = fread.readAll();
        fread.close();
        check("  result is 'line A\\nBB2\\nline C\\nDD2\\nline E\\n'",
              after == QByteArray("line A\nBB2\nline C\nDD2\nline E\n"));
    }

    // apply_diff on a deny-listed path → refused (deny-list catches
    // even if the file exists in the workspace)
    {
        writeFile(ws + "/secret.pem", "----BEGIN PRIVATE KEY----\n");
        AiTools::ToolCall call;
        call.name = "apply_diff";
        QJsonObject args;
        args["path"] = "secret.pem";
        QJsonArray hunks;
        QJsonObject h1; h1["old_start_line"] = 1;
        h1["old_lines"] = "----BEGIN PRIVATE KEY----\n";
        h1["new_lines"] = "tampered\n";
        hunks.append(h1);
        args["hunks"] = hunks;
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("apply_diff('secret.pem'): refused by deny-list", r.isError);
        check("  errorKind == denied", r.errorKind == "denied");
    }

    // Unknown tool name routes through execute() → io_error refusal
    {
        AiTools::ToolCall call;
        call.name = "rm_rf";  // not a real tool
        call.args = QJsonObject{};
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("execute(unknown tool): refused", r.isError);
        check("  errorKind == io_error", r.errorKind == "io_error");
    }

    // apply_diff on a hunk that references lines beyond EOF → conflict
    {
        writeFile(ws + "/short.txt", "only one line\n");
        AiTools::ToolCall call;
        call.name = "apply_diff";
        QJsonObject args;
        args["path"] = "short.txt";
        QJsonArray hunks;
        QJsonObject h1; h1["old_start_line"] = 99;
        h1["old_lines"] = "missing\n"; h1["new_lines"] = "x\n";
        hunks.append(h1);
        args["hunks"] = hunks;
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("apply_diff: line 99 of 1-line file → conflict", r.isError);
        check("  errorKind == conflict", r.errorKind == "conflict");
        QFile fread(ws + "/short.txt");
        fread.open(QFile::ReadOnly);
        check("  file unchanged on out-of-bounds hunk",
              fread.readAll() == QByteArray("only one line\n"));
        fread.close();
    }

    // ── v0.1.40: apply_diff three-tier match — strict → strip-prefix → trimmed
    //
    // Tier 1 — model echoed read_file's "      N\t" prefix verbatim into
    // old_lines. The tool strips the prefix before matching, applies the
    // edit, and reports it in result.warnings.
    {
        writeFile(ws + "/diff_target.txt",
                  "line A\nline B\nline C\nline D\nline E\n");
        AiTools::ToolCall call;
        call.name = "apply_diff";
        QJsonObject args;
        args["path"] = "diff_target.txt";
        QJsonArray hunks;
        QJsonObject h1;
        h1["old_start_line"] = 2;
        // The leading "     2\t" mimics what read_file emits with the
        // default with_line_numbers=true. Without the v0.1.40 fallback this
        // would conflict against the file's clean "line B".
        h1["old_lines"] = "     2\tline B\n";
        h1["new_lines"] = "line B (edited)\n";
        hunks.append(h1);
        args["hunks"] = hunks;
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("apply_diff tier-1: prefix-stripped match applies",
              !r.isError);
        // Verify the warning surfaced.
        QJsonDocument jd = QJsonDocument::fromJson(r.content.toUtf8());
        QJsonObject body = jd.object().value("result").toObject();
        const QJsonArray warnings = body.value("warnings").toArray();
        check("  result.warnings is non-empty",
              warnings.size() == 1);
        if (warnings.size() == 1) {
            const QString w = warnings.at(0).toString();
            check("  warning mentions stripping line-number prefix",
                  w.contains("read_file line-number prefix"));
        }
        QFile fread(ws + "/diff_target.txt");
        fread.open(QFile::ReadOnly);
        const QByteArray after = fread.readAll();
        fread.close();
        check("  file actually edited",
              after.contains("line B (edited)"));
    }

    // Tier 2 — old_lines has whitespace-only differences vs the file
    // (trailing space, slightly different leading indent). Tool retries
    // with .trimmed() and applies, with a separate warning that asks the
    // model to verify new_lines indentation.
    {
        writeFile(ws + "/diff_target.txt",
                  "line A\n    indented B\nline C\n");
        AiTools::ToolCall call;
        call.name = "apply_diff";
        QJsonObject args;
        args["path"] = "diff_target.txt";
        QJsonArray hunks;
        QJsonObject h1;
        h1["old_start_line"] = 2;
        h1["old_lines"] = "indented B\n";  // missing 4-space indent
        h1["new_lines"] = "    indented B (edited)\n";
        hunks.append(h1);
        args["hunks"] = hunks;
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("apply_diff tier-2: whitespace-trimmed match applies",
              !r.isError);
        QJsonDocument jd = QJsonDocument::fromJson(r.content.toUtf8());
        QJsonObject body = jd.object().value("result").toObject();
        const QJsonArray warnings = body.value("warnings").toArray();
        check("  result.warnings has whitespace-normalisation entry",
              warnings.size() == 1);
        if (warnings.size() == 1) {
            const QString w = warnings.at(0).toString();
            check("  warning mentions whitespace normalization",
                  w.contains("whitespace"));
        }
    }

    // Tier 0 (strict) still wins when old_lines matches byte-exactly —
    // verify NO warnings appear so we don't spam the model on clean calls.
    {
        writeFile(ws + "/diff_target.txt",
                  "line A\nline B\nline C\n");
        AiTools::ToolCall call;
        call.name = "apply_diff";
        QJsonObject args;
        args["path"] = "diff_target.txt";
        QJsonArray hunks;
        QJsonObject h1;
        h1["old_start_line"] = 2;
        h1["old_lines"] = "line B\n";  // exact match
        h1["new_lines"] = "line B (clean)\n";
        hunks.append(h1);
        args["hunks"] = hunks;
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("apply_diff strict tier: clean match applies",
              !r.isError);
        QJsonDocument jd = QJsonDocument::fromJson(r.content.toUtf8());
        QJsonObject body = jd.object().value("result").toObject();
        check("  no warnings on clean strict match",
              !body.contains("warnings"));
    }

    // True conflict (content actually differs even after trim) → still
    // refuses, file untouched. Guards against the tier-fallback being
    // too permissive.
    {
        writeFile(ws + "/diff_target.txt",
                  "line A\nline B\nline C\n");
        AiTools::ToolCall call;
        call.name = "apply_diff";
        QJsonObject args;
        args["path"] = "diff_target.txt";
        QJsonArray hunks;
        QJsonObject h1;
        h1["old_start_line"] = 2;
        // Genuinely different content — even after strip+trim, "totally
        // different" is not "line B".
        h1["old_lines"] = "totally different content\n";
        h1["new_lines"] = "should not appear\n";
        hunks.append(h1);
        args["hunks"] = hunks;
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("apply_diff: true conflict still refused (no false-positive tier match)",
              r.isError);
        check("  errorKind == conflict", r.errorKind == "conflict");
        QFile fread(ws + "/diff_target.txt");
        fread.open(QFile::ReadOnly);
        check("  file unchanged on real conflict",
              fread.readAll() == QByteArray("line A\nline B\nline C\n"));
        fread.close();
    }

    // ── v0.1.112: apply_diff literal-escape lint (unescape fallback) ──
    //
    // Some models JSON-escape hunk strings one level too many, so
    // old_lines/new_lines arrive carrying the two-char sequences \n / \t
    // instead of real newlines/tabs. The unescape fallback decodes one
    // level, matches, applies the DECODED replacement, and warns.
    {
        writeFile(ws + "/esc_target.txt", "alpha\nbeta\ngamma\n");
        AiTools::ToolCall call;
        call.name = "apply_diff";
        QJsonObject args;
        args["path"] = "esc_target.txt";
        QJsonArray hunks;
        QJsonObject h1;
        h1["old_start_line"] = 1;
        // C++ "\\n" = the two chars backslash+n — the double-escaped form.
        h1["old_lines"] = "alpha\\nbeta";
        h1["new_lines"] = "ALPHA\\n\\tBETA";
        hunks.append(h1);
        args["hunks"] = hunks;
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("apply_diff escape-lint: double-escaped old_lines still applies",
              !r.isError);
        QFile fread(ws + "/esc_target.txt");
        fread.open(QFile::ReadOnly);
        const QByteArray after = fread.readAll();
        fread.close();
        check("  decoded REAL newline + tab written (no literal backslash-n)",
              after == QByteArray("ALPHA\n\tBETA\ngamma\n"));
        QJsonDocument jd = QJsonDocument::fromJson(r.content.toUtf8());
        QJsonObject body = jd.object().value("result").toObject();
        const QJsonArray warnings = body.value("warnings").toArray();
        check("  warnings present", !warnings.isEmpty());
        bool oldWarn = false, newWarn = false;
        for (const QJsonValue &wv : warnings) {
            const QString w = wv.toString();
            if (w.contains("old_lines") && w.contains("decoded")) oldWarn = true;
            if (w.contains("new_lines") && w.contains("decoded")) newWarn = true;
        }
        check("  old_lines decode warning emitted", oldWarn);
        check("  new_lines decode warning emitted", newWarn);
    }

    // new_lines escapes with CLEAN old_lines are written BYTE-EXACT.
    // v0.1.113 (adiff-agent-loop) — a clean-matching old region is NOT
    // evidence of double-escaping: a correct model inserting a line that
    // legitimately contains a C escape produces literal \n in new_lines over
    // a clean old region. The old heuristic decoded these → split string
    // literals across a real newline = silent non-compiling output. We now
    // decode ONLY when this hunk's own old_lines had to be unescaped to match
    // (unescapedOld). So here the literal backslash-n is PRESERVED, not decoded.
    {
        writeFile(ws + "/esc_newonly.txt", "one\ntwo\n");
        AiTools::ToolCall call;
        call.name = "apply_diff";
        QJsonObject args;
        args["path"] = "esc_newonly.txt";
        QJsonArray hunks;
        QJsonObject h1;
        h1["old_start_line"] = 1;
        h1["old_lines"] = "one\n";              // clean, strict match (no escapes)
        h1["new_lines"] = "one\\nadded";        // literal \n — written verbatim now
        hunks.append(h1);
        args["hunks"] = hunks;
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("apply_diff escape-lint: new_lines-only escapes applies", !r.isError);
        QFile fread(ws + "/esc_newonly.txt");
        fread.open(QFile::ReadOnly);
        const QByteArray after = fread.readAll();
        fread.close();
        check("  literal backslash-n PRESERVED over clean old (NOT decoded)",
              after == QByteArray("one\\nadded\ntwo\n"));
        QJsonDocument jd = QJsonDocument::fromJson(r.content.toUtf8());
        const QJsonArray warnings = jd.object().value("result").toObject()
                                        .value("warnings").toArray();
        bool newWarn = false;
        for (const QJsonValue &wv : warnings) {
            const QString w = wv.toString();
            if (w.contains("new_lines") && w.contains("decoded")) newWarn = true;
        }
        check("  NO new_lines decode warning (clean old is not double-escape proof)",
              !newWarn);
    }

    // adiff-agent-loop: a CORRECT insertion of a line carrying a C escape
    // (printf with backslash-n) over a clean-matching old region is written
    // byte-for-byte — the string literal is never split across a real newline.
    {
        writeFile(ws + "/esc_insert.c", "int main() {\n    return 0;\n}\n");
        AiTools::ToolCall call;
        call.name = "apply_diff";
        QJsonObject args;
        args["path"] = "esc_insert.c";
        QJsonArray hunks;
        QJsonObject h1;
        h1["old_start_line"] = 1;
        h1["old_lines"] = "int main() {\n";                       // clean, strict match
        // Two real lines; the \\n inside the printf is literal string content.
        h1["new_lines"] = "int main() {\n    printf(\"starting\\n\");\n";
        hunks.append(h1);
        args["hunks"] = hunks;
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("apply_diff: C-escape insertion over clean old applies", !r.isError);
        QFile fread(ws + "/esc_insert.c");
        fread.open(QFile::ReadOnly);
        const QByteArray after = fread.readAll();
        fread.close();
        check("  inserted printf written byte-exact (literal backslash-n kept)",
              after == QByteArray(
                  "int main() {\n    printf(\"starting\\n\");\n    return 0;\n}\n"));
        check("  no real newline injected inside the printf literal",
              after.contains("printf(\"starting\\n\");"));
    }

    // FALSE-POSITIVE guard: when the FILE region itself contains literal
    // backslash-n (e.g. C string literals) and old_lines matched strictly
    // WITH those escapes, escapes in new_lines are real content — they must
    // be written verbatim, NOT decoded.
    {
        writeFile(ws + "/esc_code.c",
                  "int main() {\n    printf(\"x\\n\");\n    return 0;\n}\n");
        AiTools::ToolCall call;
        call.name = "apply_diff";
        QJsonObject args;
        args["path"] = "esc_code.c";
        QJsonArray hunks;
        QJsonObject h1;
        h1["old_start_line"] = 2;
        h1["old_lines"] = "    printf(\"x\\n\");\n";   // matches file bytes exactly
        h1["new_lines"] = "    printf(\"y\\n\");\n";   // escape is REAL content
        hunks.append(h1);
        args["hunks"] = hunks;
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("apply_diff escape-lint: code-with-escapes edit applies", !r.isError);
        QFile fread(ws + "/esc_code.c");
        fread.open(QFile::ReadOnly);
        const QByteArray after = fread.readAll();
        fread.close();
        check("  literal backslash-n PRESERVED in written code",
              after.contains("printf(\"y\\n\");"));
        check("  no real newline injected inside the printf line",
              after == QByteArray("int main() {\n    printf(\"y\\n\");\n    return 0;\n}\n"));
        QJsonDocument jd = QJsonDocument::fromJson(r.content.toUtf8());
        check("  no warnings (escapes recognised as content)",
              !jd.object().value("result").toObject().contains("warnings"));
    }

    // ── v0.1.112: degenerate-hunk rejection (no-op-plus-junk) ─────────
    //
    // hunk 1 repeats its old_lines and only APPENDS junk; hunk 2 then
    // targets the same region to "fix" it. The whole call is rejected with
    // error_kind:degenerate_hunk and the file stays untouched.
    {
        writeFile(ws + "/degen.txt", "line A\nline B\nline C\n");
        AiTools::ToolCall call;
        call.name = "apply_diff";
        QJsonObject args;
        args["path"] = "degen.txt";
        QJsonArray hunks;
        QJsonObject h1;
        h1["old_start_line"] = 2;
        h1["old_lines"] = "line B\n";
        h1["new_lines"] = "line B\njunk line\n";     // no-op + append
        QJsonObject h2;
        h2["old_start_line"] = 2;
        h2["old_lines"] = "line B\n";
        h2["new_lines"] = "line B fixed\n";          // fix-up on same region
        hunks.append(h1);
        hunks.append(h2);
        args["hunks"] = hunks;
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("apply_diff degenerate hunk pair: rejected", r.isError);
        check("  errorKind == degenerate_hunk", r.errorKind == "degenerate_hunk");
        check("  message says to send ONE hunk",
              r.content.contains("ONE hunk"));
        QFile fread(ws + "/degen.txt");
        fread.open(QFile::ReadOnly);
        check("  file untouched on degenerate rejection",
              fread.readAll() == QByteArray("line A\nline B\nline C\n"));
        fread.close();
    }

    // Legitimate append-after-anchor hunk WITHOUT a same-region follow-up
    // still applies — no degenerate false positive.
    {
        writeFile(ws + "/append_ok.txt", "line A\nline B\n");
        AiTools::ToolCall call;
        call.name = "apply_diff";
        QJsonObject args;
        args["path"] = "append_ok.txt";
        QJsonArray hunks;
        QJsonObject h1;
        h1["old_start_line"] = 2;
        h1["old_lines"] = "line B\n";
        h1["new_lines"] = "line B\nline B2\n";       // append is the EDIT
        hunks.append(h1);
        args["hunks"] = hunks;
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("apply_diff single append hunk: no degenerate false positive",
              !r.isError);
        QFile fread(ws + "/append_ok.txt");
        fread.open(QFile::ReadOnly);
        check("  appended line written",
              fread.readAll() == QByteArray("line A\nline B\nline B2\n"));
        fread.close();
    }

    // Append hunk + DIFFERENT-region hunk in one call → not degenerate.
    {
        writeFile(ws + "/append_two.txt", "line A\nline B\nline C\n");
        AiTools::ToolCall call;
        call.name = "apply_diff";
        QJsonObject args;
        args["path"] = "append_two.txt";
        QJsonArray hunks;
        QJsonObject h1;
        h1["old_start_line"] = 1;
        h1["old_lines"] = "line A\n";
        h1["new_lines"] = "line A\nA2\n";            // append at line 1
        QJsonObject h2;
        h2["old_start_line"] = 3;
        h2["old_lines"] = "line C\n";
        h2["new_lines"] = "CC\n";                    // disjoint region
        hunks.append(h1);
        hunks.append(h2);
        args["hunks"] = hunks;
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("apply_diff append + disjoint hunk: applies (no false degenerate)",
              !r.isError);
        QFile fread(ws + "/append_two.txt");
        fread.open(QFile::ReadOnly);
        check("  both hunks landed",
              fread.readAll() == QByteArray("line A\nA2\nline B\nCC\n"));
        fread.close();
    }

    // ── v0.1.40: read_file with_line_numbers parameter ────────────────
    //
    // Default (no arg): line-number prefix included, back-compat with
    // v0.1.39 callers that depend on the cat-n style output.
    {
        writeFile(ws + "/with_lines.txt", "alpha\nbeta\ngamma\n");
        AiTools::ToolCall call;
        call.name = "read_file";
        QJsonObject args; args["path"] = "with_lines.txt";
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("read_file (default): success", !r.isError);
        QJsonDocument jd = QJsonDocument::fromJson(r.content.toUtf8());
        QString content = jd.object().value("result").toObject()
                            .value("content").toString();
        check("  default content has line-number prefix on first line",
              content.startsWith("     1\talpha"));
        check("  default content has line-number prefix on second line",
              content.contains("\n     2\tbeta"));
    }

    // with_line_numbers=true (explicit) → identical to default.
    {
        AiTools::ToolCall call;
        call.name = "read_file";
        QJsonObject args;
        args["path"] = "with_lines.txt";
        args["with_line_numbers"] = true;
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("read_file with_line_numbers=true: success", !r.isError);
        QJsonDocument jd = QJsonDocument::fromJson(r.content.toUtf8());
        QString content = jd.object().value("result").toObject()
                            .value("content").toString();
        check("  with_line_numbers=true matches default behaviour",
              content.startsWith("     1\talpha"));
    }

    // with_line_numbers=false → raw content, no prefix. This is the path
    // the model should use before feeding lines into apply_diff old_lines.
    {
        AiTools::ToolCall call;
        call.name = "read_file";
        QJsonObject args;
        args["path"] = "with_lines.txt";
        args["with_line_numbers"] = false;
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("read_file with_line_numbers=false: success", !r.isError);
        QJsonDocument jd = QJsonDocument::fromJson(r.content.toUtf8());
        QString content = jd.object().value("result").toObject()
                            .value("content").toString();
        check("  raw content (no prefix on first line)",
              content.startsWith("alpha"));
        check("  raw content equals exactly the file bytes",
              content == "alpha\nbeta\ngamma\n");
    }

    // read_file schema in availableTools() advertises with_line_numbers
    {
        QJsonArray tools = AiTools::availableTools();
        QJsonObject readSchema;
        for (const QJsonValue &tv : tools) {
            QJsonObject t = tv.toObject();
            if (t.value("function").toObject().value("name").toString()
                  == "read_file") {
                readSchema = t.value("function").toObject();
                break;
            }
        }
        check("read_file schema: located",
              !readSchema.isEmpty());
        QJsonObject props = readSchema.value("parameters").toObject()
                              .value("properties").toObject();
        check("read_file schema: properties contains with_line_numbers",
              props.contains("with_line_numbers"));
        check("read_file schema: with_line_numbers is boolean",
              props.value("with_line_numbers").toObject()
                   .value("type").toString() == "boolean");
    }

    // Tool registry — verify availableTools() returns valid JSONSchema
    {
        QJsonArray tools = AiTools::availableTools();
        // v0.1.63 — generate_chart added, bumping the count to 13. We
        // assert >=12 so adding more tools doesn't bite this test again;
        // the named-coverage assertions below catch any specific tool
        // accidentally getting deleted.
        check("availableTools() has at least 12 entries "
              "(read/list/write/search/apply_diff + csv_query/query_sql + "
              "git_status/git_diff/git_log/git_branch_list/git_show + "
              "generate_chart)",
              tools.size() >= 12);
        QStringList names;
        for (const QJsonValue &tv : tools) {
            QJsonObject t = tv.toObject();
            check("  each tool has type=function",
                  t.value("type").toString() == "function");
            QJsonObject fn = t.value("function").toObject();
            const QString name = fn.value("name").toString();
            names << name;
            check("  each tool has function.name", !name.isEmpty());
            check("  each tool has function.description",
                  !fn.value("description").toString().isEmpty());
            check("  each tool has function.parameters object",
                  fn.value("parameters").isObject());
        }
        check("  registry has read_file",  names.contains("read_file"));
        check("  registry has list_dir",   names.contains("list_dir"));
        check("  registry has write_file", names.contains("write_file"));
        check("  registry has search",     names.contains("search"));
        check("  registry has apply_diff", names.contains("apply_diff"));
        check("  registry has csv_query",  names.contains("csv_query"));
        check("  registry has query_sql",  names.contains("query_sql"));
        check("  registry has git_status",      names.contains("git_status"));
        check("  registry has git_diff",        names.contains("git_diff"));
        check("  registry has git_log",         names.contains("git_log"));
        check("  registry has git_branch_list", names.contains("git_branch_list"));
        check("  registry has git_show",        names.contains("git_show"));
    }

    // Model allowlist — happy paths and rejections
    {
        check("modelLikelySupportsTools(qwen3:7b)",
              AiTools::modelLikelySupportsTools("qwen3:7b"));
        check("modelLikelySupportsTools(llama3.1:8b)",
              AiTools::modelLikelySupportsTools("llama3.1:8b"));
        check("modelLikelySupportsTools(hermes3:8b)",
              AiTools::modelLikelySupportsTools("hermes3:8b"));
        check("modelLikelySupportsTools(gpt-4o)",
              AiTools::modelLikelySupportsTools("gpt-4o"));
        check("modelLikelySupportsTools(claude-3.5-sonnet)",
              AiTools::modelLikelySupportsTools("claude-3.5-sonnet"));
        check("modelLikelySupportsTools(openai/gpt-4o)",
              AiTools::modelLikelySupportsTools("openai/gpt-4o"));
        check("modelLikelySupportsTools(anthropic/claude-3.5-sonnet)",
              AiTools::modelLikelySupportsTools("anthropic/claude-3.5-sonnet"));

        check("REJECTS phi-3-mini",  !AiTools::modelLikelySupportsTools("phi-3-mini"));
        check("REJECTS gemma-2-2b",  !AiTools::modelLikelySupportsTools("gemma-2-2b"));
        check("REJECTS empty",       !AiTools::modelLikelySupportsTools(""));
    }

    // ── GitTools parsers — pure-function checks, no shell-out ─────────
    // These exercise the parsing logic for porcelain v2 + log records
    // without depending on git being installed or a real repo.
    {
        // Synthesize a porcelain-v2 byte string: NUL-delimited records
        // with a branch header, one staged file, one modified file,
        // and one untracked file.
        QByteArray buf;
        buf.append("# branch.head main\0", 19);
        buf.append("# branch.upstream origin/main\0", 30);
        buf.append("# branch.ab +2 -1\0", 18);
        buf.append("1 M. N... 100644 100644 100644 abc def src/foo.cpp\0", 51);
        buf.append("1 .M N... 100644 100644 100644 abc def src/bar.cpp\0", 51);
        buf.append("? new_file.txt\0", 15);

        QJsonObject parsed = GitTools::parsePorcelainV2(buf);
        check("git_status parser: branch == main",
              parsed.value("branch").toString() == "main");
        check("git_status parser: ahead == 2",
              parsed.value("ahead").toInt() == 2);
        check("git_status parser: behind == 1",
              parsed.value("behind").toInt() == 1);
        check("git_status parser: 1 staged file",
              parsed.value("staged").toArray().size() == 1);
        check("git_status parser: 1 modified file",
              parsed.value("modified").toArray().size() == 1);
        check("git_status parser: 1 untracked file",
              parsed.value("untracked").toArray().size() == 1);
        check("git_status parser: clean == false",
              parsed.value("clean").toBool() == false);

        // Empty input → clean repo on the default branch ("").
        QJsonObject empty = GitTools::parsePorcelainV2(QByteArray());
        check("git_status parser: empty input is clean",
              empty.value("clean").toBool());
    }

    {
        // git log records: %H %x1f %an %x1f %aI %x1f %s %x1e
        // (use single-char concatenation so \x1f doesn't gobble adjacent
        // alphanumerics into a wider hex escape).
        const char US = 0x1f; // unit separator
        const char RS = 0x1e; // record separator
        QByteArray buf;
        buf.append("abc123").append(US).append("Alice").append(US)
           .append("2026-05-09T10:00:00Z").append(US).append("first commit").append(RS);
        buf.append('\n');
        buf.append("def456").append(US).append("Bob").append(US)
           .append("2026-05-08T09:00:00Z").append(US).append("second commit").append(RS);

        QJsonArray arr = GitTools::parseLogRecords(buf);
        check("git_log parser: 2 records", arr.size() == 2);
        if (arr.size() >= 2) {
            QJsonObject e0 = arr[0].toObject();
            check("git_log parser: hash[0] == abc123",
                  e0.value("hash").toString() == "abc123");
            check("git_log parser: author[0] == Alice",
                  e0.value("author").toString() == "Alice");
            check("git_log parser: subject[0] == first commit",
                  e0.value("subject").toString() == "first commit");
            QJsonObject e1 = arr[1].toObject();
            check("git_log parser: subject[1] == second commit",
                  e1.value("subject").toString() == "second commit");
        }

        // Empty input → empty array, no crash.
        QJsonArray emptyArr = GitTools::parseLogRecords(QByteArray());
        check("git_log parser: empty input → empty array",
              emptyArr.isEmpty());
    }

    // execute() with empty workspace must surface error_kind:no_workspace
    // for any of the new git tools.
    {
        AiTools::ToolCall call;
        call.id = "gs1";
        call.name = "git_status";
        call.args = QJsonObject{};
        AiTools::ToolResult r = AiTools::execute(call, QString());
        check("git_status w/ empty workspace: isError=true", r.isError);
        check("  errorKind == no_workspace", r.errorKind == "no_workspace");
    }

    // ── v0.1.57: dry_run on write_file / apply_diff (Composer mode) ──
    //
    // The dry_run path runs every safety check the real path runs, but
    // returns a {dry_run:true, proposed:{path,before,after,mode}} body
    // instead of touching the filesystem. Used by the Composer UI to
    // present a diff preview the user clicks Apply on.

    // write_file dry_run on a NEW path → ok, file NOT created on disk
    {
        AiTools::ToolCall call;
        call.name = "write_file";
        QJsonObject args;
        args["path"]    = "composer_proposal.txt";
        args["content"] = "hello composer\n";
        args["dry_run"] = true;
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("dry_run write_file: ok=true", !r.isError);
        QJsonObject result = QJsonDocument::fromJson(r.content.toUtf8())
                                .object().value("result").toObject();
        check("  result.dry_run == true", result.value("dry_run").toBool());
        QJsonObject proposed = result.value("proposed").toObject();
        check("  result.proposed has path/before/after/mode",
              proposed.contains("path") && proposed.contains("before")
              && proposed.contains("after") && proposed.contains("mode"));
        check("  proposed.after contains the new content",
              proposed.value("after").toString() == "hello composer\n");
        check("  proposed.before is empty (target didn't exist)",
              proposed.value("before").toString().isEmpty());
        // The file MUST NOT exist on disk after a dry run.
        check("  file on disk was NOT created",
              !QFileInfo(ws + "/composer_proposal.txt").exists());
    }

    // write_file dry_run on an EXISTING path captures the before/after
    {
        writeFile(ws + "/exists_for_dry.txt", "old version\n");
        AiTools::ToolCall call;
        call.name = "write_file";
        QJsonObject args;
        args["path"]    = "exists_for_dry.txt";
        args["content"] = "new version\n";
        args["dry_run"] = true;
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("dry_run write_file on existing: ok=true", !r.isError);
        QJsonObject result = QJsonDocument::fromJson(r.content.toUtf8())
                                .object().value("result").toObject();
        QJsonObject proposed = result.value("proposed").toObject();
        check("  proposed.before == old content",
              proposed.value("before").toString() == "old version\n");
        check("  proposed.after  == new content",
              proposed.value("after").toString() == "new version\n");
        QFile fread(ws + "/exists_for_dry.txt");
        fread.open(QFile::ReadOnly);
        check("  file on disk is UNCHANGED (still 'old version')",
              fread.readAll() == QByteArray("old version\n"));
        fread.close();
    }

    // write_file dry_run with mode=append composes after = before + content
    {
        writeFile(ws + "/append_for_dry.txt", "head\n");
        AiTools::ToolCall call;
        call.name = "write_file";
        QJsonObject args;
        args["path"]    = "append_for_dry.txt";
        args["content"] = "tail\n";
        args["mode"]    = "append";
        args["dry_run"] = true;
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("dry_run write_file mode=append: ok", !r.isError);
        QJsonObject result = QJsonDocument::fromJson(r.content.toUtf8())
                                .object().value("result").toObject();
        QJsonObject proposed = result.value("proposed").toObject();
        check("  proposed.after == before + content",
              proposed.value("after").toString() == "head\ntail\n");
        QFile fread(ws + "/append_for_dry.txt");
        fread.open(QFile::ReadOnly);
        check("  file on disk untouched after append dry_run",
              fread.readAll() == QByteArray("head\n"));
        fread.close();
    }

    // write_file dry_run with denied path → error_kind:denied, file
    // NOT created. Verifies safety checks run on the dry-run path.
    {
        AiTools::ToolCall call;
        call.name = "write_file";
        QJsonObject args;
        args["path"]    = "secret_dry.pem";
        args["content"] = "----BEGIN PRIVATE KEY----\n";
        args["dry_run"] = true;
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("dry_run write_file('secret_dry.pem'): refused", r.isError);
        check("  errorKind == denied", r.errorKind == "denied");
        check("  file on disk was NOT created",
              !QFileInfo(ws + "/secret_dry.pem").exists());
    }

    // write_file dry_run with traversal → refused, file NOT created.
    {
        AiTools::ToolCall call;
        call.name = "write_file";
        QJsonObject args;
        args["path"]    = "../escape_dry.txt";
        args["content"] = "x";
        args["dry_run"] = true;
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("dry_run write_file('../escape_dry.txt'): refused", r.isError);
        check("  errorKind is a refusal",
              r.errorKind == "outside_workspace"
              || r.errorKind == "denied"
              || r.errorKind == "not_found");
    }

    // write_file dry_run with mode=create on EXISTING file → exists
    // (same as the non-dry path). File untouched.
    {
        writeFile(ws + "/exists_create_dry.txt", "v1\n");
        AiTools::ToolCall call;
        call.name = "write_file";
        QJsonObject args;
        args["path"]    = "exists_create_dry.txt";
        args["content"] = "v2\n";
        args["mode"]    = "create";
        args["dry_run"] = true;
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("dry_run write_file mode=create on existing: errors", r.isError);
        check("  errorKind == exists", r.errorKind == "exists");
        QFile fread(ws + "/exists_create_dry.txt");
        fread.open(QFile::ReadOnly);
        check("  on-disk content unchanged",
              fread.readAll() == QByteArray("v1\n"));
        fread.close();
    }

    // apply_diff dry_run on a valid hunk → proposal, file unchanged
    {
        writeFile(ws + "/dry_diff.txt",
                  "line A\nline B\nline C\n");
        AiTools::ToolCall call;
        call.name = "apply_diff";
        QJsonObject args;
        args["path"]    = "dry_diff.txt";
        args["dry_run"] = true;
        QJsonArray hunks;
        QJsonObject h1;
        h1["old_start_line"] = 2;
        h1["old_lines"]      = "line B\n";
        h1["new_lines"]      = "line B (proposed)\n";
        hunks.append(h1);
        args["hunks"] = hunks;
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("dry_run apply_diff: ok=true", !r.isError);
        QJsonObject result = QJsonDocument::fromJson(r.content.toUtf8())
                                .object().value("result").toObject();
        check("  result.dry_run == true", result.value("dry_run").toBool());
        QJsonObject proposed = result.value("proposed").toObject();
        check("  proposed.before == original file",
              proposed.value("before").toString() == "line A\nline B\nline C\n");
        check("  proposed.after  reflects the hunk",
              proposed.value("after").toString() == "line A\nline B (proposed)\nline C\n");
        check("  proposed.mode == apply_diff",
              proposed.value("mode").toString() == "apply_diff");
        QFile fread(ws + "/dry_diff.txt");
        fread.open(QFile::ReadOnly);
        check("  file on disk UNCHANGED after dry_run",
              fread.readAll() == QByteArray("line A\nline B\nline C\n"));
        fread.close();
    }

    // apply_diff dry_run with conflict → error_kind:conflict, no proposal
    {
        writeFile(ws + "/dry_conflict.txt",
                  "line A\nline B\nline C\n");
        AiTools::ToolCall call;
        call.name = "apply_diff";
        QJsonObject args;
        args["path"]    = "dry_conflict.txt";
        args["dry_run"] = true;
        QJsonArray hunks;
        QJsonObject h1;
        h1["old_start_line"] = 2;
        h1["old_lines"]      = "WRONG content\n";  // doesn't match
        h1["new_lines"]      = "should never appear\n";
        hunks.append(h1);
        args["hunks"] = hunks;
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("dry_run apply_diff conflict: errors", r.isError);
        check("  errorKind == conflict", r.errorKind == "conflict");
        QFile fread(ws + "/dry_conflict.txt");
        fread.open(QFile::ReadOnly);
        check("  file unchanged on dry_run conflict",
              fread.readAll() == QByteArray("line A\nline B\nline C\n"));
        fread.close();
    }

    // apply_diff dry_run on deny-listed path → denied, no proposal
    {
        writeFile(ws + "/secret_diff.pem", "----BEGIN PRIVATE KEY----\n");
        AiTools::ToolCall call;
        call.name = "apply_diff";
        QJsonObject args;
        args["path"]    = "secret_diff.pem";
        args["dry_run"] = true;
        QJsonArray hunks;
        QJsonObject h1; h1["old_start_line"] = 1;
        h1["old_lines"] = "----BEGIN PRIVATE KEY----\n";
        h1["new_lines"] = "tampered\n";
        hunks.append(h1);
        args["hunks"] = hunks;
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("dry_run apply_diff on deny-listed path: refused", r.isError);
        check("  errorKind == denied", r.errorKind == "denied");
    }

    // Default (no dry_run arg) STILL writes — backwards-compat guard.
    {
        AiTools::ToolCall call;
        call.name = "write_file";
        QJsonObject args;
        args["path"]    = "default_writes.txt";
        args["content"] = "real write\n";
        // No dry_run field at all.
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("default write_file (no dry_run arg): writes for real", !r.isError);
        check("  file exists on disk",
              QFileInfo(ws + "/default_writes.txt").exists());
    }

    // dry_run:false explicitly → still writes (proves the flag default
    // path is unbroken).
    {
        AiTools::ToolCall call;
        call.name = "write_file";
        QJsonObject args;
        args["path"]    = "explicit_false.txt";
        args["content"] = "yes write\n";
        args["dry_run"] = false;
        call.args = args;
        AiTools::ToolResult r = AiTools::execute(call, ws);
        check("write_file dry_run=false: writes for real", !r.isError);
        check("  file exists on disk",
              QFileInfo(ws + "/explicit_false.txt").exists());
    }

    // Schemas advertise dry_run on write_file + apply_diff
    {
        QJsonArray tools = AiTools::availableTools();
        QJsonObject writeProps, applyProps;
        for (const QJsonValue &tv : tools) {
            QJsonObject t = tv.toObject();
            QJsonObject fn = t.value("function").toObject();
            const QString name = fn.value("name").toString();
            if (name == "write_file") {
                writeProps = fn.value("parameters").toObject()
                               .value("properties").toObject();
            } else if (name == "apply_diff") {
                applyProps = fn.value("parameters").toObject()
                               .value("properties").toObject();
            }
        }
        check("write_file schema declares dry_run",
              writeProps.contains("dry_run"));
        check("  write_file dry_run is boolean",
              writeProps.value("dry_run").toObject()
                        .value("type").toString() == "boolean");
        check("apply_diff schema declares dry_run",
              applyProps.contains("dry_run"));
        check("  apply_diff dry_run is boolean",
              applyProps.value("dry_run").toObject()
                        .value("type").toString() == "boolean");
    }

    // ── v0.1.112: AgentRepeatGuard — agent-loop perseveration breaker ──
    //
    // Pure-logic detector consulted by AIPanel::handleToolCall: 2nd
    // consecutive byte-identical failing call → one-time nudge; 3rd →
    // refuse (error_kind:repeated_call). Any success or different call
    // resets the streak.
    {
        QJsonObject argsA; argsA["path"] = "a.txt"; argsA["hunks"] = QJsonArray();
        QJsonObject argsA2; argsA2["hunks"] = QJsonArray(); argsA2["path"] = "a.txt";
        QJsonObject argsB; argsB["path"] = "b.txt";

        const QString sigA  = AgentRepeatGuard::signature("apply_diff", argsA);
        const QString sigA2 = AgentRepeatGuard::signature("apply_diff", argsA2);
        const QString sigB  = AgentRepeatGuard::signature("apply_diff", argsB);
        check("guard: signature is canonical (key order irrelevant)", sigA == sigA2);
        check("guard: different args → different signature", sigA != sigB);
        check("guard: same args, different tool → different signature",
              sigA != AgentRepeatGuard::signature("write_file", argsA));

        AgentRepeatGuard g;
        check("guard: fresh — no refusal", !g.shouldRefuse(sigA));
        check("guard: 1st failure → no nudge",
              g.recordFailure(sigA) == AgentRepeatGuard::Note::None);
        check("guard: after 1 failure — still no refusal", !g.shouldRefuse(sigA));
        check("guard: 2nd identical failure → NudgeOnce",
              g.recordFailure(sigA) == AgentRepeatGuard::Note::NudgeOnce);
        check("guard: after 2 identical failures → refuse the 3rd",
              g.shouldRefuse(sigA));
        check("guard: different signature is NOT refused", !g.shouldRefuse(sigB));
        check("guard: 3rd identical failure → nudge NOT repeated",
              g.recordFailure(sigA) == AgentRepeatGuard::Note::None);
        check("guard: still refusing after the 3rd", g.shouldRefuse(sigA));

        // A different failing call resets the streak (consecutive only).
        check("guard: different failure resets streak → no nudge yet",
              g.recordFailure(sigB) == AgentRepeatGuard::Note::None);
        check("guard: old signature no longer refused", !g.shouldRefuse(sigA));
        check("guard: new signature not refused after 1 failure",
              !g.shouldRefuse(sigB));
        check("guard: new streak nudges again on its own 2nd failure",
              g.recordFailure(sigB) == AgentRepeatGuard::Note::NudgeOnce);

        // A success breaks the streak entirely.
        g.recordSuccess();
        check("guard: success resets — no refusal", !g.shouldRefuse(sigB));
        check("guard: post-success failure counts as 1st again",
              g.recordFailure(sigB) == AgentRepeatGuard::Note::None);

        // reset() = new turn.
        g.recordFailure(sigB);  // streak back to 2
        check("guard: pre-reset sanity — refusing", g.shouldRefuse(sigB));
        g.reset();
        check("guard: reset clears refusal", !g.shouldRefuse(sigB));
    }

    // Repeated identical SUCCESSFUL calls: the same (tool, args) returning the
    // same output kMaxIdenticalResults times is refused next; a different
    // result restarts the count; stateChanged() / reset() forget everything.
    {
        QJsonObject a; a["path"] = "a.txt";
        QJsonObject b; b["path"] = "b.txt";
        const QString sa = AgentRepeatGuard::signature("read_file", a);
        const QString sb = AgentRepeatGuard::signature("read_file", b);
        AgentRepeatGuard g;
        check("success guard: threshold is small (2)", AgentRepeatGuard::kMaxIdenticalResults == 2);
        g.recordSuccessResult(sa, "{\"ok\":true,\"x\":1}");
        check("success guard: one result — not refused", !g.shouldRefuseRepeatedResult(sa));
        g.recordSuccessResult(sa, "{\"ok\":true,\"x\":1}");
        check("success guard: same result twice — next identical call refused",
              g.shouldRefuseRepeatedResult(sa));
        check("success guard: count reported", g.identicalResultCount(sa) == 2);
        check("success guard: other args unaffected", !g.shouldRefuseRepeatedResult(sb));
        g.recordSuccessResult(sb, "{\"ok\":true,\"y\":1}");
        g.recordSuccessResult(sb, "{\"ok\":true,\"y\":2}");
        check("success guard: a CHANGED result restarts the count",
              !g.shouldRefuseRepeatedResult(sb) && g.identicalResultCount(sb) == 1);
        g.stateChanged();
        check("success guard: stateChanged() forgets results (a write happened)",
              !g.shouldRefuseRepeatedResult(sa));
        g.recordSuccessResult(sa, "r");
        g.recordSuccessResult(sa, "r");
        g.recordFailure(AgentRepeatGuard::signature("search", b));
        check("success guard: a failure elsewhere does not clear result counts",
              g.shouldRefuseRepeatedResult(sa));
        g.reset();
        check("success guard: reset() (new turn) clears result counts",
              !g.shouldRefuseRepeatedResult(sa));
        // recordSuccessResult also ends a failure streak, like recordSuccess.
        const QString sf = AgentRepeatGuard::signature("apply_diff", a);
        g.recordFailure(sf);
        g.recordFailure(sf);
        g.recordSuccessResult(sb, "ok");
        check("success guard: a success ends the failure streak", !g.shouldRefuse(sf));

        // Legitimate repeats are never refused.
        // (1) Re-read after a write: the write calls stateChanged(), and the
        //     re-read returns different text.
        AgentRepeatGuard h;
        h.recordSuccessResult(sa, "{\"content\":\"old\"}");
        h.recordSuccessResult(sa, "{\"content\":\"old\"}");
        check("legit repeat: two identical reads -> a third would be refused",
              h.shouldRefuseRepeatedResult(sa));
        h.stateChanged();  // write_file / apply_diff succeeded
        check("legit repeat: re-read after a write is allowed", !h.shouldRefuseRepeatedResult(sa));
        h.recordSuccessResult(sa, "{\"content\":\"new\"}");
        check("legit repeat: the post-write read (different result) counts once",
              h.identicalResultCount(sa) == 1 && !h.shouldRefuseRepeatedResult(sa));
        // (2) The same search after an edit, even with the same output.
        QJsonObject q; q["pattern"] = "TODO";
        const QString ss = AgentRepeatGuard::signature("search_project", q);
        h.recordSuccessResult(ss, "{\"hits\":3}");
        h.recordSuccessResult(ss, "{\"hits\":3}");
        check("legit repeat: two identical searches -> a third would be refused",
              h.shouldRefuseRepeatedResult(ss));
        h.stateChanged();  // an edit landed
        check("legit repeat: the same search after an edit is allowed",
              !h.shouldRefuseRepeatedResult(ss));
        h.recordSuccessResult(ss, "{\"hits\":3}");
        check("legit repeat: the post-edit search starts a fresh count",
              h.identicalResultCount(ss) == 1);
        // (3) Without a write in between, a changed result also restarts.
        h.recordSuccessResult(sb, "{\"content\":\"v1\"}");
        h.recordSuccessResult(sb, "{\"content\":\"v2\"}");
        h.recordSuccessResult(sb, "{\"content\":\"v3\"}");
        check("legit repeat: a read whose result keeps changing is never refused",
              !h.shouldRefuseRepeatedResult(sb));
        // (4) A result elided from the context to save room: calling again
        //     is legitimate, so the guard forgets that signature only.
        h.recordSuccessResult(sa, "same");
        h.recordSuccessResult(sa, "same");
        h.recordSuccessResult(ss, "same");
        h.recordSuccessResult(ss, "same");
        h.forgetResult(sa);
        check("legit repeat: an elided result may be fetched again", !h.shouldRefuseRepeatedResult(sa));
        check("legit repeat: forgetting one signature leaves the others",
              h.shouldRefuseRepeatedResult(ss));
        check("success guard: refusal message says the output is already there",
              AgentRepeatGuard::repeatedResultMessage(2).contains("already have that output"));
    }

    // Recovery advice fits the surface: Data mode gets SQL advice, never the
    // coding "re-read the file / use write_file" advice; Ask (no write tools)
    // is never told to use write_file.
    {
        using S = AgentRepeatGuard::Surface;
        const QString data = AgentRepeatGuard::repeatedFailureNudge(S::Data);
        const QString dataRefusal = AgentRepeatGuard::repeatedFailureMessage(S::Data);
        check("advice: Data nudge talks about the query", data.contains("query"));
        check("advice: Data nudge has no file advice",
              !data.contains("re-read the file") && !data.contains("write_file"));
        check("advice: Data refusal has no file advice",
              !dataRefusal.contains("re-read the file") && !dataRefusal.contains("write_file"));
        const QString ask = AgentRepeatGuard::repeatedFailureNudge(S::CodingReadOnly);
        check("advice: Ask nudge does not mention write_file", !ask.contains("write_file"));
        const QString write = AgentRepeatGuard::repeatedFailureNudge(S::CodingWrite);
        check("advice: Compose/Agent nudge keeps the edit recovery advice",
              write.contains("with_line_numbers=false") && write.contains("write_file"));
    }

    // AgentTurnBudget — the per-turn caps that guarantee a turn ends.
    {
        check("budget: 25 calls", AgentTurnBudget::kMaxToolCalls == 25);
        check("budget: round cap never below the call budget (cannot end a steady turn early)",
              AgentTurnBudget::kMaxToolRounds >= AgentTurnBudget::kMaxToolCalls);
        check("budget: 24 one-call rounds are not exhausted",
              !AgentTurnBudget::exhausted(24, 24));
        check("budget: fresh turn not exhausted", !AgentTurnBudget::exhausted(0, 1));
        check("budget: call budget exhausts",
              AgentTurnBudget::exhausted(AgentTurnBudget::kMaxToolCalls, 1));
        check("budget: round cap exhausts",
              AgentTurnBudget::exhausted(1, AgentTurnBudget::kMaxToolRounds));
        check("budget: final note asks for the answer without tools",
              AgentTurnBudget::finalAnswerNote(25, 7).contains("No tools are available"));
    }

    // forcedFinalText — the force-finalize formatter: a tool-active turn
    // that ends with empty model output surfaces the last tool error (or
    // the action log) instead of a silent empty reply.
    {
        const QString withErr = AgentRepeatGuard::forcedFinalText(
            "apply_diff(a.txt) — conflict: hunk at line 3 doesn't match",
            QStringList() << "read_file(a.txt) — 12 lines"
                          << "apply_diff(a.txt) — ✗ conflict");
        check("forcedFinalText: quotes the last tool error",
              withErr.contains("conflict: hunk at line 3"));
        check("forcedFinalText: lists actions taken",
              withErr.contains("read_file(a.txt) — 12 lines"));
        check("forcedFinalText: explains the empty output",
              withErr.contains("ended without a final answer"));

        const QString actionsOnly = AgentRepeatGuard::forcedFinalText(
            QString(), QStringList() << "write_file(b.txt) — wrote (10 bytes)");
        check("forcedFinalText: actions-only summary works",
              actionsOnly.contains("write_file(b.txt)"));
        check("forcedFinalText: no 'Last tool error' when there was none",
              !actionsOnly.contains("Last tool error"));

        check("forcedFinalText: empty inputs → empty (caller keeps legacy path)",
              AgentRepeatGuard::forcedFinalText(QString(), QStringList()).isEmpty());

        // Long action logs are capped so the bubble stays readable.
        QStringList many;
        for (int i = 0; i < 20; ++i) many << QString("read_file(f%1.txt) — ok").arg(i);
        const QString capped = AgentRepeatGuard::forcedFinalText(QString(), many);
        check("forcedFinalText: long logs are capped with an '… and N more' tail",
              capped.contains("and 8 more"));
    }

    // ── Required arguments: missing, mistyped or empty → invalid_args, not run ──
    {
        QTemporaryDir reqDir;
        const QString rws = reqDir.path();
        auto run = [&](const char *name, const QJsonObject &args) {
            AiTools::ToolCall call;
            call.name = QString::fromLatin1(name);
            call.args = args;
            return AiTools::execute(call, rws);
        };
        AiTools::ToolResult r = run("write_file", QJsonObject{{"path", "nocontent.txt"}});
        check("write_file without content: invalid_args", r.isError && r.errorKind == "invalid_args");
        check("  names the missing argument", r.content.contains("content"));
        check("  no file was written", !QFile::exists(rws + "/nocontent.txt"));
        r = run("write_file", QJsonObject{{"path", "num.txt"}, {"content", 42}});
        check("write_file with a number as content: invalid_args, nothing written",
              r.isError && r.errorKind == "invalid_args" && !QFile::exists(rws + "/num.txt"));
        r = run("write_file", QJsonObject{{"path", "lines.txt"}, {"content", QJsonArray{"a", "b"}}});
        check("write_file with an array as content: invalid_args, nothing written",
              r.isError && r.errorKind == "invalid_args" && !QFile::exists(rws + "/lines.txt"));
        r = run("write_file", QJsonObject{{"path", "empty.txt"}, {"content", ""}});
        check("write_file with empty content still writes an empty file",
              !r.isError && QFile::exists(rws + "/empty.txt") && QFileInfo(rws + "/empty.txt").size() == 0);
        r = run("write_file", QJsonObject{{"content", "x"}});
        check("write_file without path: invalid_args", r.isError && r.errorKind == "invalid_args");
        r = run("read_file", QJsonObject{});
        check("read_file without path: invalid_args", r.isError && r.errorKind == "invalid_args");
        r = run("read_file", QJsonObject{{"path", "   "}});
        check("read_file with a blank path: invalid_args", r.isError && r.errorKind == "invalid_args");
        r = run("query_sql", QJsonObject{{"connection_name", "x"}});
        check("query_sql without sql: invalid_args", r.isError && r.errorKind == "invalid_args");
        r = run("query_sql", QJsonObject{{"connection_name", "x"}, {"sql", " "}});
        check("query_sql with blank sql: invalid_args", r.isError && r.errorKind == "invalid_args");
        r = run("csv_query", QJsonObject{{"file_path", "a.csv"}});
        check("csv_query without sql: invalid_args", r.isError && r.errorKind == "invalid_args");
        r = run("search", QJsonObject{{"pattern", ""}});
        check("search with an empty pattern: invalid_args", r.isError && r.errorKind == "invalid_args");
        r = run("apply_diff", QJsonObject{{"path", "a.txt"}, {"hunks", "[]"}});
        check("apply_diff with hunks as a string: invalid_args", r.isError && r.errorKind == "invalid_args");
        r = run("generate_chart", QJsonObject{{"spec", "{\"mark\":\"bar\"}"}});
        check("generate_chart with spec as a string: invalid_args", r.isError && r.errorKind == "invalid_args");
        r = run("git_show", QJsonObject{});
        check("git_show without commit: invalid_args", r.isError && r.errorKind == "invalid_args");
        r = run("list_dir", QJsonObject{});
        check("list_dir without path still lists the workspace root", !r.isError);
        r = run("list_dir", QJsonObject{{"path", ""}});
        check("list_dir with an empty path still lists the workspace root", !r.isError);
    }

    fprintf(stdout, "\n=== test_ai_tools: %d passed, %d failed ===\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
