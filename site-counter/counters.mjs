// The fixed allow-list of counter files. docs/site-counter.js can only ask
// for these names; test/page-script.test.mjs proves both directions (every
// name the script can request is here, and every name here except the
// control is reachable). Adding a counter = one entry here, one in the page
// script, regenerate assets/, upload the new file to the site-stats release.

export const REPO = 'singhpratech/notepatra';
export const TAG = 'site-stats';
export const BASE = `https://github.com/${REPO}/releases/download/${TAG}/`;

// One per page in docs/*.html ("notfound" is 404.html, which GitHub Pages
// serves for any unknown path). test/counters.test.mjs derives the page list
// from docs/ and fails when a page is added without a counter. The translated
// copies (/hi/, /hi/languages.html, ...) count as index and languages.
export const PAGES = ['index', 'docs', 'mcp', 'enterprise', 'languages', 'notfound'];

// Referring-site class, decided in the browser from document.referrer's host.
// The host itself never leaves the browser.
export const REFERRERS = [
    'direct', 'internal', 'search', 'hackernews', 'reddit', 'github',
    'lobsters', 'x', 'mastodon', 'youtube', 'other',
];

// Viewport width bucket (not the user-agent string).
export const DEVICES = ['phone', 'tablet', 'desktop'];

// Download buttons (data-dl attribute) plus "other" for any other link to
// releases/latest or releases/download.
export const DOWNLOADS = [
    'standard', 'local-ai', 'linux-x64', 'linux-arm64', 'macos', 'windows',
    'copy-linux', 'copy-macos', 'copy-windows', 'other',
];

// No page ever requests this one. Its daily count is the background that any
// release asset receives from crawlers and mirrors.
export const CONTROL = 'control';

export const GROUPS = [
    { prefix: 'page-', title: 'Pages', names: PAGES },
    { prefix: 'ref-', title: 'Referring sites', names: REFERRERS },
    { prefix: 'dev-', title: 'Screen size', names: DEVICES },
    { prefix: 'dl-', title: 'Download clicks', names: DOWNLOADS },
];

export function allCounters() {
    const out = [];
    for (const g of GROUPS) for (const n of g.names) out.push(g.prefix + n);
    out.push(CONTROL);
    return out;
}

export const assetName = (counter) => counter + '.txt';

export function groupOf(counter) {
    if (counter === CONTROL) return 'control';
    const g = GROUPS.find((x) => counter.startsWith(x.prefix));
    return g ? g.prefix.slice(0, -1) : null;
}
