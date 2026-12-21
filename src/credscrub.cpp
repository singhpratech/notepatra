// SPDX-License-Identifier: GPL-3.0-or-later

#include "credscrub.h"

#include <QRegularExpression>
#include <QVector>

#include <functional>

namespace CredScrub {

namespace {

struct Rule {
    QRegularExpression re;
    QString marker;
    // Optional: a match is redacted only if this accepts (text, match start).
    std::function<bool(const QString &, int)> accept;
};

// The part of `text`'s line around `pos`, at most `reach` characters each
// way (bounded, so a huge one-line input stays linear per match).
int boundedLineStart(const QString &text, int pos, int reach) {
    const int stop = qMax(0, pos - reach);
    for (int i = pos - 1; i >= stop; --i)
        if (text.at(i) == QLatin1Char('\n')) return i + 1;
    return stop;
}

QStringRef lineAround(const QString &text, int pos, int reach) {
    const int from = boundedLineStart(text, pos, reach);
    const int stop = qMin(text.size(), pos + reach);
    int to = pos;
    while (to < stop && text.at(to) != QLatin1Char('\n')) ++to;
    return text.midRef(from, to - from);
}

// SigV4 context on the same line: the algorithm name or another X-Amz-
// query parameter. A bare "signature=<64 hex>" (a release checksum) is not
// an AWS signature.
bool hasAwsContext(const QString &text, int pos) {
    const QStringRef around = lineAround(text, pos, 2048);
    for (const char *c : {"AWS4-HMAC-SHA256", "X-Amz-Credential", "X-Amz-Algorithm"})
        if (around.contains(QLatin1String(c), Qt::CaseInsensitive)) return true;
    return false;
}

// A Digest response= only counts inside an Authorization / Proxy-
// Authorization header's Digest parameter list, earlier on the same line.
bool inDigestAuthHeader(const QString &text, int pos) {
    static const QRegularExpression head(
        QStringLiteral("(?i)Authorization[\"']?\\s*:\\s*[\"']?Digest\\s"));
    const int from = boundedLineStart(text, pos, 1024);
    return head.match(text.mid(from, pos - from)).hasMatch();
}

// One-time-built table of vendor-specific credential patterns. Entries are
// ordered "most specific first" — Anthropic's `sk-ant-` prefix matches before
// the generic `sk-` rule, so the redaction marker is informative
// ("[REDACTED-ANTHROPIC-KEY]") instead of the catch-all.
//
// Each pattern is anchored on a recognizable prefix and a length floor that
// matches the issuer's real key shape, to keep false positives low.
static const QVector<Rule> &rules() {
    static const QVector<Rule> kRules = []{
        QVector<Rule> r;
        auto add = [&](const QString &pat, const QString &marker,
                       std::function<bool(const QString &, int)> accept = nullptr) {
            QRegularExpression re(pat);
            re.optimize();
            r.push_back({re, marker, accept});
        };
        // OpenRouter — sk-or-v1-<64+ hex/alnum>
        add(QStringLiteral("sk-or-v\\d+-[A-Za-z0-9]{40,}"),
            QStringLiteral("[REDACTED-OPENROUTER-KEY]"));
        // Anthropic — sk-ant-api03-<>
        add(QStringLiteral("sk-ant-(?:api\\d{2}-)?[A-Za-z0-9_-]{40,}"),
            QStringLiteral("[REDACTED-ANTHROPIC-KEY]"));
        // OpenAI project keys — sk-proj-<long>
        add(QStringLiteral("sk-proj-[A-Za-z0-9_-]{40,}"),
            QStringLiteral("[REDACTED-OPENAI-KEY]"));
        // OpenAI legacy — sk-<long alnum>
        add(QStringLiteral("sk-[A-Za-z0-9]{40,}"),
            QStringLiteral("[REDACTED-OPENAI-KEY]"));
        // GitHub fine-grained PAT
        add(QStringLiteral("github_pat_[A-Za-z0-9_]{40,}"),
            QStringLiteral("[REDACTED-GITHUB-TOKEN]"));
        // GitHub classic PAT / OAuth / server / user tokens
        add(QStringLiteral("gh[posu]_[A-Za-z0-9]{36}"),
            QStringLiteral("[REDACTED-GITHUB-TOKEN]"));
        // GitLab PAT
        add(QStringLiteral("glpat-[A-Za-z0-9_-]{20,}"),
            QStringLiteral("[REDACTED-GITLAB-TOKEN]"));
        // AWS access key id (literal AKIA + 16 upper alnum)
        add(QStringLiteral("\\bAKIA[A-Z0-9]{16}\\b"),
            QStringLiteral("[REDACTED-AWS-ACCESS-KEY-ID]"));
        // AWS temporary keys (ASIA…)
        add(QStringLiteral("\\bASIA[A-Z0-9]{16}\\b"),
            QStringLiteral("[REDACTED-AWS-ACCESS-KEY-ID]"));
        // Slack tokens
        add(QStringLiteral("xox[baprs]-[A-Za-z0-9-]{10,}"),
            QStringLiteral("[REDACTED-SLACK-TOKEN]"));
        // Stripe live/test keys
        add(QStringLiteral("(?:sk|pk|rk)_(?:live|test)_[A-Za-z0-9]{20,}"),
            QStringLiteral("[REDACTED-STRIPE-KEY]"));
        // SendGrid API key
        add(QStringLiteral("SG\\.[A-Za-z0-9_-]{20,}\\.[A-Za-z0-9_-]{30,}"),
            QStringLiteral("[REDACTED-SENDGRID-KEY]"));
        // Google API key — AIza + 35 alnum-ish
        add(QStringLiteral("\\bAIza[A-Za-z0-9_-]{35}\\b"),
            QStringLiteral("[REDACTED-GOOGLE-API-KEY]"));
        // GCP service-account JSON (catches the `"type":"service_account"` head
        // — the body redaction is handled by the generic key=value pass below
        // for `private_key`, but flagging the JSON tag at least signals presence)
        add(QStringLiteral("\"type\"\\s*:\\s*\"service_account\""),
            QStringLiteral("[REDACTED-GCP-SERVICE-ACCOUNT]"));
        // Cloudflare API tokens
        add(QStringLiteral("\\bCFPAT-[A-Za-z0-9_-]{20,}\\b"),
            QStringLiteral("[REDACTED-CLOUDFLARE-TOKEN]"));
        // DigitalOcean personal access tokens
        add(QStringLiteral("\\bdop_v1_[a-f0-9]{60,}\\b"),
            QStringLiteral("[REDACTED-DIGITALOCEAN-TOKEN]"));
        // npm authentication tokens
        add(QStringLiteral("\\bnpm_[A-Za-z0-9]{36}\\b"),
            QStringLiteral("[REDACTED-NPM-TOKEN]"));
        // Twilio account/secret SIDs — SK<32 hex>, AC<32 hex>
        add(QStringLiteral("\\b(?:SK|AC)[a-f0-9]{32}\\b"),
            QStringLiteral("[REDACTED-TWILIO-SID]"));
        // Azure Storage connection string AccountKey= component
        add(QStringLiteral("AccountKey=[A-Za-z0-9+/]{40,}={0,2}"),
            QStringLiteral("AccountKey=[REDACTED-AZURE-KEY]"));
        // AWS Signature V4, header and presigned-URL forms:
        //   Credential=<key id>/20250101/..., Signature=<64 hex>,
        //   X-Amz-Credential=<key id>%2F..., X-Amz-Signature=<64 hex>,
        //   X-Amz-Security-Token=<session token>.
        // An AKIA/ASIA key id is already gone by now (rule above). These run
        // before the Authorization-header rule, which would otherwise take
        // "AWS4-HMAC-SHA256" for the token and remove the context they need.
        add(QStringLiteral("(?i)\\bX-Amz-Signature\\s*=\\s*([0-9a-f]{64})\\b"),
            QStringLiteral("[REDACTED-AWS-SIGNATURE]"));
        add(QStringLiteral("(?i)\\bSignature\\s*=\\s*([0-9a-f]{64})\\b"),
            QStringLiteral("[REDACTED-AWS-SIGNATURE]"), hasAwsContext);
        add(QStringLiteral("(?i)\\b(?:X-Amz-)?Credential\\s*=\\s*([A-Za-z0-9]{16,128})(?=/|%2F)"),
            QStringLiteral("[REDACTED-AWS-ACCESS-KEY-ID]"));
        add(QStringLiteral("(?i)\\bX-Amz-Security-Token[\"']?\\s*[:=]\\s*[\"']?([A-Za-z0-9+/%=_-]{16,})"),
            QStringLiteral("[REDACTED-AWS-SESSION-TOKEN]"));
        // HTTP header form — X-API-Key: <value>, Authorization: Bearer <value>
        // (the colon form isn't caught by the key=value rule below)
        // The header name is a non-capturing group: redact() replaces only
        // capture group 1 when there is one, and with the name captured that
        // was the name, so the token itself went out next to the marker.
        // The name may be quoted, as a JSON or Python dict key
        // ({"Authorization": "Bearer ..."}, 'X-API-Key': '...').
        add(QStringLiteral("(?i)(?:X-(?:API-?Key|Auth(?:-?Token)?)|Authorization)[\"']?\\s*:\\s*[\"']?(?:(?:Bearer|Basic|Token)\\s+)?[\"']?([A-Za-z0-9+/_=.\\-]{16,})[\"']?"),
            QStringLiteral("[REDACTED-AUTH-HEADER]"));
        // HTTP Digest: response="<hash>" is a password equivalent. Only in an
        // "Authorization: Digest ..." header on the same line, so code such
        // as `response = "<md5>"` is left alone.
        add(QStringLiteral("(?i)\\bresponse\\s*=\\s*(?:\\\\?\")?([0-9a-f]{32,128})(?:\\\\?\")?"),
            QStringLiteral("[REDACTED-DIGEST-RESPONSE]"), inDigestAuthHeader);
        // JWT — three base64url segments separated by dots
        add(QStringLiteral("\\beyJ[A-Za-z0-9_-]{8,}\\.eyJ[A-Za-z0-9_-]{8,}\\.[A-Za-z0-9_-]{8,}\\b"),
            QStringLiteral("[REDACTED-JWT]"));
        // PEM private key blocks — block out the entire base64 body so the
        // marker doesn't leak the algorithm header
        add(QStringLiteral("-----BEGIN (?:RSA |OPENSSH |EC |DSA |PGP |ENCRYPTED |)PRIVATE KEY-----[\\s\\S]*?-----END (?:RSA |OPENSSH |EC |DSA |PGP |ENCRYPTED |)PRIVATE KEY-----"),
            QStringLiteral("[REDACTED-PRIVATE-KEY-BLOCK]"));
        // Generic key=value at the end (use last so it doesn't preempt the
        // vendor-specific rules above). Matches assignments like
        // password = "hunter2", api_key: "abc...", token=xxxxxx where the
        // value has at least 12 high-entropy-ish chars.
        add(QStringLiteral("(?i)\\b(?:password|passwd|pwd|secret|api[_-]?key|apikey|access[_-]?token|auth[_-]?token|bearer)[\"']?\\s*[:=]\\s*[\"']?([A-Za-z0-9+/_=-]{16,})[\"']?"),
            QStringLiteral("[REDACTED-SECRET]"));
        // The same key=value shape with Hindi key words: पासवर्ड (password),
        // टोकन (token). PCRE's \b does not see Devanagari as a word, so the
        // start is "not right after a letter, mark or digit" instead. A
        // longer word that merely starts with one of these (टोकनाइज़र) is not
        // followed by ':' / '=' and does not match.
        add(QStringLiteral("(?<![\\p{L}\\p{M}\\p{N}_])(?:\u092A\u093E\u0938\u0935\u0930\u094D\u0921|"
                           "\u091F\u094B\u0915\u0928)\\s*[:=]\\s*[\"']?([A-Za-z0-9+/_=-]{16,})[\"']?"),
            QStringLiteral("[REDACTED-SECRET]"));
        return r;
    }();
    return kRules;
}

}  // namespace

QString redact(const QString &text, int *redactedCount) {
    if (text.isEmpty()) {
        if (redactedCount) *redactedCount = 0;
        return text;
    }

    QString out = text;
    int total = 0;
    for (const Rule &rule : rules()) {
        // Walk every match by hand so we can count occurrences and substitute
        // the appropriate per-rule marker. QString::replace(QRegularExpression,
        // QString) doesn't expose the count.
        QRegularExpressionMatchIterator it = rule.re.globalMatch(out);
        QString rebuilt;
        rebuilt.reserve(out.size());
        int cursor = 0;
        int hitsThisRule = 0;
        while (it.hasNext()) {
            QRegularExpressionMatch m = it.next();
            const int start = m.capturedStart();
            const int end   = m.capturedEnd();
            if (start < 0) continue;
            if (rule.accept && !rule.accept(out, start)) continue;
            rebuilt.append(out.midRef(cursor, start - cursor));
            // For the generic key=value rule, preserve the assignment prefix
            // so the model still sees that there *was* a secret here, just
            // not its value. Capture group 1 is the value; replace just that.
            if (m.capturedTexts().size() >= 2 && m.capturedStart(1) >= 0) {
                const int valueStart = m.capturedStart(1);
                const int valueEnd   = m.capturedEnd(1);
                rebuilt.append(out.midRef(start, valueStart - start));
                rebuilt.append(rule.marker);
                rebuilt.append(out.midRef(valueEnd, end - valueEnd));
            } else {
                rebuilt.append(rule.marker);
            }
            cursor = end;
            ++hitsThisRule;
        }
        if (hitsThisRule > 0) {
            rebuilt.append(out.midRef(cursor));
            out = rebuilt;
            total += hitsThisRule;
        }
    }

    if (redactedCount) *redactedCount = total;
    return out;
}

}  // namespace CredScrub
