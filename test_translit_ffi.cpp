/**
 * Phonetic typing through the C++ bridge (Rust: rust-core/src/translit/,
 * called via RustCore::translitSchemes / RustCore::translitConvert). The
 * per-scheme corpora, NFC/no-panic fuzzing and timing live in the Rust
 * tests; this pins the wrapper contract the composer relies on.
 */

#include "src/rustbridge.h"
#include "src/typing_schemes.h"

#include <QCoreApplication>
#include <QString>
#include <QStringList>

#include <cstdio>

static int g_pass = 0, g_fail = 0;

static void check(const char *what, bool ok, const QString &detail = {}) {
    if (ok) {
        std::printf("  [PASS] %s\n", what);
        ++g_pass;
    } else {
        std::printf("  [FAIL] %s%s%s\n", what, detail.isEmpty() ? "" : " — ",
                    detail.toUtf8().constData());
        ++g_fail;
    }
}

static QString show(const QStringList &l) { return l.join(QStringLiteral(" | ")); }

int main(int argc, char **argv) {
    QCoreApplication app(argc, argv);

    // Scheme list: Hindi first, with its fields.
    const QVector<RustCore::TranslitScheme> schemes = RustCore::translitSchemes();
    check("schemes list is not empty", !schemes.isEmpty());
    if (!schemes.isEmpty()) {
        const RustCore::TranslitScheme &hi = schemes.first();
        check("Hindi is first", hi.id == QStringLiteral("hi"), hi.id);
        check("Hindi name / native / script / kind",
              hi.name == QStringLiteral("Hindi") && hi.native == QStringLiteral("हिन्दी") &&
                  hi.script == QStringLiteral("Deva") && hi.kind == QStringLiteral("phonetic"),
              hi.name + QLatin1Char(' ') + hi.native + QLatin1Char(' ') + hi.script);
        check("Hindi has native digits", hi.nativeDigits);
        check("Hindi word chars include | and _",
              hi.wordChars.contains(QLatin1Char('|')) && hi.wordChars.contains(QLatin1Char('_')),
              hi.wordChars);
    }
    for (const char *id : {"hi", "mr", "bn", "gu", "pa", "ta", "te", "kn", "ml", "fr", "es", "de",
                           "pt", "ko-2set", "ko-rr", "ja-kana", "zh-pinyin", "ru"}) {
        bool found = false;
        for (const auto &s : schemes) found |= s.id == QLatin1String(id);
        check(id, found);
    }

    // The typing language a user who never picked one gets: the interface language's own.
    {
        QVector<TypingScheme> list;
        for (const auto &e : schemes)
            list.push_back({e.id, e.name, e.native, e.script, e.kind, e.nativeDigits, e.wordChars});
        npSetTypingSchemes(list);
        const char *const want[][2] = {{"en", "hi"},    {"ru", "ru"},    {"", "hi"},
                                       {"hi", "hi"},    {"fr", "fr"},    {"es", "es"},
                                       {"de", "de"},    {"pt_BR", "pt"}, {"ja", "ja-kana"},
                                       {"ko", "ko-rr"}, {"zh_CN", "zh-pinyin"}};
        for (const auto &w : want) {
            const QString got = npTypingSchemeFor(QString(), QLatin1String(w[0])).id;
            check((QByteArray("default typing language for UI '") + w[0] + "' is " + w[1]).constData(),
                  got == QLatin1String(w[1]), got);
        }
        check("a stored choice wins over the UI language",
              npTypingSchemeFor(QStringLiteral("de"), QStringLiteral("ja")).id == QLatin1String("de"));
        npSetTypingSchemes({list.first()});
        check("a UI language whose scheme is missing falls back to Hindi",
              npTypingSchemeFor(QString(), QStringLiteral("ja")).id == QLatin1String("hi"));
    }

    // Hindi round trip.
    QString exact;
    QStringList c = RustCore::translitConvert(QStringLiteral("hi"), QStringLiteral("kaam"), false,
                                              &exact);
    check("hi kaam -> काम first", !c.isEmpty() && c.first() == QStringLiteral("काम"), show(c));
    check("hi kaam exact", exact == QStringLiteral("काम"), exact);
    check("at most 8 candidates", c.size() <= 8);
    c = RustCore::translitConvert(QStringLiteral("hi"), QStringLiteral("kya"), false, &exact);
    check("hi kya -> क्या", !c.isEmpty() && c.first() == QStringLiteral("क्या"), show(c));
    check("exact is a candidate", c.contains(exact), exact);
    c = RustCore::translitConvert(QStringLiteral("hi"), QStringLiteral("hindi"), false);
    check("hi hindi offers हिंदी and हिन्दी",
          c.contains(QStringLiteral("हिंदी")) && c.contains(QStringLiteral("हिन्दी")), show(c));
    c = RustCore::translitConvert(QStringLiteral("hi"), QStringLiteral("hain"), false);
    check("hi hain -> हैं", !c.isEmpty() && c.first() == QStringLiteral("हैं"), show(c));

    // Korean: 2-set key positions and romanization.
    c = RustCore::translitConvert(QStringLiteral("ko-2set"), QStringLiteral("dkssudgktpdy"), false,
                                  &exact);
    check("ko-2set dkssudgktpdy -> 안녕하세요",
          !c.isEmpty() && c.first() == QStringLiteral("안녕하세요"), show(c));
    c = RustCore::translitConvert(QStringLiteral("ko-2set"), QStringLiteral("rkqtl"), false);
    check("ko-2set moves the final consonant: rkqtl -> 갑시",
          !c.isEmpty() && c.first() == QStringLiteral("갑시"), show(c));
    c = RustCore::translitConvert(QStringLiteral("ko-rr"), QStringLiteral("hangugeo"), false);
    check("ko-rr hangugeo -> 한국어 first, 한구거 offered",
          !c.isEmpty() && c.first() == QStringLiteral("한국어") &&
              c.contains(QStringLiteral("한구거")),
          show(c));

    // Japanese kana: hiragana first, katakana second.
    c = RustCore::translitConvert(QStringLiteral("ja-kana"), QStringLiteral("konnichiha"), false,
                                  &exact);
    check("ja-kana konnichiha -> こんにちは",
          !c.isEmpty() && c.first() == QStringLiteral("こんにちは"), show(c));
    c = RustCore::translitConvert(QStringLiteral("ja-kana"), QStringLiteral("ko-hi-"), false);
    check("ja-kana ko-hi- -> こーひー then コーヒー",
          c.size() >= 2 && c.at(0) == QStringLiteral("こーひー") &&
              c.at(1) == QStringLiteral("コーヒー"),
          show(c));

    // Accents and pinyin tones.
    c = RustCore::translitConvert(QStringLiteral("fr"), QStringLiteral("e'te'"), false);
    check("fr e'te' -> été", !c.isEmpty() && c.first() == QStringLiteral("été"), show(c));
    c = RustCore::translitConvert(QStringLiteral("fr"), QStringLiteral("qu'il"), false);
    check("fr qu'il stays", !c.isEmpty() && c.first() == QStringLiteral("qu'il"), show(c));
    c = RustCore::translitConvert(QStringLiteral("zh-pinyin"), QStringLiteral("lv4"), false);
    check("zh-pinyin lv4 -> lǜ", !c.isEmpty() && c.first() == QStringLiteral("lǜ"), show(c));

    // Russian translit: the rule reading first, the other spellings after it.
    c = RustCore::translitConvert(QStringLiteral("ru"), QStringLiteral("Privet"), false, &exact);
    check("ru Privet -> Привет", !c.isEmpty() && c.first() == QStringLiteral("Привет") &&
                                     exact == QStringLiteral("Привет"), show(c));
    c = RustCore::translitConvert(QStringLiteral("ru"), QStringLiteral("obyasnenie"), false);
    check("ru obyasnenie -> обяснение first, объяснение offered",
          !c.isEmpty() && c.first() == QStringLiteral("обяснение") &&
              c.contains(QStringLiteral("объяснение")),
          show(c));

    // Digits flag.
    c = RustCore::translitConvert(QStringLiteral("hi"), QStringLiteral("2024"), true);
    check("hi digits on -> २०२४", !c.isEmpty() && c.first() == QStringLiteral("२०२४"), show(c));
    c = RustCore::translitConvert(QStringLiteral("hi"), QStringLiteral("2024"), false);
    check("hi digits off -> 2024", !c.isEmpty() && c.first() == QStringLiteral("2024"), show(c));
    c = RustCore::translitConvert(QStringLiteral("mr"), QStringLiteral("2024"), true);
    check("digits flag ignored outside Hindi",
          !c.isEmpty() && c.first() == QStringLiteral("2024"), show(c));

    // Empty / unknown / non-Latin.
    exact = QStringLiteral("stale");
    c = RustCore::translitConvert(QStringLiteral("hi"), QString(), false, &exact);
    check("empty input -> no candidates, empty exact", c.isEmpty() && exact.isEmpty(), show(c));
    c = RustCore::translitConvert(QStringLiteral("xx"), QStringLiteral("kaam"), false, &exact);
    check("unknown scheme -> no candidates", c.isEmpty() && exact.isEmpty(), show(c));
    c = RustCore::translitConvert(QStringLiteral("hi"), QStringLiteral("काम"), false);
    check("non-Latin input -> no candidates", c.isEmpty(), show(c));
    c = RustCore::translitConvert(QStringLiteral("hi"), QStringLiteral("a\"b\\c"), false);
    check("quotes and backslashes survive the JSON",
          !c.isEmpty() && c.first().contains(QLatin1Char('"')) && c.first().contains(QLatin1Char('\\')),
          show(c));

    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
