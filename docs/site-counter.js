/* Notepatra website visit counter. Source and rules: site-counter/README.md.
   OFF while BASE is empty (as shipped): the script then makes no request.
   ON, each page view asks GitHub, which already serves this site, for three
   tiny files of one pre-release (page, referring-site class, screen class);
   we read only GitHub's public per-file download totals. Nothing is stored
   in the browser. Global Privacy Control and Do Not Track switch it off. */
(function (w, d, n) {
    var BASE = '';
    if (!BASE || w.location.hostname !== 'notepatra.org') return;
    if (n.globalPrivacyControl === true || n.webdriver ||
        /^(1|yes)$/.test(n.doNotTrack || w.doNotTrack || n.msDoNotTrack || '')) return;

    function hit(name) {
        try {
            fetch(BASE + name + '.txt', {
                mode: 'no-cors', cache: 'no-store', credentials: 'omit',
                referrerPolicy: 'no-referrer', keepalive: true
            }).catch(function () {});
        } catch (e) { /* never break the page */ }
    }

    // Downloads: a fixed list of buttons (data-dl) plus any release link.
    var DL = ' standard local-ai linux-x64 linux-arm64 macos windows copy-linux copy-macos copy-windows ';
    d.addEventListener('click', function (e) {
        var t = e.target, a = t && t.closest && t.closest('[data-dl],a[href]');
        if (!a) return;
        var k = a.getAttribute('data-dl');
        if (k) { if (/^[a-z0-9-]+$/.test(k) && DL.indexOf(' ' + k + ' ') >= 0) hit('dl-' + k); }
        else if (/^https:\/\/github\.com\/singhpratech\/notepatra\/releases\/(latest|download)\b/.test(a.href)) hit('dl-other');
    }, true);

    function view() {
        // Translated copies (/hi/, /hi/languages.html, ...) count as their English page.
        var p = w.location.pathname.replace(/\.html$/, '').replace(/^\/(hi|ja|ko|fr|es|de|pt|zh|ru)\//, '/').replace(/\/index$/, '/');
        var page = { '/': 'index', '/docs': 'docs', '/mcp': 'mcp', '/enterprise': 'enterprise', '/languages': 'languages' }[p] || 'notfound';
        var h = '', ref = 'direct';
        try { h = new URL(d.referrer).hostname.toLowerCase().replace(/^www\./, ''); } catch (e) {}
        if (h === 'notepatra.org') ref = 'internal';
        else if (h) {
            ref = 'other';
            var R = [
                ['hackernews', /^news\.ycombinator\.com$/],
                ['reddit', /(^|\.)(reddit\.com|redd\.it)$/],
                ['github', /(^|\.)github\.com$/],
                ['lobsters', /^lobste\.rs$/],
                ['x', /^(t\.co|(mobile\.)?(twitter|x)\.com)$/],
                ['youtube', /(^|\.)(youtube\.com|youtu\.be)$/],
                ['mastodon', /(^|\.)(mastodon\.[a-z.]+|mstdn\.[a-z.]+|fosstodon\.org|hachyderm\.io|infosec\.exchange|mas\.to|techhub\.social|masto\.ai)$/],
                ['search', /(^|\.)(google|bing|duckduckgo|yahoo|yandex|baidu|ecosia|startpage|kagi|qwant|search\.brave)\.[a-z.]+$/]
            ];
            for (var i = 0; i < R.length; i++) if (R[i][1].test(h)) { ref = R[i][0]; break; }
        }
        var vw = w.innerWidth || 0;
        hit('page-' + page);
        hit('ref-' + ref);
        if (vw > 0) hit('dev-' + (vw < 600 ? 'phone' : vw < 1024 ? 'tablet' : 'desktop'));
    }
    function start() {
        if (d.readyState === 'complete') view();
        else w.addEventListener('load', view, { once: true });
    }
    // A prerendered or prefetched page is counted only if someone opens it.
    if (d.prerendering) d.addEventListener('prerenderingchange', start, { once: true });
    else start();
})(window, document, navigator);
