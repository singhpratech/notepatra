// SPDX-License-Identifier: GPL-3.0-or-later

#include "network_policy.h"

#include <QAbstractSocket>
#include <QHostAddress>
#include <QStringList>

namespace NotepatraNetworkPolicy {

static bool hostMatchesPrivateName(const QString &host) {
    if (host.isEmpty()) return false;

    QString h = host;
    if (h.endsWith(QLatin1Char('.'))) h.chop(1);   // strip FQDN trailing dot
    h = h.toLower();

    if (h == QLatin1String("localhost")) return true;

    // Private DNS suffixes used in corporate / lab / mesh-VPN networks.
    static const char *const suffixes[] = {
        ".local", ".lan", ".internal", ".intranet",
        ".corp",  ".home",
    };
    for (const char *s : suffixes) {
        if (h.endsWith(QLatin1String(s))) return true;
    }
    return false;
}

static bool ipIsPrivate(const QHostAddress &addr) {
    if (addr.isLoopback()) return true;
    if (addr.isLinkLocal()) return true;

    if (addr.protocol() == QAbstractSocket::IPv4Protocol) {
        const quint32 v = addr.toIPv4Address();
        // 10.0.0.0/8
        if ((v & 0xFF000000u) == 0x0A000000u) return true;
        // 172.16.0.0/12
        if ((v & 0xFFF00000u) == 0xAC100000u) return true;
        // 192.168.0.0/16
        if ((v & 0xFFFF0000u) == 0xC0A80000u) return true;
        // 100.64.0.0/10 — CGNAT (Tailscale, corp NAT).
        if ((v & 0xFFC00000u) == 0x64400000u) return true;
        return false;
    }
    if (addr.protocol() == QAbstractSocket::IPv6Protocol) {
        Q_IPV6ADDR raw = addr.toIPv6Address();
        // fc00::/7 — IPv6 Unique-Local (RFC 4193).
        if ((raw[0] & 0xFE) == 0xFC) return true;
        return false;
    }
    return false;
}

bool isPrivateNetworkHost(const QString &host) {
    if (host.isEmpty()) return false;

    // Strip IPv6 bracket form: "[::1]" → "::1".
    QString h = host;
    if (h.startsWith(QLatin1Char('[')) && h.endsWith(QLatin1Char(']'))) {
        h = h.mid(1, h.size() - 2);
    }

    QHostAddress addr(h);
    if (!addr.isNull()) return ipIsPrivate(addr);

    return hostMatchesPrivateName(h);
}

bool isPrivateNetworkHost(const QUrl &url) {
    const QString scheme = url.scheme();
    // file://, unix://, qrc://, empty — never network destinations.
    if (scheme == QLatin1String("file")  ||
        scheme == QLatin1String("unix")  ||
        scheme == QLatin1String("qrc")   ||
        scheme.isEmpty()) {
        return true;
    }
    return isPrivateNetworkHost(url.host());
}

// A label resolvers (inet_aton) read as a number: "3405803781", "0xCB007105".
static bool isNumericLabel(const QString &label) {
    QString digits = label;
    bool hex = false;
    if (digits.startsWith(QLatin1String("0x"))) {
        digits = digits.mid(2);
        hex = true;
    }
    for (const QChar c : digits) {
        const bool ok = (c >= QLatin1Char('0') && c <= QLatin1Char('9')) ||
                        (hex && c >= QLatin1Char('a') && c <= QLatin1Char('f'));
        if (!ok) return false;
    }
    return true;
}

static bool hostMatchesHomeName(const QString &host) {
    QString h = host.toLower();
    const bool absolute = h.endsWith(QLatin1Char('.'));
    if (absolute) h.chop(1);  // one FQDN trailing dot
    if (h.isEmpty()) return false;
    const QStringList labels = h.split(QLatin1Char('.'));
    // "ai." is the absolute name "ai": a top-level domain in public DNS,
    // never looked up through the local search suffix.
    if (absolute && labels.size() == 1) return false;
    for (const QString &label : labels) {
        if (label.isEmpty() || label.size() > 63) return false;
        for (const QChar c : label) {
            const bool ok = (c >= QLatin1Char('a') && c <= QLatin1Char('z')) ||
                            (c >= QLatin1Char('0') && c <= QLatin1Char('9')) ||
                            c == QLatin1Char('-') || c == QLatin1Char('_');
            if (!ok) return false;
        }
    }
    if (labels.size() == 1) return !isNumericLabel(labels.first());
    // At least one label in front of the suffix: "home.arpa" / "ts.net" alone are not.
    if (labels.size() >= 3 && h.endsWith(QLatin1String(".home.arpa"))) return true;
    if (labels.size() >= 3 && h.endsWith(QLatin1String(".ts.net"))) return true;
    return false;
}

bool isHomeNetworkHost(const QString &host) {
    if (host.isEmpty()) return false;
    if (isPrivateNetworkHost(host)) return true;
    // An IP literal (bracketed or not) counts only through the private ranges.
    if (host.startsWith(QLatin1Char('[')) || !QHostAddress(host).isNull()) return false;
    return hostMatchesHomeName(host);
}

bool isHomeNetworkHost(const QUrl &url) {
    return isPrivateNetworkHost(url) || isHomeNetworkHost(url.host());
}

AiHttpHosts aiHttpHostsForBuild() {
#ifdef NOTEPATRA_NO_CLOUD
    return AiHttpHosts::PrivateOnly;
#else
    return AiHttpHosts::Home;
#endif
}

AiBaseUrlVerdict checkAiBaseUrl(const QString &proposed, const QString &stored) {
    return checkAiBaseUrl(proposed, stored, aiHttpHostsForBuild());
}

AiBaseUrlVerdict checkAiBaseUrl(const QString &proposedText, const QString &stored, AiHttpHosts http) {
    const QString proposed = proposedText.trimmed();
    if (proposed.isEmpty() || proposed == stored.trimmed()) return AiBaseUrlVerdict::Accept;

    const QUrl probe = QUrl::fromUserInput(proposed);
    if (!probe.isValid() || probe.host().isEmpty() ||
        (probe.scheme() != QLatin1String("http") && probe.scheme() != QLatin1String("https")))
        return AiBaseUrlVerdict::Invalid;
    if (probe.scheme() == QLatin1String("http") &&
        !(http == AiHttpHosts::Home ? isHomeNetworkHost(probe) : isPrivateNetworkHost(probe)))
        return AiBaseUrlVerdict::InsecureHttp;

    static const char *const kVendorSuffixes[] = {
        "openai.com", "openai.azure.com", "openrouter.ai", "anthropic.com", "googleapis.com",
        "ollama.com", "mistral.ai",       "groq.com",      "cohere.ai",
    };
    const QString host = probe.host().toLower();
    for (const char *suffix : kVendorSuffixes) {
        const QLatin1String s(suffix);
        if (host == s || host.endsWith(QLatin1Char('.') + QString(s)))
            return AiBaseUrlVerdict::Accept;
    }
    // The strict rule here: a home name is fine for plain http, but it is
    // still a host DNS chooses, so a key goes there only after a Yes.
    if (!isPrivateNetworkHost(probe)) return AiBaseUrlVerdict::ConfirmNonVendor;
    return AiBaseUrlVerdict::Accept;
}

}  // namespace NotepatraNetworkPolicy
