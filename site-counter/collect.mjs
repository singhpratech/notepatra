#!/usr/bin/env node
// Daily collector for the website visit counter. Run by
// .github/workflows/site-stats.yml; runs locally the same way.
//
//   node site-counter/collect.mjs --release release.json --data DIR \
//        [--date YYYY-MM-DD] [--summary FILE]
//
// release.json is GitHub's "get a release by tag name" response for the
// site-stats pre-release. The script reads only each asset's name and
// download_count (it never downloads a counter file, which would count),
// then rewrites DIR/counts.csv, DIR/dashboard.html and DIR/README.md, and
// writes a Markdown summary to FILE (the job summary in Actions).
//
// counts.csv has one row per counter per UTC day:
//   date,counter,total,delta,estimate,note
//   total     GitHub's download_count when read ("" if the file is missing)
//   delta     increase since the previous reading
//   estimate  delta minus that day's control delta, never below 0
//   note      first | reset | missing | gap:N (days since the last reading)
// Running twice on one day replaces that day's rows instead of adding more.

import { readFileSync, writeFileSync, existsSync, mkdirSync } from 'node:fs';
import { join } from 'node:path';
import { fileURLToPath } from 'node:url';
import { CONTROL, GROUPS, TAG, allCounters, assetName } from './counters.mjs';

export const HEADER = ['date', 'counter', 'total', 'delta', 'estimate', 'note'];
export const WINDOWS = [7, 30, 90];

// ── CSV ─────────────────────────────────────────────────────────────────
// The values are dates, allow-listed names, integers and fixed notes, so a
// plain split is enough; anything else in the file is rejected, not guessed.
export function parseCsv(text) {
    const lines = text.split(/\r?\n/).filter((l) => l.length);
    if (!lines.length) return [];
    if (lines[0] !== HEADER.join(',')) throw new Error('counts.csv: unexpected header: ' + lines[0]);
    return lines.slice(1).map((l, i) => {
        const f = l.split(',');
        if (f.length !== HEADER.length || !/^\d{4}-\d{2}-\d{2}$/.test(f[0]) || !/^[a-z0-9-]+$/.test(f[1])) {
            throw new Error(`counts.csv line ${i + 2}: malformed`);
        }
        const num = (s) => (s === '' ? null : Number(s));
        return { date: f[0], counter: f[1], total: num(f[2]), delta: num(f[3]), estimate: num(f[4]), note: f[5] };
    });
}

export function toCsv(rows) {
    const v = (x) => (x === null || x === undefined ? '' : String(x));
    return [HEADER.join(','), ...rows.map((r) =>
        [r.date, r.counter, v(r.total), v(r.delta), v(r.estimate), v(r.note)].join(','))].join('\n') + '\n';
}

// ── dates ───────────────────────────────────────────────────────────────
const DAY = 86400000;
const toDay = (s) => Date.parse(s + 'T00:00:00Z');
export const daysBetween = (a, b) => Math.round((toDay(b) - toDay(a)) / DAY);
export const addDays = (s, n) => new Date(toDay(s) + n * DAY).toISOString().slice(0, 10);

// ── the daily step ──────────────────────────────────────────────────────
// prevRows: everything in counts.csv. assets: the release's assets array.
// Returns { rows, ignored } where rows is the complete new table.
export function computeRows(prevRows, assets, date) {
    if (!/^\d{4}-\d{2}-\d{2}$/.test(date)) throw new Error('bad date ' + date);
    const counters = allCounters();
    const byName = new Map();
    for (const a of assets || []) {
        if (a && typeof a.name === 'string' && Number.isInteger(a.download_count) && a.download_count >= 0) {
            byName.set(a.name, a.download_count);
        }
    }
    const known = new Set(counters.map(assetName));
    const ignored = [...byName.keys()].filter((n) => !known.has(n)).sort();

    // Last reading strictly before today, per counter.
    const kept = prevRows.filter((r) => r.date !== date);
    const last = new Map();
    for (const r of kept) {
        if (r.date >= date || r.total === null) continue;
        const p = last.get(r.counter);
        if (!p || r.date > p.date) last.set(r.counter, r);
    }

    const today = counters.map((counter) => {
        const total = byName.has(assetName(counter)) ? byName.get(assetName(counter)) : null;
        if (total === null) return { date, counter, total: null, delta: null, estimate: null, note: 'missing' };
        const p = last.get(counter);
        const notes = [];
        let delta;
        if (!p) { delta = total; notes.push('first'); }
        else if (total < p.total) { delta = total; notes.push('reset'); }   // file re-uploaded
        else delta = total - p.total;
        if (p) {
            const gap = daysBetween(p.date, date);
            if (gap > 1) notes.push('gap:' + gap);
        }
        return { date, counter, total, delta, estimate: null, note: notes.join(';') };
    });

    const control = today.find((r) => r.counter === CONTROL);
    const background = control && control.delta !== null ? control.delta : null;
    for (const r of today) {
        if (r.counter === CONTROL || r.delta === null) continue;
        r.estimate = background === null ? r.delta : Math.max(0, r.delta - background);
    }

    const order = new Map(counters.map((c, i) => [c, i]));
    const rows = [...kept, ...today].sort((a, b) =>
        a.date < b.date ? -1 : a.date > b.date ? 1
            : (order.get(a.counter) ?? 1e9) - (order.get(b.counter) ?? 1e9) || (a.counter < b.counter ? -1 : 1));
    return { rows, ignored };
}

// ── aggregation ─────────────────────────────────────────────────────────
export function windowTotals(rows, today, days) {
    const from = addDays(today, -(days - 1));
    const est = new Map();
    let background = 0;
    for (const r of rows) {
        if (r.date < from || r.date > today) continue;
        if (r.counter === CONTROL) { background += r.delta || 0; continue; }
        if (r.estimate !== null) est.set(r.counter, (est.get(r.counter) || 0) + r.estimate);
    }
    let views = 0;
    for (const [c, n] of est) if (c.startsWith('page-')) views += n;
    return { from, to: today, views, background, est };
}

export function dailyViews(rows, today, days) {
    const out = [];
    for (let i = days - 1; i >= 0; i--) {
        const d = addDays(today, -i);
        let views = 0, background = null, seen = false;
        for (const r of rows) {
            if (r.date !== d) continue;
            if (r.counter === CONTROL) background = r.delta;
            else if (r.counter.startsWith('page-') && r.estimate !== null) { views += r.estimate; seen = true; }
        }
        out.push({ date: d, views: seen ? views : null, background });
    }
    return out;
}

// ── rendering ───────────────────────────────────────────────────────────
const esc = (s) => String(s).replace(/[&<>"']/g, (c) => ({ '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;', "'": '&#39;' }[c]));
const fmt = (n) => (n === null || n === undefined ? '–' : Number(n).toLocaleString('en-US'));

function groupTable(rows, today, g, md) {
    const ws = WINDOWS.map((w) => windowTotals(rows, today, w));
    const names = [...g.names].sort((a, b) => (ws[1].est.get(g.prefix + b) || 0) - (ws[1].est.get(g.prefix + a) || 0));
    if (md) {
        const lines = [`| ${g.title} | ${WINDOWS.map((w) => w + ' days').join(' | ')} |`, `|---|${WINDOWS.map(() => '--:').join('|')}|`];
        for (const n of names) lines.push(`| ${n} | ${ws.map((w) => fmt(w.est.get(g.prefix + n) || 0)).join(' | ')} |`);
        return lines.join('\n');
    }
    return `<table><caption>${esc(g.title)}</caption><thead><tr><th scope="col"></th>${WINDOWS.map((w) => `<th scope="col">${w} days</th>`).join('')}</tr></thead><tbody>` +
        names.map((n) => `<tr><th scope="row">${esc(n)}</th>${ws.map((w) => `<td>${fmt(w.est.get(g.prefix + n) || 0)}</td>`).join('')}</tr>`).join('') +
        '</tbody></table>';
}

export function renderSummary(rows, today, ignored = []) {
    const ws = WINDOWS.map((w) => windowTotals(rows, today, w));
    const missing = rows.filter((r) => r.date === today && r.note === 'missing').map((r) => r.counter);
    const out = [
        `## Website visits (estimate), up to ${today}`,
        '',
        '| | ' + WINDOWS.map((w) => w + ' days').join(' | ') + ' |',
        '|---|' + WINDOWS.map(() => '--:').join('|') + '|',
        '| Page views, background subtracted | ' + ws.map((w) => fmt(w.views)).join(' | ') + ' |',
        '| Background per counter file (control) | ' + ws.map((w) => fmt(w.background)).join(' | ') + ' |',
        '',
    ];
    for (const g of GROUPS) out.push(groupTable(rows, today, g, true), '');
    out.push('Estimates: each count minus the control file\'s count for the same day, never below 0. ' +
        'Not unique visitors; page, referrer and screen size are separate totals that cannot be joined.');
    if (missing.length) out.push('', `Missing from the ${TAG} release: ${missing.join(', ')}`);
    if (ignored.length) out.push('', `Ignored (not counter files): ${ignored.join(', ')}`);
    return out.join('\n') + '\n';
}

function chart(days) {
    const W = 720, H = 200, padL = 40, padB = 22, padT = 10;
    const max = Math.max(1, ...days.map((d) => d.views || 0));
    const step = (W - padL) / days.length;
    const bw = Math.max(1, step - 2);
    const y = (v) => padT + (H - padT - padB) * (1 - v / max);
    const bars = days.map((d, i) => {
        if (d.views === null) return '';
        const x = padL + i * step + 1, top = y(d.views), h = Math.max(0, H - padB - top);
        return `<rect x="${x.toFixed(1)}" y="${top.toFixed(1)}" width="${bw.toFixed(1)}" height="${h.toFixed(1)}" rx="${Math.min(2, bw / 2).toFixed(1)}"><title>${d.date}: ${fmt(d.views)} page views (background ${fmt(d.background)})</title></rect>`;
    }).join('');
    const ticks = [0, Math.round(max / 2), max].map((v) =>
        `<line class="grid" x1="${padL}" x2="${W}" y1="${y(v).toFixed(1)}" y2="${y(v).toFixed(1)}"/><text class="axis" x="${padL - 6}" y="${(y(v) + 4).toFixed(1)}" text-anchor="end">${fmt(v)}</text>`).join('');
    const first = days[0].date, lastD = days[days.length - 1].date;
    return `<svg viewBox="0 0 ${W} ${H}" role="img" aria-labelledby="ct"><title id="ct">Daily page views, background subtracted, ${first} to ${lastD}</title>${ticks}<g class="bars">${bars}</g>` +
        `<text class="axis" x="${padL}" y="${H - 6}">${first}</text><text class="axis" x="${W}" y="${H - 6}" text-anchor="end">${lastD}</text></svg>`;
}

export function renderDashboard(rows, today) {
    const ws = WINDOWS.map((w) => windowTotals(rows, today, w));
    const days = dailyViews(rows, today, 90);
    const tiles = ws.map((w, i) => `<div class="tile"><div class="num">${fmt(w.views)}</div><div class="lbl">page views, last ${WINDOWS[i]} days</div></div>`).join('');
    const daily = days.slice().reverse().filter((d) => d.views !== null || d.background !== null)
        .map((d) => `<tr><th scope="row">${d.date}</th><td>${fmt(d.views)}</td><td>${fmt(d.background)}</td></tr>`).join('');
    return `<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<meta http-equiv="Content-Security-Policy" content="default-src 'none'; style-src 'unsafe-inline'">
<meta name="color-scheme" content="light dark">
<title>Notepatra website visits</title>
<style>
:root { --bg:#FAF9F5; --fg:#141413; --dim:#5E5D59; --line:#E8E6DC; --accent:#CC785C; }
@media (prefers-color-scheme: dark) { :root { --bg:#1F1E1D; --fg:#F0EEE6; --dim:#B0AEA5; --line:#3D3D3A; } }
* { box-sizing: border-box; }
body { margin:0; padding:20px; background:var(--bg); color:var(--fg); font:15px/1.5 system-ui, -apple-system, "Segoe UI", sans-serif; }
main { max-width: 900px; margin: 0 auto; }
h1 { font-size: 22px; margin: 0 0 4px; } h2 { font-size: 17px; margin: 28px 0 8px; }
p.note { color: var(--dim); font-size: 13px; margin: 4px 0 0; }
.tiles { display:grid; grid-template-columns: repeat(auto-fit, minmax(160px, 1fr)); gap: 12px; margin-top: 16px; }
.tile { border:1px solid var(--line); border-radius: 10px; padding: 12px 14px; }
.tile .num { font-size: 26px; font-weight: 650; } .tile .lbl { color: var(--dim); font-size: 13px; }
svg { width:100%; height:auto; display:block; margin-top: 8px; }
svg .bars rect { fill: var(--accent); } svg .grid { stroke: var(--line); stroke-width: 1; }
svg .axis { fill: var(--dim); font-size: 11px; }
.grid2 { display:grid; grid-template-columns: repeat(auto-fit, minmax(260px, 1fr)); gap: 16px; align-items: start; margin-top: 12px; }
table { border-collapse: collapse; width: 100%; font-variant-numeric: tabular-nums; font-size: 14px; }
caption { text-align:left; font-weight:600; padding: 6px 0; }
th, td { padding: 4px 8px; border-bottom: 1px solid var(--line); text-align: right; white-space: nowrap; }
th[scope=row] { text-align:left; font-weight: 400; }
details { margin-top: 20px; } summary { cursor: pointer; color: var(--dim); }
</style>
</head>
<body>
<main>
<h1>Notepatra website visits</h1>
<p class="note">Estimates up to ${today} (UTC). Each count is GitHub's download total for one counter file, minus the control file's count for the same day, never below 0. These are page views, not unique visitors, and pages, referring sites and screen sizes are separate totals that cannot be joined.</p>
<div class="tiles">${tiles}<div class="tile"><div class="num">${fmt(ws[1].background)}</div><div class="lbl">control background, last 30 days (per file)</div></div></div>
<h2>Daily page views, last 90 days</h2>
${chart(days)}
<div class="grid2">
${GROUPS.map((g) => groupTable(rows, today, g, false)).join('\n')}
</div>
<details><summary>Daily table</summary>
<table><thead><tr><th scope="col">Day</th><th scope="col">Page views (estimate)</th><th scope="col">Control background</th></tr></thead><tbody>${daily}</tbody></table>
</details>
</main>
</body>
</html>
`;
}

export const README = `# Notepatra website visit counts

Written once a day by the "Site stats" workflow on main
(\`.github/workflows/site-stats.yml\`, code in \`site-counter/\`). Nothing else
writes to this branch, and it shares no history with main.

- \`counts.csv\`: one row per counter file per UTC day (see site-counter/README.md).
- \`dashboard.html\`: the same numbers as a page; open it in a browser.

Everything here is public, like the rest of the repository.
`;

// ── entry point ─────────────────────────────────────────────────────────
function arg(name) {
    const i = process.argv.indexOf(name);
    return i > 0 ? process.argv[i + 1] : undefined;
}

export function run({ releaseFile, dataDir, date, summaryFile }) {
    const release = JSON.parse(readFileSync(releaseFile, 'utf8'));
    if (release.tag_name !== TAG) throw new Error(`expected the ${TAG} release, got ${release.tag_name}`);
    if (!release.prerelease) throw new Error(`the ${TAG} release must be a pre-release (it would become "latest")`);
    mkdirSync(dataDir, { recursive: true });
    const csvPath = join(dataDir, 'counts.csv');
    const prev = existsSync(csvPath) ? parseCsv(readFileSync(csvPath, 'utf8')) : [];
    const { rows, ignored } = computeRows(prev, release.assets, date);
    writeFileSync(csvPath, toCsv(rows));
    writeFileSync(join(dataDir, 'dashboard.html'), renderDashboard(rows, date));
    writeFileSync(join(dataDir, 'README.md'), README);
    const summary = renderSummary(rows, date, ignored);
    if (summaryFile) writeFileSync(summaryFile, summary, { flag: 'a' });
    return { rows, ignored, summary };
}

if (process.argv[1] && fileURLToPath(import.meta.url) === process.argv[1]) {
    const releaseFile = arg('--release'), dataDir = arg('--data');
    if (!releaseFile || !dataDir) {
        console.error('usage: collect.mjs --release release.json --data DIR [--date YYYY-MM-DD] [--summary FILE]');
        process.exit(2);
    }
    const date = arg('--date') || new Date().toISOString().slice(0, 10);
    const { summary } = run({ releaseFile, dataDir, date, summaryFile: arg('--summary') });
    process.stdout.write(summary);
}
