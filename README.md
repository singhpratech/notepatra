<p align="center">
  <a href="https://notepatra.org"><img src="resources/notepatra-256.png" alt="Notepatra — click for notepatra.org" width="128" height="128"></a>
  <h1 align="center"><a href="https://notepatra.org" style="text-decoration:none;color:inherit;">Notepatra</a></h1>
  <p align="center"><em>The first code editor built for the AI era.</em></p>
  <p align="center">
    <strong>C++ + Rust</strong> · <strong>~23 MB bare native executable</strong> · <strong>Zero Electron</strong> · <strong>238 file types</strong> · <strong>82 language lexers</strong> · <strong>Local AI</strong> · <strong>MCP server</strong> · <strong>10 interface languages</strong> · <strong>On-Screen Keyboard</strong>
  </p>
  <p align="center">
    <strong>MCP:</strong> <a href="https://notepatra.org/mcp.html"><code>notepatra-mcp</code></a> connects Claude Desktop, Claude Code, OpenAI Codex and any MCP client to the running editor, with a prebuilt signed Windows sidecar and a one-click Claude Desktop bundle. 136 tools (editing, tabs, Git, SQL, Noter, REST); every write human-approved in-window; local by default: the server itself opens no network connections, and only tools that use a saved database connection, or REST and git network writes you approve, reach beyond your machine.
  </p>
  <p align="center">
    <a href="https://notepatra.org">Website</a> ·
    <a href="https://github.com/singhpratech/notepatra/releases/latest">Download</a> ·
    <a href="#the-story">The Story</a> ·
    <a href="#features">Features</a> ·
    <a href="#mcp-let-your-ai-assistant-drive-the-editor">MCP</a> ·
    <a href="#ai-built-in-local-first">AI</a> ·
    <a href="#why-not-just-use">Compare</a> ·
    <a href="#install">Install</a> ·
    <a href="#plugins">Plugins</a> ·
    <a href="guide/README.md">Guides</a> ·
    <a href="CONTRIBUTING.md">Contributing</a> ·
    <a href="SECURITY.md">Security</a> ·
    <a href="CHANGELOG.md">Changelog</a>
  </p>
  <p align="center">
    <a href="https://github.com/singhpratech/notepatra/actions/workflows/build.yml"><img src="https://github.com/singhpratech/notepatra/actions/workflows/build.yml/badge.svg" alt="Build"></a>
    <a href="https://github.com/singhpratech/notepatra/actions/workflows/codeql.yml"><img src="https://github.com/singhpratech/notepatra/actions/workflows/codeql.yml/badge.svg" alt="CodeQL"></a>
    <a href="https://github.com/singhpratech/notepatra/releases/latest"><img src="https://img.shields.io/github/v/release/singhpratech/notepatra?color=39FF14&label=release" alt="Release"></a>
    <a href="https://github.com/singhpratech/notepatra/blob/main/LICENSE"><img src="https://img.shields.io/badge/license-GPL--3.0-blue" alt="License"></a>
    <a href="SECURITY.md"><img src="https://img.shields.io/badge/security-disclosure%20policy-39FF14" alt="Security"></a>
  </p>
  <p align="center">
    <a href="https://github.com/singhpratech/notepatra/releases"><img src="https://img.shields.io/github/downloads/singhpratech/notepatra/total?color=39FF14&label=total%20downloads" alt="Total downloads"></a>
    <a href="https://github.com/singhpratech/notepatra/stargazers"><img src="https://img.shields.io/github/stars/singhpratech/notepatra?style=flat&color=39FF14" alt="GitHub stars"></a>
    <a href="https://github.com/singhpratech/notepatra/network/members"><img src="https://img.shields.io/github/forks/singhpratech/notepatra?style=flat" alt="Forks"></a>
    <a href="https://github.com/singhpratech/notepatra/issues"><img src="https://img.shields.io/github/issues/singhpratech/notepatra?color=blue" alt="Open issues"></a>
    <a href="https://github.com/singhpratech/notepatra/commits/main"><img src="https://img.shields.io/github/last-commit/singhpratech/notepatra" alt="Last commit"></a>
  </p>
</p>

---

<!-- The "What's new" box always names the CURRENT release: scripts/stale-text-check.sh fails
     when its version differs from project(Notepatra VERSION ...) in CMakeLists.txt.
     Replace the bullets from release_notes/v<version>.md on every release. -->
## What's new in v0.1.144

> **Tahni on Windows: SSH key passphrases and GitLab first-contact trust now work; HTTPS Personal Access Token sign-in works for GitHub, GitLab, Bitbucket, Gitea/Forgejo, Azure DevOps, and any HTTPS Git server.**
>
> - **Windows SSH & GitLab fixed.** Host-key scanning (`Trust this server?`) and askpass now resolve Git for Windows' `usr/bin/ssh.exe` and `usr/bin/ssh-keyscan.exe`, handle `C:\Program Files\Notepatra\` via Windows 8.3 short paths, preserve spaces in Windows `known_hosts` paths, and flush the named pipe cleanly.
> - **HTTPS Personal Access Token sign-in.** Connect and Clone now include a masked **Access token** box (with Show toggle and a direct link to the host's Access Tokens page), and Fetch, Pull, Push, Test connection, and Clone open **Sign in to Git server** (`GIT_ASKPASS`) whenever an HTTPS server asks for credentials.
> - **Zero token leaks.** Tokens travel over a private one-time channel (never stored in remote URLs, `.git/config`, or activity logs), wipe from memory after use, optionally save to git's system credential helper, and evict automatically on HTTP 401/403 errors.
> - **End-to-end Clone & Connect tests.** Real local authenticated `git-http-backend` server tests cover Test connection, Clone, Connect, Fetch, Push, wrong-token eviction, Cancel, and spaced Windows paths.
>
> [Release notes for v0.1.144](release_notes/v0.1.144.md) · [CHANGELOG](CHANGELOG.md) · [Download](https://github.com/singhpratech/notepatra/releases/latest)

---

## The Story

I'm Prateek Singh. A developer who spent years on Linux wanting a small, fast, free native code editor that could fix things in seconds — broken JSON, messy SQL, tangled HTML — and finding only Wine hacks or bloated Electron editors eating 500 MB of RAM to show a text file.

Every text editor told me to pick two of three: **fast**, **powerful**, **native**. Vim is fast and native but cryptic. Modern Electron editors are powerful but heavy. The truly tiny native ones either don't have AI or don't run cross-platform.

So I built Notepatra.

Not a port. Not a wrapper. Something new — **for everyone**.

I asked: **what would a small native code editor look like if it was built today, in 2026, when AI is part of every developer's workflow, and ran natively on Linux + macOS + Windows from one codebase?**

The answer: a small native executable — up to ~23 MB bare (23.9 MB on Linux x64, 17.0 MB on macOS, 16.5 MB on Windows) — with a Rust-powered core, Scintilla editing engine, and local-first AI integration (cloud backends optional). v0.1.144 downloads: 10.1 MB Linux x64 (tarball, Qt from the system), 34.6 MB on macOS (DMG with bundled Qt), 37.2–55.8 MB on Windows (MSI/zip/setup.exe with bundled Qt DLLs). An editor that can fix your broken JSON with regex in milliseconds — and when regex isn't enough, it asks your AI to figure it out — local by default, four cloud backends one click away when you want a frontier model. No telemetry. No subscription. No mandatory API key.

Notepatra started on Linux — because that's where the gap was. But great tools shouldn't have borders. **Notepatra runs on Linux, Windows, and macOS.** Same codebase. Same features. No one gets left behind.

**Notepatra is what I wish had existed — on every platform.**

---

<p align="center">
  <img src="docs/screenshots/tour-clean.gif" alt="Notepatra tour: the Welcome screen, C++ source with syntax highlighting, then Project Search streaming results" width="900">
  <br><sub>A real capture, not a mockup: Welcome, the editor, then Project Search streaming results.</sub>
</p>

<p align="center">
  <strong>~23 MB</strong> bare binary &nbsp;·&nbsp; <strong>238</strong> file types &nbsp;·&nbsp; <strong>82</strong> lexers &nbsp;·&nbsp; <strong>136</strong> MCP tools &nbsp;·&nbsp; <strong>10</strong> interface languages &nbsp;·&nbsp; <strong>21</strong> keyboard layouts &nbsp;·&nbsp; <strong>~1.86 GB</strong> full-load limit &nbsp;·&nbsp; <strong>0</strong> Electron
</p>

---

## Features

The headliners first. Every feature has a deep dive in [`guide/`](guide/README.md); the full manual is at [notepatra.org/docs](https://notepatra.org/docs.html).

### Native, tiny, fast: C++ and Rust in ~23 MB

No Electron, no bundled browser, no runtime to warm up. A Qt5 + QScintilla front end over a Rust core that memory-maps your files, searches with Aho-Corasick and diffs with Myers. **238 file extensions** map to **82 language lexers**, in Light, Dark or Monokai.
[Read more →](guide/FEATURES.md#editor--battle-tested-basics-done-right)

### AI built in, local-first

An AI assistant in a side dock (`Ctrl+Shift+A`) that runs on **your** machine by default. The backend dropdown ships **6 entries**: Ollama and llama.cpp locally, plus OpenRouter, Ollama Cloud, OpenAI and Azure OpenAI when you want a frontier model. Three modes: **Chat**, **Coding** (Ask, Compose with a review pane, or Agent with an approval card per write and per project command it runs) and **Data**. No telemetry, no subscription, no mandatory API key, and an **AI Interaction Log** that keeps a local record of every prompt and response for you to audit.
[Read more →](guide/AI.md)

### MCP: let your AI assistant drive the editor

`notepatra-mcp` plugs Claude Desktop, Claude Code, OpenAI Codex and any MCP client into the running editor: **136 tools** across editing, tabs, search, Git, SQL, Noter, diagrams and REST. Reading is free; **every write shows an Approve / Deny card inside Notepatra** and does nothing until you click. One line to connect: `claude mcp add notepatra -- notepatra-mcp --socket`, or install the one-click `.mcpb` bundle in Claude Desktop.
[Read more →](guide/MCP.md) · [notepatra.org/mcp](https://notepatra.org/mcp.html)

### The interface in 10 languages, switched live

English, हिन्दी, 日本語, 한국어, Français, Español, Deutsch, Português (Brasil), 简体中文 and Русский. Change it in Preferences (on a Mac: **Notepatra › Preferences…** or ⌘,) and the whole app follows at once: **no restart**, nothing lost. Hindi goes further, with Devanagari digits in the status bar and search counts.
[Read more →](guide/LANGUAGES.md#the-interface-in-10-languages)

<p align="center">
  <img src="docs/screenshots/lang/hi-main.webp" alt="Notepatra with the Hindi interface" width="32%">
  <img src="docs/screenshots/lang/ja-ai.webp" alt="The AI panel in Japanese" width="32%">
  <img src="docs/screenshots/lang/ru-find.webp" alt="Find and Replace in Russian" width="32%">
</p>

### Type any script on any keyboard: phonetic typing

Press `Ctrl+Shift+Space` and type in Latin letters: `kaam` becomes काम, `privet` becomes привет, `ni3` becomes nǐ. Hindi and eight more Indian languages, Russian, Korean Hangul, Japanese kana, Chinese pinyin with tones, and French, Spanish, German and Portuguese accents. Hindi also gets **word suggestions** from your documents and a 50,000-word list.
[Read more →](guide/LANGUAGES.md#phonetic-typing)

### A built-in On-Screen Keyboard, everywhere

`Ctrl+Alt+K` opens a keyboard with **21 layouts**, from InScript for nine Indian languages to AZERTY, QWERTZ, ЙЦУКЕН, Korean 2-set and Japanese kana. It types into **every text field, every dialog and the terminal**; click its keys or type on your own keyboard and it maps each key to the layout. Float it, fade it, or dock it.
[Read more →](guide/LANGUAGES.md#on-screen-keyboard)

### Data analyst and charts

Switch the AI dock to **Data** and ask questions of your CSVs and databases in plain English. The model runs real SQL (CSV files load into in-memory SQLite), reports findings, and draws native charts inline, on every build and every platform. Any statement that changes data waits for your approval. The **Full** build adds the DuckDB engine everywhere, plus inline Vega-Lite charts on Linux and Windows.
[Read more →](guide/DATA.md)

### Diagrams from text

Flow charts, ER diagrams and system designs from a tiny `.npd` text format that diffs cleanly in Git. Describe one in plain English and a local model writes it (you review before it lands), start from a template, or **Import Mermaid**. About 55 hand-drawn icons, groups, notes and legends; export to PNG, JPEG and PDF. Native rendering in the default binary on every platform.
[Read more →](guide/FEATURES.md#diagram-tool--flow--er--system-diagrams-from-text-npd)

### Big files, no drama

Rust memory-mapped loading opens files up to **~1.86 GB** fully; anything larger opens truncated and read-only instead of hanging. Past 50 MB, Notepatra turns off the heavy features automatically so the file stays editable. Project Search streams line by line, so a 2 GB log searches like a 2 KB script.
[Read more →](https://notepatra.org/docs.html#editor-basics)

### Search that finds anything

**Find & Replace** in normal, extended (`\n`, `\t`, `\xNN`) or regex mode, in one document or every open tab, or across folders with Find in Files. **Project Search** (`Ctrl+Shift+G`) streams file names and contents across a whole folder live, with the exact `line:col` of every hit; double-click to land on the character. Literal search runs on Aho-Corasick in the Rust core, so a 2 GB log searches like a 2 KB script.
[Read more →](guide/FEATURES.md#search--find-anything-anywhere)

### A full toolbox, no plugins needed

- **Password Generator and Key Gen:** passwords, passphrases from a built-in 2,048-word list, and real OpenSSH key pairs (Ed25519, ECDSA, RSA) from the operating system's random source. **Quantum-safe** in one click: 256 bits (40 characters or 24 words), with the bits left against a quantum computer shown under the strength. Nothing is kept unless you save it, and nothing reaches AI or MCP.
- **Fixers and formatters:** JSON Fix + Format, HTML and SQL formatters and the Bracket fixer, each listing every change with line and column.
- **Encode, hash, convert:** Base64 and URL encode/decode; MD5, SHA-1, SHA-256 and SHA-512; case conversion; sort and de-duplicate lines; ISO 8601 timestamps.
- **And more:** side-by-side Compare, a REST client for `.http` files, a Hex editor, Markdown tools and a crosshair pixel measure.

[Read more →](guide/FEATURES.md#password-generator-and-key-gen--passwords-passphrases-and-ssh-keys)

### Signed, verified, and private

Every release ships SHA-256 checksums, **cosign (Sigstore) signatures** and **SLSA build provenance**, and the install scripts refuse a download that does not match. No telemetry, no analytics. Need a hard guarantee? The **Local AI build** physically cannot reach a public AI endpoint.
[Read more →](guide/INSTALL.md#verify-your-download) · [SECURITY.md](SECURITY.md)

---

### Everything else, built in

<table>
<tr><th>Feature</th><th>What you get</th></tr>
<tr><td><b>JSON tools</b></td><td>Format and Minify change whitespace only. <b>Fix + Format</b> repairs trailing commas, comments, single quotes and unquoted keys, lists every change with line and column, and refuses to guess. <b>AI Fix</b> for the rest. <a href="guide/FEATURES.md#json-tools-inbuilt">More →</a></td></tr>
<tr><td><b>HTML tools</b></td><td>Re-indent or minify without touching anything a browser renders; mis-nested or stray tags are reported with line and column, never rewritten.</td></tr>
<tr><td><b>SQL formatter</b></td><td>UPPERCASE or lowercase keywords and your indent width, for T-SQL, PL/SQL, MySQL, PostgreSQL and SQLite. If formatting would change a word, you get your input back unchanged.</td></tr>
<tr><td><b>Bracket fixer</b></td><td>Every unmatched <code>()</code> <code>[]</code> <code>{}</code> and shell <code>if</code>/<code>fi</code> pair, with line and column; Auto-Fix inserts the missing closer and never touches balanced code.</td></tr>
<tr><td><b>Compare</b></td><td>Side-by-side diff of two tabs or a tab and a file, with word-level highlighting inside changed lines, an overview bar, ignore-whitespace/case options and per-hunk Stage / Revert. <a href="guide/FEATURES.md#compare--diff-inbuilt">More →</a></td></tr>
<tr><td><b>Tahni (git)</b></td><td>Tahni, the Git™ client built into Notepatra: a 4-step guide for a new repository, a Simple mode that saves versions and brings old ones back, and a Full mode that shows one task at a time, with branches, history rewriting, stash and conflict resolution. <b>Undo for every action</b> in the activity log, a typed word before anything is deleted, <b>Trust this server?</b> with the key's fingerprint for a server met the first time, commits made in another terminal show up by themselves, and a change gutter marks edited lines. A changed Word or Excel file shows what changed in its paragraphs, tables, cells and formulas. <a href="guide/FEATURES.md#tahni-the-git-client">More →</a></td></tr>
<tr><td><b>Database connections</b></td><td>Saved connections with presets for SQL Server, Azure SQL, PostgreSQL, MySQL / MariaDB, SQLite and DuckDB (Full), a Test button and a schema browser. <a href="guide/DATA.md#database-connections">More →</a></td></tr>
<tr><td><b>Noter</b> (<code>Ctrl+Alt+N</code>)</td><td>Meeting notes that turn into reminders: AI Extract pulls the summary, action items, decisions and risks, and due tasks pop up as desktop notifications while Notepatra runs. Plain local files, no account. <a href="guide/FEATURES.md#noter--meeting-notes-that-turn-into-reminders-ctrlaltn">More →</a></td></tr>
<tr><td><b>REST client</b> (<code>Ctrl+Shift+R</code>)</td><td>Run <code>.http</code> / <code>.rest</code> files with <code>{{variables}}</code> and environments, import and copy cURL, pretty JSON responses, and a history that redacts secrets.</td></tr>
<tr><td><b>Preview pane</b> (<code>Ctrl+Shift+V</code>)</td><td>Live Markdown and HTML, Jupyter notebooks, and <code>.sql</code> files run as cells against a scratch database or a saved connection.</td></tr>
<tr><td><b>Markdown tools and Hex editor</b></td><td>Turn a selection into a table, list or code block, or HTML into Markdown; view any binary file as a colour-coded hex dump.</td></tr>
<tr><td><b>Emoji &amp; Symbols</b> (<code>Ctrl+Shift+;</code>)</td><td>Search emoji and symbols by name, pick a skin tone, insert at every caret. Type <code>20B9</code>, press <code>Alt+X</code>, get ₹. <a href="guide/LANGUAGES.md#emoji--symbols-and-altx">More →</a></td></tr>
<tr><td><b>Built-in terminal</b> (<code>Ctrl+`</code>)</td><td>Your real shell in a tab, with colours and a Stop button; interactive tools such as <code>python</code>, <code>psql</code> and <code>ssh</code> run inline on Linux and macOS.</td></tr>
<tr><td><b>Sessions and crash recovery</b></td><td>Reopen tomorrow to the same files, cursors and window; unsaved work is saved every 5 seconds and comes back after a crash. Files changed on disk are detected.</td></tr>
<tr><td><b>Encodings and Unicode</b></td><td>UTF-8, UTF-16 and UTF-32 with BOM detection, Windows code pages; reload or convert from the Encoding menu or the status bar. Saving in an encoding that cannot hold your text stops and offers UTF-8 instead of writing <code>?</code>.</td></tr>
<tr><td><b>Macros and everyday editing</b></td><td>Record and replay macros, folding, bookmarks, auto-complete, brace matching, colour-tagged tabs, File Explorer, Function List, hash tools, Insert Date/Time and a clickable status bar. <a href="guide/KEYBOARD-SHORTCUTS.md">Shortcuts →</a></td></tr>
<tr><td><b>Plugins</b></td><td>Drop a <code>.so</code>, <code>.dylib</code> or <code>.dll</code> in the plugins folder: a two-function C API is all it takes. <a href="#plugins">More →</a></td></tr>
<tr><td><b>Safe in-app updater</b></td><td>Downloads the right package, checks its SHA-256 and hands it to your OS installer. A failed or cancelled update leaves your install untouched. <a href="#stay-up-to-date">More →</a></td></tr>
<tr><td><b>Lite, Full or Local AI</b></td><td>Lite is the small default; Full adds DuckDB (and inline Vega-Lite charts on Linux and Windows); Local AI is the cloud-free build for regulated teams. <a href="#install">More →</a></td></tr>
<tr><td><b>Every platform</b></td><td>Linux x64 and ARM64 (tar.gz, .deb, .rpm; AppImage on x64), macOS on Apple Silicon (DMG), Windows x64 (MSI, installer, portable zip). One codebase, the same features.</td></tr>
</table>

---

## Why not just use...?

| Editor | Download size | Native | Local AI | Built-in JSON fixer | 2 GB files | On-screen keyboard + phonetic typing | Linux | Win | Mac | Free |
|---|---|---|---|---|---|---|---|---|---|---|
| **Notepatra** | **10.1 MB**\* | **✓ C++/Rust** | **✓ Ollama** | **✓ regex + AI** | **✓ Rust mmap** | **✓ built in** | **✓** | **✓** | **✓** | **✓ GPL-3** |
| Notepad++ | ~4 MB | ✓ | ✗ | plugin only | ✗ | ✗ | ✗ | ✓ | ✗ | ✓ |
| VS Code | ~300 MB | ✗ Electron | extension | extension | ✗ | ✗ | ✓ | ✓ | ✓ | ✓ |
| Vim / Neovim | ~3 MB | ✓ | ✗ | ✗ | ✓ | Keymaps only | ✓ | ✓ | ✓ | ✓ |
| Sublime Text | ~30 MB | ✓ | ✗ | ✗ | ✓ | ✗ | ✓ | ✓ | ✓ | $99 |
| Kate | ~30 MB | ✓ | ✗ | ✗ | ✓ | ✗ | ✓ | ✓<sup>‡</sup> | Nightly | ✓ |

> \* *Linux x64 download for v0.1.144 (Qt comes from the system). The macOS DMG (34.6 MB) and Windows MSI (55.8 MB) bundle Qt. The bare `notepatra` executable is 16–23 MB, depending on the platform.* <sup>‡</sup> *Kate on Windows: from the Microsoft Store.*

---

## Install

**Linux / macOS:**
```bash
curl -fsSL https://notepatra.org/install.sh | sh
```

**Windows (PowerShell):**
```powershell
irm https://notepatra.org/install.ps1 | iex
```

That's it. The script detects your OS, downloads the right build, **verifies its SHA-256 and refuses to install on a mismatch**, adds Notepatra to PATH and creates shortcuts.

### Or download manually — [Latest release: v0.1.144](https://github.com/singhpratech/notepatra/releases/latest)

Latest v0.1.144 download sizes:

| Platform | Download | Size | What's inside |
|---|---|---|---|
| **Linux x64** | [`.tar.gz`](https://github.com/singhpratech/notepatra/releases/latest) | **10.1 MB** | The bare `notepatra` binary; Qt5 comes from your distro. Also `.deb`, `.rpm` and AppImage. |
| **Linux ARM64** | [`.tar.gz`](https://github.com/singhpratech/notepatra/releases/latest) | **9.7 MB** | The same for `aarch64`. Also `.deb` and `.rpm`. |
| **macOS Apple Silicon** | [`.dmg`](https://github.com/singhpratech/notepatra/releases/latest) | **34.6 MB** | `Notepatra.app` with Qt bundled. Drag to Applications. |
| **Windows x64 (MSI)** | [`.msi`](https://github.com/singhpratech/notepatra/releases/latest) | **55.8 MB** | Per-machine install with file associations and PATH. Best for SCCM and fleet deploys. |
| **Windows x64 (installer)** | [`.exe`](https://github.com/singhpratech/notepatra/releases/latest) | **37.2 MB** | Per-user setup, listed in Settings → Apps. |
| **Windows x64 (portable)** | [`.zip`](https://github.com/singhpratech/notepatra/releases/latest) | **42.4 MB** | Unzip and run anywhere; no installer, no registry. |

**Lite, Full and Local AI.** These are the default **Lite** builds. Each release also ships a **Full** variant (`-full`) that bundles the DuckDB engine on every platform, plus inline Vega-Lite charts on Linux and Windows (macOS Full is DuckDB-only); on Windows it also comes as `notepatra-full-<version>.msi`. The cloud-free **Local AI** build (`notepatra-local-ai`, `.deb` and `.msi`) physically refuses public AI endpoints while local and LAN models keep working.

Fleet and silent installs (`msiexec /quiet`, `.deb`, `.rpm`, AppImage), the Local AI build, macOS first-launch steps and installed sizes: **[guide/INSTALL.md](guide/INSTALL.md)**.

### Verify your download

```bash
sha256sum -c SHA256SUMS --ignore-missing          # checksum
gh attestation verify notepatra-linux-x64.tar.gz --owner singhpratech   # SLSA provenance
```

Every artifact is also cosign-signed (keyless, Sigstore). The full commands are in [guide/INSTALL.md](guide/INSTALL.md#verify-your-download); the threat model and disclosure policy are in [SECURITY.md](SECURITY.md).

### Stay up to date

Notepatra tells you when a new release is out. Click **Download** and it fetches the package for your OS and architecture (on Windows, the same kind of package your copy was installed with), checks its SHA-256 against the release's `SHA256SUMS`, and hands it to your OS installer. Notepatra never rewrites its own binary, so a failed, cancelled or mismatched download leaves your install exactly as it was. [How it works →](guide/INSTALL.md#stay-up-to-date--safe-in-app-updater)

---

## Build from source

```bash
git clone https://github.com/singhpratech/notepatra.git && cd notepatra
./build.sh            # Rust core + app → build/notepatra
./build.sh --tests    # also builds and runs the regression suite
```

Needs Qt 5, QScintilla, CMake and stable Rust. Per-platform steps (including Windows with MSVC), the architecture and the test suite: **[guide/BUILD.md](guide/BUILD.md)**.

**Tests.** **177 test suites** run in CI on the Lite build (Full adds the DuckDB and Noter-export suites), from lexers and formatters to the updater, the MCP bridge and a real `MainWindow` driven offscreen; the AI-backend tests pass with no model running.

---

## Plugins

Drop a shared library (`.so` / `.dylib` / `.dll`) into the `plugins` folder of your Notepatra config directory and restart. Export two C functions and you have a plugin:

```cpp
extern "C" {
    const char* notepatra_plugin_name() { return "My Plugin"; }
    char* notepatra_plugin_run(const char* text, int len) { /* return malloc'd text, or NULL */ }
}
```

Folders per OS, the optional hooks and build commands: **[guide/PLUGINS.md](guide/PLUGINS.md)**.

---

## Releases

Notepatra follows [Keep a Changelog](https://keepachangelog.com/) and [Semantic Versioning](https://semver.org/). Every release is tagged, signed, and published to GitHub Releases with binaries for Linux x64, Linux ARM64, macOS Apple Silicon, and Windows x64.

<!-- The three newest releases. scripts/bump_version.sh adds each new row here and in
     guide/RELEASES.md, and keeps only the newest three rows in this table. -->
| Version | Date | Highlights |
|---|---|---|
| [**v0.1.144**](https://github.com/singhpratech/notepatra/releases/tag/v0.1.144) | 2026-12-31 | **Tahni on Windows: SSH key passphrases and GitLab first-contact trust now work; HTTPS Personal Access Token sign-in works for GitHub, GitLab, Bitbucket, Gitea/Forgejo, Azure DevOps, and any HTTPS Git server, with built-in Connect/Clone token fields and end-to-end Clone/Connect auth tests.** |
| [**v0.1.143**](https://github.com/singhpratech/notepatra/releases/tag/v0.1.143) | 2026-12-30 | **Tahni redesigned for laptop screens: one task at a time, Focus, and a ⋯ menu on every row; Trust this server? for GitLab and any server met for the first time; type the word before anything is deleted or undone, and discarded work kept for at least 14 days.** |
| [**v0.1.142**](https://github.com/singhpratech/notepatra/releases/tag/v0.1.142) | 2026-12-28 | **Tahni signs in with the SSH key you choose, from any folder, and asks for its passphrase; quantum-safe passwords and passphrases; and Insert in the Password Generator always opens a new tab.** |

Every release since v0.1.0 is in **[guide/RELEASES.md](guide/RELEASES.md)**; every change is in the [CHANGELOG](CHANGELOG.md) and on the [version history at notepatra.org](https://notepatra.org#versions).

---

## Documentation

| Guide | What's in it |
|---|---|
| [Features in depth](guide/FEATURES.md) | The editor, search, formatters, Compare, Git, Password Generator, Noter, Diagrams |
| [AI assistant](guide/AI.md) · [MCP](guide/MCP.md) · [Data](guide/DATA.md) | Backends and modes; all 136 tools by tier; Data analyst, charts and databases |
| [Languages and typing](guide/LANGUAGES.md) | 10 interface languages, phonetic typing, On-Screen Keyboard, Emoji & Symbols |
| [Keyboard shortcuts](guide/KEYBOARD-SHORTCUTS.md) · [Install](guide/INSTALL.md) · [Build](guide/BUILD.md) · [Plugins](guide/PLUGINS.md) | The practical side |
| [notepatra.org/docs](https://notepatra.org/docs.html) · [MCP reference](https://notepatra.org/mcp.html) | The full manual |

---

## Acknowledgments

Notepatra is an original product. This section names the open-source libraries and runtimes it depends on — the people maintaining them deserve credit.

- **[Qt](https://www.qt.io/)** — the cross-platform C++ GUI framework.
- **[Scintilla](https://www.scintilla.org/) / [QScintilla](https://riverbankcomputing.com/software/qscintilla/)** (Neil Hodgson, Riverbank Computing) — the text-editing control.
- **[Rust](https://www.rust-lang.org/) + [Cargo](https://doc.rust-lang.org/cargo/)** — the language and toolchain for the Rust core (search, diff, formatters, hashing, encoding).
- **[aho-corasick](https://crates.io/crates/aho-corasick)** (BurntSushi) — the literal-search engine behind Project Search.
- **[regex](https://crates.io/crates/regex)**, **[sqlformat](https://crates.io/crates/sqlformat)**, **[sqlparser](https://crates.io/crates/sqlparser)** — regex and SQL dialect handling.
- **[Ollama](https://ollama.com/), [llama.cpp](https://github.com/ggerganov/llama.cpp), [OpenRouter](https://openrouter.ai/), [OpenAI](https://openai.com), [Azure OpenAI](https://azure.microsoft.com/en-us/products/ai-services/openai-service)** — AI inference backends Notepatra speaks to over standard HTTP APIs.
- **[Sigstore](https://www.sigstore.dev/) / [Cosign](https://www.sigstore.dev/) / [SLSA](https://slsa.dev/)** — keyless signing and build provenance for every release.
- **[Unicode CLDR](https://cldr.unicode.org/)** and **[FrequencyWords](https://github.com/hermitdave/FrequencyWords)** — emoji names and the Hindi word list.

Thanks also to the ~200 transitive crates in `rust-core/Cargo.lock` and the broader Qt / QScintilla ecosystem maintainers.

---

## License

Notepatra is free software under the **[GNU General Public License v3.0](LICENSE)**: use it anywhere, read it, change it, and share your changes under the same license. It is provided **as is, with no warranty**. The plain-English summary, the warranty and liability terms, and the licenses of the bundled third-party components (Qt, QScintilla, Rust crates, Qt translations, Unicode data, the Hindi word list) are in **[guide/LICENSING.md](guide/LICENSING.md)**.

---

<p align="center">
  <strong>Envisioned by Prateek Singh.</strong>
</p>
<p align="center">
  <em>"I didn't build Notepatra because the world needed another text editor.<br>I built it because every developer — on Linux, Windows, or Mac — deserves one that's fast, free, and smart."</em>
</p>

<p align="center">
  © 2026 Prateek Singh. All rights reserved.<br>
  Source code licensed under <a href="LICENSE">GNU General Public License v3.0</a>.
</p>
