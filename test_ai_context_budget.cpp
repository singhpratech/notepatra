// SPDX-License-Identifier: GPL-3.0-or-later
//
// test_ai_context_budget — pure unit tests for src/ai_context_budget.h:
// window discovery and policy (local Ollama: min(trained, user limit or
// 8192), a larger Modelfile num_ctx honoured, the last num_ctx line wins,
// unknown = min(limit, default), every value clamped), the token estimate
// (non-ASCII and numeric text), reply room that scales with the window,
// tool-result shrinking measured as sent (read_file keeps its shape and at
// least its first line), and fitMessages (older results elided, earlier
// turns dropped as pairs, older rounds of a long turn collapsed instead of
// refusing, the newest batch shrunk, never removed).

#include "ai_context_budget.h"

#include <QCoreApplication>
#include <QCryptographicHash>
#include <QElapsedTimer>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

#include <algorithm>
#include <array>
#include <iterator>
#include <cstdio>

static int g_pass = 0, g_fail = 0;
static void check(const QString &label, bool ok) {
    if (ok) { ++g_pass; std::printf("  [PASS] %s\n", qPrintable(label)); }
    else    { ++g_fail; std::printf("  [FAIL] %s\n", qPrintable(label)); }
}

using namespace AiContextBudget;

static QJsonObject msg(const QString &role, const QString &content) {
    return QJsonObject{{"role", role}, {"content", content}};
}
static QJsonObject assistantCall(const QString &name, const QJsonObject &args, const QString &id) {
    QJsonArray calls{QJsonObject{{"id", id},
                                 {"type", "function"},
                                 {"function", QJsonObject{{"name", name}, {"arguments", args}}}}};
    return QJsonObject{{"role", "assistant"}, {"content", ""}, {"tool_calls", calls}};
}
static QJsonObject assistantCalls(const QStringList &names) {
    QJsonArray calls;
    int i = 0;
    for (const QString &n : names)
        calls.append(QJsonObject{{"id", QString("c%1").arg(++i)},
                                 {"type", "function"},
                                 {"function", QJsonObject{{"name", n},
                                                          {"arguments", QJsonObject{{"path", n + ".txt"}}}}}});
    return QJsonObject{{"role", "assistant"}, {"content", ""}, {"tool_calls", calls}};
}
// Word-like text of exactly `bytes` bytes. A run of one repeated letter costs
// like a random identifier (about 1.6 bytes a token), so tests that stand in
// for prompts and file contents use this, which costs like prose.
static QString filler(int bytes) {
    static const QString words = QStringLiteral(
        "the model reads the file and then writes a short answer about what it found ");
    QString out;
    while (out.size() < bytes) out += words;
    return out.left(bytes);
}

static QJsonObject toolMsg(const QString &name, int bytes) {
    return QJsonObject{{"role", "tool"}, {"tool_name", name}, {"content", QString(bytes, QChar('x'))}};
}
static QJsonObject toolMsgContent(const QString &name, const QString &content) {
    return QJsonObject{{"role", "tool"}, {"tool_name", name}, {"content", content}};
}
static QString okResult(const QJsonObject &result) {
    return QString::fromUtf8(QJsonDocument(QJsonObject{{"ok", true}, {"result", result}})
                                 .toJson(QJsonDocument::Compact));
}
// A read_file success result as AiTools builds it.
static QString readFileResult(int firstLine, int lines, int width) {
    QString content;
    for (int i = 0; i < lines; ++i)
        content += QString("%1\t%2\n").arg(firstLine + i, 6).arg(QString(width, QChar('r')));
    return okResult(QJsonObject{{"path", "big.txt"}, {"content", content}, {"lines_emitted", lines},
                                {"total_lines", 100000}, {"truncated", false}, {"offset", firstLine}});
}
static QString readFileOf(const QString &content, int offset, int lines) {
    return okResult(QJsonObject{{"path", "a.txt"}, {"content", content}, {"lines_emitted", lines},
                                {"total_lines", offset - 1 + lines + 50}, {"truncated", true},
                                {"offset", offset}});
}
static QJsonObject parse(const QString &s) { return QJsonDocument::fromJson(s.toUtf8()).object(); }
static QStringList roles(const QJsonArray &m) {
    QStringList r;
    for (const QJsonValue &v : m) r << v.toObject().value("role").toString();
    return r;
}
// Every tool message follows an assistant message whose tool_calls hold one
// call per tool message of its batch (no orphan results, no missing ones).
static bool pairsIntact(const QJsonArray &m) {
    int expect = 0;
    for (const QJsonValue &v : m) {
        const QJsonObject o = v.toObject();
        const QString role = o.value("role").toString();
        if (role == "assistant") {
            if (expect != 0) return false;
            expect = o.value("tool_calls").toArray().size();
        } else if (role == "tool") {
            if (expect <= 0) return false;
            --expect;
        } else if (role == "user") {
            if (expect != 0) return false;
        }
    }
    return expect == 0;
}

// No two assistant messages in a row (strict chat templates reject that).
static bool noAssistantPairs(const QJsonArray &m) {
    for (int i = 0; i + 1 < m.size(); ++i)
        if (m.at(i).toObject().value("role").toString() == "assistant"
            && m.at(i + 1).toObject().value("role").toString() == "assistant")
            return false;
    return true;
}
// The same call on the OpenAI-compatible wire: string arguments, ids on the
// tool messages.
static QJsonObject assistantCallOa(const QString &name, const QJsonObject &args, const QString &id) {
    QJsonArray calls{QJsonObject{
        {"id", id},
        {"type", "function"},
        {"function", QJsonObject{{"name", name},
                                 {"arguments", QString::fromUtf8(QJsonDocument(args).toJson(
                                                   QJsonDocument::Compact))}}}}};
    return QJsonObject{{"role", "assistant"}, {"content", ""}, {"tool_calls", calls}};
}
static QJsonObject toolMsgOa(const QString &name, const QString &id, const QString &content) {
    return QJsonObject{{"role", "tool"}, {"tool_call_id", id}, {"name", name}, {"content", content}};
}

// Samples for the estimate pin below (their real counts are in the test).
static QByteArray controlByteSample() {
    QByteArray out;
    for (int i = 0; i < 120; ++i) {
        // grep --color=always output: ESC sequences around file, line, match.
        out += "\x1b[35m\x1b[Ksrc/module" + QByteArray::number(i % 17) + ".cpp\x1b[m\x1b[K\x1b[36m\x1b[K:\x1b[m\x1b[K"
               "\x1b[32m\x1b[K" + QByteArray::number(100 + i * 7) + "\x1b[m\x1b[K\x1b[36m\x1b[K:\x1b[m\x1b[K"
               "    int \x1b[01;31m\x1b[Kvalue\x1b[m\x1b[K = compute(" + QByteArray::number(i) + ");\n";
        if (i % 4 == 0) {
            // A fixed-width record padded with NULs, with other control bytes.
            QByteArray rec = "id" + QByteArray::number(i) + QByteArray(8, '\0') + "\x01\x02name\x07\x08" +
                             QByteArray(5, '\0') + "\x7f\n";
            out += rec;
        }
    }
    return out;
}
static QByteArray asciiEscapedJsonSample() {
    // json.dumps(..., ensure_ascii=True) of Cyrillic, CJK and accented text.
    static const char *const words[] = {
        "\\u0418\\u0432\\u0430\\u043d", "\\u041c\\u043e\\u0441\\u043a\\u0432\\u0430",
        "\\u5317\\u4eac", "\\u6771\\u4eac\\u90fd", "caf\\u00e9", "\\u00fcber",
        "\\u043f\\u0440\\u0438\\u0432\\u0435\\u0442", "\\u6570\\u636e\\u5e93", "na\\u00efve \\u2014 ok",
        "\\u0414\\u0430\\u043d\\u043d\\u044b\\u0435",
    };
    QByteArray out = "[\n";
    for (int i = 0; i < 150; ++i) {
        out += "  {\"id\": " + QByteArray::number(i) + ", \"name\": \"" + words[i % 10] + "\", \"city\": \"" +
               words[(i * 3 + 1) % 10] + "\", \"note\": \"" + words[(i * 7 + 2) % 10] + " " + words[(i + 5) % 10] +
               "\"}" + (i < 149 ? ",\n" : "\n");
    }
    out += "]\n";
    return out;
}

int main(int argc, char **argv) {
    QCoreApplication app(argc, argv);
    std::printf("=== AI context budget ===\n");

    // ── Window discovery: parsing, clamping ──
    {
        std::printf("\n-- window discovery --\n");
        QJsonObject show{{"model_info", QJsonObject{{"general.architecture", "llama"},
                                                    {"llama.context_length", 131072}}}};
        check("ollama show: <arch>.context_length", windowFromOllamaShow(show).trained == 131072);
        QJsonObject params{{"parameters", "stop \"<|eot|>\"\nnum_ctx 32768\ntemperature 0.2"}};
        check("ollama show: num_ctx in parameters", windowFromOllamaShow(params).numCtx == 32768);
        QJsonObject two{{"parameters", "num_ctx 4096\ntemperature 0.2\nnum_ctx 32768"}};
        check(QStringLiteral("ollama show: the LAST num_ctx line counts (%1)")
                  .arg(windowFromOllamaShow(two).numCtx),
              windowFromOllamaShow(two).numCtx == 32768);
        check("ollama show: num_ctx 1 is clamped to 2048",
              windowFromOllamaShow(QJsonObject{{"parameters", "num_ctx 1"}}).numCtx == kMinWindow);
        check("ollama show: num_ctx 0 / absurd -> unknown",
              windowFromOllamaShow(QJsonObject{{"parameters", "num_ctx 0"}}).numCtx == 0
                  && windowFromOllamaShow(QJsonObject{{"parameters", "num_ctx 99999999999"}}).numCtx == 0);
        check("ollama show: nothing reported -> unknown", !windowFromOllamaShow(QJsonObject()).known());
        check("ollama show: tiny trained length clamped to 2048",
              windowFromOllamaShow(QJsonObject{{"model_info", QJsonObject{{"x.context_length", 1}}}})
                      .trained == kMinWindow);

        check("openai entry: context_length",
              contextWindowFromOpenAiModel(QJsonObject{{"id", "m"}, {"context_length", 200000}}) == 200000);
        check("openai entry: top_provider.context_length",
              contextWindowFromOpenAiModel(QJsonObject{
                  {"top_provider", QJsonObject{{"context_length", 65536}}}}) == 65536);
        check("openai entry: unknown -> 0", contextWindowFromOpenAiModel(QJsonObject{{"id", "m"}}) == 0);
        const int wrap = contextWindowFromOpenAiModel(QJsonObject{{"context_length", 4294975488.0}});
        check(QStringLiteral("openai entry: 4294975488 is not wrapped into a window (%1)").arg(wrap),
              wrap == 0);
        const int huge = contextWindowFromOpenAiModel(QJsonObject{{"context_length", 1e12}});
        check(QStringLiteral("openai entry: 1e12 -> unknown (%1)").arg(huge), huge == 0);
        check("openai entry: 1 -> 2048",
              contextWindowFromOpenAiModel(QJsonObject{{"context_length", 1}}) == kMinWindow);
        check("openai entry: negative -> unknown",
              contextWindowFromOpenAiModel(QJsonObject{{"context_length", -5}}) == 0);
        check("openai entry: numeric string accepted",
              contextWindowFromOpenAiModel(QJsonObject{{"context_length", "131072"}}) == 131072);
        check("openai entry: 2M clamped to the sane maximum",
              contextWindowFromOpenAiModel(QJsonObject{{"context_length", 2000000}}) == kMaxWindow);
    }

    // ── Window policy ──
    {
        std::printf("\n-- window policy --\n");
        auto W = [](int trained, int numCtx) { ReportedWindow w; w.trained = trained; w.numCtx = numCtx; return w; };
        check("default: big model keeps today's 8192", ollamaWindow(W(131072, 0), 0, 8192) == 8192);
        check("default: smaller model gets its real window", ollamaWindow(W(4096, 0), 0, 8192) == 4096);
        check("default: unknown -> 8192", ollamaWindow(W(0, 0), 0, 8192) == 8192);
        check("default: a smaller default is used as given", ollamaWindow(W(131072, 0), 0, 4096) == 4096);
        check("default: Modelfile num_ctx 16384 (> 8192) is honoured",
              ollamaWindow(W(32768, 16384), 0, 8192) == 16384);
        check("default: Modelfile num_ctx above the trained length is capped at it",
              ollamaWindow(W(32768, 65536), 0, 8192) == 32768);
        check("default: Modelfile num_ctx 4096 does not lower the default",
              ollamaWindow(W(131072, 4096), 0, 8192) == 8192);
        check("limit: follows the model up to the limit", ollamaWindow(W(131072, 0), 32768, 8192) == 32768);
        check("limit: smaller model under the limit", ollamaWindow(W(16384, 0), 32768, 8192) == 16384);
        check("limit: the limit beats a Modelfile num_ctx",
              ollamaWindow(W(131072, 12288), 65536, 8192) == 65536);
        check("limit: tiny value floored", ollamaWindow(W(131072, 0), 100, 8192) == kMinWindow);
        const int unknownWithLimit = ollamaWindow(W(0, 0), 131072, 8192);
        check(QStringLiteral("limit 131072, window unknown -> min(limit, 8192) (%1)").arg(unknownWithLimit),
              unknownWithLimit == 8192);
        check("limit 4096, window unknown -> 4096", ollamaWindow(W(0, 0), 4096, 8192) == 4096);
        check("remote: the reported window as is", remoteWindow(W(200000, 0)) == 200000);
        check("remote: unknown -> 0 (do not trim)", remoteWindow(W(0, 0)) == 0);
    }

    // ── Reply room and caps ──
    {
        std::printf("\n-- reply room --\n");
        check("reserve: 8192 -> 2048", replyReserve(8192) == 2048);
        check("reserve: 4096 -> 1024", replyReserve(4096) == 1024);
        check("reserve: 2048 -> 512", replyReserve(2048) == 512);
        check(QStringLiteral("2048 window: chat history has room (budget %1, not 256)")
                  .arg(promptBudget(2048, 0)),
              promptBudget(2048, 0) >= 1400);
        check("hard budget leaves 512 for the reply", hardPromptBudget(8192, 3000) == 8192 - 3000 - 512);
        check("reply: small prompt -> 2048", replyTokens(8192, 1000, 0) == 2048);
        const int slightlyOver = replyTokens(8192, 6500, 0);
        check(QStringLiteral("reply: slightly over budget -> what is left (%1)").arg(slightlyOver),
              slightlyOver == 8192 - 6500);
        check("reply: tool definitions count", replyTokens(8192, 4000, 3000) == 8192 - 7000);
        check("reply: never below 512", replyTokens(8192, 8000, 0) == 512);
        check("reply: unknown window -> 2048 as before", replyTokens(0, 99999, 0) == 2048);
        check("caps: unknown window -> no cap", toolResultTokenCap(0) == 0 && readFileTokenCap(0) == 0);
        check("caps: read_file's cap is below the tool-result cap",
              readFileTokenCap(8192) < toolResultTokenCap(8192) && readFileTokenCap(8192) > 0);
    }

    // ── Estimator ──
    {
        std::printf("\n-- estimate --\n");
        check("estimate: empty is 0", estimateTokens(QString()) == 0);
        // The estimate must never count less than 0.90 of any of three
        // reference tokenizers on any content class, on the raw text and on
        // the JSON-escaped text a tool result becomes; it may count more, up
        // to 2.5 times the largest of the three (tokenizers disagree by up to
        // 3.4 times: Hindi on cl100k against o200k). The counts are fixed:
        // they come from an offline review of this estimator that ran each
        // file through the published vocabularies of Qwen3 (tokenizer.json),
        // cl100k and o200k (tiktoken rank files), raw and JSON-escaped, with
        // no model and no network. Files with CR bytes (a CRLF checkout) are
        // read with the CRs removed, as they were counted.
        struct Counts { int qwen3, cl100k, o200k; };
        struct Sample { const char *file; Counts raw, escaped; };
        const Sample samples[] = {
            {"arabic.txt", {783, 1601, 602}, {783, 1601, 602}},
            {"base32.txt", {6840, 6529, 6342}, {6840, 6529, 6342}},
            {"base64.txt", {8913, 8618, 8207}, {8913, 8618, 8207}},
            {"bignums.txt", {10442, 3993, 3993}, {10442, 3993, 3993}},
            {"cjk.txt", {2240, 3440, 2241}, {2240, 3440, 2241}},
            {"cpp_code.txt", {2853, 2831, 2817}, {3180, 3158, 3149}},
            {"csv_floats.txt", {12000, 6061, 6061}, {12000, 6061, 6061}},
            {"csv_floats2.txt", {26272, 12171, 12171}, {26272, 12171, 12171}},
            {"cyrillic.txt", {1681, 1681, 1361}, {1681, 1681, 1361}},
            {"dna_fasta.txt", {6426, 6426, 6441}, {6426, 6426, 6441}},
            {"emoji.txt", {1501, 1951, 1351}, {1501, 1951, 1351}},
            {"emoji_chat.txt", {2430, 3304, 2432}, {2430, 3304, 2432}},
            {"french.txt", {1621, 1681, 1441}, {1621, 1681, 1441}},
            {"german_compounds.txt", {2762, 2802, 1802}, {2762, 2802, 1802}},
            {"int_matrix.txt", {6560, 6560, 6560}, {6720, 6720, 6720}},
            {"hashes.txt", {8907, 5910, 5928}, {8917, 5920, 5933}},
            {"hashtags.txt", {3199, 3199, 3076}, {3199, 3199, 3076}},
            {"hebrew.txt", {850, 2100, 826}, {850, 2100, 826}},
            {"hex_lines.txt", {14359, 9376, 9404}, {14367, 9384, 9406}},
            {"hex_onerun.txt", {14089, 9046, 9074}, {14089, 9046, 9074}},
            {"hindi.txt", {4080, 4401, 1281}, {4080, 4401, 1281}},
            {"java_longids.txt", {1535, 1535, 1599}, {1639, 1639, 1703}},
            {"json_min.txt", {6229, 4002, 4002}, {6428, 4201, 4201}},
            {"md_table.txt", {5962, 4216, 4216}, {6263, 4517, 4517}},
            {"minjs.txt", {4222, 4212, 4272}, {4253, 4243, 4301}},
            {"prose_en.txt", {3028, 2953, 2964}, {3035, 2960, 2970}},
            {"python_indented.txt", {2475, 2216, 2216}, {2763, 2504, 2504}},
            {"rand_lower.txt", {4947, 4947, 4745}, {4947, 4947, 4745}},
            {"rand_lower_nospace.txt", {4316, 4316, 4132}, {4316, 4316, 4132}},
            {"rep_eq.txt", {33, 36, 35}, {38, 41, 40}},
            {"rep_spaces.txt", {16, 31, 32}, {16, 31, 32}},
            {"sql_json_rows.txt", {9062, 5221, 5222}, {9067, 5226, 5226}},
            {"thai.txt", {940, 2560, 740}, {940, 2560, 740}},
            {"toolres_sql.txt", {8150, 5560, 5860}, {8755, 6165, 6165}},
            {"urls.txt", {4972, 4234, 4231}, {4972, 4234, 4231}},
            {"uuid_list.txt", {9802, 7085, 7075}, {9811, 7094, 7080}},
            {"uuids.txt", {9806, 7044, 7036}, {9813, 7051, 7040}},
            {"whitespace_json_pretty.txt", {2608, 2527, 2527}, {3277, 3196, 3271}},
            {"yaml_ci.txt", {887, 843, 844}, {937, 893, 894}},
            // Scripts (round 5): ordinary sentences in each script, counted
            // the same way (Qwen3 with the tokenizers library, cl100k and
            // o200k with js-tiktoken's bundled ranks; no network).
            {"amharic.txt", {1432, 2648, 2000}, {1440, 2656, 2008}},
            {"arabic2.txt", {545, 1082, 430}, {553, 1090, 438}},
            {"armenian.txt", {2416, 4456, 848}, {2424, 4464, 864}},
            {"bengali.txt", {2006, 2318, 721}, {2014, 2326, 735}},
            {"burmese.txt", {3112, 4024, 968}, {3120, 4032, 984}},
            {"chinese.txt", {434, 674, 469}, {442, 682, 477}},
            {"chinese_trad.txt", {377, 702, 486}, {385, 710, 494}},
            {"emoji_seq.txt", {2064, 2859, 1960}, {2064, 2859, 1960}},
            {"georgian.txt", {2272, 4200, 758}, {2280, 4208, 766}},
            {"greek.txt", {2209, 2257, 888}, {2217, 2265, 896}},
            {"gujarati.txt", {1760, 1976, 420}, {1768, 1984, 428}},
            {"gurmukhi.txt", {1804, 2008, 596}, {1812, 2016, 612}},
            {"hebrew2.txt", {562, 1343, 572}, {570, 1351, 580}},
            {"hindi2.txt", {1892, 2005, 614}, {1900, 2013, 627}},
            {"japanese_kana.txt", {719, 1016, 775}, {727, 1024, 783}},
            {"japanese_kanji.txt", {631, 928, 671}, {639, 936, 679}},
            {"kannada.txt", {2960, 3720, 768}, {2968, 3728, 776}},
            {"khmer.txt", {1952, 2584, 976}, {1960, 2592, 992}},
            {"korean.txt", {662, 949, 591}, {670, 957, 599}},
            {"lao.txt", {1512, 2704, 2232}, {1520, 2712, 2240}},
            {"malayalam.txt", {2866, 3472, 766}, {2874, 3480, 774}},
            {"mixed_scripts.txt", {1281, 1361, 969}, {1291, 1371, 979}},
            {"odia.txt", {2214, 2856, 1156}, {2222, 2864, 1172}},
            {"persian.txt", {885, 1121, 504}, {893, 1129, 513}},
            {"polish_turkish.txt", {650, 728, 576}, {658, 736, 584}},
            {"russian.txt", {699, 920, 520}, {707, 928, 528}},
            {"sinhala.txt", {2793, 3441, 968}, {2801, 3449, 976}},
            {"spaced_ints.txt", {11604, 8000, 8000}, {11604, 8000, 8000}},
            {"tamil.txt", {2528, 3136, 791}, {2536, 3144, 799}},
            {"telugu.txt", {3352, 3904, 852}, {3360, 3912, 860}},
            {"thai2.txt", {778, 1504, 666}, {778, 1504, 666}},
            {"tibetan.txt", {1976, 3008, 2192}, {1984, 3016, 2200}},
            {"ukrainian.txt", {867, 1037, 639}, {875, 1045, 647}},
            {"vietnamese2.txt", {474, 760, 488}, {482, 768, 496}},
        };
        auto most = [](const Counts &c) { return qMax(c.qwen3, qMax(c.cl100k, c.o200k)); };
        int read = 0;
        double lowest = 9.0;
        QString lowestAt;
        for (const Sample &sm : samples) {
            QFile f(QStringLiteral(NOTEPATRA_TOKEN_SAMPLES "/") + QLatin1String(sm.file));
            if (!f.open(QIODevice::ReadOnly)) {
                check(QStringLiteral("estimate: sample %1 readable").arg(sm.file), false);
                continue;
            }
            ++read;
            QByteArray raw = f.readAll();
            raw.replace("\r", "");
            const int r = estimateTokens(raw);
            // With the size: QString::fromUtf8(QByteArray) stops at a NUL.
            const int e = resultTokens(QString::fromUtf8(raw.constData(), raw.size()));
            const double rr = double(r) / most(sm.raw), er = double(e) / most(sm.escaped);
            const double low = qMin(rr, er);
            if (low < lowest) {
                lowest = low;
                lowestAt = QLatin1String(sm.file);
            }
            check(QStringLiteral("estimate: %1 raw %2 = %3 of the largest count (Qwen3 %4, cl100k %5, "
                                 "o200k %6), escaped %7 = %8")
                      .arg(sm.file).arg(r).arg(rr, 0, 'f', 2).arg(sm.raw.qwen3).arg(sm.raw.cl100k)
                      .arg(sm.raw.o200k).arg(e).arg(er, 0, 'f', 2),
                  rr >= 0.90 && er >= 0.90 && rr <= 2.5 && er <= 2.5);
        }
        check(QStringLiteral("estimate: all %1 samples read").arg(read), read == int(std::size(samples)));
        std::printf("  [info] lowest estimate / largest count: %.2f (%s)\n", lowest, qPrintable(lowestAt));
        // Unit rules.
        check("estimate: a word is one token", estimateTokens(QByteArray("hello")) == 1);
        check("estimate: a single space joins the next word",
              estimateTokens(QByteArray("hello world")) == 2);
        check("estimate: a single space before a digit is a token of its own",
              estimateTokens(QByteArray("7 8 9")) == 5);
        check("estimate: every digit is a token", estimateTokens(QByteArray("123456789")) == 9);
        check("estimate: digits in a float column each a token",
              estimateTokens(QByteArray("3.14159,2.71828")) == 12 + 3);
        check("estimate: a long word is not one token",
              estimateTokens(QByteArray("Donaudampfschifffahrtsgesellschaft")) >= 9);
        check("estimate: random letters about 1.8 a token",
              estimateTokens(QByteArray("qzxvbnmlkjhgfdsptrwcvbnmqwrtzpsd")) >= 17);
        check("estimate: a run of one repeated character is cheap",
              estimateTokens(QByteArray(320, '=')) == 10);
        // What is sent, not raw text: the estimate of a message (serialized
        // as JSON, as messageTokens counts it) with control bytes, and with
        // ASCII-escaped JSON, against what the model's tokenizer counts in
        // the decoded text. Counted offline (no network) with the tokenizers
        // library (Qwen3 1.7B and Gemma 4 E2B tokenizer.json) and tiktoken
        // (cl100k, o200k ranks); the samples are pinned by their hash, so a
        // change to them needs a new count.
        {
            // `ratio`: the estimate over the largest real count when the pin
            // was set (11972 / 10440 and 16844 / 15524). The estimate must
            // stay within 10% of it either way, so a drift of 20% up (over-
            // counting: the window fills too soon) or down (under-counting:
            // the prompt overflows the window) fails; and it never drops
            // below 0.95 of a real count.
            struct Pin { const char *name; QByteArray text; const char *sha; std::array<int, 4> real; double ratio; };
            const Pin pins[] = {
                // Qwen3, cl100k, o200k, Gemma 4
                {"control bytes (grep colours, NUL-padded records)", controlByteSample(), "96c65b919ef732d1",
                 {9391, 8220, 10440, 9751}, 1.1467},
                {"ASCII-escaped JSON", asciiEscapedJsonSample(), "82d1e4c26defe200", {13872, 10142, 10142, 15524},
                 1.0850},
            };
            for (const Pin &pin : pins) {
                const QByteArray sha =
                    QCryptographicHash::hash(pin.text, QCryptographicHash::Sha256).toHex().left(16);
                const QString text = QString::fromUtf8(pin.text.constData(), pin.text.size());
                const int est = messageTokens(msg(QStringLiteral("user"), text))
                                - messageTokens(msg(QStringLiteral("user"), QString()));
                const int most = *std::max_element(pin.real.begin(), pin.real.end());
                const double ratio = double(est) / most;
                check(QStringLiteral("estimate through the message JSON: %1 (sample %2): %3 = %4 of the "
                                     "largest real count %5, pinned at %6 +- 10%")
                          .arg(pin.name, QString::fromLatin1(sha)).arg(est).arg(ratio, 0, 'f', 2).arg(most)
                          .arg(pin.ratio, 0, 'f', 2),
                      sha == pin.sha && ratio >= 0.95 && qAbs(ratio / pin.ratio - 1.0) <= 0.10);
            }
        }
        check("estimate: a Hebrew letter costs its block's measured rate",
              estimateTokens(QString::fromUtf8("\xD7\xA9").repeated(100)) == 120);
        // A script nobody measured (Cherokee, 3 bytes a letter) counts at the
        // worst ratio measured, 1.10 tokens a byte: more than any measured one.
        check("estimate: a letter in an unmeasured block counts 1.10 tokens a byte",
              estimateTokens(QString::fromUtf8("\xE1\x8E\xA0").repeated(100)) == 330);
        // Bytes that are not UTF-8 never count less than an unmeasured letter.
        check("estimate: a stray byte counts like an unmeasured one",
              estimateTokens(QByteArray(100, char(0x80))) == 110
                  && estimateTokens(QByteArray("\xE1\x8E", 2)) == 3);
        const QString cjk = QString::fromUtf8("\xE6\xBC\xA2\xE5\xAD\x97\xE3\x83\x86\xE3\x82\xAD"
                                              "\xE3\x82\xB9\xE3\x83\x88").repeated(100);  // 600 chars
        const int cjkT = estimateTokens(cjk);
        check(QStringLiteral("estimate: 600 CJK characters -> at least 600 tokens (%1)").arg(cjkT),
              cjkT >= 600);
        const QString emoji = QString::fromUtf8("\xF0\x9F\x98\x80").repeated(300);
        const int emoT = estimateTokens(emoji);
        check(QStringLiteral("estimate: 300 emoji -> at least 300 tokens (%1)").arg(emoT), emoT >= 300);
        check("estimate: a Cyrillic letter costs its block's measured rate",
              estimateTokens(QString::fromUtf8("\xD0\xB0").repeated(100)) == 70);
        check("estimate: a Latin-1 letter costs its block's measured rate",
              estimateTokens(QString::fromUtf8("\xC3\xA9").repeated(100)) == 45);
        // Linear time. Long runs of word pieces joined by '-' or '=' and the
        // base64 of mostly-zero bytes once took seconds (quadratic: each
        // position rescanned the rest of its run). Each must cost about what
        // as many bytes of plain prose cost: at most 10 times, plus 50 ms
        // for the timer. Best of 3, so a busy machine does not fail it.
        {
            auto bestMs = [](const QByteArray &b, qint64 stopAbove) {
                qint64 best = -1;
                for (int k = 0; k < 3; ++k) {
                    QElapsedTimer e;
                    e.start();
                    volatile int n = estimateTokens(b);
                    (void)n;
                    const qint64 ms = e.nsecsElapsed() / 1000000;
                    if (best < 0 || ms < best) best = ms;
                    if (ms > stopAbove) break;  // already too slow: no need to repeat
                }
                return best;
            };
            const QByteArray prose = QByteArray("the quick brown fox jumps over a lazy dog ").repeated(1 << 15);
            const qint64 proseMs = bestMs(prose, 1 << 30);
            QByteArray zeros(768 * 1024, '\0');
            for (int i = 0; i < zeros.size(); i += 61) zeros[i] = char((i * 37) & 0xFF);
            const struct { const char *name; QByteArray bytes; } cases[] = {
                {"256 KB of \"word-\"", QByteArray("word-").repeated(256 * 1024 / 5)},
                {"256 KB of \"ab=\"", QByteArray("ab=").repeated(256 * 1024 / 3)},
                {"1 MB of base64 of mostly-zero bytes", zeros.toBase64()},
            };
            for (const auto &c : cases) {
                const qint64 bound = 10 * proseMs * c.bytes.size() / prose.size() + 50;
                const qint64 ms = bestMs(c.bytes, bound);
                check(QStringLiteral("estimate: %1 in %2 ms (bound %3 ms; prose %4 ms for %5 bytes)")
                          .arg(QLatin1String(c.name)).arg(ms).arg(bound).arg(proseMs).arg(prose.size()),
                      ms <= bound);
            }
        }
        // A JSON escape ends a run: hex lines escaped stay dense.
        QString hashes;
        for (int i = 0; i < 200; ++i)
            hashes += QString::number(qulonglong(i + 1) * 0x9E3779B97F4A7C15ULL, 16).rightJustified(16, '0')
                      + QString::number(qulonglong(i + 7) * 0xC2B2AE3D27D4EB4FULL, 16).rightJustified(16, '0')
                      + QLatin1Char('\n');
        const int hRaw = estimateTokens(hashes), hEsc = resultTokens(hashes);
        check(QStringLiteral("estimate: hex lines, escaped as a tool result, not cheaper (%1 vs %2)")
                  .arg(hEsc).arg(hRaw),
              hEsc >= hRaw);
        QString table;
        for (int i = 0; i < 400; ++i)
            table += QString("%1,%2,%3.%4\n").arg(i).arg(i * 37 % 1000).arg(i * 7).arg(i % 100);
        const int tabT = estimateTokens(table);
        check("estimate: pure (same input, same answer)", estimateTokens(table) == tabT);
        check("estimate: a trailing backslash ends", estimateTokens(QByteArray("abc\\")) == 2);

        const QString b64(400000, QChar('A'));  // a ~300 KB screenshot
        QJsonObject ollamaImg = msg("user", "what is this?");
        ollamaImg["images"] = QJsonArray{b64};
        check("image: Ollama images counted at a fixed cost, not their base64",
              messageTokens(ollamaImg) < 1200 && messageTokens(ollamaImg) >= kImageTokens);
        QJsonObject openAiImg{{"role", "user"}, {"content", QJsonArray{
            QJsonObject{{"type", "text"}, {"text", "what is this?"}},
            QJsonObject{{"type", "image_url"},
                        {"image_url", QJsonObject{{"url", "data:image/png;base64," + b64}}}}}}};
        check("image: OpenAI image_url part counted at a fixed cost",
              messageTokens(openAiImg) < 1200 && messageTokens(openAiImg) >= kImageTokens);
        QJsonArray m{msg("system", "S"), msg("user", "earlier"), msg("assistant", "reply"), ollamaImg};
        int cur = 3;
        const FitReport r = fitMessages(m, cur, promptBudget(8192, 0));
        check("image: attaching a screenshot drops no history", r.dropped == 0 && m.size() == 4);
    }

    // ── shrinkToolResult: measured as sent ──
    {
        std::printf("\n-- shrink --\n");
        const QString small = QStringLiteral("{\"ok\":true}");
        check("shrink: small result unchanged", shrinkToolResult(small, 1000) == small);
        check("shrink: no cap (0) leaves it alone",
              shrinkToolResult(QString(50000, 'z'), 0).size() == 50000);
        QString big;
        for (int i = 0; i < 4000; ++i) big += QString("row %1 of the output\n").arg(i);
        const QString capped = shrinkToolResult(big, 2000);
        check("shrink: generic result fits the cap as sent", resultTokens(capped) <= 2000);
        const QJsonObject o = parse(capped);
        check("shrink: generic result is valid JSON", !o.isEmpty());
        check("shrink: says it was truncated", o.value("truncated_by_host").toBool());
        check("shrink: hint says how to ask for less",
              o.value("note").toString().contains("offset") && o.value("note").toString().contains("LIMIT"));
        check("shrink: generic partial ends at a line boundary",
              o.value("partial").toString().endsWith("\n"));
        check("shrink: generic keeps most of the room (> 60% of the cap)", resultTokens(capped) > 1200);
        const QString emoji = QString::fromUtf8("\xF0\x9F\x98\x80").repeated(5000);
        const QString part = parse(shrinkToolResult(emoji, 1000)).value("partial").toString();
        check("shrink: never splits a surrogate pair",
              !part.isEmpty() && !part.at(part.size() - 1).isHighSurrogate());

        const QString rf = readFileResult(101, 600, 60);
        const QString rfCut = shrinkToolResult(rf, 2000);
        const QJsonObject root = parse(rfCut);
        const QJsonObject res = root.value("result").toObject();
        const QString content = res.value("content").toString();
        const int kept = res.value("lines_emitted").toInt();
        check("shrink read_file: fits the cap as sent", resultTokens(rfCut) <= 2000);
        check("shrink read_file: still a read_file result (no wrapper)",
              root.value("ok").toBool() && !root.contains("truncated_by_host"));
        check("shrink read_file: content ends at a line boundary", content.endsWith("\n"));
        check("shrink read_file: lines_emitted matches the content",
              kept > 0 && kept == content.count('\n'));
        check("shrink read_file: next_offset continues right after the last kept line",
              res.value("next_offset").toInt() == 101 + kept
                  && content.contains(QString("%1\t").arg(100 + kept, 6))
                  && !content.contains(QString("%1\t").arg(101 + kept, 6)));
        check("shrink read_file: truncated and the hint names the offset",
              res.value("truncated").toBool()
                  && res.value("hint").toString().contains(QString("offset=%1").arg(101 + kept)));
        check("shrink read_file: total_lines kept", res.value("total_lines").toInt() == 100000);

        // Zero whole lines fit: ASCII (a 2000-character line at offset 10).
        QString longLines;
        for (int i = 0; i < 3; ++i)
            longLines += QString("%1\t%2\n").arg(10 + i, 6).arg(QString(2000, QChar('x')));
        const QJsonObject zr =
            parse(shrinkToolResult(readFileOf(longLines, 10, 3), 300)).value("result").toObject();
        check(QStringLiteral("zero-line ASCII: at least the first line is kept (lines_emitted %1)")
                  .arg(zr.value("lines_emitted").toInt()),
              zr.value("lines_emitted").toInt() == 1
                  && zr.value("content").toString().startsWith(QString("%1\txxx").arg(10, 6)));
        check(QStringLiteral("zero-line ASCII: next_offset moves past it (%1)")
                  .arg(zr.value("next_offset").toInt()),
              zr.value("next_offset").toInt() == 11
                  && zr.value("hint").toString().contains("offset=11"));
        check("zero-line ASCII: the cut is marked and said plainly",
              zr.value("line_cut").toBool() && zr.value("content").toString().contains(lineCutMarker())
                  && zr.value("hint").toString().contains("too long"));
        // Zero whole lines fit: CJK (a 1990-character line 3) at a 4096 window.
        const QString cjkLine = QString::fromUtf8("\xE6\xBC\xA2").repeated(1990);
        const QString cjkContent = QString("%1\t%2\n").arg(3, 6).arg(cjkLine)
                                   + QString("%1\tshort\n").arg(4, 6);
        const QString cjkCut = shrinkToolResult(readFileOf(cjkContent, 3, 2), readFileTokenCap(4096));
        const QJsonObject cr = parse(cjkCut).value("result").toObject();
        check(QStringLiteral("zero-line CJK: first line kept, cut (%1 chars)")
                  .arg(cr.value("content").toString().size()),
              cr.value("lines_emitted").toInt() == 1 && cr.value("line_cut").toBool()
                  && cr.value("content").toString().contains(QString::fromUtf8("\xE6\xBC\xA2")));
        check(QStringLiteral("zero-line CJK: next_offset 4, not 3 (%1)").arg(cr.value("next_offset").toInt()),
              cr.value("next_offset").toInt() == 4);
        check("zero-line CJK: fits read_file's cap", resultTokens(cjkCut) <= readFileTokenCap(4096));

        // A read_file result at its own cap is not cut again on insertion,
        // whatever the content (JSON-heavy lines escape twice).
        for (int w : {8192, 4096, 2048}) {
            QString json;
            for (int ln = 1; ln <= 2000; ++ln)
                json += QString("%1\t%2\n").arg(ln, 6).arg("{\"a\":\"b\",\"c\":\"d\",\"e\":\"f\",\"g\":\"h\"}");
            const QString atCap = shrinkToolResult(readFileOf(json, 1, 2000), readFileTokenCap(w));
            check(QStringLiteral("window %1: JSON-heavy read_file at its cap passes the insertion cap")
                      .arg(w),
                  shrinkToolResult(atCap, toolResultTokenCap(w)) == atCap);
        }
    }

    // ── fitMessages: under budget is a no-op ──
    {
        QJsonArray m{msg("system", "S"), msg("user", "hi")};
        int cur = 1;
        const FitReport r = fitMessages(m, cur, 1000);
        check("fit: under budget leaves messages alone", r.elided == 0 && r.dropped == 0 && m.size() == 2);
    }

    // ── fitMessages: elision order, placeholders, omitted args ──
    {
        std::printf("\n-- elision --\n");
        const QString sys(2000, QChar('s'));
        QJsonArray m;
        m.append(msg("system", sys));                       // 0
        m.append(msg("user", "earlier question"));          // 1 (earlier turn)
        m.append(msg("assistant", QString(3000, 'a')));     // 2 (earlier turn)
        m.append(msg("user", "CURRENT QUESTION"));          // 3 current
        m.append(assistantCalls({"r1"}));                   // 4 round 1
        m.append(toolMsg("r1", 6000));                      // 5
        m.append(assistantCalls({"r2", "r3"}));             // 6 round 2
        m.append(toolMsg("r2", 6000));                      // 7
        m.append(toolMsg("r3", 6000));                      // 8
        m.append(assistantCalls({"r4"}));                   // 9 round 3 (newest)
        m.append(toolMsg("r4", 6000));                      // 10
        int cur = 3;
        const int total = estimateMessagesTokens(m);
        const int budget = total - estimateTokens(QByteArray(11000, 'x'));
        const FitReport r = fitMessages(m, cur, budget);
        check("fit: fits after elision", r.fits && estimateMessagesTokens(m) <= budget);
        check("fit: the oldest tool result went first", isElided(m.at(5).toObject()));
        check("fit: then the next oldest", isElided(m.at(7).toObject()));
        check("fit: no more than needed", !isElided(m.at(8).toObject()));
        check("fit: the newest batch kept whole", !isElided(m.at(10).toObject()) && r.shrunk == 0);
        check("fit: earlier turns kept while tool results suffice", r.dropped == 0 && cur == 3);
        const QJsonObject ph = parse(m.at(5).toObject().value("content").toString());
        check("fit: placeholder names the tool", ph.value("tool").toString() == "r1");
        check("fit: placeholder keeps the args",
              ph.value("args").toObject().value("path").toString() == "r1.txt");
        check("fit: placeholder says the result was elided",
              ph.value("note").toString().contains("result elided to save context"));
        check("fit: elided calls are reported with their original args",
              r.elidedCalls.size() == 2
                  && r.elidedCalls.at(0).toObject().value("name").toString() == "r1"
                  && r.elidedCalls.at(0).toObject().value("args").toObject()
                         .value("path").toString() == "r1.txt");
        check("fit: system prompt untouched", m.at(0).toObject().value("content").toString() == sys);
        check("fit: current user message untouched",
              m.at(3).toObject().value("content").toString() == "CURRENT QUESTION");
    }
    {
        // write_file with 3000 chars of content, then its result is elided.
        const QString body(3000, QChar('c'));
        QJsonArray m{msg("system", "S"), msg("user", "write it")};
        m.append(assistantCall("write_file", QJsonObject{{"path", "a.txt"}, {"content", body}}, "w1"));
        m.append(toolMsgContent("write_file", okResult(QJsonObject{{"path", "a.txt"}, {"bytes", 3000}})));
        m.append(assistantCalls({"read_file"}));
        m.append(toolMsg("read_file", 4000));
        int cur = 1;
        fitMessages(m, cur, estimateMessagesTokens(m) - 100);
        const QJsonObject args = m.at(2).toObject().value("tool_calls").toArray().at(0).toObject()
                                     .value("function").toObject().value("arguments").toObject();
        const QString wire = QString::fromUtf8(QJsonDocument(m).toJson(QJsonDocument::Compact));
        check("elided write_file: its large content argument is removed, not cut",
              !args.contains("content") && args.value("path").toString() == "a.txt");
        check(QStringLiteral("elided write_file: a separate field says what was left out (\"%1\")")
                  .arg(args.value("_omitted").toString()),
              args.value("_omitted").toString() == "content, 3000 chars");
        check("elided write_file: no marker is left inside any string",
              !wire.contains("more chars elided") && !wire.contains("ccc\\u2026")
                  && !wire.contains(QString(160, QChar('c'))));
        const QJsonObject ph = parse(m.at(3).toObject().value("content").toString());
        check("elided write_file: the placeholder keeps its status, ok",
              isElided(m.at(3).toObject()) && ph.value("status").toString() == "ok");
    }

    // ── fitMessages: earlier turns dropped as whole pairs ──
    {
        std::printf("\n-- dropping --\n");
        QJsonArray m{msg("system", "SYS"), msg("user", QString(4000, 'u')), msg("assistant", "a1"),
                     msg("user", "q2"), msg("assistant", "a2"), msg("user", "CURRENT")};
        int cur = 5;
        // Dropping the first user message alone would be enough.
        const int budget = estimateMessagesTokens(m) - estimateTokens(QByteArray(3900, 'u'));
        const FitReport r = fitMessages(m, cur, budget);
        check(QStringLiteral("drop: roles after dropping: %1").arg(roles(m).join(",")),
              m.size() >= 2 && m.at(1).toObject().value("role").toString() == "user");
        check("drop: the whole first pair went (2 messages)", r.dropped == 2 && cur == 3);
        check("drop: current user message kept", m.at(cur).toObject().value("content").toString() == "CURRENT");
    }
    {
        QJsonArray m;
        m.append(msg("system", "SYS"));
        for (int i = 0; i < 4; ++i) {
            m.append(msg("user", QString(1000, 'u')));
            m.append(msg("assistant", QString(1000, 'a')));
        }
        m.append(msg("user", "now"));
        int cur = m.size() - 1;
        fitMessages(m, cur, 700);
        bool alternates = m.at(1).toObject().value("role").toString() == "user";
        for (int i = 1; i + 1 < m.size(); ++i)
            if (m.at(i).toObject().value("role") == m.at(i + 1).toObject().value("role")) alternates = false;
        check(QStringLiteral("drop: user/assistant alternation kept (%1)").arg(roles(m).join(",")),
              alternates);
    }

    // ── fitMessages: the newest batch is SHRUNK ──
    {
        QJsonArray m;
        m.append(msg("system", "SYSTEM"));
        m.append(msg("user", QString(4000, 'u')));
        m.append(msg("assistant", QString(4000, 'a')));
        m.append(msg("user", "CURRENT"));
        m.append(assistantCalls({"read_file"}));
        m.append(QJsonObject{{"role", "tool"}, {"tool_name", "read_file"},
                             {"content", readFileResult(1, 1500, 60)}});
        int cur = 3;
        const FitReport r = fitMessages(m, cur, 2000);
        check("fit: earlier turns dropped", r.dropped == 2);
        check("fit: current index follows the drop", cur == 1);
        check("fit: system prompt is still first",
              m.at(0).toObject().value("content").toString() == "SYSTEM");
        const QJsonObject last = m.at(m.size() - 1).toObject();
        check("fit: the newest result is never elided", !isElided(last));
        const QJsonObject res = parse(last.value("content").toString()).value("result").toObject();
        check("fit: the newest result was shrunk, with content still there",
              r.shrunk == 1 && res.value("content").toString().size() > 500);
        check("fit: the shrunk result says where to continue",
              res.value("next_offset").toInt() == 1 + res.value("lines_emitted").toInt()
                  && res.value("hint").toString().contains("offset="));
        check("fit: fits", r.fits);
    }

    // ── A long Agent turn on the default window: 25 rounds, never refused ──
    // Replays what OllamaClient does each round: insert (capped), then fit.
    {
        std::printf("\n-- long turns on 8192 --\n");
        struct Case { const char *name; int sysBytes; int toolTokens; QString tool; };
        const QVector<Case> cases{
            {"Agent, write_file 3 KB each", 3800, 3179, "write_file"},
            {"Data, query_sql 2 KB results", 9636, 2349, "query_sql"},
            {"Agent, read_file only", 3800, 3179, "read_file"},
        };
        for (const Case &c : cases) {
            const int window = 8192;
            const int budget = promptBudget(window, c.toolTokens);
            const int hard = hardPromptBudget(window, c.toolTokens);
            QJsonArray m{msg("system", filler(c.sysBytes)), msg("user", "Do the job.")};
            int cur = 1;
            int maxAfter = 0, collapsed = 0;
            bool allSendable = true, pairsOk = true, essentials = true;
            for (int round = 1; round <= 25; ++round) {
                QJsonObject args;
                QString result;
                if (c.tool == "write_file") {
                    args = QJsonObject{{"path", QString("f%1.txt").arg(round)},
                                       {"content", filler(3000)}};
                    result = okResult(QJsonObject{{"path", args.value("path")}, {"bytes", 3000}});
                } else if (c.tool == "query_sql") {
                    args = QJsonObject{{"connection_name", "db"},
                                       {"sql", QString("SELECT * FROM t%1 LIMIT 50").arg(round)}};
                    QString rows;
                    for (int i = 0; i < 50; ++i) rows += QString("[%1,\"name %1\",%2],").arg(i).arg(i * 3);
                    result = okResult(QJsonObject{{"rows", rows.left(2000)}, {"rows_returned", 50}});
                } else {
                    args = QJsonObject{{"path", QString("src/f%1.cpp").arg(round)}};
                    result = shrinkToolResult(readFileResult(1, 400, 50), readFileTokenCap(window));
                }
                m.append(assistantCall(c.tool, args, QString("call_%1").arg(round)));
                m.append(toolMsgContent(c.tool, shrinkToolResult(result, toolResultTokenCap(window))));
                const FitReport r = fitMessages(m, cur, budget, hard, false);
                maxAfter = qMax(maxAfter, r.after);
                collapsed += r.collapsed;
                if (!r.fitsHard) allSendable = false;
                if (!pairsIntact(m)) pairsOk = false;
                if (m.at(0).toObject().value("content").toString().size() != c.sysBytes
                    || m.at(cur).toObject().value("content").toString() != "Do the job.")
                    essentials = false;
            }
            check(QStringLiteral("%1: every round sendable with tools (max %2 <= hard %3)")
                      .arg(c.name).arg(maxAfter).arg(hard),
                  allSendable);
            check(QStringLiteral("%1: assistant/tool pairs stay intact").arg(c.name), pairsOk);
            check(QStringLiteral("%1: system prompt and user message untouched").arg(c.name), essentials);
            if (QString(c.name).startsWith("Agent, write"))
                check(QStringLiteral("%1: older rounds were collapsed (%2)").arg(c.name).arg(collapsed),
                      collapsed > 0);
        }
    }

    // ── Collapsed rounds: one line each, newest round intact ──
    {
        std::printf("\n-- collapse --\n");
        QJsonArray m{msg("system", QString(3000, 's')), msg("user", "GO")};
        for (int i = 1; i <= 6; ++i) {
            m.append(assistantCall("read_file", QJsonObject{{"path", QString("src/x%1.cpp").arg(i)}},
                                   QString("c%1").arg(i)));
            m.append(toolMsgContent("read_file", readFileResult(1, 30, 60)));
        }
        m.append(msg("system", "NUDGE for round 6"));
        int cur = 1;
        // Hard limit too small for six rounds even with every older result
        // elided and the newest at its floor.
        const int hard = messageTokens(m.at(0).toObject()) + 750;
        const FitReport r = fitMessages(m, cur, hard - 200, hard, false);
        const QJsonObject summary = m.at(2).toObject();
        const QString text = summary.value("content").toString();
        check(QStringLiteral("collapse: %1 rounds collapsed, request sendable (%2 <= %3)")
                  .arg(r.collapsed).arg(r.after).arg(hard),
              r.collapsed > 0 && r.fitsHard);
        check(QStringLiteral("collapse: one summary line per call (\"%1\")").arg(text.section('\n', 0, 0)),
              isSummary(summary) && text.count("earlier in this turn: read_file path=src/x") == r.collapsed
                  && text.section('\n', 0, 0) == "earlier in this turn: read_file path=src/x1.cpp, ok");
        check("collapse: the lines ride on the next round's tool_calls message",
              summary.contains("tool_calls") && noAssistantPairs(m));
        check("collapse: pairs intact", pairsIntact(m));
        check("collapse: the newest round is still there",
              m.at(m.size() - 2).toObject().value("role").toString() == "tool"
                  && m.at(m.size() - 3).toObject().value("tool_calls").toArray().at(0).toObject()
                         .value("function").toObject().value("arguments").toObject()
                         .value("path").toString() == "src/x6.cpp");
        check("collapse: the newest round's note is kept",
              m.at(m.size() - 1).toObject().value("content").toString() == "NUDGE for round 6");
        check("collapse: collapsed calls are reported so they may be made again",
              r.elidedCalls.size() >= r.collapsed);
        // Final round, tight: older rounds collapse, the newest result stays
        // (shortened), its note stays.
        QJsonArray f = m;
        int fcur = cur;
        const int fhard = messageTokens(f.at(0).toObject()) + 420;
        const FitReport fr = fitMessages(f, fcur, fhard, fhard, true);
        int tools = 0;
        for (const QJsonValue &v : f) tools += v.toObject().value("role").toString() == "tool";
        check(QStringLiteral("final round: older rounds collapsed, the newest result kept, sendable "
                             "(%1 tool message(s), %2 <= %3)").arg(tools).arg(fr.after).arg(fhard),
              tools == 1 && fr.notShown == 0 && fr.fitsHard);
        check("final round: the note survives",
              f.at(f.size() - 1).toObject().value("content").toString().startsWith("NUDGE for round 6"));
        check("final round: user message is still the one before",
              f.at(fcur).toObject().value("content").toString() == "GO");
        check("final round: no two assistant messages in a row", noAssistantPairs(f));
        // So tight that not even a "not shown" line fits: then the newest
        // round collapses as well, and the note stays.
        QJsonArray g = m;
        int gcur = cur;
        const int ghard = messageTokens(g.at(0).toObject()) + 60;
        const FitReport gr = fitMessages(g, gcur, ghard, ghard, true);
        bool anyTool = false;
        for (const QJsonValue &v : g) if (v.toObject().value("role").toString() == "tool") anyTool = true;
        check(QStringLiteral("final round, no room at all: everything collapsed (%1 <= %2)")
                  .arg(gr.after).arg(ghard),
              !anyTool && gr.fitsHard && noAssistantPairs(g));
        check("final round, no room at all: the note survives",
              g.at(g.size() - 1).toObject().value("content").toString().startsWith("NUDGE for round 6"));
        check("final round, no room at all: the note says the results did not fit",
              g.at(g.size() - 1).toObject().value("content").toString().endsWith(
                  "did not fit this model's window: only the calls are listed above.")
                  && !g.at(g.size() - 1).toObject().value("content").toString().contains("above could not be shown"));
    }

    // ── Statuses that say what happened: rejected and queued writes ──
    {
        std::printf("\n-- summary statuses --\n");
        const QString rejected = QStringLiteral(
            "{\"ok\":false,\"error_kind\":\"user_rejected\",\"message\":\"The user rejected this write\"}");
        const QString queued = QStringLiteral(
            "{\"ok\":true,\"result\":{\"path\":\"a.txt\",\"dry_run\":true},"
            "\"host_enforced_dry_run\":true,\"host_note\":\"queued\"}");
        const QString cancelled = QStringLiteral(
            "{\"ok\":false,\"error_kind\":\"user_cancelled\",\"message\":\"cancelled\"}");
        check("status: a rejected write", resultStatus(rejected) == "rejected by the user");
        check("status: a host-forced dry run", resultStatus(queued) == "queued for review, not written");
        check("status: a cancelled approval",
              resultStatus(cancelled) == "cancelled before the user decided, not run");
        check("status: plain ok / failed still",
              resultStatus("{\"ok\":true}") == "ok" && resultStatus("{\"ok\":false}") == "failed");
        // Through the placeholder and the collapse: never "ok" or "failed".
        QJsonArray m{msg("system", filler(2000)), msg("user", "WRITE")};
        m.append(assistantCall("write_file", QJsonObject{{"path", "r.txt"}, {"content", filler(2000)}}, "w1"));
        m.append(toolMsgContent("write_file", rejected));
        m.append(assistantCall("write_file", QJsonObject{{"path", "q.txt"}, {"content", filler(2000)}}, "w2"));
        m.append(toolMsgContent("write_file", queued));
        m.append(assistantCall("read_file", QJsonObject{{"path", "x.txt"}}, "r3"));
        m.append(toolMsgContent("read_file", readFileResult(1, 40, 60)));
        int cur = 1;
        const int hard = messageTokens(m.at(0).toObject()) + 700;
        fitMessages(m, cur, hard - 100, hard, false);
        const QString lines = m.at(2).toObject().value("content").toString();
        check(QStringLiteral("summary: the rejected write says so (\"%1\")").arg(lines.section('\n', 0, 0)),
              lines.contains("write_file path=r.txt, rejected by the user"));
        check(QStringLiteral("summary: the queued write says so (\"%1\")").arg(lines.section('\n', 1, 1)),
              lines.contains("write_file path=q.txt, queued for review, not written"));
        check("summary: neither is called ok or failed",
              !lines.contains("r.txt, failed") && !lines.contains("q.txt, ok"));
    }

    // ── Strict alternation on both wires ──
    {
        std::printf("\n-- alternation --\n");
        for (const bool oa : {false, true}) {
            const QString wire = oa ? QStringLiteral("OpenAI-compatible") : QStringLiteral("Ollama");
            QJsonArray m{msg("system", filler(3000)), msg("user", "old"), msg("assistant", "old answer"),
                         msg("user", "GO")};
            for (int i = 1; i <= 8; ++i) {
                const QJsonObject args{{"path", QString("src/f%1.cpp").arg(i)}};
                const QString id = QString("c%1").arg(i);
                QJsonObject a = oa ? assistantCallOa("read_file", args, id) : assistantCall("read_file", args, id);
                a["content"] = QString("Reading file %1.").arg(i);
                m.append(a);
                m.append(oa ? toolMsgOa("read_file", id, readFileResult(1, 30, 60))
                            : toolMsgContent("read_file", readFileResult(1, 30, 60)));
            }
            int cur = 3;
            const int sys = messageTokens(m.at(0).toObject());
            bool ok = true, pairs = true, kept = true;
            int collapsedMax = 0;
            // Tighter and tighter, tool rounds and final rounds.
            for (int extra = 2400; extra >= 300; extra -= 300) {
                for (const bool fin : {false, true}) {
                    QJsonArray x = m;
                    int c = cur;
                    const FitReport r = fitMessages(x, c, sys + extra - 200, sys + extra, fin);
                    collapsedMax = qMax(collapsedMax, r.collapsed);
                    if (!noAssistantPairs(x)) ok = false;
                    if (!pairsIntact(x)) pairs = false;
                    if (x.at(c).toObject().value("content").toString() != "GO") kept = false;
                }
            }
            check(wire + QStringLiteral(": vacuity: rounds were collapsed (up to %1)").arg(collapsedMax),
                  collapsedMax >= 3);
            check(wire + ": never two assistant messages in a row", ok);
            check(wire + ": assistant/tool pairs intact", pairs);
            check(wire + ": the current user message stays", kept);
        }
    }

    // ── Over the budget: rounds already elided collapse first ──
    {
        std::printf("\n-- elided rounds collapse --\n");
        QJsonArray m{msg("system", filler(3000)), msg("user", "GO")};
        for (int i = 1; i <= 12; ++i) {
            m.append(assistantCall("write_file", QJsonObject{{"path", QString("f%1.txt").arg(i)},
                                                             {"content", filler(3000)}},
                                   QString("w%1").arg(i)));
            m.append(toolMsgContent("write_file", okResult(QJsonObject{{"path", QString("f%1.txt").arg(i)},
                                                                       {"bytes", 3000}})));
        }
        int cur = 1;
        // Elide everything older first (a budget that forces it), then ask
        // for a little less: the elided rounds must go, not sit at ~100
        // tokens each until the hard limit.
        QJsonArray e = m;
        int ecur = cur;
        fitMessages(e, ecur, messageTokens(e.at(0).toObject()) + 2600, 1 << 20, false);
        int elidedRounds = 0;
        for (const QJsonValue &v : e) elidedRounds += isElided(v.toObject());
        const int before = estimateMessagesTokens(e);
        const FitReport r = fitMessages(e, ecur, before - 50, 1 << 20, false);
        check(QStringLiteral("vacuity: older rounds were elided (%1)").arg(elidedRounds), elidedRounds >= 8);
        check(QStringLiteral("elided rounds collapse when over the budget, though far under the hard "
                             "limit (%1 collapsed, %2 -> %3)").arg(r.collapsed).arg(before).arg(r.after),
              r.collapsed >= 1 && r.fits);
        check("elided rounds collapse: pairs and alternation intact", pairsIntact(e) && noAssistantPairs(e));
    }

    // ── Final round after a large parallel batch: results stay ──
    {
        std::printf("\n-- final round after a large batch --\n");
        // {window, results, must some be left out}
        const QVector<std::array<int, 3>> cases{{4096, 12, 0}, {8192, 25, 0}, {4096, 40, 1}};
        for (const auto &cs : cases) {
            const int window = cs[0], n = cs[1];
            const bool mustLeaveOut = cs[2] != 0;
            QJsonArray m{msg("system", filler(3000)), msg("user", "Read them all.")};
            QJsonArray calls;
            for (int i = 1; i <= n; ++i)
                calls.append(QJsonObject{{"id", QString("c%1").arg(i)},
                                         {"type", "function"},
                                         {"function", QJsonObject{{"name", "read_file"},
                                                                  {"arguments", QJsonObject{{"path", QString("src/f%1.cpp").arg(i)}}}}}});
            m.append(QJsonObject{{"role", "assistant"}, {"content", ""}, {"tool_calls", calls}});
            for (int i = 1; i <= n; ++i)
                m.append(toolMsgContent("read_file",
                                        shrinkToolResult(readFileResult(1, 400, 50), readFileTokenCap(window))));
            m.append(msg("system", "The tool budget for this turn is used up. Answer the user's request "
                                   "now from the tool results above."));
            int cur = 1;
            const QJsonArray orig = m;
            const int budget = promptBudget(window, 0), hard = hardPromptBudget(window, 0);
            const int target = roomBudget(window, 0, true);  // the full reply reserve
            const FitReport r = fitMessages(m, cur, budget, hard, true, target);
            int shown = 0, notShown = 0;
            bool contentLeft = true, lastOnesLeftOut = true;
            QStringList listed;
            for (const QJsonValue &v : m) {
                const QJsonObject o = v.toObject();
                const QString role = o.value("role").toString();
                if (role == "assistant") {
                    for (const QString &l : summaryLines(o.value("content").toString()))
                        if (l.endsWith(", " + notShownNote())) listed << l;
                    continue;
                }
                if (role != "tool") continue;
                ++shown;
                if (parse(o.value("content").toString()).value("result").toObject()
                        .value("content").toString().isEmpty())
                    contentLeft = false;
            }
            notShown = listed.size();
            for (int i = 0; i < notShown; ++i)
                if (!listed[i].contains(QString("path=src/f%1.cpp,").arg(shown + 1 + i)))
                    lastOnesLeftOut = false;
            int callsLeft = 0;
            for (const QJsonValue &v : m)
                callsLeft += v.toObject().value("tool_calls").toArray().size();
            const QString note = m.at(m.size() - 1).toObject().value("content").toString();
            const QString tag = QStringLiteral("%1 results on %2:").arg(n).arg(window);
            check(tag + QStringLiteral(" leaves the full reply reserve (%1 <= %2)").arg(r.after).arg(target),
                  r.fitsHard && r.after <= target);
            check(tag + QStringLiteral(" results are still sent (%1 shown, %2 not shown)").arg(shown).arg(notShown),
                  shown >= 1 && shown + notShown == n && contentLeft);
            check(tag + " the newest round was not collapsed", r.collapsed == 0);
            if (mustLeaveOut)
                check(tag + QStringLiteral(" vacuity: too many to keep, some left out (%1, report %2)")
                                .arg(notShown).arg(r.notShown),
                      notShown > 0 && r.notShown == notShown);
            check(tag + QStringLiteral(" the ones left out are the last ones, one line each (\"%1\")")
                            .arg(listed.value(0)),
                  lastOnesLeftOut && callsLeft == shown);
            if (mustLeaveOut)
            {
                int keptTokens = 0;
                for (const QJsonValue &v : m)
                    if (v.toObject().value("role").toString() == "tool")
                        keptTokens += messageTokens(v.toObject());
                const int avg = shown ? keptTokens / shown : 0;
                // Kept results share the room; with too few kept, room is
                // left that the next one (cut to at most minEach) would fit
                // in.
                const int minEach = kMinToolResultTokens / 2 + 24;
                const QJsonObject next = orig.at(3 + shown).toObject();
                const QJsonObject nextCall = orig.at(2).toObject().value("tool_calls").toArray()
                                                 .at(shown).toObject();
                const int nextCost = qMin(messageTokens(next), minEach)
                    + estimateTokens(QString::fromUtf8(QJsonDocument(nextCall).toJson(QJsonDocument::Compact)))
                    - (estimateTokens(listed.value(0)) + 1);
                check(tag + QStringLiteral(" as many kept as fit (%1 kept, %2 tokens each on average, "
                                           "%3 left over, the next needs %4)")
                                .arg(shown).arg(avg).arg(target - r.after).arg(nextCost),
                      shown > 0 && target - r.after < nextCost
                          // kept ones cut no deeper than one more would need
                          && (notShown == 0 || avg * shown <= minEach * (shown + 1) + 8 * shown));
            }
            check(tag + QStringLiteral(" the note says what is not shown (\"%1\")").arg(note.section("\n\n", 1)),
                  notShown == 0 ? !note.contains("could not be shown")
                                : note.contains(QStringLiteral("%1 of the %2 tool results above could not be shown")
                                                    .arg(notShown).arg(n)));
            check(tag + " pairs intact, no assistant pairs", pairsIntact(m) && noAssistantPairs(m));
        }
    }

    // ── The reply room each request aims for ──
    {
        std::printf("\n-- reply room per round --\n");
        bool toolOk = true, finalOk = true;
        QString firstBad;
        for (const int window : {2048, 4096, 8192, 16384, 32768, 131072}) {
            for (const int tools : {0, 600, 2400}) {
                if (window - tools < 1024) continue;
                const int reserve = replyReserve(window);
                const int want = qMin(reserve, kToolRoundReply);
                const int toolLeave = window - tools - roomBudget(window, tools, false);
                // The hard limit always leaves min(kMinReply, reserve) <= want,
                // so min(reserve, 1024) is always possible.
                if (toolLeave < want) {
                    toolOk = false;
                    if (firstBad.isEmpty()) firstBad = QStringLiteral("%1/%2: %3").arg(window).arg(tools).arg(toolLeave);
                }
                if (window - tools - roomBudget(window, tools, true) < reserve
                    && roomBudget(window, tools, true) != promptBudget(window, tools))
                    finalOk = false;
            }
        }
        check(QStringLiteral("a tool round leaves min(reserve, %1) for the reply %2").arg(kToolRoundReply).arg(firstBad),
              toolOk);
        check("the final round aims for the full reserve", finalOk);
        check(QStringLiteral("8192, no tools: tool round leaves %1, final %2")
                  .arg(8192 - roomBudget(8192, 0, false)).arg(8192 - roomBudget(8192, 0, true)),
              8192 - roomBudget(8192, 0, false) == kToolRoundReply
                  && 8192 - roomBudget(8192, 0, true) >= replyReserve(8192));
    }

    // ── The newest call's large argument goes when the reply needs room ──
    {
        std::printf("\n-- newest call arguments --\n");
        const QString sql = QString("SELECT ") + QString(290, 'c') + " FROM t";
        auto build = [&]() {
            QJsonArray m{msg("system", filler(2000)), msg("user", "WRITE")};
            QJsonObject a = assistantCall("write_file", QJsonObject{{"path", "big.cpp"}, {"content", filler(3000)}}, "w1");
            QJsonArray calls = a.value("tool_calls").toArray();
            calls.append(QJsonObject{{"id", "q1"}, {"type", "function"},
                                     {"function", QJsonObject{{"name", "query_sql"},
                                                              {"arguments", QJsonObject{{"sql", sql}}}}}});
            a["tool_calls"] = calls;
            m.append(a);
            m.append(toolMsgContent("write_file", okResult(QJsonObject{{"path", "big.cpp"}, {"bytes_written", 3000}})));
            m.append(toolMsgContent("query_sql", okResult(QJsonObject{{"rows", QJsonArray{1, 2}}})));
            return m;
        };
        QJsonArray m = build();
        const int total = estimateMessagesTokens(m);
        int cur = 1;
        // Over the reply's room but under the hard limit.
        const FitReport r = fitMessages(m, cur, total - 400, total + 1000, false, total - 300);
        const QJsonArray calls = m.at(2).toObject().value("tool_calls").toArray();
        const QJsonObject w = calls.at(0).toObject().value("function").toObject().value("arguments").toObject();
        const QJsonObject q = calls.at(1).toObject().value("function").toObject().value("arguments").toObject();
        check(QStringLiteral("over the room: the written content is left out, the path kept (%1 <= %2)")
                  .arg(r.after).arg(total - 300),
              !w.contains("content") && w.value("path").toString() == "big.cpp"
                  && w.value("_omitted").toString().startsWith("content, ") && r.argsOmitted == 1
                  && r.after <= total - 300);
        check("over the room: the query's SQL stays", q.value("sql").toString() == sql);
        check("over the room: both results stay", m.size() == 5 && !isElided(m.at(3).toObject())
                                                      && !isElided(m.at(4).toObject()));
        QJsonArray m2 = build();
        int cur2 = 1;
        const FitReport r2 = fitMessages(m2, cur2, total + 10, total + 1000, false, total + 1000);
        check("within the budget: the newest call is untouched",
              r2.argsOmitted == 0 && m2.at(2).toObject() == build().at(2).toObject());
        // An earlier question and answer go before the written content: a
        // larger window never keeps less (the same budget decides both).
        QJsonArray m3 = build();
        m3.insert(1, msg("user", "an earlier question " + filler(400)));
        m3.insert(2, msg("assistant", "an earlier answer " + filler(400)));
        int cur3 = 3;
        const int total3 = estimateMessagesTokens(m3);
        const int pair = messageTokens(m3.at(1).toObject()) + messageTokens(m3.at(2).toObject());
        const FitReport r3 = fitMessages(m3, cur3, total3 - pair + 5, total3 + 1000, false, total3 + 1000);
        check(QStringLiteral("history goes first: the earlier pair is dropped (%1), the content stays (%2 omitted)")
                  .arg(r3.dropped).arg(r3.argsOmitted),
              r3.dropped == 2 && r3.argsOmitted == 0 && m3.at(2).toObject() == build().at(2).toObject());
        // Two rounds in the turn: over the budget, the older round's result
        // is elided and the round collapses to a summary line first (steps a
        // and collapseElided), so only the newest round is left when its
        // call's long content goes.
        QJsonArray m4{msg("system", filler(2000)), msg("user", "WRITE TWO")};
        for (const char *f : {"one.cpp", "two.cpp"}) {
            const bool newest = QByteArray(f) == "two.cpp";
            m4.append(assistantCall("write_file", QJsonObject{{"path", f}, {"content", filler(newest ? 3000 : 400)}},
                                    QString("w_") + f));
            m4.append(toolMsgContent("write_file", okResult(QJsonObject{{"path", f}, {"bytes_written", 3000}})));
        }
        int cur4 = 1;
        const int total4 = estimateMessagesTokens(m4);
        const FitReport r4 = fitMessages(m4, cur4, total4 - 400, total4 + 2000, false, total4 + 2000);
        auto argsAt = [&](int i) {
            return m4.at(i).toObject().value("tool_calls").toArray().at(0).toObject()
                .value("function").toObject().value("arguments").toObject();
        };
        const QString older = m4.at(2).toObject().value("content").toString();
        check(QStringLiteral("two rounds: the older one is a summary line, the newest call's content goes (%1 omitted)")
                  .arg(r4.argsOmitted),
              r4.argsOmitted == 1 && m4.size() == 4 && older.contains("write_file path=one.cpp, ok")
                  && !argsAt(2).contains("content") && argsAt(2).value("path").toString() == "two.cpp"
                  && argsAt(2).value("_omitted").toString().startsWith("content, "));
    }

    // ── The correction factor from reported prompt sizes ──
    {
        std::printf("\n-- correction factor --\n");
        check("reported twice the estimate -> 2", nextEstimateFactor(1.0, 1000, 2000) == 2.0);
        // A lower count is no evidence (Ollama leaves a cached prefix out of
        // it): the factor never comes down from a report.
        check("a lower report leaves it", nextEstimateFactor(2.0, 1000, 1500) == 2.0);
        check("a much lower report leaves it", nextEstimateFactor(2.0, 1000, 400) == 2.0);
        check("from 3, three low reports leave it at 3",
              nextEstimateFactor(nextEstimateFactor(nextEstimateFactor(3.0, 1000, 1000), 1000, 1000), 1000, 1000)
                  == 3.0);
        check("a higher report is taken at once", nextEstimateFactor(1.5, 1000, 2500) == 2.5);
        check("a count larger than the window is ignored", nextEstimateFactor(1.0, 1000, 9000, 8192) == 1.0);
        check("a count at the window is taken", nextEstimateFactor(1.0, 4096, 8192, 8192) == 2.0);
        check("window unknown: a large count is taken (capped)", nextEstimateFactor(1.0, 1000, 9000, 0) == 3.0);
        check("never below 1", nextEstimateFactor(1.0, 1000, 400) == 1.0);
        check("at most 3", nextEstimateFactor(1.0, 1000, 9000) == 3.0);
        check("a small request (estimate < 200) teaches nothing", nextEstimateFactor(1.0, 150, 600) == 1.0);
        check("no report teaches nothing", nextEstimateFactor(1.5, 1000, 0) == 1.5);
        check("scaled budget: (budget + tools) / factor - tools", scaledBudget(5000, 1000, 2.0) == 2000);
        check("factor 1 leaves the budget", scaledBudget(5000, 1000, 1.0) == 5000);
        // planRequest: twice the factor keeps about half, and what is sent
        // still fits when the real count is twice the estimate.
        QJsonArray base{msg("system", filler(400))};
        for (int i = 0; i < 40; ++i) {
            base.append(msg("user", "question " + filler(300)));
            base.append(msg("assistant", "answer " + filler(300)));
        }
        base.append(msg("user", "NOW"));
        QJsonArray m1 = base, m2 = base;
        int c1 = m1.size() - 1, c2 = m2.size() - 1;
        const RequestPlan p1 = planRequest(m1, c1, 8192, 0, 0, false, false, 1.0);
        const RequestPlan p2 = planRequest(m2, c2, 8192, 0, 0, false, false, 2.0);
        check(QStringLiteral("factor 2 keeps about half (%1 -> %2)").arg(p1.report.after).arg(p2.report.after),
              p2.report.after * 10 >= p1.report.after * 4 && p2.report.after * 10 <= p1.report.after * 6);
        check(QStringLiteral("factor 2: twice the estimate and the reply fit (2 x %1 + %2 <= 8192)")
                  .arg(p2.report.after).arg(p2.replyTokens),
              2 * p2.report.after + p2.replyTokens <= 8192 && p2.replyTokens >= kToolRoundReply);

        // Earlier questions and answers stay while the whole request leaves
        // the reply min(reserve, 1024); only past that is a pair dropped,
        // and then only as many as needed (the reply never gets less).
        for (const bool tools : {true, false}) {
            const int defs = tools ? 3400 : 0;
            QJsonArray conv{msg("system", filler(2400))};
            int pairsKept = 0, pairsSent = 0, lastDropped = 0, lastReply = 0;
            bool everDroppedWithRoom = false, everOver = false;
            for (int q = 0; q < 30; ++q) {
                conv.append(msg("user", "question " + filler(60)));
                QJsonArray m = conv;
                int c = m.size() - 1;
                const int untrimmed = estimateMessagesTokens(m);
                const RequestPlan p = planRequest(m, c, 8192, defs, tools ? 0 : 0, tools, false, 1.0);
                const bool roomWithAll = untrimmed + defs + kToolRoundReply <= 8192;
                if (p.report.dropped > 0 && roomWithAll) everDroppedWithRoom = true;
                if (p.report.after + defs + p.replyTokens > 8192 || p.replyTokens < kToolRoundReply)
                    everOver = true;
                pairsSent = (m.size() - 2) / 2;
                pairsKept = qMax(pairsKept, pairsSent);
                lastDropped = p.report.dropped;
                lastReply = p.replyTokens;
                conv.append(msg("assistant", "answer " + filler(1900)));
            }
            const QString t = tools ? QStringLiteral("tools") : QStringLiteral("no tools");
            check(QStringLiteral("history (%1): no pair is dropped while the whole request leaves 1024 "
                                 "for the reply").arg(t),
                  !everDroppedWithRoom);
            check(QStringLiteral("history (%1): once it does not, pairs go and the reply keeps 1024 "
                                 "(%2 pairs at most, %3 dropped last, reply %4)")
                      .arg(t).arg(pairsKept).arg(lastDropped).arg(lastReply),
                  lastDropped > 0 && !everOver);
        }

        // The factor rises during a turn (a review's arithmetic case): on the
        // OpenAI-compatible wire the tool definitions (here 3450) stay in the
        // final round, so a first request accepted at factor 1 can leave a
        // continuation that no trimming fits. It is then refused, never sent
        // past the window.
        const int defs = 3450;
        int refusedMid = 0, sentRaised = 0;
        for (int sysWords : {1500, 2500, 3000}) {
            QJsonArray m{msg("system", QString("word ").repeated(sysWords)),
                         msg("user", "fix the bug in parser.cpp")};
            int cur = 1;
            const RequestPlan first = planRequest(m, cur, 8192, defs, defs, true, false, 1.0);
            if (first.refused) continue;
            const QJsonObject call{{"id", "c1"}, {"type", "function"},
                                   {"function", QJsonObject{{"name", "read_file"},
                                                            {"arguments", QJsonObject{{"path", "parser.cpp"}}}}}};
            m.append(QJsonObject{{"role", "assistant"}, {"content", ""}, {"tool_calls", QJsonArray{call}}});
            m.append(QJsonObject{{"role", "tool"}, {"tool_name", "read_file"},
                                 {"content", QString("int x = 1; // code\n").repeated(200)}});
            for (double f : {1.0, 1.2, 1.5, 1.8, 2.0}) {
                QJsonArray mm = m;
                int c = cur;
                const RequestPlan p = planRequest(mm, c, 8192, defs, defs, true, true, f);
                if (p.refused) {
                    ++refusedMid;
                    continue;
                }
                if (f > 1.0) ++sentRaised;
                const int sent = int(std::ceil(f * (estimateMessagesTokens(mm) + p.toolTokens)));
                check(QStringLiteral("factor rises to %1 mid-turn (system %2 words): %3 + reply %4 <= 8192")
                          .arg(f).arg(sysWords).arg(sent).arg(p.replyTokens),
                      sent + p.replyTokens <= 8192);
            }
        }
        check(QStringLiteral("factor rises mid-turn: some continuations no longer fit and are refused (%1)")
                  .arg(refusedMid), refusedMid > 0);
        // A refusal mid-turn names everything the request still needs,
        // shortened as far as it goes (summary lines, the final round's
        // note): never fewer tokens than the room it says is missing.
        int refusals = 0, contradictions = 0;
        for (int sysWords = 4500; sysWords <= 4900; sysWords += 2) {
            const double f = 1.6;
            QJsonArray m{msg("system", QString("word ").repeated(sysWords)), msg("user", "please read the file")};
            const QJsonObject call{{"id", "c1"}, {"type", "function"},
                                   {"function", QJsonObject{{"name", "read_file"},
                                                            {"arguments", QJsonObject{{"path", "a.txt"}}}}}};
            m.append(QJsonObject{{"role", "assistant"}, {"content", ""}, {"tool_calls", QJsonArray{call}}});
            m.append(QJsonObject{{"role", "tool"}, {"tool_call_id", "c1"},
                                 {"content", QString("{\"ok\":true,\"result\":{\"content\":\"%1\"}}")
                                                 .arg(QString("x ").repeated(500))}});
            int c = 1;
            const RequestPlan p = planRequest(m, c, 8192, 1000, 0, true, true, f);
            if (!p.refused) continue;
            ++refusals;
            const int shown = int(std::ceil(f * (p.essentials + p.toolTokens)));
            const int leaves = 8192 - qMin(kMinReply, replyReserve(8192));
            if (shown <= leaves) {
                ++contradictions;
                if (contradictions == 1)
                    std::printf("  [info] system %d words: refusal says %d tokens, the window leaves %d\n",
                                sysWords, shown, leaves);
            }
        }
        check(QStringLiteral("refusal mid-turn: the number is never below the room it says is missing "
                             "(%1 refusals, %2 contradictory)").arg(refusals).arg(contradictions),
              refusals > 0 && contradictions == 0);
        check(QStringLiteral("factor rises mid-turn: others are still sent, trimmed or final (%1)")
                  .arg(sentRaised), sentRaised > 0);
    }

    // ── Final round: summary lines give way to the reply before results ──
    {
        std::printf("\n-- final round: summary lines give way to the reply --\n");
        QJsonArray m{msg("system", filler(3000)), msg("user", "GO")};
        for (int i = 1; i <= 20; ++i) {
            m.append(assistantCall("read_file", QJsonObject{{"path", QString("src/step%1.cpp").arg(i)}},
                                   QString("r%1").arg(i)));
            m.append(toolMsgContent("read_file", readFileResult(1, 6, 40)));
        }
        m.append(msg("system", "The tool budget for this turn is used up. Answer now from the tool results above."));
        int cur = 1;
        const int essentials = messageTokens(m.at(0).toObject()) + messageTokens(m.at(1).toObject())
                               + messageTokens(m.at(m.size() - 1).toObject());
        const int newestTokens = messageTokens(m.at(m.size() - 2).toObject());
        // Room for the essentials, the newest result and its call, and a few
        // summary lines, not all twenty; the hard limit has room for all.
        const int target = essentials + newestTokens + 160;
        const int hard = target + 4000;
        const FitReport r = fitMessages(m, cur, target, hard, true, target);
        int tools = 0;
        QString newestContent;
        for (const QJsonValue &v : m)
            if (v.toObject().value("role").toString() == "tool") {
                ++tools;
                newestContent = v.toObject().value("content").toString();
            }
        const QStringList lines = summaryLines(m.at(cur + 1).toObject().value("content").toString());
        check(QStringLiteral("the full reply reserve is left (%1 <= %2)").arg(r.after).arg(target),
              r.after <= target);
        check(QStringLiteral("the newest result is kept whole, before summary lines (%1 tool message, "
                             "%2 of %3 chars, %4 not shown)")
                  .arg(tools).arg(newestContent.size()).arg(readFileResult(1, 6, 40).size()).arg(r.notShown),
              tools == 1 && newestContent == readFileResult(1, 6, 40) && r.notShown == 0);
        check(QStringLiteral("summary lines gave way, oldest first, counted (\"%1\", %2 lines)")
                  .arg(lines.value(0)).arg(lines.size()),
              !lines.isEmpty() && lines.first().endsWith(" step(s) not shown") && lines.size() < 20
                  && lines.last().contains("src/step19.cpp"));
        check("pairs intact, no assistant pairs", pairsIntact(m) && noAssistantPairs(m));
        // A larger newest result and a hard limit with no room for it and
        // all the lines: the lines still go first, the result stays whole.
        QJsonArray m2{msg("system", filler(3000)), msg("user", "GO")};
        for (int i = 1; i <= 20; ++i) {
            m2.append(assistantCall("read_file", QJsonObject{{"path", QString("src/step%1.cpp").arg(i)}},
                                    QString("r%1").arg(i)));
            m2.append(toolMsgContent("read_file", readFileResult(1, i == 20 ? 30 : 6, 40)));
        }
        m2.append(msg("system", "The tool budget for this turn is used up. Answer now from the tool results above."));
        int cur2 = 1;
        const int newest2 = messageTokens(m2.at(m2.size() - 2).toObject());
        const int target2 = essentials + newest2 + 160;
        const FitReport r2 = fitMessages(m2, cur2, target2, target2 + 120, true, target2);
        QString newest2Content;
        for (const QJsonValue &v : m2)
            if (v.toObject().value("role").toString() == "tool") newest2Content = v.toObject().value("content").toString();
        check(QStringLiteral("hard limit tight too: the newest result is still whole (%1 of %2 chars, %3 <= %4)")
                  .arg(newest2Content.size()).arg(readFileResult(1, 30, 40).size()).arg(r2.after).arg(target2),
              newest2Content == readFileResult(1, 30, 40) && r2.after <= target2);
    }

    // ── Final round: when not even one result fits the room, one is kept
    //    at its floor, not grown to the hard limit ──
    {
        std::printf("\n-- final round: room too small for one result --\n");
        auto build = [&]() {
            QJsonArray m{msg("system", filler(1800)), msg("user", "READ")};
            QJsonArray calls;
            for (int i = 1; i <= 3; ++i)
                calls.append(QJsonObject{{"id", QString("c%1").arg(i)}, {"type", "function"},
                                         {"function", QJsonObject{{"name", "read_file"},
                                                                  {"arguments", QJsonObject{{"path", QString("src/g%1.cpp").arg(i)}}}}}});
            m.append(QJsonObject{{"role", "assistant"}, {"content", ""}, {"tool_calls", calls}});
            for (int i = 1; i <= 3; ++i)
                m.append(toolMsgContent("read_file", readFileResult(1, 60, 40)));
            m.append(msg("system", "The tool budget for this turn is used up. Answer now from the tool results above."));
            return m;
        };
        QJsonArray m = build();
        // The essentials with every result gone: the room sits just above
        // them, the hard limit leaves room for one whole result.
        QJsonArray bare = m;
        for (int i = 0; i < 3; ++i) bare.removeAt(3);
        const int essentials = estimateMessagesTokens(bare);
        const int one = messageTokens(m.at(3).toObject());
        const int room = essentials + 40, hard = essentials + one + 400;
        int cur = 1;
        const FitReport r = fitMessages(m, cur, room, hard, true, room);
        int tools = 0;
        int kept = 0;
        for (const QJsonValue &v : m)
            if (v.toObject().value("role").toString() == "tool") {
                ++tools;
                kept = messageTokens(v.toObject());
            }
        const int floorEach = kMinToolResultTokens / 2 + 24;
        check(QStringLiteral("one result kept, cut to its floor (%1 tokens <= %2; whole %3), %4 not shown")
                  .arg(kept).arg(floorEach).arg(one).arg(r.notShown),
              tools == 1 && kept <= floorEach && r.notShown == 2 && r.fitsHard);
        check(QStringLiteral("the reply keeps the room the result does not need (%1 <= %2)")
                  .arg(r.after).arg(essentials + floorEach + 200),
              r.after <= essentials + floorEach + 200);
        check("pairs intact, no assistant pairs", pairsIntact(m) && noAssistantPairs(m));
    }

    // ── fitMessages: an impossible budget never removes the essentials ──
    {
        QJsonArray m{msg("system", QString(9000, 's')), msg("user", QString(9000, 'q'))};
        int cur = 1;
        const FitReport r = fitMessages(m, cur, 100);
        check("fit: impossible budget reports not fitting", !r.fits && !r.fitsHard);
        check("fit: impossible budget keeps system + user", m.size() == 2 && cur == 1);
        check("essentials: counted", essentialTokens(m, 1) == estimateMessagesTokens(m));
    }

    // ── Ollama prompt truncation signal ──
    {
        check("prompt cut: count at num_ctx", promptLikelyTruncated(8192, 8192));
        check("prompt cut: count just under num_ctx", promptLikelyTruncated(8150, 8192));
        check("prompt cut: normal prompt", !promptLikelyTruncated(3000, 8192));
        check("prompt cut: unknown count", !promptLikelyTruncated(-1, 8192));
    }

    std::printf("\n=== Summary: %d passed, %d failed ===\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
