import { test } from 'node:test';
import assert from 'node:assert/strict';
import { mkdtempSync, readFileSync, writeFileSync, rmSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import { CONTROL, PAGES, TAG, allCounters, assetName } from '../counters.mjs';
import {
    computeRows, parseCsv, toCsv, windowTotals, dailyViews, renderSummary, renderDashboard, run, addDays,
} from '../collect.mjs';

// A fake API "release" with the given counts (counter -> download_count).
function assets(counts) {
    return Object.entries(counts).map(([c, n], i) => ({ id: i + 1, name: assetName(c), download_count: n, size: 150 }));
}
const allAt = (n, extra = {}) => assets({ ...Object.fromEntries(allCounters().map((c) => [c, n])), ...extra });
const row = (rows, date, counter) => rows.find((r) => r.date === date && r.counter === counter);

test('first reading: delta is the whole total, flagged', () => {
    const { rows } = computeRows([], allAt(5), '2027-01-01');
    assert.equal(rows.length, allCounters().length);
    const r = row(rows, '2027-01-01', 'page-index');
    assert.deepEqual([r.total, r.delta, r.note], [5, 5, 'first']);
});

test('daily delta, control subtraction, never below zero', () => {
    let { rows } = computeRows([], allAt(10), '2027-01-01');
    ({ rows } = computeRows(rows, allAt(10, { 'page-index': 30, 'ref-github': 11, [CONTROL]: 13 }), '2027-01-02'));
    const idx = row(rows, '2027-01-02', 'page-index');
    assert.deepEqual([idx.total, idx.delta, idx.estimate, idx.note], [30, 20, 17, '']);
    const gh = row(rows, '2027-01-02', 'ref-github');
    assert.deepEqual([gh.delta, gh.estimate], [1, 0], 'control delta 3 > counter delta 1 must floor at 0');
    const ctl = row(rows, '2027-01-02', CONTROL);
    assert.deepEqual([ctl.delta, ctl.estimate], [3, null]);
    for (const r of rows) if (r.estimate !== null) assert.ok(r.estimate >= 0);
});

test('a counter reset (file deleted and re-uploaded) counts from zero instead of going negative', () => {
    let { rows } = computeRows([], allAt(100), '2027-01-01');
    ({ rows } = computeRows(rows, allAt(100, { 'page-docs': 4 }), '2027-01-02'));
    const r = row(rows, '2027-01-02', 'page-docs');
    assert.deepEqual([r.delta, r.estimate, r.note], [4, 4, 'reset']);
});

test('a missing counter file is recorded as missing, and the next reading uses the last real one', () => {
    let { rows } = computeRows([], allAt(10), '2027-01-01');
    const without = allAt(12).filter((a) => a.name !== assetName('dev-tablet'));
    ({ rows } = computeRows(rows, without, '2027-01-02'));
    const m = row(rows, '2027-01-02', 'dev-tablet');
    assert.deepEqual([m.total, m.delta, m.estimate, m.note], [null, null, null, 'missing']);
    ({ rows } = computeRows(rows, allAt(15), '2027-01-03'));
    const back = row(rows, '2027-01-03', 'dev-tablet');
    assert.deepEqual([back.delta, back.note], [5, 'gap:2']);
});

test('missing control: estimates fall back to the raw delta', () => {
    let { rows } = computeRows([], allAt(1), '2027-01-01');
    ({ rows } = computeRows(rows, allAt(4).filter((a) => a.name !== assetName(CONTROL)), '2027-01-02'));
    assert.equal(row(rows, '2027-01-02', 'page-index').estimate, 3);
});

test('a skipped day is flagged as a gap and its delta lands on the run day', () => {
    let { rows } = computeRows([], allAt(1), '2027-01-01');
    ({ rows } = computeRows(rows, allAt(9), '2027-01-04'));
    assert.deepEqual([row(rows, '2027-01-04', 'page-index').delta, row(rows, '2027-01-04', 'page-index').note], [8, 'gap:3']);
});

test('running twice on one day replaces that day, byte for byte the same as one run', () => {
    let { rows: d1 } = computeRows([], allAt(3), '2027-01-01');
    const once = computeRows(d1, allAt(7), '2027-01-02').rows;
    const early = computeRows(d1, allAt(5), '2027-01-02').rows;     // a morning run
    const twice = computeRows(early, allAt(7), '2027-01-02').rows;  // and the scheduled one
    assert.equal(toCsv(twice), toCsv(once));
    assert.equal(twice.filter((r) => r.date === '2027-01-02').length, allCounters().length);
    const again = computeRows(twice, allAt(7), '2027-01-02').rows;
    assert.equal(toCsv(again), toCsv(once));
});

test('assets that are not counters are ignored and reported; bad API values are not trusted', () => {
    const extra = [
        { name: 'notes.md', download_count: 3 },
        { name: assetName('page-mcp'), download_count: -4 },
        { name: assetName('page-enterprise'), download_count: '9' },
        null,
    ];
    const { rows, ignored } = computeRows([], [...allAt(1).filter((a) => !/page-(mcp|enterprise)/.test(a.name)), ...extra], '2027-01-01');
    assert.deepEqual(ignored, ['notes.md']);
    assert.equal(row(rows, '2027-01-01', 'page-mcp').note, 'missing');
    assert.equal(row(rows, '2027-01-01', 'page-enterprise').note, 'missing');
});

test('CSV round trip, and malformed files are rejected rather than guessed', () => {
    const { rows } = computeRows([], allAt(2), '2027-01-01');
    assert.deepEqual(parseCsv(toCsv(rows)), rows);
    assert.throws(() => parseCsv('date,counter\n'), /header/);
    assert.throws(() => parseCsv(toCsv(rows) + '2027-01-02,page-index,1,1,1\n'), /malformed/);
    assert.throws(() => parseCsv(toCsv(rows) + '2027-1-2,page-index,1,1,1,\n'), /malformed/);
    assert.throws(() => parseCsv(toCsv(rows) + '2027-01-02,<b>,1,1,1,\n'), /malformed/);
    assert.deepEqual(parseCsv(''), []);
});

test('7/30/90-day windows and the daily series', () => {
    let rows = [];
    let n = 0;
    for (let i = 0; i < 100; i++) {
        n += 10;
        const counts = Object.fromEntries(allCounters().map((c) => [c, c === CONTROL ? i : n]));
        rows = computeRows(rows, assets(counts), addDays('2027-01-01', i)).rows;
    }
    const today = addDays('2027-01-01', 99);
    const w7 = windowTotals(rows, today, 7);
    // Each day: +10 per counter, control +1, so estimate 9 per counter per day.
    assert.equal(w7.est.get('page-index'), 63);
    assert.equal(w7.views, 63 * PAGES.length);
    assert.equal(w7.background, 7);
    assert.equal(windowTotals(rows, today, 90).est.get('dl-macos'), 810);
    const days = dailyViews(rows, today, 90);
    assert.equal(days.length, 90);
    assert.equal(days[89].date, today);
    assert.equal(days[89].views, 9 * PAGES.length);
    assert.equal(days[89].background, 1);
});

test('summary and dashboard: every group, no external resource, no script, inputs escaped', () => {
    let { rows } = computeRows([], allAt(1), '2027-01-01');
    ({ rows } = computeRows(rows, allAt(5), '2027-01-02'));
    const md = renderSummary(rows, '2027-01-02', ['<img src=x>']);
    for (const t of ['Pages', 'Referring sites', 'Screen size', 'Download clicks', 'Background per counter file']) assert.ok(md.includes(t), t);
    const html = renderDashboard(rows, '2027-01-02');
    assert.match(html, /^<!DOCTYPE html>/);
    assert.doesNotMatch(html, /<script|<link|<img|<iframe|@import|url\(/i);
    assert.doesNotMatch(html, /(src|href)=["']?https?:/i);
    assert.match(html, /#CC785C/);
    assert.match(html, /prefers-color-scheme: dark/);
    assert.match(html, /name="viewport"/);
    assert.match(html, /default-src 'none'/);
    for (const t of ['Pages', 'Referring sites', 'Screen size', 'Download clicks']) assert.ok(html.includes('<caption>' + t + '</caption>'), t);
});

test('run(): refuses a release that is not the site-stats pre-release; writes CSV, dashboard, README and summary', () => {
    const dir = mkdtempSync(join(tmpdir(), 'site-counter-'));
    try {
        const rel = join(dir, 'release.json');
        const data = join(dir, 'data');
        const summary = join(dir, 'summary.md');
        writeFileSync(rel, JSON.stringify({ tag_name: 'v0.1.136', prerelease: false, assets: allAt(1) }));
        assert.throws(() => run({ releaseFile: rel, dataDir: data, date: '2027-01-01' }), /expected the site-stats release/);
        writeFileSync(rel, JSON.stringify({ tag_name: TAG, prerelease: false, assets: allAt(1) }));
        assert.throws(() => run({ releaseFile: rel, dataDir: data, date: '2027-01-01' }), /pre-release/);
        writeFileSync(rel, JSON.stringify({ tag_name: TAG, prerelease: true, assets: allAt(1) }));
        run({ releaseFile: rel, dataDir: data, date: '2027-01-01', summaryFile: summary });
        writeFileSync(rel, JSON.stringify({ tag_name: TAG, prerelease: true, assets: allAt(4) }));
        run({ releaseFile: rel, dataDir: data, date: '2027-01-02', summaryFile: summary });
        const csv = readFileSync(join(data, 'counts.csv'), 'utf8');
        assert.equal(csv.split('\n')[0], 'date,counter,total,delta,estimate,note');
        assert.equal(csv.trim().split('\n').length, 1 + 2 * allCounters().length);
        assert.ok(readFileSync(join(data, 'dashboard.html'), 'utf8').includes('2027-01-02'));
        assert.ok(readFileSync(join(data, 'README.md'), 'utf8').includes('counts.csv'));
        assert.ok(readFileSync(summary, 'utf8').includes('up to 2027-01-02'));
    } finally {
        rmSync(dir, { recursive: true, force: true });
    }
});
