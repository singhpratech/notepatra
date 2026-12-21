// Test fixtures here are constructed at runtime by concatenating a vendor
// prefix with a synthetic body. The source file deliberately avoids contiguous
// strings that match any real-secret regex so static secret-scanners (GitHub,
// Gitleaks, etc.) don't flag this test as containing live credentials.
#include "src/credscrub.h"

#include <QElapsedTimer>
#include <QStringList>
#include <QString>
#include <QtGlobal>
#include <cstdio>
#include <cstdlib>

#define EXPECT(cond) \
    do { if (!(cond)) { \
        std::fprintf(stderr, "FAIL: %s line %d: %s\n", __FILE__, __LINE__, #cond); \
        std::exit(1); \
    } } while (0)

#define EXPECT_EQ(actual, expected) \
    do { auto _a = (actual); auto _e = (expected); \
        if (_a != _e) { \
            std::fprintf(stderr, "FAIL: %s line %d:\n  actual:   %s\n  expected: %s\n", \
                __FILE__, __LINE__, QString(_a).toUtf8().constData(), \
                QString(_e).toUtf8().constData()); \
            std::exit(1); \
        } } while (0)

#define CHECK_REDACTED(input, marker) \
    do { int n = 0; QString out = CredScrub::redact(QString(input), &n); \
        if (n == 0) { \
            std::fprintf(stderr, "FAIL: %s line %d: expected redaction in:\n  %s\n  got: %s\n", \
                __FILE__, __LINE__, QString(input).toUtf8().constData(), out.toUtf8().constData()); \
            std::exit(1); \
        } \
        if (!out.contains(marker)) { \
            std::fprintf(stderr, "FAIL: %s line %d: expected marker '%s' in:\n  %s\n", \
                __FILE__, __LINE__, QString(marker).toUtf8().constData(), out.toUtf8().constData()); \
            std::exit(1); \
        } \
        if (out.contains(input)) { \
            std::fprintf(stderr, "FAIL: %s line %d: original secret survived redaction:\n  %s\n", \
                __FILE__, __LINE__, out.toUtf8().constData()); \
            std::exit(1); \
        } \
    } while (0)

// Build prefix tokens at runtime so the file never has a contiguous secret-
// shaped literal. Each helper returns a complete vendor-shaped synthetic blob.
static QString joinKey(const char *prefix, const QString &body) {
    return QString::fromLatin1(prefix) + body;
}

int main() {
    // Synthetic bodies — generic alnum filler, never copy-pasted from a real key.
    const QString hex64 = QStringLiteral("0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef");
    const QString alnum48 = QStringLiteral("abcDEF0123456789-_abcDEF0123456789-_abcDEF0123xx");
    const QString alnum56 = QStringLiteral("0123456789abcdef0123456789abcdef0123456789abcdef0123ABCD");
    const QString alnum44 = QStringLiteral("0123456789abcdefABCDEF0123456789abcdefABCDEF");
    const QString gh36   = QStringLiteral("0123456789ABCDEFabcdef0123456789ABCD");
    const QString ghpat53 = QStringLiteral("0123456789ABCDEFabcdef0123456789ABCDEFabcdef0123456789");
    const QString aizaB = QStringLiteral("SyA0123456789abcdef0123456789ABCDEF");
    const QString slackB = QStringLiteral("1234567890-1234567890-abcDEF0123abcDEF0123");
    const QString stripeB = QStringLiteral("0123456789abcdefABCDEF01");
    const QString awsB    = QStringLiteral("IOSFODNN7EXAMPLE");

    // ── Empty / no-op ───────────────────────────────────────────────────
    {
        int n = -1;
        QString out = CredScrub::redact("", &n);
        EXPECT(out.isEmpty());
        EXPECT_EQ(n, 0);
    }
    {
        int n = -1;
        QString out = CredScrub::redact("a normal sentence with no secrets in it", &n);
        EXPECT_EQ(n, 0);
        EXPECT_EQ(out, QString("a normal sentence with no secrets in it"));
    }
    // Code that *looks* tokenish but isn't a credential — must not redact.
    {
        int n = -1;
        QString out = CredScrub::redact(
            "commit a1b2c3d4e5f6a1b2c3d4e5f6a1b2c3d4e5f6a1b2 for refactor\n"
            "uuid 550e8400-e29b-41d4-a716-446655440000\n"
            "color #abcdef and base64 'aGVsbG8gd29ybGQK'\n", &n);
        EXPECT_EQ(n, 0);
    }

    // ── OpenRouter ──────────────────────────────────────────────────────
    {
        QString line = "headers['Authorization'] = 'Bearer "
                       + joinKey("sk-" "or-v1-", hex64) + "'";
        CHECK_REDACTED(line, "[REDACTED-OPENROUTER-KEY]");
    }

    // ── Anthropic ───────────────────────────────────────────────────────
    {
        QString line = "ANTHROPIC_API_KEY=" + joinKey("sk-" "ant-api03-", alnum48);
        CHECK_REDACTED(line, "[REDACTED-ANTHROPIC-KEY]");
    }

    // ── OpenAI proj / legacy ────────────────────────────────────────────
    {
        QString line = "OPENAI=" + joinKey("sk-" "proj-", alnum56);
        CHECK_REDACTED(line, "[REDACTED-OPENAI-KEY]");
    }
    {
        QString line = "old-style: " + joinKey("sk-", alnum44);
        CHECK_REDACTED(line, "[REDACTED-OPENAI-KEY]");
    }

    // ── GitHub tokens ───────────────────────────────────────────────────
    {
        QString line = "GITHUB_TOKEN=" + joinKey("ghp_", gh36);
        CHECK_REDACTED(line, "[REDACTED-GITHUB-TOKEN]");
    }
    {
        QString line = "GITHUB_TOKEN=" + joinKey("github_" "pat_", ghpat53);
        CHECK_REDACTED(line, "[REDACTED-GITHUB-TOKEN]");
    }

    // ── AWS ─────────────────────────────────────────────────────────────
    {
        QString line = "aws_access_key_id = " + joinKey("AKIA", awsB);
        CHECK_REDACTED(line, "[REDACTED-AWS-ACCESS-KEY-ID]");
    }

    // ── Google API key ──────────────────────────────────────────────────
    {
        QString line = "GOOGLE_API_KEY=" + joinKey("AIza", aizaB);
        CHECK_REDACTED(line, "[REDACTED-GOOGLE-API-KEY]");
    }

    // ── Slack ───────────────────────────────────────────────────────────
    {
        QString line = "SLACK_BOT=" + joinKey("xoxb-", slackB);
        CHECK_REDACTED(line, "[REDACTED-SLACK-TOKEN]");
    }

    // ── Stripe ──────────────────────────────────────────────────────────
    {
        QString line = "STRIPE=" + joinKey("sk_" "live_", stripeB);
        CHECK_REDACTED(line, "[REDACTED-STRIPE-KEY]");
    }

    // ── JWT ─────────────────────────────────────────────────────────────
    {
        // Three-part base64url joined with '.' — built up at runtime so the
        // source has no contiguous JWT-shaped literal.
        QString header  = QStringLiteral("eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9");
        QString payload = QStringLiteral("eyJzdWIiOiIxMjM0NTY3ODkwIiwibmFtZSI6IkpvaG4gRG9lIiwiaWF0IjoxNTE2MjM5MDIyfQ");
        QString sig     = QStringLiteral("SflKxwRJSMeKKF2QT4fwpMeJf36POk6yJV_adQssw5c");
        QString line = "JWT=" + header + "." + payload + "." + sig;
        CHECK_REDACTED(line, "[REDACTED-JWT]");
    }

    // ── PEM private key block ───────────────────────────────────────────
    {
        QString begin = "-----BEGIN " + QString("RSA ") + "PRIVATE KEY-----";
        QString end   = "-----END "   + QString("RSA ") + "PRIVATE KEY-----";
        QString line = begin + "\n"
            "MIIEowIBAAKCAQEAtESTKEYDATAaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa\n"
            "test-key-data-only-for-unit-tests\n"
            + end;
        CHECK_REDACTED(line, "[REDACTED-PRIVATE-KEY-BLOCK]");
    }

    // ── Generic key=value ───────────────────────────────────────────────
    {
        QString line = "password = \"hunter2hunter2hunter2\"";
        int n = 0;
        QString out = CredScrub::redact(line, &n);
        EXPECT(n >= 1);
        EXPECT(out.contains("[REDACTED-SECRET]"));
        EXPECT(!out.contains("hunter2hunter2hunter2"));
        // Must preserve the "password = " prefix so the model still sees the
        // shape of the assignment, just not the value.
        EXPECT(out.contains("password"));
    }

    // ── Mixed: multi-line scrubbing with leading non-secret content ─────
    {
        QString combined =
            "hi\n"
            "\n"
            + joinKey("sk-" "or-v1-", hex64);
        int n = 0;
        QString out = CredScrub::redact(combined, &n);
        EXPECT_EQ(n, 1);
        EXPECT(out.contains("[REDACTED-OPENROUTER-KEY]"));
        EXPECT(!out.contains(hex64));
        EXPECT(out.startsWith("hi\n"));
    }

    // ── Multiple secrets in one document ────────────────────────────────
    {
        QString doc =
            QString("config = {\n"
                    "  openai: '") + joinKey("sk-", alnum44) + "',\n"
            "  github: '" + joinKey("ghp_", gh36) + "',\n"
            "  aws_id: '" + joinKey("AKIA", awsB) + "',\n"
            "}\n";
        int n = 0;
        QString out = CredScrub::redact(doc, &n);
        EXPECT(n >= 3);
        EXPECT(!out.contains(alnum44));
        EXPECT(!out.contains(gh36));
        EXPECT(!out.contains(awsB));
        EXPECT(out.contains("[REDACTED-OPENAI-KEY]"));
        EXPECT(out.contains("[REDACTED-GITHUB-TOKEN]"));
        EXPECT(out.contains("[REDACTED-AWS-ACCESS-KEY-ID]"));
    }

    // ── HTTP auth headers: the VALUE goes, the header name stays ───────
    // The rule captured the header name as group 1, and redact() replaces
    // group 1, so "Authorization: Bearer <token>" became
    // "[REDACTED-AUTH-HEADER]: Bearer <token>" with the token intact.
    {
        const QString tok = joinKey("opaque", "Tok3nValue0123456789abcdef");
        for (const QString &line : {QString("Authorization: Bearer ") + tok,
                                    QString("authorization: token ") + tok,
                                    QString("X-API-Key: ") + tok,
                                    QString("X-Auth-Token: '") + tok + "'",
                                    QString("Authorization: Basic ") + tok}) {
            int n = -1;
            const QString out = CredScrub::redact(line, &n);
            if (out.contains(tok) || n != 1 || !out.contains("[REDACTED-AUTH-HEADER]")) {
                std::fprintf(stderr, "FAIL: %s line %d: header token survived or count %d:\n  %s\n",
                             __FILE__, __LINE__, n, out.toUtf8().constData());
                std::exit(1);
            }
            EXPECT(out.startsWith(line.left(line.indexOf(':'))));  // header name kept
        }
    }

    // ── Hindi key words: पासवर्ड (password), टोकन (token) ──────────────
    {
        const QString secret = joinKey("hunter2", "hunter2hunter2xyz");
        CHECK_REDACTED(QString::fromUtf8("पासवर्ड: ") + secret, "[REDACTED-SECRET]");
        CHECK_REDACTED(QString::fromUtf8("मेरा पासवर्ड=") + secret + QString::fromUtf8(" है"),
                       "[REDACTED-SECRET]");
        CHECK_REDACTED(QString::fromUtf8("टोकन: \"") + secret + "\"", "[REDACTED-SECRET]");
        CHECK_REDACTED(QString::fromUtf8("(टोकन = '") + secret + "')", "[REDACTED-SECRET]");
        int n = -1;
        const QString out = CredScrub::redact(QString::fromUtf8("पासवर्ड: ") + secret, &n);
        EXPECT_EQ(n, 1);  // the count matches what was replaced
        EXPECT(out.startsWith(QString::fromUtf8("पासवर्ड: ")));  // key word kept
        // No new false positives: short values, prose, longer words.
        for (const char *clean : {"पासवर्ड: hunter2",
                                  "पासवर्ड बदलें और टोकन फिर से बनाएँ",
                                  "टोकनाइज़र: abcdefghijklmnopqrstuvwxyz",
                                  "पासवर्डों=abcdefghijklmnopqrstuvwxyz",
                                  "नयापासवर्ड: abcdefghijklmnopqrstuvwxyz"}) {
            int m = -1;
            const QString o = CredScrub::redact(QString::fromUtf8(clean), &m);
            EXPECT_EQ(m, 0);
            EXPECT_EQ(o, QString::fromUtf8(clean));
        }
    }

    // ── Dict/JSON headers, Digest, AWS SigV4 ───────────────────────────
    {
        const QString tok = joinKey("tok", "0123456789abcdefXYZ.ab_cd-ef");
        auto gone = [&](const QString &in, const QString &secret, const char *marker) {
            int n = -1;
            const QString out = CredScrub::redact(in, &n);
            if (out.contains(secret) || n < 1 || !out.contains(QString::fromLatin1(marker))) {
                std::fprintf(stderr, "FAIL: %s line %d: secret survived (count %d):\n  in:  %s\n  out: %s\n",
                             __FILE__, __LINE__, n, in.toUtf8().constData(), out.toUtf8().constData());
                std::exit(1);
            }
        };
        gone(QString("headers = {\"Authorization\": \"Bearer ") + tok + "\"}", tok, "[REDACTED-AUTH-HEADER]");
        gone(QString("{'X-API-Key': '") + tok + "'}", tok, "[REDACTED-AUTH-HEADER]");
        gone(QString("{\"x-auth-token\":\"") + tok + "\"}", tok, "[REDACTED-AUTH-HEADER]");
        gone(QString("{\"api_key\": \"") + tok + "\"}", tok, "[REDACTED-SECRET]");
        gone(QString("cfg = {'password': '") + tok + "'}", tok, "[REDACTED-SECRET]");
        const QString md5 = QStringLiteral("6629fae49393a05397450978507c4ef1");
        gone(QString("Authorization: Digest username=\"Mufasa\", realm=\"testrealm@host.com\", "
                     "nonce=\"dcd98b7102dd2f0e8b11d0f600bfb0c093\", uri=\"/dir/index.html\", qop=auth, "
                     "nc=00000001, cnonce=\"0a4f113b\", response=\"") + md5 + "\", opaque=\"5ccc069c\"",
             md5, "[REDACTED-DIGEST-RESPONSE]");
        const QString sig = hex64;
        const QString keyId = joinKey("EXAMPLE", "KEYID0123456789");  // not an AKIA shape
        gone(QString("Authorization: AWS4-HMAC-SHA256 Credential=") + keyId +
                 "/20130524/us-east-1/s3/aws4_request, SignedHeaders=host;range;x-amz-date, Signature=" + sig,
             sig, "[REDACTED-AWS-SIGNATURE]");
        gone(QString("Authorization: AWS4-HMAC-SHA256 Credential=") + keyId + "/20130524/us-east-1/s3/aws4_request",
             keyId, "[REDACTED-AWS-ACCESS-KEY-ID]");
        gone(QString("https://b.s3.amazonaws.com/k?X-Amz-Algorithm=AWS4-HMAC-SHA256&X-Amz-Credential=") + keyId +
                 "%2F20130524%2Fus-east-1%2Fs3%2Faws4_request&X-Amz-Signature=" + sig,
             sig, "[REDACTED-AWS-SIGNATURE]");
        gone(QString("https://b.s3.amazonaws.com/k?X-Amz-Credential=") + keyId + "%2F20130524",
             keyId, "[REDACTED-AWS-ACCESS-KEY-ID]");
        gone(QString("x-amz-security-token: ") + tok + "/+abc=", tok, "[REDACTED-AWS-SESSION-TOKEN]");
        // No false positives on ordinary prose.
        for (const char *clean :
             {"The Authorization header carries a token; see the docs for details.",
              "Use Digest authentication: the server sends a nonce and the client a response.",
              "Our weekly digest response rate was 12 percent.",
              "The signature of a function lists its parameters.",
              "Signature = name plus parameter types",
              "Credential = something you know, have, or are",
              "{\"Authorization\": \"required\"}",
              "{\"password\": \"correct horse battery staple\"}",
              "The response=ok field means success.",
              "A git commit hash like 0123456789abcdef0123456789abcdef01234567 is not a secret."}) {
            int m = -1;
            const QString o = CredScrub::redact(QString::fromLatin1(clean), &m);
            if (m != 0 || o != QString::fromLatin1(clean)) {
                std::fprintf(stderr, "FAIL: %s line %d: false positive (count %d):\n  %s\n  -> %s\n",
                             __FILE__, __LINE__, m, clean, o.toUtf8().constData());
                std::exit(1);
            }
        }
        // Digest and SigV4 only in their header / query context.
        const QString hex32 = QString(32, 'f');
        gone(QString("Proxy-Authorization: Digest username=\"u\", response=\"") + hex32 + "\"", hex32,
             "[REDACTED-DIGEST-RESPONSE]");
        gone(QString("{\"Authorization\": \"Digest username=\\\"u\\\", response=\\\"") + hex32 + "\\\"\"}", hex32,
             "[REDACTED-DIGEST-RESPONSE]");
        gone(QString("X-Amz-Signature=") + sig, sig, "[REDACTED-AWS-SIGNATURE]");
        gone(QString("?X-Amz-Algorithm=AWS4-HMAC-SHA256&X-Amz-Date=20250101T000000Z&Signature=") + sig, sig,
             "[REDACTED-AWS-SIGNATURE]");
        gone(QString("https://b.s3.amazonaws.com/k?X-Amz-Credential=") + keyId +
                 "%2F20250101&X-Amz-Signature=" + sig + "&X-Amz-Security-Token=" + tok,
             tok, "[REDACTED-AWS-SESSION-TOKEN]");
        for (const QString &clean :
             {QString("sha256 signature=") + sig + " for release.tar.gz",
              QString("signature=") + sig,
              QString("Signature: ") + sig,
              QString("digest = md5(body); response = \"") + hex32 + "\"",
              QString("Read the Digest; the response = ") + hex32,
              QString("Authorization: Digest is described in RFC 7616\nresponse = \"") + hex32 + "\"",
              QString("AWS4-HMAC-SHA256 is the algorithm.\nsignature=") + sig}) {
            int m = -1;
            const QString o = CredScrub::redact(clean, &m);
            if (m != 0 || o != clean) {
                std::fprintf(stderr, "FAIL: %s line %d: false positive (count %d):\n  %s\n  -> %s\n",
                             __FILE__, __LINE__, m, clean.toUtf8().constData(), o.toUtf8().constData());
                std::exit(1);
            }
        }
        // 2 MB worst cases: many candidates on one huge line stay linear.
        {
            const QStringList big = {
                (QString("response=") + hex32 + " ").repeated(48000),
                (QString("Authorization: Digest ") + QString(30, 'x') + " response=" + hex32 + " ").repeated(22000),
                (QString("signature=") + sig + " ").repeated(27000),
                (QString("AWS4-HMAC-SHA256 Signature=") + sig + " ").repeated(22000),
                QString("Digest ").repeated(300000), QString("Authorization: Digest ").repeated(95000),
                QString("AWS4-HMAC-SHA256 ").repeated(120000)};
            for (const QString &b : big) {
                QElapsedTimer t;
                t.start();
                CredScrub::redact(b);
                const qint64 ms = t.elapsed();
                if (ms > 3000) {
                    std::fprintf(stderr, "FAIL: %s line %d: %lld ms on a %d-char input starting '%s'\n",
                                 __FILE__, __LINE__, static_cast<long long>(ms), int(b.size()),
                                 b.left(24).toUtf8().constData());
                    std::exit(1);
                }
            }
        }
        // ReDoS: 300k-character adversarial inputs finish quickly.
        const QStringList bombs = {
            QString("Digest ").repeated(43000), QString("Digest a").repeated(37500) + "response=",
            QString("Digest ") + QString("a").repeated(300000),
            QString("Authorization\":").repeated(20000), QString("Authorization: ").repeated(20000),
            QString("Signature=").repeated(30000), QString("Signature=") + QString("a").repeated(300000),
            QString("X-Amz-Credential=") + QString("A").repeated(300000),
            QString("Credential=").repeated(27000), QString("\"password\"").repeated(30000),
            QString("x-amz-security-token:").repeated(14000), QString("a").repeated(300000)};
        for (const QString &b : bombs) {
            QElapsedTimer t;
            t.start();
            CredScrub::redact(b);
            const qint64 ms = t.elapsed();
            if (ms > 2000) {
                std::fprintf(stderr, "FAIL: %s line %d: %lld ms on a %d-char input starting '%s'\n",
                             __FILE__, __LINE__, static_cast<long long>(ms), int(b.size()),
                             b.left(20).toUtf8().constData());
                std::exit(1);
            }
        }
    }

    std::printf("test_credscrub: all assertions passed\n");
    return 0;
}
