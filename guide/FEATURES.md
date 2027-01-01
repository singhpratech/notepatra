# Notepatra features in depth

The detail behind the README showcase: the editor, search, the built-in formatters and fixers, Compare, Git, the Password Generator, Noter and the Diagram tool. The AI assistant, MCP, languages and typing have their own pages: [AI.md](AI.md), [MCP.md](MCP.md), [LANGUAGES.md](LANGUAGES.md).

## Editor — Battle-tested basics done right
- **238 file extensions** mapped to **82 language lexers** — Python, C/C++, C#, Java, Kotlin, JavaScript, TypeScript, Rust, Go, Swift, Dart, Solidity, Zig, Vala, Hack, Julia, R, Protobuf, F#, HCL/Terraform, Thrift, GraphQL, GDScript, Nim, Cython, Mojo, Crystal, Elixir, Scala, Groovy, Apex, SQL (6 dialect presets), HTML, CSS, JSON, JSON5, YAML, TOML, Markdown, Bash, Fish, Nushell, Fortran, VHDL, Verilog, MATLAB, LaTeX, BibTeX, Jinja, Liquid, Twig, Dockerfile, DotEnv, Gitignore, and more. Rust / Go / Swift / Kotlin / TypeScript / PowerShell ship as Notepatra-local lexers (not just C-family fallbacks)
- **Tabbed editing** — drag, reorder, middle-click close, double-click empty area for new tab
- **Tab right-click menu** — Close, Close All BUT This, Close All to the Left/Right, Close All, Save, Save As, Rename, Copy Full Path, Copy Filename, Copy Directory Path, Open Containing Folder, Open Terminal Here, Read-Only toggle, **Color Tag** (7 named colors + custom + Remove)
- **3 themes** — Light, Dark, Monokai, or *System (follow OS)* (Settings > Theme)
- **Session persistence** — close Notepatra, reopen tomorrow, same files, same cursor positions, same window size
- **Crash recovery** — if Notepatra crashes (it shouldn't, but life happens), your unsaved work is recovered on next launch
- **File change detection** — someone else edits your file? Notepatra asks: reload or keep yours?
- **2 GB file support** — memory-mapped I/O via Rust; files up to ~1.86 GB load fully, larger open truncated + read-only
- **Double-click word highlight** — double-click any word, all occurrences light up in orange
- **Ctrl+B brace matching** — jump between matching `{}` `[]` `()`, highlights both braces + selects everything between
- **Macro recording** — Start Recording (Ctrl+Shift+M), Stop, Playback (Ctrl+Shift+P), Run Multiple Times, Save/Load macros
- **Code folding**, **bookmarks**, **auto-complete**, **indent guides**, **line numbers**
- **Custom scrollbars** — clean, modern, rounded

## Search — Find anything, anywhere
- **Project Search (`Ctrl+Shift+G`)** — recursive search across **file names AND file contents** in any text-based file. Any size, any language (Python, SQL, C/C++, JS/TS, Rust, Go, HTML, JSON, YAML, Markdown, logs, config). Streams line-by-line so a 2 GB log searches the same as a 2 KB script. Each match shows exact `line:col` coordinates — double-click to jump the caret to the character.
- **5-tab Find/Replace dialog** — Find, Replace, Find in Files, Mark, Go to
- **3 search modes** — Normal, Extended (`\n`, `\r`, `\t`, `\xNN`), Regular expression
- **Find All in Current Document** — results appear in bottom panel, double-click any result to jump to that exact line
- **Find All in All Opened Documents** — search across every open tab at once
- **Replace All in All Opened Documents** — one click, every file updated
- **Find in Files** — search entire directories recursively with file filters
- **Mark All** — highlight every occurrence with visual indicators
- **Aho-Corasick search engine** (Rust) — faster than regex for literal patterns

## Built-in tools — formatters, fixers, Compare, Git

Every built-in tool opens in its own tab. Real UI, not just a menu click.

### JSON Tools (inbuilt)
| Button | What it does |
|---|---|
| **Format** | Pretty-print changing whitespace only: key order, duplicate keys, number text (`1.0`, `-0`, 30-digit integers) and escapes are kept byte for byte. Invalid JSON is left untouched and the error says where (`line 3, column 7: expected ',' or ']' ...`) |
| **Minify** | Compact to one line (whitespace between tokens only; never inside strings) |
| **Fix + Format** | Rust-powered repair of unambiguous faults — trailing commas, `//` / `/* */` comments, single or curly quotes, unquoted keys, Python `True`/`False`/`None`, raw line breaks in strings, a missing `:` or a missing `,` at a line end. The output is only the repaired JSON; the status banner summarises the changes and its tooltip lists every one with its line and column. When the right repair would be a guess (unclosed brackets at the end: missing closer or truncated file?, `NaN`, a stray `]`) it changes nothing and says exactly where |
| **AI Fix (Ollama)** | Sends truly broken JSON to your local AI — fixes what regex can't |

### HTML Tools (inbuilt)
| Button | What it does |
|---|---|
| **Format (2/4 spaces)** | Re-indent changing only whitespace a browser does not render (`<pre>`, `<textarea>`, scripts and spaces between inline elements are kept). A document it cannot follow exactly (mis-nested or stray tags, server-side code, ...) is left unchanged and the banner says what and where (line, column) |
| **Minify** | Remove only unrendered whitespace, same rules |
| **Check + Format** | The same check, then 2-space re-indent; it never adds or rewrites tags |
| **AI Fix (Ollama)** | AI repairs broken nesting, malformed tags, missing attributes |

### Bracket Tools (inbuilt)
| Button | What it does |
|---|---|
| **Check** | Line and column of every unmatched `()` `[]` `{}` (brackets in strings, comments, templates, regexes and heredocs are skipped); shell `if`/`fi`, `case`/`esac`, `do`/`done` mismatches. Reported in the status banner (hover for the full list); the text is not changed |
| **Auto-Fix** | Inserts missing closers and removes stray ones — nothing else — and lists each change with its line and column. Balanced code is never touched |
| **AI Fix (Ollama)** | Sends the code to your local AI with a prompt to fix only bracket, paren, brace and keyword-pair mismatches; check the result with Show Diff |

### SQL Formatter (inbuilt)
- Format with **UPPERCASE** or **lowercase** keywords
- Configurable indent width
- Supports T-SQL, PL/SQL, MySQL, PostgreSQL, SQLite

### Compare / Diff (inbuilt)
- Pick **any two tabs** or **any tab vs file on disk**
- Side-by-side **Scintilla editors** with a ComparePlus-style **overview/nav bar**
- `+` green for added, `-` red for deleted, `#` amber for changed
- **Word-level LCS intra-line diff** — within a changed line, the specific
  *tokens* that were removed are highlighted in red on the left pane; the
  tokens that were added are highlighted in green on the right pane. Works
  on actual word boundaries, not just common-prefix/suffix.
- **Dark-mode aware** — colours track your Notepatra theme (Light / Dark /
  Monokai) so diffs stay readable on both black and white backgrounds.
- **Prev/Next diff** navigation, inline overview-bar jump
- **Ignore whitespace**, **ignore case**, **ignore empty lines** checkboxes
- **Unlock for editing** mode — edit either pane and re-diff in place
- Powered by Rust Myers diff (line-level) + C++ LCS (word-level)
- **Visual UX inspired by [ComparePlus](https://github.com/pnedev/comparePlus) by Pavel Nedev** — credit where credit is due.

### Tahni, the Git™ client
*Tools > Tahni (`Ctrl+Alt+G`), or the **Tahni** button on the toolbar.* Tahni (टहनी, "twig") opens the current file's repository in a tab, "Tahni · *repo*". It drives the `git` program, so git must be installed.
- **Simple and Full** — Simple saves versions and brings old ones back: **Save a version** with an optional note, a timeline of saved versions, **See changes**, and **Restore this version** (your current state is saved first). Full adds branches, remotes, tags, stashes, the history graph and history rewriting.
- **One task at a time** *(new in v0.1.143)* — Full mode picks a task in a row at the top, and each gets the whole width: **History** (graph lines, branch labels and columns, with the selected version's details beside it), **Changes** (with a count), **Branches** (branches, servers, tags and stashes), **Connect**, **Terminal** and **Activity**. Simple mode keeps the log and terminal at the bottom. **Focus** (the Focus button or `Ctrl+Alt+F`, `⌘⌥⇧F` on macOS) hides the bar above and the guide so the task gets the whole tab; `Esc` brings them back. **Connect** gathers the servers this repository syncs with, **Connect…**, **SSH key…** and **Clone a repository…**. A **⋯** button on the row under the mouse in History, Changes and Branches opens the same menu as a right-click. A version's buttons (Checkout, Revert, Cherry-pick, Tag, Reset) stay in sight on a short screen, and every button in Tahni and its dialogs has a tooltip.
- **A 4-step guide** for a new repository: tell git who you are, connect a host, save your first version, upload it.
- **Undo for every action** — the activity log (the **Activity** task in Full mode, at the bottom in Simple mode) lists each action, the git commands it ran and what changed, and **Undo** takes it back: a commit, merge, pull, stash, branch switch, reset or history rewrite. Commits that are already on the server are not taken back quietly: Undo refuses and suggests **Revert**, which undoes them with a new commit.
- **Type the word** *(new in v0.1.143)* — before Tahni deletes or throws away anything (Discard, Discard all, Delete branch, Delete on server, Delete tag, Remove remote, Drop stash, Abort, Switch anyway), you type **delete**; Undo asks for **undo**. In another interface language the word is translated, and the English word always works too.
- **See it before it happens** *(new in v0.1.143)* — Undo always shows what it puts back first, with Cancel as the default (Enter no longer runs it straight away). Commit says what it will do, for example "Commit will save the 2 ticked files as a new version on main; the other changes stay as they are." Merge lists the branch's commits that yours doesn't have before you press it. After an action that can be undone, Undo sits next to its message.
- **Nothing is lost** — files and staged changes an action replaces are kept where git can find them, and survive git's own clean-up, so an Undo still works later.
- **14 days** *(new in v0.1.143)* — discarded work (Discard, Discard all, Switch anyway, a hard reset) and every Undo's safety copy are kept for at least 14 days, however many actions come after; before, the oldest went once the log passed 1,000 actions.
- **Crash-safe** — if Notepatra or git stops half-way, the next start says what was interrupted and lets you continue, abort or undo it. A lock file git left behind is explained, never deleted for you.
- **Conflicts** — a banner names both sides: **Keep mine**, **Keep theirs**, **Open in editor**, **Mark resolved**, then **Continue** or **Abort**.
- **History** — reword, squash, drop, reorder or split commits; checkout, revert, cherry-pick, tag or reset at any commit. History loads as you scroll, so long histories open quickly.
- **Your terminal** — your own terminal, open in the repository (the **Terminal** task in Full mode, at the bottom in Simple mode); commits, rebases and branch changes made in any other terminal show up within 2 seconds.
- **Keyboard** — every control is reachable with Tab; Enter on a branch switches to it; Shift+F10 or the Menu key opens a list's menu; `Ctrl+Enter` commits.
- **Sign-in** — fetch, pull, push and clone use your SSH key or git's credential manager, and a password or token inside a server address is masked in the log.
- **SSH keys, any name, any folder** *(new in v0.1.142)* — Connect and Clone list every private key in `~/.ssh` whatever it is called, and **Browse…** picks one from any other folder. The choice is saved for the repository (git's `core.sshCommand`, so your terminal uses it too) and can be undone in History; a remote's right-click menu has **SSH key…** to change it later. A key locked with a passphrase opens **Unlock SSH key** when ssh needs it: the passphrase is checked against the key file before ssh gets it, goes to ssh over a private one-time channel (never a file, a command line or the log), and is kept in memory until you quit only if you tick **Remember**. A key file other people can read, which ssh refuses, is flagged with a **Make it private** button. Choosing a key changes only the key in `core.sshCommand`: your own ssh program and options stay. The dialog needs OpenSSH 8.4 or later; with an older ssh, Tahni signs in as before (load a locked key into ssh-agent).
- **HTTPS Personal Access Tokens** *(new in v0.1.144)* — Connect and Clone accept an optional masked **Access token** (with a Show toggle and a direct link to GitHub, GitLab, Bitbucket, Gitea/Forgejo, or Azure DevOps Access Tokens pages), and Fetch, Pull, Push, Test connection, and Clone open **Sign in to Git server** (`GIT_ASKPASS`) whenever an HTTPS server asks for credentials. Tokens pass over a private one-time channel (never written into remote URLs, `.git/config`, or logs), can be remembered for the session or saved to git's system credential helper, and are evicted automatically on HTTP 401/403 errors.
- **Trust this server?** *(new in v0.1.143; Windows Git for Windows `ssh`/`ssh-keyscan` + `Program Files` short-path askpass fixed in v0.1.144)* — when ssh doesn't know a server yet, Fetch, Pull, Push, Test connection and Clone notice it before any passphrase is asked for. Tahni reads the server's key, shows its fingerprint and asks **Trust this server?**, with Cancel as the default. For GitLab.com and GitHub.com it says whether the key matches the fingerprint they publish; a key that doesn't match can't be trusted from Notepatra. **Trust and continue** records the server in `known_hosts` (the same file your terminal uses) and runs your action again, which goes on to your key's passphrase. A server whose key is no longer the one this computer trusted is refused and never offered. Servers on another port (`ssh://git@host:2222/…`) and IPv6 addresses work, and Tahni follows `~/.ssh/config` for a server's real name, port and `known_hosts` file.
- **Word and Excel compare** — a changed `.docx` or `.xlsx`, among your changes or inside any commit, shows what changed in its content: paragraphs, headings, lists, tables and text boxes for Word; cell values and formulas, sheet by sheet, for Excel. What is not compared (Word headers, footers, footnotes, comments and formatting; Excel formatting, comments, charts and merged cells) is said on the page.
- **Git gutter** — green/yellow/red markers in the editor margin for changed lines.
- **MCP** — every Tahni action is also an MCP `git_*` tool, behind the same Approve/Deny card; each change lands in the same activity log, and `git_undo` reverses it.



## Password Generator and Key Gen — passwords, passphrases and SSH keys

*Tools > Password Generator — Passwords / Passphrases / SSH keys.* An honest entropy figure, and real OpenSSH key pairs.

A generator built into the binary, opened from the **Password** button on the Built-in Tools toolbar (third, immediately after **AI**) — press it again while the tab is focused and the tab closes. A **left rail** switches between three pages: **Password**, **Passphrase** and **SSH key** (`Alt+1` / `Alt+2` / `Alt+3`). It ships in **every build, including the default Lite binary** and works fully offline: no network, no download, no backend, no AI.
- **Password** — random characters, 4–256 (default 20) from a-z / A-Z / 0-9 / a 27-character symbol set, plus a free-text field for any extra characters you want, with optional *exclude look-alikes* (drops `0 O 1 l I`) and *at least one from each set* (on by default). The symbol set deliberately omits the quotes, backslash, backtick, pipe and space — the characters that break a password pasted into a shell command, a YAML file or a database connection string.
- **Passphrase** — 3–24 words (default 6) from a **2,048-word list compiled into the binary** (no dictionary file is read at runtime), so each word is worth exactly **11 bits** and six words is 66 bits; pick a hyphen / period / underscore / space / no separator, optionally capitalise each word or append two digits. Both text modes generate **1 to 100** independent values at once, with Generate · Copy · **Insert into a new tab** (never into a file you have open; since v0.1.142).
- **SSH key** — a real OpenSSH key pair, generated locally: **Ed25519** (recommended), **ECDSA P-256 / P-384**, **RSA 3072 / 4096**, and **RSA 2048** marked *legacy*. An optional passphrase encrypts the private key with `aes256-ctr` + `bcrypt-pbkdf`, the same construction `ssh-keygen` uses. The **comment field is empty by default, on purpose**: `ssh-keygen` defaults it to `user@host`, which copies your username and machine name into every `authorized_keys` file the key is ever pasted into. The public line and its **SHA256 fingerprint** are shown immediately; the private key stays hidden until you tick **Show private key**. **Save private key…** creates the file, sets it to `0600`, *then* writes it, refuses to overwrite an existing file, and writes the `.pub` companion (`0644`) beside it. Generation runs **off the GUI thread**, so the window stays responsive while RSA-4096 takes its 1.6–5.9 s. Interoperability is checked against the system `ssh-keygen` in the test suite — `-y` reproduces the public line, `-lf` the fingerprint, and `-y -P` opens the encrypted key and rejects the wrong passphrase. The pure-Rust crypto (RustCrypto `ssh-key`) costs about **0.6 MB** of binary.
- **The bits number is a count, not a score** — it is the base-2 logarithm of how many distinct values your current settings can produce, not a heuristic guess at how complicated the output *looks*, which is what most meters show. Tick *at least one from each set* and the figure **drops slightly**: it is recomputed by inclusion–exclusion over the selected sets, because the guarantee rules out every password that misses a set, so fewer passwords exist. Most generators advertise the unconstrained number while enforcing the constraint, which overstates the result. Default settings read **129 bits**.
- **Quantum-safe** *(new in v0.1.142)* — under the bits figure, a second line says how many bits are left against a quantum computer: the best known attack on a random secret, Grover's search, halves its bits, so 256 bits keeps 128. At **256 bits or more** the tier reads **Quantum-safe**, and the **Quantum-safe** button on each page sets the shortest length (40 characters with all four sets) or the fewest words (24) that gets there. It matters most for a password whose hash could be stolen and attacked offline. The MCP `generate_password` tool takes `quantum_safe: true` and reports `entropy_bits`, `quantum_bits` and `quantum_safe`.
- **Real randomness, and nothing kept** — every draw comes from the **OS random source** (`getrandom` on Linux, the platform equivalent elsewhere) through the Rust core. Qt's `QRandomGenerator::system()` is now only the fallback, not the source — it was the source before v0.1.129, and on x86-64 that meant the CPU's `RDRAND` instruction first, which is a different provenance than most readers assume. SSH keys come from the same OS source. Draws use rejection sampling so no character is favoured just because the alphabet size doesn't divide `2^32`, and the set guarantee is enforced by **drawing again until it holds**, not by placing one character per set and shuffling — placement would make some strings likelier than others and turn the bits figure into a lie. The panel is a plain widget rather than an editor, and session save/restore, the AI-context sweep and the MCP read verbs are all gated on the tab being an editor, so a generated value never lands in `session.json`, never reaches an AI backend, and is not readable by a connected MCP client. **Copy** takes the value back off the clipboard after 30 seconds — but only if the clipboard still holds it, so it never clobbers something you copied since. The 30-second wipe arms for the **private key only**, never for the public line. Nothing is written to disk unless you choose **Save private key…**.


## Noter — meeting notes that turn into reminders (`Ctrl+Alt+N`)

A local-first, two-pane meeting workspace (notes list · editor) — no accounts, no bots; notes live under `~/Documents/Notepatra/Noter/`.
- **Write fast** — a top toolbar drops in *Action Items / What I plan / To-dos* headers and checkbox bullets; check a line to strike it through.
- **Extract** (`Ctrl+Alt+E`) runs your AI backend over the note and returns a **summary** plus **action items / decisions / questions / risks**. A task that mentions a time ("ship the build 10am tomorrow") comes back with that date/time pre-filled.
- **Reminders** — set one on a note (right-click) or schedule action items straight from Extract; they all collect in a central **Reminders** list grouped *Overdue / Today / This week / Later*, with desktop notifications at the due time while Notepatra is running (missed ones arrive as one summary at next launch). Click to open the note, pencil to reschedule, ✕ to delete. Re-running Extract flags what's already scheduled so you never pile up duplicates.

## Diagram tool — flow / ER / system diagrams from text (`.npd`)

A first-class diagramming surface that **renders in the default binary on every platform** (incl. macOS Apple Silicon and the Windows installer — native Qt renderer, no WebEngine), opened from the toolbar next to Noter. The tiny `.npd` text DSL is the **source of truth**; the canvas is a live projection of it (so undo/redo and version control just work).
- **Create three ways** — **AI Generate** describes it in plain English and a local model writes the `.npd`, shown in a **review pane** before it touches the canvas (undo/redo after); or start from a Flow / ER / System **template**; or write `.npd` directly. **Import Mermaid** converts an existing flowchart, now mapping `-.->` to a dashed edge and `subgraph … end` to a `group`.
- **Why not just Mermaid?** — Mermaid needs a browser or JS runtime; `.npd` renders natively, offline, in the Lite binary, with AI Generate, node-pinned `note`s, `legend`s, built-in icons, theme-following palettes, and an `export_diagram` MCP tool. Mermaid still wins on diagram *types* (sequence, class, Gantt) and on GitHub rendering it inline — the full comparison is in the [docs](https://notepatra.org/docs.html#diagram-vs-mermaid).
- **Drawn flat, like an engineering diagram** — no gradients, no drop shadows: a 1.5 px border, the app's own font, and a tighter grid. Two **light** palettes ship — `paper` and `slate` — alongside the older dark ones (`clay` / `ocean` / `forest` / `mono` / `default`), and the new default `palette auto` follows the app theme: light theme → `paper`, dark theme → `default`.
- **Rich visuals** — 5 shapes (pill / box / decision diamond / database cylinder / icon), ~55 hand-drawn icons (~150 aliases) for system / ER / flowchart, directed + labelled + bidirectional arrows, **dashed edges** (`a -.-> b`, `a <.-> b`) for the async / optional / best-effort hop, label-overflow→hover, infinite pan/zoom canvas. A per-node colour renders as a **tint** on a light palette (soft wash, full-strength border, normal dark text) and as a solid fill with auto-contrast text on a dark one.
- **Say what a picture can't** — `direction LR` lays the diagram out left-to-right (`TB` is the default), `group "Edge tier" : cdn api` draws a labelled container behind those nodes, `note api "Rate-limited to 100 rps"` pins a small card beside one, and `legend dashed "async"` / `legend #cc785c "hot path"` build a legend box (which appears only if you write at least one `legend` line). **`group`, `note`, `legend`, `direction` and `layout` are now reserved words** — an existing file that uses one as a node id needs the id renamed.
- **Export** — **PNG / JPEG / PDF** on every build, plus **SVG / HTML** where the Qt Svg module is present and **WebP** where the Qt WebP image plugin is present (the menu shows exactly what your build supports). A **Help** button has the full cheat-sheet; `samples/diagram_showcase.npd` shows every element; the `npd_render` CLI renders any `.npd` to an image headless.

## More Features

| Feature | Shortcut |
|---|---|
| **Built-in Terminal** | `Ctrl+`` — opens as a tab, runs real commands |
| **REST Client** | `Ctrl+Shift+R` — send HTTP requests, see responses with pretty JSON. Runs `.http` / `.rest` files (`Ctrl+Alt+R` on a request, `⌥⌘R` on macOS) with `{{variables}}` and environments, imports and copies cURL. History keeps the last 50 requests; secret header values and password/token-style body fields are saved as `<redacted>`, the rest of a body as sent |
| **Preview pane** | `Ctrl+Shift+V` — Markdown/HTML live, `.ipynb` viewer, SQL cells with `-- %%` |
| **Hex Editor** | Tools > Hex Editor — View Binary — color-coded hex dump of any binary file |
| **Markdown Converter** | Tools > Markdown Converter — convert selection to table, list, code block, bold, link, heading, or strip HTML to markdown |
| **File Explorer** | `Ctrl+Shift+E` — tree view sidebar |
| **Function List** | View > Function List — lists all functions/classes, double-click to navigate |
| **Preferences** | Settings > Preferences (on a Mac: Notepatra > Preferences…, or ⌘,) — 7 tabs of configuration |
| **Password Generator** | Tools > Password Generator — Passwords / Passphrases / SSH keys — random characters, a 2,048-word passphrase, or an OpenSSH key pair (Ed25519 / ECDSA / RSA); the bits readout is the exact number of values the settings can produce |

---

[Back to the README](../README.md) · [All guides](README.md) · [notepatra.org/docs](https://notepatra.org/docs.html)
