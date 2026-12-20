// Runs docs/site-counter.js in a node:vm sandbox with a minimal fake
// window/document/navigator and a fetch spy. No browser, no network.

import { readFileSync } from 'node:fs';
import { dirname, join } from 'node:path';
import { fileURLToPath } from 'node:url';
import vm from 'node:vm';
import { BASE } from '../counters.mjs';

export const ROOT = join(dirname(fileURLToPath(import.meta.url)), '..', '..');
export const SCRIPT_PATH = join(ROOT, 'docs', 'site-counter.js');
export const shippedSource = () => readFileSync(SCRIPT_PATH, 'utf8');

// The shipped script with its endpoint constant switched on.
export function switchedOn(src = shippedSource(), base = BASE) {
    const out = src.replace("var BASE = '';", `var BASE = '${base}';`);
    if (out === src) throw new Error("could not find var BASE = ''; in the page script");
    return out;
}

// A fake element: closest() understands the one selector the script uses.
export function el({ tag = 'span', attrs = {}, href, parent = null } = {}) {
    const e = {
        tagName: tag.toUpperCase(), parent, href,
        getAttribute: (k) => (k in attrs ? attrs[k] : null),
        closest(sel) {
            if (sel !== '[data-dl],a[href]') throw new Error('unexpected selector ' + sel);
            for (let x = e; x; x = x.parent) {
                if (x.getAttribute('data-dl') !== null) return x;
                if (x.tagName === 'A' && x.href) return x;
            }
            return null;
        },
    };
    return e;
}

export function run(source, opt = {}) {
    const fetches = [];
    const listeners = { window: [], document: [] };
    const nav = { ...(opt.navigator || {}) };
    const location = { hostname: 'notepatra.org', pathname: '/', ...(opt.location || {}) };
    const win = {
        location,
        innerWidth: opt.innerWidth ?? 1280,
        addEventListener: (type, fn, o) => listeners.window.push({ type, fn, o }),
        ...(opt.window || {}),
    };
    const doc = {
        referrer: opt.referrer ?? '',
        readyState: opt.readyState ?? 'complete',
        prerendering: opt.prerendering ?? false,
        addEventListener: (type, fn, o) => listeners.document.push({ type, fn, o }),
    };
    const fetchImpl = opt.fetch || ((url, init) => { fetches.push({ url, init }); return Promise.resolve({ type: 'opaqueredirect' }); });
    const ctx = vm.createContext({
        window: win, document: doc, navigator: nav, URL,
        fetch: (url, init) => { if (opt.fetch) fetches.push({ url, init }); return fetchImpl(url, init); },
    });
    vm.runInContext(source, ctx, { filename: 'site-counter.js' });
    const fire = (where, type, ev = {}) => {
        for (const l of listeners[where].filter((x) => x.type === type)) l.fn(ev);
    };
    const click = (target) => fire('document', 'click', { target });
    const names = () => fetches.map((f) => f.url.slice(BASE.length).replace(/\.txt$/, ''));
    return { fetches, listeners, fire, click, names, window: win, document: doc };
}
