import { test } from 'node:test';
import assert from 'node:assert/strict';
import { readdirSync, readFileSync } from 'node:fs';
import { join } from 'node:path';
import { PAGES, TAG, allCounters, assetName } from '../counters.mjs';
import { ASSET_DIR, expectedFiles } from '../generate.mjs';
import { ROOT } from './harness.mjs';

test('one page counter per docs/*.html page (404.html is "notfound")', () => {
    const pages = readdirSync(join(ROOT, 'docs')).filter((f) => f.endsWith('.html'))
        .map((f) => (f === '404.html' ? 'notfound' : f.replace(/\.html$/, ''))).sort();
    assert.deepEqual([...PAGES].sort(), pages);
});

test('committed counter files match the generator exactly', () => {
    const want = expectedFiles();
    const have = readdirSync(ASSET_DIR).sort();
    assert.deepEqual(have, [...want.keys()].sort());
    for (const [name, body] of want) {
        assert.equal(readFileSync(join(ASSET_DIR, name), 'utf8'), body, name);
        assert.ok(Buffer.byteLength(body) < 300, name + ' should stay tiny');
    }
});

test('counter file names cannot be mistaken for downloads by the website download total', () => {
    // docs/index.html sums download_count over every release's assets that
    // look like installers. Read its actual filter and prove no counter file
    // passes it, and that the loop skips the site-stats release outright.
    const html = readFileSync(join(ROOT, 'docs', 'index.html'), 'utf8');
    const m = html.match(/const isPrimaryAsset = \(name\) => \{([\s\S]*?)\n\s*\};/);
    assert.ok(m, 'isPrimaryAsset not found in docs/index.html');
    const isPrimaryAsset = new Function('name', m[1]);
    for (const c of allCounters()) assert.equal(isPrimaryAsset(assetName(c)), false, assetName(c));
    assert.ok(isPrimaryAsset('notepatra-0.1.136.msi'), 'sanity: the filter still recognises a real installer');
    assert.match(html, new RegExp(`rel\\.tag_name === '${TAG}'\\) continue;`));
});

test('the stats tag cannot trigger the release build or match version-tag rules', () => {
    assert.doesNotMatch(TAG, /^v/, 'build.yml builds and publishes on tags v*');
    assert.doesNotMatch(TAG, /\d+\.\d+/, 'version-sorting tools must not read it as a version');
    const build = readFileSync(join(ROOT, '.github', 'workflows', 'build.yml'), 'utf8');
    assert.match(build, /tags: \['v\*'\]/);
});
