# MAINTAINING.md — Notepatra Maintainer Handbook

Written 2026-07-05 @ v0.1.114 (main @ fe35cf7). This is the institutional-knowledge document for any maintainer (human or AI) picking up this repo cold. `AGENTS.md` covers build/style basics; this file covers everything that will actually bite you. Read both before your first change.

---

## 1. What this is

**Notepatra** — a native Qt5/QScintilla C++17 text editor for Linux/Windows/macOS (Notepad++-class), with a Rust static-library core (`rust-core/`, FFI: file I/O, search, Myers diff, formatting) and a local-AI assistant (Ollama-first; Chat/Compose/Agent coding modes + a Data-analyst mode on DuckDB + Vega charts + a diagram DSL + Noter notes system).

- **Flavors:** Lite (default, small) and Full (DuckDB, optionally WebEngine). SSOT for the name: `src/build_flavor.h` (`NOTEPATRA_FLAVOR_NAME`). Detect "Full" via `NOTEPATRA_HAVE_DUCKDB` (|| `WITH_WEBENGINE`) — **never** WebEngine alone (macOS Full has DuckDB but no WebEngine). Keep `setApplicationName("Notepatra")` untouched (config paths depend on it); flavor goes on `setApplicationDisplayName`.
- **Standing product rule — bare binary stays small.** Heavy features (WebEngine, Poppler, embedding models, LSP servers) ship as optional plugins or runtime downloads, never bundled into Lite. DuckDB-extension pattern is the model. A stub fallback is fine if the upgrade prompt is one click.
- **Binary is intentionally NOT stripped** (decided 2026-05-16): DWARF kept so user crash reports symbolicate. Don't "optimize" this away.
- Website = `docs/` (GitHub Pages). Installers/packaging = `installers/`, `scripts/`.

## 2. Layout

| Path | What |
|---|---|
| `src/` | Qt app, paired `.h`/`.cpp`. Big ones: `mainwindow.cpp`, `editor.cpp`, `aipanel.cpp` (~7.7k lines), `ai_tools.cpp` |
| `src/ai_*` , `edit_plan.*`, `agent_repeat_guard.h` | AI assistant: context SSOT, tools, system prompts, edit-plan review UI, write-approval gate |
| `csvanalyst.*`, `duckdb_client.*`, `dbconnections.*`, `dbtree.*`, `chart_*`, `src/charts/` | Data-analyst stack |
| `src/diagram/` | Diagram DSL (NPD) |
| `rust-core/` | Rust 2021 static lib via FFI (diff via `similar` crate, search, file I/O) |
| `test_*.cpp` (repo root) | Regression tests — must be registered in `CMakeLists.txt` to count (see §4 phantom-test warning) |
| `eval/` | Model eval harnesses (coding-model + data-analyst). **Git-excluded via `.git/info/exclude`** — exists on one machine only |
| `docs/` | Website + install scripts (`install.sh`, `uninstall.sh`, `install.ps1`, `uninstall.ps1`). These are the only copies: notepatra.org serves them from here, and `stale-text-check.sh` fails on a copy anywhere else (a stale root `install.sh` once kept a fixed bug alive) |
| `scripts/` | Release gates (see §5) |
| `planning/` | `next_phase_plan.md` incl. the 20-rule anti-digression playbook |

## 3. Build & test

```bash
./build.sh                 # normal local build
./build.sh --tests         # full regression suite
# manual: cargo build --release in rust-core/, then cmake with -DBUILD_TESTING=ON,
# target notepatra_all_tests, then QT_QPA_PLATFORM=offscreen ctest --output-on-failure
```

- `notepatra_all_tests` is the meta-target that builds every test binary — use it; building tests one-by-one is how releases broke pre-v0.1.57.
- ctest has a **global 600s TIMEOUT net** — `enable_testing()` alone gives NO default timeout; a hung test = a CI job stuck for hours. Keep the net when adding tests; a "stuck 3 hours" CI job means a hung test, and the orphan-kill log line names it.
- Local Rust toolchain lags CI: run `rustup update` before pushing `rust-core/` changes — CI clippy runs latest stable with `-D warnings` and new lints will red the build.

## 4. Testing discipline (hard-won rules)

1. **Full suite before every release, no exceptions.** Build ALL targets + full ctest + `stale-text-check.sh` + `release-check.sh` + offscreen smoke — not just the test for what you changed. Reason about blast radius first. (User hard rule.)
2. **Unit tests are not UI verification.** For ANY signal/slot/state-machine/dock/menu change, run the actual binary or write an integration test that drives the changed path. Never tell the user "reopen and try X" — QA is the maintainer's job. (Burned v0.1.67/v0.1.68.)
3. **Red-state verify regression tests:** revert just the fix and require a FAST clean FAIL (a hang is not a red). Give tests answering unexpected message boxes a clicker helper; set a ctest TIMEOUT.
4. **Phantom-test warning (found 2026-07-05):** a `test_*.cpp` on disk proves nothing. `test_db_readonly_gate.cpp` sat at repo root, git-excluded, in no CMake target, calling a function that doesn't exist — while its comments described the bypasses it "fixed". Before trusting any test: `ctest -N | grep <name>`, confirm the function it calls exists, then red-state verify. Also `cat .git/info/exclude` when auditing — locally hidden files are a review blind spot.
5. **Offscreen platform traps:**
   - **Windows offscreen: ANY QMessageBox (even non-modal `show()`) SIGSEGVs.** Guard test sections that *trigger* app notice boxes; `setvbuf` unbuffered stdout so you can see where it died.
   - **macOS offscreen: file-watcher prompts wedge modal drives** — skip watcher-modal sections there.
   - Gate every `exec()` in a window with the modal-gate pattern (`qScopeGuard`); clear the gate AFTER post-modal mutations; re-resolve indices after nested event loops.
6. **AI-backend tests must be offline-tolerant:** CI has no Ollama/cloud. Assert the UI contract (accept the "(no models)" placeholder), never backend results. (Cost v0.1.97 its first build.)
7. **Adversarially re-verify FIXES, not just original code.** A fix can introduce a worse bug (v0.1.111: a render guard briefly killed the entire Agent write-gate). For async/UI-teardown fixes, trace the full end-to-end path and enumerate every caller of the touched hot-path function. Run a fan-out adversarial review over any parser/grammar/DSL change before shipping — unit tests + eyeballing miss regressions (proved on v0.1.104 NPD).
8. **Perf fixes get a `QElapsedTimer` ceiling test** — correctness tests pass both the broken and fixed versions.
9. **Tests never check for updates.** `MainWindow` starts a silent update check 3 s after construction, and many tests build a real window and run longer than that. They used to call GitHub mid-run, and on a branch older than the newest release a modal "A new version of Notepatra is available" box failed or hung them (it only showed up after a release was published, and passed with the network cut). The startup check is skipped when `NOTEPATRA_NO_UPDATE_CHECK` is set to anything but empty or `0` (`src/update_check_policy.h`; Help > Check for Updates ignores it). The last block of `CMakeLists.txt` appends `NOTEPATRA_NO_UPDATE_CHECK=1` to every registered test's ENVIRONMENT, so a new test is covered without doing anything; keep that block after every `add_test`/`set_tests_properties(... ENVIRONMENT ...)`, since a later plain `ENVIRONMENT` set would overwrite it. `test_startup_update_check` fails if any registered test lacks the variable. Running a test binary by hand outside ctest does not set it.

## 5. Release process

Flow (the `np-release` skill orchestrates this): bump `CMakeLists.txt` VERSION **and `notepatra-mcp/Cargo.toml`** → `release_notes/vX.md` → append `CHANGELOG.md` → `scripts/release-check.sh` → PII sweep → commit → tag → push → watch CI → verify GitHub Release assets + Pages → **`cd notepatra-mcp && cargo publish`**.

Gates in `scripts/` (release-check.sh calls most): `stale-text-check.sh` (canonical counts, capability claims, installer filenames), `verify-download-sizes.sh` (published bytes vs docs claims), `test-install-selection.sh` (runs the real `docs/install.sh` offline with stub `curl`/`uname`, plus stub `hdiutil`/`ditto`/`codesign`/`spctl`/`xattr` for the macOS cases: lite/full artifact pick, Linux Full layout in `~/.local/opt/notepatra`, failure exits, macOS signature handling), `post-release-verify.sh`, `bump_version.sh`, `smoke-multiprocess.sh`.

**Meta-rule: memory must be a gate, not a post-it.** Any "remember to check X every release" where X is mechanical (grep/count/hash/version match) gets promoted into `release-check.sh`/CI immediately. Several past releases shipped stale claims while the reminder existed only as a note.

Per-release non-gated work that still needs doing:
- **Version sweep:** grep `docs/` + `README.md` + `guide/` for stale `v0.1.X` strings (JSON-LD `softwareVersion`, "as of v0.1.X", aspirational claims). Case trap: "As of" ≠ "as of". Rewrite the README "What's new in vX" box from the new release notes; stale-text-check fails until it names the current version.
- **Factual audit:** download sizes, test counts, architecture claims, cross-page disagreement, example model names. Spawn a checker agent; fix in one commit.
- **Website policy:** `docs/index.html` keeps FULL details only for the latest release card; older releases collapse to one-line link rows.
- **Don't churn-ship:** one-click-bypassable friction is not a same-day patch trigger. Same-day patches are for hard crashes, broken features, security regressions, wrong artifacts only.

CI traps:
- **Pin `build-windows` to `windows-2025`.** `windows-latest`→VS2026 dropped `stdext::make_checked_array_iterator`; every Qt 5.15.2 QList TU fails and the release job silently *skips* → zero artifacts. After any tag push confirm the release job = success, not skipped.
- **macOS verifies the .app bundle binary** (`Notepatra.app/Contents/MacOS/Notepatra`), not `./notepatra`; rewrite the MAIN binary's libduckdb ref to `@rpath` before final codesign.
- **A Homebrew dependency can grow a new transitive dylib between two builds, and macdeployqt will not bundle it.** v0.1.131: Homebrew freetype started linking brotli; macdeployqt copied `libbrotlidec` but does not follow the `@rpath` deps of non-Qt dylibs, so `@rpath/libbrotlicommon.1.dylib` was missing and both DMGs died with `Could not load the Qt platform plugin "cocoa"`. Same class, older: `libwebp*` → `@rpath/libsharpyuv.0.dylib`, and `libssl` → a `/opt/homebrew/Cellar/...` libcrypto path that a `-change "$OPENSSL_PREFIX/..."` never matched (`install_name_tool -change` is a silent no-op on a mismatch). CI missed it because `--version` never loads a platform plugin and the old audit only grepped for `/opt/homebrew|/usr/local`. The gate is `scripts/macos-bundle-closure.sh`: in both DMG steps it reports, then bundles + rewrites + ad-hoc re-signs, then strictly checks the signed bundle and the DMG-staged copy (every dep must be a system path or a file inside the bundle). `scripts/macos-launch-smoke.sh` then launches each bundle on the real cocoa platform. `scripts/test-macos-bundle-closure.sh` is the Linux-runnable self-test (in release-check.sh and the macOS job). Never add `|| true` / `2>/dev/null` to a bundle step: a checker that cannot run must fail.
- **Every shipped Linux and Windows package is started in CI too (v0.1.133).** `scripts/linux-launch-smoke.sh <binary|AppImage> 8` runs `ldd` over the package (fails on `not found` and on any lib resolved outside the package and `/lib*`/`/usr/lib*`: the Full binary's build-tree RUNPATH would otherwise hide a tarball missing `libduckdb.so`), then starts the real xcb GUI on a private Xvfb with isolated HOME/XDG and fails on early exit, crash, or a plugin/loader error. build.yml calls it on the Lite and Full tarballs (packed as the release job packs them), both `.deb`s apt-installed with `--no-install-recommends` in a clean `ubuntu:24.04` container (the runner has every Qt package; the container is what caught `libqt5svg5` missing from Depends), the `.rpm` extracted with `rpm2cpio` (does not prove Fedora `Requires`), and the x64 AppImage via `--appimage-extract-and-run`; x64 and arm64. `scripts/windows-launch-smoke.ps1` does the same for both extracted portable zips; `scripts/windows-msi-smoke.ps1` (v0.1.137) installs the Lite, Full and Local AI MSIs with `msiexec /qn`, checks files, version, shortcut, ProgId, context-menu verb and PATH, launch-smokes the installed exe, uninstalls and checks everything is gone (NSIS setups not launched). The MSIs are built by `scripts/windows-build-msi.ps1` with no `continue-on-error`: v0.1.136 published two MSIs from a `light.exe` run that had failed ICE30. `scripts/test-linux-launch-smoke.sh` is the self-test (release-check.sh + the x64 job). Defaults writes and HKCU writes for the update check happen only when `CI=true`: neither is isolated by a HOME/APPDATA override.
- **GitHub push protection** rejects anything key-shaped (`sk-…`, `ghp_…`) even all-zero fakes — build key-shaped test literals from concatenated fragments. Recovery: `reset --soft`, fix, re-commit, move tag.
- `Closes #N` in a direct push does NOT close issues — only PR merges do; follow up with `gh issue close N`.
- Install scripts **hard-fail** verification when the SHA/sig source is unreachable (Tier 1). Every new security check gets classified into exactly one tier first: hard-fail / soft-warn / skip-when-tool-missing.
- **crates.io is a distribution surface and nobody was watching it.** `notepatra-mcp` 0.1.118/0.1.119 were published by hand on 2026-07-18, then the channel rotted for eight releases — `cargo install notepatra-mcp` served 0.1.119, the one release whose Windows named-pipe transport deadlocked on every verb and had never completed a tool call. `release-check.sh` now hard-fails when crates.io's `max_version` is not the previous tag (soft-warn when the registry is unreachable). Publishing is still manual and happens AFTER the tag; the gate catches the omission on the next release, not the current one.

### macOS signing and notarization

Written 2026-12-05, prepared on branch `macos-notarize` and not yet run on a Mac. Apple facts below come from Apple's pages fetched that day: *Creating distribution-signed code for macOS*, *Packaging Mac software for distribution*, *Customizing the notarization workflow*, *Resolving common notarization issues*, *Hardened Runtime* and its entitlement pages (including *Apple Events Entitlement*), *NSAppleEventsUsageDescription*, *Create Developer ID certificates* (Account help), *Developer ID* support page, *Developer ID Intermediate Certificate Updates*, *Creating API Keys for App Store Connect API*, the App Store Connect API help page, TN3147, TN3127 (*Inside Code Signing: Requirements*), and the `codesign` display code `src/cs_dump.cpp` in Apple's open-source `security_systemkeychain` (tag `security_systemkeychain-55202`). GitHub facts come from *Events that trigger workflows* (workflow_dispatch), fetched the same day.

**What CI does.** `build-macos-arm` runs `scripts/macos-sign-notarize.sh mode` once. It looks at the event and at whether the five secrets below are set (never their values), and prints one line saying which mode runs and why:

| Event | Secrets set | Mode | What happens |
|---|---|---|---|
| `pull_request`, push to `main`, anything else | any | `ad-hoc` | Exactly the pre-existing flow: ad-hoc signed DMGs, not notarized. With all five secrets present the log says they were not used and why; with 1 to 4 it adds a warning. A PR never submits anything to the notary service or touches the certificate. |
| `v*` tag push, or manual `workflow_dispatch` | none | `ad-hoc` | The same (forks, and this repo until the secrets exist). |
| `v*` tag push | all five | `developer-id`, strict | Both `.app`s re-signed inside-out with the Developer ID (hardened runtime, secure timestamp, no `--deep`), DMGs rebuilt, signed, notarized, stapled; MCP sidecar binaries signed and notarized in a zip. Any signing, notarization or stapling failure fails the job, so the release job never runs. |
| manual `workflow_dispatch` | all five | `developer-id`, strict | The same, as a rehearsal: everything is built, signed, notarized and verified, but the release job does not run (it requires a push event). |
| `v*` tag push or manual run | 2 to 4 of 5 | error | The job fails and names the missing secrets. |

Then `verify` checks the DMGs and sidecar binaries that are about to be uploaded: ad-hoc app in `ad-hoc` mode; Developer ID authority, Team ID, timestamp and hardened runtime in `developer-id` mode; and, whenever `developer-id` runs, a valid stapled ticket plus Gatekeeper's "Notarized Developer ID" verdict. A build that falls back to ad-hoc while the secrets are set fails there. Stapling changes the DMG bytes; SHA256SUMS, cosign and `verify-download-sizes.sh` all run later in the release job on the uploaded files, so they see the stapled DMG. Optional repo variable `MACOS_REQUIRE_NOTARIZATION=true` makes a tag build without the secrets fail too: set it in the release that switches the docs to "notarized". `scripts/test-macos-sign-notarize.sh` is the stubbed self-test (in `release-check.sh` and in the macOS job). `docs/install.sh` decides with a requirement check, never with `codesign -d` text: `codesign --verify --deep --strict -R '=anchor apple generic and certificate 1[field.1.2.840.113635.100.6.2.6] exists and certificate leaf[field.1.2.840.113635.100.6.1.13] exists'` (Apple's generic Developer ID requirement from TN3127, no Team ID). Pass: the app is left exactly as shipped, no xattr changes, no re-sign, whatever `spctl` says (an offline Mac cannot fetch the ticket; Gatekeeper decides at launch). Fail, but `codesign -d -r-` shows the Developer ID Application OID `1.2.840.113635.100.6.1.13` in the designated requirement: the seal is broken after a SHA-256-verified download, so the copy is damaged or was modified; the script removes it and exits 1 rather than launder it with an ad-hoc signature. Anything else (ad-hoc, unsigned): the old strip-and-re-sign path. The first version grepped `codesign -dv` output for `Authority=`, which codesign prints only from `-dvv` up (`cs_dump.cpp`: `note(2, "Authority=%s")`), so it never matched; `test-install-selection.sh` now models that verbosity rule and goes red on the old code.

**Signing rehearsal (every macOS build, every mode).** Before each "Developer ID sign" step, `macos-sign-notarize.sh rehearse` copies the `.app` to a temp folder and runs the same inside-out signing function on the copy with the ad-hoc identity `-`: hardened runtime, `resources/entitlements-developer-id.plist` on the app only, `--timestamp=none`, no keychain, no `--deep`. Then `codesign --verify --deep --strict` and a check that the app's CodeDirectory carries the `runtime` flag. The shipped `.app` and DMG are never touched. A failure fails the job, except on a `v*` tag push where it is a warning annotation (an ad-hoc release is not blocked by a rehearsal of a path it does not use). It proves the bundle structure signs cleanly: every nested binary and framework, the order, the scrubbed framework roots, the entitlements file. It cannot prove the Developer ID identity, Apple's timestamp server, notarization or stapling.

**Install smoke (every macOS build, every mode).** `docs/install.sh` is served live from the website as soon as `docs/` reaches `main`, with no release gate, so `scripts/macos-install-smoke.sh` runs its real macOS path on the runner against both DMGs the job just built: real `hdiutil`, `ditto`, `codesign`, `xattr`, `spctl`, with `HOME` and `TMPDIR` in a throwaway folder. install.sh is not modified and has no URL or checksum override. The only substitution is a `curl` shim first on `PATH` inside that folder (the technique of `test-install-selection.sh`): it answers the GitHub API call with a release naming this run's DMG and serves the DMG plus a SHA256SUMS computed from the same bytes, so install.sh's own SHA-256 check runs and passes, and cosign (if present) finds no `.sig` and takes the SHA-only path. Nothing of this can reach a user: it lives only in the CI step, and anyone who can put a `curl` first on a user's `PATH` already controls that user's shell. The app lands where a real user's would, `/Applications` (writable on GitHub's throwaway runners); the script refuses to run if a `Notepatra.app` is already there and removes its own install afterwards. Checks per DMG: exit 0, `SHA-256 verified`, the app at the reported path, `codesign --verify --deep --strict`, the signature branch (ad-hoc mode: re-signed ad hoc; developer-id mode: left untouched, still Developer ID Application and passing the generic Developer ID requirement), `macos-launch-smoke.sh` on the installed app, no disk image from the temp folder still attached, no new `/Volumes/Notepatra*` mount, install.sh's temp dir (with its mountpoint) gone. A failure fails the job on every event.

**`spctl` on a runner proves less than it looks.** If Gatekeeper assessments are disabled on the runner image, `spctl -a` answers `accepted` with `override=security disabled` for anything, so it says nothing about the app. The script treats that answer as a warning, not a pass of substance. The real check of the DMG is `xcrun stapler validate` (the ticket is stapled and valid); the app-level check that matters is `codesign --verify --deep --strict` plus the Developer ID fields in `codesign -dvv`.

**Rehearse before the first tag.** Unless a manual run comes first, the first `v*` tag with the secrets is also the first real Developer ID run, and any surprise (certificate import, API key role, notary rejection of a nested binary) fails the release. Do a manual run first:
1. `workflow_dispatch` only works once the workflow file with that trigger is on the default branch (GitHub: "This event will only trigger a workflow run if the workflow file exists on the default branch"). Merge this change to `main` once; after that, a dispatch can target any branch or tag and uses that ref's `build.yml`.
2. On the release branch, before tagging: `gh workflow run build.yml --ref <release-branch>`, then `gh run watch` (or Actions › Build Notepatra › Run workflow, pick the branch).
3. Read the macOS job: the mode line must say `developer-id (... manual run ...)`, followed by the developer-id lines below. All other platforms build and test as usual; nothing is published, because the release job requires `github.event_name == 'push'`. A dispatch on a tag ref is safe for the same reason.
4. If it passes, tag. If not, fix on the branch and dispatch again; each run submits two DMGs and one zip to the notary service.

Only the outermost container is notarized and stapled (Apple: "If you distribute your product using nested containers, only notarize the outermost container"). The notary service issues tickets for the nested app too, so a copied-out app finds its ticket online; the app itself is not stapled separately, which would need a second submission. Bare binaries cannot be stapled at all (Apple: "it's not currently possible to staple tickets to them"), so the sidecar's ticket is always fetched online.

**Entitlements.** Ad-hoc builds use `resources/entitlements.plist` (also embedded in the bundle for `install.sh`). Developer ID builds use `resources/entitlements-developer-id.plist`, which must stay a subset of it (the self-test checks this), with no XML comments (AMFI refuses them):

| Entitlement | Developer ID build | Why |
|---|---|---|
| `cs.allow-jit` | kept | Qt's `QRegularExpression` uses PCRE2's JIT (`MAP_JIT`). Apple names PCRE as an example; without it the JIT falls back to the slower interpreter. |
| `cs.disable-library-validation` | kept (**owner decision**) | Library validation only loads code signed by Apple or by our Team ID. Three things load other code: user plugins (`*.dylib` from the per-user plugins folder, `src/plugin.cpp`), DuckDB extensions (`INSTALL httpfs; LOAD httpfs` in Full, `src/duckdb_client.cpp`), and ODBC / database client drivers that Qt's SQL plugins open from Homebrew or vendor paths. Keeping it = all three keep working, as today. Dropping it = safer (no third-party code can be loaded into the process) but plugins, DuckDB remote/S3 reads and ODBC connections break on signed builds; Apple also notes that Gatekeeper runs extra checks on apps with it disabled. |
| `cs.allow-unsigned-executable-memory` | dropped | Needed only for writable+executable memory without `MAP_JIT`; nothing in the app does that. Apple warns it exposes memory-unsafe code. |
| `cs.allow-dyld-environment-variables` | dropped | Nothing reads `DYLD_*` (the launch smoke unsets them). With library validation off, keeping it would allow `DYLD_INSERT_LIBRARIES` injection. |
| `files.user-selected.read-write`, `network.client` | dropped | App Sandbox keys; no effect without `com.apple.security.app-sandbox`. |
| `automation.apple-events` | added to **both** sets | `src/terminal.cpp` hands full-screen commands typed in the built-in terminal (vim, top, less) to Terminal.app with `osascript -e 'tell application "Terminal" to do script ...'`. Apple: the entitlement "indicates whether the app may prompt the user for permission to send Apple events to other apps", is a Hardened Runtime resource-access setting, and is not needed only for events to itself or to apps of the same team. Ad-hoc builds also sign with the hardened runtime, so both sets carry it. |

No JIT engine ships on macOS: macOS Full has DuckDB but no WebEngine. Child processes (git, the MCP sidecar, formatters) need no entitlement. `resources/Info.plist.in` now carries `NSAppleEventsUsageDescription` ("Notepatra asks Terminal to run full-screen commands, such as vim or top, in the current folder when you type them in its built-in terminal."); Apple: "This key is required if your app uses APIs that send Apple events." **Unverified until tried on a Mac:** whether macOS attributes the Apple event sent by the `osascript` child to Notepatra (so the consent prompt names Notepatra and shows this string), and whether the handoff works in both the ad-hoc and the Developer ID build. Test: type `top` in the built-in terminal, expect a one-time "Notepatra wants access to control Terminal" prompt, then a Terminal window running `top` in the current folder; a silent failure (`startDetached` still returns true) or error -1743 in Console means it does not. The Run-menu "Open in Terminal" uses `open -a Terminal <dir>`, which sends no Apple event and needs neither key.

**The five secrets** (names are fixed; the workflow and script use them):

| Secret | Content |
|---|---|
| `MACOS_DEVELOPER_ID_P12_BASE64` | base64 of a .p12 with the "Developer ID Application" certificate, its private key, and the Developer ID G2 intermediate |
| `MACOS_DEVELOPER_ID_P12_PASSWORD` | the .p12 export password |
| `APPLE_API_KEY_P8_BASE64` | base64 of the App Store Connect API key (`AuthKey_<KEYID>.p8`) |
| `APPLE_API_KEY_ID` | the key ID (10 characters) |
| `APPLE_API_ISSUER_ID` | the issuer ID (a UUID, shown above the keys table) |

The signing identity and Team ID come from the imported certificate (`security find-identity -v -p codesigning`); nothing Apple-account-specific is in the repo.

**Owner steps, no Mac needed** (Linux shell, `openssl` and `gh` installed, logged in to `gh`):

1. *Account.* Creating a Developer ID certificate requires the **Account Holder** role. Sign in at developer.apple.com as the Account Holder and accept any pending agreement the site shows (an unaccepted Program License Agreement update blocks account actions). In App Store Connect, the Account Holder must also request access to the App Store Connect API (Users and Access › Integrations); Apple reviews that request.
2. *Private key + CSR* (files stay in a private folder; nothing goes to shell history but your name and email):
   ```bash
   umask 077; mkdir -p ~/notepatra-devid && cd ~/notepatra-devid
   openssl genrsa -out devid.key 2048
   openssl req -new -key devid.key -out devid.certSigningRequest \
     -subj "/emailAddress=YOUR_APPLE_ACCOUNT_EMAIL/CN=YOUR NAME/C=YOUR_COUNTRY_CODE"
   ```
3. *Certificate.* developer.apple.com › Certificates, Identifiers & Profiles › Certificates › (+) › Developer ID › **Developer ID Application**. If asked for a Sub-CA, choose **G2 Sub-CA**. Upload `devid.certSigningRequest`, then download the `.cer`. (Limit: five Developer ID Application certificates per account.)
4. *The .p12.* OpenSSL 3 writes PKCS#12 with AES-256/PBKDF2 and a SHA-256 MAC by default; macOS `security import` has rejected that ("MAC verification failed during PKCS12 import") on macOS 14 and on some macOS 15 systems, so force the legacy-compatible algorithms (3DES + SHA-1 MAC, no legacy provider needed). The G2 intermediate is included so the runner can build the chain:
   ```bash
   openssl x509 -inform DER -in ~/Downloads/developerID_application.cer -out devid.pem
   curl -fsSLO https://www.apple.com/certificateauthority/DeveloperIDG2CA.cer
   openssl x509 -inform DER -in DeveloperIDG2CA.cer -out DeveloperIDG2CA.pem
   # the two hashes must be identical (certificate matches the key):
   openssl x509 -noout -pubkey -in devid.pem | openssl sha256
   openssl pkey -pubout -in devid.key | openssl sha256
   openssl pkcs12 -export -inkey devid.key -in devid.pem -certfile DeveloperIDG2CA.pem \
     -name "Developer ID Application" \
     -keypbe PBE-SHA1-3DES -certpbe PBE-SHA1-3DES -macalg sha1 \
     -out devid.p12            # prompts for the export password: use a long random one
   base64 -w0 devid.p12 > devid.p12.b64
   ```
5. *API key.* App Store Connect › Users and Access › Integrations › App Store Connect API › **Team Keys** › Generate API Key. Name it (e.g. `notepatra-notary`), Access: **Developer**, Generate. Note the Key ID and the Issuer ID, then download `AuthKey_<KEYID>.p8` (one download only). Individual keys cannot be used with notarytool (Apple's API-key page says so). Apple does not document a minimum role for notarization; Developer is the lowest role that developers report working. If notarytool answers 401/403, generate a new key with App Manager. `base64 -w0 AuthKey_<KEYID>.p8 > p8.b64`
6. *Secrets* (run in the repo checkout; values go from files or the `gh` prompt straight to GitHub, never through chat or history):
   ```bash
   gh secret set MACOS_DEVELOPER_ID_P12_BASE64 < ~/notepatra-devid/devid.p12.b64
   gh secret set MACOS_DEVELOPER_ID_P12_PASSWORD   # paste at the prompt
   gh secret set APPLE_API_KEY_P8_BASE64 < ~/notepatra-devid/p8.b64
   gh secret set APPLE_API_KEY_ID                  # paste at the prompt
   gh secret set APPLE_API_ISSUER_ID               # paste at the prompt
   gh secret list
   ```
7. *Keep and clean up.* Store `devid.p12`, its password and the `.p8` in a password manager (Apple keeps no copy of either private key). Then `shred -u devid.key devid.p12.b64 p8.b64 devid.certSigningRequest`.
8. *First run.* A PR or a push to `main` stays ad-hoc even with the secrets (its log says so). Do the manual rehearsal above on a branch and read the macOS job log (expected lines below). Only after a tag build has shipped notarized DMGs: flip the public text and set `gh variable set MACOS_REQUIRE_NOTARIZATION --body true`.

**Expected log lines.** Every build: `macOS signing rehearsal: ad-hoc identity '-', hardened runtime, entitlements-developer-id.plist, no timestamp, on a temp copy (...)`, the "It proves" and "It cannot prove" lines, `macos-sign-notarize: signing N loose Mach-O file(s), M nested bundle(s), then the app`, `macOS signing rehearsal: PASS Notepatra.app`, once for each bundle. In "Install smoke": `=== install smoke: lite (Notepatra.dmg, mode adhoc) ===`, install.sh's own output indented with `    | ` (including `✓ SHA-256 verified`, `Mounting disk image...`, `Clearing ALL xattrs + re-signing bundle for Gatekeeper...` in ad-hoc mode or `✓ Developer ID signature verified: leaving the app exactly as shipped.` in developer-id mode, and `✅ Installed to /Applications/Notepatra.app`), `install smoke (lite): codesign --verify --deep --strict passed on /Applications/Notepatra.app`, the `Authority`/`Signature`/`CodeDirectory` lines, the launch-smoke output, `install smoke (lite): done`; the same for `full (Notepatra-full.dmg, ...)`; then `macos-install-smoke: docs/install.sh installed every DMG (mode adhoc): verified, signature as expected, launched, nothing left mounted`. Without secrets, or on a PR or `main` push: `macOS signing mode: ad-hoc (...)` naming the event and ref, the two "Developer ID sign" steps and the sidecar step shown as skipped, then `macos-sign-notarize: Notepatra.dmg: state matches mode adhoc` and the same for `Notepatra-full.dmg`. With secrets on a tag push or manual run: `macOS signing mode: developer-id (...)`, `Developer ID Application identity XXXXXXXX…, Team ID <TEAMID>`, `certificate <date> (notAfter)`, `signing N loose Mach-O file(s), M nested bundle(s), then the app`, `notarization: id=<uuid> status=Accepted`, a notarization log, `The staple and validate action worked!` (stapler's wording), `spctl: ...: accepted` with `source=Notarized Developer ID`, `Notepatra.dmg: Developer ID signed, notarized, ticket stapled`, `temporary keychain deleted`, and in the verify step `state matches mode developer-id`.

**Rotation and expiry.**
- *Certificate.* Apple's pages do not state the term outright; the intermediate-certificate page says certificates capped by the old intermediate are "valid for less than five years", i.e. the normal term is five years. The real date is in the certificate: every signed run prints `certificate ... (notAfter)` and warns from 60 days out. Expired symptom: `expected exactly 1 valid 'Developer ID Application' identity ... found 0`. Apps already signed keep working after expiry ("As long as your Developer ID certificate was valid when you compiled your app, then users can download and run your app"), so rotation is: steps 2 to 4 and 6 for the two P12 secrets. Do **not** revoke the old certificate unless it leaked: Apple says software signed with a revoked certificate can no longer be installed or launched.
- *API key.* Apple documents no expiry; a key lasts until revoked, and a revoked key cannot be reinstated. Symptom: notarytool reports 401 Unauthorized. Rotate: step 5, then update `APPLE_API_KEY_P8_BASE64` and `APPLE_API_KEY_ID` (the issuer ID stays), then revoke the old key.
- *Leak.* Revoke the API key at once. For the certificate, weigh revocation against breaking every signed release, and ask Apple about revoking notarization tickets for unauthorized builds.

**Public text to flip in the release that first ships a notarized DMG** (content-honesty: not before). Since 2026-12-25 (owner decision) public pages no longer say "not notarized yet"; they keep only the first-launch steps (Open Anyway / right-click › Open), which go once the DMG is notarized: `guide/INSTALL.md` macOS row of the admin-install table; `docs/index.html` and the 9 translated home pages, macOS download note; `docs/docs.html` install.sh description ("clears the quarantine flag") and the troubleshooting entry "Notepatra can't be opened because it is from an unidentified developer"; `docs/mcp.html` macOS note (app and sidecar not notarized, `xattr` for the sidecar); `docs/enterprise.html` "Code signing" row; `SECURITY.md` "Apple notarization on macOS" not-done item; the `docs/install.sh` post-install messages (Tahoe METHOD A/B/C). `docs/llms.txt` has no such text. Past `release_notes/` and `CHANGELOG.md` entries are history: leave them.

**User-pause rule:** "do not CI until I say" / "stop shipping" / "wait" = no push, no tag, no commit-to-main. Work locally, batch fixes, resume only on an explicit "ship it". Status questions do not unpause.

**Before ANY commit/push/release/deploy: PII + credential sweep.** Treat user-pasted content as containing PII by default.

## 6. Code-level gotchas (each of these shipped a bug once)

| Gotcha | Rule |
|---|---|
| Scintilla colors are **BGR** | Every `SendScintilla(SCI_*FORE/BACK,…)` takes a COLORREF: `(blue<<16)\|(green<<8)\|red` — never `QColor::rgb()` or raw `0xRRGGBB` |
| `QFileInfo::baseName()` splits on the FIRST dot | `notepatra-0.1.101.msi` → "notepatra-0". For "name (n).ext" dedup, split on the LAST dot; special-case `.tar.gz` |
| `QRegularExpression::match(str, offset)` in a loop is **O(n²)** | It re-validates the whole subject per call; use `QString::indexOf` for linear scans (125s → 1.4s on a 2MB input) |
| No emoji codepoints as UI icons | They tofu without a color-emoji font (Linux worst). Use `style()->standardIcon(QStyle::SP_*)` |
| `abort()` inside a socket's own `readyRead` = SIGSEGV | Defer via `QueuedConnection`; `QPointer` for deleteLater'd objects polled in tests |
| IPC: wait for peer proof-of-life BEFORE sending payload when a fallback exists | Flushed bytes survive the peer's `abort()`; success = `bytesToWrite()==0` drained |
| Single-line multi-MB file = whole-doc lexer range per keystroke | Cap regex slices (512KB); perf fixtures need newlines |
| "Nth thing" labels (untitled tabs, window titles) | Never derive from current index — scan visible labels for max-N and preserve assigned labels |
| Session-passive modes (`saveSession` no-op) | Must still prompt per modified tab on close + skip owner-evidence cleanup; grep sibling-flag sites |
| Palette/theme edits | Verify Light AND Dark AND Monokai; never change one ternary arm; eyeball a `samples/` file in each |
| Keyword lists | Pull from primary sources (postgresql.org, learn.microsoft.com, dev.mysql.com, cppreference) — N++/Scintilla lists lag. SQL dialect priority: T-SQL → PostgreSQL → MySQL → rest |
| No hard-coded model-capability allowlists | Never gate features on "is this model good enough" substring lists; trust the user's model choice |
| Qt6 migration (deferred, assessed) | Doable as macOS-only Qt6 via versionless CMake. THE trap: `editor.cpp` legacy codecs (Windows-1252 etc.) — `QStringConverter` can't decode them → MUST link `Qt6::Core5Compat`, never rewrite (silent ANSI corruption). Only `editor.cpp` + `chartrender.cpp:51` need `QT_VERSION` guards |

## 7. Current state & fix queues (as of 2026-07-05)

> **Status update (v0.1.131, 2026-11-05):** most of this section is history. Priorities (1)-(3) were largely fixed in v0.1.115 (the commit that wrote this table), and v0.1.131 closed the rest: atomic replace at all four remove-then-rename sites, the AI SQL file-read sandbox, T-SQL batch / escape / CR-comment stacking, read-only SQLite opens, and Stop/timeout for Qt SQL drivers in the Preview pane. The line references below point at code that has since moved. Re-audit against the code before trusting any row.

Recent formal grades (fleet-reviewed, source-verified — full reports in `eval/GRADE_REVIEW_2026-07-05.md`, plus the 05-31 docs in `eval/`):

| Area | Grade | Top blockers |
|---|---|---|
| Coding assistant | **B** | Write-gate wire bypasses (Compose dry-run prompt-only; coding-Chat/Data get unfiltered tools via `aipanel.cpp:3817`); `writeFileAtomic` not atomic (`aipanel.cpp:7400` — can destroy both copies; correct pattern at `ai_tools.cpp:1755`); zero tests on gate/rollback paths |
| Data analyst (app) | **C-** | Read-only "gate" is a bypassable prefix allowlist (`dbconnections.cpp:247`); DuckDB not opened READ_ONLY (`duckdb_client.cpp:51`); mutations approved by model-supplied `confirm:true` (`ai_tools.cpp:1800`); sync GUI-thread queries, no timeout/cancel |
| Data analyst (eval stack) | **B+** | 26b frozen SQL GT 98.4%, 12b arm 92.7%; 5 of 8 May-31 grader P0s still unapplied; eval/ not version-controlled |
| Noter | **C-** (audit 2026-06-06) | Capture core solid; reminders/search/export/Extract-offline broken; quick-win list exists, nothing fixed yet. Separate A-grade queue: issue #563, branch `noter-agrade` (12 findings: 3 CRIT + 9 HIGH, local only) |

Other open local work: `win-open-ghost-fixes` branch (Windows .sql double-click ghost + 16MB hang — 13 confirmed findings, GUI-thread hang behind invisible window, fix plan ranked, no code yet); apply_diff small-model mitigations (gemma4:12b clusters: escalation ladder, escape lint, loop breaker); deferred "eval-improvement release" (grader P0s).

**Priority order if you pick up cold:** (1) Data-app safety cluster — real read-only enforcement + route `query_sql`/`csv_query` through the existing v0.1.111 approval gate + make the phantom test real; (2) `writeFileAtomic` fix + gate/rollback regression tests; (3) coding write-gate bypass closure; (4) then feature rocks (gated `run_command`, retrieval).

## 8. Working agreement with the owner

- **Model division (until 2026-07-07):** Fable 5 = brain — decides what to do/not do, synthesizes after completion, does all grading. Opus 4.8 = hands — implementation agents. After that date, default inheritance unless renewed.
- Workflow-first for substantive tasks; parallel agent fan-out for independent heavy subtasks (standing preference). Prompt fixes must generalize — no per-model/per-dataset overfitting; fixes go in tool/loop code, prompts carry only the contract.
- No regressions: a fix must never break a working feature. Comparisons are presented in tables. Save learnings immediately after every non-trivial fix.
- Walk the anti-digression playbook (`planning/next_phase_plan.md`, summarized in `.claude/skills/np-anti-digress/`) before any non-trivial task; announce triggers that fire.
