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

**Lite vs Full on winget: two ids, and Full stays on the NSIS setup.** They are different products (Full is 2.5x the download) and winget has no flavor switch inside one id. From v0.1.137 the Full build is also published as an MSI (`notepatra-full-<v>.msi`), but `Notepatra.Notepatra.Full` keeps the Full NSIS setup (`nullsoft`, per-user, `%LOCALAPPDATA%\Notepatra`); "winget" below says why. The cloud-free `notepatra-local-ai-<v>.msi` could become a third id `Notepatra.Notepatra.LocalAI`; it is not drafted.

**Homebrew: two casks in a personal tap**, `notepatra` and `notepatra-full`, with `conflicts_with` each other (both install `Notepatra.app`). Apple Silicon only (`depends_on arch: :arm64`), because only arm64 DMGs exist.

**Flatpak: Lite only**, app id `org.notepatra.Notepatra` (the project owns notepatra.org). DuckDB is a prebuilt vendored library and WebEngine would need the QtWebEngine BaseApp; neither fits a from-source Flathub build today.

**AUR: `notepatra-bin` from the Lite tarballs** (x86_64 and aarch64). The tarball holds only the binary, so the desktop file and icon are fetched from the same tag on raw.githubusercontent.com, pinned by sha256. The Lite tarball links the system Qt 5 and QScintilla, which Arch packages (QScintilla 2.14.1 is the same version the binary was built with). The `.deb` was not used: it bundles its own QScintilla and an unused libduckdb, which Arch packaging rules discourage.

## winget

**Ready:** `winget/Notepatra.Notepatra/` (wix, machine scope, ProductCode `{A76AA23C-EBDE-45BD-A0CA-C8E187EAC52E}` read from the v0.1.136 MSI, no UpgradeCode, `Commands: notepatra`, the 27 file extensions the MSI associates) and `winget/Notepatra.Notepatra.Full/` (nullsoft, user scope). The v0.1.136 files are rendered because the gate wants `packaging/` to name the latest release; they must not be submitted (owner step 1).

**How winget tells the packages apart (decided 2026-12-05).** winget matches an installed program to a package through the manifest's `ProductCode` and its `AppsAndFeaturesEntries` (`DisplayName`, `Publisher`, `ProductCode`, `UpgradeCode`); the [installer manifest schema](https://github.com/microsoft/winget-pkgs/blob/master/doc/manifest/schema/1.10.0/installer.md) says each is used "to help correlate installed packages with manifests in configured sources", and says nothing about two packages sharing one. The Lite and Full MSIs share one UpgradeCode on purpose (they replace each other). So:
* `Notepatra.Notepatra.Full` does **not** use the Full MSI. Both packages would then claim every Notepatra MSI install through that UpgradeCode, and winget does not resolve that: an install that matches two packages on such a field drops out of `winget upgrade` or is matched to the wrong package ([winget-cli #6717](https://github.com/microsoft/winget-cli/issues/6717), [#5258](https://github.com/microsoft/winget-cli/issues/5258), [#6700](https://github.com/microsoft/winget-cli/issues/6700)); [winget-pkgs #400546](https://github.com/microsoft/winget-pkgs/issues/400546) is the same shape, a shared UpgradeCode turning one package's upgrade into a replacement of another product. The NSIS setup's Apps & Features entry (`HKCU\...\Uninstall\Notepatra`, ProductCode `Notepatra`) is written by no MSI.
* The Lite manifest no longer lists the UpgradeCode; it lists only the MSI's ProductCode (new for every build, `Product Id="*"`), in the installer and in `AppsAndFeaturesEntries` as the schema asks. With the UpgradeCode listed, a Full MSI installed by hand would match `Notepatra.Notepatra`, and `winget upgrade` would replace Full with Lite. The cost: a Lite MSI installed outside winget from a version that never had a winget manifest (0.1.136 and older) is no longer matched by UpgradeCode.
* Not verified (needs Windows and a real index): that winget keeps matching Lite MSI installs of earlier submitted versions by their ProductCodes, and how it treats a hand-installed Full MSI, whose name and publisher match both packages. Check both with `winget list` before relying on `winget upgrade` across versions.

**Validated:** against the published 1.28.0 JSON schemas (manifest version 1.28.0 is the newest that merged winget-pkgs PRs use as of 2026-12-05; winget-cli's `latest` folder already says 1.31.0, which the community repo did not use yet). The schemas were fetched from microsoft/winget-cli and checked with the generator's own draft-07 validator (`--validate-winget`), which was itself checked against deliberately broken manifests. Silent switches: winget supplies `/quiet` / `/passive` for `wix` and `/S` for `nullsoft`, so the manifests carry none.

**Not verified:** `winget validate`, a real `winget install`/`uninstall`, and the winget-pkgs pipeline (all need Windows).

**Owner actions, in order (no fees):**
1. **winget starts at v0.1.137; nothing older can be submitted.** MSIs up to v0.1.136 come from the build step whose link failed ICE30 ("Findings", item 1) and start Notepatra after a silent install, which is how winget installs (item 5). `WINGET_FIRST_VERSION` in `scripts/gen_package_manifests.py` holds the floor: `bash scripts/gen-package-manifests.sh <v> --winget-submittable` exits 1 with that reason for an older version; the `prepare` job of `package-channels.yml` runs it, and the `winget` job then fails with the message before `wingetcreate` (with or without a token). It is a red job, not a silent skip; Homebrew and the AUR still run. Rendering v0.1.136 still works (the gate needs it) and prints that those winget files are for the gate only. winget's pipeline installs and uninstalls every submission; the build now does the same itself (`scripts/windows-msi-smoke.ps1`), so a green Windows job is the evidence to look for.
2. On Windows: `winget settings --enable LocalManifestFiles`, then `winget validate --manifest packaging\winget\Notepatra.Notepatra` and `winget install --manifest packaging\winget\Notepatra.Notepatra`, start it, then `winget uninstall -e --id Notepatra.Notepatra`. Optionally `Tools\SandboxTest.ps1` from a winget-pkgs clone.
3. Submit: `wingetcreate submit packaging\winget\Notepatra.Notepatra` (it forks microsoft/winget-pkgs into your account and opens the PR; it logs you in through the browser), or fork by hand and put the three files in `manifests/n/Notepatra/Notepatra/<version>/`. One package version per PR, so Full is a second PR (`manifests/n/Notepatra/Notepatra/Full/<version>/`).
4. Answer the bot/moderator labels. Microsoft publishes no review time; the PR is validated automatically (install/uninstall tests, Defender and other AV scans, URL checks), then reviewed by a moderator, and unanswered `Needs-Author-Feedback` PRs are closed after 10 days.

**Lite and Full replace each other on Windows (decided 2026-12-05, no change to installers).** The Full NSIS setup, the Lite NSIS setup and `install.ps1` all install into `%LOCALAPPDATA%\Notepatra` and write the same Apps & Features key `HKCU\...\Uninstall\Notepatra`; the Lite and Full MSIs share one UpgradeCode, product name and `Program Files\Notepatra` folder. That is consistent, not an accident: both flavors also share the Start Menu entry, the "Edit with Notepatra" verbs, the `notepatra` PATH command, the settings and config folder (`setApplicationName("Notepatra")`) and the per-user single-instance server, so two flavors side by side would fight over all of those (a file opened from one would be handed to the other's window). Making them coexist would need distinct folders, keys, shortcuts, verbs and a migration for every existing install; nobody has asked for it. So the shared key stays, and the winget Full manifest says so in its description. Consequence to accept: winget will list a Lite install made by the NSIS setup or the script as `Notepatra.Notepatra.Full`, and `winget upgrade` would then install Full over it. Submitting Lite first and Full later is fine.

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

Items 1-3 and 5-8 are **fixed in source on this branch**; the Windows parts are not yet proven, because nothing here can run WiX or Windows. The proof is the next Windows CI run; what it must show is listed after the list.

1. **The published MSIs come from a failed link (fixed in source).** In the v0.1.136 run (job "build-windows"), `light.exe` reported `ICE30: The target file 'notepatra.exe' is installed ... by two different components` for both `notepatra-0.1.136.msi` and `notepatra-local-ai-0.1.136.msi`, the step printed `::error::light.exe failed`, and `continue-on-error: true` let the MSI that light left behind be uploaded and published. Cause: `(Get-Content f) -replace '<Component...<File...notepatra\.exe.../>...</Component>'` runs once per line (no `-Raw`), and heat writes the Component and File on separate lines, so it never matched; with `-Raw` it would still have left a dangling `ComponentRef`. Fix: `scripts/windows-build-msi.ps1` builds all three MSIs, passes `-t installers/heat-exclude-main-exe.xsl` to heat (drops the harvested Component whose File is exactly `$(var.SourceDir)\notepatra.exe` and its ComponentRef), fails before light if any file `windows.wxs` authors is also harvested or if the harvest does not account for every bundle file, and deletes the MSI when any step fails. No ICE is suppressed. `continue-on-error` is gone from every MSI step and from the cloud-free compile they depend on, uploads name the exact file with `if-no-files-found: error`, and release-check.sh fails if any of that comes back.
2. **No Full MSI was ever built (fixed in source; published from v0.1.137).** The Lite step rewrote `installers/windows.wxs` in place (`ComponentGroupRef HarvestedComponents`), the Full step copied that already-rewritten file, its own replacement found nothing, and light failed with `LGHT0094: Unresolved reference to symbol 'WixComponentGroup:HarvestedComponents'` at `windows-full.wxs(287)` (the placeholder line). Now `windows.wxs` references `HarvestedComponents` directly and every build harvests into its own `build-msi/<flavor>/`. The Full MSI is `notepatra-full-<v>.msi` (the name the release job, the in-app updater's edition parser and its tests already used), with the same UpgradeCode, product name and folder as Lite: it replaces Lite and Lite replaces it. The release job publishes it (`NP_PUBLISH_FULL_MSI: "1"`, the one switch; `"0"` holds it back) and fails if it is missing; the root `notepatra-*.msi` globs put it in SHA256SUMS, cosign and the attestation exactly once. The two reasons it was held back are settled: the updater now matches the install kind (item 6), and the winget Lite manifest no longer lists the shared UpgradeCode ("winget"). Public surfaces (README, docs.html, index.html, enterprise.html, llms.txt) name it without a size: it has never existed, so there is no number to quote. `verify-download-sizes.sh` checks it after publishing, which flags the missing number, and the usual post-release size PR adds it; `stale-text-check.sh` fails if a surface drops it.
3. **Latent prefix collision (fixed in source).** The Lite upload glob `notepatra-0.*.msi` would also have matched a Full MSI named `notepatra-<v>-full.msi`, and the release job took `ls notepatra-windows-msi/notepatra-*.msi | head -1`, which sorts `-full.msi` first in the C locale. Every MSI is now uploaded and staged by its exact name, a missing Lite or Local AI MSI fails the release job, and the duplicate `notepatra-full-*.msi` globs (the `notepatra-*.msi` glob already matches it, so SHA256SUMS would have listed it twice) are gone. `scripts/test-gen-package-manifests.sh` now lists a `notepatra-full-<v>.msi` before the Lite MSI and checks that winget Lite still gets the Lite hash.
4. **The Lite `.deb` ships an unused `libduckdb.so` (57 MB unpacked)**, which the Lite binary does not link, and installs a 1024 px PNG under `icons/hicolor/scalable/`, where an SVG belongs. Not fixed.
5. **A silent MSI install started Notepatra (fixed in source).** `windows.wxs` scheduled `LaunchApplication` in `InstallExecuteSequence` after `InstallFinalize`, conditioned on `WIXUI_EXITDIALOGOPTIONALCHECKBOX=1`, which defaults to 1, so `msiexec /qn`, winget and SCCM launched the app, and the "Launch Notepatra" checkbox did nothing. Now the action is published from the ExitDialog's Finish button (`DoAction`, condition `WIXUI_EXITDIALOGOPTIONALCHECKBOX = 1 and NOT Installed`, the [WiX v3 how-to](https://docs.firegiant.com/wix3/howtos/ui_and_localization/run_program_after_install/) pattern), which only a full-UI install shows, and it runs as the user who clicked Finish. The smoke installs with no property override and fails if a notepatra.exe process appears; release-check.sh fails if the launch moves back.
6. **The in-app updater offered the per-machine MSI to per-user installs (fixed in source).** It ranked `.msi` above the setup `.exe` whatever the current install was. Now `src/install_kind.cpp` decides how the running copy was installed, from the exe path and registry values (a pure function, tested on Linux in `test_updater`; a read-only Win32 reader fills it in), and `src/updater.cpp` accepts only that kind's format:
   * **MSI** if `HKLM\Software\Prateek Singh\<ProductName>` `InstallDir` (written by the MSI from v0.1.137) is the exe's folder; or a `WindowsInstaller=1` Apps & Features entry from our publisher has that folder as `InstallLocation` (set from v0.1.137 through `ARPINSTALLLOCATION`); or, for older MSIs that wrote neither, such an entry exists in HKLM and the per-machine `*\shell\Edit with <ProductName>\command` (written by every MSI since v0.1.77) launches exactly this exe.
   * **per-user setup** if a non-MSI HKCU Apps & Features entry from our publisher has the exe's folder as `InstallLocation` (the NSIS setup and `install.ps1` both write `HKCU\...\Uninstall\Notepatra`).
   * both → **unknown**; neither → **portable**. Folders are compared whole (case-insensitive, either separator), never as a prefix: `Program Files\Notepatra` is a prefix of `Program Files\Notepatra Local AI`.
   * Selection: MSI → `.msi` only, per-user → setup `.exe` only, portable → the zip only (shown in its folder to unpack; it used to be "run"), unknown → nothing. No fallback crosses kinds: when the release has no package of the copy's kind, the updater opens the release page. The edition rule (Lite/Full/Local AI by file name, wrong edition only as a last resort within the same kind) is unchanged. The MCP sidecar's zip and tarballs are never picked (a portable copy, or Linux ARM64, used to tie with them on asset order). macOS and Linux selection is unchanged.
7. **`install.ps1`'s fallback could install the MCP sidecar (fixed).** If `notepatra-windows-x64[-full].zip` ever went missing, `*windows*x64*.zip` matched `notepatra-mcp-windows-x64.zip`, listed earlier. It now skips `notepatra-mcp*`. It can never pick an MSI or setup `.exe` (zip only); `scripts/test-install-selection.sh` runs the real selection code under pwsh (SKIP without pwsh) with the installers and the MCP zip listed first.
8. **A pre-release tag failed hours into the Windows job (fixed in source).** `v0.1.137-rc1` would have reached candle and makensis as a non-numeric version. "Resolve package version" now runs right after checkout and refuses any tag that is not `vX.Y.Z` (or does not fit an MSI ProductVersion: major and minor <= 255, build <= 65535) with an explanation. Pre-release tags are not supported: an rc MSI numbered 0.1.137 would look like the final 0.1.137 to Apps & Features, MSI upgrades and winget. Build a candidate from a branch (it builds as 0.0.0) and tag only the final version.

### What the next Windows CI run must show

The MSI version is `0.0.0` on a non-tag run and `<tag>` on a tag run; `<v>` below is that.

Must disappear:
* `error LGHT0204 : ICE30: The target file 'fjtrd7dm.exe|notepatra.exe' is installed ... by two different components` (Lite and Local AI);
* `windows-full.wxs(287) : error LGHT0094 : Unresolved reference to symbol 'WixComponentGroup:HarvestedComponents'`;
* `No files were found with the provided path: notepatra-*-full.msi`;
* (on an install) `Notepatra` starting by itself after the silent install: with the old sequence the smoke now reports `FAIL silent install started no notepatra.exe (found 1)`.

Must appear, once per MSI (Lite `notepatra-<v>.msi`, Full `notepatra-full-<v>.msi`, Local AI `notepatra-local-ai-<v>.msi`):
* `harvested N files (M in the bundle, 1 authored in windows.wxs)` with N = M - 1;
* `Built <msi> (... MB)`, and no `::error::` from `windows-build-msi.ps1`;
* in "MSI smoke": `install exit code 0`, the `Windows Installer installed the product. Product Name: Notepatra` (or `Notepatra Local AI`) log line, `ok   all N bundle files installed with the same size`, `ok   notepatra.exe FileVersion '<x.y.z>.0' = ...`, `ok   silent install started no notepatra.exe (found 0)`, `ok   HKLM\SOFTWARE\Prateek Singh\<Product> InstallDir = 'C:\Program Files\<Product>\'`, `Add/Remove Programs: {<ProductCode>} <Product> <x.y.z> InstallLocation='C:\Program Files\<Product>\'` and `ok   one Add/Remove Programs entry, ...`, `launch smoke OK`, the probe's `| (this binary's Windows install kind: MSI installer)` and `| [PASS] install kind of this binary is msi (NOTEPATRA_EXPECT_INSTALL_KIND)` followed by `ok   updater detects this MSI install (as installed): ... exit 0` and the same for `(registry as an MSI before v0.1.137 leaves it)`, `uninstall exit code 0`, `ok   install folder ... removed`, `ok   InstallDir value removed`, `ok   Add/Remove Programs entry removed`, and finally `MSI smoke OK: <msi> installed, started, uninstalled cleanly`.
* first step after checkout: `package version <v>, notepatra.exe FileVersion <x.y.z>.0`.
* on a tag run, in the release job: `ls -la` of `notepatra-full-<v>.msi` (no `held back` notice), and `notepatra-full-<v>.msi` exactly once in the printed SHA256SUMS.

Still allowed: `warning LGHT1076 : ICE61: This product should remove only older versions of itself` (from `AllowSameVersionUpgrades="yes"`, a warning in every past build).

Not proven by CI: an upgrade from the published 0.1.136 MSI to a fixed one. The reasoning: the UpgradeCode is unchanged, so the new MSI finds 0.1.136 as an older version of itself. `MainExecutable` keeps its GUID (`Guid="*"` is derived from its key path, `[INSTALLFOLDER]notepatra.exe`, which did not change) and all its resources; only heat's duplicate component for `notepatra.exe` disappears, and heat's components for every other file get new random GUIDs, as in every release (`-gg`). That removal is safe because `MajorUpgrade Schedule="afterInstallInitialize"` is unchanged: Microsoft's RemoveExistingProducts documentation lists "after the InstallInitialize action and before any actions that generate execution script" as one of the allowed placements, and the WiX v3 MajorUpgrade reference describes `afterInstallInitialize` as similar to `afterInstallValidate`, which "removes the installed product entirely before installing the upgrade product", except that a failed upgrade also rolls back the removal. Only the late placements (`afterInstallExecute`, `afterInstallFinalize`) install the new product on top of the old one and so need "strict adherence to the component rules" (WiX's wording). Do not move it (the v0.1.116 lesson: late removal plus `-gg` deletes the new install's DLLs). To check by hand on Windows: install `notepatra-0.1.136.msi`, then the new MSI, confirm a single "Notepatra" in Apps & Features with the new version, start it, uninstall, and confirm `C:\Program Files\Notepatra` is gone.
