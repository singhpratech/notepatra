# Package-manager channels (prepared, NOT live)

Nothing in this directory has been submitted anywhere. None of the commands in
the "once live" column work today. Do not add them to `README.md` or `docs/`
until the channel is actually serving the current release (the content-honesty
rule in `scripts/stale-text-check.sh`).

Prepared against **v0.1.136** on 2026-12-05.

## One-line install

| System | Works today | Once the channel is live |
|---|---|---|
| Windows x64 | `irm https://notepatra.org/install.ps1 \| iex` | `winget install -e --id Notepatra.Notepatra` |
| Windows x64, Full | `$env:NOTEPATRA_FULL=1; irm https://notepatra.org/install.ps1 \| iex` | `winget install -e --id Notepatra.Notepatra.Full` |
| macOS (Apple Silicon) | `curl -fsSL https://notepatra.org/install.sh \| sh` | `brew install --cask singhpratech/notepatra/notepatra` |
| macOS, Full | `curl -fsSL https://notepatra.org/install.sh \| NOTEPATRA_FULL=1 sh` | `brew install --cask singhpratech/notepatra/notepatra-full` |
| Arch Linux (x86_64, aarch64) | `curl -fsSL https://notepatra.org/install.sh \| sh` | `yay -S notepatra-bin` (or `paru -S notepatra-bin`) |
| Any Linux with Flatpak | `curl -fsSL https://notepatra.org/install.sh \| sh` | `flatpak install flathub org.notepatra.Notepatra` (only if Flathub accepts it, see below) |
| Debian/Ubuntu, Fedora | the `.deb` / `.rpm` from the release, or the script | (no APT/COPR repository is proposed here) |

## What is here

| Path | What | Generated? |
|---|---|---|
| `templates/` | The only files to edit by hand. Same relative paths as the outputs, plus `.in`. | source |
| `winget/Notepatra.Notepatra/` | winget manifests (version, installer, defaultLocale), schema 1.28.0, Lite MSI | yes |
| `winget/Notepatra.Notepatra.Full/` | winget manifests for the Full NSIS setup | yes |
| `homebrew/Casks/notepatra.rb`, `notepatra-full.rb` | casks for a personal tap `singhpratech/homebrew-notepatra` | yes |
| `flatpak/org.notepatra.Notepatra.yml` | Flatpak manifest, **local-build draft** (KDE 5.15-25.08, QScintilla + Rust core from source, offline) | yes |
| `flatpak/cargo-sources.json` | vendored crates for the offline cargo build (172 crates.io packages) | yes |
| `linux/org.notepatra.Notepatra.metainfo.xml` | AppStream metainfo | yes |
| `linux/org.notepatra.Notepatra.desktop` | desktop file named after the app id | no (static) |
| `aur/notepatra-bin/PKGBUILD`, `.SRCINFO` | AUR binary package from the release tarballs | yes |
| `inputs.json` | the non-hash inputs of the last generation (version, date, tag commit, MSI ProductCode) | yes |

### Regenerating

```bash
bash scripts/gen-package-manifests.sh 0.1.137      # after v0.1.137 is published
bash scripts/gen-package-manifests.sh --check      # the gate (release-check.sh runs it)
bash scripts/test-gen-package-manifests.sh         # offline self-test (release-check.sh runs it)
```

Every hash comes from data, never from a hand edit:

* release assets: the release's `SHA256SUMS` (assets are matched by **exact name**, so `notepatra-macos-arm64.dmg` can never pick up `notepatra-macos-arm64-full.dmg`; a renamed or missing asset fails generation);
* files at the tag (AUR desktop file and icon): sha256 of the bytes at `refs/tags/v<version>`;
* the winget `ProductCode`: read out of the published MSI's Property table (the MSI is downloaded and checked against `SHA256SUMS` first; the generator refuses an MSI whose ProductName, UpgradeCode, Manufacturer or ProductVersion is not the Lite MSI of that version);
* `cargo-sources.json`: `rust-core/Cargo.lock` at the tag.

Generation renders everything into a temp dir first, so a failure leaves `packaging/` untouched.

### The gate

`scripts/release-check.sh` calls `gen-package-manifests.sh --check`:

| Situation | Result |
|---|---|
| `v<CMake VERSION>` is published and `packaging/` names it with matching hashes | pass |
| `v<CMake VERSION>` is published but `packaging/` names an older version, or any byte differs from a fresh render | **fail** |
| pre-tag: `v<CMake VERSION>` is not published yet, `packaging/` names the latest published release and matches it | pass, with a "not published yet" notice (exit 3) |
| pre-tag, but `packaging/` names something older than the latest published release | **fail** (the channel rotted) |
| GitHub unreachable | warning, unverified (exit 2), same as the crates.io check |

So the rule is: **after each release is published, run `gen-package-manifests.sh <version>` and commit `packaging/`** (the same follow-up PR as the download-size fix). The next `release-check.sh` fails if that was skipped.

## Decisions

**winget ids: `Notepatra.Notepatra` (Lite) and `Notepatra.Notepatra.Full`.** winget ids are `Publisher.Package` and are permanent. The brand owns notepatra.org, so `Notepatra.Notepatra` (like `Notepad++.Notepad++`, `Obsidian.Obsidian`) does not tie the id to a person and survives a move to an organisation account. The manifest `Publisher` field still says `Prateek Singh`, because it must match what the installer writes to Apps & Features. Alternative if moderators push back: `PrateekSingh.Notepatra`.

**Lite vs Full on winget: two ids.** They are different products (Full is 2.5x the download) and winget has no flavor switch inside one id. Only Lite has an MSI: the `Build Windows MSI (WiX Full)` step has failed on every recent build (see "Findings"), so no `notepatra-full-*.msi` is ever published. The Full package therefore uses the Full NSIS setup (`nullsoft`, per-user, `%LOCALAPPDATA%\Notepatra`). The cloud-free `notepatra-local-ai-<v>.msi` could become a third id `Notepatra.Notepatra.LocalAI`; it is not drafted.

**Homebrew: two casks in a personal tap**, `notepatra` and `notepatra-full`, with `conflicts_with` each other (both install `Notepatra.app`). Apple Silicon only (`depends_on arch: :arm64`), because only arm64 DMGs exist.

**Flatpak: Lite only**, app id `org.notepatra.Notepatra` (the project owns notepatra.org). DuckDB is a prebuilt vendored library and WebEngine would need the QtWebEngine BaseApp; neither fits a from-source Flathub build today.

**AUR: `notepatra-bin` from the Lite tarballs** (x86_64 and aarch64). The tarball holds only the binary, so the desktop file and icon are fetched from the same tag on raw.githubusercontent.com, pinned by sha256. The Lite tarball links the system Qt 5 and QScintilla, which Arch packages (QScintilla 2.14.1 is the same version the binary was built with). The `.deb` was not used: it bundles its own QScintilla and an unused libduckdb, which Arch packaging rules discourage.

## winget

**Ready:** `winget/Notepatra.Notepatra/` (wix, machine scope, ProductCode `{A76AA23C-EBDE-45BD-A0CA-C8E187EAC52E}` read from the v0.1.136 MSI, UpgradeCode `{8D5E3C42-1F9A-4B7E-9D6C-1A2B3C4D5E6F}`, `Commands: notepatra`, the 27 file extensions the MSI associates) and `winget/Notepatra.Notepatra.Full/` (nullsoft, user scope).

**Validated:** against the published 1.28.0 JSON schemas (manifest version 1.28.0 is the newest that merged winget-pkgs PRs use as of 2026-12-05; winget-cli's `latest` folder already says 1.31.0, which the community repo did not use yet). The schemas were fetched from microsoft/winget-cli and checked with the generator's own draft-07 validator (`--validate-winget`), which was itself checked against deliberately broken manifests. Silent switches: winget supplies `/quiet` / `/passive` for `wix` and `/S` for `nullsoft`, so the manifests carry none.

**Not verified:** `winget validate`, a real `winget install`/`uninstall`, and the winget-pkgs pipeline (all need Windows).

**Owner actions, in order (no fees):**
1. Recommended before the first submission: fix the MSI build so `light.exe` succeeds (see "Findings": the published MSI comes from a link that failed ICE30, two components owning `notepatra.exe`). winget's pipeline installs and uninstalls every submission and rejects one that does not install or clean up correctly; an MSI that fails Windows Installer's own validation is the likeliest place for that to go wrong.
2. On Windows: `winget settings --enable LocalManifestFiles`, then `winget validate --manifest packaging\winget\Notepatra.Notepatra` and `winget install --manifest packaging\winget\Notepatra.Notepatra`, start it, then `winget uninstall -e --id Notepatra.Notepatra`. Optionally `Tools\SandboxTest.ps1` from a winget-pkgs clone.
3. Submit: `wingetcreate submit packaging\winget\Notepatra.Notepatra` (it forks microsoft/winget-pkgs into your account and opens the PR; it logs you in through the browser), or fork by hand and put the three files in `manifests/n/Notepatra/Notepatra/0.1.136/`. One package version per PR, so Full is a second PR (`manifests/n/Notepatra/Notepatra/Full/0.1.136/`).
4. Answer the bot/moderator labels. Microsoft publishes no review time; the PR is validated automatically (install/uninstall tests, Defender and other AV scans, URL checks), then reviewed by a moderator, and unanswered `Needs-Author-Feedback` PRs are closed after 10 days.

**Before submitting Full:** the Full NSIS setup, the Lite NSIS setup and `install.ps1` all write the same Apps & Features key `HKCU\...\Uninstall\Notepatra` (DisplayName `Notepatra`). winget will therefore treat a Lite install made by the NSIS setup or the script as an installed `Notepatra.Notepatra.Full`. Cleanest fix: give the Full NSIS build its own key and DisplayName (`Notepatra Full`), then change `ProductCode`/`DisplayName` in `templates/winget/Notepatra.Notepatra.Full/*.installer.yaml.in`. Submitting Lite first and Full later is fine.

**Updates:** automated by `.github/workflows/package-channels.yml` (`wingetcreate submit` of the regenerated manifests) once `WINGET_CREATE_GITHUB_TOKEN` exists: a **classic** PAT with the `public_repo` scope (wingetcreate does not support fine-grained tokens). Manual alternative per release: `wingetcreate submit packaging\winget\<id>`.

## Homebrew

**Ready:** `homebrew/Casks/notepatra.rb` and `notepatra-full.rb` (url, sha256, `verified:`, `livecheck` with `:github_latest`, `zap` from the paths `docs/uninstall.sh` removes plus Qt's settings paths, caveats).

**Signing status, verified on the v0.1.136 DMG:** the app is **ad-hoc signed with the hardened runtime and not notarized**. The Mach-O code directory carries the ad-hoc flag (0x2) and runtime flag (0x10000), the CMS blob is the empty 8-byte placeholder (no certificate), and `build.yml` only ever runs `codesign --sign -` and never `notarytool`.

**What a user sees:** Homebrew quarantines what it downloads, so the first launch is blocked with "Notepatra Not Opened: Apple could not verify Notepatra is free of malware". On macOS 15 and later the user must open System Settings > Privacy & Security and click "Open Anyway" (right-click > Open no longer bypasses it). The cask's caveats say this. The cask does not strip the quarantine attribute: that would bypass Gatekeeper silently, which Homebrew's acceptance rules forbid in its own tap.

**Is it allowed?** In `homebrew/cask`: no. Homebrew 5.0.0 deprecated casks that fail Gatekeeper and said they would be disabled in September 2026; 6.0.0 (June 2026) confirmed the schedule. In a third-party tap: yes. Homebrew maintainers stated "By default, we don't even check signing status on third-party taps" and "Third-party taps get to choose whatever audits they wish to apply" (Homebrew discussion #6482, Nov 2025). Since 6.0.0 taps must be trusted; installing a fully qualified name (`brew install --cask singhpratech/notepatra/notepatra`) trusts only that item. Separately, `homebrew/cask` asks for notability; with 8 stars, 1 fork and 0 watchers today the repo would likely not qualify even when notarized.

**Not verified:** no Ruby or Homebrew on this machine, so `brew audit`, `brew style`, `brew livecheck` and an install were not run.

**Owner actions, in order:**
1. Create the public repo `singhpratech/homebrew-notepatra` (the `homebrew-` prefix is what makes `singhpratech/notepatra` work) and add `Casks/notepatra.rb` and `Casks/notepatra-full.rb` from `packaging/homebrew/Casks/`.
2. On a Mac: `brew install --cask singhpratech/notepatra/notepatra`, launch it, `brew uninstall --cask --zap notepatra`; then `brew audit --cask --online singhpratech/notepatra/notepatra`, `brew style singhpratech/notepatra` and `brew livecheck singhpratech/notepatra/notepatra`. Same for `notepatra-full`.
3. Optional, to remove the "Open Anyway" step: see "macOS signing" below.

**Updates:** automated by `package-channels.yml` once `HOMEBREW_TAP_TOKEN` exists: a fine-grained PAT, repository access **only** `singhpratech/homebrew-notepatra`, permission **Contents: Read and write**. Manual alternative: copy the two regenerated casks into the tap and push.

**Linux formula:** not worthwhile. It would have to build Qt 5, QScintilla against it, and the Rust core inside Homebrew on Linux, to serve users who already have the `.deb`, `.rpm`, AppImage, AUR and (later) Flatpak. Homebrew 6.0.0 added AppImage casks on Linux (`app_image` stanza), so an `on_linux` block pointing at the x86_64 AppImage is a cheap later option; it is not drafted or tested.

### macOS signing (blocks a clean Homebrew experience, and `homebrew/cask`)

Cheapest way through: enroll in the **Apple Developer Program as an individual, US$99 per membership year** (no D-U-N-S number needed for individuals). Then create a "Developer ID Application" certificate, and in the macOS job sign with it instead of `-` (`codesign --options runtime --timestamp`), notarize each DMG with `xcrun notarytool submit --wait` and staple it with `xcrun stapler staple`. CI secrets that would need: the certificate as a base64 .p12 and its password, plus an App Store Connect API key (issuer id, key id, .p8) for notarytool. After that the casks need no caveat, `install.sh` needs no xattr workaround, and the Gatekeeper reason for exclusion from `homebrew/cask` goes away (notability remains).

## Flatpak / Flathub

**Ready (draft):** `flatpak/org.notepatra.Notepatra.yml` builds QScintilla 2.14.1 (sha256 as used by two existing Flathub manifests) and Notepatra from the git tag (tag + commit pinned) on `org.kde.Platform//5.15-25.08` (the newest 5.15 branch on Flathub; it includes Qt Charts and Qt Svg) with `rust-stable//25.08`. Cargo runs offline from `cargo-sources.json`, which the generator writes in the same layout as `flatpak-cargo-generator.py` (`cargo/vendor/<crate>-<ver>` archives, `.cargo-checksum.json`, a `cargo/config` source replacement). The standard tool was not used because it needs `aiohttp` and `tomlkit`, which are not installed here; for crates.io-only lockfiles the output is equivalent, and the generator refuses git dependencies. Installs the binary, desktop file, metainfo, SVG and 256 px icons named after the app id, and license files under `share/licenses/org.notepatra.Notepatra/`. `finish-args`: Wayland with X11 fallback, DRI, IPC, network (local and cloud model servers, REST client, update check) and `--filesystem=home`.

**Validated:** `appstreamcli validate --pedantic` on the metainfo (one pedantic note: uppercase letters in the id, which Flathub ids normally have), `desktop-file-validate` on the desktop file, YAML parse of the manifest.

**Not verified:** no `flatpak-builder` here, so the manifest has **never been built**; `flatpak-builder-lint` not run; whether the QScintilla tarball's license file is named `LICENSE` is assumed.

**Flathub requirements not met yet:**
1. **Generative-AI policy (blocking for this draft).** Flathub's requirements say manifests "must not contain AI-generated or AI-assisted content", that AI tools must not open or automate submission PRs, and that AI-generated code, documentation or packaging in the app must be disclosed, with reviewers free to reject based on its extent. Do not submit this draft: write the Flathub manifest by hand, and make the disclosure the policy asks for in the submission.
2. **Upstream submission.** Flathub lists broad-scope IDEs and development tools as generally unsuitable unless upstream submits them or commits to supporting Flatpak. The owner has to submit and maintain it.
3. **Screenshots.** The metainfo has none. Flathub's linter requires them: add PNG screenshots at stable URLs (for example under `docs/screenshots/`, served by notepatra.org) with captions.
4. **Domain verification.** After acceptance, publish the token Flathub gives at `https://notepatra.org/.well-known/org.flathub.VerifiedApps.txt` (`docs/.well-known/` already exists).
5. **Metadata upstream.** Flathub wants the metainfo, desktop file and icon in the upstream repo; they land with this branch, but the first tag that contains them is the next release, so the manifest installs them as local files for now.
6. **App behaviour in the sandbox (code changes):** the update check offers to download release files, which is wrong inside a Flatpak (detect `/.flatpak-info` and turn it off); the window does not set `QGuiApplication::setDesktopFileName("org.notepatra.Notepatra")`, so on Wayland the shell may not match the window to the desktop file; `git` is not in the runtime, so the Git panel needs a bundled git module; the integrated terminal and AI `run_command` run inside the sandbox; the `notepatra-mcp` sidecar on the host cannot reach the editor's socket inside the sandbox.
7. **Qt 5 end of life.** Flathub rejects submissions on an EOL runtime. 5.15-25.08 is current, but no 5.15 branch on the 26.08 base exists; when 25.08 reaches end of life the app has to move to Qt 6.

**Owner actions, in order (no fees):** decide whether to go to Flathub at all given item 1; if yes, write the manifest by hand, make the code changes in item 6, add screenshots, build locally with `flatpak-builder` and run `flatpak run --command=flatpak-builder-lint org.flatpak.Builder manifest org.notepatra.Notepatra.yml`, then open the submission PR against `flathub/flathub` (branch `new-pr`) yourself and answer the review. Flathub publishes no review time.

**Alternative without Flathub:** the same draft can build a self-hosted Flatpak (a `.flatpak` bundle on the release, or a repo on notepatra.org with a `.flatpakref`), which Flathub's AI policy does not govern. That is still a one-liner (`flatpak install --user https://notepatra.org/notepatra.flatpakref`) but has no store presence.

**Updates on Flathub:** manual PRs to the `flathub/org.notepatra.Notepatra` repo, or Flathub's own `x-checker-data` bot proposes them. Not automated here, on purpose (AI policy).

## AUR

**Ready:** `aur/notepatra-bin/PKGBUILD` and `.SRCINFO`. Depends: `gcc-libs glibc hicolor-icon-theme libxcb qscintilla-qt5 qt5-base qt5-charts qt5-svg` (from the binary's `NEEDED` list: Qt5 Core/Gui/Widgets/Network/PrintSupport/Concurrent/Sql are in `qt5-base`; `libqscintilla2_qt5.so.15` is in `qscintilla-qt5` 2.14.1). `options=('!strip' '!debug')` keeps upstream's deliberately unstripped binary. Sources are renamed with the version so makepkg's cache cannot mix releases.

**Validated:** by reading against the Arch package guidelines, and `.SRCINFO` is produced by sourcing the rendered PKGBUILD in bash and printing fields in makepkg's order. `makepkg`, `namcap` and an Arch system are not available here.

**Not verified:** `makepkg --printsrcinfo` byte-equality, `namcap`, an actual build and launch on Arch.

**Note:** `qt5-charts` was dropped from the Arch repositories and is now an AUR package, so `yay`/`paru` will build it too, and plain `makepkg -si` needs it installed first. Qt 5 is legacy on Arch; if more Qt 5 packages leave the repos, this package goes with them.

**Owner actions, in order (no fees):**
1. An AUR account with your SSH public key (https://aur.archlinux.org/register). Registration was closed for weeks in mid-2026 during a malware wave; check that it is open.
2. On Arch (or an `archlinux` container): `makepkg -si` in a copy of `aur/notepatra-bin/`, start `notepatra`, `namcap PKGBUILD notepatra-bin-*.pkg.tar.zst`, and `makepkg --printsrcinfo | diff - .SRCINFO`.
3. `git clone ssh://aur@aur.archlinux.org/notepatra-bin.git`, copy `PKGBUILD` and `.SRCINFO` in, commit, `git push` (the first push creates the package). No review: AUR packages are live on push; keep the package maintained or it can be orphaned.

**Source package `notepatra`:** feasible. All build dependencies are packaged (`cmake`, `rust`, `qt5-base`, `qscintilla-qt5`, `qt5-svg`, and `qt5-charts` from the AUR); `prepare()` would run `cargo fetch --locked` in `rust-core/` and `build()` the CMake build with `-DNOTEPATRA_WITH_WEBENGINE=OFF`. Not drafted.

**Updates:** automated by `package-channels.yml` once `AUR_SSH_PRIVATE_KEY` exists: the private half of a key pair made only for this (add the public half to the AUR account). The job checks the AUR host key against the published ed25519 fingerprint `SHA256:RFzBCUItH9LZS0cKB5UE6ceAYhBD5C8GeOBip8Z11+4`.

## Release automation

`.github/workflows/package-channels.yml` is **inert until you opt in**:

* it does nothing unless the repository **variable** `PACKAGING_CHANNELS` is `on`;
* each channel job then does nothing until its own secret exists (`WINGET_CREATE_GITHUB_TOKEN`, `HOMEBREW_TAP_TOKEN`, `AUR_SSH_PRIVATE_KEY`, scopes above);
* it is a separate workflow triggered after "Build Notepatra" completes for a `v*` tag push from this repository (never for pull requests), so it cannot fail or delay a release. `workflow_dispatch` with a version re-runs it by hand.

Flow: `prepare` checks out main, runs `gen-package-manifests.sh <version>` against the published release (downloads `SHA256SUMS` and the MSI), re-checks the result, and uploads it as an artifact. Then `winget` runs Microsoft's own `wingetcreate` (v1.28.1.0, pinned by its published SHA-256) to `submit` the two manifests, `homebrew` pushes the casks to the tap with git, and `aur` pushes `PKGBUILD` + `.SRCINFO` over SSH. No third-party actions: only GitHub's checkout and artifact actions, pinned by SHA as in `build.yml`. Flathub is not automated (policy).

The workflow does not commit back to this repo: `packaging/` is still regenerated and committed by hand after each release, and `release-check.sh` enforces it.

Turning a channel on: create its account/repo (sections above), do the first submission by hand, add the secret, then set `PACKAGING_CHANNELS=on`.

## Findings in the existing release pipeline

These affect the channels; none is fixed on this branch.

1. **The published MSIs come from a failed link.** In the v0.1.136 run (job "build-windows"), `light.exe` reported `ICE30: The target file 'notepatra.exe' is installed ... by two different components` for both `notepatra-0.1.136.msi` and `notepatra-local-ai-0.1.136.msi`, the step printed `::error::light.exe failed`, and `continue-on-error: true` let the MSI that light left behind be uploaded and published. Cause: the PowerShell `-replace` that should drop `notepatra.exe` from heat's output does not match heat's multi-line XML, so the exe is in both `MainExecutable` and a harvested component.
2. **No Full MSI is ever published.** The Lite MSI step rewrites `installers/windows.wxs` in place (`ComponentGroupRef HarvestedComponents`), the Full step copies that already-rewritten file, its own replacement finds nothing, and light fails with `LGHT0094: Unresolved reference to symbol 'WixComponentGroup:HarvestedComponents'`. The release job's `notepatra-full-*.msi` globs never match.
3. **Latent prefix collision.** If (2) is fixed, the Full MSI is named `notepatra-<v>-full.msi`, which the Lite upload glob `notepatra-0.*.msi` also matches, and the release job picks the Lite MSI with `ls notepatra-windows-msi/notepatra-*.msi | head -1`, which sorts `-full.msi` first in the C locale. The same class as the NSIS fix already in that job.
4. **The Lite `.deb` ships an unused `libduckdb.so` (57 MB unpacked)**, which the Lite binary does not link, and installs a 1024 px PNG under `icons/hicolor/scalable/`, where an SVG belongs.
