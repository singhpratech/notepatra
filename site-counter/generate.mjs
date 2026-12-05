#!/usr/bin/env node
// Writes the counter files that the owner uploads to the site-stats
// pre-release (see README.md). Every file is a few lines of plain text, so a
// page view costs GitHub almost nothing and anyone who opens one learns what
// it is.
//
//   node site-counter/generate.mjs           # (re)write site-counter/assets/
//   node site-counter/generate.mjs --check   # exit 1 if assets/ is stale

import { mkdirSync, readFileSync, readdirSync, writeFileSync } from 'node:fs';
import { dirname, join } from 'node:path';
import { fileURLToPath } from 'node:url';
import { CONTROL, REPO, allCounters, assetName } from './counters.mjs';

const here = dirname(fileURLToPath(import.meta.url));
export const ASSET_DIR = join(here, 'assets');
const ABOUT = `https://github.com/${REPO}/tree/main/site-counter`;

export function fileBody(counter) {
    if (counter === CONTROL) {
        return `Notepatra website counter: control file.\n` +
            `No page asks for this file, so its download count measures\n` +
            `automated downloads only. Not software. ${ABOUT}\n`;
    }
    return `Notepatra website counter: ${counter}.\n` +
        `Not software. notepatra.org asks for this file once per matching\n` +
        `page view; only GitHub's public total is read. ${ABOUT}\n`;
}

export function expectedFiles() {
    const m = new Map();
    for (const c of allCounters()) m.set(assetName(c), fileBody(c));
    return m;
}

function main() {
    const check = process.argv.includes('--check');
    const want = expectedFiles();
    let have = [];
    try { have = readdirSync(ASSET_DIR); } catch { /* none yet */ }
    if (check) {
        const problems = [];
        for (const [name, body] of want) {
            let cur = null;
            try { cur = readFileSync(join(ASSET_DIR, name), 'utf8'); } catch { /* missing */ }
            if (cur !== body) problems.push(cur === null ? `missing ${name}` : `stale ${name}`);
        }
        for (const name of have) if (!want.has(name)) problems.push(`unexpected ${name}`);
        if (problems.length) {
            console.error('site-counter/assets is out of date:\n  ' + problems.join('\n  ') +
                '\nRun: node site-counter/generate.mjs');
            process.exit(1);
        }
        console.log(`site-counter/assets: ${want.size} counter files up to date`);
        return;
    }
    mkdirSync(ASSET_DIR, { recursive: true });
    for (const [name, body] of want) writeFileSync(join(ASSET_DIR, name), body);
    console.log(`wrote ${want.size} counter files to ${ASSET_DIR}`);
}

if (process.argv[1] && fileURLToPath(import.meta.url) === process.argv[1]) main();
