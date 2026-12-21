# Website visit counter

notepatra.org can count its own visits using nothing but GitHub, which already
hosts the site: each page view asks GitHub for a few tiny files on one
pre-release, and once a day a workflow reads GitHub's public download total
for each file. No other server, account, cookie or browser storage is
involved.

**State as shipped: OFF.** `docs/site-counter.js` has an empty `BASE`, so it
returns before doing anything: no request, no listener. The `site-stats`
release does not exist, so the daily workflow finds nothing and stays green.

This folder is not part of the app build. Nothing in CMake, `build.sh`, the
build/quality/CodeQL workflows or the release scripts reads it;
`scripts/site-counter-check.sh` fails if that changes.

| File | What |
|---|---|
| `../docs/site-counter.js` | The page script (included once on every `docs/*.html` and `docs/<lang>/*.html` page) |
| `counters.mjs` | The fixed allow-list of counter names (single source of truth) |
| `generate.mjs`, `assets/` | Generator and the 31 counter files to upload |
| `release-notes.md` | Body text for the `site-stats` pre-release |
| `collect.mjs` | Daily collector: deltas, CSV, job summary, dashboard |
| `../.github/workflows/site-stats.yml` | Runs the collector once a day |
| `../scripts/site-counter-check.sh` | Gate: on/off state, CSP, wording, workflow limits |
| `test/` | `node --test site-counter/test/*.test.mjs` (Node 22 built-in runner, no dependencies) |

## What is counted

Per page view (only on `notepatra.org` itself, only after the page has
loaded, and only if the page is actually shown, not prerendered):

- **Page**: one of `index`, `docs`, `mcp`, `enterprise`, `languages`,
  `notfound` (the 404 page). Derived from the path; the translated copies
  (`/hi/`, `/hi/languages.html`, ...) count as `index` and `languages`. A test
  fails if a page is added to `docs/` without a counter.
- **Referring-site class**: decided in the browser from the host of
  `document.referrer` against a fixed list: `direct` (no referrer),
  `internal` (another notepatra.org page), `search`, `hackernews`, `reddit`,
  `github`, `lobsters`, `x`, `mastodon`, `youtube`, `other`. The host itself
  never leaves the browser.
- **Screen class**: `phone` (viewport under 600 px), `tablet` (under 1024 px),
  `desktop`. From the viewport width, not the user-agent string, so a narrow
  desktop window counts as a phone.

Per click on a download button: one of `standard`, `local-ai`, `linux-x64`,
`linux-arm64`, `macos`, `windows` (the `data-dl` buttons on the home page),
`copy-linux`, `copy-macos`, `copy-windows` (the install-command Copy buttons),
or `other` (any other link to `releases/latest` or `releases/download`).

Plus **`control`**: no page ever asks for it. Every release asset gets some
downloads from crawlers and mirrors; the control file's daily count measures
that background, and the reported numbers subtract it (never going below 0)
and are labelled as estimates.

## What is not counted, and what this cannot do

- **No unique visitors.** A reload or a second page counts again. There is no
  identifier of any kind, so repeat visits cannot be told apart.
- **No joins.** Page, referrer class and screen class are three separate
  totals. "Visits to docs.html from Hacker News" does not exist in the data.
- **No countries, no times of day.** Only daily totals (the workflow runs
  once a day).
- **No full referrers, no paths beyond the page list, no free text.** The
  script can only ask for names in `counters.mjs` (a test proves it).
- **Inflation:** crawlers that fetch release assets add to every file; the
  control subtraction is an estimate that assumes they fetch every file
  about equally. Anyone can also inflate a counter on purpose (see below).
- **Undercount:** visitors whose blockers block github.com requests on other
  sites, visitors with Global Privacy Control or Do Not Track on (by design),
  JavaScript off, and pages closed before `load`.
- **Download clicks are clicks, not downloads.** The buttons open the GitHub
  release page; the real installer counts are GitHub's own (the home page
  already shows those).

## How the request is made, and what we verified

The page calls

```js
fetch(BASE + name + '.txt', { mode: 'no-cors', cache: 'no-store', credentials: 'omit',
                              referrerPolicy: 'no-referrer', keepalive: true })
```

with `BASE = https://github.com/singhpratech/notepatra/releases/download/site-stats/`.
The request carries no cookies (`credentials: 'omit'`) and no `Referer`
(`no-referrer`); GitHub sees what any web host sees for a request: the
address and the browser's user-agent string. We only ever read GitHub's
per-file totals through the API, so we never see either.

Verified on 2026-12-05 with three requests to one 96-byte cosign `.sig`
file on the old v0.1.2 release (its count went from 1 to 3; it had been 1
for months):

- `https://github.com/<repo>/releases/download/<tag>/<file>` answers
  `302` with `cache-control: no-cache`, no `Access-Control-Allow-Origin`,
  an empty body, and `Location: https://release-assets.githubusercontent.com/...`
  (a signed URL). `no-cache` plus `cache: 'no-store'` means a browser or
  proxy does not hide repeat views.
- A `HEAD` did not count. Each of two browser-shaped `GET`s
  (`Sec-Fetch-Site: cross-site`, `Sec-Fetch-Mode: no-cors`, no cookie, no
  `Referer`) of the github.com URL **without following the redirect** raised
  `download_count` by one; the API showed it after 1 to 6 minutes. So the
  count is taken at the github.com redirect; the file itself never has to
  be downloaded.
- Headless Chrome (local test server, no GitHub involved): with
  `mode: 'no-cors'` and `keepalive: true` the first request is sent and the
  redirect is **not** followed (the promise rejects, which the script
  ignores). Without `keepalive`, Chrome follows the redirect. `redirect:
  'manual'` is rejected outright with `no-cors`, before anything is sent, so
  the script does not use it. No cookie and no `Referer` reached the server.
- Therefore the pages' CSP needs exactly one new source, in `connect-src`:
  `https://github.com/singhpratech/notepatra/releases/download/site-stats/`.
  Do **not** add `release-assets.githubusercontent.com`: leaving it out means
  a browser that tries to follow the redirect is stopped by CSP before the
  second request, so each view is one request to github.com in every browser.

Not verified (would need the release to exist and real browsers):
Firefox/Safari behaviour of `keepalive` + `no-cors` redirects (the CSP rule
above makes it one request either way), whether GitHub ever deduplicates
repeat downloads from one address or ignores some user agents, and whether
the count lag stays at minutes under load.

## Can the stats release be picked up as a real release?

| Consumer | How it picks a release | site-stats risk |
|---|---|---|
| App update check (`src/mainwindow.cpp`) | `GET /releases/latest` | None: "latest" is "the most recent non-prerelease, non-draft release" and "drafts and prereleases cannot be set as latest" ([REST docs](https://docs.github.com/en/rest/releases/releases#get-the-latest-release)) |
| `docs/install.sh`, `docs/install.ps1` | `/releases/latest`, then `releases/download/$tag/` | None (same rule) |
| "Download" links on the site | `/releases/latest` | None (same rule) |
| Website download total (`docs/index.html`) | **lists every release** and sums installer-looking assets | Counter files are `.txt` (not matched by its filter) **and** the loop now skips `tag_name === 'site-stats'`; a test reads the live filter from `index.html` |
| `scripts/verify-download-sizes.sh`, `post-release-verify.sh` | `gh release view "v$VERSION"` | None |
| `scripts/release-check.sh` crates.io gate | `git describe --tags` | Hardened to `--match 'v[0-9]*'`; also the tag points at a commit on `site-stats-data`, which main never reaches |
| `build.yml` release build | `push: tags: ['v*']` | None: `site-stats` does not start with `v` |
| `install-canary.yml` | `release: published` | Runs once when the pre-release is created; it only diffs the served install scripts, harmless |
| Tag ruleset `refs/tags/v*` | pattern | Not matched |
| GitHub UI, release RSS, "Watch: Releases" | everything | The pre-release is visible on the Releases page and in the feed, and watchers get one notification when it is published. Its title and notes say it is not a download |

Do not ever untick "pre-release" on it: it would become "latest" if its
commit date is the newest, and then the updater and the install scripts
would see a release with no installers.

## GitHub's rules

GitHub's [Acceptable Use Policies](https://docs.github.com/en/site-policy/acceptable-use-policies/github-acceptable-use-policies)
forbid "inauthentic interactions", "rank abuse, such as automated starring or
following", and "using our servers for any form of excessive automated bulk
activity" or "to place undue burden on our servers through automated means";
section 9 lets GitHub "throttle your file hosting" for usage "significantly
excessive in relation to other users". Our reading:

- The counter files sit on their own release, labelled as counters, and are
  excluded from every download total we publish, so no real asset's count
  is inflated and nobody is misled about installs. That is why this is a
  separate release and not extra hits on real assets.
- Requests come from real visitors' browsers, one small request per counter
  per view, a few hundred bytes. At notepatra.org's traffic this is far
  below what any project with a popular release download sees.
- The policies have no rule on hosting a counter this way and no
  permission for it either. If GitHub objects, or traffic ever grows to the
  point where it could matter, switch it off (below). It is a judgement call
  the owner makes, not a documented allowance.

The daily workflow makes one API call per day with the built-in token
(limit 1,000 requests per hour per repository, [rate-limit docs](https://docs.github.com/en/rest/using-the-rest-api/rate-limits-for-the-rest-api)).

## Switch on (owner steps, in order)

1. **Check the files.** `node site-counter/generate.mjs --check` and
   `node --test site-counter/test/*.test.mjs`.
2. **Let the workflow write its branch.** The ruleset `main-check-restrict`
   applies to every branch (`~ALL`) and restricts creating and updating
   branches to bypass actors, so the workflow's push would be refused.
   Settings > Rules > Rulesets > main-check-restrict > Target branches >
   Add target > Exclude by pattern: `site-stats-data`. main stays protected.
3. **Create the data branch** (orphan, shares no history with main):
   ```bash
   git switch --orphan site-stats-data
   git rm -rq --cached . 2>/dev/null; git clean -fdq
   printf '# Notepatra website visit counts\n\nWritten by the Site stats workflow. See site-counter/README.md on main.\n' > README.md
   git add README.md && git commit -m "site stats: start"
   git push origin site-stats-data
   git switch main
   ```
   (Do this in a fresh clone or a worktree if your main checkout has work in
   progress.)
4. **Create the pre-release** on that branch, with the counter files:
   ```bash
   gh release create site-stats --target site-stats-data --prerelease --latest=false \
     --title "Website visit counter (not a download)" \
     --notes-file site-counter/release-notes.md site-counter/assets/*.txt
   gh api repos/singhpratech/notepatra/releases/latest --jq .tag_name   # must still be the v0.1.x release
   ```
5. **Run the workflow once**: `gh workflow run site-stats.yml`, then open the
   run: the summary shows the first reading (every row noted `first`).
6. **Switch the site on** in one PR:
   - `docs/site-counter.js`: `var BASE = 'https://github.com/singhpratech/notepatra/releases/download/site-stats/';`
   - every page with a CSP meta tag (`index.html`, `docs.html`, `mcp.html`,
     `languages.html` and both pages in every `docs/<lang>/` folder):
     append that same URL to `connect-src`, e.g.
     `connect-src 'self' https://api.github.com https://github.com/singhpratech/notepatra/releases/download/site-stats/;`
   - replace the two "off" privacy answers with the blocks below, and the
     translated card in each `docs/<lang>/index.html` (same `id`, same
     `data-site-counter` marker) with a translation of the "on" block.
   - `bash scripts/site-counter-check.sh` must pass (it fails on any of the
     three missing), then `bash scripts/stale-text-check.sh`.
   - Add a CHANGELOG line saying the website now counts visits.
7. After the deploy, open notepatra.org once and confirm in the browser's
   network panel: three requests to `github.com/.../site-stats/` (status
   shown as failed or opaque is expected), none to any other new host.

The workflow then runs daily at 03:23 UTC. In a public repository GitHub
disables scheduled workflows after 60 days without repository activity
([docs](https://docs.github.com/en/actions/managing-workflow-runs-and-deployments/managing-workflow-runs/disabling-and-enabling-a-workflow));
re-enable it from the Actions page if that happens.

## Switch off

- **Stop counting at once:** set `BASE` back to `''`, put the "off" answers
  back (they are in git history; the check fails until you do), remove the
  CSP source, deploy. The script then makes no request.
- **Stop collecting:** Actions > Site stats > ... > Disable workflow, or
  `gh workflow disable site-stats.yml`.
- **Remove everything:** `gh release delete site-stats --cleanup-tag` (the
  totals on GitHub go with it; the history stays on `site-stats-data`), then
  delete that branch if you want, and drop the ruleset exclusion.

## Reading the numbers

- Each workflow run's summary: page views (estimate) for the last 7/30/90
  days, the control background, and tables for pages, referring sites, screen
  sizes and download clicks.
- `site-stats-data` branch: `counts.csv` (one row per counter per day:
  `date,counter,total,delta,estimate,note`) and `dashboard.html` (open it in
  a browser; no scripts, no external files, light and dark). To work with
  the CSV in Notepatra's Data tools:
  `git fetch origin site-stats-data && git show origin/site-stats-data:counts.csv > counts.csv`.

**Everything on that branch, and every run summary, is public**, because the
repository is public. The numbers are aggregates with nothing personal in
them, but they are visible to anyone. The private alternative (not built):
keep the data in a separate private repository, give the workflow a
fine-grained personal access token limited to that repository with
Contents read/write, stored as an Actions secret, and push there instead;
job summaries would still be visible on this public repository, so the
summary step would have to be dropped too.

## Optional add-on, not built: GitHub's repository traffic

GitHub keeps 14 days of views, clones, top referrers and top paths for the
**github.com repository pages** (not for notepatra.org). The endpoints need
the fine-grained permission "Administration: read"
([permissions table](https://docs.github.com/en/rest/authentication/permissions-required-for-fine-grained-personal-access-tokens),
[traffic endpoints](https://docs.github.com/en/rest/metrics/traffic)), and
the workflow token cannot be given that permission (`administration` is not
among the `permissions:` scopes in the
[workflow syntax](https://docs.github.com/en/actions/reference/workflows-and-actions/workflow-syntax)).
Archiving it would need an owner-created token as a secret; off by default,
and not part of this change.

## What a hostile visitor can do

- **Inflate any counter**, as often as GitHub lets them: the URLs are public
  and GitHub counts anyone's request. There is no way to authenticate a
  browser without a server of our own. The numbers are therefore indicative,
  never evidence; a sudden spike on one counter with flat others is the
  signature of it.
- **Inflate the control file**, which pushes every estimate towards 0 for
  that day. The raw `delta` column is kept next to `estimate` for exactly
  this reason.
- **Not** write anything else: the only thing a request can change is one
  of 31 existing counts. No free text, paths or referrers are stored
  anywhere, so the data cannot be filled with junk or used to carry
  messages, and there is no endpoint of ours to attack.
- **Not** reach the repository: the workflow only reads release metadata
  through the API, never downloads a counter file, and can push only
  `site-stats-data` (fast-forward, no force; enforced by the check script).
  A malformed `counts.csv` stops the run instead of being guessed at.

## Cost

Nothing in money. "The use of standard GitHub-hosted runners is free ... in
public repositories" ([Actions billing](https://docs.github.com/en/billing/concepts/product-billing/github-actions)),
and GitHub publishes no charge or quota for release-asset downloads; the
only stated limit on this kind of use is the general "excessive use" clause
above. Each counted view costs GitHub one redirect with an empty body.

## Privacy answers to paste at switch-on

`scripts/site-counter-check.sh` requires these exact markers
(`data-site-counter="on"`) once `BASE` is set, and the "off" ones while it is
empty, so the site can never claim the wrong state.

Replace the `<div class="feature-card" id="website-privacy" data-site-counter="off">…</div>`
card in `docs/index.html` with:

<!-- paste:index -->
```html
            <div class="feature-card" id="website-privacy" data-site-counter="on">
                <h3>Does this website track me?</h3>
                <p>No, but it counts visits. Each page view asks GitHub, which hosts this site, for three tiny files (which page, what kind of site linked you here, phone, tablet or desktop), a download-button click asks for one more, and we read only GitHub's public total for each file: we never see your address, and the counter sets no cookies and stores nothing in your browser. Your browser sends none of these requests if Global Privacy Control or Do Not Track is on; the site loads no third-party scripts, and the Notepatra app itself sends no analytics.</p>
            </div>
```

Replace the `<p data-site-counter="off">…</p>` paragraph in `docs/docs.html`
with:

<!-- paste:docs -->
```html
  <p data-site-counter="on">No, but it counts visits. Each page view asks GitHub, which hosts this site, for three tiny files (which page, what kind of site linked you here, phone, tablet or desktop), a download-button click asks for one more, and we read only GitHub's public total for each file: we never see your address, and the counter sets no cookies and stores nothing in your browser. Your browser sends none of these requests if Global Privacy Control or Do Not Track is on; the site loads no third-party scripts, and the Notepatra app itself sends no analytics.</p>
```
