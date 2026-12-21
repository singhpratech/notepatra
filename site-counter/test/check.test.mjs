// Red states of scripts/site-counter-check.sh, run against a scratch copy of
// the files it reads. The real tree is never modified.
import { test } from 'node:test';
import assert from 'node:assert/strict';
import { spawnSync } from 'node:child_process';
import { cpSync, mkdtempSync, mkdirSync, readFileSync, readdirSync, rmSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import { BASE } from '../counters.mjs';
import { ROOT, switchedOn } from './harness.mjs';

const CHECK = join(ROOT, 'scripts', 'site-counter-check.sh');
const README = readFileSync(join(ROOT, 'site-counter', 'README.md'), 'utf8');

function scratch() {
    const dir = mkdtempSync(join(tmpdir(), 'site-counter-check-'));
    cpSync(join(ROOT, 'docs'), join(dir, 'docs'), { recursive: true, filter: (p) => !/\.(png|gif|ico|txt)$/.test(p) || p.endsWith('llms.txt') });
    mkdirSync(join(dir, '.github', 'workflows'), { recursive: true });
    for (const f of readdirSync(join(ROOT, '.github', 'workflows'))) {
        cpSync(join(ROOT, '.github', 'workflows', f), join(dir, '.github', 'workflows', f));
    }
    for (const f of ['README.md', 'SECURITY.md', 'CMakeLists.txt', 'build.sh']) cpSync(join(ROOT, f), join(dir, f));
    return dir;
}
const edit = (dir, rel, fn) => writeFileSync(join(dir, rel), fn(readFileSync(join(dir, rel), 'utf8')));
const check = (dir) => spawnSync('bash', [CHECK, dir], { encoding: 'utf8' });

// The README's paste blocks, exactly as an owner would copy them.
function pasteBlock(name) {
    const m = README.match(new RegExp('<!-- paste:' + name + ' -->\\n```html\\n([\\s\\S]*?)\\n```'));
    assert.ok(m, 'README paste block missing: ' + name);
    return m[1];
}

// docs/*.html plus the translated pages in docs/<lang>/, as repo-relative paths.
function htmlPages(dir) {
    const docs = join(dir, 'docs');
    const out = readdirSync(docs).filter((x) => x.endsWith('.html')).map((x) => 'docs/' + x);
    for (const d of readdirSync(docs, { withFileTypes: true })) {
        if (d.isDirectory()) for (const x of readdirSync(join(docs, d.name))) if (x.endsWith('.html')) out.push('docs/' + d.name + '/' + x);
    }
    return out;
}

// Everything the README's switch-on steps change in docs/.
function switchOn(dir, { csp = true, wording = true } = {}) {
    writeFileSync(join(dir, 'docs', 'site-counter.js'), switchedOn(readFileSync(join(dir, 'docs', 'site-counter.js'), 'utf8')));
    if (csp) {
        for (const f of htmlPages(dir)) {
            edit(dir, f, (s) => s.replace(/connect-src 'self' https:\/\/api\.github\.com;/, `connect-src 'self' https://api.github.com ${BASE};`));
        }
    }
    if (wording) {
        edit(dir, 'docs/index.html', (s) => s.replace(/ {12}<div class="feature-card" id="website-privacy" data-site-counter="off">[\s\S]*?<\/div>\n/, pasteBlock('index') + '\n'));
        edit(dir, 'docs/docs.html', (s) => s.replace(/ {2}<p data-site-counter="off">.*<\/p>\n/, pasteBlock('docs') + '\n'));
        // Translated home pages carry the same card, translated (the test pastes the English block).
        for (const f of htmlPages(dir).filter((x) => /^docs\/[^/]+\/index\.html$/.test(x))) {
            edit(dir, f, (s) => s.replace(/ {12}<div class="feature-card" id="website-privacy" data-site-counter="off">[\s\S]*?<\/div>\n/, pasteBlock('index') + '\n'));
        }
    }
}

function expect(dir, pass, pattern) {
    const r = check(dir);
    rmSync(dir, { recursive: true, force: true });
    assert.equal(r.status === 0, pass, r.stdout + r.stderr);
    if (pattern) assert.match(r.stdout, pattern);
}

test('the shipped tree passes (off state)', () => expect(scratch(), true, /state: OFF/));

test('switched on the documented way passes', () => {
    const dir = scratch();
    switchOn(dir);
    expect(dir, true, /state: ON/);
});

test('red: switched on but a page CSP does not allow the counter', () => {
    const dir = scratch();
    switchOn(dir);
    edit(dir, 'docs/mcp.html', (s) => s.replace(' ' + BASE, ''));
    expect(dir, false, /✗ docs\/mcp\.html CSP connect-src must allow/);
});

test('red: switched on without changing any CSP', () => {
    const dir = scratch();
    switchOn(dir, { csp: false });
    expect(dir, false, /CSP connect-src must allow/);
});

test('red: switched on but the privacy wording still says off', () => {
    const dir = scratch();
    switchOn(dir, { wording: false });
    expect(dir, false, /on-state privacy answer/);
});

test('red: off but a page already claims it is on', () => {
    const dir = scratch();
    edit(dir, 'docs/docs.html', (s) => s.replace(/ {2}<p data-site-counter="off">.*<\/p>\n/, pasteBlock('docs') + '\n'));
    expect(dir, false, /claims the counter is on|off-state privacy answer/);
});

test('red: BASE pointing anywhere other than the site-stats prefix', () => {
    const dir = scratch();
    switchOn(dir);
    edit(dir, 'docs/site-counter.js', (s) => s.replace(BASE, 'https://example.com/c/'));
    expect(dir, false, /BASE must be exactly/);
});

test('red: a page without the include', () => {
    const dir = scratch();
    edit(dir, 'docs/enterprise.html', (s) => s.replace('<script src="/site-counter.js" defer></script>\n', ''));
    expect(dir, false, /✗ docs\/enterprise\.html includes the counter script once/);
});

test('red: the include twice on a page', () => {
    const dir = scratch();
    edit(dir, 'docs/404.html', (s) => s.replace('</body>', '<script src="/site-counter.js" defer></script>\n</body>'));
    expect(dir, false, /found 2/);
});

test('red: an unscoped "no analytics" line comes back', () => {
    const dir = scratch();
    edit(dir, 'docs/index.html', (s) => s.replace('The app has no telemetry and no tracking. Just a binary.', 'No telemetry. No tracking. Just a binary.'));
    expect(dir, false, /unscoped privacy line is back/);
});

test('red: the website download total stops skipping the stats release', () => {
    const dir = scratch();
    edit(dir, 'docs/index.html', (s) => s.replace("if (rel.tag_name === 'site-stats') continue;", ''));
    expect(dir, false, /must skip the site-stats release/);
});

test('red: the workflow gains a write outside site-stats-data, a wider token, or an unpinned action', () => {
    const cases = [
        (s) => s.replace('push -q origin HEAD:refs/heads/site-stats-data', 'push -q --force origin HEAD:refs/heads/site-stats-data'),
        (s) => s + '      - run: gh release upload site-stats x.txt\n',
        (s) => s + '      - run: git push origin HEAD:refs/heads/main\n',
        (s) => s + '      - run: curl -sL https://github.com/singhpratech/notepatra/releases/download/site-stats/page-index.txt\n',
        (s) => s.replace('  contents: write', '  contents: write\n  issues: write'),
        (s) => s.replace(/actions\/checkout@[0-9a-f]{40}/, 'actions/checkout@v6'),
    ];
    for (const fn of cases) {
        const dir = scratch();
        edit(dir, '.github/workflows/site-stats.yml', fn);
        expect(dir, false);
    }
});

test('red: the app build starts picking up site-counter/', () => {
    const dir = scratch();
    edit(dir, 'CMakeLists.txt', (s) => s + '\n# file(GLOB x site-counter/*)\n');
    expect(dir, false, /out of the app build/);
});
