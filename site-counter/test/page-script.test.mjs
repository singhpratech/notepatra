import { test } from 'node:test';
import assert from 'node:assert/strict';
import { BASE, CONTROL, DOWNLOADS, allCounters } from '../counters.mjs';
import { el, run, shippedSource, switchedOn } from './harness.mjs';

const ON = switchedOn();

test('as shipped (empty BASE) the script makes no request and adds no listener', () => {
    // Run it in every situation that would otherwise count something.
    for (const opt of [{}, { referrer: 'https://news.ycombinator.com/item?id=1' }, { readyState: 'loading' }]) {
        const r = run(shippedSource(), opt);
        r.fire('window', 'load');
        r.click(el({ tag: 'a', href: 'https://github.com/singhpratech/notepatra/releases/latest' }));
        assert.equal(r.fetches.length, 0);
        assert.equal(r.listeners.window.length + r.listeners.document.length, 0);
    }
});

test('shipped BASE constant is empty (inert)', () => {
    assert.match(shippedSource(), /var BASE = '';/);
});

test('switched on: one page, one referrer class, one screen class per view, with privacy-preserving fetch options', () => {
    const r = run(ON, { location: { pathname: '/docs.html' }, referrer: 'https://www.google.com/', innerWidth: 390 });
    assert.deepEqual(r.names(), ['page-docs', 'ref-search', 'dev-phone']);
    for (const f of r.fetches) {
        assert.ok(f.url.startsWith(BASE));
        assert.deepEqual(JSON.parse(JSON.stringify(f.init)), {
            mode: 'no-cors', cache: 'no-store', credentials: 'omit',
            referrerPolicy: 'no-referrer', keepalive: true,
        });
    }
});

test('page mapping', () => {
    const cases = {
        '/': 'index', '/index.html': 'index', '/docs.html': 'docs', '/docs': 'docs',
        '/mcp.html': 'mcp', '/mcp': 'mcp', '/enterprise.html': 'enterprise',
        '/no-such-page': 'notfound', '/docs/': 'notfound', '/index.html/../x': 'notfound',
        '/%3Cscript%3E': 'notfound', '/a/b/c.html': 'notfound',
        '/languages.html': 'languages', '/hi/': 'index', '/hi/index.html': 'index',
        '/pt/languages.html': 'languages', '/zh/languages': 'languages', '/xx/': 'notfound',
        '/hi': 'notfound',
    };
    for (const [pathname, want] of Object.entries(cases)) {
        assert.equal(run(ON, { location: { pathname } }).names()[0], 'page-' + want, pathname);
    }
});

test('referrer class mapping uses only the host, from a fixed list', () => {
    const cases = {
        '': 'direct',
        'not a url': 'direct',
        'https://notepatra.org/docs.html#x': 'internal',
        'https://www.notepatra.org/': 'internal',
        'https://www.google.com/': 'search', 'https://www.google.co.uk/search?q=x': 'search',
        'https://www.bing.com/': 'search', 'https://duckduckgo.com/': 'search',
        'https://search.brave.com/': 'search', 'https://kagi.com/': 'search', 'https://yandex.ru/': 'search',
        'https://news.ycombinator.com/item?id=42': 'hackernews',
        'https://www.reddit.com/r/linux/': 'reddit', 'https://old.reddit.com/': 'reddit', 'https://out.reddit.com/x': 'reddit',
        'https://github.com/singhpratech/notepatra': 'github', 'https://gist.github.com/x': 'github',
        'https://someone.github.io/': 'other',
        'https://lobste.rs/s/abc': 'lobsters',
        'https://t.co/abc': 'x', 'https://twitter.com/': 'x', 'https://x.com/': 'x', 'https://mobile.twitter.com/': 'x',
        'https://mastodon.social/@a': 'mastodon', 'https://fosstodon.org/': 'mastodon', 'https://hachyderm.io/': 'mastodon',
        'https://mastodon.example.net/': 'mastodon',
        'https://www.youtube.com/watch?v=1': 'youtube', 'https://youtu.be/1': 'youtube',
        'https://example.com/blog/post?utm=1': 'other',
        'https://evilreddit.com/': 'other', 'https://notgithub.com/': 'other', 'https://news.ycombinator.com.evil.io/': 'other',
    };
    for (const [referrer, want] of Object.entries(cases)) {
        assert.equal(run(ON, { referrer }).names()[1], 'ref-' + want, referrer);
    }
});

test('screen class from viewport width; no screen counter when the width is unknown', () => {
    for (const [w, want] of [[320, 'phone'], [599, 'phone'], [600, 'tablet'], [1023, 'tablet'], [1024, 'desktop'], [2560, 'desktop']]) {
        assert.equal(run(ON, { innerWidth: w }).names()[2], 'dev-' + want, String(w));
    }
    assert.deepEqual(run(ON, { innerWidth: 0 }).names(), ['page-index', 'ref-direct']);
});

test('Global Privacy Control and Do Not Track: no request at all, not even on click', () => {
    const variants = [
        { navigator: { globalPrivacyControl: true } },
        { navigator: { doNotTrack: '1' } },
        { navigator: { doNotTrack: 'yes' } },
        { window: { doNotTrack: '1' } },
        { navigator: { msDoNotTrack: '1' } },
        { navigator: { webdriver: true } },
    ];
    for (const opt of variants) {
        const r = run(ON, opt);
        r.fire('window', 'load');
        r.click(el({ tag: 'a', attrs: { 'data-dl': 'macos' }, href: 'https://github.com/x' }));
        assert.equal(r.fetches.length, 0, JSON.stringify(opt));
    }
    // GPC false / DNT "0" / unspecified do not block.
    assert.equal(run(ON, { navigator: { globalPrivacyControl: false, doNotTrack: '0' } }).fetches.length, 3);
    assert.equal(run(ON, { navigator: { doNotTrack: 'unspecified' } }).fetches.length, 3);
});

test('only the real site counts (forks, local previews, file://)', () => {
    for (const hostname of ['localhost', '127.0.0.1', 'singhpratech.github.io', 'notepatra.org.evil.com', '']) {
        assert.equal(run(ON, { location: { hostname } }).fetches.length, 0, hostname);
    }
});

test('waits for load; never runs before it', () => {
    const r = run(ON, { readyState: 'loading' });
    assert.equal(r.fetches.length, 0);
    r.fire('window', 'load');
    assert.equal(r.fetches.length, 3);
});

test('a prerendered page counts only when it is actually shown', () => {
    const r = run(ON, { prerendering: true });
    assert.equal(r.fetches.length, 0);
    r.fire('document', 'prerenderingchange');
    assert.equal(r.fetches.length, 3);
});

test('download clicks: allow-listed data-dl values, release links as "other", nothing else', () => {
    const r = run(ON);
    const before = r.fetches.length;
    for (const k of DOWNLOADS.filter((x) => x !== 'other')) {
        r.click(el({ tag: 'span', parent: el({ tag: 'a', attrs: { 'data-dl': k }, href: 'https://github.com/singhpratech/notepatra/releases/latest' }) }));
    }
    r.click(el({ tag: 'button', attrs: { 'data-dl': 'free text <x>' } }));          // not in the list
    r.click(el({ tag: 'button', attrs: { 'data-dl': 'macos windows' } }));          // not one entry
    r.click(el({ tag: 'a', href: 'https://github.com/singhpratech/notepatra/releases/latest' }));
    r.click(el({ tag: 'a', href: 'https://github.com/singhpratech/notepatra/releases/download/v0.1.136/x.msi' }));
    r.click(el({ tag: 'a', href: 'https://github.com/singhpratech/notepatra/releases/tag/v0.1.136' })); // release notes
    r.click(el({ tag: 'a', href: 'https://github.com/singhpratech/notepatra-fork/releases/latest' }));
    r.click(el({ tag: 'a', href: 'https://notepatra.org/docs.html' }));
    r.click(el({ tag: 'p' }));
    r.click({});                                                                    // no closest()
    r.click(null);
    assert.deepEqual(r.names().slice(before), [
        ...DOWNLOADS.filter((x) => x !== 'other').map((k) => 'dl-' + k), 'dl-other', 'dl-other',
    ]);
});

test('a fetch that throws or rejects never escapes into the page', async () => {
    const throwing = run(ON, { fetch: () => { throw new TypeError('blocked by CSP'); } });
    assert.equal(throwing.fetches.length, 3);
    let unhandled = 0;
    const onUnhandled = () => { unhandled++; };
    process.on('unhandledRejection', onUnhandled);
    run(ON, { fetch: () => Promise.reject(new TypeError('Failed to fetch')) });
    await new Promise((res) => setTimeout(res, 20));
    process.off('unhandledRejection', onUnhandled);
    assert.equal(unhandled, 0);
});

test('every name the script can request is a counter file, and every counter except the control is reachable', () => {
    const seen = new Set();
    const paths = ['/', '/docs.html', '/mcp.html', '/enterprise.html', '/languages.html', '/hi/', '/nope'];
    const refs = ['', 'https://notepatra.org/', 'https://google.com/', 'https://news.ycombinator.com/', 'https://reddit.com/',
        'https://github.com/', 'https://lobste.rs/', 'https://t.co/', 'https://mastodon.social/', 'https://youtube.com/', 'https://example.org/'];
    for (const pathname of paths) for (const referrer of refs) for (const innerWidth of [300, 800, 1400]) {
        const r = run(ON, { location: { pathname }, referrer, innerWidth });
        for (const k of DOWNLOADS) {
            r.click(k === 'other'
                ? el({ tag: 'a', href: 'https://github.com/singhpratech/notepatra/releases/latest' })
                : el({ tag: 'a', attrs: { 'data-dl': k } }));
        }
        r.names().forEach((n) => seen.add(n));
    }
    const all = new Set(allCounters());
    for (const n of seen) assert.ok(all.has(n), 'script requested a name outside the allow-list: ' + n);
    for (const n of all) if (n !== CONTROL) assert.ok(seen.has(n), 'counter never requested: ' + n);
    assert.ok(!seen.has(CONTROL), 'no page may request the control file');
});

test('page script stays small and loads nothing else', () => {
    const src = shippedSource();
    const code = src.replace(/\/\*[\s\S]*?\*\//g, '').replace(/^\s*\/\/.*$/gm, '').replace(/\s+/g, ' ');
    assert.ok(code.length < 2500, 'page script grew to ' + code.length + ' bytes without comments');
    assert.doesNotMatch(src, /localStorage|sessionStorage|document\.cookie|indexedDB|sendBeacon|XMLHttpRequest|importScripts|createElement/);
    assert.doesNotMatch(src, /setTimeout|setInterval/, 'no retries or timers');
    // The DL allow-list in the script matches counters.mjs.
    const dl = src.match(/var DL = '([^']*)'/)[1].trim().split(/\s+/);
    assert.deepEqual(dl, DOWNLOADS.filter((x) => x !== 'other'));
});
