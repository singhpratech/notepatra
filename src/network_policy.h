// SPDX-License-Identifier: GPL-3.0-or-later

// network_policy.h — by-construction allowlist for "private network" hosts.
//
// Used by the cloud-free build flavor (NOTEPATRA_NO_CLOUD).  The two
// callers — aipanel.cpp URL-paste validation and ollama.cpp final-gate
// before QNetworkAccessManager — both ask the same question:
//   "Is this URL safe to send under no-cloud policy?"
//
// "Private" here means anything not routable on the public internet:
// loopback, RFC1918 (10/8, 172.16/12, 192.168/16), CGNAT (100.64/10,
// covers Tailscale + VPN), link-local, IPv6 loopback (::1) and
// unique-local (fc00::/7), plus common corp-network DNS suffixes
// (*.local, *.lan, *.internal, *.corp, *.home, *.intranet).
//
// Name-based, not resolved-IP-based — we don't do DNS in the check.
// Hostnames that *could* resolve to a private IP (e.g.
// "myserver.example.com") are treated as PUBLIC.  Two reasons:
//   1. TOCTOU — DNS can flip between check and connect.
//   2. Admins can rebind their internal hosts to a *.local / *.lan
//      / *.corp suffix if they want the cloud-free build to accept
//      them.  Explicit > implicit.
//
// Without NOTEPATRA_NO_CLOUD the helper still compiles and works; it
// just isn't called from the gating sites.
#pragma once

#include <QString>
#include <QUrl>

namespace NotepatraNetworkPolicy {

bool isPrivateNetworkHost(const QUrl &url);
bool isPrivateNetworkHost(const QString &host);

// Wider than isPrivateNetworkHost, for the Preferences http:// warning ONLY:
// also accepts home-network names that are never a public DNS name of their
// own: a single label ("gaming-pc", "DESKTOP-AB12CD"; not all-digits or
// 0x-hex, which resolvers read as an IPv4 address, and not with a trailing
// dot: "ai." is an absolute, public name), "<name>.home.arpa"
// (RFC 8375) and "<name>.ts.net" (Tailscale MagicDNS, tailnet traffic is
// WireGuard-encrypted). Never use it for the cloud-free gates: a single
// label can resolve through a DNS search suffix, and a .ts.net name can be
// a public Tailscale Funnel endpoint.
bool isHomeNetworkHost(const QUrl &url);
bool isHomeNetworkHost(const QString &host);

// The Preferences "Base URL" decision, free of any dialog so it can be
// tested. `proposed` is the field's text; `stored` the value saved now.
// An empty or unchanged (trimmed) value is accepted unchecked: a value that
// is already stored must not block saving the other settings.
enum class AiBaseUrlVerdict {
    Accept,            // save it
    Invalid,           // not an http(s) URL with a host
    InsecureHttp,      // http:// to a host that is neither private nor home
    ConfirmNonVendor,  // https (or private http) outside the vendor list: ask first
};
// Which hosts plain http:// may go to: Home (isHomeNetworkHost), or
// PrivateOnly (isPrivateNetworkHost) in the cloud-free build, whose gates
// refuse every other host, so Preferences never saves one they would refuse.
enum class AiHttpHosts { Home, PrivateOnly };
AiHttpHosts aiHttpHostsForBuild();
AiBaseUrlVerdict checkAiBaseUrl(const QString &proposed, const QString &stored, AiHttpHosts http);
// With this build's rule (aiHttpHostsForBuild).
AiBaseUrlVerdict checkAiBaseUrl(const QString &proposed, const QString &stored);

}  // namespace NotepatraNetworkPolicy
