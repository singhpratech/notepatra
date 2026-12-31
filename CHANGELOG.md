# Changelog

All notable changes to Notepatra will be documented in this file.
Format follows [Keep a Changelog](https://keepachangelog.com/) and [Semantic Versioning](https://semver.org/).

> **Gaps in the version number timeline:** v0.1.4 and v0.1.6 were tagged but never published a GitHub Release (CI failures — NSIS macro bug and Windows MSVC C2666 respectively); their content shipped in v0.1.5 and v0.1.7. v0.1.11 was prepared with a macOS dylib install_name hotfix but was rolled forward into v0.1.12 to reduce release churn — the v0.1.11 changes ship as part of v0.1.12. v0.1.94 was prepared locally as a crash-hardening release but rolled forward into v0.1.95 alongside the Noter redesign to reduce churn. v0.1.112 (the Noter system-of-record wave) was prepared and fully tested locally but never published standalone — it ships as part of v0.1.113 alongside the A-grade hardening pass that audited and fixed 12 issues in the v0.1.112 work; the [0.1.112] entry below is kept as a record of those changes, which reach users under the v0.1.113 tag.

---

## [0.1.144] — 2026-12-31

**Tahni on Windows: SSH key passphrases and GitLab first-contact trust now work; HTTPS Personal Access Token sign-in works for GitHub, GitLab, Bitbucket, Gitea/Forgejo, Azure DevOps, and any HTTPS Git server.**

### Added
- **Tahni: HTTPS Personal Access Token sign-in (`GIT_ASKPASS`).** When git asks for HTTPS credentials during Test connection, Clone, Connect, Fetch, Pull, or Push, Tahni opens **Sign in to Git server** with a masked access-token field, Show toggle, host-specific link to the provider's Access Tokens page, host-aware default username (`oauth2` on GitLab, `x-access-token` on GitHub, `x-token-auth` on Bitbucket, `pat` on Azure DevOps), optional session memory, and optional save to git's system credential helper (`git credential approve`). Tokens are never written into remote URLs, `.git/config`, activity logs, or outcomes, and are wiped from memory after use.
- **Connect & Clone dialogs:** HTTPS card now includes a masked **Access token** field, **Show** toggle, and **Open \<Host\>'s Access Tokens page** link used directly by Test connection, Connect, and Clone.
- **End-to-end auth test suites:** `test_git_ssh_keys` and `test_git_tool` now run real authenticated `git-http-backend` server tests (Test connection, Clone, Connect, Fetch, Push, wrong-token eviction, Cancel, zero-leak scans) and spaced-path Windows askpass checks.

### Fixed
- **Windows SSH passphrase & GitLab host trust:** `scanHost()` and `askpassCapable()` now resolve Git for Windows' `usr/bin/ssh.exe` and `usr/bin/ssh-keyscan.exe`; `GitAskpass` resolves 8.3 short paths (`GetShortPathNameW`) when Notepatra is installed under `C:\Program Files\Notepatra\`, uses a bare named-pipe name with explicit buffer flush, sets `DISPLAY=none` on Windows, preserves spaces in Windows `known_hosts` paths, normalizes `~/` and MSYS2 `/c/...` paths, and keeps askpass active when `GIT_SSH`/`GIT_SSH_COMMAND` is inherited.
- **Tahni guide sizing on live language switch (macOS):** invalidated header/pane layouts after retranslation and measured the guide against the scroll area's inner width so a transient scrollbar no longer causes compact-mode mismatch on live switch to Hindi.

---

## [0.1.143] — 2026-12-30

**Tahni redesigned for laptop screens: one task at a time, Focus, and a ⋯ menu on every row. "Trust this server?" when you connect to GitLab or any server for the first time. Defensive safety: type the word before anything is deleted or undone, see what Commit, Undo and Merge will do first, and discarded work kept for at least 14 days.**

### Added
- **Tahni: Trust this server?** When ssh doesn't know a server yet (Fetch, Pull, Push, Test connection, Clone), Tahni reads its key, shows the fingerprint, and on your yes records it in `known_hosts` and runs the action again. GitLab.com and GitHub.com keys are checked against their published fingerprints; a mismatch can't be trusted, and a server whose key changed is refused.
- **Tahni Full: one task at a time.** A row at the top picks History, Changes, Branches, Connect, Terminal or Activity, each with the whole width; Simple mode keeps the log and terminal at the bottom. **Focus** (Ctrl+Alt+F, ⌘⌥⇧F on macOS; Esc) hides the bar and the guide. **Connect** gathers the servers, Connect…, SSH key… and Clone. A **⋯** button on the row under the mouse opens its right-click menu.
- **Defensive safety.** Type **delete** before Discard, Discard all, Delete branch, Delete on server, Delete tag, Remove remote, Drop stash, Abort or Switch anyway, and **undo** before Undo (the English word always works). Undo always shows what it puts back, with Cancel as the default. Commit says what it will do, Merge lists the commits it brings in, and Undo appears next to the result of an action.
- Every button in Tahni and its dialogs has a tooltip.

### Changed
- Discarded work and every Undo's safety copy are kept for at least 14 days; before, the oldest went once the activity log passed 1,000 entries.
- Delete tag asks first.

### Fixed
- A server not yet in `known_hosts` stopped Tahni before the passphrase was asked for (GitLab users saw "isn't trusted on this computer yet").
- A version's buttons (Checkout, Revert, Cherry-pick, Tag, Reset) went below the window on a small screen with the guide shown.
- The Preview divider wouldn't move left while a wide tool (Diagram, a formatter, Tahni) was open in another tab: every open tab's minimum width counted. Only the tab on show counts now, and Preview keeps the width you chose when you come back to your file.
- Line numbers from 100,000 up were cut off (the column was five digits wide in every file); it now grows with the file in the editor, Compare and the formatters. Line numbers switched off and on again in Preferences came back as an empty column.
- GitHub release pages showed a placeholder instead of the release notes since April 2026; a release without notes now stops instead.

---

## [0.1.142] — 2026-12-28

**Tahni signs in with the SSH key you choose, from any folder, and asks for its passphrase; quantum-safe passwords and passphrases; and Insert in the Password Generator always opens a new tab.**

### Added
- **Tahni: choose your SSH key.** Connect and Clone list every private key in `~/.ssh` (any name, with its type and whether it has a passphrase); **Browse…** picks one from any folder; "Let ssh choose" keeps the old behaviour. The choice is saved for the repository (`core.sshCommand`, used by your terminal too) as a History entry with Undo; a remote's menu has **SSH key…**.
- **Tahni: SSH key passphrases.** **Unlock SSH key** asks when ssh needs one, checks it against the key file first, and hands it to ssh over a private one-time channel (never a file, a command line or the log). Optionally remembered in memory until you quit, and then given only for the key the action uses (ssh asking again opens the dialog). The connection's time limit waits while you type; the dialog closes if the action ends first. Sign-in stays key-only (no password or keyboard prompts). Needs OpenSSH 8.4 or later; older ssh signs in as before (ssh-agent). Choosing a key keeps your own ssh program and options in `core.sshCommand`.
- **Quantum-safe passwords.** A second line under the bits figure gives the bits left against a quantum computer (Grover's search halves them); 256 bits or more reads **Quantum-safe**, and a **Quantum-safe** button sets the shortest length (40 characters) or fewest words (24) that gets there. MCP `generate_password` takes `quantum_safe` and reports `entropy_bits`, `quantum_bits` and `quantum_safe`.
- `test_git_ssh_keys`: a real sshd on 127.0.0.1 with a locked key outside `~/.ssh`.

### Changed
- Password Generator: **Insert into a new tab** replaces Insert into editor and Open in new tab, on every page; a value never goes into a file you have open.

### Fixed
- Tahni couldn't use an SSH key other than ssh's default files, nor a key with a passphrase unless it was already in ssh-agent.
- Tahni's sidebar lost the current row and its scroll position on every refresh, so Enter or the Menu key could act on nothing (most often on macOS, where changes on disk are reported late).
- A key file other people can read (ssh refuses it) is flagged with **Make it private**, and the error names the file instead of saying the server refused the key.
- A key the server doesn't know gets its own message instead of the generic sign-in one.

---

## [0.1.141] — 2026-12-27

**Tahni, the Git™ client built into Notepatra, with Undo for every action; Word and Excel compare; AI agents that can run your project's commands with your approval; the MCP server grows to 136 tools; and big files that stay fast.**

### Added
- **Tahni (टहनी, "twig"), the Git client.** Toolbar > Tahni or Tools > Tahni (`Ctrl+Alt+G`) opens a repository in a tab. Simple mode shows what changed and Commit (Save version); Full mode adds branches, remotes, stashes, tags, history and history rewriting (reword, squash, drop, reorder, split). A 4-step guide sets up a new repository. Every action has Undo from the activity log, including merges, pulls, stashes, rewrites and branch switches; commits already on the server are never taken back quietly (Undo refuses and suggests Revert). Content in your files or staged stays recoverable after any action and any Undo, even after `git gc`. A crash or power cut half-way is reported at the next start, with finish, abort or undo. Commits made in any other terminal show up within 2 seconds. Conflicts get a banner with Keep mine, Keep theirs, Open in editor, Mark resolved, Continue, Abort or Undo. Every control is reachable by keyboard. Passwords and tokens in addresses are masked; sign-in is by SSH key or git's credential manager. On 100,000 files and 50,000 commits every action finishes in under 3 seconds. Needs git installed. Replaces the old Git panel.
- **Word and Excel compare** in Tahni: a changed .docx or .xlsx shows what changed in its content (paragraphs, headings, lists, tables and text boxes; cell values and formulas sheet by sheet), for your edits and inside any commit. What isn't compared is said on the page.
- **run_project_command** for the coding agent: each command shows a card with the command, the shell and the folder; nothing runs until you click Run.
- **MCP: 136 tools** (119 before): every Tahni action is a `git_*` tool, each write behind the Approve/Deny card.
- Crash hunt in CI: fuzzing of the Rust core (12 targets), a random-input test that drives the whole window (`test_monkey`), and AddressSanitizer/UBSan runs of the test suite.

### Fixed
- Text arriving as one key event with several characters (an InScript ligature key, an emoji sequence, an accented letter followed by a control character) could close the app in a read-only tab, in Compare or in the formatter result panes.
- Word completion closed the app when the caret was off every screen.
- SQL Formatter, T-SQL: `GO 5` keeps its count, the last `GO` is kept, `GO` inside a [bracketed name] or nested comment no longer splits the batch, a `GO` line may carry a comment, and an unclosed string after `PRINT` no longer gets a `;` inside it.
- SQL Formatter: a batch nested more than 64 levels deep is left as it was instead of using gigabytes of memory; the panel says "Nothing was changed." when the text comes back the same.
- Compare: two very different large files no longer keep the window busy for minutes; after 5 seconds it shows what it found, with a note that the changes may not be the smallest set.
- MCP SQL tools no longer freeze the window: a 20 MB CSV query blocks it 7 ms instead of half a second. After a disconnect or timeout nothing more is sent for the query, and an SQLite query stops at once where Qt's SQLite driver exposes the interrupt (the Linux builds).
- MCP find, count and replace with Match case off now find a search text of about 200 KB or more; they reported no match.

### Changed
- Big files: Find All on 100,000 lines 18.5 s → 32 ms; Replace All on 20 MB 1.4 s → 0.23 s; wheel scrolling on 20 MB 118 → 9.5 ms per step; typing at the end of a 200 MB file 0.76 s → about 5 ms per key; a 4 KB search with Match case off in 1 MB of repetitive text 13 s → 5 ms. Unsaved edits reach disk within a fraction of a second, whatever the file size.
- Full accessibility turns on when a screen reader is running (Preferences > Screen-reader support: Automatic or Always on).
- Show Symbol's invisible-character labels come from the Unicode Character Database 18.0.0 (517 characters).
- Small orange text uses a darker shade of the brand orange per theme, for contrast; buttons keep the brand colour.

### Known limits
- Typing near the end of very large files stays slower while a screen reader is running. Redo of Replace All on 20 MB takes about 1.3 s.
- Word compare shows a moved paragraph as removed and added; Excel dates show as serial numbers; a 9.5 MB workbook can use up to about 700 MB while compared.
- Two Notepatra windows on the same repository don't share Tahni's activity log.
- MCP SQL: a cancelled query stops at once only on SQLite through a driver that exposes the interrupt (the Linux builds); elsewhere it runs to its end in the background and its result is dropped. Queries to MySQL, PostgreSQL and other servers are abandoned on cancel.
- Git itself stores a password typed into a server address in `.git/config`; Tahni masks it but can't stop git saving it.
- Through MCP, a whole-word replace with a search text of about 200 KB or more (500 KB with Match case on) finds nothing.

---

## [0.1.140] — 2026-12-23

**Switch the interface language without a restart, Russian phonetic typing, an on-screen keyboard that reaches every field and dialog, Hindi typing that turns on by itself with Hindi word suggestions, and Preferences that saves again when a stored AI Base URL uses http://.**

### Added
- **The interface language changes at once.** OK or Apply in Settings > Preferences > General > Language puts the new language in effect in every window, dock, menu, dialog and the Welcome tab, without a restart. Tabs, edits, undo, the AI conversation and prompt, the Find text and terminals stay as they are. The Numbers setting (Devanagari or 0-9 with the Hindi interface) applies at once too. A new interface language brings its own typing language and On-Screen Keyboard layout in place of the ones picked before; a typing language picked in the same change wins. The "takes effect the next time" note is gone from Preferences. `test_i18n_live_switch` switches one window through all ten languages and back and compares it with a fresh window in each.
- **Russian phonetic typing (translit):** `privet` gives привет; `zh` ж, `ch` ч, `sh` ш, `shh` щ, `ya` я, `yu` ю, `'` ь, `#` ъ, with the other reading offered where a spelling is ambiguous. The Russian interface starts with Russian as its typing language. The On-Screen Keyboard gains a Russian translit layout that types through it (21 layouts).
- **On-Screen Keyboard in every field.** It types into every text field of the app, dialogs (it moves onto an open dialog, docked or floating, and goes back when it closes), spin boxes, parentless dialogs and the terminal's command line (text, Backspace, Enter). A keyboard button sits in the status bar and at the bottom of every dialog or panel window with a text field, and `Ctrl+Alt+K` works while a dialog is open. Native file dialogs and the Emoji & Symbols picker are not reachable; physical keys still work there. A word picked on a compose layout (Hindi phonetic, Russian translit, Japanese romaji) gets suggestions. New suite `test_vkeyboard_everywhere`.
- **Hindi typing on by itself in text.** With the Hindi interface, phonetic typing is on in plain text, Markdown, new tabs, Noter and the AI prompt, and off in code files and in number, URL and password fields; the Find boxes follow the current document. `Ctrl+Shift+Space` flips the focused field and the choice sticks. Preferences > General > Language > "Turn on typing automatically in text" sets it for any interface language. New suite `test_typing_auto`.
- **Hindi word suggestions.** Devanagari words in the editor get up to 10 suggestions, ranked by this document's words, then other open documents' words, then a bundled 50,000-word frequency list (OpenSubtitles 2018 via FrequencyWords and Hindi Wikipedia 2026-12-01, CC BY-SA 4.0; `resources/hindi/LICENSE`, generated by `scripts/hindi_words/gen.py`). The list is compressed in the binary and read on the first Devanagari suggestion. Other documents are counted from an idle timer, never on a keystroke (at most 16 MB each, 32 MB together). A word picked from the phonetic typing list gets suggestions; Tab takes one, Enter is still a new line.

### Fixed
- **Preferences refused to save any setting when the stored AI Base URL was an `http://` URL to a host it called public** (reported on Windows: the "Insecure Base URL" box blocked saving the interface language). The invalid-URL, insecure-http and non-vendor checks now run only when the field differs from the stored value; a stored insecure value is pointed out by a note under the field, and a new insecure URL is still refused. Home-network names count as local for `http://`: a single label (not all digits or 0x-hex, and not an absolute name such as `ai.`), `<name>.home.arpa` and `<name>.ts.net`. The non-vendor confirmation now says the key and prompts would travel unencrypted when the URL is `http://`. The cloud-free build checks `http://` with the strict private-host rule its network gates use. New suite `test_preferences_base_url`.
- `test_notes_todos` no longer fails in the last minute before midnight (its "today" item fell on tomorrow).
- `scripts/stale-text-check.sh` exited early under `pipefail` when `docs/` had no TODO-REVIEW markers, skipping the site-counter section and the summary.

### Changed
- CI: Windows builds compile in parallel (`/MP`, `cmake --build --parallel 2`). Every test still runs.

### Known limits
- The On-Screen Keyboard cannot type into native file dialogs or the Emoji & Symbols picker.
- The Hindi word list is used only for Hindi; with another Devanagari typing language (Marathi) suggestions come from the document's words.
- Noter is not translated.

---

## [0.1.139] — 2026-12-23

**The interface in ten languages, phonetic typing, an on-screen keyboard, an Emoji & Symbols picker, safer Unicode text handling, and AI assistant turns that stay inside the model's context window.**

### Added
- **The interface in nine more languages besides English:** 简体中文 (Simplified Chinese), 日本語 (Japanese), 한국어 (Korean), हिन्दी (Hindi), français, español, Deutsch, português (Brasil) and русский (Russian). Pick one in Settings > Preferences > General > Language > Interface language; it takes effect the next time Notepatra starts. English stays the default. Menus, dialogs, the status bar, the Welcome tab, Preferences, Find and Replace, Project Search, the AI panel, the Git panel, Compare, the database dialogs, the formatters, the REST client and the MCP approval cards are translated, and so are Qt's own standard buttons and dialogs (for Hindi, Notepatra ships its own translation of them, since Qt 5.15 has none). Noter's panels and dialogs stay in English. What MCP clients and AI models receive stays in English: tool results, errors and the instructions sent to models. A quick action (Explain, Find Bugs, ...) shows its request in your language in the chat while the model gets the same English instruction as before. The environment variable `NOTEPATRA_UI_LANGUAGE=<code>` overrides the setting for one run. Simplified Chinese was requested in issue #59.
- **Devanagari digits in the Hindi interface.** With Hindi selected, the numbers Notepatra itself reports (the status bar, Find and Project Search counts, Search Results and Project Search rows, View > Summary) use ० to ९. Preferences > General > Language > Numbers: "English (123)" brings back 0 to 9; the default for Hindi is "Devanagari (१२३)". It takes effect at the next start. Documents, the line-number margin, data grids, input fields, version numbers and what you copy from a result row keep 0 to 9. The same setting decides whether Hindi phonetic typing and the Hindi on-screen keyboards type ० to ९ or 0 to 9.
- **Phonetic typing** (Edit > Phonetic Typing, `Ctrl+Shift+Space`, `Cmd+Shift+Space` on macOS; off by default). Type a word in Latin letters and pick its spelling from a list of up to eight suggestions at the caret: Space or a punctuation key inserts the highlighted one, Up and Down choose, Enter inserts it, Esc keeps the Latin letters, and a click picks one. Languages: Hindi, Marathi, Bengali, Gujarati, Punjabi, Tamil, Telugu, Kannada and Malayalam (Hindi suggestions are ranked with a 25,000-word list); Korean, from the 2-set keyboard or from romanization; Japanese kana from romaji (hiragana and katakana; no kanji); Chinese pinyin with tone marks (`ni3` gives `nǐ`; no Chinese characters); and accents for French, Spanish, German and Portuguese (`e'` gives `é`, `n~` gives `ñ`). Choose the language in the same submenu or in Preferences > General > Language > Typing language; until you choose one it follows the interface language (Japanese kana, Korean romanization, Chinese pinyin, the accents for French, Spanish, German and Portuguese, and Hindi for English, Russian and Hindi). It works in the editor, the Find dialog, Go to Line and the AI prompt box, never in password fields; in a code file it composes only inside comments and strings. The status bar shows "Typing:" and the language while it is on, and it comes back on at the next start if it was on when you quit. For Hindi, Marathi, Bengali, Gujarati and Punjabi, offensive words are never among the first three suggestions.
- **On-Screen Keyboard** (Tools > On-Screen Keyboard, `Ctrl+Alt+K`, `Cmd+Option+K` on macOS) with 20 layouts: English (US); Hindi InScript and Hindi phonetic; InScript for Marathi, Bengali, Gujarati, Punjabi, Tamil, Telugu, Kannada and Malayalam; Korean 2-set; Japanese JIS kana and romaji; Chinese pinyin; French AZERTY; German QWERTZ; Spanish (Spain); Portuguese (Brazil, ABNT2); Russian ЙЦУКЕН. Click its keys with the mouse, or choose "Type on your keyboard" and the keys you press on your own keyboard type the keys in the same place on the chosen layout while it is open. It types into the editor or text field that had focus without taking focus itself, and never into a password field. It has Shift and AltGr levels, dead keys and a quick-insert row. It floats in its own window, moved by its top bar and resized from the corner, can be made see-through with an opacity slider, or docks at the bottom of the main window. It remembers its layout, mode, position, size and docking.
- **Emoji & Symbols** (Edit > Insert > Emoji & Symbols..., `Ctrl+Shift+;`, and in the editor's right-click menu): search by English name and keyword, categories, skin tones, recent picks, and a Characters section (punctuation, spaces and joiners, arrows, math, currency, Devanagari, box drawing, shapes and marks). Emoji up to Emoji 15.1. Enter or a click inserts and closes; Shift+Enter or Shift+click inserts and keeps the picker open. It inserts at every caret of the editor as one undo step, or into the focused text field. When emoji draw without colour, a note suggests installing a colour emoji font.
- **Toggle Unicode Code / Character** (Edit > Insert, `Alt+X`, `Cmd+Option+X` on macOS): a hex code before the caret (`1F525` or `U+1F525`) becomes its character, and a character before the caret becomes its code. Each caret and selection is converted on its own, in one undo step.
- **Edit > Normalize Unicode (NFC)** gives one spelling to text that looks the same but is stored two ways (फ़ as one character or as फ plus nukta, é composed or as e plus an accent), in the selection or the whole document. Find now matches such text either way, and a match never splits an emoji.
- Regular-expression replacements accept `\1` to `\9` as well as `$1` and `${name}`.
- Words in Hindi, Chinese, Japanese, Korean and accented Latin complete from the document, like ASCII words.
- The website's home and Languages pages are available in the nine languages.

### Changed
- The Settings menu opens with `Alt+G`; `Alt+S` is now only Search. In the editor's right-click menu, Comment Line, Uncomment Line and Uncomment Block use `Alt+E`, `Alt+N` and `Alt+O`; in the Find dialog, Normal and ". matches newline" use `Alt+R` and `Alt+I`; Search Results' "Clear all sessions" uses `Alt+R`. No menu uses the same Alt letter twice.
- The Lite binary is larger: about 18 MB on Linux x64 (it was about 15 MB), because the translations, the typing data and the emoji table are compiled in. No new runtime library is needed.
- Building from source needs Qt's Linguist tools (`lrelease` and `lupdate`; Debian/Ubuntu `qttools5-dev qttools5-dev-tools`, Fedora `qt5-linguist qt5-qttools-devel`); CMake stops with that list when they are missing.
- Hindi uses a font that shapes conjuncts, and colour emoji fonts are used as fallbacks in the editor and the interface, when such fonts are installed. Devanagari digits and words in the status bar and result rows are drawn at full size.
- Project Search, Search Results and the SQL Formatter no longer use emoji in their titles and hints (they showed as boxes on Linux without a colour emoji font).

### Fixed
- **AI assistant: long tool-using turns stay inside the model's context window, end with an answer, and you are told when anything is shortened.** Before each request the assistant estimates its size (it follows how common tokenizers split text into words, digit groups, punctuation and characters of other scripts, and counts attached images as a fixed amount) and leaves room for the reply and the tool definitions. When it is too large, older tool results of the turn become short placeholders, earlier messages of the chat are left out as whole question-and-answer pairs (only once the whole request would leave less than 1024 tokens for the reply, or less than the whole reserve on small windows, and only as many as needed), older steps of the turn are reduced to one line each, and the newest tool results are cut at a line boundary. If even that does not fit, the assistant is asked to answer with what it has instead of calling more tools. A request is refused only when the system prompt, the tool definitions and your message alone cannot fit; the message then says what to do (use Chat mode, send less with your message, or pick a model with a larger window, and raise the Context limit only when the model is known to be trained on a larger window than the one used). Within a turn, a request is refused only when the server has counted more than estimated since the turn began and not even a final answer fits any more; the turn then ends with that reason, and nothing is sent past the window. One plain notice per turn says what was shortened and stays in the chat. The reply limit sent to the server is what is left of the window, not a fixed 2048 tokens; a tool round keeps at least 1024 tokens for the reply (or the whole reserve on small windows). The final answer aims at the full reserve (a quarter of the window, at most 2048 tokens); it gets less when the full reserve would drop an earlier question and answer (at least 1024 then), or when even one tool result does not fit next to it (at least 512).
- AI assistant: local Ollama models use one default context size, 8192 tokens, or the model's own smaller window. Coding (Ask, Compose and Agent), Data and a Chat's later messages already used 8192; a plain Chat's first message (sent as a single prompt), AI Fix, inline edit, the SQL formatter and Noter's Extract used 4096 and now use 8192 too, so a long first question fits and the model is not reloaded between the first message and the next. That uses somewhat more memory for those requests. A Modelfile `num_ctx` larger than that is honoured (the last `num_ctx` line counts). A new **Context limit** in AI Settings lets the assistant use more of the model's trained length, up to that limit; while the model's window is unknown, the smaller of the limit and 8192 is used (a plain Chat's first message is sent as before until the window is known), and the model is asked again after a failed lookup. What one server or backend reported is not reused for another with the same model name. Cloud and other OpenAI-compatible servers use the window they report in their model list; when they report none, nothing is trimmed, as before. The Context limit box steps up and down in order and saves when you leave it.
- AI assistant: `read_file` output stops at a line boundary at 32 KB, or less when the model's window is small, and says which offset to continue from; a single line too long to show is cut and marked as such, and the next offset always moves forward. A result already within the cap is not cut again. Any other tool result too large for the window is cut with a note on how to ask for less, and that cut is reported too. An older `write_file` / `apply_diff` call that was shortened in the history keeps its other arguments and says which large argument was left out; a call that copies such a shortened call is refused.
- AI assistant: an Ollama reply cut off at its length limit (`done_reason: length`) now shows the "Response cut off" notice with Retry, as OpenAI-compatible backends already did. When Ollama reports that a request filled the whole context window, a "Context truncated" notice says so, also during a tool-using turn.
- The AI Settings dialog is now available in the cloud-free build too, with only the context limit.
- AI assistant: a possible crash in Data mode is fixed. While the assistant waited for a `query_sql` to finish, the network reply that carried the call could be finished and freed under its own handler. Tool calls are now only recorded while a reply streams and run afterwards, from the event loop. Token counts of an OpenAI-compatible reply that ended in a tool call are no longer lost when the next round starts.
- AI assistant: a question sent while a `query_sql` or `csv_query` is still running is answered at once. The old query's result is dropped instead of going to the new question, and Stop during the wait leaves no open reply and no late answer. A reply that ends without its completion marker after a tool call ends the step (or the turn, with the reason) instead of waiting forever.
- AI assistant: an Ollama reply line that arrived in two network reads was lost, together with any tool call in it. It is now kept until its end arrives.
- AI assistant: on OpenAI-compatible servers, the arguments of earlier tool calls are sent back as a JSON string, as the API requires, instead of as an object that strict servers reject.
- AI assistant: when the last answer of a long turn does not fit with every tool result, as many results as fit are kept (cut evenly) and the others are listed as "not shown: too large for this model's window"; the model is told how many, and the chat notice says some results were left out. Before, the whole last step could be reduced to one line per call. Steps already reduced to placeholders are reduced to one line each first. When even one result does not fit next to the reply's room, only the first is kept, cut short, instead of filling the window up to its limit. When the reply needs room, long arguments of the newest step's calls, such as the content of a file it already wrote, are left out of those calls; the results stay, each call says which argument was left out, and the notice says so. Short arguments such as a query stay.
- AI assistant: the one-line summaries of earlier steps now ride on the next assistant message, so a request never has two assistant messages in a row. A write the user rejected reads "rejected by the user", one held for review reads "queued for review, not written", and neither is reported as "ok" or "failed".
- AI assistant: what an Ollama server reported about a model (tools, context window) is remembered per server: after the server address changes the model is asked again, and `localhost`, `127.0.0.1` and `::1` count as one host. The advice to raise the Context limit appears only when the model is known to be trained on a larger window.
- AI assistant: the first message of a plain Chat on Ollama, which is sent as a single prompt, is checked against the same window (8192 tokens by default) once the model's window is known; one too large is not sent, with the reason, instead of being cut by the server. AI Fix in the JSON, HTML and Bracket tools, the SQL formatter, inline edit and Noter's Extract do not ask the server about the model: they send as before, and the server fits the prompt.
- AI assistant: the size estimate of a request is closer to what real tokenizers count. It is still an estimate: it uses no model's own tokenizer, so it can come out low for some languages and scripts, for runs of symbols, and for numbers laid out in ways it was not checked against; when a server reports a higher count, the next requests are planned higher, but that count is not always available (see below). Every digit counts as a token, also after a single space (a table of numbers separated by spaces was counted at about half its size), long runs of letters without vowels (codes, hashes, DNA-like sequences, long compound words) and hex or base64 runs cost what tokenizers charge for them, and every character outside ASCII costs what was measured for its script: Latin with accents, Greek, Cyrillic, Armenian, Georgian, Hebrew, Arabic and Persian, Devanagari, Bengali, Gurmukhi, Gujarati, Odia, Tamil, Telugu, Kannada, Malayalam, Sinhala, Thai, Lao, Khmer, Burmese, Tibetan, Ethiopic, Korean, Japanese, Chinese and emoji. A character of a script that was not measured counts at the highest rate measured (1.1 tokens per byte). The estimate is taken of what is sent, the message as JSON, so ASCII-escaped JSON and control bytes in a message are counted as the model receives them; two such samples are checked against real token counts. On the 73 sample texts kept with the tests (33 of them samples of these scripts, mixed scripts and emoji), it stays at or above 0.90 of three common tokenizers (Qwen3, cl100k, o200k). Other text can still come out well below the real count: rare letters, runs of symbols and some scripts were measured at a third to two thirds of it. It takes time in proportion to the text (long runs such as `word-word-…` or base64 once took seconds). When a server counts a prompt higher than estimated (Ollama, and OpenAI-compatible servers that send their count with the end of the reply), the next requests to that model on that server are planned with the estimate raised to match, up to three times. It only rises: Ollama does not count the part of a prompt it kept from the previous request, so the low counts of a conversation's later requests say nothing about the estimate, and a count that leaves out a kept prompt can raise it too little. Many OpenAI-compatible servers send their count in a separate message after the end of the reply, which the app does not read yet; on those the estimate is never raised. A count larger than the model's window, and a request with an image (its cost does not depend on the text), teach it nothing. When a request is still too long, Ollama shortens it to the window itself and the app shows its notice; other OpenAI-compatible servers answer with their own error, which the app shows. It starts again from the plain estimate when you press Refresh next to the model list, and on Ollama when the model list shows the model replaced under the same name (a new digest). Asking the server about the model again, as after a cut prompt, keeps it, so the next prompt is not cut the same way. A request refused because it no longer fits now names everything it still needed, this turn's steps included, so the number it gives is never below the room it says is missing; it suggests Refresh only when the raised estimate made a difference.
- AI assistant: a tool round always leaves the reply at least 1024 tokens (or the whole reserve on small windows) when the essentials fit: the system prompt, the tool definitions, your message, the text the model sent with its calls, one result cut short, and one line for each other result of the step. Results that do not fit are left out whole, from the end of the batch, each listed as "not shown: too large for this model's window", and the model is told it can ask for less. The step becomes the final answer only when not even one result fits. The first request of a Coding, Agent or Data turn is sent only when it leaves that room; otherwise it is refused with the reason (Coding on a 4096-token window is now refused). The refusal names the limit that applies: your Context limit, the app's default window for local models, or the model's own window, and says how to raise it when that can help.
- AI assistant: a larger context window never keeps less of a conversation. Earlier questions and answers are left out before the long arguments of the newest step's calls, and a result is never kept cut down to nothing while it is counted as shown.
- AI assistant: switching the backend or picking another model while a turn runs ends that turn, as a mode switch does. Nothing of it continues: a local turn's tool results are never sent to the newly selected backend or server, and the old reply no longer lands in the chat.
- AI assistant: switching mode, or from Agent or Compose to Ask (which has no write tools), while an approval card waits after the reply ended now ends the turn: the card is cancelled, the reply bubble closes and Stop is turned off. Before, the turn stayed open until the next Send. Switching between Agent and Compose keeps the card and the turn.
- AI assistant: an approved data change (an SQL statement you approved on its card) is never abandoned silently. It runs off the GUI thread, so the window stays responsive; the card says "Applying…" and then shows the real outcome: the rows changed, or the database's own error. Sending a new question, clearing the chat or switching mode no longer marks it failed while it still commits, and does not interrupt it: the card says it is still applying, and when it ends its outcome is added to that conversation as a short note the next request carries (after Clear, it is shown as a notice that stays in that mode's chat, also when a new reply was streaming, and it is never added to the next conversation). Approved changes run one at a time, in the order you approved them, on every connection; the card of one that waits says so. Stop cancels a change that has not started yet (it is then reported as not run); on one that is running, Stop interrupts it where the database can be interrupted (DuckDB) and the card reports what the database says happened, and elsewhere the card says it cannot be cancelled and shows the real outcome when it ends. A change approved while a query of the same step is still running is queued when that query's wait ends, never run on the GUI thread. The query result of a change now includes the rows it changed. Retrying a turn whose change still runs adds its outcome to the retried reply, never as a second assistant message. Stop is enabled while the reply after an approved or rejected card is written. An approved change runs on the connection it was approved for: if that connection is edited before the statement starts, or no connection had its name when you approved it, it is not run, and the card says why. It runs on the connection as approved, never on a second lookup of the name.
- AI assistant: a reply cut short by a mode switch stays in the conversation it began in instead of landing in the mode switched to.
- AI assistant: a tool call that leaves out an argument its tool requires, sends it as the wrong kind of value, or sends an empty text where one is needed is refused as invalid arguments and not run. Before, it ran on an empty value: write_file with no content wrote an empty file, read_file with no path read the workspace folder, and query_sql with no statement ran an empty one. An empty file content is still allowed, and list_dir with no path still lists the workspace.
- AI assistant: replies are read in linear time however they are split: a long line arriving in many small pieces no longer slows down with its length. A single line over 64 MB ends the reply with a clear error, however it arrives. An HTTP error answer from an OpenAI-compatible server is kept only up to 64 MB, and the chat shows at most 2000 characters of the server's message. Replies from OpenAI-compatible servers that end their lines with CRLF now stream as they arrive, and an event whose data spans several `data:` lines is read as one, once, when its data is complete (a large event sent in many lines no longer takes seconds). The last event of a reply is read also when the reply ends without a newline after it.
- AI assistant: when the connection fails after the model asked for a tool, the turn ends with a message saying so, on both server kinds; before, it could show only "Connection closed", or (OpenAI-compatible) run a call whose arguments may have been cut. A continuation that ends without its end marker is shown as cut off. The answer after a tool round starts a new paragraph instead of running into the text before the calls. Closing the panel or quitting while a query runs sends nothing more.
- AI assistant (Ollama): what the app knows of a model follows the server. When the model list shows a model pulled or rebuilt under the same name, or a reply is cut by the context window, the next send asks the server about the model again. The first request to a model not asked about yet waits (at most 2 seconds) for that answer, so it uses the model's real window. While it waits, your question leaves the input at once; pressing Send again or a quick action does not restart the wait or replace the question, and a question whose wait is cancelled comes back to the input. A send while the app is already asking the server about that model waits for that answer instead of asking again. When the server does not answer in time, or fails only after most of the wait, a later send to that model does not wait again in this session; after a quick failure it is asked again and waited for. A cut prompt is judged against the smaller of the window sent and the model's trained window. When asking again fails, what the model reported before (its tool support) is kept.
- Databases: only one part of Notepatra writes to a DuckDB file at a time, whatever name the file is opened by. The AI assistant's approved changes, the SQL notebook, the database tree and the MCP tools all go through the same check: a part that wants to write waits for (or is refused by) another that has the file open, and is told which one. The same file reached as `~/data.duckdb` and by its full path, through a hard link or a symbolic link (also one whose file does not exist yet), counts as one file on Linux and macOS; on Windows the check compares the full path, ignoring case, so another name of the same file there (a hard link, a short 8.3 name, another drive mapping) is not recognised. SQL notebook cells run with writes allowed can reach any file (ATTACH, `IMPORT DATABASE`, however written), so they run only when no other part of the app is using DuckDB: the cell waits for that part (the cell says which) and runs when it has finished, or is cancelled by Stop or its time limit without running. While such a cell runs or waits, the AI assistant's queries and approved changes wait for it, and the database tree, the table listing sent with a Data question and the MCP tools are refused with a message saying that DuckDB is in use and whether the cell is running or still waiting. A cell that is a single plain read (a SELECT) runs as it would without writes allowed and does not hold the others back. A database written as `duckdb:<path>` is that file. The AI assistant and the MCP tools still refuse ATTACH. A part waiting to write is no longer kept waiting by reads that keep starting after it. The database tree and the MCP `describe` tool open an existing file read-only, so they no longer fail next to another reader; others waiting for the file are told whether it is the tree or an MCP client.
- AI assistant: Stop reaches every approved data change that has not started, whatever question it was approved under, and stays enabled while such a change waits or runs, also when no reply is being written. Quitting Notepatra (or closing the panel) no longer runs changes that had not started; on quit the conversation records them as not run. A change that is running gets up to 15 seconds to finish, then is interrupted where the database allows it and given 5 seconds more; quitting does not wait beyond that, and the conversation then says its outcome is not known. This bound is for approved changes only: a query the AI assistant is reading from SQLite or a network database cannot be interrupted, and keeps Notepatra running in the background after the window closes until it ends. A change approved while a query was being read is queued as soon as that read ends, unless Notepatra is closing: it is then recorded as not run. A change still opening its database when Notepatra quits is recorded as not run, and never runs. If a change is still running when Notepatra has finished closing, the app saves what it saves on quit and then ends at once, without waiting for it. While a change or a query waits for a database file another part of the app is using, its card or the status line says which part, and the status line stops saying so once the query runs; a query that only waited and did not run is reported as not run, not as too slow ("add a LIMIT"), a SQL notebook cell that only waited says so instead of "Timed out", and the list of attached databases shows such a file as in use rather than "can't connect".
- AI assistant: a question sent while the assistant first asks the server about a new model is no longer lost or mixed up. Text typed in the input during that wait stays there and is not sent with it; Clear and Stop during the wait give the question back in the input, before what you typed, keeping your cursor and Undo (Clear with no question waiting empties the input and removes the attached file, as before); Stop is enabled during the wait and ends only the wait (approved data changes go on; press Stop again for them); switching between Ask and Agent ends the wait and gives the question back; Retry during the wait is refused with a message (it works once the question is sent); a status saying a question was not sent is replaced by the next one; and if the model, backend or server changes during the wait without a pick in the list, nothing is sent and the question comes back. Switching mode or picking another model during the wait says why the question was not sent. A file attached to the question stays with it, and a file attached during the wait stays attached in the input for the next question. When the question comes back (Clear, Stop, or a send that did not go out), its own file comes back with it if no other file is attached; otherwise the status line says that file was not attached again and names it. Retry right after a wait was cancelled sends to the model the retried reply came from, or, when that model's backend or server has changed, says so and sends nothing. Text typed during the wait that starts with a blank line no longer gets a third newline when the question comes back.
- Databases (DuckDB): a SQL notebook cell with writes allowed that DuckDB reads as several statements is treated like any other cell that writes, even when the app's check reads it as a single read: it runs only when no other part of the app is using DuckDB.
- AI assistant: closing the panel while speech-to-text records or transcribes stops the recorder or whisper first, and on Linux the programs whisper started (ffmpeg) with it, also when the chat is cleared; their end no longer runs on a half-closed panel (which could start whisper). Closing it while a query waits for a database file no longer touches the closed panel.
- AI assistant: a server stream's `"error"` value counts as an error only when it says something: a text, or an object with a message or a code (such as `{"code": 500}`, which is now shown instead of ending the reply with nothing). Values that say nothing (`{}`, `""`, `false`, `true`, `0`, `[]`, an object with neither) no longer drop the rest of the reply. Once a reply has finished, anything the server sends after it is no longer shown as a second outcome, such as an error under an answer that already arrived.
- AI assistant: a question refused before it was sent, because it does not fit the model's window ("This request was not sent: …"), is no longer lost: the question goes back into the input and its file back into the attachment slot, and the refusal has a Retry button that sends the same request, for example after you raise the Context limit. Sending another question instead removes the unsent one and its refusal from the conversation.
- AI assistant: clearing the chat while speech-to-text transcribes also stops, on Linux, a program whisper started that ignores the request to stop, even when whisper itself has ended at once.
- AI assistant: the outcome line of an approved data change ("Applied, 3 row(s) changed.") is one translatable sentence, so each language ends it with its own punctuation.
- MCP: `execute_sql` runs on the connection its approval card showed. If that connection is edited (any field, the password included), removed, or removed and added again under the same name while the card waits, the statement is not run and the client is told (`connection_changed` or `connection_unknown`).
- Editor: a key that types several characters at once (the Hindi InScript क्ष key, an emoji flag, skin-tone or joined emoji from an emoji panel) no longer closes the app. Characters outside the Basic Multilingual Plane (😀, 𝒜) and joiner keys (ZWNJ, ZWJ) typed on a keyboard are no longer dropped. The caret, Delete, Backspace and double-click work on whole characters, and joiners stay inside words. Input methods get correct positions in lines with such characters.
- Saving in an encoding that cannot hold the text (Hindi in Windows-1252, emoji in ISO-8859-1) is refused instead of writing `?` in their place: the message lists the characters and offers **Save as UTF-8**. Save, Save As, Save All, closing a tab, Rename and MCP saves all report it, and a failed Save as UTF-8 says so. Converting to such an encoding is refused the same way.
- Files: a UTF-16 file with a byte-order mark is saved with one mark instead of two, and a UTF-16 file without one no longer gains one. A U+FEFF character after the byte-order mark survives open and save. UTF-16 files without a byte-order mark that hold Hindi or emoji open as text instead of binary, and UTF-8 detection no longer fails when its sample ends inside a character.
- Files picked for Compare, and saved and loaded macros, are read as UTF-8 (or UTF-16 with a byte-order mark) instead of the Windows ANSI code page, and UTF-16 files with CRLF line ends are no longer garbled there.
- Find: whole-word search finds words with non-ASCII letters, and Hindi letters, vowel signs and joiners count as word characters. Regex Find Next and Replace find the same matches as Count.
- Project Search reads UTF-16 and UTF-32 files that start with a byte-order mark instead of skipping them as binary, and shows the right column on UTF-8 files with a byte-order mark.
- The Git panel and all git calls show non-ASCII file names as text instead of escaped octal bytes.
- **Git panel: Discard on an untracked file could also delete other files.** A path with wildcard characters (such as `?` or `*`) reached git as a pattern, so discarding `q?.txt` also deleted `qa.txt`. The Git panel, the gutter's hunk staging and the AI and MCP git tools now pass paths literally. Discard on an untracked file or folder now says that the files are deleted permanently, is titled "Delete untracked files", and lists them (up to 20).
- The Git panel no longer crashes when Notepatra quits while a git status refresh is running.
- SQL Formatter: non-ASCII text, quoted names and comments are kept as written; comments follow each dialect's rules (nested block comments in PostgreSQL and T-SQL, and compact mode never joins a line onto a `--` or `#` comment); PostgreSQL dollar-quoted bodies stay byte for byte. A result that would change any word, operator, quoted text or comment is not used: the input comes back unchanged. 2 MB of commented SQL formats in about a second (it took 18 seconds), and lines with many `[` no longer take minutes.
- Terminal: characters and colour codes split across two reads are no longer garbled, `cd` accepts quoted paths and backslash escapes (`cd "नया फ़ोल्डर"`), and output after an `ESC[2~` sequence is no longer held back.
- Compare highlights whole Hindi words and never splits an emoji. Sort Lines (numeric) reads Devanagari digits, and Sentence case also ends sentences at । ॥ and Chinese, Japanese and Arabic sentence marks.
- CSV data and charts: Indian digit grouping (`1,23,456`), the rupee sign with lakh and crore, and Devanagari digits read as numbers; Hindi column names keep their vowel signs, and emoji column names become readable code points instead of underscores. A bar chart with one colour per bar sizes its axis from every bar, not the first.
- REST client: the suggested file name for saving a response keeps Hindi and other non-Latin letters, and cURL imports decode `$'\x..'` and octal byte escapes as UTF-8.
- The credential scrubber, which hides secrets in text sent to AI models, now also hides tokens in quoted (JSON) authorization headers and keys, Digest responses, AWS signatures, credentials and session tokens, and passwords and tokens labelled in Hindi (पासवर्ड:, टोकन:). In an `Authorization` or `X-API-Key` header it hides the value, not the header name.
- Long text is cut between characters, never inside one: AI attachments, diffs and context, MCP `read_tab`, and git history.
- MCP: every column number is a 1-based UTF-16 column, so `insert_text` lands where `find_in_tab` points in lines with emoji or other non-ASCII text. MCP clients may create and switch to branch names in any script; names that could pass for another name on the approval card (invisible characters, Latin mixed with look-alike Cyrillic, Greek or Armenian letters in one word) are refused, and the card spells out non-ASCII names. Closing the window answers a running `execute_sql`, `test_connection`, `rest_request` or git commit, fetch, pull or push with "cancelled: Notepatra is closing" instead of leaving it unanswered. `resolve_conflict` names the encoding when its save is refused.
- Explorer: Open Folder, the up button and double-clicking a folder move the tree again. Browsing the tree no longer changes the workspace folder; Open Folder, Enter in the path box or a pick from its list does.
- Theme "System" (the default): files opened at startup or with File > New follow it instead of showing black text on a dark editor (or a dark editor on a light desktop), the AI panel, Welcome, Search Results, Project Search, Hex Editor and the editor ruler follow it on a dark desktop, and Compare follows every theme. The desktop's light or dark setting is read once and again when it changes, instead of on every Find Next (a `gsettings` call of about 40 ms on Linux); window activation reads it in the background.
- Rename checks the new name before saving, so a refused rename no longer writes the file and then offers to reload it. Save All no longer makes the file watcher offer to reload files the app just saved.
- Help: the guide names the menus and buttons that exist. Remove Empty Lines and Remove Blank Lines say what each removes, and Insert > Date shows its example in the month name it inserts.
- The AI backend choices in Preferences are never cut off.
- Windows: CSV files (Data mode, the AI `csv_query` tool, the MCP CSV query in Lite) and Find in Files read a UTF-8 file without a byte-order mark as UTF-8, not in the ANSI code page. Hindi, accents, `₹`, `€` and emoji were garbled, and filters and searches on them found nothing. The order is: byte-order mark, else UTF-8 when valid, else the ANSI code page.

### Known limits
- Noter is not translated: its panels and dialogs stay in English in every interface language.
- Phonetic typing has no Japanese kanji and no Chinese characters; the Japanese and Chinese schemes type kana and pinyin with tone marks.
- Emoji & Symbols searches English names and keywords only.
- macOS builds are not notarized.
- Windows: AltGr in the On-Screen Keyboard's physical-key mode types the Windows layout's character, not the on-screen layout's AltGr character.

---

## [0.1.138] — 2026-12-20

**Database names are always quoted, and the check on SQL from the AI assistant and MCP clients is stricter.**

### Fixed
- Databases: table and column names read from a database are now always quoted when the app builds SQL from them (the database tree, the SQL it copies or sends to the AI assistant from its context menu, the MCP `describe_table` tool): double quotes for DuckDB, SQLite and PostgreSQL, standard double quotes on ODBC connections, backticks for MySQL. The app's own DuckDB helper statements run as exactly one statement. The tree opens a DuckDB file with access to other files, the network, and extension download and loading turned off from the start; a local CSV, Parquet or JSON connection reads its own file and then has outside access turned off. Because of that, a table whose type comes from an extension that is not built in is no longer listed by the tree (queries on it still work). SQLite table names containing a single quote are now shown and described under their real name (they used to appear with the quote doubled). A name with quotes, semicolons, brackets or other unusual characters is shown and described as it is, and the connection, table, column and type names in the schema text sent to the AI assistant stay on one line (line breaks and other control characters become a space).
- Databases: the check that decides whether SQL from the AI assistant or an MCP client is a single read, or a single change to approve, now refuses text that databases could read differently, such as a comment holding unusual line-break characters, and reads comments, backticks and dollar-quoted strings per database. On DuckDB the app runs such SQL, and a SQL notebook cell run without "Allow writes", only if DuckDB itself counts exactly one statement. A PIVOT without a value list is refused on those paths (list the values with IN (...)). A SQL notebook cell with "Allow writes" on is unaffected.

---

## [0.1.137] — 2026-12-20

**Windows installers that are tested before they are published, a Full MSI, and an updater that keeps the kind of install you chose.**

### Fixed
- **Windows MSI: the published MSIs came from a build step that had failed.** In the v0.1.136 build, `light.exe` rejected the Lite and Local AI MSIs (Windows Installer check ICE30: `notepatra.exe` was installed by two different components), but the step was allowed to fail and the file it left behind was published. The build step that caused it has been unchanged since the MSI was added in April 2026. Now exactly one component installs `notepatra.exe`, a failed MSI build stops the release instead of being skipped, and a failed build deletes its partial MSI. The MSI's upgrade code is unchanged, so installing the new MSI over 0.1.136 still replaces it. The Full MSI, which never built, now builds as `notepatra-full-<version>.msi`.
- The release job picks each MSI by its exact file name. Before, it took the first file matching `notepatra-*.msi`, which would have published a Full MSI under the Lite name.
- **The in-app updater keeps the kind of installer you used on Windows.** Before, it always downloaded the MSI, so a copy installed with the setup `.exe` or `install.ps1` (per user, in `%LOCALAPPDATA%`) got a second, per-machine install in `Program Files`. Now an MSI install gets the MSI, a setup or `install.ps1` install gets the setup `.exe`, and an unpacked zip gets the zip, shown in its folder to unpack instead of being run. When the release has no package of that kind, or the updater cannot tell how the copy was installed, it opens the release page. Copies installed by older MSIs are recognised too.
- **A silent MSI install no longer starts Notepatra.** `msiexec /qn`, winget, SCCM and Intune installs used to launch the app at the end. The app now starts only from the "Launch Notepatra" checkbox on the installer's last page, which before had no effect.
- The Windows `install.ps1` fallback, used only if the zip's exact name ever changes, could have installed the MCP server zip instead of the editor; it now skips it.
- A pre-release tag such as `v0.1.137-rc1` now stops the Windows build at once with an explanation, instead of failing hours later in the installer steps.

### Added
- **A Full MSI for Windows**: `notepatra-full-<version>.msi`, the Full build as a per-machine MSI for admins and fleet installs. It is the same product as the Lite MSI, so installing one replaces the other.
- CI installs each Windows MSI silently on the build machine, checks the installed files, version, Start Menu shortcut, file association, context-menu entry and PATH entry, checks that the silent install did not start the app, checks that the updater recognises the install (also as an older MSI leaves it), starts the installed app, then uninstalls it and checks that all of it is gone.
- **Website: a visit counter of our own, built and switched off.** When switched on, each notepatra.org page view asks GitHub (which already hosts the site) for three tiny files on a `site-stats` pre-release: which page, what kind of site linked to it, phone/tablet/desktop; a download-button click asks for one more. A daily workflow reads only GitHub's public per-file totals into the `site-stats-data` branch. No cookies, no browser storage, no other server, nothing sent with Global Privacy Control or Do Not Track. As shipped the script makes no request and the release does not exist; `scripts/site-counter-check.sh` (run by `stale-text-check.sh`) fails if it is switched on while a page's CSP or privacy answer says otherwise. The desktop app is unchanged and still sends no analytics. Details: `site-counter/README.md`.

### Changed
- Setting the environment variable `NOTEPATRA_NO_UPDATE_CHECK` to any value except empty or `0` skips the automatic update check at startup; Help > Check for Updates still works. The test suite sets it on every test, so tests never contact GitHub.
- **macOS builds are ready for Developer ID signing and notarization.** Once the five signing secrets are added to the repository, CI signs both DMGs and the MCP sidecar with a Developer ID certificate, notarizes them with Apple and staples the ticket to the DMGs; a release build fails rather than publish a DMG that is not notarized. Developer ID signing runs only for release tags and manual runs; pull requests and pushes to main stay ad-hoc, and every macOS build rehearses the signing with an ad-hoc identity on a copy of the app. Until the secrets exist, and in forks, builds stay ad-hoc signed as before. Notepatra now declares why it sends Apple events (macOS shows this when it hands a full-screen command such as `vim` or `top` to Terminal) and carries the Apple Events entitlement. `install.sh` now leaves an app with a valid Developer ID signature exactly as shipped (checked with `codesign` against Apple's generic Developer ID requirement), refuses an app whose Developer ID signature no longer verifies, and re-signs only ad-hoc or unsigned apps as before. It mounts the DMG at a private folder instead of reading the `/Volumes` path from `hdiutil`'s output.
- Site wording that could read as covering the website ("No analytics, no telemetry", "No tracking") now names the app, and the site has a "Does this website track me?" answer. The home page's download total skips the `site-stats` release, and `release-check.sh` only considers `v*` tags for the crates.io gate.
- `scripts/linux-launch-smoke.sh` waits up to 10 s after SIGTERM and after SIGKILL (was 3 s and 1 s); one ARM build of v0.1.136 failed on the short wait.

### Known limits
- Not in this release: the fix for the crash on a slow database query in Data mode with Ollama, which the v0.1.136 release page said would come next. It is written, but a review found problems in related changes; it waits for the following release.
- The Windows changes were tested by the release build's own install, launch and uninstall checks, not by hand on a separate Windows PC. Updates from v0.1.136 or older still use the old updater.
- Full edition on Windows installed with the setup `.exe` or `install.ps1`: the old updater in v0.1.136 and earlier now finds the new Full MSI and installs a second copy in `Program Files`. Download `notepatra-setup-0.1.137-full.exe` from the release page to stay on the per-user install.
- macOS builds in this release are not notarized: the signing steps run only once the signing certificate is added to the repository.

---

## [0.1.136] — 2026-12-05

**Open in browser for HTML previews, saves that fail safely on a full disk, and an AI assistant with stricter database approvals and turns that always end.**

### Security
- **AI assistant: an approved database write is still restricted.** A statement you approve on the AI panel's card now goes through the same write gate as the MCP `execute_sql` tool: COPY, ATTACH, LOAD / INSTALL, SET, transaction control, several statements in one call and file reads are refused even after approval, and such a statement is refused straight away instead of showing a card. Approved writes on DuckDB keep the filesystem sandbox on. Before, approval skipped the check and turned the sandbox off.
- **AI assistant: every data-changing SQL statement gets its own approval card.** The "Approve all queries this turn" button is gone; after approving one statement, the next one in the same turn shows its own card with its exact SQL. "Approve all writes this turn" on file-write cards is unchanged and no longer approves open SQL cards. Read-only queries still run without a card.

### Added
- **Open in browser** in the Preview pane header for HTML tabs. It opens the saved file in your default browser; on an untitled tab it is disabled until you save, and with unsaved edits its tooltip says the browser shows the last saved version.

### Changed
- The HTML preview says how it is rendering. With basic rendering (Lite, every macOS build, and Full for HTML over about 1.5 MB) the header reads "HTML preview (basic)" and a dim line under it explains that modern CSS and scripts are not shown. In the Full edition on Linux and Windows the line says scripts are off and nothing is loaded from the network. No popup, no new setting.

### Fixed
- **Saving on a full disk could replace a file with an empty one and report success.** The atomic-write helper ignored errors from flush, sync and close, so on a full disk a Noter note (and its crash-recovery draft, the session file and the AI chat history, which are written the same way) could become a 0-byte file while the save succeeded. Now any failed step leaves the existing file untouched and reports the error. A drive that cannot force data to disk (some network or FUSE mounts) still saves. Found by a code review with a full-disk test, not from a user report.
- **AI assistant: the instructions sent in Coding and Data mode no longer contradict themselves when tools are attached.** Coding mode with tools no longer also says "return only the modified code, no prose, no code fences" (Compose asks for a prose summary). With Auto-attach open file off, the model is told the open file is not attached but that it can read workspace files with its tools, instead of "you have no visibility into the file". The Ask segment, which has no write tools, no longer describes `write_file` / `apply_diff`. Chat mode, and Coding mode without tools, are unchanged.
- **AI assistant: every turn ends.** A turn may use at most 25 tool calls. When they are used up, the assistant sends one last request that does not allow tool calls (Ollama: no tools are offered; OpenAI-compatible servers: the tool definitions stay and `tool_choice` is `none`), asking the model to answer from what it gathered, and that reply ends the turn. A model that sends one call per message still gets all 25. Before, a model that kept calling tools past the budget kept receiving error results with the tools still offered, and the turn never ended. A tool call that keeps returning the same output (same tool, same arguments, nothing changed in between) is refused after the second time, telling the model it already has that output.
- AI assistant: in Data mode, the advice given after a repeated failing call is about fixing the query, not about re-reading files and `write_file`; the Ask segment is no longer told to use `write_file`.
- The read-only SQL refusal shared by MCP and the database code no longer tells the caller to resend with `confirm:true` "through the approval gate"; only the AI assistant's refusal adds that a data-changing statement runs after the user approves it on screen.
- The Auto-attach open file tooltip and status messages no longer say the AI is "blind" when it can still read workspace files with its tools, and the context chip shows "AI reads files on demand" in the Ask segment too.
- AI assistant: text the model writes alongside a tool call (for example "I will read the file first") is now kept in the conversation sent back with the tool results. It was cleared before being read, so the model lost its own reasoning between rounds.

### Removed
- The unused `MarkdownPreview` class (`src/markdownpreview.{h,cpp}`); the Preview pane replaced it.

### Known limits
- Tested on Linux (Lite and Full suites). Windows and macOS are covered by the release build's test run; the Windows and macOS code paths of the save fix were not exercised by hand.
- No real AI provider was contacted in testing; the AI changes were tested against mock servers only.
- RUSTSEC-2026-0620 (`curve25519-dalek` AVX-512 backend, via `ssh-key` → `ed25519-dalek`) has no compatible fix; carried as a documented ignore because that backend is only compiled in by a nightly toolchain and every Notepatra build uses stable, so the affected code is not in the binary.

---

## [0.1.135] — 2026-11-14

**Unsaved diagrams survive quit, and clearer errors from the MCP diagram and chart tools.**

### Fixed
- **Unsaved Diagram tabs are saved in the session and restored.** Before, a modified Diagram tab was silently dropped on quit (autosave tick and normal close alike) on every platform, while unsaved editor tabs came back. An unmodified diagram from a `.npd` file is read again from disk, and the startup notice says when that file is gone or cannot be read.
- **Closing a modified Diagram tab asks Save / Discard / Cancel** (tab close button, Close All, unchecking Tools > Diagram, closing a `--new` window). An approved MCP `close_tab` does not prompt.
- **The session is saved when Notepatra is ended by SIGTERM or SIGINT** (Linux and macOS). The window was never closed, so edits made after the last autosave tick were lost, editor tabs included.
- **A close prompt interrupted by a quit keeps the tab.** Only an explicit Discard discards (editor and Diagram tabs).
- **A failed diagram save reports the error and keeps the old file.** Saves go through a temporary file; on failure the tab stays modified. Before, a full disk could truncate the `.npd` and the save still reported success.
- MCP: the Welcome tab keeps its `tab_id` across `set_theme`.
- MCP: `render_chart` / `export_chart` say why charts are unavailable in the running build. macOS Full was told to get the Full edition; no macOS build has charts. `get_capabilities` reports `features.charts` and `charts_unavailable_reason`. The in-app chart card and AI tool-call summary on macOS no longer suggest the Full build.
- `.npd` validation reports unclosed brackets and unterminated quotes with line and column (`validate_npd` returned `valid: true` for `(a) -> [b`). `validate_npd`, `create_diagram` and `set_diagram_source` return a `column` field (0 when none applies). At most 100 errors are listed, then one "…and N more" entry. A long single line of open brackets no longer takes seconds to validate.
- Mermaid import refuses diagram types other than flowcharts with a message naming the type and what is supported, instead of returning an empty diagram that replaced yours. `mermaid_to_npd` returns it as an error; the Import Mermaid dialog shows it and stays open.
- Mermaid import: `::` in a label becomes "∷" (U+2237), since `::` starts hover text in `.npd`. Edge labels starting with a quote or `:` are quoted, an id that is an `.npd` keyword keeps its edge, and a headerless flowchart starting with a word like `Diagram` imports again.

### Known limits
- macOS builds are still not notarized.
- Charts are not available on macOS in either edition; only the message changed.
- Tested on Linux; not run on a real Mac for this release.

---

## [0.1.134] — 2026-11-13

**macOS fixes for the REST Client and the menu bar, and a status bar that describes the tab you are on.**

### Changed
- **macOS menu bar: 9 top-level menus instead of 14** (macOS truncated the titles): File, Edit, Search, View, Tools, Format, Settings, Window, Help. Encoding and Language are under the new Format menu; Utilities, Plugins, Macro and Run are at the end of Tools. Items and shortcuts are unchanged. Linux and Windows keep the 14 menus.
- REST Client: Open in tab has no icon (the system's blank-page icon vanished on macOS when disabled).
- Tool tabs (Welcome, REST Client, Noter, Terminal, diagrams, Compare, formatter panels) show their name in the status bar instead of editor fields.

### Fixed
- REST Client: the Headers / Body tab labels were clipped on both sides on macOS. The tabs were sized with the 10 px app font while the labels were painted at 12 px; the 12 px size is now set on the tab bars, so one font measures and paints them. On Linux and Windows the tabs are a few pixels narrower.
- REST Client: Send Request hints show the platform's keys (`⌥⌘R` on macOS, `Ctrl+Alt+R` elsewhere) in the Body pane, the Feature Guide, the Keyboard Shortcuts list and "How REST Client Works".
- REST Client: after a binary or empty response the Body pane no longer shows the "Set a method and URL" hint.
- Status bar: on a tool tab it kept the last editor's length, position, line endings, encoding and INS. Clicking the encoding in the status bar did nothing on any platform; it now opens the Encoding menu.
- Feature and Tool Guide: no longer mentions a "Features" menu or a "?" menu, and says the formatter panels are in Tools.

### Not verified
- The macOS fixes are tested on Linux with the Mac conditions reproduced and checked in Linux screenshots; as of writing they have not been run on a real Mac (including the macOS app menu and the Window / Help system items with the new menu bar).

---

## [0.1.133] — 2026-11-12

**The tools that change your text can no longer change what it means, the AI assistant stops losing work, MCP goes from 49 to 119 tools, and the REST client runs `.http` files.** Several old behaviours changed because they could lose or alter data; see "Changed" below.

### Added
- **MCP server: 49 → 119 tools** (Read 46 / Act 22 / Write 51). Editing (sort, dedupe, trim, join and reverse lines; case; comments; duplicate, delete and move lines; line endings and encoding; undo and redo; regex, match-case and whole-word find and replace, also across all open tabs on one card); tabs and files (activate, close, reload, rename, save all, read-only); pure text tools (hash, Base64 and URL encoding, diff, bracket check and fix, explicit JSON repair, Markdown conversion, Mermaid import, symbol list, password generation, hex dump); view and settings (theme, word wrap, zoom, folding, bookmarks, Preview pane, an allow-listed set of preferences, workspace folder); Git (stage, unstage, commit, branches, stash, discard, hunks, conflict resolution, fetch, pull fast-forward only, push never forced); Noter (search, rename, trash, restore, delete, export, reminder snooze / dismiss / delete); data (`describe_table`, `test_connection`, connection management without passwords, approved single-statement `execute_sql`); REST (`parse_http_file`, cURL conversion both ways, `rest_request` after approval). Every write still shows an Approve/Deny card. Not exposed: shell commands or the terminal, plugins, the updater, SSH key generation, stored passwords or keys.
- MCP remote gateway scope `write_external`, required for the five writes that reach outside the editor (`execute_sql`, `rest_request`, `git_fetch`, `git_pull`, `git_push`); never granted by default.
- MCP Approve card shows a countdown and flashes the taskbar entry; clients that send a progress token receive progress notifications while a card waits.
- **REST client runs `.http` / `.rest` files**: several requests per file separated by `###`, a Send marker beside each, Send Request in the context menu and `Ctrl+Alt+R`. `{{variables}}` from `@name = value` lines and `http-client.env.json` / `http-client.private.env.json` through an Environment dropdown; a request with an undefined variable is not sent. Import cURL and Copy as cURL (variables stay unexpanded). Response headers view, Open in tab, Save, Cancel; binary and very large responses are summarised. History of the last 50 requests, with secret header values and password/token-style body fields saved as `<redacted>`.
- CI starts every packaged Linux and Windows artifact for real: Linux tarballs (Lite and Full), `.deb` (in a clean container), `.rpm`, AppImage and the Windows portable zips.

### Changed
- **JSON Format** no longer repairs invalid JSON; it leaves the text untouched and reports the line and column. Use **Fix + Format**.
- **JSON Fix + Format** repairs only unambiguous faults (trailing commas, comments, single or curly quotes, unquoted keys, Python `True`/`False`/`None`, raw control characters in strings, a missing colon, a comma missing at a line break), lists every change with its line and column in the banner, and declines anything ambiguous with the reason: brackets missing at the end of a file (indistinguishable from truncation), `NaN`, an extra closing bracket.
- **HTML "Fix + Format" is now "Check + Format"**: it formats the page, or leaves it unchanged and says what to fix and where. It never adds closing tags or writes a report into the page.
- AI quick actions honour **Auto-attach**: with it off, or outside Coding mode, they send only the selection and ask for one if there is none.
- On SQL Server connections a column literally named `receive` now asks for approval.
- MCP: `format_json`, `format_sql` and `format_html` moved to the read tier; `format_html` returns an error when the formatter declines.
- Changing a saved connection's driver, host, port or user through MCP clears its stored password.
- Noter no longer touches the Documents folder at startup unless you use Noter (removes a macOS permission prompt for people who never opened it). When the system blocks the Noter folder, Noter and the MCP note tools say so.

### Fixed
- **JSON Format and Minify changed meaning**: `-0` became `-0.0`, 30-digit integers were rounded, duplicate keys were dropped, escapes were re-encoded, and Minify could remove spaces inside strings. Only whitespace changes now.
- **HTML Format and Minify changed rendered output**: spaces between inline tags, `<pre>` / `<textarea>` content, `<` inside scripts, comments and attribute values; Minify could join script lines so a `//` comment swallowed the following code. Tags, attributes, text, scripts and comments are now copied byte for byte.
- **Bracket Auto-Fix altered balanced code** (more than half of balanced samples) and counted brackets inside strings, comments, regexes and template text. It now never touches balanced code and lists what it inserted or removed. Bracket Check no longer replaces your text with its report.
- AI Fix reported success when the model's reply was not valid JSON, or was HTML the formatter could not follow.
- AI chat: a quick action with no model selected wiped the conversation on screen and on disk; sending while a reply streamed lost the partial reply.
- OpenAI-compatible models that reject `max_tokens` or `temperature` get one automatic retry with `max_completion_tokens` / without temperature, remembered for the session (no model names are matched).
- Data mode works with just a CSV open or attached.
- Coding agent: a write no longer reloads over a tab with unsaved edits (you get the normal "File Changed" prompt); `apply_diff`, `write_file` and Compose's Apply keep the file's encoding, byte-order mark and line endings, and refuse a file that cannot be written back safely; two Compose edits to the same file both land; `write_file` is atomic.
- Data analyst CSV loading follows RFC 4180; money and percentages load as numbers; unambiguous dates are stored as ISO; the preview shows the exact column names SQL needs; header detection handles a pandas-style empty first cell and numeric header cells.
- MCP: `goto_line` and `set_language` ignored `tab_id`; a stale id is now an error everywhere. A write waiting on its card follows its document if tabs move, or fails cleanly if it closes. The card header was black on dark in Dark and Monokai. Diagram tools accept `tab_id`, and `export_diagram` offers only the formats the app supports. Exports are written atomically. `mcp-endpoint.json` is removed on SIGTERM/SIGINT.
- The `.deb` and `.rpm` now declare the Qt SVG library; the `.deb` did not start on a clean install made without recommended packages.
- The macOS launch test no longer changes a developer's own preferences when run outside CI.

### Security
- **Read-only SQL check: six bypasses closed** after an adversarial review that ran about a thousand inputs and executed many on DuckDB and SQLite: statements behind nested block comments; `EXPLAIN ANALYSE` and quoted-option forms that execute a write; PostgreSQL `U&"…"` names that dodged the function deny-list; the wider `dblink_*`, large-object, advisory-lock and admin function families; SQL Server Service Broker, loop and `xp_cmdshell`-family statements after a `SELECT`; DuckDB file reads through quoted or dotted table names. The PostgreSQL, MySQL and SQL Server rules were verified against the classifier, not live servers. Ordinary queries the check used to block (`COUNT(comment)`, `MIN(start)`, nested `REPLACE()`, DuckDB `PIVOT`, `EXPLAIN ANALYZE SELECT`) now run.
- The AI agent's `search` applies the secrets deny-list and no longer follows symlinks out of the workspace; `write_file` through a symlink that points outside the workspace is refused; `list_dir` shows deny-listed files by name only.
- `git_show` and `git_diff` cannot print deny-listed files (`HEAD:.env` and similar), redact them from larger diffs, and never run external diff or textconv commands.
- MCP project search and file open judge a symlink by its target. Saving or exporting over MCP to shell start-up files, `authorized_keys`, autostart folders, cron spools, git hooks, `.gitconfig` or credential files is refused before any card.
- `config.json` (API keys) and `db-connections.json` are written owner-only (0600) on Linux and macOS, atomically, and a looser existing file is tightened on load.
- The cloud-free build has no cloud Settings button or dialog.
- Pre-release review hardening: approval cards show every line break, control character and the full text; a REST request, git write, tab close or reload runs only if it still matches its card; the SQL approval path scans the whole statement and SQL Server reads refuse number-glued keywords and ODBC `{call}`; nothing under `.git/` and nothing in Notepatra's own settings folder can be read or written by the AI or MCP; agent edits, notes, drafts, the session file and chat history never write through a planted symlink; ODBC field values cannot inject connection-string keywords.
- MCP `execute_sql` can approve one ordinary write on SQL Server (ODBC) connections.

### Known issues
- The PostgreSQL, MySQL and SQL Server safety rules were not run against live servers.
- The Windows MSI and setup program have no launch test.
- `.http` files have no syntax highlighting; request bodies from a file (`< path`) and response chaining are not supported. Redirects are not followed (the target is shown).

---

## [0.1.132] — 2026-11-12

**macOS hotfix: the v0.1.131 DMGs did not start.** No application source changed; Linux and Windows builds are functionally identical to v0.1.131.

### Fixed
- **macOS: both DMGs (standard and Full) exited at startup.** The app bundle was missing `libbrotlicommon.1.dylib` (Qt cocoa plugin → `libfreetype` → `libbrotlidec` → `libbrotlicommon`). A Homebrew library on the build machine gained the dependency between the v0.1.130 and v0.1.131 builds, and the packaging step did not copy it. Reported by a tester on macOS 27 / Apple Silicon.
- macOS: WebP and TIFF images did not load (their libraries' own dependencies, such as `libsharpyuv`, were not bundled).
- macOS: the bundled `libssl` referenced a build-machine path for `libcrypto`.

### Added
- `scripts/macos-bundle-closure.sh`: every library the macOS app needs must be inside the bundle or the build fails; runs on both bundles after signing and on the DMG-staged copy.
- `scripts/macos-launch-smoke.sh`: the macOS build starts the packaged app and fails if it cannot open.
- `scripts/test-macos-bundle-closure.sh`: Linux-runnable self-test of the checker, run by `release-check.sh`.

### Security
- `rust-core`'s test-only `tempfile` dependency now resolves `rustix` 1.1.6 (RUSTSEC-2026-0486, unsound xattr functions in 1.1.4). It is not linked into any shipped binary.

---

## [0.1.131] — 2026-11-06

**Safer saves, a tighter AI SQL gate, a Preview pane that keeps its promises, and macOS that opens files from Finder.**

### Fixed
- **Saves deleted the original before the new copy was in place.** Noter note saves, the AI's `apply_diff`, saved database connections and chat history removed the target, then renamed the temp file onto it; a failed rename lost both. A single `NpAtomic::replaceFile` helper now replaces in one step (MoveFileExW / rename(2) + fsync) and keeps the target's permissions. A source-guard test fails if the pattern reappears anywhere under `src/`.
- **Rename overwrote an unrelated file.** Tab-menu and File › Rename ignored a failed rename, then saved the document under the new name, over any existing file there. Rename now refuses an existing name, saves unsaved edits first, and rolls back on failure.
- **AI `query_sql` could read any local file on DuckDB connections** (`read_text`, `read_csv_auto`, quoted function names, `FROM 'file'` scans). Unapproved AI queries now run with DuckDB's filesystem locked (`enable_external_access=false`, or local disk disabled plus `lock_configuration` for https/s3 connections) and the restricted classifier refuses file readers and quoted-string table references.
- **Writes could hide behind a read.** SQL Server batches without `;` (`SELECT 1 DROP TABLE t`), backslash and E-string escapes, `$tag$` strings, MySQL `#` / `--1` / `/*! */` comments, and a carriage return ending a `--` comment could all smuggle a second statement. The classifier now reads each query under every dialect's lexing rules and needs all of them to agree it is a single read; on ODBC any state-changing T-SQL verb needs approval.
- **Read-only SQLite connections were opened read-write**; they now use `QSQLITE_OPEN_READONLY`. `csv_query` uses the same read-only verdict as `query_sql`. "Approve all queries this turn" no longer lifts the read-only check on later reads.
- **Preview pane Stop and the 120 s timeout only worked for DuckDB.** On Qt SQL drivers a runaway cell stayed busy forever and could block quitting. Stop now frees the cell at once and discards the late result.
- **The HTML preview could load remote resources** (saved and untitled tabs both connected out). It now uses a private profile whose request interceptor allows only `file:`, `data:` and `qrc:`.
- SQL cell results were wiped by tab switches and edits; the pane did not refresh after Save As, rename or a language change.
- **macOS:** files opened from Finder, Open With or the Dock opened nothing (no `QFileOpenEvent` handler); ⌘Q toggled the AI panel instead of quitting; Replace sat on ⌘H (system Hide); on macOS 15 a stopped Ollama or llama-server showed "Unknown error" instead of the hint to start it.
- Line Comment's context-menu hint showed Ctrl+Q, and the AI shortcut was listed three different ways.

### Added
- Preview pane: remembered across launches with its width; `Ctrl+Shift+Return` runs a SQL cell and advances; Run SQL Cell commands in the View menu; a `.sql` file without `-- %%` runs the statement under the cursor; `Ctrl+C` copies result cells as TSV; NULL shown dimmed on every driver.
- macOS: DMG with an Applications link; explicit Quit / Preferences / About menu roles; Gatekeeper first-launch note on the download card and the MCP page.
- Welcome tab cards and Feature Guide sections for the Preview pane, Data analyst, Diagram and the MCP sidecar (Welcome icons no longer use emoji); Help › Documentation and Help › Show Welcome Tab.
- New suites `test_atomic_write`, `test_rename_tab_file`, `test_file_open_event`, `test_shortcuts_discoverability`, `test_preview_persist`; registered suite count is now **86 on Full, 83 on Lite** (was 81 / 78).

### Changed
- v0.1.130's notes said the HTML preview loaded nothing remote and that a multi-statement SQLite cell ran its first statement. Neither was true; the docs now say what the code does.

### Known issues
- A stopped SQLite query keeps one CPU core busy until it ends or the app quits.
- The Qt SQLite driver still refuses cells with several statements.
- The macOS app is not notarized.
- RUSTSEC-2026-0387 (`crypto-bigint` 0.5.5 timing variability, via `ssh-key` → `p256`/`p384`) has no compatible fix; carried as a documented ignore because ECDSA keys are only generated locally, once, offline.

---

## [0.1.130] — 2026-10-20

**A Preview pane beside the editor: Markdown and HTML rendered live, Jupyter notebooks shown as notebooks, and plain `.sql` files that run cell by cell.** Open it with View → Preview Pane, `Ctrl+Shift+V`, or the new Preview button on the built-in tools row. Website layout problems on phones are fixed in the same release.

### Added
- **Preview pane** (`View → Preview Pane`, `Ctrl+Shift+V`, and a **Preview** eye-icon button at the end of the built-in tools row showing ON/OFF). It sits right of the editor tabs in a draggable splitter (55/45 by default), follows the current tab, and shows a one-line placeholder on a tab it cannot preview. Toggling it off returns the full width to the editor. It is not saved in the session.
- **Markdown (`.md`)** rendered live with Qt's GitHub-dialect parser (headings, emphasis, lists, task lists, pipe tables, fenced code, block quotes, links), re-rendering 250 ms after you stop typing. Relative images resolve against the file's folder; Light, Dark and Monokai each get matching colours. `http`/`https`/`mailto` links open in the system browser, `#anchor` links scroll.
- **HTML (`.html`, `.htm`, `.xhtml`)**: Lite renders through Qt's built-in rich-text engine (a CSS subset); Full renders with the real Chromium engine, with relative images and stylesheets beside the file loading. JavaScript is disabled, no remote resources load, and the page cannot navigate the pane (meta-refresh, forms and iframes are blocked). HTML over about 1.5 MB falls back to the built-in engine even in Full.
- **Jupyter notebook viewer (`.ipynb`)**: the file still opens as JSON text; the pane shows markdown cells rendered, code cells with `In [n]:` counts and the kernel language, and outputs (streams, `execute_result` / `display_data` as text, HTML tables or embedded PNG, and error tracebacks with ANSI colours stripped). nbformat 4 only; `<script>` tags in HTML outputs are removed. Read-only: cells are not executed.
- **SQL cells (`.sql`)**: a file with `-- %%` separator lines becomes a notebook (the VS Code / Jupytext convention; the file stays plain SQL). `-- %% [markdown]` or `-- %% md` starts a notes cell rendered as Markdown. Each SQL cell has a **Run** button, a status line and a result table; **Run All** stops at the first error; **Stop** cancels; `Ctrl+Return` runs the cell under the cursor, only while the pane shows a SQL notebook.
- **Connection chooser for SQL cells** (the AI assistant's and the MCP server's SQL paths and their read-only gates are untouched): **Scratch (SQLite, temporary)**, **Scratch (DuckDB, temporary)** in Full builds, and every saved connection from Settings. Cells on a saved connection are read-only until **Allow writes** is ticked. Results are capped at 500 rows; queries run off the GUI thread.
- Two new suites: `test_notebook_render` (53 assertions) and `test_preview_pane` (60+ assertions driving a real MainWindow offscreen).

### Changed
- **Website layout.** Pages are now verified at desktop width and at 390 px. The download flavour cards and latest release card fit phone screens, the docs page's wide tables and long inline code no longer widen the page, and the top bar wraps on phones.
- Registered suite count is now **81 on the Full build, 78 on Lite** (was 79 / 76).

### Fixed
- **FAQ card headings wrapped one word per line**, because the shared card grid assumed an icon column.
- **Download flavour cards and the latest release card overflowed phone screens.**
- **The docs page's wide tables and long inline code widened the page.**
- **The top bar could not wrap on phones.**

### Known issues
- Stop interrupts DuckDB queries immediately; for SQLite and the Qt SQL drivers it only flags the request and the cell stays busy until the server returns (120-second ceiling).
- With the Qt SQLite driver, a SQL cell containing several statements runs only the first.

---

## [0.1.129] — 2026-08-22

**`ssh-keygen` puts your username and your machine's name into every key it makes; this one leaves the comment blank.** The Password Generator's two radio buttons become a left rail — Password / Passphrase / **SSH key** — and the new page generates a real OpenSSH pair locally, off the GUI thread, with the public line and its SHA256 fingerprint shown and the private key hidden until asked for. Separately, `.npd` diagrams are drawn flat, gain two light palettes and a theme-following default, and learn groups, notes, legends and dashed edges.

### Added
- **SSH key page in the Password Generator.** A left rail replaces the mode radios — **Password**, **Passphrase**, **SSH key**, each its own page, reachable with `Alt+1` / `Alt+2` / `Alt+3`. The menu entry is now Tools → "Password Generator — Passwords / Passphrases / SSH keys", and the Welcome card names the SSH page.
- **Key types** — Ed25519 (recommended, the default), ECDSA P-256, ECDSA P-384, RSA 3072, RSA 4096, and RSA 2048 marked *legacy*. Each entry's tooltip says when it is the right pick.
- **The comment field defaults to EMPTY, on purpose.** `ssh-keygen` defaults it to `user@host`, which copies your account name and your machine's name into every `authorized_keys` file the key is ever pasted into, on servers you do not control. Type a label if you want one; nothing is written there for you.
- **Optional passphrase** encrypting the private key with `aes256-ctr` and `bcrypt-pbkdf` (16 rounds) — the same construction `ssh-keygen` writes, asserted by a test, so `ssh-add` and the rest of OpenSSH read the file directly.
- **The public line and its SHA256 fingerprint are shown immediately; the private key stays off-screen** until "Show private key" is ticked. The 30-second clipboard wipe arms for the private key only — copying the public line does not arm it, because a public key is not a secret.
- **"Save private key…" creates the file, sets it to `0600`, then writes**, so the key is never briefly world-readable. It refuses to overwrite an existing file and writes the `.pub` companion at `0644` beside it. The suggested filename follows the key type (`id_ed25519` / `id_ecdsa` / `id_rsa`).
- **Generation runs off the GUI thread** — Ed25519 is effectively instant, RSA-4096 measured 1.6–5.9 s with the window still responsive.
- **Diagram (`.npd`): `direction LR|TB`, dashed edges (`a -.-> b`, `a <.-> b`), `group "Label" : a b c`, `note <id> "text"`, and `legend dashed "…"` / `legend #hex "…"`.** Every id in a group must be a real node and a node belongs to one group only; the legend box appears only when at least one `legend` line exists. Mermaid import maps `-.->` and `subgraph … end`.
- **Light diagram palettes `paper` and `slate`**, and **`palette auto` as the new default** — it follows the app theme (light → `paper`, dark → `default`) and re-renders on a theme change.

### Changed
- **Every password draw now goes through the OS random source** (`getrandom`) via the Rust core, and so do the SSH keys. `QRandomGenerator::system()` is now the fallback, not the source. This is a correction rather than an upgrade: on x86-64 Qt fills from the CPU's `RDRAND` first — ~7 million draws issued zero `getrandom` syscalls under `strace` — so "the OS CSPRNG" described something else before. Rejection sampling and the draw-again set guarantee are unchanged, so the bits figure means exactly what it meant in v0.1.128.
- **Diagrams are drawn flat** — no gradient, no drop shadow, a 1.5 px border, the application font, and a tighter grid (hGap 64, vGap 96). A per-node colour renders as a tint on a light palette and as a solid fill with auto-contrast text on a dark one.
- Binary grows about **0.6 MB** for the pure-Rust crypto (RustCrypto `ssh-key` 0.6.7). No new runtime dependency and no network.

### Fixed
- **The same arrow defect in two older panels.** The SQL Formatter's *Indent* spinner had no up/down arrows at all, because its panel stylesheet listed `QSpinBox` as a selector; and the REST Client's method combo had no arrow, because it styled `QComboBox::drop-down` without supplying a `::down-arrow` image. Both are fixed the same way — the spinner is themed by palette, and the `::drop-down` rule is gone — so each keeps its existing look and gets the platform's own arrow back. A new source lint, `test_qss_arrows`, reads `src/*.cpp` and fails the build on any of the three shapes: a QSS selector naming a spin box, a `::drop-down` rule without a `::down-arrow`, and the CSS border-triangle idiom. `notes.cpp`'s combo rule was checked and is clean.
- **RSA key size was silently ignored.** `PrivateKey::random` always produced 4096 bits whatever size was asked for; keys are now built through `RsaKeypair::random(bits)`.

### Known issues
- **Existing `.npd` files with no `palette` line change appearance** — they now resolve to `palette auto` and render light on a light theme. Add an explicit `palette default` (or any named dark palette) to pin the old look.
- **`group`, `note`, `legend`, `direction` and `layout` are now reserved words** — a file using one as a node id must rename that id.
- **Windows does not set the `0600` permission** on a saved private key; the call is POSIX and is skipped there. Check the file's permissions after saving.
- **RSA-4096 takes 1.6–5.9 s** to generate. Ed25519 does not.
- **The 30-second clipboard wipe cannot reach a clipboard-history tool** — it only removes the value if the system clipboard still holds it.
- **A `note` widens the row it sits in**, because the layout reserves room for the card beside (or below, under `direction LR`) its node.
- **Mermaid bare ids inside a `subgraph` are not grouped yet** — a node appearing there only as a naked id is imported but left outside the generated `group`.
- **RUSTSEC-2023-0071 (`rsa` 0.9.10, pulled in by `ssh-key` 0.6.7 for the RSA key types)** — the Marvin attack, a timing sidechannel in RSA private-key operations (decryption/signing), with no fixed crate release available. Key *generation* is the only thing Notepatra asks of it; Ed25519 and ECDSA go through `ed25519-dalek` / `p256` / `p384` and do not touch it. Carried as a documented ignore in `rust-core/.cargo/audit.toml`, to be re-evaluated when `rsa` 0.10 lands.

### Internal
- Assertion counts this release: `test_passwordgen` 67, `test_passwordgen_panel` 99, `test_npd_parser` 117, `test_mermaid_import` 44, `test_diagram_view` 19 (new suite), and 175 Rust tests. Full offscreen `ctest` is **79/79 green** (76 on Lite). The suite count reached 79 with `test_qss_arrows`, measured from a configured tree rather than assumed.
- SSH interoperability is asserted against the *system* `ssh-keygen` — `-y` reproduces the public line, `-lf` the fingerprint, `-y -P` opens the encrypted key and rejects the wrong passphrase. Those tests skip where OpenSSH is absent, so a green run on a machine without it proves less.
- `moc_passwordgen.cpp` removed from version control; `moc_*.cpp` is now ignored.

---

## [0.1.128] — 2026-08-20

**A built-in password generator whose strength number is a count rather than an opinion.** Most generators show a heuristic score of how complicated the output *looks*; this one shows the base-2 logarithm of how many distinct values the current settings can produce — which is why it drops slightly when you tick "At least one from each set", because a guarantee rules out every password that misses a set. One new tool, no new dependency, and it ships in every build including the default Lite binary.

### Added
- **Password Generator** — a built-in tool on the Built-in Tools toolbar (the **Password** button, third, immediately after **AI**) or Tools → "Password Generator — Random / Passphrase". It is a toggle: press it again while the "Password Generator" tab is focused and the tab closes. Brand colour is fuchsia `#A21CAF`. Both modes generate 1 to 100 independent values at once, with Generate, Copy, Insert into editor and Open in new tab. No network, no download, no backend, no AI — it works fully offline, and randomness comes from Qt Core, so nothing was added to the dependency list.
- **Random characters** — length 4 to 256 (default 20) over a-z, A-Z, 0-9 and Symbols, plus a free-text "extra characters" field for anything else (whitespace and control characters are ignored). Optional "Exclude look-alikes" drops `0 O 1 l I`; "At least one from each set" is on by default. Default settings report 129 bits.
- **The symbol set is 27 characters** — `! # $ % & ( ) * + , - . / : ; < = > ? @ [ ] ^ _ { } ~` — and deliberately leaves out the single quote, double quote, backslash, backtick, pipe and space, because those are the characters that break when a password is pasted into a shell command, a YAML file or a database connection string.
- **Passphrase** — 3 to 24 words (default 6) drawn from a built-in 2,048-word list, so each word is worth exactly 11 bits and six words is 66 bits. The wordlist is compiled into the binary; no dictionary file is read at runtime. Separator is hyphen, period, underscore, space or none, with optional "Capitalise each word" and optional "Append two digits", which adds log2(100) bits.
- **The bits figure is computed by inclusion-exclusion when the each-set guarantee is on**, so it goes *down* rather than up. That is correct — the constraint shrinks the space of possible passwords — and it is the number most generators decline to show, advertising the unconstrained count while enforcing the constraint.
- **Draws come from `QRandomGenerator::system()`**, Qt's cryptographic generator, never the seeded `global()` one — and the provenance is worth stating exactly, because it is not the obvious reading: on x86-64 Qt fills from the CPU's **RDRAND** instruction first and only falls back to the OS entropy pool (`getentropy`/`getrandom` on Linux, `RtlGenRandom` on Windows) for whatever RDRAND declines to supply. Measured under `strace` on a release build, ~7 million draws issued **zero** `getrandom` syscalls. Excluding the CPU RNG from a threat model means bypassing Qt; it cannot be configured. Draws use rejection sampling so no character is more likely than another merely because the alphabet size does not divide 2^32. The each-set guarantee is enforced by drawing again until it holds, **not** by placing one character from each set and shuffling — placement would make some strings more likely than others and would make the bits figure a lie.
- **Nothing generated is written to disk.** The panel is a plain widget rather than an editor, and session save/restore, the AI-context sweep and the MCP read verbs are all gated on a tab being an editor, so a generated value is never written to `session.json`, never sent to an AI backend, and not readable by a connected MCP client. Copy places the value on the system clipboard and takes it back after 30 seconds — but only if the clipboard still holds that value, so it never clobbers something copied in the meantime.

- **Every control explains itself on hover.** Both mode radios, the length slider and spin box, each character-set checkbox, the look-alike and one-of-each switches, the word count, separator, capitalise and append-digits options, the readout, the strength meter, the Generate button and both group boxes carry a tooltip saying what the control does and what it costs — including the ones that add no entropy at all (a fixed separator and blanket capitalisation are not random choices, and the tooltips say so).

### Fixed
- **Spin-box and combo arrows rendered as solid black squares.** The panel stylesheet used the CSS border-triangle idiom — `width: 0` plus transparent side borders — which a browser renders as a triangle and Qt's stylesheet engine renders as a filled box. It would not have looked native on Windows or macOS either. `QSpinBox` and `QComboBox` are now left out of the stylesheet entirely and themed by `QPalette`, so the platform style keeps drawing its own arrows and the disabled state still greys correctly when a value sits at its minimum. This matches how `preferences.cpp` and `notes.cpp` already theme their widgets. Note `sqlfmtpanel.cpp` and `restclient.cpp` still style these classes in QSS without sub-control rules and have the same defect; that is a separate fix.
- **`clippy::chunks_exact_to_as_chunks` (new in Rust 1.98) failed the Rust Quality job** against pre-existing code — two UTF-32 decoders in `rust-core` and the minimal SHA-1 in the sidecar. Rewritten with `as_chunks`, which yields the same full chunks and drops the same remainder. Because that hash derives the socket name, it now carries a known-answer test against all four FIPS 180-1 vectors, including the million-byte multi-block case.

### Internal
- 78 C++ suites on the Full build (75 on Lite), up from 76 and 73. The two new suites are **`test_passwordgen`** (the entropy maths and the CSPRNG draw paths) and **`test_passwordgen_panel`** (the widgets). Full offscreen `ctest` is 78/78 green.
- No MCP verbs were added; the tool count stays 49. The session-privacy claim was verified by inspecting `session.json` with the Password Generator tab open and focused — it recorded zero tabs.

---

## [0.1.127] — 2026-08-07

**A sixth credential door, found by retesting v0.1.126 — and the reason there keeps being another one.** `select_range` let a client highlight any range of a private key and `get_selection` read it back, so the file was readable in chunks while five other doors correctly refused. This release stops adding guards to a hand-maintained list and moves the check to the one place buffer text is fetched.

### Security
- **`select_range` + `get_selection` returned credential-file contents** that `open_file`, `read_tab`, `find_in_tab`, `search_project` and `resources/read` all refused. `get_selection` was exempted on the reasoning that a selection is human-made, so reading it back implies consent — but `select_range` lets the *client* choose the range, which makes that reasoning false. `apply_edit` was a quieter form of the same thing: it reads the buffer as a match oracle, so "no match" versus an approval card naming the match reports what a file contains, one probe at a time, without ever returning text.
- **The fix is structural, not a sixth guard.** Three consecutive releases shipped this same defect shape — v0.1.125 unified two divergent copies of the deny *list*, v0.1.126 added the check to four verbs, and the retest then found a fifth and sixth. Every fix was correct and none converged, because what kept going stale was the **enumeration**. Buffer text now leaves the host through exactly one accessor, `McpBridge::tabTextFor`, which refuses before returning; `select_range` refuses to *stage* a selection over a credential file at all. A test lints `mcp_bridge.cpp` and fails the build on any direct `m_host.tabText` / `m_host.selection` call, so a verb added later cannot quietly reintroduce the class.

### Fixed
- **`read_tab`'s truncation marker claimed a 5 MB cap whatever cap actually applied.** Ask for `max_bytes: 100` and the text still ended `[truncated at 5 MB]`. The tool result is plain text with no side channel, so the counts the bridge sends were never reaching the caller at all. The marker now reads `[truncated: showing N of M characters]`.
- **`select_range` advertised `tab_id` in its `inputSchema` and then rejected it** with `-32602 unexpected argument`, so a client generating calls from the published schema failed. The v0.1.126 sweep matched only the single-line `reject_extras` form and `select_range` is the one written multi-line. A new test now walks the entire tool list and asserts every advertised `tab_id` is genuinely accepted, rather than trusting a per-verb check.
- **`list_open_tabs` published the field as `id` while every verb takes `tab_id`.** Both names are emitted for one release so v0.1.126 clients keep working.

### Corrected
- The v0.1.126 notes said `read_tab` "always reports `truncated` and `total_chars`". That is true of the editor↔sidecar wire and **not** of the MCP tool result, which is plain text. The docs now describe the marker instead. The v0.1.126 entry below is left as shipped rather than quietly rewritten.

### Internal
- 98 C++ suites and 66 sidecar protocol tests; all three fixes red-state verified by restoring the pre-fix code. The lint and the behavioural test were confirmed to fail independently — the lint catches a raw call site even when no one has thought to test the verb it appears in.

---

## [0.1.126] — 2026-08-07

**A retest of v0.1.125 confirmed all four Windows fixes and found nine more defects underneath.** The severe one is the same leak from a different door: v0.1.125 taught `search_project` to skip credential files, but `open_file` and `read_tab` were never told, so an agent that asked for `~/.ssh/id_rsa` **by name** still got the whole key back. All nine are fixed. No new editor features.

### Security
- **The credential deny-list guarded one door out of four.** `PathDenylist::isSecretPath` ran only in `search_project`'s filesystem walk. `open_file` opened `~/.ssh/id_rsa` with `isError:false` and `read_tab` returned the entire private key; `find_in_tab` returned the matching key lines; and `search_project`'s **open-tab leg** read the same file straight out of the buffer while the disk leg refused it. Guarding a discovery path while leaving the direct-request path open is not a guard. All four now route through the same list, and `open_file` refuses *before* the tab exists so the file never reaches the screen either.

### Fixed
- **`format_json` invented structure and reported success.** The MCP path called the JSON panel's auto-**fixer**: `[1,2` came back as `[1,2]`, `{oops` as `{\n oops`, `not json at all` with its spaces deleted — every one of them `isError:false`. A truncated config file became syntactically valid and semantically invented, so an assistant that formatted and wrote it back fabricated data the user never had. The MCP path now validates strictly first and fails with a parse position, which is what the tool's description has always claimed. The panel keeps its fixer: a human sees that repair and can undo it.
- **A search with zero matches was reported as "No workspace folder is open".** Whether a folder is open is not a fact about the query, but the error fired only when the open tabs happened to miss — so the same tabs answered "not found" for one query and "you have no folder open" for another. Empty results is a successful search: `{results: [], truncated: false}` with the reduced scope carried in a `notice`.
- **`search_project` never sent the `workspace_searched` and `scope` fields v0.1.125 promised.** The C++ bridge had sent them all along; the Rust `SearchResults` struct declared only `results` and `truncated`, so serde discarded the rest before the tool result was built. Two layers, one contract, one of them updated.
- **Without `--socket` the server fabricated everything and said so only in `--help`** — which the consumer, a language model, never reads. Drop the flag from a config and the assistant confidently described three files that did not exist, on POSIX paths, on a Windows box, and reported the editor as 0.1.118. Every mock result now carries a `[MOCK DATA]` content block and `_meta.mock`, `initialize` reports `serverInfo.mock` plus instructions, and the mock reports its own real version.
- **`find_in_tab` rejected a `title` that `read_tab` accepted** with `-32602 unexpected argument`. Two hand-written resolvers on neighbouring tools that had drifted; there is one resolver now.
- **`tools/list` and `prompts/list` accepted an invalid pagination cursor and returned the full list**, which is indistinguishable from "your cursor was valid, here is page 2". This server never issues a `nextCursor`, so any cursor is invalid and gets `-32602`.

### Changed
- **Tabs have a stable `id`.** Every write verb addressed its target by positional `tab_index`, which re-points at a different document the moment a tab to its left closes — and out-of-range was the *lucky* case, because a shifted-but-valid index wrote silently with only the approval card standing in the way. `list_open_tabs` publishes an `id` that survives reordering, save-as and its neighbours closing, and every verb that names a tab accepts `tab_id`. `tab_index` still works.
- **`read_tab` takes `max_bytes` and always reports `truncated` and `total_chars`.** The 5 MB ceiling was the only bound, so a 2.7 MB buffer came back whole and could fill an assistant's entire context in one call with no way to ask for less — while `search_project` and `run_sql` had been negotiable all along.

### Internal
- `rust-core` gains `json_parse_error` (strict, non-repairing, RFC 8259) alongside the existing repairing formatter, exported as `npc_json_parse_error`.
- Nine new regression tests, each red-state verified by restoring the pre-fix code rather than negating a condition — including the mock-transport marker, which had to become a separate content block after a text prefix was found to corrupt every JSON-returning tool on the surface.
- **Known gap:** the strict-JSON validator is unit-tested in `rust-core`, but its wiring into `MainWindow`'s `formatText` host lambda is verified by inspection — that lambda is not reachable from the bridge's fake host.

---

## [0.1.125] — 2026-08-07

**A one-word MCP search could return the contents of your SSH private key. Fixed, along with three other defects found by testing the MCP server on Windows — and the Windows binary finally reports its real version after 124 releases claiming 0.1.0.** No new editor features; every change is a fix.

### Security
- **`search_project` returned the contents of credential files.** `read_file` refused `~/.ssh/id_rsa` while a one-word search returned its matching lines. The credential deny-list existed in **two** hand-maintained copies that had drifted in *both* directions — `ai_tools.cpp` had `*.tfvars`/`*.tfstate`/`.pypirc`/the `.env` family/`authorized_keys`; `git_hunk_apply.cpp` had `*.jks` and an unanchored `id_rsa`; neither was a superset — and `search_project` consulted neither. `src/path_denylist.h` is now the single list, built as the union, with all three callers routed through it.
- **`search_project` walked the user's entire home directory.** `FileExplorer`'s constructor set `m_rootPath = QDir::homePath()` as a display placeholder, and four guards read it as "the workspace" — including the AI CSV sandbox and a security guard that had therefore never once closed. `workspaceRoot()` now stays empty until a folder is opened; with no workspace, `search_project` searches open tabs only and reports `workspace_searched` and `scope` so a partial search cannot be mistaken for a complete one.

### Fixed
- **`goto_line` past end-of-file reported success from the top of the document.** Scintilla rejects an out-of-range position and leaves the cursor at line 1, while the response read `{"line": 99999, "ok": true}`. Since `insert_text` defaults to the cursor, an assistant aiming at the end of a file wrote at the beginning, behind an approval card that looked correct. `Editor::gotoLine` clamps and returns where it landed; the verb reports `line`, `requested_line` and `clamped`.
- **`insert_text` with `col` but no `line` silently dropped `col`** and wrote at the cursor. Silently relocating a write is the one failure an approval gate cannot protect against — you approve the text, not the destination. It is an error now.
- **The MCP sidecar hung on every unrecognised argument.** `--version` printed nothing and blocked on stdin; `--sokcet` silently started the **mock** server so the client received fabricated tabs that looked like a real editor; a mistyped subcommand like `sevre` fell through the same way. All exit 2 with a message naming what was typed.
- **The AI workspace root flapped on every Ctrl+Tab**, swapping chat history and cancelling pending write approvals mid-conversation. It is sticky per session now; opening a folder re-latches it. `MainWindow` exposes four distinct accessors, because "what folder is the user working on" has four different right answers — scoping (empty means refuse), first open file's directory, save-dialog suggestion (may fall back broadly; the user sees and edits it), and the sticky AI session root.
- **Windows binaries reported version 0.1.0 to winget, SCCM, Intune and File Properties → Details** for 124 releases — the `.rc` carried a hardcoded `0,1,0,0`. It is generated from `project(Notepatra VERSION …)` now, and a CI step reads `VersionInfo.FileVersion` back off the shipped `.exe` and fails the build on a mismatch.

### Internal
- Chat history migrates from the old `sha1($HOME)` key by **copy**, not move, so nothing is lost regardless of which key a session resolves to.
- Every new test red-state verified by restoring the pre-fix code rather than negating a condition — a hand-written sabotage of `search_project` still produced the correct answer and made a sound test look weak. Failure signatures matched the original Windows reports: `{"line": 99999, "clamped": false}`, `workspace_searched: true` with no workspace, and "leaked contents of keystore.jks".
- 76 C++ suites and 91 Rust tests locally; 73 suites and 192 Rust assertions on Windows, including a real `QLocalServer` round-trip and the named-pipe integration test.

---

## [0.1.124] — 2026-07-28

**Invisible characters are now visible — 527 of them, where Notepad++ draws 113 — and two Find/Replace bugs that were quietly destroying user text are fixed. A file containing a zero-width space used to look exactly like a file without one; Notepatra's only symbol support was whitespace dots and EOL markers, so every zero-width, bidirectional and exotic-space codepoint was undrawable.**

### Added
- **View → Show Symbol rebuilt to Notepad++'s eight-item structure**, with its labels in its order. The non-printing (49) and control/Unicode-EOL (64) tables are transcribed from Notepad++'s source byte-for-byte, abbreviations included — `ZWNBSP` for U+FEFF rather than "BOM", `OSPM` for U+1680, `SGCI` for U+0099.
- **"Show Every Other Invisible Character"** — the 414 codepoints Notepad++'s fixed tables miss, so its blind spots are not inherited: variation selectors (U+FE0F and the 240 in plane 14), the TAG block U+E0020–E007F (a complete invisible ASCII alphabet), the Hangul fillers, the combining grapheme joiner, the Braille blank, and the rest of Unicode's format category. "Show All Characters" drives all five toggles, so it means what it says.
- **Codepoint display mode** — blobs can read `U+200B` instead of `ZWSP`, matching Notepad++'s NPC display mode.
- Show Symbol settings now **persist across restarts** and apply to every tab; previously none of them were saved. Defaults match Notepad++ (everything off except the control-character display).
- Compare panes and the formatter output panels draw symbols too — two files differing only by an invisible character used to render as identical lines the diff insisted were different.

### Fixed
- **Replace All silently deleted any replacement containing `$`.** The replacement was handed to the regex engine as a substitution *template*, so `$100` parsed as capture group 100 and expanded to nothing; `$var`, `${HOME}` and `a$b` lost text the same way while the status bar reported success. Match case defaults to off, so this was the out-of-the-box path, and Replace All in All Opened Documents repeated it across every tab.
- **Replace reported replacements it had not made, and overwrote unrelated selections.** On a freshly opened tab it printed "Replaced 1 occurrence" over an untouched buffer *and* skipped that match permanently; once armed it overwrote whatever was selected regardless of whether it matched. It now verifies the selection is genuinely a match before editing, and otherwise degrades to Find Next.
- **Find in Files reported "0 hits" for files it never opened.** The default `*.*` filter reached Qt's literal wildcard matching, which demands a dot in the name, silently skipping `Makefile`, `Dockerfile`, `LICENSE` and `.gitignore`. `*.*` now means any file, as in Notepad++.
- **Mark All highlighted the wrong spans.** Match offsets were computed into a lowercased *copy* of the document, and lowercasing is not length-preserving in UTF-8, so one such character shifted every later highlight with the error accumulating. Matches also assumed the pattern's length, which is wrong for every regex.
- **Indent guides rendered as a white-on-black barber pole in Dark and Monokai.** Scintilla's reserved indent-guide style was never themed, so it kept its default black-on-white and the guide's background became the brightest thing on screen. Guides are on by default, so this reached every dark-theme user.

### Verification
Every fix was verified by reverting it and confirming the new tests go red, and that only the expected assertions fail. Symbol tests measure real laid-out pixel width rather than reading back what Scintilla stored — a representation round-trips perfectly while drawing nothing. Replace tests click the actual dialog buttons, because the engine-level tests passed on code that destroyed text once the dialog was in the loop. Rendering cost is not measurable: a 20,000-line document lays out in the same time with all 527 representations installed as with none. Full suite: 75 C++ test suites on the Full build (72 on Lite), plus 158 Rust tests.

### Verifying this release
Same as previous — SHA-256, cosign, SLSA. See SECURITY.md.


## [0.1.123] — 2026-07-23

**The "Save As" dialog now uses the native OS file dialog — the Windows Explorer tree everyone is used to. Save As was the only Notepatra dialog still forced to Qt's own plain "Look in:" list (no folder tree); it now uses the native Windows / macOS / Linux dialog, matching "Open", "Open Folder", and "Save a Copy As", which were already native. The 72-language file-type dropdown is preserved and extensions stay correct.**

### Changed
- **Save As and Save-on-close now use the native OS file dialog** (Windows Explorer with the folder tree; native macOS/Linux panels) instead of Qt's own non-native dialog forced since v0.1.88.1. This makes Save As consistent with every other Notepatra file dialog, which already used the native one.

### Fixed
- The extension-handling that made v0.1.88.1 go non-native is now solved without reading the dialog's (unreliable-on-native) selected filter: `setDefaultSuffix()` is driven by the **current tab's language**, and a post-Accept net appends that extension only when the returned path has none — so a bare name on a Python tab saves `.py`, and a typed extension is always honoured (never `foo.js.py`).

### Verification
- GUI-verified in the running app on Linux: the native GTK dialog opens with the places sidebar and the "Python" filter preselected; typing a bare name saved `renamed_by_test.py` on disk. The last-directory memory from v0.1.122 continues to work through the native dialog.

## [0.1.122] — 2026-07-23

**Save & Open dialogs remember your last folder — on every platform (Windows, Linux, macOS). Saving a brand-new file, "Save a Copy As", "Open", and "Open Folder as Workspace" previously reopened at the home folder every time; they now start in the directory you last used, and it persists across restarts. "Save As" still prefers the current file's own folder when it has one — the remembered directory is only the fallback for untitled buffers and secondary dialogs, so existing behaviour is unchanged.**

### Fixed
- **Every Save/Open dialog now remembers the last-used directory.** A brand-new untitled buffer's Save As, "Save a Copy As", "Open", and "Open Folder as Workspace" all opened at `QDir::homePath()` on every invocation — so saving into a project folder and then saving the next file sent you back home. They now start in the remembered directory. The bug was cross-platform (Windows, Linux, macOS all used the same hardcoded fallback).
- **Self-healing fallback.** A remembered directory that was deleted, or lived on a removable drive that's since been unplugged, is ignored — the dialog falls back to the home folder rather than failing. Empty/nonexistent paths never poison the next dialog.

### Changed
- The last directory is persisted in the app config (`lastDir`) and updated on every successful open and save, surviving a quit/relaunch. "Save As" continues to prefer the current file's own directory when the file has a path; `lastDir` is only the fallback.

### Tests
- New `test_last_dir` regression suite (72 suites total) pins the directory-extraction, deleted-folder guard, and home-fallback logic; red-state verified (reverting the fix makes it fail) and confirmed against the compiled Linux binary, including the real Save As dialog opening in the remembered folder.

## [0.1.121] — 2026-07-21

**MCP design hardening — 6 fixes found by live-driving all 48 verbs against a running v0.1.120 editor. The read-only Welcome tab (index 0) is no longer a silent trap: `list_open_tabs` now reports an `editable` flag on every tab and the read/insert/compare/save verbs gate on it. `save_tab` gains an optional Save-As `path` so an AI can persist a `new_tab`; a new `select_range` verb (48 → 49 tools; Read 24 / Act 14 / Write 11) makes `replace_selection` usable; `git_*` falls back to the editor's startup directory; generic errors become specific and actionable; and inline/exported charts now render on Qt 5.15 WebEngine.**

### Added
- **`select_range`** (Act tier) — select a range of text in a tab by line/column or character offset, so the existing `replace_selection` write verb has a selection to act on. Tool count 48 → 49; tiers now **Read 24 / Act 14 / Write 11**.
- **`save_tab` gains an optional `path`** (Save-As) so an AI can persist a `new_tab`'s content to disk. It stays a Write-tier, approval-gated verb — the path is validated before the approval card, and the destination is shown on the card.

### Fixed
- **The Welcome tab (index 0) was a silent trap.** `list_open_tabs` now marks every tab with an `editable` (bool) flag, and the read / insert / compare / save verbs gate on it — an AI that lands on the read-only Welcome tab now gets a specific error instead of a silent no-op.
- **`git_*` verbs fall back to the editor's startup working directory**, so Git works when Notepatra was launched from inside a repository with no workspace open (previously they reported "not a git repository").
- **Specific, actionable error messages replace generic ones** — "could not insert", "could not open compare view", and "needs Save As" now explain what went wrong and what to do.
- **Charts render on Qt 5.15 WebEngine.** The chart bundle now polyfills `Object.hasOwn` and `structuredClone` before the Vega scripts load, because Qt 5.15's WebEngine (Chromium ~87) lacks them — this had been breaking all chart rendering there (`render_chart` returned `rendered: true` while drawing nothing; `export_chart` surfaced `e.isString`).

### Security
- The Save-As `save_tab` and every other write verb still go through the same in-editor Approve/Deny card (120 s auto-deny, one card at a time, no headless bypass); the gate lives in the editor process. `select_range` is Act-tier and non-destructive.

## [0.1.120] — 2026-07-20

**MCP full control — 48 tools + a remote gateway, and the sidecar now actually works on Windows and macOS. The `notepatra-mcp` sidecar grows from 35 to 48 tools (Read 24 / Act 13 / Write 11), making every sub-app AI-drivable (Diagram, Noter, Data-analyst, Charts) with capability discovery. A new opt-in, loopback-only remote gateway pairs a client over an authenticated channel with fail-closed scopes; writes still require a physical Approve click in the editor. Windows gets a prebuilt signed sidecar zip and a one-click `.mcpb` bundle.**

### Added
- **13 new MCP tools** (new totals: Read 24 / Act 13 / Write 11 = 48):
  - **Diagram control:** `create_diagram` (Act), `get_diagram_source` (Read), `set_diagram_source` (Write).
  - **Data-analyst:** `list_connections`, `run_query`, `list_tables` (Read), `open_data_analyst` (Act), `export_query_results` (Write) — reaches saved PostgreSQL / MySQL / SQL Server / SQLite / DuckDB connections that `run_sql` cannot.
  - **Charts (Full):** `render_chart` (Act), `export_chart` (Write).
  - **Noter:** `open_noter` (Act).
  - **Discovery:** `list_languages`, `get_capabilities` (Read).
- **Remote gateway** (opt-in, feature-gated `remote`, loopback-only): `serve` / `pair` / `connect` modes; 8-digit HMAC pairing → 256-bit bearer token (SHA-256 stored, `0600`); fail-closed scopes (`read_only` / `read_act` / `write_request`) enforced at dispatch; `tools/list` filtered by scope. The default `cargo install` build stays crypto-free (hmac/sha2 behind the feature); the editor never listens on the network; writes forward to the local Approve card — no remote bypass.
- **Windows prebuilt sidecar** `notepatra-mcp-windows-x64.zip` (signed; no Rust toolchain needed) and a one-click **`.mcpb`** Claude Desktop bundle (`notepatra-mcp.mcpb`), both covered by SHA-256 checksums, cosign signatures, and SLSA provenance.

### Fixed
- **The Windows named-pipe transport deadlocked on every verb — the sidecar had never completed a tool call on Windows.** The pipe was opened without `FILE_FLAG_OVERLAPPED` and a reader thread parked permanently in `ReadFile`; because a synchronous Windows file object serializes I/O, that parked read blocked every outgoing write indefinitely, and the write carried no timeout so the read timeout never engaged. Only the first request *after* the greeting hung — the greeting itself worked, since the bridge speaks unprompted, which is why the transport looked healthy. Reads and writes are now gated on a command channel so a write is only ever issued while the reader is idle, making the deadlock impossible by construction. This also fixes an EOF-starvation and handle/thread leak on teardown (`Drop` closed only the writer), and a latent hang when a >64 KB payload was written to an editor busy showing an approval dialog. Caught by the new Windows named-pipe test suite.
- **The sidecar could not find a running editor on macOS.** The socket path was computed as `$TMPDIR||/tmp` + name, but Qt binds under `NSTemporaryDirectory()` (`/private/var/folders/…/T/`), so the sidecar reported "Notepatra is not running" against a running editor. The editor now publishes its actual bound endpoint to `<config>/mcp-endpoint.json` (atomic, `0600`) and the sidecar dials that first, falling back to the computed guess — so older editors keep working in both directions.
- `.mcpb` bundles selected the wrong binary on two platforms: all of `darwin` mapped to the arm64 build (a hard exec failure on Intel Macs, which Rosetta cannot translate), and `linux-arm64` was packed but had no selector, so ARM64 Linux got the x64 binary. macOS now ships a lipo'd universal binary with per-slice assertions, and Linux dispatches on `uname -m`.

### Changed
- `set_language` resolves case-insensitively + common aliases (`python` → `Python`, `cpp` → `C++`, …) and echoes the canonical name it applied.
- `git_*` and `search_project` fall back to the active file's directory when no workspace folder is open, so Git works on any open repository file.
- The sidecar's Windows named-pipe transport and the remote gateway are now covered by real runtime tests, and `cargo test` (both feature sets) runs on all four platform jobs instead of Linux x64 alone.

### Security
- `run_query` (Read-tier, card-less) reaches saved named connections, so its read-only classifier's file-read denylist now spans SQLite / MySQL (`LOAD_FILE`) / PostgreSQL (`pg_read_server_files`, `pg_ls_dir`, `pg_stat_file`, …) / DuckDB, guarded by a five-engine regression test. Read-only SQL is never an arbitrary-file-read primitive.
- The new write verbs (`set_diagram_source`, `export_query_results`, `export_chart`) go through the same in-editor Approve/Deny card (120 s auto-deny, no headless bypass); the gate lives in the editor process.
- Remote-gateway token files are now ACL-restricted on Windows (`icacls /inheritance:r`), matching the `0600` posture already applied on Unix — previously they inherited broad directory permissions.

## [0.1.119] — 2026-07-18

**MCP depth — 35 tools. The `notepatra-mcp` sidecar grows from 22 to 35 tools in three tiers (Read 18 / Act 9 / Write 8): read-only Git, read-only SQL, Noter reminders and `.npd` validation, plus approval-gated write verbs for creating/appending notes, setting reminders, and exporting diagrams. Windows named-pipe transport is now supported. `run_sql` is SELECT-only and, on the Full/DuckDB edition, engine-sandboxed.**

### Added
- **13 new MCP tools** (new totals: Read 18 / Act 9 / Write 8 = 35):
  - **Read (no approval):** `list_reminders`, read-only Git (`git_status`, `git_diff`, `git_log`, `git_show`, `git_branch`), `validate_npd`, and `run_sql` (SELECT-only).
  - **Act (visible, no approval):** `open_note`.
  - **Write (human-approved):** `create_note`, `append_note`, `set_reminder`, `export_diagram`.
- **Regex search:** `find_in_tab` and `search_project` gained an optional `{regex: true}` flag (Qt-compatible pattern; invalid patterns rejected with a clear error).
- **Windows named-pipe transport** — the sidecar connects to the running editor over `\\.\pipe\<name>`, so `--socket` works on Linux, macOS, and Windows alike (the Windows client was a stub in v0.1.118). Prebuilt Windows sidecar binaries are not yet in the signed bundle — build from source or `cargo install notepatra-mcp`.

### Security
- **The approval gate extends to the 4 new write verbs** (`create_note`, `append_note`, `set_reminder`, `export_diagram`): same in-editor Approve/Deny card, 120 s auto-deny, FIFO, no headless bypass, gate in the editor process.
- **`run_sql` is SELECT-only** via the SQL classifier and, on the Full/DuckDB edition, runs in an engine sandbox: the file is materialized into an in-memory table, then `SET enable_external_access=false` (one-way) is issued before the untrusted SQL runs, so it cannot read host files even via `read_text` / `read_csv_auto` / `glob` / replacement scans; `csv_path` is confined to the open workspace, and results are row- and cell-capped. An adversarial security pass hardened `run_sql` before ship.

### Testing / CI
- Full offscreen ctest **71/71**, Lite **68/68**, **60** sidecar cargo tests, and a live editor-plus-sidecar end-to-end run across all **35** tools. `stale-text-check.sh` MCP tool count bumped to 35 (still derived from the sidecar dispatch table).

### Notes
- The 13 new tools live in the separate `notepatra-mcp` sidecar, so the bare **Lite editor binary is unchanged at 12.4 MB** on Linux x64.

---

## [0.1.118] — 2026-07-17

**MCP support — your editor, readable by your AI. New standalone `notepatra-mcp` sidecar (stdio JSON-RPC 2.0 Model Context Protocol server) + a hardened local-socket bridge in the editor: 22 tools in three tiers, with every write gated behind a human Approve/Deny card inside the editor window. Local socket + stdio only.**

### Added
- **`notepatra-mcp` sidecar** (notepatra-mcp/, Rust, serde-only): spec-compliant stdio MCP server — protocol revision `2025-06-18`, with `2025-03-26` / `2024-11-05` accepted from older clients. `--socket` targets the running editor over a dedicated per-user local socket; without it, a built-in mock editor serves the full protocol for client testing.
- **22 tools in three tiers:** read (10: `list_open_tabs`, `read_tab`, `get_selection`, `get_status`, `app_info`, `list_recent_files`, `find_in_tab`, `search_project`, `list_notes`, `read_note`), act (8: `open_file`, `new_tab`, `goto_line`, `set_language`, `compare_tabs`, `format_json`, `format_sql`, `format_html`), write (4, human-gated: `insert_text`, `replace_selection`, `apply_edit`, `save_tab`).
- **MCP resources** — every open tab as `notepatra://tab/N`, every Noter note as `notepatra://note/<basename>` (collisions fall back to URI-encoded full paths) — and **3 prompts**: `review-current-file`, `explain-selection`, `summarize-notes`.
- **Editor bridge** (src/mcp_bridge.cpp): dedicated `-mcp` QLocalServer opened on launch, greeting-first handshake, 16 verbs, hardened parsing; wire contract byte-exact against the sidecar.
- Works with **Claude Desktop, Claude Code, OpenAI Codex CLI, the OpenAI Agents SDK**, and any spec-compliant stdio MCP client; cloud-only connector surfaces (ChatGPT / claude.ai web connectors) documented as unable to reach a desktop editor.
- **Prebuilt release artifacts:** `notepatra-mcp-linux-x64.tar.gz`, `notepatra-mcp-linux-arm64.tar.gz`, `notepatra-mcp-macos-arm64.tar.gz` — cosign-signed like every other artifact. Linux/macOS first; the Windows named-pipe client is a stub with a clear error until a future release.
- **New docs page** [notepatra.org/mcp.html](https://notepatra.org/mcp.html): tool reference, per-client setup, approval model, limitations, FAQ; MCP sections added to README, docs.html, llms.txt, and the site.

### Security
- **Write tier is human-gated in the editor process:** the four write tools show a non-modal Approve/Deny card inside the Notepatra window, auto-deny after 120 s, queue FIFO one card at a time, drop on client disconnect, and have **no headless bypass** — no visible window means `approval unavailable`. The gate lives in the C++ bridge, not the sidecar, so no MCP client can write without a human click.

### Fixed
- **Bare-binary size claim corrected 12.4 → 12.2 MB** (Linux x64, measured from the shipped artifact — the v0.1.117 dead-code removal shrank the binary past the advertised number).

### Testing / CI
- 47 sidecar cargo tests (protocol + socket-bridge suites) and `test_mcp_bridge` (315 assertions) in ctest; full offscreen suite 68/68; live end-to-end script (real editor + real sidecar; write approval exercised in the C++ suite) 17/17.
- `release-check.sh` gains a `cargo test` gate for notepatra-mcp; `stale-text-check.sh` derives the MCP tool count from the sidecar dispatch table and asserts every docs surface matches.

---

## [0.1.117] — 2026-07-17

**The honesty release — a 32-agent adversarial audit of every component; every confirmed defect fixed; ~4,100 LOC of dead code removed; ~150 dormant Rust tests promoted into CI. No new deps, same bare binary (slightly smaller).**

### Fixed
- **Find in Files results were discarded** — matches were written to a widget that was never shown; they now stream into the persistent results panel like Find All (src/findreplace.cpp).
- **"Match whole word" ignored by Count / Replace All / Replace All in All Opened / Find in Files** — now honored via the same matching path Find Next uses.
- **Find All line numbers wrong in non-ASCII documents** — position accumulator mixed byte and UTF-16 offsets; now consistently UTF-8 bytes.
- **Replace All with zero matches dirtied the document** — now early-returns.
- Replace-tab Find Next ignored Extended (\n, \t) mode; dead search controls (direction radios, in-selection, dot-matches-newline) hidden until implemented; unsaved-tab search results no longer open a bogus "Untitled" file; Mark gained a Search-menu entry.
- **UTF-32 save/reload corrupted non-BMP characters** (emoji written as surrogate halves, truncated on reload) — proper UCS-4 conversion both ways, with a new byte-level round-trip regression test (src/editor.cpp).
- **Noter export had no UI entry point** — the fully-built, unit-tested PDF/Markdown exporter is now wired into the note context menus (src/notes.cpp).
- Noter pop-out: resizable (QSizeGrip), pin shows checked state, WA_StyledBackground so its border paints, titles elide; Noter dialogs follow Dark/Monokai (explicit palette); sidebar restore affordance after Ctrl+Alt+B; reminder banner flash capped; permanent-delete confirm shows the note title, not the raw `.trashed-…` filename.
- "Double-click to close tab" preference was a dead setting — implemented (src/tabmanager.cpp); manual tab colors re-keyed by widget so they survive reorder/close.
- Terminal: real Stop button (terminate→kill), false "Ctrl+C in the editor" help removed, external-terminal handoff platform-guarded (Win/macOS), menu action no longer a checkable unbounded spawner.
- Welcome "Open folder…" now gives visible feedback; Compare's dead Stage/Revert buttons hidden (their internal-jargon TODO dialogs deleted); merge helper no longer orphans its window on no-conflict files (connect-before-attach).
- Chart export dialog and merge helper are theme-aware in Light/Dark/Monokai (were single-theme); Lite QtCharts bar with array y renders grouped multi-bar matching Vega (was an error).
- `.po` files: comment shortcuts + auto-detection; Python Save As filter no longer claims `.pyx`/`.pxd`; unreachable `{"S","ASM"}` extension entry removed (net extension count unchanged at 238).
- Font pack: the NO_CLOUD gate the header claimed now exists; false "URLs pinned to tag" comment corrected.
- UI smoke script derives its expected version from CMakeLists (was hardcoded "0.1.58").

### Changed
- **Image attach no longer gated by a hardcoded vision-model allowlist** — attachments go to whatever model is selected; backend errors are surfaced (project no-allowlist policy).
- Voice-input button hidden unless Linux with `arecord` + `whisper` on PATH.
- AI interaction log scrubbing unified on CredScrub (~20 patterns, was a weak 7-pattern copy).

### Removed
- ~4,100 LOC dead code: notes_panels.cpp/.h (three never-constructed panel classes), notes_context_menus.cpp/.h (zero call sites), six unreachable notes_template embed renderers, phantom root test_comprehensive.cpp (never compiled), dead CMake EXISTS blocks (notes_bridge/notes_slashmenu), dead PDF-pack plumbing in plugin_loader, orphaned Noter QSS.

### Testing / CI
- **~150 Rust-core unit tests now run in CI** (quality workflow) **and gate releases** (release-check.sh) — previously never executed anywhere; +7 new search.rs tests.
- test_gitpanel registered into ctest (was tracked but never compiled) with a real selector bug fixed; suite total stays 70, all green.

### Docs / discoverability
- New docs sections: Encodings (detection table, reload-vs-convert, BOM round-trip), Font Pack; corrected Compare menu paths/algorithm, terminal Stop + REPL notes, two-step wrap, autosave interval, side-panel wording, vision-attach behavior; Noter export + pop-out documented.
- New `docs/llms.txt` (AI-assistant summary, counts gated by stale-text-check), AI-crawler-friendly robots.txt, CITATION.cff, CODE_OF_CONDUCT.md.

---

## [0.1.116] — 2026-07-06

**Two focused, adversarially-verified fixes — no new features, same bare binary, no new deps.**

### Fixed
- **Compare view readability** — the changed-*word* highlight (inline diff) used a deep red/green fill at high opacity that buried the text. Now a soft wash with a crisp red/green outline: the word is still clearly marked (and red vs green obvious), but the text reads through. Passes WCAG AA in Light, Dark, and Monokai. Only the inline fill opacity changed (src/compare.cpp).
- **Updater picks the right edition** — the release-asset picker scored all installer variants identically, so which one you were offered depended on GitHub's asset ordering (a Full user could get a Lite installer, or vice-versa). Now deterministically selects the installer matching this build's edition (Lite/Full × cloud/local-AI) across Windows/macOS/Linux, regardless of asset order. Download/SHA-256-verify/launch path unchanged. Covered by 17 new order-independence + edition tests (test_updater 45/45).

### Deferred (not shipped)
- The Windows-only report — in-app update prompting for the *previous* version's MSI in Downloads during an upgrade — was investigated. The obvious MSI major-upgrade reschedule was found to risk deleting the freshly-installed Qt DLLs on every Windows upgrade (per-build component-GUID churn) while likely not fixing the prompt, so it was **not shipped**. The proper fix (stable component GUIDs + a real Windows upgrade test) is tracked as a follow-up.

Full offscreen ctest 70/70.

---

## [0.1.115] — 2026-07-05

**The AI assistant and Data-analyst mode are now safe by construction — a five-wave hardening sprint took the coding assistant from grade B to A- and the data-analyst piece from C+ to A-.** No new dependencies, same bare binary, no user-facing feature changes: a pure safety, robustness, and quality release. Full ctest 70/70 (three new security/gate suites, 217 new assertions), 8 red-state proofs, and an adversarial re-verification fleet that caught and closed a regression a fix itself introduced.

### Fixed — Data-analyst database safety
- **Real read-only enforcement (3 layers).** On-disk analysis databases open engine-level read-only (DuckDB `access_mode=READ_ONLY`; the in-memory CSV ingestion scratch stays writable). A structural SQL classifier replaces the bypassable prefix allowlist — it strips comments/literals, enforces a single statement, and walks every token, so CTE-wrapped DML, `EXPLAIN ANALYZE <DML>`, `SELECT … INTO`, stacked statements, `INSTALL`/`LOAD`/`ATTACH`/`COPY`, assignment-form `PRAGMA`, and side-effecting functions (`load_extension`, `OPENQUERY`, `nextval`, `pg_terminate_backend`, …) are rejected and routed to a human approval card. PostgreSQL/MySQL sessions get a server-side read-only transaction backstop.
- **Human approval for DB mutations.** A data-changing query surfaces an inline card previewing the exact SQL and runs only on Approve; the model's own `confirm: true` self-approval is removed.
- **Genuine cancel + no OOM.** Queries run off the GUI thread with a timeout and a Stop button that actually interrupts a running DuckDB query (`duckdb_interrupt`); results are row-capped before materialization so a cross-join can't OOM.

### Fixed — AI coding assistant safety
- **Mode-aware tool registry:** the read-only Ask segment and Data mode no longer receive `write_file`/`apply_diff`, and the host refuses a mutating call on any read-only surface; Compose's dry-run is host-enforced.
- **Atomic file writes** via `QSaveFile` — a failed write leaves the original byte-for-byte intact (fixes a window that could destroy both copies); byte-exact rollback preserved.
- **"Approve all this turn" is scoped per kind** — approving file writes no longer authorizes a later DB mutation; pending approvals discard on switch to Ask.
- **Truncation is a distinct, recoverable state** with an inline "Response cut off — Retry" affordance and cause (context-limit / content-filter / network-drop / backend-abort); truncated replies now recorded in the AI Interaction Log.
- **Keyboard pass:** Esc-hide, focus-input shortcut, Edit-Plan Space/Enter, approval-card Enter/Esc; inner "Chat" segment renamed **Ask** with persisted segment selection; empty-state prompt card.

### Testing
- The previously-phantom read-only-gate test (git-excluded, never compiled) is now real, tracked, and CI-run — 143 assertions. New `test_ai_write_gate` (44) and `test_db_query_runner` (30, real `duckdb_interrupt`). Full offscreen ctest **70/70** (up from 67), every security fix red-state proven (revert → fast fail → restore → green). A 5-agent adversarial fleet re-verified all fixes; a fix-introduced classifier regression was caught and closed (`WITH … <outer DML>`), 23/23 re-verified with no new regression.

### Known trade-offs (deferred, non-blocking)
- Raw model-authored Vega specs lack a `data.url` CSP; CSV Latin-1 fallback + newline-less-giant-file guard unimplemented; DB passwords XOR-obfuscated not keychain-stored. All defense-in-depth / robustness — none allow an unapproved mutation or leak on normal use.

---

## [0.1.114] — 2026-06-11

**The Windows "double-click does nothing" ghost-open class is dead, and the whole open pipeline is hardened on every platform. 13 deep-dive findings + 30 fleet-confirmed follow-ups (a second adversarial fleet audited the fixes themselves and caught 3 serious bugs the first wave introduced) — every serious finding fixed and pinned by tests; 7 low-priority items documented as deferred (see Known trade-off + task backlog). Full ctest 67/67 (13 new test binaries), 16/16 real-binary multi-process smoke. Same bare binary, no new dependencies.**

### Fixed — opening files
- **Greeting-gated single-instance forward** — the running instance proves it is alive *before* the payload is sent (no payload can sit deliverable in the pipe after a fallback), every byte is confirmed drained before reporting success, and a genuinely hung primary yields a visible temporary window with the requested files instead of silence. Double opens are structurally impossible (`singleinstance.cpp`, `main.cpp`, `remoteopen.cpp`).
- **Windows non-ASCII paths** — argv arrived through the ANSI codepage and mangled accents/Cyrillic/CJK paths into silent drops; arguments now come from `QCoreApplication::arguments()` (true UTF-16 via GetCommandLineW) through an extracted, unit-tested `parseCliArgs()` (`cliargs.cpp`).
- **Missing files surface a notice** — forwarded not-found args, stale recent entries, vanished session files and CLI typos all ended in a silent return; each now queues a non-modal notice on the app's real surface (the lazily-created phantom second status bar is gone) (`mainwindow.cpp`, `main.cpp`).
- **`--line` contract** — applies to the FIRST file as `--help` promises (CLI and forwarded opens), never jumps an unrelated tab when that file fails to open, and no longer consumes a filename that follows a valueless `--line`. Relative not-found args absolutize against the *secondary's* cwd before forwarding (`cliargs.cpp`, `mainwindow.cpp`).
- **Cold-start races** — the Windows mutex race-loser retries through the primary's startup window (NoAck is retryable, bounded ~4 s); the Unix listen-loser re-probes before `removeServer` so it can never unlink a LIVE primary's socket and split the session across two writers (`main.cpp`).
- **Old-protocol compatibility** — the primary attaches its reader before writing the greeting and pre-drains kernel-buffered bytes, so a fire-and-forget secondary from an older version can't have its payload destroyed by the greeting write hitting a closed pipe (`main.cpp`, `remoteopen.cpp`).

### Fixed — session safety
- **Session-passive windows prompt on close** — `--new` / hung-primary-fallback windows AND the live-owner restore-skip window have `saveSession()` no-op'd by design; closing one silently discarded every unsaved buffer. All now route modified tabs through Save / Discard / Cancel, never delete the primary's crash evidence, and the restore-skip window says it is session-less up front (`mainwindow.cpp`).
- **Atomic session writes on Windows** — `MoveFileExW(REPLACE_EXISTING|WRITE_THROUGH)` replaces the remove-then-rename gap that left zero copies on disk mid-swap (`mainwindow.cpp`).
- **Live-owner restore skip** — a second instance launched while the first is mid-restore no longer clobbers session.json with its own empty state (write-gate for the skipping instance's lifetime), and a session tab whose file vanished is reported instead of silently dropped (`mainwindow.cpp`).
- **Deferred cold-start restore** — session restore runs after first paint behind a PID-stamped `.restoring` marker, so a hung restore can't brick the next launch and a kill-retry can't wipe the tab list (`mainwindow.cpp`).

### Fixed — freezes and crashes
- **File → Close All infinite loop** — `while (count) closeTab(0)` fought the keep-one-tab backfill forever (100% CPU; Cancel re-prompted infinitely). Pre-existing for many releases. Bounded descending sweep, Cancel aborts; Close Others now tracks the kept tab by widget, not stale index (`mainwindow.cpp`).
- **Watcher-vs-close-prompt use-after-free** — a file deleted externally while a tab-close Save prompt was open stacked a "File Deleted" box whose "No" deleted the very editor the close prompt held. Every modal in the window now raises the one-at-a-time watcher gate (cleared only after post-modal mutations), and indices re-resolve after any nested event loop (`mainwindow.cpp`).
- **Remote-open re-entrancy** — a forward arriving while a load modal (large-file confirm) was open re-entered the flush and duplicated the half-constructed tab; guarded (`mainwindow.cpp`).
- **Status-bar word count** — cached + debounced (2 MB suppression cap); typing in multi-MB files no longer recounts the document per keystroke, and giant pastes are guarded by a bulk-load RAII (`mainwindow.cpp`, `editor.cpp`, `statusbar.cpp`).
- **Crash observability** — an async-signal-safe crash flag written from the signal handler; the next launch surfaces "closed unexpectedly" *then* clears it (`crashflag.cpp`).

### Added
- 13 new test binaries pinning the open pipeline end-to-end: `test_single_instance` (greeting protocol incl. slow-reader drain + zero-bytes-after-recovery), `test_remote_open`, `test_cold_start_order`, `test_cli_args`, `test_standalone_window`, `test_session_autosave_guard`, `test_watcher_prompts` (incl. the UAF repro, verified red against ungated code), `test_preshow_modal_hygiene`, `test_crash_flag`, `test_crash_notice_mainwindow`, `test_bulk_settext_guard`, `test_statusbar_wordcount_perf`, `test_occurrence_highlight_cap`.
- 6-scenario real-binary multi-process smoke (cold start, forward+ACK, `--new`, graceful quit, crash-flag cycle, kill -9 recovery).

### Known trade-off
- A primary busy >~3 s (huge session restore) sends a double-click to a visible temporary window instead of queueing it — data-safe (those windows prompt on close) and noted in-app.

### Verifying this release
Same as previous — SHA-256, cosign, SLSA. See SECURITY.md.


## [0.1.113] — 2026-06-06

**Noter reaches A (audit grade C- → A). v0.1.112 fixed the audit's findings; an adversarial re-verify then audited the *fixes* and surfaced 12 more serious issues (3 critical + 9 high), several introduced by v0.1.112's own changes. This release closes all 12 properly; a fresh 7-dimension regrade scores Noter A. Full ctest 54/54, every finding covered by a dedicated contract test. Same bare binary, no new dependencies.**

### Fixed — Noter data safety
- **Todos-checklist nav no longer destroys an unsaved note after a failed save** — `openTodosChecklist()` bypassed the M2c Stay/Discard/Save-a-copy guard and replaced the editor unconditionally, silently discarding the only copy of an unsaved delta when the save had failed. The guard was extracted into a shared helper and now gates both the note-switch and the checklist-nav paths (`notes.cpp`).
- **A conflict raised during navigation stays visible** — when a flush-on-navigate diverted an externally-modified note to a conflict copy, the destination note then loaded cleanly in the same synchronous stack and hid the conflict banner before it ever painted. A one-shot `m_conflictNoticePending` flag keeps the "changed on disk" banner up (`notes.cpp`).
- **A conflict copy keeps its real title** — the rescue path stamped the raw `…(conflict …)` filename stem as the display title, which the next save then burned into the title meta. It now resolves the real display title (`notes.cpp`).

### Fixed — Noter reminders
- **A fired/replayed reminder shows even with no note open** — the reminder banner was a child of the editor stack page, which a `QStackedWidget` hides when the empty page is current (the default state and the exact state during reminder replay), so on tray-less desktops it never showed. The banner is now pinned above the page stack and shows on both pages (`notes.cpp`).
- **Renaming a note follows its reminders** — rename moved the file and re-pointed action rows but left the synthetic reminder rows at the dead old path, so clicking the reminder red-errored the editor with "Could not open" and cleared the current path. A new `NotesTodos::repathNote` migrates every row to the new path (`notes.cpp`, `notes_todos.*`).

### Fixed — Noter AI Extract
- **Rapid re-trigger can't double-fire or leak a wait cursor** — the pre-flight reachability probe spins a nested event loop; a second Extract trigger delivered during it re-entered and stacked a second request + a second override cursor (one wait cursor leaked app-wide). A single-flight latch — made exception-safe via RAII so it can never stick and deadlock future Extracts — no-ops the re-entrant trigger (`notes.cpp`).
- **Extract applies to the note it was launched on** — the reply could land up to ~125 s later with a different note current; the result (and any reminders it scheduled) used to write into whatever note was open when the model answered. The launch note is now pinned through the deferred apply (`notes.cpp`).

### Fixed — Noter editor fidelity
- **Switching theme on a checklist note no longer corrupts undo/redo** — the theme switch re-merged per-line checklist char formats into the live document (an undo-recorded edit applied in place with no compensating stack clear), truncating the user's redo stack on every Light↔Dark↔Monokai switch. Undone lines now inherit themed ink and done lines keep their baked format, so the switch performs zero document edits (`notes.cpp`).

### Fixed — Noter performance
- **Body search can't freeze the app on a malformed/oversized note** — the searchable-text extractor used two `DotMatchesEverything` regexes whose lazy `.*?` re-scanned to end-of-string at every opening tag, going quadratic on a multi-block `.html` with unclosed `<style>`/`<script>`/`<head>`; a 2 MB Inbox note froze the GUI thread for ~150 s. It is now a linear single-pass `QString::indexOf` scanner (~1.4 s on the same input) (`notes_storage.cpp`).

### Fixed — AI coding assistant
- **`apply_diff` writes inserted lines byte-exact** — `new_lines` were decoded whenever the matched old region was clean, so a correct insertion containing a C escape (`printf("…\n")`, a quoted `\"`) was split across a real newline into non-compiling code. Decoding now happens only with per-hunk evidence that the hunk itself was double-escaped (`ai_tools.cpp`).
- **Approved agent writes keep the assistant honest** — the Agent write-gate's early-return skipped the direct-path bookkeeping, so an approved write never reset the perseveration guard (a now-valid identical earlier-failed call was wrongly refused as `repeated_call`) and logged no action (a write-only turn force-finalized to a blank reply). Both approve and reject now mirror the direct-path bookkeeping (`aipanel.cpp`).

---

## [0.1.112] — 2026-06-06

> _Never published standalone — these changes ship under the **v0.1.113** tag (see the rolled-forward note at the top of this file). Kept here as a record of the wave._

**Noter — the system-of-record wave (audit grade C- → target A). A 19-agent UX audit found the capture core solid but everything around it (remind / find / trust) failing; this release fixes all 27 CRITICAL/HIGH findings. Plus a 3-layer hardening of the AI coding assistant's `apply_diff` loop. Same bare binary, no new dependencies.**

### Fixed — Noter trust & data safety
- **Reminders now actually fire** — the reminder engine previously lived inside the Noter tab and died the moment the tab closed (or was never created), so Help's promise of "desktop notifications" was silently false. The engine is now **app-lifetime** (owned by the main window, started lazily when a todos database exists): reminders fire whenever Notepatra is running, Noter tab or not. Reminders that came due while Notepatra was closed arrive as **one catch-up digest** on next launch ("fired while you were away") instead of being dropped (`notes_reminder.*`, `notes_todos.*`, `mainwindow.cpp`).
- **Save failures are no longer silent** — a failed note save now shows a red **NOT SAVED** hint + an in-panel banner with a **Save a copy as…** escape hatch, instead of a stderr line under a footer still claiming "auto-saves in 5s". A failed *read* no longer opens a blank editor that autosave then writes over the real file (`notes.cpp`, `notes_storage.cpp`).
- **External edits can't be clobbered** — Noter now stamps (mtime, size, SHA-256) on load; if the file changed under it, the conflicting save is diverted to a **conflict copy** next to the original instead of overwriting. Saves are now **fsync-durable** before the atomic rename (+~3 ms/MB), and a `.draft` sidecar written at 1.5 s dirty-cadence bounds crash loss to ≤2 s of typing. The never-functional `.lock` API was deleted (`notes_storage.*`).
- **Clicking a checklist line no longer toggles it from anywhere** — only a click on the checkbox itself (first 2 columns) toggles done-state; clicking the text places the caret, as in every other editor (`notes.cpp`).

### Fixed — Noter retrieval & identity
- **Search finds note bodies** — search previously matched filename-derived titles only (while new notes default to "Noter NN", making them unfindable). It now searches **titles + body text** (AND-of-terms), auto-expands collapsed groups around matches, shows per-note match counts and a snippet tooltip, and caches body text keyed by (mtime, size). The 99-note sidebar cap is gone — capture never blocks (`notes.cpp`).
- **One title everywhere** — a note's display title is now a single source of truth (`notepatra-title` meta, synced one-way from the body H1 on save), so the sidebar, tab, popout and rename dialog can no longer disagree with the body heading (`notes_storage.*`, `notes.cpp`).
- **Headers survive save+reload** — `Add subheader` now emits a real `<h2>` (was visual-only formatting that sanitized back to plain text) (`notes.cpp`).
- **Rename keeps the date prefix and dedups properly** — renaming preserves the leading date stamp and collisions append " (n)" before the *last* dot (`notes.cpp`).

### Fixed — Noter AI Extract
- **Ollama down can no longer hang the app** — Extract now pre-flights backend availability, runs under a 125 s watchdog with a visible **Cancel** button, and the shared Ollama reply path short-circuits transport errors into a friendly message (~1 s) everywhere — Noter Extract, AI panel, Ctrl+I — mirroring the OpenAI-path fix from v0.1.98 (`ollama.cpp`, `notes.cpp`).
- **Extract output now persists** — Decisions / Questions / Risks are written into the note inside invisible idempotent region anchors, so re-running Extract **replaces** the previous run instead of stacking duplicates; truncated extractions are labelled honestly (`notes_extract_apply.*` — new module).

### Fixed — Noter chrome
- **Popout works more than once** — the popout window previously died permanently after its first close (`notes_popout.cpp`).
- **Noter follows your theme** — Dark and Monokai themes now restyle the whole Noter surface (was hardcoded light-cream regardless of theme — a dark-parity violation) (`notes_theme.h`, `notes.cpp`).
- **Shortcuts are documented** — all 7 Noter shortcuts now appear in Help; the menu item is labelled "(toggle)"; toolbar chips have tooltips (`mainwindow.cpp`).

### Changed — AI coding assistant `apply_diff` hardening
- **Tool-side lint** — `apply_diff` calls with escaped-newline payloads or degenerate hunks are rejected with a corrective error message before touching the file (`ai_tools.cpp`).
- **Escalation ladder** — the tool contract now tells the model what to do after a failed patch: re-read the file, then fall back to `write_file` with full content — phrased model-agnostically (no model names, no dataset-specific hints) (`ai_systemprompt.cpp`).
- **Perseveration breaker** — the agent loop detects repeated identical failing tool calls and forces the turn to finalize with an honest summary instead of looping (`aipanel.cpp`).

### Notes
- All Noter fixes are local to the Noter subsystem except the authorized app-level reminder-service hooks (owner-approved scope relaxation).
- No regressions: **full ctest green (Lite + Full)** including new suites `test_notes_extract_apply` and `test_noter_render`; widget harness grown to 60+ sections; stale-text gate green.
- The `apply_diff` prompt change ships to the *test* build now; the frozen-eval per-question regression diff (data + coding) remains a gate before public release.

---

## [0.1.111] — 2026-05-31

**AI coding assistant — the "lovable agent" wave (grade B- → B+/A-). Four UX features; same bare binary, no new deps. Hardened by a parallel adversarial worktree review that caught a non-UTF-8 revert-corruption bug and a write-after-cancel bug before ship.**

### Added
- **Agent write-confirmation gate** — in the autonomous **Agent** segment, `write_file` / `apply_diff` now show an inline **Approve / Reject / Approve-all-this-turn** card with a diff preview *before* touching disk; reads are never gated (`aipanel.cpp` `handleToolCall` gate + `enqueueWriteApproval`). The held flush resumes the turn only after the user decides; Stop / stream-error / clear / re-render all neutralise an open card so a cancelled write can never land (`cancelPendingWriteApprovals`).
- **Context transparency** — a **Context** chip above the input shows exactly what codebase context (current file · tabs · tree) will be sent, with its size; clicking opens a read-only popover of the *literal bytes* with per-source **Include** toggles. One assembler (`computeOutgoingContext`) feeds both the preview and the send path, so preview == sent by construction; credentials are redacted in both (`aipanel.cpp`, `ai_context.*`).
- **Composer Apply rollback** — an **Undo apply** button restores the last applied batch to its previous content, **byte-exact** (raw `QByteArray`, safe for non-UTF-8 files) and **drift-protected** (a file changed since apply prompts Revert-anyway / Skip / Cancel rather than clobbering); reverting a created file deletes it (`aipanel.cpp` `undoLastApply` + `writeFileAtomic`, `edit_plan.{h,cpp}` `setPending`/`markPending`/Undo button).

### Changed
- **Inline edit (Ctrl+I) diff** — now uses the real **Myers diff** (`InlineDiff::computeInlineDiffRows` → `RustCore::computeDiff`) with filler-row alignment, so a one-line change highlights one line instead of the whole block; tints (and the legend) are now **theme-aware** (they were light-only — a Dark/Monokai bug) (`inlineedit_diff.{h,cpp}`, `inlineedit.cpp`).
- Replaced the `📄` file-page emoji in the Edit Plan with `QStyle::SP_FileIcon` (no Linux tofu) (`edit_plan.cpp`).

### Notes
- UX / behaviour changes only — no binary, dependency, or download-size change. Lite stays bare. New UI uses plain dingbats (✓ ↶ ▸ ⊘), never colour-emoji.
- The Agent write-gate is the authorized behaviour change: Agent mode is confirm-before-write by default. "Approve all this turn" re-arms each new message — there is no session-wide "always allow".
- No regressions: **52/52 ctest** (Lite + Full), incl. a new `test_inline_diff` and an extended `test_edit_plan` rollback-state test, plus a parallel adversarial worktree review of every changed file.

---

## [0.1.110] — 2026-05-31

**AI coding assistant — a trust & clarity pass (driven by a deep usability audit; grade C+ → B-). UX/state changes only; same bare binary.**

### Changed
- **Mode is always readable** — the assistant header now shows the full posture incl. the Coding segment: `AI · CODING · COMPOSE` (teal, review-before-write) or `AI · CODING · AGENT` (red, writes hit disk live). Updated on segment toggle and theme change via a single `refreshModeHeader()` source of truth (`aipanel.cpp`).
- **Safe-by-default** — Coding mode now defaults to the **Compose** segment (propose-then-review), not autonomous Agent, so reopening can't silently land the user in live disk-writes (`aipanel.cpp`).
- **Apply confirmation + applied state** — `applyComposerEdits` now marks written rows **✓ applied** (`EditPlanRow::setApplied`), drops a "✓ Applied N files" bubble, excludes applied rows from re-apply, and greys out Apply buttons when nothing is pending (`edit_plan.{h,cpp}`, `aipanel.cpp`). Fixes the verified "did it land? / silent double-write" bug.
- **Inline edit (Ctrl+I)** — now uses the user's selected model via `AIPanel::currentModelName()` instead of a hardcoded `qwen2.5-coder:3b`, and wraps the apply in `beginUndoAction()/endUndoAction()` so one Ctrl+Z reverts the whole edit (`inlineedit.{h,cpp}`, `mainwindow.cpp`).

### Notes
- UX/state only — no binary / dependency / download-size change from v0.1.109. The new `✓` is U+2713 (dingbat, not a colour-emoji → no Linux tofu). Dock-hidden-on-launch intentionally unchanged. 51/51 ctest pass (Lite + Full), plus a new apply-confirmation integration test in `test_edit_plan.cpp`.

## [0.1.109] — 2026-05-31

**The full build drops its "Full" name tag — the default build self-identifies simply as "Notepatra"; only the bare lite build keeps a "Lite" suffix.**

### Changed
- **In-app build-flavor name** (`src/build_flavor.h`) — `notepatra --version`, the window title bar, and the About dialog now show **Notepatra** for the full (DuckDB-bundled) build instead of "Notepatra Full"; the full edition is the default, so it carries no qualifier. The bare build still says **Notepatra Lite**, and the cloud-free builds are **Notepatra Local AI** / **Notepatra Local AI Lite**. Only the lite edition carries an edition suffix.

### Notes
- Naming only — the Lite vs Full **downloads** are unchanged (Full still bundles DuckDB v1.1.3 on every platform), as are the binary's features and download sizes. The internal `setApplicationName("Notepatra")` that drives config/settings paths is unchanged. 51/51 ctest pass on both Lite and Full builds.

## [0.1.108] — 2026-05-31

**Data Analyst mode writes sharper SQL — three filter-correctness idioms added to the built-in analyst prompt. Prompt-only; same bare binary.**

### Changed
- **Case-insensitive text search** — "description contains X" now lower-cases both sides (`WHERE LOWER(col) LIKE '%x%'`). A bare `LIKE` is case-sensitive in SQLite / PostgreSQL / DuckDB and silently skipped Capitalized rows, undercounting the answer.
- **Exact-code matching without over-filtering** — when a question names a coded value ("LOINC 8480-6", "CVX 140"), the analyst matches the bare stored code and stops, instead of adding a guessed `AND system = …` / `AND category = …` / redundant `LIKE` that could silently drop every matching row (a plausible `system = 'SNOMED'` returns 0 rows when the column actually stores `'SNOMED-CT'`).
- **No invented category/type literals** — the analyst no longer filters on a category literal guessed from the question's English label ("obese", "active") without verifying it exists; it checks the distinct values or filters on the code first.

### Notes
- Prompt-only change in `src/ai_systemprompt.cpp` (Data Analyst mode); no binary / dependency / download-size change from v0.1.107. Validated against a multi-domain text-to-SQL evaluation with no regressions. 51/51 ctest pass.

## [0.1.107] — 2026-05-30

**Lite + Full downloads for all three platforms, with DuckDB bundled in Full — plus extension-routing and shortcut fixes.**

### Added
- **DuckDB v1.1.3 ships in the Full downloads** on every platform (Linux x64/ARM64, macOS, Windows). The library is SHA-pinned, fetched in CI, and bundled next to the binary; the Data Analyst's DuckDB connection now works out of the box in Full (in-process Parquet / JSON / S3 / SQLite federation). Lite is unaffected — CSV + in-memory SQLite still work everywhere.
- **A true Full flavor for macOS and Windows.** Previously only Linux published a `-full` build; the mac DMG / Windows MSI shipped without WebEngine despite the docs saying otherwise (the v0.1.106 Windows zip had zero WebEngine DLLs). Every platform now offers a Lite (bare) and a Full download — Full bundles DuckDB everywhere, plus the QtWebEngine inline Vega-Lite chart renderer on Linux/Windows (macOS Full is DuckDB-only; the native fenced ```chart QtCharts renderer works on every platform).
- **The app now names its build flavor.** `notepatra --version`, the window title bar, and the About dialog identify the running build by name — **Notepatra Lite** / **Notepatra Full** (Full = the bundled DuckDB engine), and **Notepatra Local AI Lite** / **Notepatra Local AI Full** for the cloud-free builds — so you can tell at a glance which binary you have.

### Fixed
- **Extension routing (#556)** — 13 file extensions were mapped twice in the lexer table and resolved correctly only by hash ordering; `.hh` actually opened as **Hack** instead of **C++**. Deduped and locked by tests: `.hh`→C++, `.pyx`/`.pxd`→Cython, `.scala`/`.sc`→Scala, `.groovy`/`.gradle`→Groovy, `.toml`→TOML, `.twig`→Twig, `.jinja`/`.jinja2`→Jinja, `.fish`→Fish, `.v`→Verilog.
- **Shortcut collision** — `Ctrl+Shift+K` was bound to both Delete Line and Uncomment Line (menu *and* right-click context menu), shadowing Delete Line. Uncomment Line moved to `Ctrl+Alt+U`.

### Changed
- **DuckDB is Full-only at build time** — the option is tied to `NOTEPATRA_WITH_WEBENGINE`; a Lite build can never link DuckDB even with `-DNOTEPATRA_USE_DUCKDB=ON`, keeping the default binary bare. CMake `BUILD_RPATH` now carries `$ORIGIN`/`@executable_path` so the shipped Full binary finds the bundled DuckDB lib next to it.
- **Docs honesty** — corrected the false "macOS/Windows ship WebEngine bundled" claim; the Lite-vs-Full pages now describe the real per-platform Lite and Full downloads.

## [0.1.106] — 2026-05-29

**A reliability + security hardening release. Every change hardens a code path that already shipped — no new features.** Battle-readiness ship-blockers, shipped ahead of the still-deferred Data-Analyst work.

### Fixed
- **Session restore could clobber the wrong file** — `restoreSession()` assumed `openFile()` always appended a tab. When a restored tab pointed at a file that exists-but-is-unreadable (perms / replaced by a directory) or was already open, `openFile()` early-returned without adding a tab, so `editorAt(count()-1)` aliased the *previous* restored editor; the unsaved content overwrote that prior tab's buffer and a later Save wrote the wrong file. Now the count is checked before reuse and orphaned unsaved content lands in a fresh untitled tab.
- **Edit-apply could write outside the workspace** — the dry-run `write_file`/`apply_diff` preview queued a workspace-relative path that resolved against the process CWD (`$HOME`) at Apply time; it now queues the absolute path, and `applyComposerEdits()` refuses any non-absolute path.

### Security
- **Credential-scrubbing on the AI tool-result channel** — `read_file(".env")` / `search` / `git_diff` / `git_show` bodies were forwarded verbatim to the (possibly cloud) backend, bypassing CredScrub. `CredScrub::redact()` now runs over those content-bearing tool results before they are queued.
- **Wider secret-file deny-list** — `isHardDenied()` now also blocks the agent from reading the dotenv family (`.env`, `.env.local`, `.env.production`, and the `<name>.env`/`*.env.*` convention like `app.env`/`database.env`), `secrets.json`, and Terraform `*.tfvars`/`*.tfstate`.
- **Stored-XSS in chart HTML export** — a model-emitted spec value containing `</script><script>…` could break out of the embedded `<script>` block when the exported `.html` was opened via `file://`. The serialized spec is now `\uXXXX`-escaped (`<`, `>`, `&`, U+2028, U+2029) before embedding, on both the WebEngine and the default (lite) export paths. The in-app render path was never affected.

### Memory safety
- **Interior-NUL heap over-read in the Rust core** — `text_to_result` returned a `CString` (truncates at the first interior NUL while reporting full length), so a text op whose output contains a NUL (e.g. Base64-decoding `QUJDAEVGRw==` → `b"ABC\0EFG"`) made the C++ side read past the allocation. Now returns a `Box<[u8]>` + explicit length, freed via `npc_free_text_result`.

### Added
- **Large-file memory guard** — Preferences → Editing → Large files sets a soft memory budget (default 2 GB); opening a larger file asks for confirmation first instead of risking an OOM stall. Soft ceiling — you can always proceed.

### Tests
- New `test_restore_session_unreadable` (session-restore integration); `test_ai_tools` +9 deny-list assertions (incl. `app.env`/`database.env`); `test_vega_chart` +HTML-export XSS escape; rust-core +3 interior-NUL tests. Full no-regression ctest green.

### Held (deferred)
- A token-aware rewrite of the `query_sql` read-only SQL gate was prepared but held — an adversarial audit found a string/token gate can't catch side-effecting functions (`setval`, `read_csv('/etc/passwd')`, `OPENROWSET`, `dblink`), MySQL executable comments (`/*! … */`), or `EXPLAIN ANALYZE`, and over-rejected legit reads (`SELECT REPLACE(...)`, a `comment` column, T-SQL `[set]`). The correct fix is connection/transaction-level read-only enforcement; deferred to a dedicated follow-up. The shipped prefix check is unchanged.

---

## [0.1.105] — 2026-05-29

**The per-symbol diagram colours from v0.1.104 now appear by default in the ER and System starter templates, not just the flow chart.** Colour was never gated on diagram type — it has always worked on database cylinders and icon nodes — but only the flow starter demonstrated it, so it looked unavailable on ER/System. No engine change; this closes the discoverability gap.

### Changed
- **ER starter template** now colour-groups entities (green master data: Customers/Products; blue transactional: Orders/Order items), demonstrating colour on `([…])` database-cylinder nodes.
- **System starter template** now colour-groups by tier (teal edge: Browser/CDN; blue app: API gateway/App service; purple data: Cache/Primary DB), demonstrating colour on `icon` nodes.
- **Help** "Colour individual symbols" section now states colour works on every node type and every diagram (boxes, pills, decisions, database cylinders, icons — flow/ER/system), with examples. Colour stays opt-in: uncoloured nodes keep the palette.

### Tests
- `test_diagram_view` adds `color_on_er_and_system_nodes` — colour parses + survives alongside shape and `::` hover on both a database-cylinder (`([…]) #hex`) and an icon (`:name "…" #hex`) node. Full no-regression ctest green (50/50); ER + System coloured templates verified by rendering to PNG.

---

## [0.1.104] — 2026-05-29

**Diagrams gain optional per-symbol colours and chained arrows — both opt-in, both native, both staying monochrome by default.** Build on the v0.1.103 `QPainter` renderer; nothing changes for an uncoloured, single-edge diagram.

### Added
- **Per-symbol colour** — a `#hex` or named colour token *after the shape* on a `node`/`icon` line (`node proc [Process] #1565c0`, `node start (Start) green`). The renderer derives a readable border and auto-contrast label text (light/dark) so coloured nodes stay legible on every palette and theme. Uncoloured nodes keep the diagram palette — the clean monochrome default is unchanged.
- **Chained arrows** — `a -> b -> c` expands to the individual edges `a→b`, `b→c`; per-hop direction (`->` vs `<->`) is preserved and a trailing `: label` rides the last hop. Previously `a -> b -> c` produced a single broken node literally named `"b -> c"`.

### Fixed
- **`.npd` parser hardening** (surfaced by an adversarial parse audit): node ids may now contain colons (`http://x -> y`, `a:start -> b`, `a -> b:state -> c` no longer drop/collapse); a `node`/`title`/`textbox` line whose label contains `->` (e.g. `node x [Maps A -> B]`) is no longer hijacked into the edge branch; `::` on an edge line now yields a clean label instead of a literal leading colon. The edge-label separator is the first space-prefixed `:` written after the first arrow.
- **Diagram export XSS** — an untrusted `.npd` `title` containing `</title><script>…` is HTML-escaped at the HTML/SVG export write site, so it can never inject a live tag.

### Tests
- `test_diagram_view` adds `chain_arrows_parse`, `edge_colon_keyword_robustness`, `inline_color_parses`, `colored_node_changes_pixels`, `html_export_escapes_title_xss`. Full no-regression ctest green (50/50); colour + chain features also verified by rendering real diagrams to PNG.

---

## [0.1.103] — 2026-05-27

**Diagrams now render natively in the default binary on every platform — including macOS Apple Silicon and the Windows `.msi` — with no WebEngine, no Chromium, and no separate "Full" download.** The v0.1.102 diagram tool drew inside an embedded Chromium (QtWebEngine + dagre.js), so the picture never appeared on the default lite binary, on macOS Apple Silicon, or anywhere WebEngine wasn't bundled. v0.1.103 replaces that whole pipeline with a native `QPainter` renderer.

### Changed
- **Native Qt diagram renderer** — `.npd` now lays out, draws, zooms, pans and exports entirely in C++ (`QPainter`); no embedded browser, no JS bridge, no 95 MB Chromium dependency. There is no longer a "Full vs Lite" split for diagrams — the default binary renders them everywhere, including macOS Apple Silicon and Windows.
- **Export menu is now dynamic** — built from what the running Qt actually supports. PNG / JPEG / PDF on every build; SVG + HTML where the Qt Svg module is present; WebP where the Qt WebP image plugin is present. Unavailable formats are hidden and refuse cleanly instead of writing a broken file.

### Added
- `src/diagram/diagram_render.{h,cpp}` — Qt-widget-free rendering module: longest-path layering + 10 barycenter crossing-reduction sweeps, border-anchored bezier edges with anchor fan-out + sideways bow, ~55 `QPainter`-drawn icons (~150 aliases) for system/ER/flowchart, 5 palettes.
- CI installs `libqt5svg5-dev` + `qt5-image-formats-plugins` (x64 + arm) so shipped binaries export SVG/HTML/WebP.

### Removed
- QtWebEngine + dagre.js from the diagram path; `npd_render.cpp` replaced by `npd_render_qt.cpp` (offscreen CLI routed through `DiagramView::exportTo`).

### Tests
- `test_diagram_view` rewritten for the native path (builds in **both** flavors, no WebEngine): layout/paint/hit-test plus `export_all_formats` which drives every format through the real export path and asserts valid magic bytes. Full no-regression ctest green in both flavors.

---

## [0.1.102] — 2026-05-25

**Diagrams — author flow charts, ER diagrams and system designs from a text DSL, with AI generation, a live canvas, and browser-native export.** A new first-class diagramming tool (Full flavor), opened from the toolbar ("Diagram", next to Noter) or Features → Diagram.

### Added
- **Diagram tool (`.npd`)** — text-first DSL is the source of truth; the canvas is a live projection. Split tab: `.npd` source + live preview.
- **Create three ways** — **AI Generate** (describe it in English → review the generated `.npd` → Insert; undo/redo), **New** templates (Flow / ER / System), or write `.npd` directly. Plus **Import Mermaid**.
- **Visual vocabulary** — 5 shapes (pill / box / decision diamond / database cylinder / icon), 12 icons, directed + labelled + bidirectional arrows, label-overflow→hover, 5 palettes, title + textbox; infinite pan/zoom canvas.
- **Export** — browser-native PNG / WebP / JPEG / SVG / PDF / HTML.
- **Help** button (in-tool cheat-sheet) + `samples/diagram_showcase.npd` + `npd_render` CLI (offscreen `.npd` → image).
- Modules: `src/diagram/{npd_parser,mermaid_import,diagram_view,diagram_editor,diagram_ai_dialog}` + `resources/diagram/` (dagre render layer + icons). Lite build links a WebEngine-free stub.

### Fixed
- **`CMAKE_AUTORCC` was never enabled** — `.qrc` files in target sources (`vega.qrc`, `icons.qrc`, and the new `diagram.qrc`) were not compiled into the binary. In Full builds this meant inline Vega-Lite charts (`qrc:///vega/*.js`) and AIPanel SVG icons did not bundle. Now set — charts, icons, and the diagram render layer all bundle correctly.

### Tests
- 53/53 ctest (adds `test_npd_parser` 61, `test_mermaid_import` 25, `test_diagram_view` 10 — offscreen WebEngine render + PNG/SVG export). Green in both flavors; full no-regression run clean.

---

## [0.1.101] — 2026-05-25

**In-app updater finalizes even when a prior download is locked.** On macOS the update downloaded + verified, then failed with "Could not finalize the download file."

### Fixed
- **macOS updater "Could not finalize the download file"** — `Updater::runUpdate()` moved the verified `~/Downloads/<name>.part` to `~/Downloads/<name>` with `if (exists) remove(); rename();` but ignored the remove result. On macOS a `.dmg` the updater previously `open`ed stays MOUNTED in Finder, and macOS won't delete a mounted image's backing file, so the stale file couldn't be removed and `QFile::rename` then refused to overwrite it — every retry re-wedged. Fix: new `uniqueDestPath()` — if the destination can't be removed, the move falls back to a browser-style `<name> (1).dmg` so it always lands; plus a copy+remove fallback if the rename syscall itself fails. Success message + installer/Finder handoff use the actual landed path. Net improvement on all platforms (any unremovable same-named file used to abort the update).

### Tests
- 47/47 ctest. Change localized to the updater finalize/handoff path; macOS mounted-DMG case isn't reproducible on Linux CI, so the fallbacks are deterministic and confirmed on the published macOS build.

---

## [0.1.100] — 2026-05-25

**Window opens centred on Windows — title bar always reachable.** On cold start / file-double-click the window could open with its title bar above the top of the screen, hiding the min/max/close buttons.

### Fixed
- **Windows title bar climbing off the top of the screen** — the window position was saved with `QWidget::x()`/`y()` (Qt FRAME coords, incl. the title bar) but restored with `setGeometry()` (CLIENT coords, excl. the frame). Each launch set the client top to the old frame top, so on Windows the title bar walked up by its own height every cold start until the window controls left the screen; the existing ≥100 px on-screen clamp didn't catch a body-on-screen / title-bar-off-top window. Fix: new `centeredWindowRect()` helper; both restore sites (initial config + session restore) now centre on the **saved size** with a title-bar-height top margin instead of restoring the saved x/y. Maximized state and window size are preserved; only on-screen position is no longer restored (always centred, so controls can't end up off-screen).

### Notes
- **AI Interaction Log persistence confirmed (no change).** The log is `%APPDATA%\Notepatra\ai-logs\interactions.db` (Roaming); installers only manage program files + the Start-Menu shortcut, so neither upgrade nor uninstall touches it — it persists across upgrades and survives uninstall. Entries still auto-prune after 7 days by design; Export JSON is available in the viewer.

### Tests
- 47/47 ctest (incl. MainWindow-constructing tests exercising the new restore path).

---

## [0.1.99] — 2026-05-25

**Noter sidebar renders light on macOS.** The Notes/Reminders/Trash tree was dark-on-macOS while the rest of the panel was light — a stale stylesheet selector after the list→tree migration.

### Fixed
- **Noter sidebar dark background on macOS** — `sidebarStyle()` still carried the old `QListWidget#noterMeetingList` rules and had none for the migrated `QTreeWidget#noterSidebarTree`. A Qt item-view paints its viewport from its own `QPalette::Base`, which the parent panel's QSS `background` doesn't reach, so the unstyled tree fell through to the dark system base on macOS (Linux/Windows default to a light base, so the bug never showed there). Fix: `QTreeWidget#noterSidebarTree` QSS rules (light `#f3f1ea` background, dark text, hover, amber selection) **plus** a `QPalette::Base`/`Text` pin in `buildSidebar()` as a belt-and-braces fallback. `::branch` left unstyled so the native disclosure arrows survive.

### Tests
- 47/47 ctest. `test_notes_panel_widget` green; stylesheet parses without warnings.

---

## [0.1.98] — 2026-05-25

**Windows in-app updater fixed.** The v0.1.96 EOL-OpenSSL gate was a misdiagnosis — it disabled Check for Updates for every Windows user even though the bundled OpenSSL 1.1.1w talks to GitHub's TLS fine. Removed.

### Fixed
- **Windows "In-app update check disabled" dialog** — `MainWindow::checkForUpdates()` drops the v0.1.96 `eolOpenSSL` hard-disable that blocked the update check on any OpenSSL 1.0.x/1.1.x runtime. "EOL" (no more upstream security patches) ≠ "broken": 1.1.1w speaks the TLS `api.github.com` requires. The real v0.1.96 launch-hang was the session-restore loop (fixed separately in v0.1.96), not SSL. The remaining guards are sufficient — the check is async (`QNetworkAccessManager`), bounded by an 8-second abort timer, and gated by `QSslSocket::supportsSsl()` with a browser fallback on genuine TLS failure. **One-time:** current v0.1.96/v0.1.97 Windows builds still carry the gate, so download v0.1.98 manually once; in-app updates work from then on.

### Notes
- Bundling OpenSSL 3 on Windows (the Qt 5.15.2 ABI targets OpenSSL 1.1) remains queued as separate security hygiene — not required for the updater to work.

---

## [0.1.97] — 2026-05-25

**Noter reminders grow up: one central list, an Extract that schedules real reminders from natural-language times, and three cloud-AI fixes.**

### Added
- **Central Reminders sidebar root** — a third Noter root between Notes and Trash listing every scheduled reminder, grouped collapsibly into Overdue / Today / This week / Later (overdue rows render red). Click a leaf → open the note, pencil → change the time (calendar picker), ✕ → delete. `NotesTodos::allScheduledReminders()` drives it; painter-drawn amber clock icon (no emoji).
- **Extract now schedules reminders** — previously the "Remind" checkboxes were cosmetic. Each checked action becomes a reminder via new `NotesTodos::addReminder()` (a `__reminder__:{uuid}` row, many per note). Remind defaults ON only when a concrete time was extracted.
- **Extract summary + duplicate flagging** — the sweep prompt returns a plain-English `summary` (shown in the dialog header + saved above the action items); re-running Extract lists already-scheduled reminders and default-unchecks fuzzy-matching action rows so you don't pile up duplicates.
- **Natural-language due times** — the sweep prompt resolves "10am tomorrow" / "Fri 5pm" to a concrete LOCAL wall-clock time (was UTC, which shifted the displayed hour). The action's due field is a calendar `QDateTimeEdit`.
- **AI Interaction Log surfaced as a first-class privacy feature** (Features → AI Interaction Log…): every local + cloud AI request/response logged 7 days, credential-scrubbed, browsable, opt-out — now documented in the in-app Help, README, and website.

### Fixed
- **Double-`/v1` URL** — OpenAI-compatible backends built `…/api/v1/v1/models` (HTTP 404, "unreachable", empty model dropdown). `openAiV1Base()` normalizes the stored base URL before appending.
- **Streaming 401 hang** — a bad/expired cloud key made chat/Extract spin ~60s with no feedback (the 401 body isn't an SSE frame, so neither `finished` nor `error` fired). Now surfaces a prompt, actionable auth error from `onFinishedOpenAI`.
- **Extract-cancel crash (SIGSEGV)** — the review dialog opened inside the network signal while the reply was mid-teardown; a trailing `downloadProgress` hit freed memory. The dialog now opens on a clean event-loop tick after the client is fully severed (`cancel()` + deferred `singleShot`).
- Widened `reindexNote`'s orphan-sweep guard to skip all `__`-prefixed synthetic reminder rows so per-action reminders survive note saves.

### Tests
- 47/47 ctest. New: `test_stream_error` (bad key → prompt error, no hang); `test_notes_todos` §13 (addReminder / allScheduledReminders / reindex-survival); `test_notes_panel_widget` §21–23 (Reminders root, Extract cancel no-crash, already-scheduled flagging); `test_notes_sweep_prompt` local-time + summary parse.

---

## [0.1.96] — 2026-05-24

**Same-day Windows hotfix for v0.1.95.** Three independent root causes of a reproducible launch-hang permanently addressed: (1) platform-conventional config dir, (2) crash-safe session restore, (3) EOL-OpenSSL update-check gate.

### Added
- **`Config::appConfigDir()`** — returns the platform-conventional config dir: `%APPDATA%\Notepatra` on Windows, `~/Library/Application Support/Notepatra` on macOS, `$XDG_CONFIG_HOME/notepatra` on Linux (unchanged). All ~6 hard-coded `~/.config/notepatra/` call sites migrated.
- **One-time copy-migration** from the legacy `~/.config/notepatra/` path on first launch (Windows / macOS only). Contents are COPIED, not moved — the user can roll back if anything goes wrong. Legacy-dir cleanup queued for v0.1.97.
- **Crash-safe session-restore marker** in `MainWindow::restoreSession()`. Writes `session.json.restoring` before opening files; deletes on success. On next launch, if the marker still exists, the previous restore was interrupted (kill / hang) — moves session.json aside to `session.json.failed-<timestamp>` and shows a deferred dialog telling the user where to find it.
- **EOL-OpenSSL update-check gate** — `MainWindow::checkForUpdates()` now detects `QSslSocket::sslLibraryVersionString()` at runtime and hard-skips the GitHub check if it sees 1.0.x or 1.1.x (EOL since Sept 2023). The TLS handshake against modern endpoints can stall the UI thread on a broken stack; bypassing eliminates that path. Manually-triggered checks show a "open Releases page in browser" dialog instead.
- New per-platform unit tests for `appConfigDir()` via env override (`HOME` + `APPDATA` + `XDG_CONFIG_HOME`).

### Changed
- **`~/.config/notepatra/` writes on Windows / macOS** — no longer hard-coded; now routes through `appConfigDir()`. Sites migrated: `config.json`, `session.json`, `recovery/`, `ai-logs/interactions.db`, `db-connections.json`, `plugins/`.
- **`docs/index.html` policy reinforcement** — the agent-driven v0.1.95 sweep accidentally added a slim demoted v0.1.93 card on the website. Per the `feedback_website_release_detail_policy` memory rule, NO older-release cards (slim or otherwise) belong on the website — older releases live entirely on GitHub via the "See every release on GitHub" footer link. Slim card removed; HTML comment hardened so this can't recur silently.

### Fixed
- **Windows launch-hang loop on bad session.json entry** (user-reported on v0.1.95) — session.json kept reopening a file like `.aws/config` across user-initiated kills. The combination of (a) hard-coded `~/.config/notepatra/` path that IT tooling couldn't see, (b) no "previous restore failed" detection, and (c) the EOL-OpenSSL update-check stalling the UI thread, made the hang reproducible. All three vectors permanently closed; user no longer has to PowerShell-rename the file to recover.
- **Slim v0.1.93 card on docs/index.html** — removed per the website release-detail policy.

### Known not-yet-fixed
- **Windows MSI still bundles OpenSSL 1.1 DLLs** dated 2023-09-11. The v0.1.96 gate stops the update check from touching them; bundling OpenSSL 3.x is a CI workflow change queued for v0.1.97.
- **Legacy `~/.config/notepatra/` not auto-deleted after migration** — the migration is copy-only in v0.1.96 to give users a rollback path. v0.1.97 will sweep the legacy dir once we've validated nobody's relying on it.

---

## [0.1.95] — 2026-05-24

**Windows crash hardening + Noter full redesign.** Three independent Windows crash / hang classes resolved (Save / Save As / right-click-Save reliable crash; double-click launcher spawning multiple PIDs; main window invisible at unreachable coordinates after a monitor change). Noter rewritten from scratch into a two-pane sidebar+editor shape after the v0.1.94 placeholder UX proved unusable. Same install commands, same artifact names, same flavor split.

### Added
- **`clampWindowToScreens(QRect)` helper** in `src/mainwindow.cpp` — intersect-tests persisted window coords against `QGuiApplication::screens()` availableGeometry, recenters on primary when no monitor contains the requested rect. Applied to both startup geometry restore AND `restoreSession()` paths.
- **Silent-save-failure warning dialogs** at three call sites in `src/mainwindow.cpp` (File→Save, right-click Save, closeTab unsaved prompt). `Editor::saveFile()`'s bool return was previously ignored; a read-only / AV-locked file silently dropped edits while `updateGitGutter` ran on stale data.
- **`src/tool_colors.{h,cpp}`** — single canonical brand-color lookup for every Notepatra tool. `notepatraToolAccent(toolKey)` is now sourced by tab accent strips, feature-toolbar icons, and Welcome cards. Edit one file to retint a tool everywhere.
- **Noter two-pane redesign** in `src/notes.{cpp,h}` — `QSplitter [sidebar | QStackedWidget[empty | editor] | optional Todos pane]`. Sidebar groups meetings by Today / Yesterday / This week / This month / Older + Trash. Editor is a vanilla `QTextEdit` with markdown shortcuts. Single ✨ Extract button in the editor footer runs the AI sweep.
- **Markdown shortcuts in Noter editor** — type `- [ ]` + Space → ☐; click ☐ → toggle ✓; Enter on ☐ line → new ☐; empty ☐ + Enter breaks out of list; F4 toggles checkbox on current line.
- **Inline ✕ delete button on every meeting row and every todo row** — one-click move to Trash, no right-click required. Trashed items render ↺ Restore in the same slot.
- **Trash + restore for meetings** — `~/Documents/Notepatra/Noter/Trash/.trashed-<timestamp>-<name>.html`. Sidebar shows a TRASH group at bottom only when non-empty. Right-click → ↺ Restore / ⚠ Delete permanently (with confirm).
- **Trash + restore for todos** — `NotesTodos::trashRow(id)` sets `status='trashed'` (not SQL DELETE); `restoreRow(id)` brings it back to `status='open'`; `deleteRow(id)` is now permanent-only. New `dueGroupTrashed(int limit)` query.
- **Inline-editable todo titles** — double-click any todo's title swaps it to a `QLineEdit` (`QStackedWidget [QLabel, QLineEdit]` pattern); Enter commits via `NotesTodos::setText()`, Esc cancels. Edit propagates back into the meeting body via text find-and-replace so the next `reindexNote()` doesn't clobber the change.
- **Calendar pickers everywhere** — Add-todo dialog has Text + Due (with today/tomorrow/clear quick-picks) + Remind (with in 1h / tomorrow / 1h-before-due / clear). Right-click Set due / Set reminder opens `QDateTimeEdit` with `setCalendarPopup(true)` plus Clear button.
- **AI model selector** in the editor footer — auto-populates from `OllamaClient::listModels()`, persists choice to `Config::aiNoterModel`. Graceful fallback when backend unreachable.
- **`design/noter-redesign.html`** — annotated 4-scene wireframe mockup of the new two-pane shape.
- **`test_notes_panel_widget.cpp`** — NEW 24-case integration test for the rewritten `NotesPanel`. Heavy-link approach (15 sources) drives `QTest::keyClicks` for markdown shortcuts + F4 toggle + Enter-on-checkbox.
- **`test_notes_panels.cpp` +14 cases** — inline-edit roundtrip, double-click swap, Esc cancel, no-op suppression, addTodoRequested.
- **`test_notes_todos.cpp` +22 cases** — setText trim/empty rejection, trash → restore → permanent-delete lifecycle, edge cases.

### Changed
- **Save As dialog — Date Created column removed** (`src/mainwindow.cpp::configureSaveDialogUx`). Deleted `src/savedialogfsmodel.{cpp,h}` entirely. The proxy model fabricated a synthetic column via direct `createIndex()` and reliably crashed Windows on every Save / Save As / right-click Save. Comment-vs-code drift hid the regression for 4 releases. Dialog keeps its 960×640 default geometry, Detail view, Date-Modified-descending sort.
- **`QLocalServer::listen()` now runs BEFORE `MainWindow` construction** (`src/main.cpp:269-378`). Pre-fix ordering ran slow session-restore inside the constructor while the pipe wasn't bound; concurrent launches during that window failed and spawned fresh PIDs.
- **Single-instance probe is two-stage**: 500 ms initial connect + 1500 ms retry. Pre-fix 300 ms timeout was too short for cold-start Windows where Defender scan can stall pipe-open.
- **`QLocalServer::removeServer(serverName)` only called after `listen()` failure** — pre-fix unconditional call wiped a still-alive previous instance's named-pipe registration whenever any probe missed for any reason.
- **Tab accent palette overhauled** — 12 visibly distinct hues spread ~30° apart on the wheel. Resolved 5 prior collisions (AI / JSON both medium blue → AI royal blue 222°, JSON cyan 191°; HTML / Project Search both warm orange → HTML hot pink 330°; Noter / Git both red → Git lime 74°; Brackets / Project Search same hue → Brackets pushed to dark brown lightness 26%). Project Search `#D47A1E` kept exactly as user pinned. Hex unchanged at slate gray.
- **Noter slash menu deleted** — `src/notes_slashmenu.{cpp,h}` + `test_notes_slashmenu.cpp`. "Fully confusing, non-usable" per user feedback. Markdown shortcuts replace it.
- **Noter WebEngine path deleted** — `src/notes_bridge.{cpp,h}`, `src/notes_editor.{cpp,h}`, `test_notes_bridge.cpp`. Force-disabled since v0.1.94 via `#define NOTER_FORCE_FALLBACK_EDITOR`; finally removed entirely.
- **Noter 6-button insert bar deleted** — "in the way of typing" per user feedback. Markdown shortcuts (`- [ ]` + Space) cover the checkbox case; AI Extract handles structured-block extraction post-meeting.
- **Noter header button row deleted** — "too many buttons" per user feedback. Sidebar carries the load (search, + New meeting, date-grouped list, All Todos toggle).
- **Noter slide-over Reminders panel folded into Todos pane** — Todos pane now has Overdue / Today / This week / Someday / Done / Trash groups; reminders surface in the same view via due-date metadata.
- **Light QMenu styling applied per-instance** to every context menu in Noter (`src/notes.cpp` meeting list, `src/notes_panels.cpp` TodoRowWidget). Qt's QSS cascade doesn't carry QMenu rules through widgets that set their own stylesheet, so the rules must be set on each `QMenu` instance directly. Fixes the dark-on-dark right-click menu the user reported.

### Fixed
- **Save / Save As / right-click Save reliable crash on Windows** — see above. Three independent crash modes in the v0.1.89 `SaveDialogDateCreatedProxy`: direct `createIndex()` bypassing `QIdentityProxyModel`'s internal registration; `QFileInfoGatherer` race with the proxy's `mapToSource`; dangling `QPersistentModelIndex` in the dialog's `QCompleter` from `setProxyModel` ordering.
- **Notepatra invisible after monitor change** — see above. Pre-fix guard of `cfg.windowX >= 0` was insufficient (large positive coords pass the check and still land off-screen). New helper intersect-tests against all currently-connected monitors.
- **Double-click Notepatra launcher spawns multiple PIDs on Windows** — see above. Three causes: listen-after-MainWindow-construction, 300 ms probe too short, unconditional removeServer orphaning the running instance. All three fixed.
- **Slashmenu test entry-count mismatch** — `test_notes_slashmenu.cpp` was asserting an 8-entry baseline that had grown to 9 in code (checklist entry added). Test now deleted alongside the slashmenu module.

### Memory rules established
- `feedback_qfiledialog_proxy_windows_crash` — never use `setProxyModel` to add a synthetic column to `QFileSystemModel`.
- `feedback_window_geometry_must_clamp_to_screens` — always intersect-test persisted coords against connected monitors.
- `feedback_single_instance_bind_before_mainwindow` — `QLocalServer::listen()` MUST precede the slow window constructor; never `removeServer()` unconditionally on probe miss.
- `feedback_comment_vs_code_drift` — when a comment claims a fix while the code still does the broken thing, trust the code.
- `feedback_inline_editable_label_pattern` — `QStackedWidget [QLabel, QLineEdit]` pattern for inline-editable list rows with anonymous-namespace row widgets.
- `feedback_qt_widget_integration_test_pattern` — heavy-link sources + `QTest::keyClicks` + `$HOME` redirect for end-to-end Qt widget testing.
- `project_noter_v95_redesign` — the redesign decisions + 10-app UX research summary.

---

## [0.1.93] — 2026-05-19

**Project Search: intelligent flood protection + live relevance ranking + `match=N%` badges + cross-platform completion notifications.** Reliability + ergonomics iteration. Replaces the v0.1.92 unbounded-emit model with informed warnings (amber bar at 10k matches, modal checkpoint at 50k with user choice), ranks phrase matches above scattered-token matches *live during the scan*, surfaces a self-describing `match=N%` badge on every result row, and fires a native desktop notification when a long search completes with the window unfocused. No new file types / lexers / backends / installer changes.

### Added
- **Soft warning at 10,000 matches** (`src/projectsearch.{h,cpp}`) — `softWarningHit` signal fires once when running totalMatches first crosses 10k; UI paints the progress-bar chunk amber (`#FFA94D`) and appends *"⚠ Found 10,000+ matches — scan is wide. Hit Cancel anytime or narrow your query."* to the status line. No interruption.
- **Hard checkpoint popup at 50,000 matches** — `pauseAtCheckpoint(totalMatches, filesWithMatches, filesDone, filesTotal)` signal pauses all worker threads at file boundaries and pops a `QMessageBox` modal with three buttons: **Continue (find more)** → `resumePastCheckpoint()` (sets `m_skipCheckpoints` so we don't ask again this search, unpauses workers), **Show me these** → `stopButShowResults()` (sets `m_cancel` + keeps partial results; the UI phase flips to Idle and the live timer stops *immediately* with status `⏸ Stopping at your request…`, then onFinished writes `⏸ Stopped at user request — showing N matches`), **Cancel** → standard `cancelSearch()` path (discard). Popup shows scan progress so the user sees "Scanned 12,000 of 38,400 files (31%)" before deciding.
- **`match=N%` relevance badge on every result row** — every match line is now prefixed with a self-describing right-aligned badge: `match=100%` (your full phrase is on that line), `match= 99%` (every query word is on the line but not contiguous), `match= 50%` (only half the query words on this line). Shown in *every* mode — exact phrase / regex / single-word searches all land at 100%, so the column is visually consistent across modes. Replaces the v0.1.93 first-cut `[100%]` form which needed a tooltip to decode. Hint under the title also dynamically updates when Match-all-words is ticked to spell out what `match=N%` means.
- **Live phrase-relevance ranking, descending on both axes** — when Match-all-words is ON with 2+ tokens, per-line score lives at `Qt::UserRole+5` (100 phrase / 99 all-tokens / `round(found/total*99)` partial / 0 none) and per-file best-line score at `Qt::UserRole+4`. Within a file, `onMatches` ends with a `std::stable_sort` descending by per-line %. Across files in the session, when a new batch *improves* a file's best-line %, the file is *live-repositioned* in the tree (take + insert at the correct sorted slot) so 100%-matching files surface to the top during the scan — not just at the end. File score is `bestPct × 1,000,000 + matchCount` so phrase hits always beat scattered-token volume.
- **Desktop notification when a long search completes unfocused** — when a search takes ≥ 3 seconds AND the top-level window is not the active window AND the OS exposes a notification daemon, fires a native notification via `QSystemTrayIcon::showMessage`. One code path, three platforms — Qt routes to libnotify/D-Bus on Linux, toast on Windows, NSUserNotificationCenter on macOS. No visible tray icon is added; we lazy-create a `QSystemTrayIcon` instance solely to carry the message. Three message variants: normal (`Found N matches across M files in T`), zero-match (`No matches · scanned N files in T`), partial after Show-me-these (`Stopped at your request · kept N matches across M files · T`).
- **Hover tooltips on every Project Search checkbox** — Match case, Whole word, Regex, Match all words, Also match file names, Include binary files. Previously only Include-binary had one.
- **Worker pause/resume primitives** — `std::atomic<bool> m_paused{false}` + `m_softWarned`, `m_checkpointFired`, `m_skipCheckpoints`. `waitIfPaused()` lambda in `searchOne` busy-waits (50 ms sleep) while `m_paused && !m_cancel`. `cancel()` / `stopButShowResults()` / `resumePastCheckpoint()` all clear `m_paused` so sleeping threads wake. `compare_exchange_strong` on the warning flags so each signal fires exactly once even under parallel `QtConcurrent::blockingMap`.

### Changed
- **Match all words — default OFF** — flood-protection direction reversed after user-reported "import os" crash on `$HOME`. Phrase search is safer and predictable; Match-all-words is opt-in. Tooltip explicitly labels Default OFF and explains the trade-off.
- **Search button re-enables immediately on Cancel / Show me these** — pre-fix, the button stayed disabled for several seconds while worker threads unwound from `QtConcurrent::blockingMap`. Now the button re-enables instantly because `startSearch()` resets every worker atomic from scratch and the new `search()` slot queues behind via `Qt::QueuedConnection`, so a fresh query can start the moment the user wants.

### Fixed
- **`import os` search on `$HOME` flooded UI thread and OOM-killed the app** (user-reported regression in v0.1.93 first cut) — pre-fix, no global match cap + Match-all-words=ON default + `$HOME` default folder → millions of queued `matchesFound` events. Fixed by the B-with-tweaks design above plus the default-OFF flip.
- **Modal dialog showed *"Scanned X of Y files (4%%)"* with a double-percent** — literal `%%` in the QString template; Qt's `arg()` doesn't process `%%` like printf. Replaced with a single `%` (e.g. `(%3%)`) which Qt leaves alone because the next placeholder is `%4`, not `%.`.
- **Status line said *"⏳ stalled on: <path>"* even when the scan was making progress** — the wording from the 20-tick stall-detection branch was alarming for users whose scan was just slow on a big file. Renamed to *"· current: <path>"* — neutral, matches the header-file comment.
- **Project Search title 🔍 rendered as tofu / bare mono glyph on Linux** — the title `QLabel` font didn't carry the same color-emoji fallback that the results tree uses. Applied the existing `#ifdef Q_OS_LINUX` fallback (Noto Color Emoji → Twemoji → Symbola → Joypixels) to `m_title`'s font. Windows / macOS untouched.
- **"Show me these" left the live status saying *"Searching…"* for ~47 seconds while threads wound down** — UI phase wasn't reset until the worker fully returned. Now the UI phase flips to Idle and the 10 Hz live refresher stops the *instant* the button is clicked, with status updated to `⏸ Stopping at your request…`.
- **Phrase-matching files weren't surfacing to the top of results during the scan (only after finish)** — original implementation only re-sorted in `onFinished`. Live re-position in `onMatches` via take + insert at the correct sorted slot whenever a file's best-line % improves.

### Wiring touched

- `src/projectsearch.h` — new signals (`softWarningHit`, `pauseAtCheckpoint`), new slots (`resumePastCheckpoint`, `stopButShowResults`), four new atomics on the worker, three new UI-side flags (`m_softWarnActive`, `m_stoppedAtCheckpoint`) plus relevance-state (`m_currentQuery`, `m_currentTokens`, `m_currentSearchAllWords`, `m_currentCaseSensitive`).
- `src/projectsearch.cpp` — `checkThresholds()` + `waitIfPaused()` lambdas in `search()`, dead `kMaxTotalMatches`/`limitReached` capping path removed, threshold detection wired into BOTH fast-path and streaming-path emit sites, `psearchPerLineRelevance()` helper (100 phrase / 99 all-tokens / partial proportional / 0 none), live within-file `stable_sort` + live cross-file take+insert promotion in `onMatches`, desktop-notification block in `onFinished` gated on (elapsed ≥ 3s, window not active, system tray + messages supported), `QSystemTrayIcon` include added.
- Test count: 39 → 39 (the new threshold/ranking code paths are integration-tested by `test_projectsearch` and `test_projectsearch_ui`; both passing). Dedicated tests for the checkpoint modal deferred until v0.1.94 (needs a `QTest` modal-interaction shim).

### Deferred to v0.1.94
- Smart folder default chain (current file's dir → workspace → cwd → home, with `Config::lastProjectSearchFolder` persistence).
- "Don't ask again this session" checkbox in the 50k popup.
- Progressive-collapse of the advanced inputs row after first search.

---

## [0.1.92] — 2026-05-19

**SQL formatter deep-dive against each dialect's official documentation.** Local-iteration release: every change is in `rust-core/src/sql_fmt.rs`. No new file types / lexers / backends / installer changes. Same install commands, same artifact names, same flavor split. Fixes the user-reported `[onelook-db-1]` → `[ onelook - db - 1 ]` regression plus 9 other latent bugs found in the same audit.

### Added
- **`Statement::Merge` Writer arm** — `MERGE INTO target USING source ON pred WHEN MATCHED THEN ... WHEN NOT MATCHED THEN ...` now pretty-prints with each WHEN clause on its own line and the action body (UPDATE SET / DELETE / INSERT) indented one level. Previously fell through to `Display` which collapsed the entire statement to one line. Covers T-SQL, Oracle, ANSI, BigQuery forms. Predicates on `WHEN MATCHED AND <expr>` preserved.
- **`DISTINCT ON (cols)` rendering** — PostgreSQL `Distinct::On(exprs)` variant now expands to `SELECT DISTINCT ON (col1, col2)` instead of silently dropping the column list to bare `DISTINCT`.
- **`FETCH FIRST N ROWS [PERCENT] [WITH TIES | ONLY]`** — SQL:2008 form on its own line after OFFSET. Supports `ROWS ONLY` (default), `ROWS WITH TIES` (PG, ANSI), and `PERCENT` modifier. `q.fetch` field was being ignored entirely pre-v0.1.92.
- **T-SQL `GO` batch separator pre-split** — new `split_tsql_go_batches()` walks input with full string/comment-state tracking, splits on lines containing only `GO` (case-insensitive, optional whitespace), formats each batch independently, rejoins with `GO`. Previously the parser hit-and-faded on the first `GO` and the whole input dropped to legacy-format fallback.
- **T-SQL `PRINT` pre-mask** — `protect_print_statements()` / `restore_print_statements()` capture `PRINT <expr>` at statement boundaries, replace with a parseable placeholder, restore verbatim after format. sqlparser-rs doesn't recognize PRINT as a statement.
- **`apply_keyword_case()` token-aware case helper** — walks Display-emitted strings token-by-token: preserves single-quoted literals, preserves `"..."` / `` `...` `` / `[...]` quoted identifiers, applies user-selected case only to a sorted list of 78 SQL reserved words, leaves everything else untouched.
- **10 new regression tests** — `tsql_bracket_with_hyphens_preserved_verbatim`, `tsql_bracket_escaped_close_bracket`, `tsql_merge_expands_when_clauses`, `tsql_go_batch_separator_preserved`, `tsql_print_statement_preserved`, `pg_distinct_on_renders_full_clause`, `pg_fetch_first_with_ties_renders`, `pg_fetch_first_only_renders`, `pg_on_conflict_preserves_identifier_case_in_lowercase_mode`, `mysql_on_duplicate_key_preserves_function_case`. Existing `tsql_bracketed_identifiers` test hardened from `!out.is_empty()` to positional + verbatim assertions on three bracket tokens.

### Changed
- **`sqlparser-rs` bump 0.52 → 0.55** — brings ~3 years of upstream fixes. Migrated 13 distinct breaking changes: `Statement::Update` new `or` field, `from` now `UpdateTableFromKind` enum; `Statement::Insert.table` now `TableObject` enum (`TableName(name)` / `TableFunction(fn)`); `OrderBy` restructured with `kind: OrderByKind` (All/Expressions); `OrderByExpr.asc`/`nulls_first` moved into `.options`; `ObjectName` parts now `ObjectNamePart::Identifier(Ident)`; `Expr::Case` `conditions`+`results` arrays merged into `Vec<CaseWhen>`; `SelectItem::QualifiedWildcard` now wraps a `SelectItemQualifiedWildcardKind` enum; `JoinOperator` 5 new variants (`Join`, `Left`, `Right`, `Semi`, `Anti` — unqualified forms without OUTER); `JoinConstraint::Using` now `Vec<ObjectName>` not `Vec<Ident>`.

### Fixed
- **`[onelook-db-1]` mangled to `[ onelook - db - 1 ]`** (user-reported regression) — T-SQL bracket-quoted identifiers with hyphens / spaces / punctuation now round-trip verbatim through both the primary `sqlparser` path and the legacy `sqlformat` fallback. The bracket-mask added in v0.1.91 is now also tested with a 3-part name `[a].[b].[c]` and the T-SQL `]]` escape (`[col]]name]`).
- **`ON CONFLICT (Email) DO UPDATE SET Name = EXCLUDED.Name` mangled identifiers** — pre-v0.1.92 `to_lowercase()` on the whole Display-emitted string lowercased `Email`/`Name` along with the keywords in lowercase-keyword mode. Now only keywords convert; identifier case preserved.
- **MySQL `VALUES(a)` function call mangled to `values(a)`** — same `to_lowercase()` root cause; same fix.
- **`MERGE` ... `INSERT ...` action body case-mangled** — same fix applied to the MERGE INSERT Display fragment.

### Known still-fallback (deferred)
- T-SQL `OUTPUT INSERTED.* INTO @v` clause (sqlparser 0.55 parses; Writer arm not yet built — v0.1.93 candidate).
- MySQL 8.0.19+ `INSERT … AS new(m,n,p) ON DUPLICATE KEY UPDATE c=new.a+new.b` (sqlparser parses; ins.on Writer path uses Display — v0.1.93 candidate).
- Oracle `CONNECT BY PRIOR ... START WITH`, `(+)` outer-join (no real OracleDialect in sqlparser-rs).
- DDL / EXPLAIN / DCL — fall through to `Display`. Output is correct, just not multi-line.

### Wiring touched

No C++ files changed. Same FFI surface (`npc_format_sql` / `npc_format_sql_compact` in `rust-core/src/lib.rs`). C++ side (`src/rustbridge.cpp:213/222`, `src/sqlfmtpanel.cpp`) binary-compatible with the new `librust_core.a`. Test count: 34 → 44 in `sql_fmt` module; full ctest still 39/39.

---

## [0.1.91] — 2026-05-19

**Notepad++-style per-line change-history strip + holistic path-separator sweep + status-bar change counter + Find/Replace UX upgrade.** Editor-and-UX iteration release; no new file types / lexers / backends / installer changes. All v0.1.90 fixes carry forward unchanged.

### Added
- **Per-line change-history strip in margin 3** (`src/editor.{h,cpp}`) — orange while edited, green after save. Notepad++ behaviour exactly. Manual implementation via `SCN_MODIFIED` / `SCN_SAVEPOINTREACHED` / `SCN_SAVEPOINTLEFT` because Ubuntu 24.04's QScintilla 2.14.1 ships Scintilla compiled without `SCI_SETCHANGEHISTORY` support (the message round-trips as a no-op; confirmed via PyQt5 round-trip).
- **Status bar change-line counter** — new `N modified · M saved` label in `src/statusbar.{h,cpp}`; hidden when both counts are zero. Editor maintains parallel `QSet<int>` members + `changeHistoryUpdated()` signal so the counter is O(1) (no buffer walking).
- **Find/Replace dialog bottom status bar** (`src/findreplace.{h,cpp}`) — Notepad++-style italic line under the tabs; reports every action's result (Find Next, Count, Replace All, Find in Files, Mark All, etc.); blue for success, red for failure; word-wraps long messages.
- **Find ↔ Replace carry-forward** — switching from Find to Replace (or vice-versa) copies the search string forward when the destination is empty (never clobbers a value already typed there). Hooked into `QTabWidget::currentChanged`.
- **Find Next two-step wrap at cycle end** — reaching the last match STOPS with `"Reached end of document — press Find Next again to wrap to top"`; second consecutive press actually wraps. Replaces silent wrap-around. Honours the existing wrap-around checkbox.

### Changed
- **`src/gitgutter.cpp`** — `updateGitGutter()` is now a no-op. Git diff still drives the stage-from-gutter popup (`hunksForFile()` on margin click), but the per-line visual strip is now Change-History (editor state) rather than VCS-diff (file state). Three compounding bugs eliminated at once: marker shape was `Background` (whole-line paint), untracked files marked every line as "added", and `diff -u --no-index` invoked the wrong tool (GNU diff has no `--no-index` flag).
- **Holistic `QDir::toNativeSeparators` sweep** — 16 new path-display sites wrapped across `src/findreplace.cpp`, `src/fileexplorer.cpp`, `src/mainwindow.cpp`, `src/tabmanager.cpp`, `src/gitpanel.cpp`, `src/welcome.cpp`. No-op on Linux/macOS; converts to `\` on Windows. Includes window title, tab tooltips, recovered-tab tooltips, recent-files menu, clipboard Copy Full Path / Copy Directory, file-explorer breadcrumb combo, git-panel file-row tooltip, Welcome-screen Recent Files panel.
- **Find/Replace dialog minimum size** bumped 660×400 → 720×440 so the longest status message fits one line at default size; the bottom status bar uses `setWordWrap(true)` so longer messages wrap to a 2nd line rather than truncate.

### Fixed
- **Stale margin-3 paint after save** — added full-widget `update()` in `onSavePointReached()` because some X11 compositors don't synthesise a margin repaint purely from marker state changes (buffer correct, pixels stale until next scroll).
- **SCN_MODIFIED line param unreliable** — QScintilla 2.14.1 only fills `line` for fold events; `onScintillaModified()` now recomputes line from `position` via `SCI_LINEFROMPOSITION` when `line <= 0`.
- **markerAdd/Delete recursion guard** — `SC_MOD_CHANGEMARKER` (0x10000) is filtered out so painting markers doesn't re-fire our handler and mark every line we just changed.
- **Wholesale `setText()` paints everything orange** — `m_loadingFile` flag wraps every wholesale buffer replacement (loadFile, session restore's modified-tab branch) so the file-open path doesn't mark every line.

### Tests
- **`test_change_history.cpp` (NEW)** — 16 assertions on bare Editor: insert/delete fire markers; save flips orange to green; load clears state; recompute-from-position fallback works.
- **`test_change_history_mainwindow.cpp` (NEW)** — 12 assertions through MainWindow + TabManager + Ctrl+S `QAction`. Catches signal-wiring regressions that the bare-Editor test would miss.
- **`test_change_history_watcher.cpp` (NEW)** — 6 assertions covering the cross-line edit/save scenario with `QFileSystemWatcher` active. Disproved the race-condition hypothesis during debugging.
- **`test_change_history_stress.cpp` (NEW)** — 10 edit-save cycles across 10 different lines, 20 verifications. No cumulative state corruption.
- **`test_changehistory_statusbar.cpp` (NEW)** — 14 assertions on the new status-bar counter: hidden on fresh load, fires on every edit and save, decrements green count when a saved line is re-edited.
- **`test_findreplace_carry_forward.cpp` (NEW)** — 20 assertions across carry-forward (Find↔Replace), non-clobber guard, dialog status bar on Find Next + Replace All, and the full Find Next cycle (3 matches → "Reached end" → wrap → match 1).
- **39 / 39 ctest pass** (was 33 / 33 in v0.1.90).

### Memory
- `feedback_path_display_native_separators` — expanded to list all 16 newly-wrapped sites.
- `feedback_editor_signal_for_status_bar_counters` (NEW) — parallel-set + signal pattern for per-line UI counters.
- `feedback_tabwidget_carry_forward_non_clobber` (NEW) — QTabWidget input-share pattern with destination-empty guard.
- `feedback_find_next_two_step_wrap` (NEW) — stop-then-wrap pattern via `findFirst(wrap=false)` + cycle-end flag.
- `gitgutter-strip-marker-shape` — updated with the v0.1.91 stabilisation caveat (Ubuntu's missing `SCI_SETCHANGEHISTORY`) and 5 implementation rules.

### Carry-forward
All v0.1.90 fixes carry forward unchanged: Vega-Lite v5 chart pipeline (5 new chart types, multi-metric overlay, dual-axis, universal facet, PNG/SVG/HTML/Spec export, offline vega-embed bundle), DataAnalyst analytical-depth system prompt, Save As "Date Created" column via `QIdentityProxyModel`, all earlier security hardening, factual-audit / download-size / stale-version gates, install-script hard-fail SHA + cosign verify, all 38 GitHub Actions SHA-pinned.

---

## [0.1.90] — 2026-05-17

**Chart UX revamp — Vega-Lite v5 path for every chart type in Full flavor**, multi-metric overlay, dual-axis, universal facet, PNG/SVG/HTML/Spec export, offline (no JSDelivr in the loop), and a beefed-up Data Analyst playbook so the AI does real multi-step analysis.

### Added
- **`src/chart_spec_to_vega.{h,cpp}` (NEW)** — pure-function translator mapping Notepatra's simplified chart spec to Vega-Lite v5. No Qt widget deps — fully unit-testable.
- **Five new chart types** — `heatmap`, `density`, `regression-line`, `faceted-bar`, `error-bar`. Vega-only in Full; Lite shows "Install Charts Pack" stub.
- **Multi-metric overlay** — `"y": ["a", "b", "c"]` overlays metrics via Vega fold transform.
- **Dual-axis** — `"y2": "secondary_col"` produces a layered spec with independent right-axis Y scale.
- **Universal facet** — `"facet"` / `"row"` + `"column"` keys wrap any chart type in `{facet, spec}` via `applyFacetIfRequested()`. Composes with multi-metric overlay.
- **Export menu** — Export… dropdown replaces Save-as-PNG: PNG 1x/2x/4x, SVG, self-contained HTML, Spec JSON.
- **Offline vega-embed bundle** — `resources/vega.qrc` ships `vega.min.js` + `vega-lite.min.js` + `vega-embed.min.js` (828 KB, Full flavor only). Loaded via `qrc:///vega/*.js` — air-gapped renders, no CDN beacon.
- **DataAnalyst ANALYTICAL DEPTH** — system prompt section pushing the model through Discover → Aggregate → Decompose → Compare → Surface anomalies, plus a SQL cookbook (time bucketing, rolling windows, percent-of-total, YoY via LAG, cohort fixing, NTILE, percentile-fenced outliers) and a MULTI-DIMENSIONAL QUESTIONS section.

### Changed
- **`src/chartrender.{h,cpp}`** — dispatcher prefers Vega path when WebEngine + type supported; falls back to QtCharts otherwise. Theme bridge reads `QPalette::Window` lightness directly (no Config dep so tests stay headless-friendly).
- **`src/chart_modal.{h,cpp}`** — Export… menu wired into Vega async-export pipeline via per-call window-slot polling. QMenu QSS scoped locally to the spawning widget.
- **`src/charts/vega_chart_renderer.{h,cpp}`** — added async export API (`exportPngAsync`/`exportSvgAsync`/`exportHtmlAsync`/`exportSpecAsync`) using unique `window._notepatra_export_<slot>` polled via `runJavaScript`. Unified `m_lastSpec` field across Lite stub and Full renderer.

### Tests
- **`test_chart_spec_to_vega.cpp` (NEW)** — 50 assertions on the translator's user-visible contract: every supported type produces valid Vega-Lite v5; multi-metric overlay emits fold transform; dual-axis produces layered spec with independent y scale; universal facet wraps `{facet, spec}`; theme bridge flips colours; auto-routing `type:"bar"` + array-y to grouped-bar variant. **All 50/50 pass.**
- **`test_ai_dataanalyst.cpp`** — prompt-size cap bumped 12 KB → 18 KB to accommodate the expanded DataAnalyst playbook.
- **`ctest`** — 33/33 pass.

### Meta
- New memory rules: pure-function translator pattern · qrc-bundled WebEngine assets · async-export window-slot pattern · universal facet wrapper.

---

## [0.1.89] — 2026-05-16

**Save As detail view now shows a "Date Created" column** — the last piece of the v0.1.88 dialog UX request. v0.1.88 first attempt crashed Qt's tree view on Ctrl+S; v0.1.89 ships the column via the supported `QIdentityProxyModel` pattern with proper index mapping.

### Added
- **`src/savedialogfsmodel.h/cpp` (NEW)** — `SaveDialogDateCreatedProxy`, an identity proxy that adds one extra column with `QFileInfo::birthTime()` + ctime fallback + em-dash for non-ext4 filesystems.
- **`src/mainwindow.cpp` `configureSaveDialogUx()`** — installs the proxy on both `saveFileAs()` and close-tab Save dialogs.

### Why a proxy and not a `QFileSystemModel` subclass
`QFileDialog` builds its own `QFileSystemModel` internally; the supported extension point is `setProxyModel()`. Subclassing the model and `tv->setModel()` would break the dialog's path-bar, name-editing, and selection wiring that's hard-coded to the d-pointer's model.

---

## [0.1.88] — 2026-05-15

**Save As file-type dropdown now actually drives the saved extension.** v0.1.87 user-reported same day: dropdown populated with 72 entries but picking "Python" + typing `foo` still saved as `foo` (no extension). Root cause: `QFileDialog::setDefaultSuffix` was never wired so the selected filter didn't drive the extension.

### Fixed
- **`src/mainwindow.cpp` (saveFileAs + closeTab)** — wire `setDefaultSuffix` from the preselected filter at init AND from the `filterSelected` signal so switching mid-dialog stays in sync. Post-Accept safety net via `applySaveAsFilterSuffix()` for platform dialogs that silently ignore `setDefaultSuffix`.
- **`src/lexerutils.{h,cpp}`** — new `firstExtensionFromFilter("Python (*.py *.pyw *.pyx)") → "py"` extractor and `applySaveAsFilterSuffix(path, filter) → path-with-extension` safety net helper. Handles bare-name filters (Dockerfile / CMakeLists.txt) and "All Files (*)" correctly.

### Added
- **`test_save_as_filters.cpp`** — 16-assertion regression that drives the user-visible end-to-end contract: "select Python → save → file ends in .py". Caught the gap v0.1.87 shipped through — proxy assertions ("function called", "list populated") instead of contract assertions ("the bytes on disk match the selected filter").

### Meta
- New memory rule: **test the user-visible contract, NOT proxy properties**. Every bug fix / enhancement now needs a regression test that asserts the one-sentence user contract.

32/32 ctest pass (was 31 in v0.1.87). No other v0.1.87 changes affected.

---

## [0.1.87] — 2026-05-15

**Save As file-type dropdown + large-file load speed-up.** Two user-reported pain points: dead Save As dropdown vs Notepad++, and 100+ MB files slower than the "up to 2 GB" promise.

### Fixed

- **`src/mainwindow.cpp:1655,1680` Save As file-type dropdown was dead** — only filter passed was `"All Files (*)"`, so the bottom-of-dialog dropdown had one entry. New `buildSaveAsFilters()` helper in `src/lexerutils.{h,cpp}` returns ~72 language entries: `Python (*.py *.pyw *.pyx)`, `Markdown (*.md *.markdown *.mkd *.rmd *.rst)`, `JSON (*.json *.jsonc *.geojson *.webmanifest *.har)`, `SQL (*.sql *.ddl *.dml *.pgsql *.plsql *.tsql *.mysql *.sqlite)`, every supported language. The filter matching the current tab's language is pre-selected. Same fix in `closeTab()` "Save before close?" prompt which had NO filter at all.

### Performance

- **`rust-core/src/file_io.rs` UTF-8 fast path** — pre-fix, every file load called `UTF_8.decode(mmap_bytes)` which allocates a fresh `String` even when the mmap bytes are already valid UTF-8. Now validates via `std::str::from_utf8` (SIMD-accelerated) and passes the mmap bytes directly. Saves ~118 MB heap allocation + ~250 ms on a 118 MB file. UTF-16 / UTF-32 / Windows-1252 paths unchanged (still go through `decode_with`).
- **`rust-core/src/file_io.rs` EOL detection bounded to first 64 KB** — pre-fix, two full-text `contains()` scans of 118 MB for ~300 ms. New `detect_eol_in_bytes` is a single byte-level scan over the first 64 KB. Files with mixed EOL within the first 64 KB classify correctly; mixed EOL only after byte 65537 was never going to be common.
- **`rust-core/src/file_io.rs` + `rust-core/src/lib.rs` drop CString round-trip in FFI** — `FileLoadResult.text` was allocated via `CString::new(text).into_raw()` which scans for embedded NUL + allocates + copies + appends a NUL byte. C++ already reads via `(ptr, len)` — never needed the NUL. Now allocates a `Box<[u8]>` (no scan, no extra copy). New `npc_free_file_text(ptr, len)` reclaims the boxed slice by length. Saves another ~118 MB heap allocation + ~250 ms.
- **`src/editor.cpp` large-file editing gates** — for files > 50 MB also disable word wrap, indent guides, and edge column. Word wrap recalculates per edit; on a 118 MB file this stuttered the typing cursor. Auto-completion + brace matching gating from earlier carries forward.
- **`src/findreplace.cpp` Mark All capped to 10000 highlights on files > 50 MB** — `SCI_INDICATORFILLRANGE` invalidates a paint per call; on a 118 MB file with 100k matches the redraw stalled the UI. Result label reports the truncation: "Marked first 10000 of N occurrence(s) — capped for performance on large files".

Combined impact on a 118 MB UTF-8 file: peak RAM 700 MB → ~360 MB; load time 1.5 s → ~600 ms.

### Documentation

- New `rust-core/include/notepad_core.h` declaration for `npc_free_file_text`.
- Tests: `rust-core/src/file_io.rs` test helper `text_of` updated to read via length-prefixed buffer (was using `CStr::from_ptr` which assumed NUL-termination).

### Out of scope

- **Chunked `SCI_APPENDTEXT` load** — would drop another 236 MB of peak RAM (eliminates Qt UTF-16 detour). Needs mid-chunk BOM / encoding-boundary handling, too much surface area for same-day patch.
- **CI `strip --strip-all` step** — drops binary from 9.7 MB → 7.06 MB. Queued in `project_next_release_ci_strip_step.md`.

---

## [0.1.86] — 2026-05-15

**Factual-audit gate, BGR-bug sweep, download-size truth-up.** Correctness patch — no new features.

### Fixed

- **`src/findreplace.cpp:770` Find→Mark All indicator color** — passed raw `0x0000FF` to `SCI_INDICSETFORE` (intended blue, byte-swapped to render as red). Now BGR-packed for Tailwind blue-500 `#3B82F6`. Same root cause as v0.1.85's editor.cpp double-click highlight fix.
- **`src/merge_helper_widget.cpp:185` Merge-conflict annotation text color** — passed raw `0x00204050` (intended `#204050` dark blue, byte-swapped to render as olive-brown). Now `0x00504020` (BGR-packed for `#204050`). Pale-gold paper at line 183 was already correctly BGR-packed.
- **Download-size claims on `docs/index.html` / `docs/docs.html` / `README.md`** — 6 marketing-copy locations carried inflated sizes (3.6 / 28.7 / 42.5 / 33.7 / 38.4 MB) that didn't match actual GitHub-release-asset bytes. Reconciled to actual (3.5 / 26.9 / 40.6 / 32.2 / 36.7 MB — within ±0.05 MB of `gh release view` output). README install-table at lines 262-267 was already correct and used as the cross-check reference.
- **"~9 MB stripped" claim in live marketing** — bare binary is actually 9.71 MB AND not stripped (CI has no `strip` step). Live copy now reads "under 10 MB (~9.7 MB on Linux x64)" without the misleading "stripped" word. Forensic release-notes rows preserved unchanged.

### Added

- **`scripts/verify-download-sizes.sh`** — new gate that calls `gh release view "v$VERSION" --json assets`, then for each artifact finds the closest "X.Y MB" claim across the three docs and asserts drift ≤ ±0.15 MB. Also verifies the "stripped" claim by downloading the Linux x64 tarball and running `file ... | grep ", stripped$"`. Wired into `scripts/release-check.sh` as a Phase 2 step.

### Documentation

- **New memory `feedback_factual_audit_must_be_a_gate.md`** — post-mortem of the v0.1.85 audit miss. `feedback_release_factual_audit.md` existed since v0.1.80, but the operator skipped the audit at release time. Lesson: any memory that asks "remember to run check X every release" where X is mechanical (grep / API call / file inspection) MUST also exist as a script under `release-check.sh`. Same pattern as `feedback_memory_must_be_a_gate_not_a_post_it`.
- **New memory `project_next_release_ci_strip_step.md`** — TODO to add `strip --strip-all` to the Linux x64 CI workflow. Drops bare binary from 9.71 MB → 7.06 MB.

### Out of scope

- CI strip step itself — separate release where the change can be verified against live artifacts.
- Other 5 audit categories from `feedback_release_factual_audit.md` (architecture claims, install one-liner style, etc.) — spot-checked manually, no drift found.

---

## [0.1.85] — 2026-05-15

**Markdown Light palette overhaul, Claude-Code-blue text selection, neon-orange match highlight, and a real Scintilla byte-order bug fix.**

### Changed

- **`src/npp_palette.cpp` Markdown Light theme** — full palette replacement. After landing Solarized in v0.1.84 (then iterating through jewel-tone purple/magenta/blue on the user's couch), settled on the SSMS / Notepatra-SQL canonical palette. H1 magenta `#FF00FF`, H2 blue `#0000FF`, H3 maroon `#7F0000`, H4 navy `#000080`, H5 orange `#FF8000`, H6 green `#008000`. Body `#1f1f1f`, bold `#000000`, blockquote `#808080` italic. Reusing the SQL palette gives MD the same hue-family vocabulary the user already knows. Dark + Monokai MD palettes unchanged.
- **`src/npp_palette.cpp` Markdown inline code** — chip foreground `#1E293B` (Tailwind slate-800) on paper `#CBD5E1` (slate-300). Denser, more present "code pill" feel than the v0.1.84 red-on-cream pass.
- **`src/themes.h` Light theme selection** — `#ADD6FF` (VS Code Light+ pale wash) → `#5BC8FA` (Claude Code prompt-blue / Tailwind sky-300 cyan-tinted). Vivid enough to read as actual selection while keeping body text legible on top.

### Fixed

- **`src/editor.cpp:664-679` Scintilla indicator byte-order bug (real)** — `SCI_INDICSETFORE` expects a Win32 COLORREF (`0x00BBGGRR`), but the prior code passed `QColor::rgb() & 0xFFFFFF` directly, which is Qt's RGB order. The double-click word-match indicator had been rendering the wrong color since the feature was added — `#E8A848` clay-orange was painting as a light blue. Now BGR-packed correctly via `(blue << 16) | (green << 8) | red`. Indicator 9 also bumped to neon-orange `#FF5500` (alpha 160 fill / 255 outline) so matches pop on the page.

### Out of scope

- Dark + Monokai Markdown palettes — verified unchanged in this release.
- Selection colors for Dark + Monokai themes — Light was the one flagged as feeling pale.
- A unified BGR helper for indicator setters across editor / findreplace / compare — fix scoped to editor.cpp for now; can refactor later.

---

## [0.1.84] — 2026-05-15

**Biggest syntax-highlighting refresh since v0.1.31.** Every supported language got reserved-word coverage updated from primary vendor sources, two brand-new lexers (Plain Text + CSV) replace previous monochrome fallbacks, and the Markdown / YAML / CSS palettes got long-overdue contrast and tint work across Light + Dark + Monokai themes.

### Added

- **`src/sql_keywords.h`** — comprehensive SQL keyword union synthesised from six primary vendor sources: T-SQL (learn.microsoft.com), PostgreSQL (Appendix C), MySQL (dev.mysql.com), **DuckDB** (duckdb.org/docs/sql/keywords_and_identifiers — first release with full DuckDB SQL coverage incl. SUMMARIZE, EXCLUDE, ASOF, POSITIONAL, BERNOULLI, HUGEINT family, read_csv/read_parquet table funcs), SQLite, Oracle. Three union strings (RESERVED / BUILTIN_FUNCTIONS / BUILTIN_TYPES) feed `SCI_SETKEYWORDS` slots 0/1/4.
- **`src/lang_keywords.h`** — primary-source keyword constants for ~50 languages. Mainstream compiled (Rust, Go, C23, C++23, C#, Java 21, Kotlin, Swift, Zig, D); dynamic / scripting (Python 3.12 incl. `type` soft keyword, JavaScript ES2024, TypeScript, Ruby, PHP 8, Perl, Lua 5.4, Bash, PowerShell PascalCase cmdlets, CoffeeScript, Tcl); niche / modern (Dart, Solidity, Vala, Hack, Julia, R, Protobuf proto3, F#, Scala 3, Groovy, Apex, GDScript Godot 4, Nim, Crystal, Elixir, Cython, Mojo, HCL, Thrift, GraphQL); markup / data / config (HTML5 — 113 elements + standard attrs, XML, CSS — ~370 properties + at-rules + pseudo-classes/elements, Markdown, YAML 1.2, TOML, JSON, JSON5, Dockerfile, Makefile, Diff, Fish, Nushell, Gitconfig, BibTeX, LaTeX, PostScript, Pascal, Fortran 2018, MATLAB/Octave, SystemVerilog IEEE 1800-2017, VHDL, NASM/MASM).
- **`src/lexerutils.{h,cpp}::populateExtraKeywords(QsciScintilla*, const QString& lang)`** — sends `SCI_SETKEYWORDS` to the editor right after `setLexer()` for every primary-source-researched language. Called from `Editor::applyLexer()` between `setLexer()` and `applyNotepadPlusPalette()`.
- **`src/lexer_plaintext.{h,cpp}`** — `LexerPlainText` (NEW) custom `QsciLexerCustom` subclass. Regex-paints URLs (http/https/www), email addresses, numbers + currency, ALL-CAPS heading lines (3+ uppercase words on their own line), double-quoted / single-quoted / backtick-fenced strings. Replaces the v0.1.83 monochrome `.txt` fallback. Hard-cap `paint()` closure routes every `setStyling` call through a `wantBytes` counter to guarantee cumulative bytes never exceed `(end - start)`.
- **`src/lexer_csv.{h,cpp}`** — `LexerCsv` (NEW) custom Scintilla lexer for `.csv` / `.tsv`. Header row painted bold, data cells alternate Column A / Column B colours for striped-table visual, separators distinct (operator colour), quoted fields including `""` escapes as strings, numeric cells distinct from text cells, `#`-prefixed comment lines styled separately. Same hard-cap pattern as Plain Text.
- **`samples/`** — 74 rich exemplar files (one per supported lexer) totalling ~128 KB. All synthetic — `alice@example.com` / Alice/Bob/Carol placeholders / RFC-5737 doc IPs only. Acts as eyeball-verification corpus and palette regression fixture.

### Fixed

- **`src/lexer_extras.cpp`** — 9 confirmed keyword bugs from primary-source audit. Dart adds `augment` + `Record` (Dart 3); Solidity adds `blockhash` + `blobhash` (EIP-4844, Solidity 0.8.24+); Julia adds `outer` + `public` (1.11) + `Float16`; Protobuf adds WKT siblings (`BytesValue`, `UInt32Value`, `UInt64Value`); F# adds `ValueOption` + `ValueTuple` (4.5+); HCL adds template directives `if` / `else` / `endfor` / `endif`; GDScript adds `@rpc` + `@tool` + `@warning_ignore` + `namespace` + `Rect2i` + `Vector4i`; Mojo adds `ref` (24.x reference binding); Groovy fixes typo `yields`→`yield` and adds `volatile`. R and Crystal verified already correct.
- **`src/npp_palette.cpp` Markdown branch** — H1–H6 contrast gradient. Previously all six header levels shared a single `npKeyword` colour via the generic `d.contains("header")` matcher. Now H1 strongest bold, H6 lightest italic; uses existing per-theme palette variables so Light / Dark / Monokai inherit automatically.
- **`src/npp_palette.cpp` Markdown branch** — inline `code` and ```code blocks``` get a paper-tint chip (`#F4F4F4` Light / `#2A2A2A` Dark / `#3E3D32` Monokai) so they visually read as code chips, not just coloured text.
- **`src/npp_palette.cpp` YAML branch** — unquoted values (style 0 / Default) recoloured to a desaturated value-tint (`#5A5A5A` Light / `#B8B89F` Dark / `#E6DB74` Monokai). Previously values rendered as pure black/sand because QsciLexerYAML doesn't tokenize them as strings; they now pop visually distinct from keys (still JSON-blue) and prose.
- **`src/npp_palette.cpp` Markdown Default-style** — body prose recoloured to a softer tint (`#2D2D2D` Light / `#C8C8B8` Dark) so structural tokens stand out from prose without competing.
- **`src/npp_palette.cpp` CSS matcher chain** — new branch for `d.contains("pseudo")` → `npClassName`. `:hover` / `:focus-within` / `:has` / `::before` / `::after` etc. previously fell through to identifier-default; now distinct.
- **`CMakeLists.txt` test infrastructure** — three previously-stale "Not Run" tests (`test_network_policy`, `test_chart_types`, `test_fontpack`) switched from bare `add_test()` to `notepatra_add_qt_test()` so they auto-build in the `notepatra_all_tests` meta-target and get `QT_QPA_PLATFORM=offscreen` for free. Four dependent test executables (`test_options_actually_work`, `test_lexers_v0125`, `test_lexer_smoke`, `test_compare_widget`) updated to link `src/lexer_plaintext.cpp` + `src/lexer_csv.cpp` for the new constructors. `test_lexers_v0125.cpp` Plain Text assertion inverted to match v0.1.84 behaviour. **31/31 ctest pass** (was 28/31).
- **`CMakeLists.txt` HEADERS list** — `src/lexer_plaintext.h` + `src/lexer_csv.h` added so AUTOMOC generates their `Q_OBJECT` vtables (the project uses an explicit HEADERS list rather than GLOB, so new Q_OBJECT classes must be registered).

### Changed

- **`src/editor.cpp::applyLexer`** — calls `populateExtraKeywords(this, language)` between `setLexer(lexer)` and `::applyNotepadPlusPalette(lexer, font, themeName)` so curated keyword lists are loaded before palette colours are applied.
- **Extension map** — `.txt` → `Plain Text` (now triggers `LexerPlainText`), `.csv` / `.tsv` → `CSV` (triggers `LexerCsv`), `.svg` → `XML`, `.html5` → `HTML`.

---

## [0.1.83] — 2026-05-14

**Docs-only release. Same binary as v0.1.82. Sweeps eleven user-facing v0.1.81 strings on the website that v0.1.82 left stale, and wires a stale-version-ref scanner into `release-check.sh` so the same drift can't ship silently again.**

### Fixed (docs)

- **`docs/index.html`** — eleven user-facing v0.1.81 strings swept to v0.1.83 (hero badge, sticky download CTA `aria-label` + visible text, main download section label, both "Get Notepatra v…" buttons, JSON-LD FAQ entries "Latest v0.1.81 download sizes" + "as of v0.1.81", page-body lead "As of v0.1.81: 226 file types · 92 language lexers", "Latest v0.1.81 download sizes" body prose, "as of v0.1.81 — Python, JavaScript, …" lexer paragraph).
- **`docs/index.html`** — JSON-LD `softwareVersion` 0.1.82 → 0.1.83.
- **`docs/index.html`** — latest version-card swapped from v0.1.82 → v0.1.83 (per the v0.1.76 single-card website policy).
- **`docs/docs.html`** — six v0.1.82 references swept to v0.1.83 (page tag header "v0.1.82 docs", "Latest release is v0.1.82", four "as of v0.1.82" prose lines).
- **`README.md`** — v0.1.82 references swept to v0.1.83 in download sizes / `.deb` filename / `--version` self-id / hero introduction. New v0.1.83 row added at the top of the releases table.

### Added (gate)

- **`scripts/stale-text-check.sh`** — new "stale version-ref sweep" section. Enumerates the user-facing phrases that must always contain the current `$VERSION` and fails the release if any contains an older version. Templates use a `__V__` placeholder substituted twice: once with the dot-escaped current version literal, once with the any-version regex `0\.1\.[0-9]+`. Match counts are compared per phrase. CHANGELOG entries / release-notes / past release-card descriptions are out of scope (only the enumerated user-facing phrases are scanned).

### Unchanged from v0.1.82

- All security hardening from v0.1.82 carries forward unchanged: install-script hard-fail SHA, cosign verification on install + updater, 38/38 actions SHA-pinned, `install-canary.yml`, AI Base URL validation, credential scrubber patterns, tag protection ruleset, Dependabot security updates, `cargo clippy -D warnings` + `cargo fmt --check` + `cargo audit --deny warnings` release gates, tab-numbering fix.
- 31/31 ctest pass. Same 51 signed artifacts shipped per platform.

---

## [0.1.82] — 2026-05-14

**Security hardening sweep (6 attack surfaces audited) + tab-numbering fix. No UX changes beyond the AI Base URL warn-confirm dialog. Safe drop-in upgrade.**

### Fixed

- **`src/mainwindow.cpp::newFile()` + `updateTabTitle()`** — untitled tab names no longer "go back" when a lower-indexed tab is closed, and no longer collide with names restored from session. Two cooperating bugs: (1) `updateTabTitle()` re-derived the displayed name from `index + 1` on every modification event, so closing "new 1" made the next keystroke in the existing "new 2" rename it to "new 1"; (2) `m_newCount` was a plain `int = 0` that didn't survive restart, so session restore brought back "new 5" then Ctrl+N created "new 2" — lower than the visible saved tab. `newFile()` now scans visible labels and assigns `max(existing N) + 1`; `updateTabTitle()` preserves the assigned label for untitled tabs (only toggles the `*` modification marker).

### Changed (security)

- **`docs/install.sh` + `docs/install.ps1` + top-level `install.sh`** — SHA-256 verification is now hard-fail. Previously the script soft-failed (silently skipped verification) if the `SHA256SUMS` fetch returned a network error or 404. An attacker on a hostile network who could block just the sums file while letting the binary through would bypass verification entirely. Both scripts now refuse to install if sums are unreachable or the artifact is not listed. `curl --proto '=https' --tlsv1.2` on every fetch, `umask 077` before `mktemp -d`.
- **`docs/install.sh` + `docs/install.ps1` + `src/updater.cpp`** — when `cosign` is on `PATH`, the install scripts and auto-updater now run `cosign verify-blob` with the cert-identity pinned to a literal workflow + tag (was: a regex matching any workflow in the repo). Releases pre-v0.1.60 without `.sig`/`.pem` assets gracefully fall back to SHA-only.
- **`src/preferences.cpp`** — AI Base URL validation. Rejects malformed URLs, rejects plain `http://` to public hosts (API key would be sent in plaintext), and pops a warn-confirm dialog for any host outside the vendor allowlist (OpenAI, OpenRouter, Anthropic, Google AI, Ollama, Mistral, Groq, Cohere, Azure OpenAI). Closes a known API-key-exfiltration phishing vector ("use this faster mirror" URLs).
- **`src/credscrub.cpp`** — seven new credential patterns redacted before prompts leave the app: Cloudflare `CFPAT-`, DigitalOcean `dop_v1_`, npm `npm_`, Twilio `SK…`/`AC…`, Azure Storage `AccountKey=`, GCP service-account JSON, HTTP `X-API-Key` / `Authorization` headers.
- **`.github/workflows/build.yml` + `codeql.yml` + `quality.yml`** — all 38 of 38 `uses:` lines are now SHA-pinned (was 0/38). Highest-risk three (`actions/attest-build-provenance`, `softprops/action-gh-release`, `sigstore/cosign-installer`) pinned first. Six `dtolnay/rust-toolchain@stable` (a *branch* ref) also pinned by SHA.
- **`.github/workflows/install-canary.yml`** — new daily + on-release workflow that diffs the live `notepatra.org/install.sh`/`.ps1` against the repo's `docs/` copies. Opens an issue on drift (catches Pages / DNS / registrar compromise).
- **`SECURITY.md`** — reconciled with the live repo ruleset. Previously claimed "branch protection: required reviews" — the ruleset has `required_approving_review_count: 0` (solo-maintainer pattern). The documented cosign verify command is also tightened from a permissive regex to a literal workflow + tag pin.
- **`scripts/release-check.sh`** — three new required gates: `cargo clippy --all-targets --all-features -- -D warnings`, `cargo fmt --check`, `cargo audit --deny warnings` (auto-installs `cargo-audit` if missing).
- **Repo settings (via `gh api`)** — Dependabot security updates enabled (was disabled). Tag protection ruleset added for `refs/tags/v*` (no deletion, no force-push, signed-tag required).
- **`src/fontpack.h` + `fontpack.cpp`** — added `expectedSha256` field to `Entry`; the installer verifies downloads against the pinned hash when set. SHAs themselves will be populated per font in follow-up commits.

### Internal

- **`docs/index.html`** — removed the stale `YOUR_BING_VERIFICATION_TOKEN_HERE` Bing Webmaster placeholder meta tag.

### What still needs the maintainer

Five external actions can't be done from CI and are tracked in
`SECURITY.md`: hardware-key (FIDO2) 2FA on the GitHub account, CAA DNS
record on `notepatra.org`, DNSSEC + registrar-lock at the registrar,
CT-log monitoring.

---

## [0.1.81] — 2026-05-14

**Polish + housekeeping release. Linux updater dialog fix + GitHub Actions / RustCrypto / sqlformat dependency refresh. No new features, no UX changes.**

### Fixed

- **`src/updater.cpp::installReleaseInteractive()`** — Linux confirm dialog is now file-suffix-aware. Pre-v0.1.81 it hard-coded *"move the new AppImage into place"* regardless of what was downloaded. We ship the `.AppImage` for Linux x86_64 only; on **Linux ARM64** the picker (`pickAssetForPlatform()`) falls back to `.tar.gz` at priority 30, so ARM64 users were told to move an AppImage they didn't have. (The original symptom in issue #12 was on v0.1.17, which shipped no AppImage at all — the same fallback path.) Now `.appimage` gets the original wording (plus a `chmod +x` reminder for file managers that strip the executable bit); `.tar.gz` / `.tgz` / `.tar.xz` gets a copy-paste-ready `tar xzf … && mv notepatra ~/.local/bin/` example; anything else gets a generic fallback. Closes #12 (finding 2). Note: the dialog is rendered by the *currently-running* binary, so Linux ARM64 users still see the old "AppImage" text when upgrading v0.1.80 → v0.1.81; the fix kicks in from v0.1.81 → v0.1.82 onward. Linux x86_64 users get the AppImage path (correct text both before and after).

### Changed (dependency refresh)

- **GitHub Actions matrix bumped past the Node 20 cliff.** `actions/checkout` v4 → v6 (#5), `actions/download-artifact` v4 → v8 (#4), `github/codeql-action` v3 → v4 (#8). Same release pipeline, same 51 signed artifacts, same cosign + SLSA guarantees. `actions/upload-artifact` v4 → v7 (PR #2) is still queued — rolls in with v0.1.82.
- **RustCrypto family to 0.11.** `md-5` 0.10 → 0.11 (#6), `sha1` 0.10 → 0.11 (#7), `sha2` 0.10 → 0.11 (#11). The 0.10 → 0.11 release moved the digest output type from `generic-array::GenericArray` to `hybrid-array::Array`, which no longer implements `LowerHex`. Updated `rust-core/src/hash.rs::compute_hash()` to call `.as_slice()` and run a small `hex_encode()` helper instead of `format!("{:x}", …)`. **MD5 / SHA-1 / SHA-256 / SHA-512 hex output is byte-identical to v0.1.80** — the wire format hasn't changed.
- **`sqlformat` 0.3.5 → 0.5.0** (#9). The upstream `FormatOptions` struct grew six new fields (`dialect`, `inline`, `joins_as_top_level`, …); switched the struct literal in `rust-core/src/sql_fmt.rs` to use `..FormatOptions::default()` so future field additions don't keep breaking this site. The three fields we drive from user prefs (`indent`, `uppercase`, `lines_between_queries`) stay explicit.
- **`libc` 0.2.183 → 0.2.184** (#10). Routine patch bump.

### Internal

- **`cargo fmt` sweep** across `rust-core/` — `bracket_fix.rs`, `file_io.rs`, `json_fmt.rs`, `lib.rs`, `sql_fmt.rs` had pre-existing formatting drift (191 LoC reformatted, zero behaviour changes). Surfaced by the `rust-quality` CI gate on the dep-upgrade PR.
- **`cargo clippy -- -D warnings` clean-up.** Four pre-existing lints fixed: `explicit_auto_deref` in `file_io.rs`, `if_same_then_else` and `redundant_closure` in `sql_fmt.rs`, two `collapsible_match` instances in `json_fmt.rs`. All discovered via the CI gate; no new lints from this release.

---

## [0.1.80] — 2026-05-14

**Two paper-cut fixes: Windows `.txt` icons stay as Notepad's after install + Search panel Clear button hides the ✕ along with the results.**

### Fixed

- **`installers/windows.wxs`** — `<ProgId>` now sets `Icon="NotepatraExe" IconIndex="0"`, which generates the missing `HKCR\Notepatra.Document\DefaultIcon\(Default) = "...\notepatra.exe,0"` registry value. Pre-v0.1.80 the MSI registered the ProgId tree for `.txt` (and every other extension) but without `DefaultIcon`. For most extensions Windows synthesised a fallback icon from the verb target; for `.txt` specifically Windows has a special-cased fallback to the cached `txtfile`/Notepad icon, so `.txt` files kept the old Notepad icon after Notepatra was set as default. Fix matches what the sideloaded `installers/register-associations.bat` already wrote (`reg add "...\Notepatra.Document\DefaultIcon" /ve /d "\"%EXE%\",0" /f`).
- **`src/searchresults.cpp::clear()`** — clicking **Clear** in the Project-Search results header no longer hides the ✕ close button. Pre-v0.1.80 `clear()` hid both Clear and ✕, on the (v0.1.46-era) assumption that "empty results panel + floating ✕" was UI noise; in practice that collapsed two distinct user actions (Clear = wipe, ✕ = dismiss) into one state with no way back. Only the Clear button hides itself now (nothing left to clear); the ✕ stays visible so the user can dismiss the empty panel themselves.

---

## [0.1.79] — 2026-05-14

**Double-click-from-file-manager focus handoff fix — Linux X11 and Windows.**

### Fixed

- **`src/mainwindow.cpp::handleRemoteOpen` (Linux X11)** — double-clicking a file in Nemo / Files / any X11 file manager now transfers focus to the running Notepatra reliably. Pre-v0.1.79 the new tab opened in the background while the file manager stayed focused. Faithful port of wmctrl's `activate_window` sequence: `_NET_ACTIVE_WINDOW` ClientMessage (source=2 / pager) + `xcb_map_window` + `xcb_configure_window(STACK_MODE_ABOVE)` + round-trip fence (`xcb_get_input_focus_reply`) before disconnect. The `xcb_configure_window` ConfigureRequest path is what bypasses Cinnamon/Muffin's focus-stealing prevention — plain activate ClientMessages alone get demoted to `_NET_WM_STATE_DEMANDS_ATTENTION`.
- **`install.sh` / `docs/install.sh`** — `StartupNotify=false` in the generated `.desktop` stops the infinite busy-cursor spinner that ticked until the WM's 15 s timeout when the single-instance bridge forwarded the path and exited without mapping a window. Spec-compliant `remove: ID="<id>"` startup-notify message sequence also wired in `src/main.cpp::sendStartupNotifyComplete` (with quoted format per the freedesktop spec and a round-trip fence) for other DEs that respect the protocol — Cinnamon ignores it in practice, so the `.desktop` flag is what fixes it for the most affected user base.
- **`src/main.cpp` + `src/mainwindow.cpp` (Windows)** — second-instance process calls `AllowSetForegroundWindow(ASFW_ANY)` before exiting so the running instance's `SetForegroundWindow()` succeeds instead of just flashing the taskbar (Explorer hands foreground rights to the newly spawned process, not the running one). Belt-and-braces TOPMOST flip (`HWND_TOPMOST` → `HWND_NOTOPMOST` with `SWP_NOACTIVATE`) guarantees z-order, then `SetForegroundWindow`.
- **`src/mainwindow.h`** — `handleRemoteOpen` signature extended to take an optional `startupId` `QByteArray`. Captured at `main()` entry before `QApplication`'s constructor strips `DESKTOP_STARTUP_ID` from the env, forwarded over the IPC payload, then applied as `_NET_STARTUP_ID` property on the running instance's window for compliant DEs to match against their launch trackers.

### Changed

- **`CMakeLists.txt`** — `libxcb` linked explicitly on Linux (it was a transitive Qt5 GUI dep before). Notepatra's main.cpp + mainwindow.cpp now use xcb directly for the X11 activate sequence and startup-notify completion.

---

## [0.1.78] — 2026-05-13

**Encoding & file-open fixes — UTF-16 / UTF-32 BOM parity with Notepad++.**

### Fixed

- **`rust-core/src/file_io.rs`** — BOM detection now runs before the null-byte binary heuristic, so UTF-16 LE text (50 % nulls by design, e.g. SQL Server `Generate Scripts` exports, `sqlcmd -o`, PowerShell `Out-File`, Java `-Dfile.encoding=UTF-16`) is no longer mis-flagged as binary. UTF-32 LE/BE BOMs are detected before UTF-16 LE so the shared `FF FE` prefix isn't claimed by the wrong codec. No-BOM UTF-16 is sniffed via even/odd null-column ratio for BOM-less PowerShell / Java output.
- **`rust-core/src/file_io.rs`** — manual UTF-32 LE/BE decoder added because `encoding_rs` intentionally doesn't support UTF-32. Notepatra now opens UTF-32 files that previously rendered as garbled UTF-16.
- **`src/editor.cpp`** — `saveFile()` and `reloadWithEncoding()` preserve UTF-16 / UTF-32 BOMs on round-trip. Pre-v0.1.78 the BOM was silently stripped on save because `QTextCodec("UTF-16LE")` emits no BOM. Files now round-trip byte-for-byte the way Notepad++ does.

### Added

- **`src/mainwindow.cpp`** — Encoding menu now lists the new BOM variants: `UTF-16 LE BOM`, `UTF-16 BE BOM`, `UTF-32 LE BOM`, `UTF-32 BE BOM`.
- **`rust-core/src/file_io.rs`** — 11 new unit tests covering UTF-8, UTF-8 BOM, UTF-16 LE/BE with and without BOM, UTF-32 LE/BE BOM, real binary refusal, empty files, and Windows-1252 fallback.
- **`CMakeLists.txt`** — `rust_core_tests` ctest target wires `cargo test --release` into `scripts/release-check.sh`, so the encoding suite runs before every future tag.

---

## [0.1.77] — 2026-05-12

**MSI hotfix — finishes the v0.1.74 work so notepatra and notepatra-local-ai install side-by-side cleanly.**

### Fixed

- **`installers/windows.wxs`** — variant-scoped ProgId and shell-verb names. v0.1.74 made Component GUIDs unique per flavor, but both flavors still wrote to the same `HKCR\Notepatra.Document`, `HKCR\*\shell\Edit with Notepatra`, and `HKCR\Directory\shell\Open in Notepatra` registry trees. Windows refused to refcount these across two distinct products (different ProductCode / UpgradeCode) and surfaced the Repair/Remove maintenance UI for whichever MSI was installed second. v0.1.77 routes the local-ai variant to `Notepatra.LocalAI.Document` / `Edit with Notepatra Local AI` / `Open in Notepatra Local AI` — non-overlapping HKCR subtrees, no maintenance prompt.

### Recovery for users on v0.1.72 – v0.1.76

Legacy installs registered the shared HKCR keys with now-orphaned component GUIDs. Before installing v0.1.77, force-uninstall by UpgradeCode:

```
msiexec /x {B7C8D9E0-1F2A-3B4C-5D6E-7F8A9B0C1D2E} /qb
msiexec /x {8D5E3C42-1F9A-4B7E-9D6C-1A2B3C4D5E6F} /qb
```

then install `notepatra-0.1.77.msi` and (optionally) `notepatra-local-ai-0.1.77.msi`. v0.1.77+ upgrades cleanly forward.

---

## [0.1.76] — 2026-05-11

**Expanded chart catalogue (4 → 12 types), hover tooltips, modal viewer with PNG export, AI picks the right chart for the data.**

### Added

- **Chart modal viewer (`src/chart_modal.{h,cpp}`)** — click the ⛶ button in the corner of any inline chart to open a 960×640 dialog with the chart re-rendered at full size, plus **Save as PNG…** (HiDPI-correct, defaults to `~/Pictures/`), **Copy image** (system clipboard), and **Close**. Works for every QtCharts-backed type.
- **Hover tooltips on every chart** — `QToolTip::showText()` wired to each series after construction. Bars show `<series>\n<category>: <value>`, XY series show `x · y`, pie/donut show `<label>\n<value> (<pct>%)`, boxplot shows the 5-quantile summary.
- **8 new chart types in `src/chartrender.cpp`** — `area`, `horizontal-bar`, `stacked-bar`, `stacked-horizontal-bar`, `grouped-bar`, `donut`, `histogram`, `boxplot`. All render via QtCharts (`QAreaSeries`, `QHorizontalBarSeries`, `QStackedBarSeries`, `QHorizontalStackedBarSeries`, `QBoxPlotSeries`), so they work in **both the lite build (~9 MB, no WebEngine) and the full build**. The `generate_chart` Vega-Lite tool path is unchanged for advanced specs (heatmaps, layered, geo-shapes).
- **AI chart-selection guidance in `src/ai_systemprompt.cpp`** — rewrote the Data Analyst chart section with explicit **data-shape → chart-type mapping** rules: time series → `line` / `area`, categorical comparison → `bar` / `horizontal-bar` / `grouped-bar`, distribution → `histogram`, distribution-across-groups → `boxplot`, composition → `donut` / `stacked-bar`, correlation → `scatter`. The AI now picks the right chart for the data instead of defaulting to bar for everything.
- **Multi-series spec format** — `grouped-bar` / `stacked-bar` / `stacked-horizontal-bar` take `y` as an **array** of value column names (e.g. `"y":["q1","q2","q3","q4"]`). Single-series types unchanged.
- **Histogram** — auto-bins a numeric column (default 20 bins, configurable via `bins`). Title defaults to `"Distribution of <col>"` if unset.
- **Boxplot** — groups rows by `x` (category column), then computes min / Q1 / median / Q3 / max for the `y` (numeric column) per group.
- **`test_chart_types.cpp`** — 26 sub-checks covering every legacy + new chart type. Asserts each renders a non-null `QWidget`, `looksLikeChartSpec()` accepts every type in the catalogue, and unsupported types return `nullptr` + a descriptive error.
- **`docs/regression-log.md`** — new v0.1.76 entry.

### Tests

- 30/30 ctest pass (up from 29).

---

## [0.1.75] — 2026-05-11

**Runtime font-pack downloader — 27 premium open-source fonts available on demand. Binary stays at ~9 MB.**

### Added

- **`Settings → Manage Fonts…` dialog** — new menu entry that opens a curated catalogue of ~27 open-source fonts grouped into four categories: Code · Monospace (JetBrains Mono, Fira Code, Cascadia Code, Source Code Pro, IBM Plex Mono, Hack, Geist Mono, Inconsolata, Roboto Mono, Fira Mono, Noto Sans Mono, Space Mono, Anonymous Pro), UI · Sans-serif (Inter variable, Roboto, Manrope), Serif · Prose (Source Serif 4 variable, Merriweather), Display · Distinctive (Victor Mono Italic, Comic Mono). Per-row checkbox, install / remove / select-all buttons, progress bar. Each entry shows family · variant · size · license · origin · installed status.
- **`src/fontpack.{h,cpp}`** — 27-entry manifest (every entry SIL OFL 1.1, Apache 2.0, or MIT), `NotepatraFontPack::Installer` queued downloader with progress + cancel signals, `loadInstalledFonts()` startup scanner that registers every `*.ttf` / `*.otf` in `~/.local/share/notepatra/fonts/` with `QFontDatabase` immediately, no restart. Files are pulled from pinned upstream HTTPS URLs on each project's GitHub repo — Notepatra hosts no bytes itself.
- **`src/fontpack_dialog.{h,cpp}`** — Qt5 `QDialog` with grouped `QTreeWidget`, category headers, license + size display, async network install via `QNetworkAccessManager`. ~250-line dialog.
- **Startup hook in `src/main.cpp`** — `NotepatraFontPack::loadInstalledFonts()` runs right after `QApplication` construction so `notepatraDefaultCodeFamily()` / `notepatraDefaultUiFamily()` in `src/fonts.h` can resolve to user-installed fonts on first paint.
- **`test_fontpack.cpp`** — 23 sub-checks. Manifest validity (no duplicate filenames, all-HTTPS URLs, every entry has a license + origin + category, six industry-standard families present by name), path helpers, plus an end-to-end load test that copies a system TTF into `fontsDir()` and asserts `loadInstalledFonts()` registers it.
- **`docs/regression-log.md`** — new v0.1.75 entry catalogues the test's coverage.

### Architecture rationale

- **Bare binary stays lite** — no bytes bundled. Fonts download to `AppDataLocation/fonts` only when the user opens the dialog and ticks selections. Honours the project's `"Bare binary stays small — heavy features on-demand"` rule (same pattern as the Charts Pack runtime download).
- **HTTPS-only** — every URL in the manifest is enforced HTTPS by `test_fontpack.cpp`. Network attackers can't substitute alternate bytes mid-stream.
- **Air-gapped friendly** — for `notepatra-local-ai` or any environment where `github.com` is blocked, users can drop TTFs into the font-pack directory manually; the startup hook picks them up regardless of how they got there.

### Tests

- 29/29 ctest pass (up from 28 — `test_fontpack` adds cleanly).

---

## [0.1.74] — 2026-05-11

**`notepatra-local-ai` MSI upgrade fix + website cleanup. No editor / AI / core changes.**

### Fixed

- **`notepatra-local-ai` MSI no longer drops into Repair / Remove maintenance UI when upgrading from v0.1.72 / v0.1.73.** Three `<Component>` elements in `installers/windows.wxs` (`MainExecutable`, `ApplicationShortcut`, `DesktopShortcut`) used hardcoded Component GUIDs that were shared between the regular and local-ai flavors. With both flavors installed side-by-side, Windows Installer reference-counted them as the *same* component — when MajorUpgrade tried to release v0.1.72/v0.1.73 components, the regular install's reference held them, breaking the upgrade flow. Fixed by switching all three to `Guid="*"` — WiX auto-generates a deterministic GUID from each component's KeyPath, which differs between flavors (different `INSTALLFOLDER` names). Also added `AllowSameVersionUpgrades="yes"` to `<MajorUpgrade>` so re-running the same-version MSI runs the install flow instead of the maintenance UI. Regular MSI users were unaffected and the v0.1.74 regular MSI ships with the same fix as a no-op upgrade.

### Website

- **`docs/index.html` no longer shows slim "horizontal line" rows for older releases.** Previous policy demoted past releases to one-line link rows; from v0.1.74 onward the website carries **only the latest release detail card** and one "See every release on GitHub" link. v0.1.0–v0.1.73 live exclusively on GitHub Releases. 82-line deletion.

### Deferred to v0.1.75

- **Runtime font-pack downloader** (Settings → Manage Fonts… with ~25 premium open-source fonts fetched on demand to `~/.local/share/notepatra/fonts/`). Source files drafted; held until end-to-end UI verification on Linux + Windows + macOS.

---

## [0.1.73] — 2026-05-11

**AI dock blank-on-reopen fix (patch on v0.1.72).**

### Fixed

- **Red ✕ close button no longer leaves the dock un-reopenable.**  Pre-v0.1.73 the × handler called `parentWidget()->setVisible(false)` directly, skipping `Config::aiDockVisible` persistence, the toolbar button checked-state sync, and the splitter rebalance bookkeeping.  After × close, clicking the toolbar AI button to reopen sometimes left the dock at 0 px wide → user saw a blank zero-width dock.  Now the × button emits a new `closeDockRequested` signal that MainWindow routes through `setAiDockVisible(false)` — same code path as the toolbar toggle.
- **`rebalanceAiDockSplit()` rescues 0-px slots.**  After a full hide → show cycle Qt's `QSplitter` leaves the hidden widget's slot at ~0 px, and `setVisible(true)` alone doesn't restore it.  v0.1.72 bailed out of the re-split unconditionally on `m_aiDockSizedOnce` (intent: preserve user splitter drags mid-session), so the rescue never ran.  Now the bail only triggers if the current slot is > 40 px wide (deliberate user drag); below that we re-apply the 60/40 default.

### Tests

- `test_ai_fullscreen_exit.cpp` extended with S16 (hide-show cycle restores dock width) and S17 (red ✕ close → toolbar re-open works) — both FAIL on v0.1.72 and PASS on v0.1.73.
- 53 sub-checks in `test_ai_fullscreen_exit` (up from 47 in v0.1.72), 28/28 ctest pass.

### Carry-forward

- v0.1.72 installer matrix (.deb / .rpm / AppImage / dual MSI / cloud-free `notepatra-local-ai`) unchanged.
- Network policy + `test_network_policy.cpp` 49-case allowlist unchanged.

---

## [0.1.72] — 2026-05-11

**Enterprise-ready Linux installers + cloud-free `notepatra-local-ai` build.**

### Added — Fleet-grade Linux installers

- **`.deb`** (Debian / Ubuntu / Mint / Pop!_OS, x64 + ARM64) at `/opt/notepatra/` with `/usr/bin/notepatra` symlink, hicolor icons, `.desktop` registration. `sudo apt install ./notepatra_0.1.72_amd64.deb`.
- **`.rpm`** (Fedora / RHEL / CentOS Stream / Rocky / Alma, x64 + ARM64). Bundles QScintilla 2.14.1 to defuse Fedora's slightly-different qscintilla-qt5 packaging. `sudo dnf install ./notepatra-0.1.72-1.x86_64.rpm`.
- **`Notepatra-0.1.72-x86_64.AppImage`** universal Linux build (Arch / openSUSE Tumbleweed / any glibc 2.38+). Built with linuxdeploy + linuxdeploy-plugin-qt.

### Added — `notepatra-local-ai` cloud-free build

- New CMake flag `-DNOTEPATRA_NO_CLOUD=ON` builds a binary that physically refuses to talk to public LLM endpoints. UI strips cloud preset shortcuts; `QNetworkAccessManager` requests gated by a 49-case unit-tested allowlist (`NotepatraNetworkPolicy::isPrivateNetworkHost`). Three independent enforcement layers: UI strip, stored-config migration, per-request gate.
- Shipped as `notepatra-local-ai_0.1.72_amd64.deb` / `_arm64.deb` (Debian/Ubuntu) and `notepatra-local-ai-0.1.72.msi` (Windows, per-machine, separate UpgradeCode + install dir).
- `notepatra --version` self-identifies: `Notepatra v0.1.72 (cloud-free / local-ai)`.
- For regulated industries (finance, healthcare, legal, gov), data-sovereignty regions, air-gapped fleets.

### Added — New files

- `src/network_policy.{h,cpp}` — pure helper, name-based allowlist check, no DNS lookups.
- `test_network_policy.cpp` — 49 table-driven cases.
- `installers/debian/build-deb.sh` — single script, both flavors.
- `installers/rpm/{notepatra.spec.in, build-rpm.sh}` — pre-built-binary RPM.
- `installers/appimage/build-appimage.sh` — linuxdeploy harness.
- `release_notes/v0.1.72.md`.

### Changed

- `CMakeLists.txt`: project VERSION 0.1.71 → 0.1.72. New `NOTEPATRA_NO_CLOUD` option.
- `installers/windows.wxs`: parameterized via WiX `<?ifdef NoCloud ?>` — passing `-dNoCloud` to `candle.exe` produces the Local AI variant MSI (different ProductName, UpgradeCode, install dir).
- `src/ollama.cpp`: every QNAM call site adds a no-op-or-refuse gate. Macros compile out completely in the regular build.
- `src/aipanel.cpp`: backend dropdown wraps cloud entries in `#ifndef NOTEPATRA_NO_CLOUD`. Stored-config migration on panel construction.
- `src/main.cpp`: `--version` output adds the cloud-free suffix when built with `NOTEPATRA_NO_CLOUD`.
- `README.md`: new "Admin / Fleet install" section.
- `docs/index.html`: v0.1.72 detail card; v0.1.71 demoted to slim link row.
- `.github/workflows/build.yml`: 50+ new lines across `build-linux`, `build-linux-arm`, `build-windows`, and `release` jobs to build / sign / publish the new artifacts.

### Tests

- 28/28 ctest pass on both regular and cloud-free build flavors (was 27/27 in v0.1.71).
- Local Docker verification matrix on Ubuntu 24.04, Fedora 40, and Debian 12 (for the AppImage glibc compat boundary).

### Not in this release (deferred to v0.1.73+)

- macOS DMG flavor of local-ai (notarization cost for a second variant DMG).
- AppImage ARM64 (linuxdeploy aarch64 plugin maturity).
- AppImage built on older Ubuntu (22.04 / glibc 2.35) for broader distro coverage.

---

## [0.1.71] — 2026-05-11

**AI Interaction Log — audit every cloud + local LLM exchange, 7-day rotation, opt-out-able, credential-scrubbed.**

### Added — `Tools → AI Interaction Log…`

* Every request/response that hits any cloud (OpenRouter, OpenAI, Azure OpenAI, Ollama Cloud) or local (Ollama, llama.cpp, LM Studio / Jan / vLLM via OpenAI-compat) backend is recorded into `~/.config/notepatra/ai-logs/interactions.db` (SQLite, WAL mode). Schema captures: timestamp, session id, backend tag, model, mode (chat/coding/data), role (user/system/assistant/tool_call/tool_result), full content, tool name + args + result, prompt + eval tokens, elapsed ms, error string.
* Rows older than 7 days are pruned on every app start; total DB file size capped at 50 MB (oldest rows dropped if exceeded). Cheap (~ms) SQLite DELETE; no-op when logging is disabled.
* New viewer dialog: filter by backend / mode / model, table view with row-click → full content panel, **Export JSON** button (up to 10,000 events into a single pretty-printed file), **Prune now** button, **Toggle "Log AI interactions"** to opt out in-place.

### Changed — `Config::aiInteractionLogging` default ON

* Privacy-as-transparency: by default Notepatra records what it sends so the user can audit it. Flip off from the dialog or set `aiInteractionLogging:false` in `config.json` — the recorder becomes a no-op and the database file isn't even opened.

### Added — credential scrubber before write

* Every value written to the DB runs through a regex pass that masks: `Bearer …` tokens, OpenAI `sk-…`, Anthropic `sk-ant-…`, GitHub PATs (`ghp_/ghs_/gho_/ghu_/ghr_…`), AWS access keys (`AKIA…`), Google API keys (`AIza…`), and `-----BEGIN ... PRIVATE KEY-----` PEM blocks. False positives just blank a value; false negatives would let a credential leak — the regex set is intentionally aggressive.

### Added — `OllamaClient::setMode("chat"|"coding"|"data")`

* Cheap setter, no protocol impact. AIPanel calls it before each send so the log can filter by mode.

### Hooked — `OllamaClient::generate()` recording

* Records the outgoing user prompt + system prompt before the HTTP request leaves.
* Records the assistant completion at every `responseStats` emit site: Ollama `/api/generate` + `/api/chat` done frame, OpenAI-compat `[DONE]` frame, OpenAI-compat `finish_reason` frame. Each resolves the backend tag from `m_baseUrl` (`openai.azure.com` → `azure-openai`, `api.openai.com` → `openai`, `ollama.com` → `ollama-cloud`, `openrouter.ai` → `openrouter`, else `openai-compat`).

### Added — `MainWindow::checkCrashRecovery()` pre-hook

* `AiInteractionLog::pruneOld()` runs once on startup before session restore so users come back to a tidy DB.

### Files

* `src/ai_interaction_log.{h,cpp}` — public namespace API, SQLite glue, scrubber, query/prune.
* `src/ai_log_dialog.{h,cpp}` — read-only Qt viewer with filters + export.
* `src/config.h` — new bool field `aiInteractionLogging = true` + JSON load/save.
* `src/ollama.{h,cpp}` — new `m_mode` field + `setMode()` + record sites at every completion path.
* `src/aipanel.cpp` — calls `setMode()` before each send.
* `src/mainwindow.cpp` — Tools menu entry; pruneOld at startup.

---

## [0.1.70] — 2026-05-11

**AI cleanup + Notepad++-style session persistence + Data Mode actually knows what's attached.**

### Changed — app close never prompts; unsaved buffers restore silently

* `closeEvent` no longer loops modified tabs asking Save / Discard / Cancel. All open tabs — file-backed and untitled, modified and pristine — are serialised to `~/.config/notepatra/session/session.json` (full unsaved content + cursor + tab name + modified flag).
* Relaunch reads `session.json` and silently re-creates every tab. Modified file-backed tabs reopen the file then overlay the unsaved buffer; untitled tabs are recreated as new buffers with their content.
* Tab close (the `X` on a tab) **still** shows the Save / Discard / Cancel dialog — that's the explicit-save decision point. App close is now an unconditional commit.
* The legacy `recovery_*.txt` crash files + "Restore recovered files?" prompt now only run as a fallback when `session.json` is absent. With session.json present, recovery files + crash flag are wiped on launch so you can't get the double-restore that bolted an extra `[recovered]` tab on top of the silently-restored session.
* `autoSaveRecovery()` removed from the 10 s autosave tick — `saveSession()` carries the full unsaved content now.

### Removed — hard-coded model capability gates + amber dropdown coloring

* `appendErrorBubble(...isn't strong enough for the Data Analyst mode…)` — gone. The substring allowlist behind it (`modelCapableOfDataAnalysis`) rotted with every release (Gemma 4 26B got rejected as "too small" despite being a 17 GB multimodal model with native tool calling).
* `appendErrorBubble(...doesn't support tool calls…)` — gone. Same rationale; the model / backend will refuse if it actually can't comply.
* The `⚠ … is too small` banner near the Data mode action bar — gone.
* `decorateModelsByMode()` reduced to a no-op clear. Dropdown rows render in the default foreground colour; no second-guessing tooltips.
* Memory saved (`feedback_no_hardcoded_model_allowlists.md`) so future sessions don't reintroduce these. Context gates (no folder open → Coding refuses; no DB connection → Data refuses) stay — those are about workspace state, not model identity.

### Added — Data Mode "attached" chip + schema injected into system prompt

* Visible green pill below the Manage Connections / Browse Schemas row: `✓ Attached: <conn name> (N tables) · <conn 2> (M tables) — visible to the model via query_sql.` Connection that won't open renders in red. Zero connections shows an amber "no databases attached" nudge.
* Every Data-mode send now embeds the saved connections + their first ~30 user tables into the system prompt with: *"These are the ONLY data sources available via `query_sql`. Do NOT speculate about other data sources or the editor workspace."* Fixes the "I see a variety of files and directories in your workspace" hallucination where the model answered about the file tree when asked about the database.
* New `DbConnections::listTables(record)` helper — per-driver introspection (`sqlite_master`, `INFORMATION_SCHEMA.tables` for PostgreSQL/MySQL, `sys.tables` for SQL Server via QODBC). Drives both the chip and the prompt injection.

### Changed — chat-bubble breathing room + auto-fit

* Bubble inner padding bumped: assistant 14/16 → 22/24, user 10/16 → 14/20. Inter-bubble gap 14 → 26 px. Card outer margin 14/12 → 20/18. Chat container margin 12 → 18. Line-height 1.55 → 1.7.
* Tables + blockquotes get explicit CSS rules (previously fell through to QTextBrowser defaults and rendered cramped).
* Chart widgets: 14 px spacer above, 10 px below, 280 px minimum height.
* `QTextDocument::setDocumentMargin(0)` kills Qt's hidden 4 px frame margin that was padding every bubble. Removed the `+ 8 px` slop on the height calculation — that was the empty band users were seeing under single-line replies.
* Viewport-resize event filter re-fits every bubble's height when the panel/splitter width changes, so the body refits on dock resize instead of freezing at first-render height.

### Fixed — QODBC connection string composition

* SQL Server connections now build `DRIVER=…;SERVER=host,port;DATABASE=…;UID=…;PWD=…;` and pass it via `setDatabaseName()` instead of the per-field setters (which don't compose for QODBC). This is what makes the SQL Server local Docker preset actually connect.
* SQL Server local preset (case 2 in the Manage Connections preset dropdown) wired with port 14330, `NotepatraTest` DB, `sa` user — for use with `docker/sql-server-local.yml`. Password ships in the yml + setup script for local testing only; not for production.

### Fixed — conversation history threading in Ollama backend

* When prior messages exist, `Ollama::generate()` now uses `/api/chat` and splices the conversation history between the system prompt and the current user message. Pre-v0.1.70 the array was reset to `[]` on every send, so the model never saw the conversation it was in and replied as if every turn was the first.

### Added — SVG icons replacing emoji codepoints

* `resources/icons/` — 14 hand-crafted SVGs (bot, git-branch, database, image, file, file-text, lock, unlock, lightbulb, wrench, x, check, folder, alert-triangle) registered via `resources/icons.qrc`.
* Replaces emoji codepoints (U+1F300+) in chrome that tofu'd on systems without a color emoji font (Linux being the worst case).

---

## [0.1.69] — 2026-05-10

**Critical fix — AI Coding / Data mode no longer locks tool buttons.**

### Fixed — Coding / Data mode + tool button click = nothing visible

* Coding Mode and Data Mode auto-fullscreen the AI dock by emitting `fullscreenToggled(true)` directly from the mode-toggle slot (the expand `⛶` button is also hidden in those modes). Pre-v0.1.69, clicking any tool button (Project Search, Terminal, REST Client, JSON / HTML / Bracket Tools, SQL Formatter, Compare, Welcome) while in those modes appeared to do nothing — the tab was added but `m_tabs` stayed hidden behind the splitter squashed to 100% AI dock. App looked frozen / locked up.
* `src/aipanel.cpp:5468` — `AIPanel::forceExitFullscreen()` only un-checked the expand button. In Coding / Data mode the button was never checked, so the function was a no-op. Fix: emit `fullscreenToggled(false)` directly when the button isn't checked. MainWindow's restore handler is idempotent.

### Added — integration test that catches this class of bug

* `test_ai_fullscreen_exit.cpp` extended from 14 to **23 sub-checks across 6 scenarios**. Two new scenarios (S5: Coding + Project Search, S6: Data + Terminal) drive the Coding / Data mode path under offscreen Qt and assert `m_tabs->isVisible()` after the tool action triggers. They FAIL on pre-v0.1.69 code and PASS on the fix. Runs in CI on every commit — future regressions in any auto-fullscreen entry path will fail before shipping. The v0.1.67 / v0.1.68 cycle leaked this bug because no test exercised the actual UI state machine; this commit closes that.

---

## [0.1.68] — 2026-05-10

**AI dock auto-exits fullscreen on editor tab switches too (closes v0.1.67 gap).**

### Fixed — AI dock blocked editor tabs when fullscreen

* v0.1.67 wired `exitAiFullscreenIfActive()` into 14 **tool-tab** open sites (Project Search, Terminal, Git, REST Client, SQL Formatter, JSON/HTML/Bracket Tools, Compare, Welcome), but **editor-tab switching** (Ctrl+Tab, clicking tabs in the tab bar, double-clicking a Project Search result, File > Open) still left the newly-focused tab hidden behind the fullscreen AI dock. The focus shift was real but invisible, so the editor felt frozen.
* `src/mainwindow.{h,cpp}` — the `QTabWidget::currentChanged` slot now calls `exitAiFullscreenIfActive()` on every tab-focus change, gated by a one-shot `m_skipAiAutoExitOnNextTabChange` flag. `newFile()` (Ctrl+N) sets the flag immediately before `setCurrentIndex(idx)` to preserve the **v0.1.61 background-tab UX rule** — Ctrl+N while the AI dock is fullscreen creates the new editor in the background so the user doesn't lose AI flow. `openFile()` deliberately does NOT set the flag, so user-initiated file opens correctly collapse the dock.
* The 14 explicit `exitAiFullscreenIfActive()` calls inside the v0.1.67 tool-tab handlers remain in place as belt-and-braces no-ops (the helper short-circuits when fullscreen isn't active).
* All 26 deterministic regression tests still pass on the lite build.

---

## [0.1.67] — 2026-05-10

**Three independent AI threads + tool-tab fullscreen auto-exit + release-engineering hardening.**

### Fixed — AI dock blocked tool tabs when fullscreen

* `src/aipanel.{h,cpp}` — new `AIPanel::forceExitFullscreen()` public slot that drives the same code path as the fullscreen-toggle button (sets `m_aiExpandBtn->setChecked(false)`).
* `src/mainwindow.{h,cpp}` — new `exitAiFullscreenIfActive()` helper that checks whether the AI dock is currently in fullscreen (`m_aiSavedSiblingVisibility` non-empty) and, if so, calls the slot above. Instrumented at 14 tool-tab open sites: Project Search, Terminal, REST Client, SQL Formatter, Git diff, Git, JSON Tools (parent + Compare child), HTML Tools (parent + Compare child), Bracket Tools (parent + Compare child), Compare picker, Welcome.
* Editor-tab creation (Ctrl+N) deliberately untouched — the v0.1.61 background-tab UX (create-in-background while AI is fullscreen so the user doesn't lose AI flow) is preserved.
* Hex Editor opens as a modal dialog, not a tab, so no instrumentation was needed there.

### Fixed — cross-mode chat contamination

* `src/aipanel.{cpp,h}` — the single shared `m_messages` vector (one chat session per workspace, used by all three mode toggles) is replaced with **three independent vectors**: `m_chatMessages`, `m_codingMessages`, `m_dataMessages`. Each mode now keeps its own conversation history, so flipping from Coding → Data no longer mixes the previous mode's bubbles with the new mode's system prompt. Closes the UX bug where the AI's first reply after a mode swap referenced the previous mode's tools or topic.
* New private helper `activeMessages()` returns a reference to whichever vector matches the currently checked mode button. Every read/write to chat state — `appendUserBubble`, `appendErrorBubble`, `beginAssistantBubble`, `endAssistantBubble`, `renderTranscript`, `responseStats` handler, copy-link handlers, the data + coding welcome-card gates — now goes through it.

### Changed — mode-switch behaviour

* `applyModeWithCancel` (the toggle handler shared by all three mode buttons) now:
  1. Cancels any in-flight stream so it doesn't keep pumping tokens into the rebuilt chat surface.
  2. Force-saves the outgoing mode's bubbles to disk (`saveChatHistoryNow()`) so a kill-and-restart doesn't lose recent activity to the 2-second debounce.
  3. Calls `renderTranscript()`, which wipes every bubble widget from `m_chatLayout` and re-adds bubbles from the new active vector.

### Changed — `clearChat()` (Reset button)

* Clears **only the active mode's vector**, not all three. The other two modes retain their history. Force-saves immediately.

### Changed — on-disk chat-history JSON schema (v1 → v2)

```json
// Old (v1)
{ "version": 1, "messages": [...] }

// New (v2)
{ "version": 2, "chat": [...], "coding": [...], "data": [...] }
```

* `saveChatHistory()` writes the v2 form.
* `loadChatHistory()` migrates old files automatically: `{version: 1, messages: [...]}` and bare top-level arrays both land in `m_chatMessages`; coding + data start empty. No user action required.
* Roll-off (1 MB on-disk cap) rotates `chat → coding → data` when trimming, so heavy use of one mode doesn't starve the others.

### Added — `saveChatHistoryNow()`

* New private method that cancels the pending 2 s debounce timer and saves synchronously. Called at every key transition (user submit, assistant stream end, mode switch, Reset). The debounce stays as a backstop for streaming-chunk flurries (token frames fire 20+ times/second).

### Added — `test_ai_chat_history.cpp`

* New regression suite, 61 sub-checks across four sections:
  * Cross-mode partitioning — activeMessages() swaps the right vector; appending in one mode doesn't leak into the other two; switching back resurfaces the original messages.
  * `clearChat()` clears only the active vector.
  * Save + reload round-trips every field (text, role, model, promptTokens, evalTokens, elapsedMs) verbatim across all three vectors.
  * v1 migration — flat-array dump and `{version: 1, messages: [...]}` both land in `m_chatMessages`.
* Constructs a real `AIPanel` under `QT_QPA_PLATFORM=offscreen`. Adds an `AIPanelTestAccess` friend class so tests can drive the three private vectors and the mode buttons without leaking those internals into the production API.
* Wired into `notepatra_all_tests`. Total deterministic test count: 25 → 26. All pass on the lite build.

### Changed — release engineering (from the 4 parallel verification agents)

* `.github/workflows/build.yml` — Linux x64 + ARM `-full` flavor builds now run `QT_QPA_PLATFORM=offscreen ./notepatra --version` *after* the `ldd | grep webengine` check. v0.1.63's silent-failure incident was a runtime crash behind `#ifdef NOTEPATRA_WITH_WEBENGINE`; the old gate caught compile/link failures but not boot-broken binaries. New gate catches both.
* `.github/workflows/build.yml` — test-step `cmake .. -DBUILD_TESTING=ON` reconfigure now re-asserts `-DCMAKE_BUILD_TYPE=Release` so a future generator switch (Ninja Multi-Config) can't silently send Debug binaries through ctest.
* `.github/workflows/build.yml` — release job pinned to `ubuntu-24.04` (was `ubuntu-latest`), matching every other Linux job in the file so cosign / SLSA action runtimes can't shift under us.
* `.github/workflows/build.yml` — stale comments fixed: Chocolatey openssl.light reference (replaced by FireDaemon OpenSSL 1.1 download earlier in the job); the never-delivered "macOS / Windows full-flavor ship in v0.1.65" promise (full flavor is Linux-only by design — Charts Pack downloads on-demand on the other OSes).
* `scripts/post-release-verify.sh` — switched from standalone `jq` to gh's built-in `--jq` (gojq embedded). Same pattern `scripts/stale-text-check.sh` already uses; drops one external dependency from the release-day toolchain.
* `src/themes.h` — Windows registry path comment no longer ends in `\`, which the preprocessor treats as line-continuation inside `//` and cascades 12 `-Wcomment` warnings through every TU that includes themes.h.
* `src/lexer_extras.cpp` — `Q_UNUSED(set)` on `LexerGitignore::keywords` (pattern-only lexer with no keyword sets — the parameter is intentionally unused).

### Files changed

**Three independent AI threads:**
* `CMakeLists.txt` — version 0.1.66 → 0.1.67; new test target.
* `src/aipanel.h` — replaced `m_messages`; added activeMessages() / saveChatHistoryNow() / AIPanelTestAccess friend.
* `src/aipanel.cpp` — all 32 m_messages references rewritten; persistence layer rewritten for v2 schema with v1 + v0 migration; mode-switch handler force-saves before re-render.
* `test_ai_chat_history.cpp` — new.

**Auto-exit AI dock fullscreen:**
* `src/aipanel.{cpp,h}` — `forceExitFullscreen()` slot.
* `src/mainwindow.{cpp,h}` — `exitAiFullscreenIfActive()` helper + 14 call-site instrumentations.

**Release engineering:**
* `.github/workflows/build.yml`, `scripts/post-release-verify.sh`, `src/themes.h`, `src/lexer_extras.cpp` (see above).

**Docs + meta:**
* `release_notes/v0.1.67.md` — this release.
* `README.md` + `docs/index.html` + `docs/docs.html` — version refs bumped.

---

## [0.1.66] — 2026-05-10

**Manage Connections UX + local SQL Server harness + website cleanup.**

### Added — Manage Connections preset dropdown

* `src/dbconnections.{h,cpp}` — new Preset dropdown at the top of the connection form. Seven templates: SQL Server (localhost ODBC), SQL Server Express (named instance), Azure SQL Database, PostgreSQL (localhost), MySQL/MariaDB (localhost), SQLite (file), DuckDB (file or `:memory:`). Each preset fills driver / port / host / database / options with sensible defaults; user can edit anything afterwards.

### Added — Per-driver smart defaults

* `onDriverChanged()` auto-fills the default port (1433 / 5432 / 3306) when it's still 0, sets per-driver placeholders on every field, shows SQL Server-specific Options template (`DRIVER={ODBC Driver 18 for SQL Server};Encrypt=no`).
* New `m_driverHint` QLabel below the form. Amber + per-OS install commands when the Qt SQL plugin is missing (covers Microsoft msodbcsql18 setup for Linux + macOS + Windows). Green usage tip when the plugin is present.

### Added — Local SQL Server Docker harness

* `docker/sql-server-local.yml` — `mcr.microsoft.com/mssql/server:2022-latest` bound to 127.0.0.1:1433. Localhost-only by design (not 0.0.0.0).
* `scripts/sql-server-local-setup.sh` — one-command spin-up: brings container up, waits for healthy, seeds `NotepatraTest` DB with customers/products/orders tables (5 + 5 + 9 rows), registers a `sql-server-local` connection in `~/.config/notepatra/db-connections.json`. `--teardown` and `--wipe` flags for cleanup. Apple Silicon note (image is x64-only, runs under Rosetta/QEMU at ~3× speed).

### Added — Comprehensive "How to connect" documentation

* `docs/docs.html` — new "How to connect — step by step (v0.1.66+)" section under Data Analyst Mode. Per-database walkthroughs for SQL Server (local Docker + remote + Windows Auth + Azure SQL TLS), PostgreSQL (local + managed sslmode + Unix-socket), MySQL/MariaDB (local + managed SSL_CA + Unix-socket), SQLite (file picker), DuckDB (multi-mode Database field).
* Driver-availability matrix per OS (Linux apt / macOS brew / Windows bundled).
* Troubleshooting list for five most common connection failures.

### Changed — Website cleanup

* `docs/index.html` — removed the obsolete FAQ entry about v0.1.23 → v0.1.24 Windows MuiCache cleanup (only affected upgrades from a specific pre-fix release; no longer relevant). Historical version cards (every release pre-v0.1.65, ~60 cards, ~2500 lines of HTML) replaced with a single "See every release on GitHub →" link block. Latest version card stays inline. Page weight dropped 54% (4787 → 2201 lines).

### Fixed — Version history housekeeping

* v0.1.63 and v0.1.64 GitHub tags now have notes-only releases ("rolled into v0.1.65") so the Releases page shows a continuous v0.1.62 → v0.1.66 ladder with no gaps. The notes-only releases carry no binaries — they point users at v0.1.65 / v0.1.66 for artifacts.

---

## [0.1.65] — 2026-05-10

**Hotfix: full-flavor build crashed in CI on `QJsonDocument(QJsonValue)`.**

### Fixed — `src/charts/vega_chart_renderer.cpp` WebEngine path

* The WebEngine code path used `QJsonDocument(QJsonValue(QString))` to encode the spec as a JS string literal — but Qt5's `QJsonDocument` has no `QJsonValue` constructor (only `QJsonObject` / `QJsonArray`). Replaced with a 1-element-array wrap + `mid(1, size-2)` slice, which produces the same JS-safe string literal regardless of what control chars / quotes / backslashes the Vega-Lite spec contains.
* This bug crashed v0.1.63 CI on Linux x64 + ARM + Windows silently (only macOS happened to compile under brew qt@5's patchset). The v0.1.63 GitHub Release never published. v0.1.64 inherited the bug; the new `-full` flavor build pass would have failed identically. v0.1.65 fixes it and re-cuts.

### Same behavior as v0.1.64

* All v0.1.64 lite-mode-default + Charts Pack prompt + plugin_loader scaffolding ships unchanged.

---

## [0.1.64] — 2026-05-10

**Lite mode by default — bare binary stays small, charts move to an on-demand pack.**

### Changed — `NOTEPATRA_WITH_WEBENGINE` default flipped OFF

* `CMakeLists.txt` — option default `ON` → `OFF`. The default binary no longer links `Qt5::WebEngineWidgets` and drops from ~95 MB (with WebEngine bundled) to **9.2 MB on Linux x64**. Same speed, same features, minus the inline Vega-Lite renderer.

### Added — proper "Charts Pack required" card

* `src/charts/vega_chart_renderer.cpp` lite-mode path rewritten. Old behavior: `setSpec()` emitted `renderError("WebEngine support disabled at build time")` → small italic red label. New behavior: theme-aware card with title "📊 Chart rendering requires the Charts Pack", description from `plugin_loader::packDescription()`, size + download metadata, and two buttons: **[Install charts pack]** + **[View JSON instead]**.
* New signals on `VegaChartRenderer`: `installRequested()`, `viewJsonRequested(QJsonObject)`. New accessor `isLiteStub()`.

### Added — `src/plugin_loader.{h,cpp}` scaffolding

* `NotepatraPlugins::isInstalled(name)`, `installPath(name)`, `pluginDir()`, `packDescription(name)`, `approximateDownloadSize(name)`, `manualInstallDocUrl(name)`. Registered packs: `charts` (95 MB, ships in v0.1.64 `-full` Linux flavors), `pdf` (12 MB, v0.1.66 candidate).
* Uses `QStandardPaths::AppDataLocation` so the plugin root lands at `~/.local/share/notepatra/plugins/` on Linux, `~/Library/Application Support/notepatra/plugins/` on macOS, `%APPDATA%/notepatra/plugins/` on Windows.

### Added — `AIPanel::openChartsPackInstall()`

* Slot wired to `VegaChartRenderer::installRequested`. Shows a `QMessageBox` explaining the lite/full flavor split with platform-specific download instructions, then opens the GitHub Releases page for the current tag in the user's default browser. macOS / Windows users see honest messaging: "Full build for {platform} ships in v0.1.65."

### Added — Linux full-flavor CI artifacts

* `.github/workflows/build.yml` — Linux x64 and ARM jobs each run a second build pass with `-DNOTEPATRA_WITH_WEBENGINE=ON`. New artifacts:
  * `notepatra-linux-x64-full.tar.gz` — bundles QtWebEngine
  * `notepatra-linux-arm64-full.tar.gz` — bundles QtWebEngine
* SHA-256, cosign signing (keyless OIDC), and SLSA build provenance all extended to cover the new artifacts.

### Added — `test_vega_chart` lite-mode coverage

* `test_vega_chart.cpp` — two new subcases: lite-mode button → signal wiring (find both `QPushButton`s, click each, assert signals fire exactly once with the round-tripped spec) and `plugin_loader` sanity (`isInstalled(charts)` matches build-time flag, unknown pack names return false, `approximateDownloadSize > 0`, doc URL non-empty).
* Updated existing subcase: lite-mode `setSpec()` must NOT emit `renderError` anymore (missing pack is a feature-gap, not an error).
* All 25 tests pass on the lite build.

### Deferred to v0.1.65

* macOS + Windows full-flavor CI artifacts (need careful `macdeployqt` / `windeployqt` second-pass work plus testing across the OpenSSL / QScintilla / signing pipeline).
* In-app HTTP-download install (stream the pack into `pluginDir()`, verify SHA-256, load via Qt plugin shim so the main binary can dlopen WebEngine at runtime without re-linking).
* "Explain this chart" modal + export PNG/SVG/Excel buttons.

---

## [0.1.63] — 2026-05-10

**Data Analyst charts — Vega-Lite renderer scaffold.**

### Added — `generate_chart` AI tool

* New `generate_chart(spec, title?, id?)` tool — `spec` is a Vega-Lite JSON object. Validated for `mark` + `encoding` keys (relaxed for composite specs using `layer` / `hconcat` / `vconcat` / `repeat` / `facet`). 100 KB spec size cap.

### Added — `VegaChartRenderer` widget

* `src/charts/vega_chart_renderer.{h,cpp}` — `QWidget` subclass with dual paths. With `NOTEPATRA_WITH_WEBENGINE=ON` (default): embeds `QWebEngineView`, loads inline HTML shell that imports vega/vega-lite/vega-embed from JSDelivr. With OFF: stub `QLabel` showing rebuild hint.
* Public API: `setSpec(QJsonObject)`, `chartId()`, `exportPng(scaleFactor=2)`. Signals: `renderReady()`, `renderError(QString)`.

### Added — inline chart rendering in the chat

* `handleToolCall` `generate_chart` branch builds a `QFrame#chartCard` hosting the renderer + optional title + error label. Inserted into the chat content layout inline (not in a separate panel).

### Added — CI installs Qt5 WebEngine on every runner

* `.github/workflows/build.yml` — Linux x64 + ARM jobs add `qtwebengine5-dev` + `libqt5webenginewidgets5` to apt; Windows `install-qt-action` modules `'qtcharts'` → `'qtcharts qtwebengine'`; macOS brew qt@5 already includes WebEngine.

### Build / test

* New `test_vega_chart` — 5 subcases (construction, setSpec, registry contains generate_chart, valid/rejected specs, composite specs).
* `test_ai_tools` hardcoded `tools.size() == 12` relaxed to `>= 12` (now 13 with generate_chart).
* Stale-text audit: 21/21 surfaces match canonicals.

### Deferred to v0.1.64+

* On-demand QtWebEngine plugin architecture so bare binary stays ~9 MB.
* PPTX writer (PNG-in-pptx via miniz).
* "Explain this chart" modal with PNG / SVG / Excel export.
* Poppler-Qt5 PDF→PNG rendering for vision models.

---

## [0.1.62] — 2026-05-10

**VS Code-parity Git in Coding mode.**

The "real" Source Control work the v0.1.61 release notes promised, coordinated by two parallel implementation agents in isolated worktrees.

### Added — per-hunk stage / revert from the editor gutter

* New `GutterHunkPopup` — click any green / red / blue line marker to anchor a popup showing the hunk's before-vs-after content (embedded `DiffView`) plus **Stage hunk** / **Revert hunk** / **Copy diff** buttons.
* New `src/git_hunk_apply.{h,cpp}` with patch synthesizer + `git apply --cached --whitespace=nowarn` wrapper. Inline safety rails (workspace-anchor + canonical-path + credentials deny-list + 5000-line hunk cap).
* `src/editor.{h,cpp}` enables margin-3 sensitivity and routes `marginClicked` → hunk lookup → popup at clicked line's screen position.
* `src/gitgutter.{h,cpp}` exposes `DiffHunk` + `hunksForFile()` / `hunkIndexForLine()`.

### Added — `CompareWidget` per-hunk Stage / Revert buttons

* `CompareWidget::setGitContext(repoRoot, filePath)` enables a scrollable hunk strip — one row per contiguous diff-row run, with **Stage hunk** / **Revert hunk** / **Jump →** routing via new signals.

### Added — marker-based merge resolution helper

* New `src/merge_helper.{h,cpp}` — `scanConflicts(buffer)` returns regions of column-0 `<<<<<<<` / `=======` / `>>>>>>>` markers; `applyResolution()` rewrites the buffer for Ours / Theirs / Both.
* New `src/merge_helper_widget.{h,cpp}` — renders Take buttons per region + QScintilla annotation labels.
* `GitPanel` — `UU`-status files now show a **Resolve** button instead of +/-.

### Build / test

* 23/23 deterministic regression tests pass.
* `git_hunk_apply.cpp` inlines its path-safety check so `test_options_actually_work` doesn't transitively pull QSql / dbconnections.
* Stale-text audit: 21/21 surfaces match canonicals.

---

## [0.1.61] — 2026-05-10

**UX overhaul: smarter gating, vision drops, coding redesign.**

Thirteen distinct improvements driven by a single user session. Coordinated by five parallel agents (four research, two implementation in isolated worktrees). Item 9 (data charts) deferred to v0.1.63 with a complete library evaluation; full VS Code-parity Git Source Control in Coding mode lands in v0.1.62.

### Added — bottom segmented Chat/Compose/Agent toggle (item 8)

* Replaced the top QTabWidget split between Chat and Composer with a **single unified conversation surface** and a **3-segment toggle at the bottom of the panel** — matches the iOS/Slack keyboard-accessory mental model that Continue.dev, Copilot Chat, and Cursor 3.0 all converged on. `ChatModeSegment` enum (`Chat=0`, `Compose=1`, `Agent=2`) replaces `m_chatTabs->currentWidget()` checks; `m_editPlan` reparented to `m_chatContent` and surfaced inline when the agent emits dry_run write_file / apply_diff.
* `composerActive` (which forces `dry_run: true` on write tools) keyed off the new segment enum — Compose can fire even outside Coding intent.

### Added — vision-aware drag-and-drop (item 10)

* Drag image (PNG/JPG/WEBP/GIF/BMP) or document (PDF/DOCX/PPTX) onto the AI dock → auto-detects whether the currently-selected model supports vision; on refusal, styled error bubble lists alternatives: local `qwen2.5vl:7b` / `gemma3:4b`, cloud `claude-sonnet-4-6` / `gpt-5` / `gemini-2.5-flash`.
* Detection strategy: Ollama via `/api/show` capability cache (conservative-false on empty cache to avoid silent-drop trap); cloud via May-2026 prefix allowlist (Claude 3.5+, GPT-4o/4.1/4.5/5/o4, Gemini 1.5+).
* `setAcceptDrops(true)` + `dragEnterEvent`/`dropEvent` overrides on AIPanel. `attachFile()` and `dropEvent` share `acceptAttachment()` so the refusal logic isn't duplicated.

### Added — context guards at sendPrompt (item 4)

* Coding mode without a workspace → friendly assistant card pointing at File → Open Folder.
* Data mode without a saved DB connection → pointer to Manage Connections, with DuckDB hint for raw CSV/Parquet.

### Added — runtime capability response (item 11)

* Coding mode + non-tool-capable model → refusal listing tool-capable alternatives (local: qwen2.5-coder family, llama3.1, mistral-nemo; cloud: claude-sonnet-4-5, gpt-5, gpt-4o, gemini-2.5-flash).
* Data mode + insufficient model → refusal recommending qwen2.5-coder:14b local / claude-sonnet-4-5 / gpt-5 / gemini-2.5-pro / deepseek-r1.
* Complements existing dropdown amber/green decoration — runtime guard catches the case where the user picks an amber model anyway.

### Added — file-explorer Coding-only with hide/unhide (item 6)

* Explorer sidebar shows when Coding mode toggles ON; hides on Chat/Data.
* New `HiddenPathProxy : QSortFilterProxyModel` filters by absolute-path set; right-click → "Hide \"X\"" persists to `Config::explorerHiddenPaths`; "Show hidden (N)" undoes.
* Four show-sites (File → Open Folder, View → Folder as Workspace, GitPanel `repositoryOpened`, `toggleAiDock`) gated on Coding mode.

### Added — copy buttons on user bubbles (item 5)

* Widget-rendered bubble (during streaming) gets a `⧉ copy` link below each user message.
* HTML-rendered transcript (history reload) routes through the existing `copy://message/N` handler in `handleChatLink`.
* Matches the assistant card's long-standing copy button.

### Added — bonus chrome consolidations

* Coding **and** Data modes auto-fullscreen (v0.1.57 did Coding only).
* ⛶ expand button hidden in Coding/Data — those modes are AI-first, only ✕ remains. Chat keeps the toggle.
* 🔒 Share file checkbox visible only in Coding (Chat/Data have no open-file concept worth gating).

### Fixed — smart input gating (item 1)

* `updateInputAvailability()` now also fires on `QEvent::EnabledChange` via an event filter on `m_modelCombo`, eliminating the v0.1.59 race where the dropdown enabled after `currentTextChanged` so the input stayed disabled until manual wiggle/Reset.
* Placeholder copy rewritten with concrete next-action commands per state (`ollama serve`, `ollama pull qwen2.5-coder:7b`, click ⚙).

### Removed — standalone Git toolbar shortcut (item 2 MVP)

* The red "Git" feature shortcut on the toolbar is gone. Plugins → Git Integration (inbuilt) still opens the existing tab-based panel.
* Full VS Code-parity Source Control in Coding mode lands in **v0.1.62** — research complete (per-hunk gutter popup, atomic `git apply --cached`, branch picker, sync, marker-based conflict helper); 90% of infrastructure already exists.

### Verified — Ctrl+N in fullscreen (item 7)

* Pressing Ctrl+N while the AI dock is fullscreen creates a background editor tab without exiting fullscreen. Lexer auto-attaches by extension on save. (No code change needed — verified end-to-end.)

### Process — parallel agents + worktree isolation (item 12)

* Four research agents (VS Code git architecture, chat-panel UI patterns, vision-model APIs, charting library evaluation) — reports inform v0.1.62 (git + vision PDF rendering) and v0.1.63 (charts).
* Two implementation agents in isolated worktrees (items 8 + 10) merged back into `feature/v0.1.61-bigfeatures` — both auto-merged cleanly without conflict.
* Test-scenarios agent produced a 38-case manual plan (Sections A golden paths, B edge cases, C regression hot spots, D performance smoke).

### Tests

* 23/23 deterministic regression tests pass.
* `scripts/stale-text-check.sh` returns 21/21 surfaces matching canonicals.
* `scripts/release-check.sh` clean for v0.1.61.

---

## [0.1.60] — 2026-05-10

**Stale-text drift killed — About dialog matches reality + wired audit.**

A 24-hour follow-up to v0.1.59.

### Fixed — App About dialog now states the real feature counts

* `src/mainwindow.cpp:3411` had been hardcoded at `100+ file types · 48 language lexers` and `Local AI via Ollama / llama.cpp / OpenAI-compatible` since v0.1.31. The version *number* itself flowed correctly via the `NOTEPATRA_VERSION` compile define, but the **feature counts in the body string did not**. Updated to `226 file extensions · 92 language lexers` and `6 AI backends — Ollama / llama.cpp / OpenRouter / Ollama Cloud / OpenAI / Azure OpenAI`.
* The Language-menu code comment in `src/mainwindow.cpp:2043` was also stale (`"78 languages"`, frozen at v0.1.55) — fixed to `"92 lexers / 226 file extensions"`.
* The **GitHub repo description** (rendered on github.com and in every search snippet) was at `~4 MB bare binary, 100+ file types`, frozen at maybe v0.1.20-era. Updated via `gh repo edit` to match the App About body and the ~9 MB binary reality.

### Added — `scripts/stale-text-check.sh`, wired into `release-check.sh`

The fix above is two surfaces this release; the `100+ file types` string had survived three intervening releases. Manual checklists rot. Wired checks don't. New `scripts/stale-text-check.sh`:

* Canonical counts live at the top of the script (`LEXER_COUNT=92 / FILE_EXT_COUNT=226 / BACKEND_COUNT=6 / BACKEND_LIST="Ollama / llama.cpp / OpenRouter / Ollama Cloud / OpenAI / Azure OpenAI"`).
* 21 grep-asserts across every surface that has ever drifted: App About body · README intro line · README releases-table row · `docs/index.html` stat cards · `docs/index.html` meta description · `docs/index.html` LATEST version-card · `docs/docs.html` "ships N language lexers" line · `docs/docs.html` "Latest release is" callout · `CHANGELOG.md` top entry · `release_notes/vX.md` existence · **live GitHub repo description** queried via `gh repo view`.
* Wired into `scripts/release-check.sh` as a sub-step under `── stale-text audit (feature counts) ──`. Every release preflight runs the audit automatically.

When a count actually changes in the future (a lexer is added, a backend retires, etc.), bump the constant at the top of the script *and* every surface in the same commit. The script names which surface still has the old value if you miss one.

### Changed — misc stale-text cleanups

* `.github/ISSUE_TEMPLATE/bug_report.yml` — version placeholder bumped from `v0.1.8` (frozen since April) to `v0.1.60`.
* `SECURITY.md` — five SHA-256 / cosign / SLSA verification examples bumped from `releases/download/v0.1.0/` to `releases/download/v0.1.60/` so copy-paste commands work without first noticing the URL is for the very first release.
* `AGENTS.md` — local-build test command replaced an outdated five-test list with the `notepatra_all_tests` meta-target so contributors don't miss any of the 26 test binaries.

### Build / test

* 21/21 deterministic regression tests pass.
* `scripts/stale-text-check.sh` returns 21/21 surfaces matching canonicals.
* `scripts/release-check.sh` returns clean for v0.1.60.
* Bare binary unchanged — pure copy + script changes, no new deps.

---

## [0.1.59] — 2026-05-10

**Input gating when no model is ready + author-link refresh.**

### Fixed — chat input refuses keystrokes until a real model is selected

* The chat input + Send button now disable across **all three modes** (Chat / Coding / Data) whenever the model dropdown shows a placeholder/error label (`(detecting…)`, `(Ollama offline)`, `(no models installed)`, `(API key required)`). Until now the input was always editable, so users typed an entire prompt before learning at Send-time that no model was usable.
* Implementation: a single `m_modelCombo currentTextChanged` connect routes to `AIPanel::updateInputAvailability()`, which keys off the parenthesis convention every placeholder entry already uses — so one helper covers all 9 dropdown-disable call sites without touching them.
* State-specific placeholders explain *why* the field is disabled (e.g. `Ollama is offline — start it ('ollama serve') and click ↻ Refresh.`, `No models installed — 'ollama pull qwen2.5-coder:7b' then click ↻.`, `API key required — open ⚙ to add one, then pick a model.`).
* The Send button gains a `:disabled` rule (45% label opacity) so the dock visibly signals the action is unavailable, not just unresponsive.
* Defense in depth: the existing `sendPrompt()` guard at `aipanel.cpp:2747` (clear chat + error bubble on placeholder model) stays as a backstop.

### Changed — "Prateek Singh" credit links to author's blog

* The in-app About dialog (`src/mainwindow.cpp`), the website homepage footer (`docs/index.html`), and the docs-page footer (`docs/docs.html`) all now link `Prateek Singh` to <https://theaivibe.org/about> instead of a bare GitHub profile (or, in `docs.html`, plain text). GitHub remains on the About dialog as a separate "Source" line and on the site footer source-code links — navigation parity preserved.

### Tests

21/21 deterministic tests pass. Manual verification across Light + Dark themes: input + Send toggle correctly across Ollama-stop / start cycles and across all three mode toggles.

### Stats

3 source files changed (`src/aipanel.{cpp,h}` + `src/mainwindow.cpp`), plus docs + CMakeLists VERSION bump. Bare binary unchanged at **7.73 MB stripped**.

---

## [0.1.58] — 2026-05-09

**Composer wiring complete — Slices B/C/D land end-to-end (dry_run → Edit Plan → Apply).**

### Fixed — Composer tab is no longer a placeholder

* The v0.1.57 Composer tab body was a literal placeholder QLabel ("Composer — coming in Slice B/C/D"). EditPlanList + DiffView were compiled but never instantiated. v0.1.58 drops `EditPlanList` into the Composer body and wires the full pipeline:
* **dry_run interception** — when `write_file` or `apply_diff` returns `{dry_run: true, proposed: {path, before, after, mode}}`, AIPanel's `handleToolCall` routes the proposal to `EditPlanList::addEdit` instead of touching disk. The dock auto-switches to the Composer tab so the queued edit is visible.
* **Apply pipeline** — `EditPlanList::applyRequested` is connected to a new `AIPanel::applyComposerEdits` slot. Each (absPath, afterText) pair is written atomically (`.tmp + rename`), then `fileWrittenByAgent` fires so the editor opens or reloads the file. Failures surface as a single grouped error bubble; partial success leaves the failed rows visible for retry.
* **Workspace-relative row labels** — `EditPlanList::setWorkspaceRoot` is synced from `setWorkspaceContext`, so per-row paths render `src/foo.cpp` instead of `/home/.../project/src/foo.cpp`.
* **System prompt closes the loop** — `composerMode=true` is now passed to `AiSystemPrompt::build` / `buildWithProjectContext` whenever the user is on the Composer tab in CodingStrict intent. The existing `composerModeLayer` instructs the model to ALWAYS pass `dry_run: true`, so file writes never bypass the Edit Plan review step.

### Tests

21/21 deterministic tests pass. test_aifix needs a live Ollama.

### Stats

2 files changed (`src/aipanel.cpp` + `src/aipanel.h`), +172 / −23 lines. Bare binary unchanged at **~9 MB stripped** (Composer wiring is pure C++ Qt glue, no new heavy deps).

---

## [0.1.57] — 2026-05-09

**Coding-mode revamp + agentic git tools + multi-cursor + fullscreen AI dock + Windows mojibake fix.**

> Largest release since v0.1.55. v0.1.56 was prepared but never released — its content (Windows mojibake fix, multi-cursor scaffolding, fullscreen AI dock, banner / chat-input / llama.cpp polish) is folded into v0.1.57.

### Added — Coding mode revamp (Cursor-style Composer)

* **Composer tab** — separate scrollback + input from the regular Chat tab; appears when Coding Mode is on. Top of the AI dock now shows `[ Chat | Composer ]` tabs.
* **Edit Plan list** — every file the model wants to change in this turn surfaces as a panel of unified-diff cards with **per-hunk Accept / Reject checkboxes**. Bottom action bar: *Apply All* / *Apply Selected* / *Reject All*. New `EditPlanList` and `DiffView` widgets in `src/edit_plan.cpp/h` and `src/diff_view.cpp/h`.
* **`dry_run:true` system layer for Composer** — the model's `write_file` and `apply_diff` calls return proposed-edit payloads instead of touching disk; the agent loop routes them to the Edit Plan instead of the live filesystem.
* **Auto-fullscreen on Coding** — toggling Coding Mode expands the AI dock to fill the window; toggling back to Chat / Data restores the previous splitter width.
* **Coding-mode welcome card** — branch name · ahead/behind upstream · modified file count + quick-action buttons. Renders only when a workspace is open.
* **`@file` mention picker** — typing `@` in the chat input opens a fuzzy-matched workspace files popup. Selected files are prepended to the prompt as real content (not paths).
* **Ctrl+I inline edit** — select code in the editor, press Ctrl+I, type the change in plain English. AI returns the replacement with a side-by-side diff preview; Apply replaces the selection. New `InlineEditDialog` in `src/inlineedit.cpp/h`.

### Added — Agentic git tools (read-only)

Five new tools wired into the agentic loop, **read-only by design** (no writes, no resets, no force-push paths):

* `git_status`
* `git_diff`
* `git_log`
* `git_branch_list`
* `git_show`

Implemented as a `GitTools` namespace (`src/git_tools.cpp/h`) with `QProcess` + 5 s timeout per call, hardcoded verb argv, path-safety on cwd, and `git_show` commit-arg sanitization to refuse anything that isn't a 4–40-char hex SHA. The model can answer "what's my git status?" / "show me the diff on branch foo" by calling these autonomously.

### Added — Multi-cursor editing

* **Alt+drag** for column-select rectangles
* **Ctrl+click** to add a cursor at any caret position
* Type once → same edit lands at every selection simultaneously
* Esc collapses to a single caret

Wired through QScintilla: `SCI_SETMULTIPLESELECTION`, `SCI_SETADDITIONALSELECTIONTYPING`, `SCI_SETMULTIPASTE = SC_MULTIPASTE_EACH`, `SCI_SETRECTANGULARSELECTIONMODIFIER = SCMOD_ALT`, `SCI_SETADDITIONALSELALPHA = 90`.

### Added — Mode-aware model dropdown coloring

The model dropdown now colors entries by capability per active mode: in Coding mode, models without tool-calling render in amber (`#E67E22`) with a hover tooltip; in Data mode, models that lack the recommended Data-Analyst capability surface render amber the same way. Tool-capable / Data-capable models stay accented in green.

### Fixed — Windows mojibake (every emoji and special char)

Every emoji in the UI was rendering as garbage on Windows: 📊 → `ðŸ"š`, 🔒 → `ðŸ""`, 📌 → `ðŸ"Œ`, … → `â€¦`, ≈ → `â‰ˆ`, · → `Â·`. Root cause: MSVC reads C++ source as the system code page (Windows-1252 on en-US) by default. **Fix:** `add_compile_options(/utf-8)` for MSVC in CMakeLists. Linux + macOS were unaffected.

### Fixed — UI polish from v0.1.56 prep

* **Chat input auto-grows** for multi-line messages (40 px → 140 px max), driven by document height (was using the buggy `blockCount()`). Auto-collapses to 40 px after Send.
* **llama.cpp dropdown** — when llama-server isn't running and no GGUF is loaded, the curated 12-model catalog now reads as suggestions to download: disabled header item `— llama-server not running · pick one to download —` at the top, every catalog row prefixed with `↓ `.
* **Banner truncation** — Data Mode capability banner moved to its own row + `setHeightForWidth(true)` + `QSizePolicy::Ignored` horizontal so the panel resizes without clipping when the dock is narrow.
* **llama.cpp install probe** — distinguishes "installed but not running" from "not installed" via `QStandardPaths::findExecutable`, so the status hint is actionable.

### Fixed — Crash hardening

Null-pointer guards, network timeouts, and structured error surfacing across `aipanel.cpp`, `ollama.cpp`, and `ai_tools.cpp`. Backend disappears mid-stream? Cloud key revoked? Tool returns malformed JSON? The dock shows a clean error and stays alive — no crash, no white screen, no lost session history. ~100 hardening annotations marked `// hardening:`.

### Tests

24 → 25 test files (added `test_edit_plan.cpp`). New cases cover dry-run write_file/apply_diff, all 5 git tools' success + error paths, EditPlan model add/remove/select, DiffView rendering for empty / single-line / multi-hunk diffs.

### Stats

24 commits since v0.1.55, 28 files changed, +4,390 / −244 lines. Bare binary **~9 MB stripped** (8.93 MB Linux x64) — basically flat from v0.1.55. New widget code is C++ Qt and compiles tight.

---

## [0.1.55] — 2026-05-09

**DuckDB engine, Azure OpenAI, Ollama Cloud, 80+ language lexers, privacy toggle, credential scrubber.**

### Added — Cloud AI

* 4 cloud backends with per-provider key slots (no cross-provider bleed): **OpenRouter**, **OpenAI**, **Ollama Cloud**, **Azure OpenAI**.
* New AI Settings dialog with Test/Save/Forget per provider.
* Searchable model dropdown — type `xai`/`grok`, `claude`, `gpt`, `kimi`, `gemini` to surface the right group.
* Ollama `/api/show` capability probe — new tool-trained models work without a Notepatra release.
* OpenRouter `reasoning` parameter routing — Think checkbox now actually works for Claude / o-series / Gemini.

### Added — DuckDB native engine for Data mode

`libduckdb-1.1.3` linked dynamically (RAII C wrapper, structurally leak-proof, streaming row callback, schema introspection, httpfs/S3/Parquet/CSV/JSON view registration). New `DUCKDB` driver in DB Connections panel.

### Added — Database Tree dialog (Browse Schemas...)

Connection → schemas → tables → columns, lazy-loaded, right-click "Send schema to AI" / "Sample 10 rows" / "Copy SELECT *".

### Added — 32 dedicated language lexers (47 → 80+)

Dart · Solidity · Zig · Vala · Hack · Julia · R · Protobuf · F# · HCL/Terraform · Thrift · GraphQL · GDScript · Nim · Cython · Mojo · Crystal · Elixir · Scala · Groovy · Apex · Jinja · Liquid · Twig · Dockerfile · Fish · Nushell · TOML · DotEnv · Gitignore · JSON5 · BibTeX. Each keyword table verified against the official spec by parallel research agents. Comment toggling (Ctrl+Q / Ctrl+Shift+Q) wired for every new language.

### Added — Privacy

* **Credential scrubber** catches 14 vendor patterns (OpenRouter / Anthropic / OpenAI / GitHub / GitLab / AWS / Slack / Stripe / SendGrid / Google / JWT / PEM / generic key=value) before any text leaves the machine.
* New 🔒 **Share file with AI** toggle (default OFF, Coding mode only) — Chat / Data modes never see file content.
* Welcome page emoji fallback chain — Linux tofu boxes (□) for icons replaced with real glyphs.

### Added — Multi-file analyst context

`.notepatra/data-analyst/` directory loader (instructions / data-dictionary / business-rules / KPIs / sample-queries).

### Tests

21/21 pass — added `test_credscrub` (14 vendor patterns) + `test_duckdb` (streaming + RAII + schema).

### Binary size

**~9 MB** Linux x64 stripped (basically flat from v0.1.54 — DuckDB is a separate `.so` users install once).

---

## [0.1.54] — 2026-05-08

**Backend dropdown clean-up + AI panel wiring fixes + Search icon polish.**

### Removed — three rarely-used backend dropdown entries

* **`Custom`** — promised free-form OpenAI-compat URLs but offered nowhere
  in the AI panel chrome to type the URL, so picking it was a no-op.
  Power users running vLLM / KoboldCpp / text-generation-webui /
  llamafile on a non-standard port can still reach those backends by
  picking `llama.cpp` and setting `aiBaseUrl` via Settings → Preferences
  → AI.
* **`LM Studio`** and **`Jan`** — both are GUI Electron apps that just
  wrap llama.cpp's HTTP server. Ollama covers the easy local case and
  llama.cpp covers the power-user case; the curated catalog of 12 GGUF
  models in the model dropdown means users don't need a separate "GUI
  catalog" app. Removing these reduces dropdown noise + maintenance
  burden when LM Studio / Jan rev their port or API.

The dropdown is now exactly **4 entries**: Ollama / llama.cpp (GGUF) /
OpenRouter (cloud) / OpenAI.

### Fixed — Ollama not re-detected after switching back from cloud

Pre-fix, the backend-change handler did `if (!cfg.aiBaseUrl.isEmpty())
m_ollama->setBaseUrl(...)`, so switching cloud → Ollama (where
`aiBaseUrl` is cleared) skipped the call and `m_ollama` kept pointing at
the cloud URL. The `/api/tags` probe then went to the wrong host and
returned no models, leaving the dropdown stuck on "(Ollama offline)".
The fix: always call `setBaseUrl` with the explicit URL OR the backend's
documented default (`localhost:11434` for Ollama, `localhost:8080` for
llama.cpp).

### Fixed — model dropdown disabled for backends that don't need a probe

`OllamaClient::modelsError` previously cleared and disabled the combo
unconditionally, killing the curated catalog logic added in v0.1.53.
Now dispatched by backend: `llama.cpp` / OpenRouter / OpenAI keep their
catalog visible (with an actionable status hint) even when the live
probe fails.

### Changed — Data Analyst banner uses family names instead of version pins

Pre-fix the banner read "*Try Claude Sonnet 4.5 / GPT-5 / Gemini 2.5
Pro*" — names that go stale every couple of months as new model versions
land. Now it reads "*Try a strong local code model (Qwen-Coder /
DeepSeek-Coder / Llama 7B+) or a frontier cloud model (Claude / GPT /
Gemini)*". Family names stay accurate for years.

`AiTools::suggestedModelsForDataAnalysis()` updated the same way.

### Changed — Banner colours theme-aware

Old: hard-coded brown background (`#553B19`) + cream text (`#FFD49A`) —
fine on Dark, muddy/illegible on Light. New: theme-reactive — Light
gets cream `#FFF1D6` bg + dark amber `#7A4A0E` text + soft border;
Dark gets brown bg + cream text. Both highly readable.

### Fixed — Project Search toolbar icon's lens edge anti-aliased into the rounded corner at 150 % DPI

The magnifying-glass lens used `center = 0.40 × width`, `radius =
0.28 × width`, putting its top-left stroke pixel at logical
`(3.6, 3.6)` — only `0.36 px` inside the rounded square's corner curve.
At 150 % DPI antialiasing smeared the corner curve and the lens stroke
into the same physical pixel and it read as "lens clipped at top". Bumped
to `center = 0.44`, `radius = 0.25` — top-left stroke pixel now sits
`2.0 logical px` inside the corner, well clear of the curve at every DPI.

### Added — `OllamaClient::modelsListedRich(QJsonArray)` signal

For OpenAI-compat backends (OpenRouter / OpenAI), `listModels()` now
also emits the raw `data` array from `/v1/models`, carrying pricing,
context length, and provider metadata. Ground-work for the upcoming
v0.1.55 live model picker UX (grouped by provider, price column,
24 h disk cache).

### Tests

C++ 19 / 19 + Rust 119 / 119 still pass. Build clean.

---

## [0.1.53] — 2026-05-08

**Curated model lists per backend + Data Analyst welcome card.**

### Added — curated model lists

The model dropdown previously showed whatever the live `/v1/models` endpoint
returned: useful for Ollama (your pulled models) but useless for OpenRouter
(100+ unsorted models) or for `llama.cpp` (just the loaded one). Now each
backend gets a curated catalog when relevant:

* **`llama.cpp` backend**: 12 popular GGUF models (Qwen2.5-Coder 1.5B / 7B /
  14B, Qwen2.5 7B, Llama 3.2 3B / 3.1 8B, Phi-4 14B, Gemma 2 2B / 9B,
  Mistral 7B v0.3, DeepSeek-Coder-V2-Lite, StarCoder2 3B). Each entry's
  tooltip carries the HuggingFace direct-download URL. The currently-loaded
  model (if `llama-server` is running) appears at the top with a `●`
  marker; the catalog follows below as recommended picks.
* **OpenRouter backend**: 13 cross-provider picks — Claude Sonnet 4.5 / Opus
  4.5 / Haiku 4.5, GPT-5 / GPT-5 mini / GPT-4o / o1-mini, Gemini 2.5 Pro /
  Flash, DeepSeek R1, Llama 3.3 70B, Qwen2.5-Coder 32B, Mistral Large.
  Tooltip shows price per million tokens where known. Live `/v1/models`
  output is appended below.
* **OpenAI direct backend**: 6 official models — GPT-5 / GPT-5 mini /
  GPT-4o / GPT-4o mini / o1 / o1-mini.
* **LM Studio + Jan**: unchanged from before — show whatever the local
  server is serving via `/v1/models`. Each app has its own download UI;
  Notepatra doesn't duplicate it.

### Added — Data Analyst welcome card (`AIPanel`)

When the user toggles into Data Analyst mode on a fresh chat, a styled
orange card now appears at the top of the chat area showing:

* **Title**: "📊  Data Analyst Mode"
* **One-paragraph explainer**
* **Three clickable example prompts** (chips) — clicking fills the input
  with the example
* **Connection status** — number of saved DB connections + a "Manage
  Connections…" button that opens the CRUD dialog
* **Model capability indicator** — "✓ capable for Data mode" (green) or
  "⚠ too small for multi-table SQL" (orange) with a recommended fix
  (`ollama pull qwen2.5-coder:14b` for local users, or a frontier cloud
  model)
* **Hide button** — sticky via `Config::aiHideDataWelcome`

The card removes itself once the chat has any content (one prompt sent)
and re-appears if the user clicks Reset to clear the chat.

### Fixed — capability banner now mentions a local fix

Pre-fix, the orange "model too small" banner only suggested cloud models
("Try Claude Sonnet / GPT-5 / Gemini 2.5 Pro"), making local-Ollama users
think they had to pay for a cloud API. New banner: "Try
`ollama pull qwen2.5-coder:14b` (~9 GB) or a cloud model
(Claude Sonnet 4.5 / GPT-5 / Gemini 2.5)". One tight line that fits
alongside the welcome card.

### Tests

C++ 19 / 19 + Rust 119 / 119 still pass. Build clean, no warnings.

---

## [0.1.52] — 2026-05-08

**Toolbar icon HiDPI rendering + Project Search button visibility.**

### Fixed — toolbar icons stayed pixelated at 150 % DPI

v0.1.50's `Qt::AA_UseHighDpiPixmaps` was the right global flag, but
`makeFeatureIcon()` was still rasterizing each toolbar icon (Search /
AI / Terminal / Compare / JSON / HTML / SQL / Brackets / REST / Git)
into a fixed `QPixmap(32, 32)`. On a 150 % display Qt then bilinear-
scaled the 32-px pixmap to ~48 device px → blurry. The fix:

* Multiply backing-store size by `qApp->devicePixelRatio()` so the
  pixmap holds enough pixels for the actual display density.
* Tag the pixmap with `setDevicePixelRatio(dpr)` so Qt treats it as
  logical 32×32 (no second scale on draw).
* `painter.scale(dpr, dpr)` so every `drawXxxFeatureGlyph()` helper's
  "32" still means "32 logical px"; the rounded-rect, gradient, and
  glyph render at sub-pixel precision into the high-density backing
  store.

Net effect: at 100 % the icon looks identical to before; at 125 % /
150 % / 175 % / 200 % it now stays sharp. **Buttons are not affected**
— all of v0.1.49's per-button minimum-width fixes are preserved, and
v0.1.50's `AA_EnableHighDpiScaling` + `PassThrough` policy still apply.

### Fixed — Project Search Cancel + Clear history button labels invisible

User reported the labels were nearly invisible on every theme. Cause:
the previous styling used `p.textPrimary` for enabled state (dark grey
on Light, light grey on Dark) and `#AAA` for disabled. On Light theme,
`#AAA` on a beige background read as "blank rectangle". Both buttons
now use a strong orange (`#E67E22`) with bold weight on every theme
state — clearly visible on Light, Dark, and Monokai. Hover brightens
to `#FFA94D`; disabled dims to `#C97B3F` (still visible).

### Tests

C++ 19 / 19 + Rust 119 / 119 still pass. Build clean.

---

## [0.1.50] — 2026-05-08

**HiDPI / fractional-zoom support — fixes Windows 125 % / 150 % / 175 %.**

User reported Bracket Tools / HTML Tools / SQL Tools button labels were
still being cut on Windows even after v0.1.49's per-button minimum-width
fix. Root cause: Notepatra had **no Qt application attributes set for
HiDPI scaling at all**. Qt 5.15's default scale-factor rounding policy
is `Round`, so on Windows at 150 % display zoom the app actually rendered
at **200 %** — every button, font, and icon was 33 % wider than the
layout was sized for. At 125 % it rendered at 100 % (everything tiny).
At 175 % it rendered at 200 % (same as 150 %).

### Fixed — three Qt attributes set BEFORE QApplication construction

```cpp
QGuiApplication::setHighDpiScaleFactorRoundingPolicy(
    Qt::HighDpiScaleFactorRoundingPolicy::PassThrough);
QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling, true);
QCoreApplication::setAttribute(Qt::AA_UseHighDpiPixmaps, true);
```

* **`AA_EnableHighDpiScaling`** opts the app into Qt's logical-pixel
  coordinate system. `setFixedHeight(26)` now means "26 logical px";
  Qt translates to device pixels based on each monitor's DPI.
* **`HighDpiScaleFactorRoundingPolicy::PassThrough`** uses the OS scale
  factor exactly (1.25, 1.5, 1.75 …) instead of rounding to integers.
* **`AA_UseHighDpiPixmaps`** opts into @2x bitmap variants for QIcon /
  QPixmap so toolbar icons + the leaf-circuit logo stay crisp on
  Retina / 200 % displays.

### Side-effect for Linux + macOS

Linux distros that report fractional fontconfig DPI (typically 1.25 ×
on a 1080p screen with `Xft.dpi: 120`) also get exact-DPI rendering
instead of rounded-to-100 %. macOS Retina was already handled by Qt's
default macOS path; nothing changes there.

### Tests

C++ 19 / 19 + Rust 119 / 119 still pass. Build clean.

---

## [0.1.49] — 2026-05-08

**Windows button-truncation fixes + Compact SQL formatter.**

### Fixed — button labels truncated on Windows

User reported multi-word button labels (`Format (2 spaces)`, `Generate Docs`,
`Add Comments`, `Write Tests`, `Insert at Cursor`, `Replace Selection`, …)
got cut off with `…` on Windows. Cause: Segoe UI (Windows default) is
~20% wider than DejaVu Sans Mono (Linux default) for the same point size,
and these buttons had `setFixedHeight(N)` but no minimum width, so layout
squeeze on narrow rows truncated the text. Fix: every relevant button now
calls `setMinimumWidth(fontMetrics().horizontalAdvance(text) + 22..28)` so
the natural label width + a safety margin is always honoured. Linux/macOS
unchanged because the natural width was already wide enough.

Touched:
- `FormatterPanel::addButton` (covers JSON / HTML / Bracket Tools' Format,
  Minify, Fix+Format, Check, Auto-Fix buttons)
- `FormatterPanel`'s built-in `Show Diff` and `Copy Output` buttons
- AI panel quick-action rows: Explain · Find Bugs · Refactor · Write Tests
  · Add Comments · Generate Docs · Optimize · Translate · Fix JSON · Fix
  HTML · Fix SQL · Insert at Cursor · Replace Selection · Copy
- SQL Formatter panel: Format · Compact · AI Fix (Ollama) · Copy Output

### Added — SQL Formatter "Compact" button

A second button next to "Format" emits a one-line-where-possible rendering
of the same parsed AST. Short queries stay on one line; long queries
break only at major clause boundaries (`SELECT` / `FROM` / `WHERE` /
`GROUP BY` / `ORDER BY` / `RETURNING`). Same dialect coverage as Format
(T-SQL, PostgreSQL, MySQL, SQLite, Oracle, ANSI). New Rust public fn
`format_sql_compact` + new FFI `npc_format_sql_compact` + new C++ wrapper
`RustCore::formatSqlCompact`. 4 new Rust unit tests verify: short SELECT
stays single line, long SELECT breaks at clauses, PostgreSQL UPSERT
round-trips, T-SQL `TOP` is preserved.

### Tests

- Rust unit tests: **119 / 119 pass** (was 115; 4 new for compact SQL).
- C++ tests: **19 / 19 pass**.

---

## [0.1.48] — 2026-05-08

**AI Assistant UX overhaul + JSON / HTML / Bracket / SQL hardening pass.**

### Changed — AI Assistant panel

- 🎛️ **3-way mode segmented selector replaces the cluttered checkbox row.**
  The top toolbar was previously seven controls jammed into one line
  (`Ollama ▾ · model ▾ · ↻ · ☐ Coding · ☐ Data · ☐ Think · Reset`).
  Now split cleanly into two rows: model selection on top, mode picker
  `[ Chat | Coding | Data ]` plus `Think` checkbox below. Chat is the
  explicit default ("no flag" used to be implicit and unlabeled).
- 📐 **AI dock opens at ~50% of window width by default.** Previously it
  opened narrow and the user had to drag the splitter every session.
  First-toggle-per-session sizing; manual drag is respected after.
- 🐛 **Fixed two dead-code `connect()` calls** in the AI panel constructor:
  `connect(m_dataMode, …)` and `connect(m_manageConnsBtn, …)` were both
  wired BEFORE their widgets were constructed (they were `nullptr`
  pointers), so toggling the Data checkbox or clicking "Manage
  Connections…" went through fallback paths instead of the proper
  handlers. Reordered so the connects fire correctly.
- 🪟 **Coding Mode now actually opens the file explorer.** When the AI
  dock had been sized to 50/50, the splitter slot for the explorer was 0,
  so `setVisible(true)` produced a zero-width strip. Re-allocates 220 px
  from the editor tabs when Coding Mode is engaged.

### Changed — JSON / HTML / Bracket Tools (AI Fix prompt parity)

- 🛡️ **HTML Tools and Bracket Tools AI Fix prompts brought up to JSON
  Tools' strict "minimal change" framework.** User reported the AI was
  occasionally adding new tags/fields/code statements when fixing
  format. New prompts use the same numbered-rules pattern JSON has:
  "PRESERVE all content", "Do NOT add new tags", "Do NOT 'improve'
  the code", explicit Gemma/Phi-aware rules-in-user-prompt.
- ✨ **HTML Tools + Bracket Tools now have full output cleanup pipeline
  parity with JSON:** strip `<think>` blocks, strip ``` fences, strip
  prose prefixes, empty-response fallback with raw-response display.
- 📊 **HTML Tools + Bracket Tools now wire Show Diff, recordFix,
  logAction, and a Show-thinking checkbox** — all the JSON Tools UX
  features that were missing.

### Fixed — Rust core hardening (rust-core/)

- 🐛 **SQL T-SQL `TOP N` clause was silently dropped during formatting.**
  The AST `Select.top` field wasn't read by the writer, so
  `SELECT TOP 10 * FROM t` formatted to `SELECT * FROM t`. Real bug,
  fixed.
- ⚡ **Bracket fixer no longer O(n²) on big inputs.** `result.insert(0, …)`
  per missing opener used to allocate + copy the whole string each
  call. Now we allocate once with the right capacity and prepend in
  O(n).
- 🔒 **Bracket string-state tracking now uses separate single/double
  quote state.** Previously a single `in_string` flag was shared, so
  apostrophes inside double-quoted strings (`"don't"`) and quoted
  literals adjacent to other quotes mis-toggled the flag and corrupted
  the bracket count.
- 🔒 **Bracket backslash-escape detection now counts consecutive
  backslashes** (odd = escape next, even = literal). Previously
  `"a\\"` was parsed as an unclosed string because the closing quote
  was treated as escaped.
- 🛡️ **All three formatters (JSON, HTML, Bracket, SQL) hard-cap input at
  50 MB** with a graceful safe-marker return — was unbounded before.
- 🛡️ **JSON regexes now compile once via `OnceLock`** with safe
  `.ok()` fallback (skip pass instead of panic if a regex ever fails
  to compile across the C ABI boundary).
- 🛡️ **JSON `pretty_print` no longer panics on serialization error** —
  falls back to manual pretty-print so the user always gets output.

### Tests

- 16 new Rust unit tests in `rust-core` covering: empty input, already-
  valid passthrough, missing close brace, trailing comma, unquoted key,
  deeply nested 1000-level structure, oversize-input safe marker,
  mixed quotes in string values, garbage no-crash, T-SQL TOP, T-SQL
  bracketed identifiers, PostgreSQL `::cast`, PostgreSQL LATERAL,
  multi-CTE WITH, idempotent SQL formatting, huge-bracket-run linear
  performance, escaped-quote string handling.
- All 19 existing C++ tests still pass.

---

## [0.1.47] — 2026-05-08

**Icon refresh.** User reported the Notepatra taskbar icon looked
visibly smaller than other apps' icons. The artwork was correct but
the leaf+circuit graphic only filled ~60% of the canvas, leaving lots
of dark padding around it — at small taskbar sizes (16×16, 24×24) the
leaf shrunk to a thumbnail and the icon read as "small black square".

### Changed

- 🎨 **All icons regenerated with the leaf scaled up ~22% within the
  rounded-square frame.** The leaf now fills ~85% of the canvas, so
  the icon reads larger at every taskbar / dock / file-manager size.
- All standard PNG sizes regenerated from the new 1024px master:
  16, 24, 32, 48, 64, 128, 256, 512, 1024 + the unsuffixed
  `notepatra.png` used as the Linux desktop icon.
- Windows `.ico` rebuilt with the 7 standard embedded sizes (16, 24,
  32, 48, 64, 128, 256).
- macOS `.icns` regenerated from the new master so the Dock + Finder
  + Mission Control icons all pick up the change.

---

## [0.1.46] — 2026-05-08

**Hotfix on top of v0.1.45.** Two issues: stacking didn't actually
work for the most-common Find All path, and the new ✕ close button
floated awkwardly on an empty SearchResultsPanel even before any
search had been run.

### Fixed

- 🔍 **`doFindAllCurrent` no longer calls `sr->clear()`**. v0.1.45 added
  the new `beginSession()` call but left a stale `sr->clear()` line
  immediately above it, so every Find All in Current wiped the panel's
  entire session history right before adding the new session. Symptom:
  stacking never visible, previous searches always gone. Removed.
- ❌ **Close ✕ on the SearchResultsPanel is now hidden until at least
  one session exists.** Pre-fix the ✕ floated at the right edge of an
  empty panel header even before any search had been run, looking like
  leftover UI noise. Now: panel starts with the ✕ hidden; the first
  `beginSession` call shows it; an explicit `clear()` hides it again.
- All three Find paths now have consistent behaviour: each search
  creates a new session at the top of the tree; previous sessions
  collapse; capped at 10 with oldest pruned.

---

## [0.1.45] — 2026-05-08

**Hotfix on top of v0.1.44.** v0.1.44 added a close button + stacked
search history to `ProjectSearch` (the tab opened with Ctrl+Shift+G), but
Find in Files (Ctrl+Shift+F) populates a different widget — the
bottom-docked `SearchResultsPanel` — which still had no close button and
still wiped its history on every search. The right-click comment menu
also lacked explicit Comment / Uncomment items separate from the toggles.
Both fixed.

### Fixed

- 🔍 **`SearchResultsPanel` (the bottom-docked Find-in-Files panel) now
  has the same red ✕ close button + Notepad++-style stacked history**
  that `ProjectSearch` got in v0.1.44. Each Find All / Find All in All
  Open Documents call becomes a new top-level **session** row
  (`🔎 Search "needle" — N hit(s) in M file(s) · HH:MM:SS`); previous
  sessions auto-collapse, capped at 10. Pressing the red ✕ hides the
  panel without losing the history. Was wired through the wrong widget
  in v0.1.44 — fixed.
- 💬 **Explicit Comment / Uncomment menu items, Notepad++-style.** The
  v0.1.44 right-click menu only had Toggle Line / Toggle Block; users
  who wanted a one-direction action ("just uncomment this") had to know
  the toggle would do the right thing. Now each kind has both a Toggle
  and explicit Comment-only / Uncomment-only items:
  - `Toggle Line Comment` (Ctrl+/, Ctrl+Q) — toggles state
  - `Toggle Block Comment` (Ctrl+Shift+Q) — toggles state
  - `Comment Line` (Ctrl+K) — always inserts the line marker
  - `Uncomment Line` (Ctrl+Shift+K) — always strips the line marker
  - `Comment Block` — always wraps in the block markers
  - `Uncomment Block` — always strips the block markers
  Ctrl+K / Ctrl+Shift+K match Notepad++'s defaults. All six items are
  in the right-click context menu AND the Edit → Comment/Uncomment
  submenu. Disabled greyed-out for languages without that kind of
  comment (Plain Text, Diff, etc.).

### Internals

- `src/searchresults.{h,cpp}` — header redesigned as a row with title +
  red ✕ close button. New `closeRequested` signal. New `beginSession`
  method opens a top-level session item; `setHeader` now updates the
  active session's label with totals; `addFileSection` /
  `addResultLine` add under the current session. Stacked sessions
  capped at 10; oldest pruned when over.
- `src/findreplace.cpp` — single-file Find All and multi-file Find All
  in All Open Documents both call `beginSession(needle)` first, then
  `setHeader` for the final label. The legacy `clear()` call is gone
  from the multi-file path.
- `src/mainwindow.cpp` — wires `SearchResultsPanel::closeRequested`
  → `setVisible(false)`; adds Comment Line / Uncomment Line / Comment
  Block / Uncomment Block actions to the Edit → Comment/Uncomment
  submenu with NPP-default shortcuts.
- `src/editor.{h,cpp}` — new `commentLine` / `uncommentLine` /
  `commentBlock` / `uncommentBlock` methods (one-direction, idempotent).
  Refactor: shared `commentSyntaxFor()` lookup. `uncommentLine` only
  strips when the comment marker is the FIRST non-whitespace token, so
  it doesn't mangle inline `--` in SQL expressions.
- Right-click context menu in the editor now has 6 comment-related
  items grouped after the standard Cut / Copy / Paste / Select All.

---

## [0.1.44] — 2026-05-07

**Project Search UX + language-aware comment toggling.** Three Notepad++-style
quality-of-life upgrades the editor was missing:

### Added — Project Search

- **Close button (red ✕) on the search panel header** — sits at the far right of
  the title row, theme-independent (Windows-canonical close-button red `#E81123`
  at rest, white-on-red on hover). Emits `ProjectSearch::closeRequested`; the
  host removes the panel's tab. Replaces the previous "no way to dismiss the
  panel" UX where users had to right-click the tab.
- **Stackable, collapsible search history** — pressing Search no longer wipes
  the prior results. Each search now becomes a top-level **session row** in the
  results tree with the query, flags, folder, hit count, and timestamp:
  `🔎  "pwd"  Aa W .* — 5 hits in 1 file · 12:34:07 · /path`. Files of that
  search are children; matches are grandchildren. Previous sessions auto-collapse
  so the new one stands out. Capped at **10 sessions**; oldest pruned.
- **Clear history button** in the action row wipes every stacked session in one
  click. Disabled when the tree is empty.

### Added — Editor

- **Right-click `Toggle Line Comment` and `Toggle Block Comment`** in the editor
  context menu, **enabled only when the language is recognized** (no more
  "comment everything as `#`" no matter the file type — the pre-v0.1.44
  behaviour silently mangled Markdown by prepending `#`, turning paragraphs
  into headings).
- **Language-aware comment syntax** via the new public static helper
  `Editor::commentSyntaxFor(lang) → {line, blockOpen, blockClose}` — single
  source of truth so the right-click menu, the menu-bar Comment/Uncomment
  submenu, and the keyboard shortcuts all agree.
  - **Line comment** support: Python · Bash · YAML · Ruby · Perl · PowerShell ·
    TCL · CMake · Makefile · Properties (`#`) · C/C++/C#/Java/JS/TS/D/Rust/Go/
    Swift/Kotlin/Verilog/POV (`//`) · SQL/VHDL/Lua (`--`) · ASM/NASM/MASM/IDL/
    Spice (`;`) · TeX/PostScript/Matlab/Octave (`%`) · Fortran (`!`) ·
    CoffeeScript (`#`) · Batch (`REM `).
  - **Block comment** support: C-family + CSS + Pascal (`/* */`) · HTML/XML/
    Markdown (`<!-- -->`) · PowerShell (`<# #>`) · Lua (`--[[ ]]`) ·
    Matlab/Octave (`%{ %}`) · CoffeeScript (`### ###`) · Ruby (`=begin =end`).
  - Plain text and unknown extensions return empty strings → menu items show
    "(no syntax for X)" and are disabled.
- **`Editor::toggleBlockComment()`** — wraps the selection (or current line) in
  the language's block markers; if already wrapped, strips them. Atomic round
  trip: wrap then unwrap returns the original text.
- **Notepad++ shortcuts**: `Ctrl+Q` for line comment (in addition to the
  pre-existing `Ctrl+/`), `Ctrl+Shift+Q` for block comment.

### Internals

- `src/editor.{h,cpp}` — new `CommentSyntax` struct + `commentSyntaxFor()`
  static helper, `toggleBlockComment()` method, `contextMenuEvent()` override
  that builds Cut/Copy/Paste/Select All + the two new comment toggles. Refactor
  removes the inline `name.contains("CPP")` ladder from `toggleComment()` —
  every language now flows through one canonical map.
- `src/projectsearch.{h,cpp}` — new `closeRequested` signal, `m_currentSession`
  pointer + `m_sessions` history list + `m_perSessionFiles` per-session
  file-row index. `startSearch()` no longer calls `m_results->clear()`.
- `src/mainwindow.cpp` — wires `ProjectSearch::closeRequested` → tab removal;
  binds `Ctrl+Q` (in addition to `Ctrl+/`) and `Ctrl+Shift+Q` to the menu-bar
  Comment/Uncomment submenu.
- `test_options_actually_work.cpp` — +25 assertions covering
  `commentSyntaxFor()` output for Python, JS, C++, SQL, Lua, HTML, Markdown,
  PowerShell, Bash, Batch, Plain Text, and an unknown language.

---

## [0.1.43] — 2026-04-30

**Data Analyst Mode** — the AI assistant gains a real data-analyst capability: query CSVs and saved database connections, generate inline charts, and read project-level instructions automatically. Fully native — Qt SQL + QtCharts, no Python sandbox, no external chart service. Toggle is mutually exclusive with Coding Mode so the panel stays focused.

### Added — Data Analyst Mode

- 📊 **`Data` toggle** in the AI panel header alongside Coding Mode. When on, the header band switches to an accent-orange "AI · 📊 DATA" so it's unmistakable which mode is active. State persists across launches via `Config::aiDataMode`.
- 🗂 **Database connection manager** (`Manage Connections…` button, visible only when Data Mode is on). Add / edit / test / delete connections; each record stores driver (QSQLITE / QPSQL / QMYSQL / QODBC), host, port, database, username, password, options. Saved at `~/.config/notepatra/db-connections.json`. Passwords are obscured at rest (XOR + base64) — **NOT real encryption**; documented honestly. Use OS keychain / `.pgpass` for production secrets.
- 🛠 **Two new agentic tools** wired into the agent loop:
  - `query_sql(connection_name, sql, max_rows?, confirm?)` — runs SQL against a saved connection. SELECT / WITH / EXPLAIN / PRAGMA / SHOW / DESCRIBE allowed by default; mutations (INSERT / UPDATE / DELETE / DDL) require `confirm:true` after explicit user approval. Caps results at 500 rows.
  - `csv_query(file_path, sql, max_rows?, max_load_rows?)` — loads a workspace CSV into in-memory SQLite (table name `csv`, column names match the header), runs the SQL, returns rows. The model can ask `SELECT category, SUM(revenue) FROM csv GROUP BY category` instead of scanning a 50 MB file as text.
- 📈 **Inline chart rendering** via QtCharts. The model emits a fenced `​```chart` block:
  ```
  {"type":"bar","title":"Revenue by quarter","x":"quarter","y":"revenue",
   "data":[{"quarter":"Q1","revenue":1200},{"quarter":"Q2","revenue":1850}]}
  ```
  Notepatra parses each one and embeds a real `QChartView` (interactive, theme-aware) under the assistant's prose. Supported types: `line`, `bar`, `pie`, `scatter`. Malformed JSON falls back to displaying the spec as a code block — nothing breaks.
- 🧠 **Smart CSV preview** — when a CSV is attached AND Data Mode is on, the preview the model sees is a structured digest: detected delimiter, header inference, per-column type (Integer / Real / Boolean / Date / DateTime / Text), null counts, min/max ranges, and N head + N tail rows. Capped at 4 KB. The full file stays accessible via `csv_query`.
- 📝 **`.notepatra/data-analyst.md` instruction file** — when present in the workspace, its contents are auto-prepended to the system prompt as a "Project data context" layer. Per-workspace, version-controllable, capped at 8 KB. Lets you tell the model "always join orders to customers on customer_id", "treat NULL in `amount` as 0", or share the schema in plain prose.
- ⚠️ **Model capability gating** — `AiTools::modelCapableOfDataAnalysis` allowlists frontier cloud models (Claude 4.x, GPT-4/5, Gemini 2.x, DeepSeek-V3) and local models ≥7B params from strong families (qwen2.5-coder, llama3.x, mistral-large). When Data Mode is on with a model below the bar, an inline orange banner suggests a few capable alternatives. Mode still works — banner is the heads-up.

### Added — Plumbing
- New `AiSystemPrompt::Intent::DataAnalyst` — separate from Chat / Explain / Transform / CodingStrict. Has its own system-prompt body (data-analyst persona, structured Findings → Method → Suggested follow-ups output, chart-spec emission rules) and its own tool-mode preamble that mentions `csv_query` / `query_sql` instead of file ops.
- `AiSystemPrompt::buildWithProjectContext` and `readDataAnalystInstructions` — composable layers for project-level data context.
- `src/csvanalyst.{h,cpp}` — schema detection (delimiter sniff, header probe, type inference) + preview generation + in-memory SQLite ingestion.
- `src/dbconnections.{h,cpp}` — Record struct, JSON persistence, `runQuery` (SELECT-only by default), driver-availability detection, the connection-manager dialog.
- `src/chartrender.{h,cpp}` — JSON-spec → `QChartView` widget; supports line / bar / pie / scatter with category-aware axes.

### Tests
- New `test_ai_dataanalyst` — ~50 assertions covering Intent classification (data flag wins over action; coding still wins over data), system prompt phrasing, `shouldAttachWorkspace=false` for DataAnalyst, project-context prepend + 8KB cap, instruction-file read, CSV schema (comma + tab, header detection, Integer / Real / Boolean / Date inference), CSV preview byte cap, `looksLikeCsv`, in-memory SQLite ingestion, password obfuscation round-trip, Record JSON round-trip, driver predicates, real SQLite SELECT + DELETE rejection, model capability gating (positive + negative), tool registry, chart spec parsing (bar / pie / malformed JSON).
- 18/18 ctest suites green on Linux baseline.

### Driver availability
SQLite ships with Qt by default — works out of the box on every Notepatra build. PostgreSQL / MySQL / SQL Server require the matching Qt SQL plugin to be installed:
- Debian / Ubuntu: `sudo apt install libqt5sql5-psql libqt5sql5-mysql libqt5sql5-odbc`
- macOS Homebrew: included in `brew install qt@5`
- Windows: install via `aqtinstall` `addons.qtcharts` and SQL plugins; documented in [docs/docs.html](https://notepatra.org/docs.html).
The Manage Connections… dialog reports which drivers are available on your system.

### Files changed
```
NEW:
  src/csvanalyst.{h,cpp}            — CSV schema + preview + SQLite ingest
  src/dbconnections.{h,cpp}         — connection model + dialog + runQuery
  src/chartrender.{h,cpp}           — chart spec → QChartView
  test_ai_dataanalyst.cpp           — pure-logic regression suite
  release_notes/v0.1.43.md          — full release notes

MODIFIED:
  src/ai_systemprompt.{h,cpp}       — Intent::DataAnalyst, buildWithProjectContext,
                                       readDataAnalystInstructions, dataMode flag
                                       on classifyIntent (default false to keep
                                       2-arg call sites compiling)
  src/ai_tools.{h,cpp}              — query_sql + csv_query tools, error kinds
                                       no_connection / non_select / open_failed /
                                       exec_failed; modelCapableOfDataAnalysis +
                                       suggestedModelsForDataAnalysis
  src/aipanel.{h,cpp}               — m_dataMode toggle + Manage Connections… btn
                                       + capability banner; smart CSV preview hook;
                                       inline chart rendering in aiAddAssistantCard
  src/config.h                       — aiDataMode field load/save
  CMakeLists.txt                    — Qt5 Sql + Charts; new sources; test target;
                                       VERSION 0.1.42 → 0.1.43
  .github/workflows/build.yml       — apt: libqt5charts5-dev libqt5sql5-sqlite
                                       Windows: install-qt-action modules: qtcharts
                                       Added test_ai_dataanalyst to all 4 target lists
  CHANGELOG.md                      — [0.1.43] entry
  README.md                         — v0.1.43 row in releases table
  docs/index.html                   — v0.1.43 LATEST card
  docs/docs.html                    — Data Analyst Mode section
```

---

## [0.1.42] — 2026-04-30

User-flagged fix bundle right after v0.1.41 — five small things that
add up to a noticeable polish pass.

### Changed
- ✂️ **Diff only is now the DEFAULT** in Compare. The most common reason to compare two files is "show me what changed", not "show me the whole files." Users who want full files (e.g. for context around a single edit) untick the prominent **Diff only** checkbox in the toolbar — now styled with a green border + bold text so it's immediately obvious you're in filtered mode.
- 🩹 **Edit-toggle auto-disables Diff only.** Clicking **Unlock Editing** in Compare automatically unticks Diff only and recompares in full-files view first, then unlocks the panes. Re-locking re-runs the diff with whatever full-text edits you made. Without this, editing while Diff only was active would have truncated the source files to just the visible (changed) rows.

### Fixed
- 🌙 **Dark-theme Compare toolbar checkboxes.** "Ignore spaces" / "Ignore case" / "Ignore empty lines" / "Diff only" labels were rendering in the default Qt palette colour (black) on the dark toolbar — invisible. Now uses `comparePalette().headerFg` (the same theme-aware foreground colour the editor headers use) and re-applies on theme switch.
- 📏 **Compare toolbar buttons no longer truncate.** Recompare / Unlock Editing / Lock Editing / Close all switched from `setFixedSize` to `setMinimumSize` so the buttons grow to fit their text on platforms where the system font is wider than the previous fixed widths assumed (Windows + Linux were truncating "Recompare" and "Unlock Editing"). Added 12 px padding for visual breathing room.
- 🖱 **AI Assistant dock manual-resize on Windows / macOS.** Removed the `setMaximumWidth(640)` cap on the AI dock host widget. The QSplitter parent still enforces a sane minimum on the editor pane so dragging too far is naturally bounded; users on wide screens can now widen the AI chat past 640 px (which presented as "manual resize doesn't work" on Windows because the splitter handle would refuse to widen the dock further).

### Added
- 🔤 **Broader modern monospace-font default chain** in `src/fonts.h`. The picker now walks: Geist Mono → Berkeley Mono → MonoLisa → Commit Mono → JetBrains Mono → Cascadia Code → IBM Plex Mono → Monaspace Neon → Fira Code → SF Mono → Menlo → Consolas → DejaVu Sans Mono → Liberation Mono → Noto Sans Mono → Cousine — uses the first one installed on the user's system. Override via `Config::fontFamily` in `~/.config/notepatra/config.json` (UI font picker arrives in v0.1.43).

### Tests
- `test_compare_widget` updated for the new Diff-only-default behaviour. Test 4 (changed-row markers) now ticks Diff only OFF first since it asserts on a specific editor line number in the full-files view. Test 7 reworded for the new default + verifies edit-toggle auto-disables Diff only correctly.
- 17/17 ctest suites green on Linux baseline.

### Files changed
```
MODIFIED:
  src/compare.cpp        — Diff only default ON + prominent styling;
                            auto-disable on edit unlock; theme-aware
                            checkbox label colours; buttons grow to fit
  src/compare.h          — (no change vs v0.1.41 — m_diffOnly already
                            declared)
  src/fonts.h            — broadened monospace font default chain
  src/mainwindow.cpp     — removed AI dock setMaximumWidth(640)
  test_compare_widget.cpp— Test 4 + Test 7 updated for new default
  CMakeLists.txt         — VERSION 0.1.41 → 0.1.42
  CHANGELOG.md           — [0.1.42] entry
  README.md              — v0.1.42 row in releases table
  docs/index.html        — v0.1.42 LATEST card; v0.1.41 demoted
```

---

## [0.1.42] — 2026-04-30

The "make every option actually work" release. Audit revealed the Preferences dialog's General / Editing / Margins / Tab Settings / Auto-Completion / New Document tabs were entirely **stub UI** — checkboxes / radios / spinboxes constructed with hardcoded values, never read from `Config`, never written back. There wasn't even an OK/Apply button. v0.1.42 fixes every dead control across the entire app.

### Fixed — every Preferences-dialog control now reads + writes Config (16 stubs)

**General tab**
- "Hide toolbar" → wired to new `Config::hideToolbar`; toggles the actual feature toolbar.
- "Double-click to close tab" → new `Config::doubleClickToCloseTab`.
- "Show close button on each tab" → wired to `Config::tabsClosable`; calls `m_tabs->setTabsClosable()`.
- "Show Welcome tab on startup" → was already in Config but no UI; now exposed.

**Editing tab**
- New **Font picker** (`QFontComboBox` + size spinbox) — finally answers the "where do I change the font?" question. Defaults to monospaced fonts; toggle "Show all fonts" to expand.
- "Anti-aliased (smooth) font rendering" → new `Config::smoothFont`; sets `QFont::PreferAntialias` vs `NoAntialias`.
- Caret width spinbox → `Config::caretWidth` (was hardcoded `setCaretWidth(2)`).
- "Highlight current line" → `Config::highlightCurrentLine` (was hardcoded `setCaretLineVisible(true)`).
- "Word wrap" → `Config::wordWrap` (was loaded but never applied).
- "Auto-indent" → `Config::autoIndent` (was loaded but never applied).
- "Show vertical line at column" + column spinbox → `Config::showEdge` + `Config::edgeColumn` (loaded but `EdgeNone` was hardcoded).

**Margins tab**
- Fold style combo → new `Config::foldStyle` (BoxedTree / CircleTree / Plain / Boxed / Circle / None). Was hardcoded `BoxedTreeFoldStyle`.
- "Display line numbers" → `Config::showLineNumbers` (loaded but never applied).
- "Display bookmark margin" → new `Config::showBookmarkMargin`.
- "Display indent guides" → `Config::showIndentGuides` (loaded but never applied).
- "Display document rulers" → existing `Config::showDocumentRulers`, now exposed in Preferences.
- "Show crosshair overlay" → existing `Config::showCrosshair`, now exposed.

**Tab Settings tab**
- Tab size spinbox → `Config::tabWidth` (was hardcoded `setTabWidth(4)`).
- "Replace tabs with spaces" / "Use tab character" radios — now in a `QButtonGroup`, init from `Config::useTabs`, save on OK.

**Auto-Completion tab**
- "Enable auto-completion" + threshold spinbox → both wired to `Config::autoComplete` / `Config::autoCompleteThreshold` (the dialog never read or wrote them; the values shown were defaults frozen at compile time).

**New Document tab**
- EOL radios (Windows CR LF / Unix LF / Macintosh CR) — now in a `QButtonGroup`, persist new `Config::defaultEol`. Fresh editors apply the chosen EOL via `Editor::applyConfig()`.

**OK / Apply / Cancel buttons** — replaced the previous lone "Close" button (which only saved AI tab fields). Apply pushes Config + emits `settingsApplied()`; OK does the same and closes; Cancel discards.

### Fixed — Encoding menu now actually re-decodes / converts (5 broken items)

- New `Editor::reloadWithEncoding(name)` — re-reads file bytes from disk and decodes through the right `QTextCodec` (UTF-8, UTF-8 BOM, UTF-16 LE / BE, Windows-1252, ISO-8859-1). Pre-v0.1.42 the menu only flipped a label; the bytes were never re-decoded so files with mojibake stayed mojibake.
- New `Editor::convertEncoding(name)` — keeps the in-memory text but changes the save-encoding label so the next `saveFile()` writes bytes in the new encoding (with BOM if requested).
- `Editor::saveFile()` rewritten to actually honour `m_encoding` via `QTextCodec::fromUnicode()` (UTF-16 LE / BE / UTF-8 BOM / Windows-1252 / ISO-8859-1 all produce correct bytes). Pre-v0.1.42 every save wrote UTF-8 regardless of the encoding label.
- Encoding menu split into two submenus:
  - **Reinterpret bytes as** — re-decodes from disk (with confirmation if buffer dirty).
  - **Convert to** — keeps text, changes save format.

### Fixed — View menu checkmarks now sync to active editor (4 broken items)

- "Show All Characters" / "Show Whitespace and TAB" / "Show End of Line" / "Show Indent Guide" / "Word Wrap" — checkmarks now reflect the **actual** state of each option on the active editor. On tab switch, `syncViewMenuToActiveEditor()` pulls real state from each editor and updates the checkmarks. Pre-v0.1.42, the QActions auto-toggled but stuck across tab switches and drifted from reality.
- Toggle now propagates to **all open tabs** (not just the active one).
- "Show Indent Guide" + "Word Wrap" persist to Config and reload at next launch.

### Fixed — EOL conversion menu updates status bar (1 broken item)

- New `Editor::setEolModeByName(name, convert)` — sets `QsciScintilla::EolMode` AND `Editor::m_eolName` AND emits `eolModeChanged` signal. Edit → EOL Conversion → Windows / Unix / Mac now flips the status-bar EOL pill (was stuck pre-v0.1.42).

### Fixed — Settings → Tab Settings + Zoom shortcuts persist (4 holes)

- Settings → Tab Settings → Use Spaces / Use Tabs / Tab Width: 2/4/8 — now writes Config and propagates to every open editor via `applyConfigEverywhere()`. Pre-v0.1.42 changes affected only the active tab and reset on next launch.
- Ctrl+= / Ctrl+- / Ctrl+0 — zoom shortcuts now write `Config::fontSize` and re-apply across tabs. Pre-v0.1.42 they used QScintilla's per-editor `zoomIn()` which didn't persist.

### Added — `Editor::applyConfig()` single source of truth

Replaces hardcoded values in `setupEditor()` with one method that reads every relevant `Config` field and applies it. Called by:
- `Editor` constructor (via `setupEditor`)
- `MainWindow::applyConfigEverywhere()` after Preferences OK/Apply
- Zoom shortcuts
- Tab Settings menu
- Indirectly on app startup so Config from previous session takes effect

This is the wire that pre-v0.1.42 was missing — every Config field had loaders/savers but no consumer.

### Added — broader monospace font default chain (`src/fonts.h`)

The font picker now walks: **Geist Mono → Berkeley Mono → MonoLisa → Commit Mono → JetBrains Mono → Cascadia Code → IBM Plex Mono → Monaspace Neon → Fira Code → SF Mono → Menlo → Consolas → DejaVu Sans Mono → Liberation Mono → Noto Sans Mono → Cousine**. Picks the first one installed.

### Added — Compare polish (continuation of v0.1.41)

- **Diff only is now the default** in Compare. Most users want "show me what changed", not "show me the whole files". Untick the prominent green-bordered checkbox to see full files.
- **Edit-toggle auto-disables Diff only.** Clicking Unlock Editing in Compare now first unticks Diff only and recompares in full-files view (so editing has the full context). Re-locking re-runs the diff.
- **Dark-theme Compare toolbar fixes.** Checkbox labels were rendering in default Qt black on the dark toolbar — invisible. Now use `comparePalette().headerFg` (theme-aware).
- **Compare toolbar buttons** (Recompare / Unlock Editing / Lock Editing / Close) switched from `setFixedSize` to `setMinimumSize` so the text isn't truncated on platforms where the system font is wider than the previous fixed widths.
- **AI Assistant dock — free manual resize.** Removed `setMaximumWidth(640)` cap. Users on Windows / macOS were hitting that limit when dragging the splitter — presented as "manual resize doesn't work."

### Tests — `test_options_actually_work` (NEW, 49 assertions)

This is the test suite that would have caught the v0.1.41 stub-Preferences regression and will catch any future re-stubbing. Programmatically:

- Sets each Config field, calls `Editor::applyConfig()`, asserts the editor's actual state changed (caret width, line-highlight, wrap mode, tab width, indentation, edge mode, auto-completion threshold, default EOL).
- Constructs a `PreferencesDialog`, finds every checkbox / radio by visible label, toggles it, clicks OK, asserts `Config::<field>` flipped.
- Verifies Cancel does NOT save.
- Verifies `setEncoding`, `convertEncoding`, `setEolModeByName`, `zoomInPersistent` / `zoomOutPersistent` / `zoomResetPersistent` all behave correctly.

**18/18 ctest suites green** on Linux (was 17 — `test_options_actually_work` is new). All previously existing tests untouched and still passing.

### Files changed
```
NEW:
  test_options_actually_work.cpp — 49-assertion integration test

MODIFIED:
  src/config.h           — 7 new Config fields (hideToolbar, tabsClosable,
                           doubleClickToCloseTab, smoothFont, foldStyle,
                           showBookmarkMargin, defaultEol) + load/save
  src/editor.h / .cpp    — applyConfig(), setEncoding(), reloadWithEncoding(),
                           convertEncoding(), setEolModeByName(),
                           zoomInPersistent / zoomOutPersistent /
                           zoomResetPersistent; saveFile() rewritten to
                           use QTextCodec for non-UTF-8 encodings
  src/preferences.h/.cpp — full rewrite; 25+ controls now wired to Config
                           with OK/Apply/Cancel and settingsApplied() signal
  src/mainwindow.h /.cpp — applyConfigEverywhere(), syncViewMenuToActiveEditor();
                           Encoding menu re-decodes via QTextCodec; View
                           menu QActions persist + propagate to all tabs;
                           EOL conversion updates status bar; Tab Settings
                           menu writes Config; zoom shortcuts persist;
                           Preferences dialog constructor connects
                           settingsApplied → applyConfigEverywhere
  src/compare.cpp / .h   — Diff only default ON + prominent styling;
                           edit-toggle auto-disables Diff only;
                           theme-aware checkbox label colours; buttons
                           grow to fit (fixed → minimum sizes)
  src/fonts.h            — broadened monospace font default chain
  CMakeLists.txt         — VERSION 0.1.41 → 0.1.42; new test target
  test_compare_widget.cpp— Test 4 + Test 7 reworked for Diff-only default
  CHANGELOG.md           — [0.1.42] entry (this)
```

---

## [0.1.41] — 2026-04-30

The "Diff only" toggle release. User asked for a one-click way to hide matching lines in Compare so only the differences remain visible — the existing full-files view still works exactly the same; the new toggle just adds a filtered view alongside it.

### Added
- ✂️ **Diff-only toggle** in the Compare toolbar. Tick **Diff only** and Compare hides every `RowEqual` line, leaving only Added / Deleted / Changed rows. Original line numbers are preserved in the gutter so you still see exactly where each diff lives in the source files. Default OFF — full-files view remains the v0.1.40 default behaviour.

### Tests
- `test_compare_widget` — Test 7 (NEW, 4 assertions): default-OFF, full-view row counts, diff-only collapses RowEqual but preserves diff count, untoggling restores full view.
- 17/17 ctest suites green on Linux baseline.

### Files changed
```
MODIFIED:
  src/compare.h          — added m_diffOnly QCheckBox member
  src/compare.cpp        — toolbar wiring + recompare() filter
  test_compare_widget.cpp— +Test 7 (4 assertions)
  CMakeLists.txt         — VERSION 0.1.40 → 0.1.41
  CHANGELOG.md           — [0.1.41] entry
```

---

## [0.1.40] — 2026-04-29

The "stop screwing up my JSON" release. User reported v0.1.39's AI Assistant chat would *add fields and restructure* when asked to fix broken JSON — the regex JSON fixer (Tools → JSON Tools → AI Fix) had strict minimal-change rules, but the chat-mode "fix my json" path didn't. v0.1.40 closes that gap and bundles five other agent-loop robustness fixes that came up while reproducing the bug.

### Added
- 🩹 **AI-chat fix-intent detection.** Type `fix my json` / `repair this html` / `the sql is broken` etc. into the AI dock and the system prompt automatically swaps to a strict minimal-change patcher (same rules as Tools → JSON Tools → AI Fix). Models stop "improving" the input by adding fields, reordering keys, or restructuring. Does NOT trigger on `explain my json` / `what is json` / `show me json files`. New module `src/ai_intent.{h,cpp}`; new test `test_ai_intent` (49 assertions).
- 🔘 **Three new quick-action buttons** in the AI dock — **Fix JSON**, **Fix HTML**, **Fix SQL** — route directly to the strict-patcher prompt for the current selection / file, no need to type the trigger phrase.
- 💡 **Tip line** under the quick-action grid pointing users at Tools → JSON Tools (or HTML / SQL) for repeated / large fixes — those still have side-by-side diff + regex-first repair + AI fallback.

### Changed
- 🛠 **`apply_diff` three-tier match.** The agent's `apply_diff` tool used to require byte-exact `old_lines` against the file; if the model echoed back read_file's `      N\t` line-number prefix (very common on small models) every hunk failed with `error_kind: conflict`. v0.1.40 falls back through three tiers:
  1. Strict equality (existing behaviour, now the fast path).
  2. Strip the `^\s*\d+\t` line-number prefix from `old_lines`, retry.
  3. `.trimmed()` comparison on each line, retry.

  On tier 2 or 3 the call still applies the edit but emits `result.warnings: ["..."]` so the agent self-corrects on the next read. True conflicts (genuinely different content) are still refused — verified with a regression test.
- 📖 **`read_file` `with_line_numbers` parameter.** New optional bool, default `true` (full v0.1.39 back-compat). Pass `false` to receive raw file content with no `      N\t` prefix — recommended when feeding lines into `apply_diff old_lines`.
- 🧠 **Tool-mode system prompt** updated to teach the model the new param and to NEVER copy the `      N\t` prefix into `apply_diff old_lines`.
- 🧨 **Tool-call JSON parse-error surfacing.** When the model emits malformed JSON in tool-call `arguments`, both the Ollama `/api/chat` path and the OpenAI-compat SSE path now surface a structured `error_kind: malformed_args` tool result back to the model — instead of silently passing empty args downstream (which used to surface as confusing errors like `hunks array is empty`). The model now gets `Tool-call arguments JSON failed to parse: <error>. Re-emit the call with valid JSON.` plus a 240-char raw-args preview, so it can self-correct.

### Tests
- **17/17 ctest suites green** on Linux baseline (was 16 on v0.1.39 — adds `test_ai_intent`). New + extended assertions:
  - `test_ai_intent` — 49 assertions: positive json/html/sql intents (case-insensitive, mixed phrasing), negatives (explain/describe/teach/show/list/find/grep), edge cases (multi-line, @file mention, generic "fix my code"), strict-prompt sanity.
  - `test_ai_tools` extended — apply_diff three-tier match (prefix-stripped, whitespace-trimmed, strict-still-clean, true-conflict-still-refused), read_file with/without line-number prefix, schema advertises `with_line_numbers`. 157 total assertions.

### Files changed
```
NEW:
  src/ai_intent.{h,cpp}         — fix-intent classifier + strict-patcher prompts
  test_ai_intent.cpp            — 49 assertions

MODIFIED:
  src/ai_tools.cpp              — apply_diff 3-tier match + warnings;
                                  read_file with_line_numbers param + schema
  src/ai_systemprompt.cpp       — toolModeLayer documents the prefix issue
  src/ollama.cpp                — surface QJsonParseError on tool-call args
                                  (Ollama + OpenAI-compat paths)
  src/aipanel.cpp               — fix-intent path (custom action) + 3 new
                                  quick-action buttons + tip line +
                                  malformed_args short-circuit handler
  test_ai_tools.cpp             — +20 new assertions for the v0.1.40 paths
  CMakeLists.txt                — version 0.1.39 → 0.1.40; ai_intent.cpp
                                  in main target; new test_ai_intent target
```

### Why two patch releases this close together
v0.1.39 closed the file-WRITE gap (write_file / search / apply_diff). v0.1.40 closes the file-FIX gap — same theme, surfaced once people started actually using the agent on broken files. The big v0.2 mega-release continues independently on `v0.2-megafeatures`; v0.1.40's six fixes will be cherry-picked onto that branch so v0.2 ships with them.

---

## [0.1.39] — 2026-04-27

Coding Mode goes from "agent that can read your code" to "agent that can build with you." User reported they expected `"create me a Python file"` to actually create the .py file — that gap is now closed. Plus: persistent chat history per workspace, a finally-visible red close button on the AI dock.

### Added
- 🤖 **`write_file` tool.** The agent can now create or overwrite text files (modes: `overwrite` default, `create` fails-if-exists, `append` adds-to-end). Auto-creates parent directories inside the workspace, refuses to write outside it. 5 MB cap per call. New `error_kind: exists` for `mode=create` collisions.
- 🤖 **`search` tool.** Pattern search across the workspace — literal substring or regex, optional glob filter (e.g. `*.py`), optional case-sensitivity, capped at 200 matches per call. Uses `QDirIterator` with the same heavy-dir filter as the file explorer (skips `.git`, `node_modules`, `target`, `dist`, `.venv`, etc.).
- 🤖 **`apply_diff` tool.** Surgical line-level edits to existing files. Each hunk has `old_start_line` + `old_lines` (expected current text) + `new_lines` (replacement). **Atomic**: validates ALL hunks against the live file first; if any drifted, the call returns `error_kind: conflict` and **nothing** is written. Hunks are applied in reverse order so earlier line numbers stay stable.
- 📂 **Auto-open / silent reload.** New files written by the agent open in a tab automatically. Files already open get reloaded silently (no "modified by another program" dialog — the user just told the AI to do it).
- 💾 **Persistent chat history per workspace.** Conversations now survive app restart. Stored at `~/.config/notepatra/chat-history/<sha1-of-workspace>.json`, debounced 2 s, capped at 1 MB per workspace (oldest messages roll off the front when full). Each workspace has its own history file; switching workspaces swaps in the right history. `Reset` deletes the on-disk file.
- 🎨 **Red close button on the AI dock** (theme-independent). Pre-v0.1.39, `SP_TitleBarCloseButton` over `pal.chromeBg` was tone-on-tone — invisible at rest on every theme. Now uses U+00D7 MULTIPLICATION SIGN (×) — present in every font on every desktop OS, no tofu risk — styled with the Windows-canonical close-button red `#E81123` at rest, red bg + white X on hover.

### Improved
- 🛡 **`resolveSafeWritePath` (defense in depth).** Lifted out of `resolveSafePath` for write-side tools whose target may not exist yet. The PARENT dir's lowest existing ancestor must canonicalize inside the workspace; only THEN do we `mkpath` new subdirs. Hardcoded deny-list still applies to the final candidate path so the agent can't create `~/.ssh/foo` even when the parent is in scope.
- 🧠 **System prompt now mentions all 5 tools.** The Coding-Mode preamble (`toolModeLayer()`) was listing only `read_file` + `list_dir`. Updated to spell out the read+write tool surface and when to prefer `write_file` vs `apply_diff`.
- 🧪 **Tests: 80 → 134.** New assertions for every `write_file` mode (overwrite/create/append), `search` (literal/regex/glob/case-sensitivity), `apply_diff` (single-hunk, multi-hunk, out-of-order hunks, conflict-aborts-atomically, deny-listed paths, line-beyond-EOF, missing file). Plus negative coverage: unknown tool name, unknown write mode, empty pattern, traversal attempts.
- 🧰 **`apply_diff` atomic write fixed.** The first implementation used `QFile::rename` for the temp→target swap, which silently fails when target exists on Linux. Now uses `std::rename` directly (POSIX atomic) on Linux/macOS; remove-then-rename on Windows.

### Files changed
```
src/ai_tools.{h,cpp}     — write_file, search, apply_diff + resolveSafeWritePath
src/aipanel.{h,cpp}      — fileWrittenByAgent signal; tool-card result summaries;
                           persistent chat history (load/save/clear); red close button
src/mainwindow.cpp       — connect fileWrittenByAgent → openFile/silent-reload
src/ai_systemprompt.cpp  — toolModeLayer mentions all 5 tools
test_ai_tools.cpp        — +54 new assertions (134 total)
CMakeLists.txt           — 0.1.38 → 0.1.39
release_notes/v0.1.39.md — full notes
README.md, docs/index.html — version refs + new release-card
```

### Notes
- 134 / 134 tool tests pass. All 16 regression suites green.
- Path safety unchanged in spirit, extended for writes: workspace anchor + canonicalize + hardcoded deny-list still hold.

---

## [0.1.38] — 2026-04-26

Two AI Assistant bugs reported by user — both root-caused and fixed.

### Fixed
- 🐛 **Coding Mode toggle crashed the app mid-stream.** Clicking the Coding Mode checkbox while a model was actively streaming a response caused a use-after-free crash. Root cause: the toggle handler calls `renderTranscript()` which calls `aiClearChat()` — that `deleteLater()`s every widget in `m_chatLayout` including `m_streamingCard` and its child `m_streamingStats` QLabel. But the 250 ms streaming-stats timer kept ticking on the dangling `m_streamingStats` pointer; the existing `if (!m_streamingStats) return` guard didn't catch a dangling-but-non-null pointer; the next `setText()` hit freed memory → crash. **Fix**: `renderTranscript()` now stops the timer + nullifies `m_streamingStats` (and resets `m_streamingTokenCount` / `m_streamingStartMs`) BEFORE calling `aiClearChat()`. Same protection in `endAssistantBubble`.
- 🐛 **Custom chat appended the entire open file to every prompt.** When the user typed a casual message in the AI chat box (Coding Mode OFF, no selection) — even something as small as "hi" — the AI got the **whole current file's contents** appended to the prompt. Root cause: `setWorkspaceContext()` set `m_context = selectedText.isEmpty() ? currentFileText : selectedText`, so when there was no selection `m_context` fell back to the whole file. The "custom" action's code at `aipanel.cpp:1565` then unconditionally appended `m_context` to the prompt. **Fix**: new `m_contextIsSelection` flag tracks whether `m_context` is a real user selection or a whole-file fallback. The "custom" action now only inlines `m_context` when `m_contextIsSelection == true`. Quick-action templates (Explain / Refactor / Write Tests / etc.) still inline because they need code to act on. Project-level questions about the file still benefit from the workspace-context block via `shouldAttachWorkspace`, or from Coding Mode's `read_file` tool for explicit file access.

### Notes
- 16 / 16 regression tests pass.
- Both fixes are minimal and surgical — 1 file changed for crash fix (`aipanel.cpp`), 2 files for the file-leak fix (`aipanel.h` + `aipanel.cpp`).

---

## [0.1.37] — 2026-04-26

Comprehensive lexer palette coverage. Every supported language's every QScintilla style now gets a recognisable colour on every theme. **1650 styles × 3 themes = 0 gaps.**

### Fixed
- 🎨 **359 lexer style gaps closed.** Pre-v0.1.37 audit (new `test_lexer_coverage`) found 359 styles across 28 lexers that fell through to default text colour on Light / Dark / Monokai. Examples: Markdown list items / block quotes / strikethrough / horizontal rules went unstyled; YAML "Identifier" (which is the KEY) painted as plain text; Properties / TOML sections + keys unstyled; Diff +/-/changed lines unstyled; CSS `@media` / `!important` / `#id` unstyled; Bash heredoc / `${var}` parameter expansion unstyled; Perl scalar / POD unstyled; HTML SGML / CDATA / fragment markers unstyled; C++ "Escape sequence" / "Task marker" (TODO) / "IDL UUID" unstyled.
- 🎨 **Monokai operator gap.** `npOperator` was set to `#F8F8F2` on Monokai, identical to the default text colour — operators rendered invisible. Now `#FD971F` (Monokai amber) so `+ - = ( ) { } ;` actually pop.

### Added
- 🎨 **~30 new style-kind matchers** in `npp_palette.cpp` chain (before the catch-all identifier fallback): escape sequences, task markers (TODO/FIXME), IDL UUIDs, here-documents, scalars, POD, labels, sections, key/value, references/anchors, document delimiters, list items, block quotes, strikeouts, horizontal rules, special chars, SGML/CDATA, HTML fragments, entities, CSS @-rules, diff +/- lines, position markers, stdout/stdin, quoted identifiers, SQL*Plus prompts, control-flow blocks (`while`/`if`/`foreach`/`for`/`MACRO`), parameter expansion (`${var}`), module names, media rules, JSON-LD IRIs, inline asm, `!important`, ID selectors, hash colours, external commands, Lua coroutines/IO subsets, code blocks, arrays.
- 🎨 **YAML brand override** — keys (style 2 "Identifier") now paint blue/JSON-blue, references/anchors get cyan, document delimiters bold. Previously YAML's keys painted as default text; now properly highlighted.
- 🎨 **Properties/TOML/INI/.env brand override** — sections, keys, and values get distinct brand colours (was generic blue/violet, fell through for TOML-specific kinds).
- 🎨 **Diff brand override** — keyword harmonised; the new "removed"/"added"/"changed"/"position" matchers handle the per-line colour.
- ✅ **`test_lexer_coverage` test (NEW).** Walks every QsciLexer subclass + all 6 Notepatra-local lexers (28 total), applies palette in Light / Dark / Monokai, and asserts no non-Default style falls through to default text. **1650 styles × 3 themes verified.** If anyone refactors the matcher chain or adds a lexer that introduces unthemed styles, CI fails before users see them.

### Refactored
- 🎨 **YAML's "Identifier" style** (which IS the key in YAML, not a generic identifier) special-cased in the identifier matcher to route to `npKeyword2`. Other languages (C/C++, Java, Python, Rust, Go, Swift, Kotlin, TypeScript) keep `npText` for "Identifier" per the v0.1.31 "all blue shades" fix.

### Notes
- 16 / 16 regression tests pass (was 15; +`test_lexer_coverage`).
- Total assertions across the suite now ≈ 1900 (1650 in coverage + 60 palette + 68 ai_tools + 31 projectsearch + ~90 others).
- No new dependencies, no schema changes.
- The lexer-coverage probe runs at every CI build now; any language that gains new styles in a future QScintilla update will be auto-flagged.

---

## [0.1.36] — 2026-04-26

Two small UX wins driven by user feedback: Project Search makes multi-word phrases obvious + safe, and Compare's "Ignore spaces" defaults to ON.

### Changed
- 🔍 **Project Search placeholder text** updated to make multi-word phrase support discoverable. Was *"Search for a string, word, or regex pattern…"* (sounds single-token). Now *"Search any text — words, phrases like \"import os\", or regex patterns…"*. Multi-word literals like `import os` (with space) already worked via `QString::indexOf` substring matching + the rust aho-corasick fast path; the change is purely about discoverability.
- 🔍 **Project Search query trim** — leading/trailing whitespace stripped at `startSearch()` so `" import os "` matches the same lines as `"import os"`. Internal whitespace preserved (multi-word phrase support intact). Trims for regex mode too — leading whitespace in regexes is rarely intentional and explicit `\s+` users are unaffected.
- 🔀 **Compare: "Ignore spaces" defaults to ON.** The most common compare-tab use case is *"did this code change?"* where reformatting / re-indentation shouldn't show up as diffs. Users who want byte-exact compares (whitespace-as-meaning, e.g. YAML / Python indentation diffs) just untick the checkbox.

### Added
- ✅ **Two new test cases in `test_projectsearch.cpp`** locking in the multi-word behaviour:
  - **Case 7** verifies `"import os"` returns exactly 5 matches (across two fixture files), excludes `"import sys"` and `"from os import path"` (where the words are present but not contiguous), and narrows the result set vs the single-word `"import"` baseline. Future refactors that accidentally tokenize the query on whitespace will fail CI.
  - **Case 8** verifies the trim path: `" import os "` (with surrounding whitespace) produces identical matches to the bare phrase. test_projectsearch went from 26 → 31 assertions.
- ✅ **`test_compare_widget`'s Test 1 updated** for the new default. First confirms `Ignore spaces` defaults to ON, then unchecks it (in byte-exact mode whitespace IS a diff), then re-checks to verify the diff disappears. Same coverage as before, inverted setup order.

### Notes
- 15 / 15 regression tests pass. All assertions updated to match the new defaults.
- No backend or wire-format changes; pure UI/UX improvement on top of v0.1.35.
- No new dependencies, no schema changes, no installer changes.

---

## [0.1.35] — 2026-04-26

Coding Mode is now AGENTIC — the AI can read files and list directories on its own. Works with **every backend**: Ollama (local), llama.cpp (local), and any OpenAI-compatible service (OpenRouter, OpenAI, Anthropic via proxy, vLLM, LM Studio).

### Added
- 🤖 **Agentic Coding Mode.** When Coding Mode is on AND a tool-capable model is selected, the chat request now carries a `tools: [read_file, list_dir]` array. The model can call `read_file("src/main.rs")` to read a workspace file or `list_dir("src")` to list a directory. Notepatra runs an agent loop: parse `tool_calls` frames out of the streaming response, execute each call against the workspace, render an inline `🔧 read_file (path) → 247 lines` card, feed the result back to the model, repeat until the model returns plain content. Multi-turn round-tripping supported.
- 🤖 **`src/ai_tools.{h,cpp}`** — new module with two tools and a layered path-safety model. `read_file` returns `cat -n` line-numbered content with offset/limit pagination (default 1500 lines, 2000-char-per-line truncation, NUL-byte binary detection). `list_dir` returns one level of entries with type+size, depth=1, hidden files included, .git/node_modules/build/target/dist/.venv/__pycache__/.cache/.gradle/DerivedData/.idea/.vs filtered out. Cap 500 entries.
- 🛡 **Three-layer path-safety** (defense in depth, per multi-editor security research):
  1. **Workspace anchor** — every tool path is canonicalized via `QFileInfo::canonicalFilePath()` (resolves symlinks). The result must equal the workspace root OR start with `canonical(workspaceRoot) + "/"`. Reject otherwise with `error_kind: outside_workspace`.
  2. **Hardcoded deny-list** — even paths INSIDE the workspace are refused if they match secret patterns: `~/.ssh/`, `~/.gnupg/`, `~/.aws/`, `~/.netrc`, `~/.npmrc`, `~/.pypirc`, `~/.docker/config.json`, `/etc/passwd`, `/etc/shadow`, `*.pem`, `*.key`, `*.pfx`, `*.p12`, `id_rsa`, `id_ed25519`, `id_ecdsa`, `id_dsa`, `authorized_keys`, `known_hosts`. Catches the symlink-to-secret case where the workspace contains a symlink pointing at `~/.ssh/id_rsa`.
  3. **Structured errors** — every tool returns `{"ok":false,"error_kind":"...","message":"..."}` so the model can recover (try a different path, give up gracefully, summarise) rather than crash the conversation.
- 🌐 **All-backends support** — works with Ollama (`/api/chat` with `tools` field), llama.cpp `llama-server` (with `--jinja`), LM Studio, vLLM, OpenRouter, OpenAI API, Anthropic via OpenRouter, Google Gemini via OpenRouter, etc. Each backend has its own wire-format quirks; the parser handles them all:
  - Ollama: atomic NDJSON tool_calls frames, `arguments` is a JSON object (not string), no `id` field — synthesized client-side.
  - OpenAI-compat: SSE delta accumulation, `arguments` arrives as fragments per `index` until `finish_reason: tool_calls`, has unique `id`s.
- 🤖 **Model allowlist** for tool-capable models — Ollama: qwen3, qwen2.5, llama3.1+, mistral-nemo, command-r+, hermes3, granite3, gpt-oss, deepseek-v3/r1, kimi-k2, glm-4, mixtral, devstral, lfm2, ministral, nemotron. Cloud: gpt-4/4o/turbo/3.5/o1/o3, claude-3+, gemini-1.5/2, mistral-large/medium/small, openai/*, anthropic/*, google/gemini, openrouter/*, x-ai/grok, deepseek/*. For OpenAI-compat backends tools are sent unconditionally — the server ignores them for non-tool models.
- 🛡 **Tool-call budget** — 25 hard cap per user turn (prevents runaway loops). When exhausted the model gets a structured error telling it to summarise and stop, preventing runaway loops.
- 🌡 **Temperature pinned to 0.1** for tool-bearing requests. Per Ollama/multi-editor research: high temperature produces malformed JSON in `arguments` even on tool-trained models. 0.1 is the documented sweet spot.
- 📐 **Conditional anti-tool-call layer** in `ai_systemprompt.cpp`. The pre-existing layer ("you have no tools, do not produce JSON tool calls") is now suppressed when tools are actually attached — telling the model "no tools exist" while sending tool definitions produces contradictory guidance. Replaced with a brief tool-mode preamble telling the model the tools are available and to use the structured `tool_calls` field.

### Refactored
- 🔧 **`OllamaClient::generate()`** gains a `const QJsonArray &tools = QJsonArray()` parameter. When tools is non-empty, the Ollama path switches to `/api/chat` (the messages-array endpoint that supports tools) instead of `/api/generate`. The OpenAI-compat path adds `body["tools"]` and `body["tool_choice"] = "auto"`.
- 🔧 **`OllamaClient` new method `continueWithToolResults()`** — agent-loop continuation. Appends the assistant's tool-call turn + each tool result to `m_messages` and re-POSTs to keep the conversation flowing.
- 🔧 **`OllamaClient` new signal `toolCallReceived(id, name, args)`** — emitted when tool_calls land in either backend's stream. AIPanel's agent loop listens for it.
- 🔧 **`AIPanel`** gains `handleToolCall()` + `flushPendingToolResults()` agent-loop slots, plus `m_pendingToolResults` / `m_toolCallsTotal` / `m_toolsActiveThisTurn` / `m_lastSystemPromptForTools` / `m_lastToolsArray` state. Renders inline 🔧 tool-call cards via the new `aiAddToolCallCard()` helper.

### Notes
- **15 / 15 regression tests pass.** New `test_ai_tools` covers 68 path-safety + tool-execution assertions: hardcoded deny-list pattern matching, workspace anchor enforcement, traversal blocking, read_file pagination, binary detection, list_dir junk-dir filtering, JSON-Schema tool registry shape, model allowlist coverage.
- **Coding Mode now means agentic mode.** Pre-v0.1.35 it just forced code-only output; now it ALSO unlocks file reading. Outside Coding Mode the chat panel behaves exactly as before — anti-tool-call layer stays on, no tools are sent.
- **No new dependencies.** Pure Qt5 + the existing rust_core. Tools `read_file`/`list_dir` are implemented in C++ using QFile/QDir/QFileInfo.
- v0.1.36+ deferred: `search` tool (ripgrep dependency), `write_file`/`apply_diff` (write-side tools require an approval UX that's its own feature).

---

## [0.1.34] — 2026-04-26

White-fold-margin Dark-theme bug across the formatter panels — fixed. New structural test prevents regression.

### Fixed
- 🎨 **White fold-margin strip on Dark theme** — the SQL Formatter, JSON Tools, HTML Tools, and Bracket Tools panels all called `setFolding(BoxedTreeFoldStyle, 2)` to enable code folding but never `setFoldMarginColors()`. QScintilla's default fold-margin colour is white, so on Dark theme users saw a stark white vertical strip between the line numbers and the editor body. Reported via Windows screenshot of the SQL Formatter panel. Fixed in `src/sqlfmtpanel.cpp` (added `setMarginsBackgroundColor`, `setMarginsForegroundColor`, AND `setFoldMarginColors`) and `src/fmtpanel.cpp` (added `setFoldMarginColors` in both the constructor and the `onThemeChanged` reapply path).

### Added
- ✅ **Structural fold-margin pairing test** in `test_palette.cpp`. Reads `src/sqlfmtpanel.cpp`, `src/fmtpanel.cpp`, `src/compare.cpp`, `src/editor.cpp` at test time and verifies that any file calling `setFolding(...)` with a real fold style (not `NoFoldStyle`) ALSO calls `setFoldMarginColors(...)`. Catches the v0.1.34 regression class — anyone adding a new editor panel with code folding will fail CI if they forget to theme the fold margin.

### Notes
- 14 / 14 regression tests pass. test_palette: 60 / 60 colour + structural checks (was 56; +4 fold-margin pairing checks).
- Why the structural check instead of a runtime check: Scintilla doesn't expose `SCI_GETFOLDMARGINCOLOUR` (only the SET command exists), so we can't round-trip the colour. Reading the source files at test time catches the bug class equally well and runs faster.
- No new dependencies, no schema changes, no installer changes.

---

## [0.1.33] — 2026-04-26

Linux emoji rendering fix + comprehensive per-language brand-palette test coverage. Two additional palette bugs uncovered by the new assertions and fixed in the same release.

### Fixed
- 🐧 **Linux: emoji in AI Assistant responses rendered as tofu `□`.** `Hello! 👋` from a model came back as `Hello! □` because Linux text fonts (Inter, Noto Sans, DejaVu, etc.) don't ship emoji glyphs and Notepatra's CSS family chains in `src/fonts.h` didn't list any emoji font as a fallback. Qt's HarfBuzz text shaper had nothing to fall back to for SMP-plane codepoints. Fixed by appending an emoji fallback chain (`Apple Color Emoji` → `Segoe UI Emoji` → `Noto Color Emoji` → `Twemoji Mozilla` → `Twitter Color Emoji` → `Symbola`) to both `notepatraUiCssFamily()` and `notepatraCodeCssFamily()`. Windows already worked because Segoe UI auto-pairs with Segoe UI Emoji at the OS level.
- 🐛 **Python built-ins / keyword-set-2 painted as default text instead of the brand teal.** `QsciLexerPython` style 14 description is "Highlighted identifier" — the substring `identifier` hit `npp_palette.cpp`'s identifier matcher BEFORE any keyword matcher, so built-ins fell through to `npText`. Added a `d.contains("highlighted")` branch before the identifier matcher so style 14 picks up `npKeyword2` correctly. Fix surfaced via the new test_palette assertion that `print` / `len` / `range` should paint teal `#267F99` light / `#4EC9B0` dark.
- 🐛 **SQL user-defined keyword slots painted as default text instead of magenta.** `QsciLexerSQL` style 19/20 are "User defined 1/2" (the secondary keyword slots where SSMS-style `INT` / `VARCHAR` / `COUNT` would live). The description "user defined 1" doesn't contain `keyword`, so the keyword sub-branch logic missed them. Same `d.contains("highlighted")` branch was extended to also catch `user defined` / `user-defined` so SQL style 19/20 now route to `npKeyword2` (= SSMS magenta `#FF00FF` light / `#C586C0` dark per the SQL brand override).

### Added
- ✅ **Comprehensive per-language palette test coverage** in `test_palette.cpp`. Was 38 colour checks; now 56. New assertions cover:
  - PowerShell ISE signature: `$variable` style 5 = `#FF4500`, cmdlet style 9 = `#0000FF`, alias style 10 = `#0080FF`
  - Python brand: class-name style 8 = amber `#795E26`, function-name style 9 = amber, built-in / set-2 style 14 = teal `#267F99`
  - SQL brand: user-defined keyword style 19 = magenta `#FF00FF`
  - JavaScript brand: secondary keyword style 16 = teal `#267F99`
  - Font fallback chain: both UI and code CSS chains contain `Apple Color Emoji`, `Segoe UI Emoji`, `Noto Color Emoji`
- ✅ **`check_color()` helper** in `test_palette.cpp` — saves typing the same 5-line if/else-with-printf pattern for every per-language colour assertion.
- ✅ **`LexerPowerShell` and the 5 other Notepatra-local lexer .cpp files** added to `test_palette` CMake target's source list so PowerShell style assertions can actually instantiate the lexer.

### Notes
- 14 / 14 regression tests pass. test_palette went from 38 → 56 colour checks.
- The two palette bugs (Python built-ins + SQL user-defined) were live for one release (v0.1.32) before the new tests caught them — exactly the kind of issue the user complained about ("how come we're missing testing"). v0.1.33 closes the gap.
- No new dependencies, no schema changes, no installer changes.

---

## [0.1.32] — 2026-04-26

PowerShell highlighting hotfix + per-language brand palettes (Python, SQL, JSON, JS/TS, C/C++, Bash) so commonly-used languages no longer all look like generic blue+violet. Multi-editor research across Notepad++, VS Code Dark+/Light+, PowerShell ISE, SSMS, PyCharm Darcula, and Sublime Mariana drove the per-language colour choices.

### Fixed
- 🐛 **PowerShell `New-Object`, `Get-Item`, etc. were rendering as default text.** Root cause: `LexerPowerShell::keywords(int set)` had its sets misordered against Scintilla's `SCI_SETKEYWORDS` slots. QScintilla's 1-based set N maps to Scintilla idx N-1; the old code put PowerShell comparison operators at idx 1 (Cmdlets slot), the Approved-Verbs list at idx 2 (Aliases slot), and the full Verb-Noun cmdlet names like `New-Object` at idx 4 (User1 slot). The User1 description "User-defined word 1" wasn't caught by any palette matcher, so cmdlets fell through to default text colour. Now: set 1 → Keywords (control flow), set 2 → Cmdlets (full Verb-Noun + verbs), set 3 → Aliases, set 5 → User1 (.NET type names for `[type]` literals). `New-Object`, `Get-ChildItem`, and friends now paint as cmdlets correctly.

### Changed
- 🎨 **PowerShell ISE canonical palette.** `$variable` paints OrangeRed `#FF4500` (the single most-recognisable PS colour, identical in Microsoft's ISE and the official "PowerShell ISE" theme bundled with the VS Code PowerShell extension). Cmdlets (`Get-Item`, `New-Object`) paint pure blue `#0000FF` light / `#9CDCFE` dark — also Microsoft's ISE convention. Aliases paint a distinct lighter cyan `#0080FF` light / `#9CDCFE` dark.
- 🎨 **Python brand palette.** Keywords stay blue (consensus across N++ and VS Code; PyCharm's orange is the outlier). Secondary keywords (built-ins, types) shift to teal `#267F99` light / `#4EC9B0` dark — VS Code Dark+ canonical for Python types. Class/function names paint amber `#795E26` light / `#DCDCAA` dark.
- 🎨 **SQL brand palette — SSMS signature.** Keywords blue (`SELECT`, `FROM`, `WHERE`), keyword2 paints **MAGENTA** `#FF00FF` light / `#C586C0` dark — system functions (`COUNT`, `SUM`) and data types (`INT`, `VARCHAR`, `DATETIME`) get the magenta accent that SSMS users expect. Per Microsoft's SSMS colour-coding documentation.
- 🎨 **JSON brand palette — VS Code Light+/Dark+ canonical.** Property keys (style 4) now paint `#0451A5` darker JSON-blue light / `#9CDCFE` light-blue dark — the de-facto JSON expectation. Booleans (true/false/null) paint `#0000FF` light / `#569CD6` dark (VS Code constant.language). Strings remain grey/rose, numbers orange/cyan — five clearly distinct token kinds per JSON file.
- 🎨 **JavaScript / TypeScript / CoffeeScript brand palette — VS Code Dark+ canonical.** Keywords blue, types teal `#4EC9B0` dark / `#267F99` light, function/class names amber `#DCDCAA` dark / `#795E26` light. The de-facto industry default.
- 🎨 **C / C++ / C# secondary keywords retuned to VS Code teal.** Light `#267F99`, dark `#4EC9B0`. v0.1.31 had used the N++ canonical violet for secondary keywords, but C-family is so dominantly used in VS Code that users expect VS Code's teal types.
- 🎨 **Bash secondary keywords stay violet.** Built-ins like `echo`, `cd`, `read` get the generic violet so they read as a distinct class from primary control-flow keywords.

### Added
- 🎨 **`d.contains("property")` matcher in npp_palette.cpp.** JSON property keys (`"name":`), CSS property names (`color:`), YAML keys, TOML keys all now paint as `npKeyword2` so the per-language brand colour controls the property hue. Without this matcher, JSON property keys fell through to default text.

### Refactored
- 🎨 **`src/lexer_powershell.cpp`**: `keywords(int set)` rewritten with explicit 1-based-to-Scintilla-idx-N-1 documentation. Operators (`-eq`, `-ne`) removed from the keyword sets entirely — Scintilla's PowerShell lexer detects `-word` patterns natively as operators, no keyword set needed.
- 🎨 **`src/npp_palette.cpp`**: PowerShell-specific `npVariable` / `npCmdlet` / `npAlias` updated to ISE canonical hex codes; per-language brand branches added for Python, SQL, JS/TS/CoffeeScript, C/C++/C#, Bash; JSON brand updated to VS Code Light+/Dark+; `property` matcher added before `identifier` matcher.
- 🎨 **`test_lexers_v0125.cpp`**: PowerShell keyword-set assertions rewritten to verify the correct ordering. Added: `New-Object` / `Get-Item` / `Where-Object` in set 2; `gci` in set 3; `string` / `datetime` in set 5; set 4 returns nullptr (Functions slot intentionally empty).
- 🎨 **`test_palette.cpp`**: C++ secondary keyword expectation updated to VS Code teal `#267F99` (was `#8000FF` violet); JSON keyword expectation updated to `NP_KEYWORD` (`#0000FF`, was `#0451A5`); new assertion for JSON property key `#0451A5`.

### Notes
- 14 / 14 regression tests pass. PowerShell fix verified on the actual Windows screenshot the user shared.
- Multi-editor research summary: see release_notes/v0.1.32.md for the full Notepad++ vs VS Code Dark+ vs VS Code Light+ vs PowerShell ISE vs SSMS vs PyCharm Darcula vs Sublime Mariana hex tables across 11 languages that drove these decisions.
- No new dependencies, no schema changes, no installer changes.

---

## [0.1.31] — 2026-04-26

Notepad++ canonical palette overhaul + persistent post-stream stats + privacy hotfix for website screenshots. Three user-reported issues addressed in one ship.

### Changed
- 🎨 **Palette overhaul to Notepad++ canonical 9-hue scheme.** v0.1.30 user complaint was *"keywords + actual syntax are all just shades of blue"*. Root cause: identifiers were painted blue (`#001080` light / `#9CDCFE` dark) so identifiers, keywords, and types blurred together. Operators stayed at default text colour with no distinguishing weight or hue. v0.1.31 fixes the three bugs at once:
  1. **Identifiers paint as default text colour** (black on light, sand-grey on dark) — they read as "names", not as keywords. Single change kills the "all blue" effect on every C-family language.
  2. **Operators paint navy bold** (`#000080` light) / **olive bold** (`#9F9D6D` dark) — distinct hue *and* distinct font weight, so `+ - = ( ) { } ;` don't blend with identifier text.
  3. **Secondary keywords (types) paint vivid violet `#8000FF`** (light) / **sage `#CEDF99`** (dark) — N++ canonical hues, clearly NOT blue.
- 🎨 **Light theme now uses N++ stylers.model.xml canonical hues:** keywords `#0000FF` bold, types `#8000FF` violet, comments `#008000` italic, numbers `#FF8000` orange, strings `#808080` grey, operators `#000080` navy bold, preprocessor `#804000` brown, classes `#7F0000` maroon, identifiers default text. Hex codes verified directly against `notepad-plus-plus/notepad-plus-plus` master `PowerEditor/src/stylers.model.xml`.
- 🎨 **Dark theme now uses Zenburn-derived hues from N++ DarkModeDefault.xml:** keywords `#DFC47D` warm sand bold, types `#CEDF99` sage, comments `#7F9F7F` sage-green italic, numbers `#8CD0D3` cyan, strings `#CC9393` rose, operators `#9F9D6D` olive bold, preprocessor `#FFCFAF` peach, classes `#DCDCAA` sandy-yellow, decorators `#93E0E3` light-cyan italic, identifiers `#DCDCCC` default text. Each token kind sits on a distinct hue arc — no more "all blue shades" effect.
- 🎨 **PowerShell-specific style hues retuned to N++ canonical:** variables default text (was identifier-blue), cmdlets violet `#8000FF` light / peach `#FFCFAF` dark (was olive light / sandy-yellow dark), aliases cyan `#0080FF` light / sage `#CEDF99` dark.
- 🎨 **Per-language brand overrides pruned** — removed redundant entries that just re-stated the generic blue/teal pattern (TypeScript, JavaScript, Python, C/C++, C#, SQL, Bash, Batch, Perl, Lua, Pascal, Makefile, YAML, CoffeeScript). The new generic palette covers them with clearer differentiation than the old per-language teal-types overrides did. Kept for brand identity: Rust (rust-amber), Go (Go-cyan), Swift (Xcode-pink), Kotlin (Darcula-orange), Java (IntelliJ navy), D (red brick), HTML/PHP, CSS, XML, JSON, Markdown, CMake, Ruby.

### Added
- 🤖 **Streaming stats persist after the response completes.** v0.1.30 added the live `⏱ N tok · X tok/s · Y s` label during generation but it disappeared the moment the stream ended. v0.1.31 keeps it on the bubble: `endAssistantBubble` now seeds the final streaming counts (`finalTokens`, `finalElapsedMs`) onto the `ChatMessage` so `aiAddAssistantCard` can render the same `⏱ N tok · X tok/s · Y s` line on every assistant card forever — through chat history, theme switches, transcript re-renders. When `responseStats` arrives moments later with canonical Ollama-reported `eval_count` / `prompt_eval_count`, those numbers overwrite the seeded estimates and the card re-renders with the canonical values.
- 🤖 **`aiAddAssistantCard` renders the stats line below the model header.** Same format as the live label: `⏱ N tok · X tok/s · Y s` (full triple) / `⏱ N tok · Y s` (no tok/s if elapsed < 200 ms) / `⏱ Y s` (only elapsed if no tokens reported). Hidden when no stats reported (placeholder cards during stream start, before the first token).

### Fixed
- 📦 **Privacy: website screenshots leaked filesystem paths.** User flagged that `docs/screenshots/tour.gif` (the "Notepatra in 60 seconds" hero) showed `/home/<user>/Documents/notepad-linux-native` in the Project Search Folder field across 13 of 15 frames, plus internal launch-prep filenames from the `outreach/` directory we untracked weeks ago. Two static screenshots (`editor-dark.png`, `ai-assistant.png`) had the same leak; `editor-dark.png` additionally exposed paths to a separate personal project's `.env.local` file in the Recent Files panel. v0.1.31 hotfix: removes all three leaky files from the repo, replaces them with two clean re-captures (`welcome-clean.png` shows the Welcome tab without recent files visible, `editor-code.png` shows pure C++ source with no path chrome), removes the "See it in action" GIF section entirely until a clean re-capture is ready, and updates `.gitignore` to keep stray screenshot capture dirs out of the public repo.
- 📚 **About dialog claim "100+ languages" → "100+ file types · 48 language lexers".** Audited actual count: 48 distinct lexer classes (21 always-on QScintilla + 21 optional QScintilla + 6 Notepatra-local), routing 51 language identifiers across 100+ file extensions. README and website bumped from "44" → "48" everywhere except historical changelog entries.

### Refactored
- 🎨 **`src/npp_palette.cpp`**: rewrote the generic palette block with documented N++-source citations; pruned 10 redundant per-language overrides; added bold-weight to operator branch; identifier branch now returns `npText` instead of an accent blue.
- 🎨 **`test_palette.cpp`**: updated `NP_COMMENT` (`#0E8D0E` → `#008000`), `NP_OPERATOR` (`#000000` → `#000080` + bold expectation), C++ secondary-keyword assertion (`#267F99` teal → `#8000FF` violet), and final summary message.
- 🤖 **`src/aipanel.cpp`**: `endAssistantBubble` captures `finalTokens` + `finalElapsedMs` before tearing down the live label; seeds them onto the new `ChatMessage` if the streaming counters reported anything. `aiAddAssistantCard` renders a stats label below the divider when the message has any reported stats.
- 📚 **`src/mainwindow.cpp`**: About dialog tagline updated to reflect actual count.
- 📚 **`docs/docs.html`**: themes-palette section rewritten with the canonical hex codes per token kind, citing N++ master stylers.

### Notes
- 14 / 14 regression tests pass (test_palette + 13 others).
- All assertions updated to match the new canonical colors.
- Bold + italic provide a second differentiation axis on top of hue — useful for users with reduced colour perception.
- No new dependencies, no schema changes, no installer changes.

---

## [0.1.30] — 2026-04-26

Live streaming token-rate stats on the AI assistant bubble during generation. v0.1.26 added per-response stats (`1234 tok · 123.4 tok/s · 2.3 s`) but only after the response completed. v0.1.30 makes those stats stream live during generation so users see throughput as it happens — no more "is it still working?" mystery during long responses.

### Added
- 🤖 **Live streaming stats label on the assistant card.** Shows `⏱ 145 tok · 23.4 tok/s · 6.3 s` updating every 250 ms while the model is producing output. Sits between the card header and the streaming body. Three display modes:
  - First few hundred ms (no tokens yet): `⏱ generating… 0.3 s`
  - First token through 200 ms: `⏱ N tok · X s` (tok/s suppressed to avoid divide-by-tiny-number noise)
  - 200 ms onwards: `⏱ N tok · Y tok/s · Z s` (full triple)
- 🤖 **Static post-completion stats preserved.** When generation finishes, the live label disappears and the bubble re-renders with the canonical `eval_count` / `prompt_eval_count` / wall-clock from Ollama's done frame baked into the bubble header (the v0.1.26 mechanism). So the chat history retains the final stats.
- 🤖 **Stop-button cleanup.** Hitting Stop during streaming now ends the assistant bubble cleanly (`OllamaClient::cancel()` disconnects + aborts the reply silently with no finished/error signal, which previously left the streaming card frozen mid-state with the timer still ticking).

### Refactored
- 🤖 **`AIPanel::beginAssistantBubble()`** creates the streaming-stats `QLabel` inside the assistant card's vertical layout, starts a 250 ms `QTimer` that recomputes the stats string from `m_streamingTokenCount` + `QDateTime::currentMSecsSinceEpoch() - m_streamingStartMs`.
- 🤖 **`AIPanel::streamIntoAssistantBubble()`** increments `m_streamingTokenCount` on every received token. Ollama emits one streamed chunk per token (roughly), so this is a close estimate that gets overwritten by the canonical count from `responseStats` after the stream completes.
- 🤖 **`AIPanel::endAssistantBubble()`** stops the timer and `deleteLater()`s the live-stats label.

### Notes
- The 4 Hz refresh rate (250 ms) was chosen so the display feels live but doesn't burn CPU on long responses. Each tick is just a string format + `QLabel::setText()` — sub-millisecond.
- 14 / 14 regression tests pass.
- No new dependencies, no schema changes, no installer changes.

---

## [0.1.29] — 2026-04-26

CI hotfix: `test_palette` was hardcoded against v0.1.26's palette and failed on every platform after v0.1.27 introduced per-language accent colours. Updated test assertions to match v0.1.27's intent.

### Fixed
- 🧪 **`test_palette` now passes against the v0.1.27 per-language palette.** Two assertions were checking for hardcoded colour values that v0.1.27's per-language tuning intentionally changed:
  - **C++ secondary keywords (style 16, `SCE_C_WORD2`)**: was asserting `#800080` purple, but v0.1.27's C++ branch sets it to `#267F99` teal (matches VS Code default for type names). Updated assertion to expect teal.
  - **JSON keyword (style 11, `true`/`false`/`null`)**: was asserting generic `#0000FF`, but v0.1.27's JSON branch sets it to `#0451A5` JSON-key blue (matches VS Code default JSON theme). Added a new `NP_JSON_KEYWORD` constant and updated assertion.
- 🚢 **Unblocks v0.1.27 + v0.1.28 release pipeline.** Both releases compiled cleanly on every platform but failed the regression suite at the test_palette step → release-publish job was skipped → no GitHub release published. v0.1.29 contains both the v0.1.27 lexer overhaul and the v0.1.28 dark-theme palette fix bundled with this CI fix, so the in-app updater will pull this directly (skipping v0.1.27 and v0.1.28 which never published).

### Notes
- **No code changes** — same per-language palettes from v0.1.27 / v0.1.28, same lexer dispatch, same comprehensive keyword sets. Only the test assertions were updated to match the new palette intent.
- **Dark theme palette fixes from v0.1.28 are bundled** (Lua / Perl / D / Ruby readability).
- **All 6 v0.1.26 lexer comprehensive keyword sets** from v0.1.27 are bundled.
- 14 / 14 regression tests pass.

---

## [0.1.28] — 2026-04-26

Hotfix for v0.1.27's dark-theme palette readability bugs. Four languages were assigned dark-only colour values that became unreadable on `#1E1E1E` background (e.g. Lua navy `#000080` is invisible on dark grey). Fixed with proper 3-way `monokai / dark / light` differentiation.

### Fixed
- 🌙 **Lua keywords readable on dark theme.** Was using `#000080` navy on both dark and light. Light theme keeps the classic navy (matches lua.org); dark theme now uses `#4FC1FF` (the bright Lua-blue lua.org actually uses on its dark code blocks). Light navy stays unchanged.
- 🌙 **Perl keywords readable on dark theme.** Was using `#39457E` camel-blue on both. Light theme keeps the perl.org brand colour; dark theme uses VS Code's `#569CD6` keyword blue with `#9CDCFE` for secondary keywords.
- 🌙 **D keywords readable on dark theme.** Was using `#B03A2E` brick-red on both. Light theme keeps the dlang.org brand red; dark theme uses `#FF6E6E` coral plus `#4EC9B0` teal for std-lib types.
- 🌙 **Ruby keywords softer on dark theme.** Was using `#CC342D` ruby-brand red on both, which works on light but burns the eyes on dark. Light theme keeps the brand red; dark theme uses `#FF7B72` (VS Code's ruby grammar default — softer salmon).
- 🌙 **All 23 per-language palette branches audited** for proper dark/light/monokai compatibility. Every keyword + type colour now has explicit values for all three themes (or shares a colour deliberately, like Go's `#00ADD8` cyan which works on both backgrounds).

### Notes
- Languages NOT in the per-language switch (TCL / Diff / Fortran / Verilog / VHDL / TeX / PostScript / POV / Spice / AVS / Properties / PO / IntelHex / SREC / Octave / Matlab / IDL / MASM / NASM / ASM) fall back to the generic blue+purple palette which was already 3-way themed correctly.
- No code changes outside `src/npp_palette.cpp` — same 14 lexers, same keyword sets, same lexer dispatch. Only colour values updated.

---

## [0.1.27] — 2026-04-26

Comprehensive lexer + palette overhaul covering all 44+ languages Notepatra supports. Fixes the v0.1.26 PowerShell user complaint ("not highlighting properly") and applies the same level of polish to every other language.

### Added
- 🎨 **Per-language accent palettes for 23 languages** in `src/npp_palette.cpp`. Each language now has visually distinct keyword + type colours that match the language's home IDE / docs site:
  - **Rust** → rust-amber `#DEA584` keywords (rust-analyzer / IntelliJ Rust default)
  - **Go** → Go-logo cyan `#00ADD8` keywords (go.dev playground)
  - **Swift** → Xcode pink `#FC5FA3` keywords + Swift orange `#F05138` for attributes
  - **Kotlin** → Darcula orange `#CC7832` keywords + gold `#FFC66D` types
  - **TypeScript / JavaScript / C / C++ / C# / SQL** → VS Code Dark+/Light+ defaults
  - **Java** → IntelliJ navy keywords / Darcula orange in dark
  - **HTML / PHP / CSS / XML** → tag/attribute orange-blue split
  - **JSON / YAML** → JSON-key blue
  - **Python** → blue keywords + teal types
  - **Ruby** → ruby-red `#CC342D`
  - **Perl** → camel-blue
  - **Lua** → navy
  - **Bash / Batch / CoffeeScript / D / Markdown / Pascal / CMake / Makefile** → tuned per-language
  - 20+ niche languages (TCL / Diff / Fortran / Verilog / VHDL / TeX / etc.) fall back to the generic blue+purple palette which always looked fine.
- 🎨 **5 new style-kind matchers** in `npp_palette.cpp` apply colours to lexer styles that previously fell through to plain text:
  - `variable` (PowerShell `$var`, Bash `$var`)
  - `cmdlet` (PowerShell `Get-Process` etc.)
  - `alias` (PowerShell `ls`, `gci`, `iex` etc.)
  - `here-string` (PowerShell `@"..."@`, Ruby/Perl heredocs)
  - `comment doc keyword` (`@param`, `@return`, `.SYNOPSIS`, `- Parameter:`)
  - `identifier` (modern IDE convention: soft accent rather than plain black/white)
- 🎨 **Comprehensive keyword sets** for the 6 v0.1.26 lexers, sourced from official language references and verified against rustdoc / go.dev / docs.swift.org / typescriptlang.org / kotlinlang.org / Microsoft PowerShell docs:
  - **PowerShell**: 5 keyword sets — 47 statement keywords; 60+ comparison operators (case-sensitive `c-` and case-insensitive `i-` variants); 87 cmdlet verbs (full Microsoft Approved Verbs list); ~120 cmdlet aliases (`ls cd cp mv rm cat ps gci iex` etc.); ~80 common cmdlets (`Where-Object`, `Get-Process`, `Set-Content`) plus .NET type names for `[type]` literal highlighting.
  - **Rust**: strict + reserved + 2024-edition keywords (`gen`, `union`); comprehensive std-lib types (`Vec Option Result Box Rc Arc Mutex`), trait set (`Send Sync Sized Copy Clone Drop Default Iterator IntoIterator FromIterator From Into TryFrom AsRef Deref`), conversion + comparison + arithmetic-operator traits.
  - **Go**: exactly 25 reserved words alphabetically; predeclared identifiers including Go 1.18+ generics (`any`, `comparable`) and Go 1.21+ promotions (`clear`, `min`, `max`).
  - **Swift**: Swift 6 keywords across all categories (declaration / statement / expression / pattern / concurrency / macros / ownership); std-lib types (`Bool Int String Array Optional Result Sequence Collection Codable Sendable Task Actor`); doc-comment keywords (`Parameter Returns Throws Note Warning`); SwiftUI property wrappers (`State Binding ObservedObject Published @ViewBuilder`).
  - **TypeScript**: ES reserved + TS-specific (`interface type as is asserts infer satisfies accessor using intrinsic readonly keyof never unknown`); comprehensive utility types (`Record Partial Required Readonly Pick Omit Exclude Extract NonNullable Awaited Uppercase Lowercase`); typed-array constructors; common DOM globals.
  - **Kotlin**: hard + soft + modifier keywords across all three categories (`val var fun when sealed data inline crossinline lateinit suspend`); std-lib types including unsigned arrays (`UByteArray UShortArray UIntArray ULongArray`), coroutines (`Job Deferred Flow Channel CoroutineScope Dispatchers`); KDoc tags.

### Fixed
- 🪟 **PowerShell highlighting now actually works.** The user reported `.ps1` files weren't highlighting properly even though v0.1.26 added a PowerShell lexer. Root cause: `LexerPowerShell` produces SCE_POWERSHELL_VARIABLE / CMDLET / ALIAS / HERE_STRING styles, but `applyNotepadPlusPalette()` only knew about generic style names like "keyword" / "comment" / "string" — anything PowerShell-specific fell through to default text colour. Now the palette recognises `variable`, `cmdlet`, `alias`, `here-string`, and `comment doc keyword` substrings in `description()` strings, giving every PowerShell style a distinct colour. Same fix benefits Bash (`$var` variables now highlighted) and any future custom lexer that uses these style kinds.
- 🎨 **Identifier styling improved across every lexer.** Previously identifiers fell through to plain text colour (black on light, white on dark), making them blend with operators and brackets. Now they get a soft accent — `#9CDCFE` on dark, `#001080` on light, matching VS Code's identifier colour. Better visual hierarchy across all 44 languages with zero per-language code changes (purely a generic-matcher addition).

### Notes
- **No behaviour change for non-keyword content.** Strings, numbers, comments, operators, regex literals, decorators, attributes, classes, functions all keep their existing v0.1.26 colours. Only keyword + type accents are tuned per language.
- **Tests**: 14/14 regression tests pass, including `test_lexers_v0125` (86 assertions) which validates the comprehensive keyword sets for each of the 6 new lexers.
- **No new dependencies, no schema changes, no installer changes.** Pure source-side polish.

---

## [0.1.26] — 2026-04-25

Major lexer + terminal + AI panel polish release. Six new language lexers (PowerShell, Rust, Go, Swift, TypeScript, Kotlin), 16 additional language extensions added, terminal upgraded with full 256-colour and 24-bit truecolour support plus italic/faint/strikethrough, AI panel gets per-response tokens + elapsed time stats, Coding Mode "Think" checkbox now greys out instead of vanishing, mystery circle in input bar suppressed.

### Added
- 🎨 **Six new lexer subclasses** for languages QScintilla doesn't ship lexers for. Each fills a real-world UX gap where Notepatra was previously routing files to the wrong lexer:
  - `LexerPowerShell` (subclass `QsciLexer`, wraps Scintilla `SCLEX_POWERSHELL` lexer id 88) — `.ps1` / `.psm1` / `.psd1` files now get proper PowerShell syntax highlighting (variables `$var`, here-strings `@"..."@`, cmdlets `Get-Process`, comparison operators `-eq -ne -lt -gt`). **Was previously highlighted as Batch (cmd.exe) which is catastrophically wrong** — `REM` was treated as a comment in PowerShell files, `$variables` weren't recognised at all.
  - `LexerRust` (subclass `QsciLexerCPP`) — `.rs` files. Rust keywords `fn`, `let`, `mut`, `impl`, `pub`, `crate`, `match`, `async`, `await`, `dyn`, `unsafe`, `where` and standard-library types (`Vec`, `Option`, `Result`, `Box`, `Rc`, `Arc`, `Mutex`, `Send`, `Sync`, etc.) are now highlighted. Was previously rendered as plain identifiers under the C++ lexer.
  - `LexerGo` (subclass `QsciLexerCPP`) — `.go` files. Go's 25 keywords (`func`, `package`, `import`, `defer`, `go`, `chan`, `interface`, `select`, `fallthrough`, etc.) plus predeclared identifiers (`true`, `false`, `nil`, `iota`, `make`, `new`, `len`, `cap`, `append`, `copy`, `panic`, `recover`).
  - `LexerSwift` (subclass `QsciLexerCPP`) — `.swift` files. Swift 6 keywords including concurrency (`actor`, `async`, `distributed`, `isolated`), declarations (`func`, `var`, `let`, `class`, `struct`, `protocol`, `extension`), pattern matching (`guard`, `where`), and standard-library types (`Bool`, `Int`, `String`, `Optional`, `Array`, `Dictionary`, `Result`).
  - `LexerTypeScript` (subclass `QsciLexerJavaScript`) — `.ts` / `.tsx` / `.mts` / `.cts` files. TypeScript-only keywords (`interface`, `type`, `as`, `is`, `readonly`, `keyof`, `never`, `unknown`, `infer`, `satisfies`) plus utility types (`Partial`, `Required`, `Pick`, `Omit`, `Record`, `Awaited`).
  - `LexerKotlin` (subclass `QsciLexerJava`) — `.kt` / `.kts` / `.ktm` files. Kotlin hard + soft + modifier keywords (`fun`, `val`, `var`, `data`, `sealed`, `when`, `suspend`, `inline`, `crossinline`, `companion`, `lateinit`, `tailrec`).
- 🎨 **16 new language extensions** routed to closest-fit existing lexer with custom keyword overrides where impactful:
  - Web / mobile: `.dart` (JavaScript)
  - Systems / native: `.zig`, `.zon`, `.vlang`, `.odin` (C++)
  - JVM: `.scala`, `.sc`, `.groovy`, `.gradle` (Java) — `.kt` / `.kts` now go to LexerKotlin
  - Functional: `.hs`, `.lhs` (Bash), `.ml`, `.mli` (Bash), `.fs`, `.fsx`, `.fsi` (C#), `.clj`, `.cljs`, `.cljc`, `.edn` (Lua), `.elm` (Bash)
  - Scripting: `.nim`, `.nims` (Python), `.jl` (Python), `.awk` (Bash), `.cr` (Ruby)
  - Erlang ecosystem: `.ex`, `.exs` (Ruby), `.erl`, `.hrl` (Perl)
- 🎨 **`.r` files now route to Bash lexer** (was Octave). R uses `#` comments which Bash handles correctly. A dedicated R lexer with `<-`, `%>%`, and language-specific keywords is planned for v0.1.27+.
- 📺 **Terminal: 256-colour palette support** (`38;5;N` for FG, `48;5;N` for BG). Generates the xterm 256-colour cube (16-231) + grayscale ramp (232-255). Tools that use this: `bat`, `eza`, `fzf`, `delta`, `gh`, `rich`, modern `cargo`/`npm`. Previously these tools printed `38;5;N` fragments as literal text in Notepatra's terminal — now they render as proper colours.
- 📺 **Terminal: 24-bit truecolour support** (`38;2;R;G;B` for FG, `48;2;R;G;B` for BG). Channel values clamped to `[0, 255]`. Modern CLIs increasingly emit truecolour by default.
- 📺 **Terminal: italic (`3`)**, **faint (`2`, rendered as `opacity: 0.6`)**, **strikethrough (`9`)** SGR codes now render correctly.
- 📺 **Terminal: cancel-attribute codes** (`22` cancel bold/faint, `23` not-italic, `24` not-underline, `29` not-strike, `39` default FG, `49` default BG). Tools that toggle attributes mid-line (e.g. `man`, `git diff`) now render correctly without "stuck" styling.
- 🤖 **AI Assistant: per-response tokens + elapsed time** displayed in every assistant bubble header. Format: `1234 tok · 123.4 tok/s · 2.3 s`. Captured from Ollama's `eval_count` / `prompt_eval_count` / `total_duration` fields and OpenAI-compatible `usage.completion_tokens` / `usage.prompt_tokens`. Wall-clock elapsed time is measured via `QDateTime::currentMSecsSinceEpoch()` between `generate()` and `finished()`, so it works on every backend regardless of whether stats are reported. Tokens-per-second is only shown for runs > 200 ms (avoids divide-by-tiny-number noise).
- 🧪 **Two new regression test suites** with 113 total assertions:
  - `test_lexers_v0125.cpp` (86 assertions) — verifies each new lexer reports the correct `language()` name, `lexer()` Scintilla name (PowerShell only), and non-empty keyword sets containing language-specific keywords. Verifies extension map routes `.ps1`, `.rs`, `.go`, `.swift`, `.kt`, `.ts`, etc. to the right language. Verifies `createLexerForLanguage()` returns the correct subclass.
  - `test_terminal_ansi.cpp` (27 assertions) — verifies `ansiToHtml()` handles 16-colour FG/BG, bright FG/BG, bold, italic, faint, strikethrough, underline, cancel codes (22/23/24/29), 256-colour palette (cube origin, grayscale endpoints, mid-cube), truecolour with channel clamping, real-world `bat`-style 38;5;N keyword highlighting, reset between sequences, unknown CSI sequences (J, H) not breaking the parser, HTML escaping preserved for `<`, `>`, `&`.

### Fixed
- 🪟 **Windows: `Think` checkbox no longer disappears when Coding Mode is enabled.** Previously `setVisible(!checked)` was called on the thinking checkbox when Coding Mode toggled on, which made it vanish — confusing UX. Now the checkbox stays visible but `setEnabled(!checked)` greys it out, and the tooltip explains why ("Disabled while Coding Mode is on — Coding Mode forces code-only output, so reasoning blocks would interfere with the [Apply] button paste"). Coding Mode behaviour itself is byte-identical to v0.1.25.
- 🪟 **Windows: mystery circle in AI input bar suppressed.** `m_customInput->setCornerWidget(nullptr)` removes Qt's default scroll-area corner widget which the Windows native style was painting as a small grey dot at the bottom-right of the input box. Plus zero-height styling on the vertical scrollbar's add/sub-line buttons to silence any size-grip remnant.
- 📏 **Documentation: README and website now show actual v0.1.25 release asset sizes** instead of over-promoted estimates. 6 size strings corrected across README + 6 across website. Added a clear "Download size vs installed size" callout: download is the `.msi` / `.dmg` / `.tar.gz` file, installed footprint on Windows is ~75-85 MB because the MSI extracts bundled Qt5 + QScintilla DLLs out of the compressed payload (normal for any Qt-based installer). Previously: Linux x64 was advertised at 2.9 MB, actually 2.8; macOS DMG at 26.7 MB, actually 25.5; Windows MSI at 45.6 MB, actually 43.5; etc.

### Refactored
- 🤖 **`OllamaClient::generate()` now records start time via `QDateTime::currentMSecsSinceEpoch()`** and emits a new `responseStats(int promptTokens, int evalTokens, qint64 elapsedMs)` signal alongside `finished(QString)`. Token counts default to `-1` if the backend doesn't report them; elapsed time is always populated.
- 🤖 **`AIPanel::ChatMessage` struct** gains `promptTokens`, `evalTokens`, `elapsedMs` fields. `renderTranscript()` reads them and renders the stats line in the assistant bubble header when populated.

### Notes
- **No behaviour change for Coding Mode users.** `CodingStrict` intent prompt remains byte-identical to v0.1.25. Coding Mode + any quick-action still produces code-only output, preserved indentation, no markdown fences, ready to paste.
- **No behaviour change for non-tool-calling models** (Llama 3.2, Gemma 2, Phi-3.5, Claude, GPT-4) which were already chatting normally in v0.1.25.
- **Anti-tool-call system prompt layer** from v0.1.25 retained. Combined with the v0.1.26 lexer fixes, AI-generated code now opens with proper highlighting via the [Apply] flow regardless of language.

---

## [0.1.25] — 2026-04-25

AI Assistant prompt-engineering overhaul. Fixes a long-standing failure where tool-calling fine-tuned models — Qwen3 / Qwen3.5 (all sizes) / Hermes-3 / Llama 3.1+ Instruct / Mistral Large / Command R / GLM-4 / GPT-OSS — would respond to casual chat input like `hi` with hallucinated JSON tool calls (`{"command": "echo ...", "output": "..."}`) instead of greeting back. Root cause was a combination of (a) no anti-tool-call instruction in the system prompt, (b) workspace context being attached to every request including casual greetings, and (c) the workspace block header literally beginning with `# Workspace context` which tool-calling models pattern-matched as an agent-framework prompt and decided to respond in tool-call format.

### Added
- 🤖 **`src/ai_systemprompt.{h,cpp}` — layered system-prompt builder.** Replaces the old binary "chat prompt vs Coding Mode prompt" with a 4-layer composition: identity + anti-tool-call + mode-specific + language hint. Pure functions, unit-testable, no QtWidgets dependency.
- 🤖 **`AiSystemPrompt::Intent` enum** — `Chat`, `Explain`, `Transform`, `CodingStrict`. Coding Mode now maps to `CodingStrict` with a byte-identical prompt body to v0.1.24's Coding Mode prompt — existing Coding Mode users see no behaviour change. Quick-action buttons (`explain` / `bugs` / `docs`) map to `Explain`; (`refactor` / `optimize` / `tests` / `comment` / `translate`) map to `Transform`; `custom` action with Coding Mode OFF maps to `Chat`.
- 🤖 **Anti-tool-call layer** in every system prompt: explicitly tells the model "this is a chat interface with no executable tools", names the forbidden output shapes (`{"command":...,"output":...}` and `{"name":...,"arguments":...}`), and instructs the model to describe what it would do in plain language instead of producing tool calls. Adds ~30 tokens per request — harmless for non-tool-calling models (Llama 3.2, Gemma 2, Phi-3.5, Claude, GPT-4) which ignore the redundant instruction.
- 🤖 **`AiSystemPrompt::shouldAttachWorkspace()` heuristic gate** for the workspace-context block. Returns `false` for: Coding Mode (code-only output doesn't need project tree), Explain/Transform with a non-empty selection (selection IS the context), Chat with a non-empty selection (focus on selection), Chat with a casual short message ("hi", "thanks", "ok"). Returns `true` for project-level questions detected via project keywords (`project|workspace|codebase|directory|folder|repo|files|tree`) or code-shape signals (`{}();=` punctuation, code keywords like `class`/`function`/`def`/`import`, file-extension mentions). Default conservative: when in doubt, skip — the anti-tool-call layer catches any drift.

### Fixed
- 🤖 **Casual chat ("hi") with `qwen3.5:0.8b` / `qwen3.5:2b` / Qwen3 / Hermes / Llama 3.1+ no longer produces `{"command":...,"output":...}` JSON tool calls.** The previous prompt sent the workspace context block on every message, including bare greetings. Tool-calling models pattern-matched the agent-frame-shaped header and emitted JSON because that's what their training data taught them to do. With the new builder + workspace gate + anti-tool-call layer, a casual `hi` now gets a plain-language `Hello! How can I help with your code?` response across every model family tested (Qwen3.5 0.8B/2B/4B/9B, Llama 3.1, Hermes-3, plus the existing-working Llama 3.2 / Gemma 2 / Claude path).
- 🤖 **Workspace context header rephrased** from `# Workspace context (for reference — do not echo back)` to `[Project info -- background context for the user's question, not a command]`. Less "agent frame"-shaped, less likely to trigger tool-call mode in models that pattern-match on common agent-framework prompt structures (LangChain, ReAct, OpenAI tools, Anthropic tools).
- 🤖 **Reduced wasted prompt tokens for casual chat.** Previously every message got the workspace block prepended (often 1-3 KB of file-tree + open-tab content). For `hi` / `thanks` / `ok` and similar short conversational replies, the block is no longer attached — typical reduction is 1-3 KB per message which translates to faster TTFT (time-to-first-token) and lower latency on small local models.

### Notes
- **No behaviour change for Coding Mode users.** `CodingStrict` intent prompt is byte-identical to the previous Coding Mode prompt. Coding Mode + any quick-action still produces code-only output with preserved indentation, no markdown fences, ready to paste. Anti-tool-call layer is added as cheap insurance but doesn't affect code output (code != tool calls).
- **No behaviour change for `Explain` / `Transform` quick-actions on selected code.** The selection is still treated as the focal context; the workspace block is now correctly skipped (it was redundant noise before — the model only needed to look at the selection).
- **Project-level chat ("show me my files", "what's in this codebase?") still gets workspace context.** The heuristic detects project keywords and flips `shouldAttachWorkspace()` to true.
- **No change to thinking-mode handling.** The `Think` checkbox still defaults OFF, `/no_think` is still appended to the system prompt for thinking-capable models (Qwen3, Qwen3.5, DeepSeek-R1, GLM-4-Plus). That code path (`src/ollama.cpp::generate()`) is untouched.
- **No change to vision/multimodal handling.** Image attachments via `imagesBase64` still work identically; the anti-tool-call layer applies to text output regardless of input modality.
- **No version-info or installer changes.** Same Windows / Linux / macOS binaries as v0.1.24 except for the AI panel behaviour. The Windows mojibake fixes from v0.1.24 are bundled here too (FileDescription, NSIS LegalCopyright, install.ps1 UTF-8 console).

---

## [0.1.24] — 2026-04-25

Windows-only mojibake cleanup. Two distinct UTF-8-vs-codepage bugs that surfaced on a fresh Windows 11 install: the file-association description showing `Notepatra â€" native code editor` in Explorer's "Open with" menu, and the `irm | iex` PowerShell installer banner rendering box-drawing chars as `â`/`âˆ` garbage.

### Fixed
- 🪟 **"Open with" menu no longer shows `Notepatra â€" native code editor`.** Root cause: `resources/notepatra.rc` was saved as UTF-8 (no BOM) and contained two non-ASCII characters in the resource strings — an em-dash `—` (UTF-8 `0xE2 0x80 0x94`) in `FileDescription` and a copyright sign `©` (UTF-8 `0xC2 0xA9`) in `LegalCopyright`. The Microsoft Resource Compiler (`rc.exe`) defaults to the system codepage (cp1252) when reading source files without a BOM, so each multi-byte UTF-8 sequence got reinterpreted as multiple cp1252 chars (`â€"` for the em-dash, `Â©` for the copyright). Those mojibake bytes then got transcoded to UTF-16 and embedded in the `VERSIONINFO` block — which Windows Explorer reads as Unicode and displays verbatim. Fixed by switching both strings to ASCII-only and dropping the em-dash entirely (no hyphen substitute either — the natural-language phrase reads fine without a separator): `Notepatra native code editor for the AI era` and `Copyright 2026 Prateek Singh. GPL-3.0.`. ASCII bytes survive any codepage interpretation untouched.
- 🪟 **`irm https://notepatra.org/install.ps1 | iex` banner no longer renders as `â` garbage.** Two-part fix in `docs/install.ps1`:
  1. Set `[Console]::OutputEncoding = [System.Text.Encoding]::UTF8` and `$OutputEncoding = [System.Text.Encoding]::UTF8` near the top of the script (wrapped in `try {} catch {}` so it degrades gracefully on legacy PowerShell hosts). Without this, Windows PowerShell 5.1 — which is what `irm | iex` actually runs in on a default Win11 box — falls back to the legacy OEM codepage for `Write-Host` output, mangling every multi-byte UTF-8 sequence in the script's strings (the box banner, the em-dashes in warning messages, the final `✅` success line).
  2. Belt-and-suspenders: replaced the Unicode box-drawing banner (`╔═╗║╚═╝`) with ASCII (`+===+|+`). Even if the encoding setup fails on some exotic PowerShell host, the banner stays readable.

### Notes
- Linux / macOS users are unaffected. The `.rc` file is only compiled on Windows targets, and `install.sh` runs in UTF-8 terminals by default on those platforms.
- This is a small release: no C++ source changes, no behaviour changes, no schema changes. Just two text-encoding fixes that close out the Windows polish thread that started in v0.1.20.

---

## [0.1.23] — 2026-04-25

Critical dark-theme fix on top of v0.1.22. Users with `Config::theme = "System"` on a dark OS got dark app chrome but a white editor body inside Editor / SQL Formatter / JSON / HTML / Bracket / Markdown panels — visible in the user's screenshot as a glaring white block under the dark "SQL Formatter" header.

### Fixed
- 🌙 **Editor body no longer paints white on dark theme when `theme = "System"`.** `Config::theme` stays as the literal user preference forever (we don't rewrite "System" → "Dark"/"Light" at startup so the next launch can re-detect the OS preference). Chrome stylesheets went through `applyThemeToAll(resolveTheme(name))` which DID resolve "System" — but `npIsDarkTheme()`, `applyNotepadPlusPalette()`, and `Editor::applyLexer()` compared `Config::theme` directly against `"Dark"`. `"System" == "Dark"` is false → every "is this dark?" check fell through to LIGHT-mode colours. Result: dark chrome, white editor.
- 🌙 **`theme_detect.h::npResolvedThemeName()` introduced** — returns "Light" / "Dark" / "Monokai" by resolving "System" via `detectSystemTheme()`. `npIsDarkTheme()` now uses it. Every panel that reads `Config::theme` for lexer paint now resolves first.
- 🌙 **`Editor::applyLexer()` no longer hardcodes `setPaper(QColor("#FFFFFF"))`** — paper now tracks the resolved theme so Editor instances paint dark on dark.

### Notes
- Linux user perspective: nothing changes if you're on an explicit "Light"/"Dark"/"Monokai" theme; the bug only affected "System".
- Windows / macOS user perspective: same — only "System" theme on a dark OS was affected.

---

## [0.1.22] — 2026-04-25

UI polish release for Windows. v0.1.21 introduced explicit `setSpacing()` to fix layout collisions, but the user's Windows screenshots showed several remaining truncation bugs that needed sizing fixes too. This release bundles those.

### Fixed
- 🪟 **AI dock close button no longer renders as `âœ•` mojibake on Windows.** The previous Unicode glyph (`U+2715`) wasn't in every default Windows font's coverage, so it fell back to UTF-8-bytes-as-CP1252 garbage. Switched to `QStyle::SP_TitleBarCloseButton` — the OS draws its own X icon (the same one Qt uses on its window decorations), guaranteed to render. Same fix for the Compare ✕ Close button: standard icon + plain ASCII "Close" text.
- 🪟 **Tool-panel top-line headers no longer clip on Windows.** Every tool-panel header (`SQL Formatter`, `Terminal`, `Function List`, `SOURCE CONTROL`, JSON / HTML / Bracket title, `Markdown Preview`, `Search Results`, Compare's left/right file headers) was `setFixedHeight(20-24)` which on Windows' larger font metrics + bold ascenders/descenders left the text overlapping with the row below. Switched all of them to `setMinimumHeight(26-28)` with 4 px top/bottom padding so the label can grow as Windows fonts demand. Linux Fusion / GTK keeps using its shorter computed height.
- 🪟 **Find/Replace buttons no longer truncate on Windows** ("Find All in Current Document" → "Find All in Current"; "Find All in All Opened Documents" → "nd All in All Opene"). `setFixedWidth(170/200)` was tight with Windows fonts; switched to `setMinimumWidth(210/230)` and bumped the dialog floor 580→660 px so buttons grow as needed.
- 🪟 **JSON / HTML / Bracket / SQL Formatter "Copy Output" no longer clips at the right edge** (was rendering "Copv Outout"). Right `contentsMargin` on the button row bumped 8→16 px so the rightmost button stays clear of the panel boundary.
- 🪟 **AI panel error messages no longer truncate at the right edge.** Long URLs in errors like `Error transferring https://api.openai.com/v1/v1/models · server replied:` used to wrap off the right edge; `m_statusLabel` was `setFixedHeight(14)` with no word wrap. Switched to `setWordWrap(true)` + `setMinimumHeight(18)` + `MinimumExpanding` vertical size policy so multi-line errors render in full.
- 🪟 **SQL Formatter Model dropdown no longer shows "ot connected" instead of "(not connected)".** `QComboBox` `setMinimumWidth(150)` was tight; bumped to 200 + `setSizeAdjustPolicy(AdjustToContents)` so the combo also grows for long model names like `llama3.1:70b-instruct-q4_K_M`.

### Notes
- Linux user perspective: nothing changes; layouts / fonts / heights are unaffected by these tweaks.
- macOS user perspective: nothing changes; macOS native font metrics already fit.
- Windows user perspective: every panel's headers, button rows, and the AI / SQL status displays now read in full instead of cropping at the right edge.

---

## [0.1.21] — 2026-04-25

UI polish release. Bundles two Windows-specific layout fixes that landed on `main` after v0.1.20: option-row label/checkbox collisions on every tool panel, and the AI / Compare close ✕ buttons getting clipped on Windows fonts. No Linux or macOS user sees a difference; the Windows behaviour is what changes.

### Fixed
- 🪟 **Tool-panel option rows no longer collide on Windows.** `QHBoxLayout` default spacing is ~6 px on Linux's Fusion / GTK styles but **0 px** on Windows Vista / Windows 11 styles, so any row that didn't call `setSpacing()` rendered fine on Linux and ran widgets together on Windows (the visible bug looked like `"UPPERCASE keywordsIndent:"`). Explicit `setSpacing(8 / 10 / 12)` added on every collision-prone row:
  - SQL Formatter — Dialect / UPPERCASE checkbox / Indent / Format / AI Fix / Copy Output row.
  - JSON / HTML / Bracket formatters (FormatPanel) — Show Diff / Copy Output button row.
  - Compare toolbar — Prev / Next / Recompare / Unlock Editing / Ignore-spaces / Ignore-case / Ignore-empty-lines / Stats / Close.
  - Find/Replace dialog — Find tab options, Replace tab options, Find-In-Files options, Search-Mode group, Mark tab options.
- 🪟 **AI dock close ✕ no longer clips on Windows.** The button used `U+00D7` (×, multiplication sign) at 18 px on a 28×28 button with `0 8px` padding — only 12 px of horizontal room for the glyph, and on Windows fonts the right edge of the × was visibly cropped against the hover background. Switched to `U+2715` (✕, a real X), widened the button to 36×28, zeroed padding, dropped the font to 16 px / weight 600.
- 🪟 **Compare ✕ Close button widened 70 → 84 px.** The fixed width was tight on Windows where button-chrome padding ate into the `"✕ Close"` label.

### Notes
- Linux user perspective: nothing changes; layouts already had ~6 px implicit spacing from Fusion/GTK style.
- macOS user perspective: nothing changes; macOS native style also gives sane defaults.
- Windows user perspective: every option row in the affected panels now reads with consistent gaps between widgets, and ✕ glyphs fully render.

---

## [0.1.20] — 2026-04-24

Follow-up to v0.1.19 focused on two user-reported Windows UX papercuts: double-click opened a new clone per file instead of reusing the running window, and the in-app updater's "Download & install" step stalled on "app already running" because it didn't close Notepatra before handing off to msiexec.

### Added
- 🪟 **Single-instance file-open bridge** — `main.cpp` now probes a per-user `QLocalServer` (`notepatra-<sha1(home)>`) before creating `QApplication`. If a primary is already running, the second invocation forwards its file args + `--line` as JSON and exits in ~220 ms. The primary's `newConnection` handler calls `MainWindow::handleRemoteOpen`, which opens each file as a tab, jumps to line, and `raise()`/`activateWindow()`s the window so the user's double-click feels instant. `-n` / `--new` bypasses both probe and listen for users who genuinely want a second independent window.

### Changed
- 🪟 **Updater Windows install path now closes Notepatra before handoff** — the "Ready to Install" dialog on Windows explicitly says the running copy will close so the installer can replace it, reminds the user to save open files, and the confirm button is relabelled `Close Notepatra & Install`. After `QProcess::startDetached` launches msiexec / setup.exe, `QTimer::singleShot(500, qApp, quit)` quits the app so Windows doesn't refuse the overwrite with "app already running." macOS (DMG drag) and Linux (folder open) paths are untouched — neither holds a handle on the running binary, so no quit is needed.

### Fixed
- 🪟 **"Double-clicking a file spawns a new app window" on Windows** — Explorer / right-click → Open with Notepatra now routes through the single-instance bridge and opens as a new tab in the already-running window.
- 🪟 **"App already running" stall when installing updates from inside Notepatra** — updater now closes the running copy before spawning the installer, so msiexec / NSIS gets a clean shot at `notepatra.exe`.

---

## [0.1.19] — 2026-04-24

Follow-up to v0.1.18 focused on a user-reported Windows-specific Project Search hang + a clean Notepatra wordmark across every OS-level label.

### Added
- 🔎 **Project Search per-file 30-second watchdog** — any single file that takes more than 30 s to open/read/scan is bailed on and the worker moves to the next file. Prevents one pathological file from wedging the whole scan at N % forever. Watchdog is checked inside the per-line streaming loop so large logs exit promptly.
- 🔎 **Live "⏳ stalled on: <path>" diagnostic** — if the scan progress (`done`, `total`) stays unchanged for 20 UI ticks (~2 s), the status label appends the path of any file a worker thread is currently holding. Actionable diagnostic instead of a frozen bar.
- 🔎 **Windows OneDrive / cloud-placeholder skip** — worker calls `GetFileAttributesW()` and skips files with `FILE_ATTRIBUTE_RECALL_ON_OPEN` / `RECALL_ON_DATA_ACCESS` / `OFFLINE`. Cloud-only placeholders never trigger a background WAN download when Search tries to open them. #1 root cause of the "Search froze at 12 %" report.

### Changed
- 🎨 **Comment colour on Light theme**: `#008000` → `#0E8D0E`. More prominent green against Clay paper.
- 🎨 **Comment colour on Dark theme**: `#6A9955` → `#A9B665`. Gruvbox-style olive — warm and distinct against `#1E1E1E` instead of blending with the accent teal. Monokai unchanged.
- 📏 **Progress ticker fires every 4 files** (was every 8) — smoother progress bar motion.
- 🏷️ **"Notepatra" wordmark cleanup** — OS-level labels now read just `Notepatra`, no dashes, no em-dashes, no taglines. Affects: Windows MSI `Description`, NSIS `BrandingText`, `license.rtf` title, docs footer, About dialog, Welcome hero, README.

### Fixed
- 🪟 **Windows Project Search hang around 10-20 %** — two independent causes addressed (OneDrive placeholders triggering WAN downloads, single files holding workers forever). See above.
- 🪟 **Windows unicode mojibake** — em-dashes in installer labels were being read as CP1252 by older Windows views, rendering "Notepatra — Native..." as "Notepatra(her) native...". Replaced em-dashes with ASCII hyphens in every `.wxs` / `.nsi` / `.rtf` string users actually see.

---

## [0.1.18] — 2026-04-24

SQL formatter becomes a real Claude-style AST pretty-printer (11 dialects) · Git panel rewrite turns the "status viewer" into a usable workflow tool · runtime theme switching stops producing dark-on-dark melt in every panel.

### Added
- 🧱 **SQL Claude-style AST pretty-printer** — `format_sql` replaced with an AST walker built on the `sqlparser` crate (v0.52). 11 dialects (ANSI, PostgreSQL, MySQL, SQLite, MS SQL, Snowflake, BigQuery, Redshift, ClickHouse, DuckDB, Hive). Claude-style indentation: `SELECT` columns on their own lines, `JOIN` clauses indented one level, `CASE WHEN` laddered, CTEs broken at commas. UPPERCASE/lowercase preserved through the walk, not a regex pass. Graceful fallback to whitespace normalization on parse error.
- 🤖 **AI Fix button on the SQL panel** — dialect-aware syntax repair. Sends the query + selected dialect to your LLM (Ollama / OpenAI-compatible / llama.cpp) with a constrained prompt: "fix syntax for dialect X, don't rewrite logic, return only the corrected SQL." Streams back inline. Useful for PostgreSQL pasted into MySQL tabs, or syntax errors where the parser message alone is unhelpful.
- 🌳 **Git panel — staged/unstaged tree with inline +/− buttons** per row. Click a file for the diff. Async `QProcess` backend reads `git status --porcelain=v2 --branch` for correct rename/copy/submodule detection.
- 🌳 **Git branch chip with ahead/behind counter** — header shows `main ↑3 ↓1` when diverged; click to see the full branch list.
- 🌳 **Git commit box with Ctrl+Enter** — live line-count indicator, blocks commit with a clear message when nothing is staged.
- 🌳 **Git sync row** — one-click Pull / Push / Fetch with live ahead/behind refresh.
- 🌳 **Git collapsible history + stash menu** — click-to-expand recent commits under the sync row; stash / pop / list / drop with message preserved.
- 🎨 **Runtime theme propagation — `MainWindow::themeChanged()` signal + `onThemeChanged()` slot on every panel** — AI Assistant, Project Search, Terminal, REST Client, Git Panel, Compare (diff), Markdown Preview, Hex Editor. Every panel's stylesheet blocks moved into an `applyPalette()` helper that re-reads `npPalette()` each time. Switch theme → every panel repaints immediately, no restart.
- 🧪 **`test_sqlfmt.cpp`** — 33 assertions across 11 dialects. 28 pass hard, 5 flagged aspirational (parser edge cases `sqlparser` itself doesn't round-trip).

### Changed
- 🧱 **`npc_format_sql` FFI is now 5-arg** — added a `dialect` parameter (default `"ansi"` preserves prior behavior). Callers that used the 4-arg form need to pass a dialect string or accept the ANSI default.

### Fixed
- 🎨 **Dark-on-dark melt in REST status badge, Git branch chip, Project Search scroll area** when switching themes at runtime — the cached palette fields weren't being refreshed, so the new palette's text ran against the old background. `onThemeChanged()` slots now re-cache the fields before re-styling.
- 🌳 **GitPanel rename/copy/submodule detection** — the old status parser used `git status --porcelain` (v1) which loses rename-target info. Switched to porcelain v2.

### Internal
- 🧪 **`ctest -j` is now 12/12 pass in 1.3 s** — added `test_sqlfmt` as the 12th test.
- 🦀 **Rust `sqlparser` crate added to `rust-core/Cargo.toml`** (v0.52). `rust_core` static lib linked by every test target that touches SQL formatting (`test_sqlfmt`, and transitively `test_ai_fix`).

---

## [0.1.17] — 2026-04-24

Quality-and-correctness pass on the two most-used features: **Project Search** (latent bug preventing it from running at all) and **updates** (previously dumped you at the GitHub release page — now it's Notepad++-style one-click download with SHA-256 verification and native-installer handoff).

### Added
- 🔄 **Safe in-app updater** — `src/updater.{h,cpp}`, ~360 lines. `pickAssetForPlatform()` picks the right artifact per OS/arch (Linux AppImage, macOS DMG, Windows MSI with NSIS/portable-zip fallbacks). Stream-downloads to `~/Downloads/<name>.part`, fetches `SHA256SUMS`, verifies, POSIX-atomic-renames `.part` → final name, hands off to the OS installer (`msiexec /i` on Windows, Finder drag on macOS, opens Downloads on Linux). **Running binary is NEVER modified by Notepatra itself** — only the OS installer you click through may replace it. 18-case regression test covers the asset picker + SHA256SUMS parser (including malformed hashes, `.sig` exclusion, no-false-positive substring matches).
- 🔎 **Project Search honest 0→100% progress bar** — linear from `scanned / total`, no bouncing. Full live status line: `Searching — 48 / 212 files (22%) · 28,340 lines · 3 matches · 180 ms elapsed`.
- 🔎 **Project Search live-ticking elapsed time** — 10 Hz UI timer refreshes elapsed-ms between worker events so it visibly scrolls instead of jumping per-file.
- 🔎 **Project Search rolling elapsed format** — ms → s → min → h automatically.
- 🔎 **Project Search page-level scroll** — whole tab lives in a `QScrollArea`, match tree grows to fit content, page scrollbar takes over. One scroll, not two. Matches VS Code / Sublime.
- 🔎 **Project Search right-click context menu** on a match: Copy location (path:line:col), Copy full path, Copy match line text. Parent rows show full absolute paths.
- 🔎 **Project Search instant Cancel** — immediate "Cancelling…" feedback, worker bails at next `m_cancel.load()` checkpoint, post-cancel events ignored via phase guard so a tail event can't resume the UI.
- 🧩 **Help menu direct GitHub links** — Notepatra on GitHub, Latest Release, Report an Issue.
- 🎨 **Website vertical-timeline release cards** — every release before the latest one is a one-line row; click-to-expand. Keyboard accessible (Enter/Space).
- 🧪 **`test_updater.cpp`** (18 cases) + **`test_projectsearch_ui.cpp`** (5 headless UI assertions).

### Changed
- 💬 **AI Assistant chat bubbles rewritten as real Qt widgets** — previously rendered as HTML inside a `QTextBrowser`, which collapsed into the dark background on dark themes. Now `QFrame`-based bubbles with palette-driven backgrounds. Multi-line `QPlainTextEdit` input with Enter/Shift+Enter. Close (×) button on the dock that hides but preserves the session.
- 🪟 **Windows MSI / NSIS / portable-zip register the "Edit with Notepatra" right-click shell menu** — HKCU-only, no admin. Bundled `register-associations.bat` / `unregister-associations.bat` for portable-zip users.
- ✍️ **Dropped the "Notepad++ alternative" framing** site-wide — Notepatra is an original product in its own right.
- 📏 **Honest download sizes** — ~4 MB bare binary (not the previous blanket "5 MB"). Per-platform: ~2 MB Linux tar.gz · ~22 MB macOS DMG · ~40 MB Windows MSI/zip.
- 🎨 **Holistic theme pass** — REST Client, Terminal chrome, Find/Replace, SQL panel all wired to the central `npPalette()`.

### Fixed
- 🔎 **Project Search worker was never called** — `QMetaObject::invokeMethod(m_worker, "search", Q_ARG(ProjectSearchWorker::Params, p))` was silently failing because the type-name string `"ProjectSearchWorker::Params"` didn't match the slot's unqualified `"Params"`. Qt logged the mismatch to stderr; the search simply never ran. Switched to the lambda overload. Every search from the UI now actually runs.
- 🔎 **Ctrl+Shift+F (Find in Files) wired correctly** — menu said "Find in Files…" but called `showFind()` (tab 0) instead of `showFindInFiles()` (tab 2). One-char copy-paste bug, silent for a month.
- 🍎 **macOS TLS failure in the updater** — `macdeployqt` doesn't copy `libssl.3.dylib` / `libcrypto.3.dylib`, so `QNetworkAccessManager` couldn't reach `https://github.com`. CI now Homebrew-installs `openssl@3`, copies the dylibs into the bundle, runs `install_name_tool` to rewrite `@rpath/libssl.3.dylib` → `@executable_path/../Frameworks/libssl.3.dylib` + updates the `QtNetwork.framework` install names.
- 🪟 **Windows TLS failure in the updater** — OpenSSL DLLs weren't bundled by `windeployqt`. CI now downloads `openssl-1.1.x-Win64` from FireDaemon (after aqtinstall `tools_openssl_x64` was removed from Qt's repo and Chocolatey `openssl.light` was also removed) and copies `libssl-1_1-x64.dll` / `libcrypto-1_1-x64.dll` alongside `notepatra.exe`.
- 🧹 **Daily `docs/stats.json` workflow deleted** — was red for weeks with `E2BIG` (`$RELEASES_JSON` crossing `ARG_MAX` when passed via argv). The site's download counter reads the GitHub API at page-load; nothing consumed `stats.json` anyway.
- 🧾 **About dialog** — removed Don Ho mention per user request; trimmed to website + source links only (removed Releases / Issues links — those belong in Help menu).

### Internal
- 🧪 **`ctest -j`** up to 11/11 pass (`test_projectsearch` 27 + `test_updater` 18 + `test_projectsearch_ui` 5 added).

---

## [0.1.16] — 2026-04-20

AI Assistant becomes a proper side-dock · Project Search finally lives up to "Rust-powered" with a 10–50× speedup · terminal runs `claude` / `codex` / REPLs inline via PTY · CI back to green.

### Added
- 🤖 **AI Assistant lives in a right-side dock** (`Ctrl+Shift+A`) — persistent chat that survives tab switches. No more spawning a new editor tab per session; one conversation, always in the same place.
- 🤖 **Whole-workspace awareness** — every prompt carries the selection (or full file), every other open editor tab, the workspace root, AND a flat listing of every file under it. The AI can reason about files you haven't opened, modern AI-assistant style. Budget-capped so small 3B models don't overflow. Skips `.git` / `node_modules` / `target` / `dist` / `__pycache__`.
- 🤖 **Coding Mode morphs the whole panel** — top strip turns accent-green with a "⌘ Coding Mode" badge + accent underline; chat body flips to monospace; quick-action grid and Insert/Replace/Copy row hide for a clean chat view. Chat history is preserved across toggles (not reset).
- 🤖 **Per-code-block "⧉ Copy code" buttons** inside every assistant reply — copy just that snippet, not the whole message. Plus a whole-response pill in each bubble header.
- 🖥️ **Terminal runs interactive CLIs inline via PTY** — `claude`, `codex`, `aider`, `gh`, `python` / `ipython`, `node`, `ssh`, `mosh`, `psql`, `mysql`, `sqlite3`, `gdb`, `lldb` now get a real TTY via `script(1)` wrapping. Input box flips to stdin-feed mode; prompt changes to `<cmd> ▷` so the mode is obvious.
- 🔎 **Rust aho-corasick wired into Project Search** — literal searches on files ≤ 8 MB go through `RustCore::findAll()` (the same aho-corasick crate ripgrep uses), mapping byte-offsets to `(line, col)` via an `upper_bound` over a pre-built line-start index. 5–50× faster than the old C++ line loop.
- 🔎 **Parallel file scanning** via `QtConcurrent::blockingMap` — Project Search now uses every CPU core. On a 4-core laptop ~3–4× faster than the serial version.
- 🎉 **Welcome tab shows the Notepatra logo** above the headline. `loadWelcomeLogo()` falls back through `QIcon::fromTheme("notepatra")` → exe-relative paths → `~/.local/share/icons/hicolor/*/apps/notepatra.png`.

### Changed
- 🎨 **AI panel header declutter** — removed redundant "Backend:" / "Model:" labels; shortened "Coding Mode" → "Coding", "Show thinking" → "Think"; the 8-button quick-action grid + Insert/Replace/Copy row now collapse behind a "▸ Quick actions" chevron by default.
- 🎨 **"Copy" in assistant bubbles upgraded** from a subtle underline-on-hover link to an accent-filled pill button — discoverability up, friction down. Softened "YOU" → "You" on user bubbles.
- 🔎 **Project Search dir-walk pruning** — skips `.git` / `.svn` / `.hg` / `node_modules` / `bower_components` / `target` / `build` / `dist` / `out` / `bin` / `obj` / `__pycache__` / `.venv` / `.cache` / `.tox` / `.mypy_cache` / `.pytest_cache` / `.ruff_cache` / `.next` / `.nuxt` / `.turbo` / `.angular` / `.gradle` / `.idea` / `.vscode` / `vendor` / `Pods` / `DerivedData` / `.terraform` / `coverage` / `.nyc_output` up-front, before walking. On this repo: 3,512 files walked → 212. Matches ripgrep's default skip list.
- ✍️ **Marketing-vs-reality honesty pass** — the README claim "Aho-Corasick search engine (Rust) — faster than regex for literal patterns" was shadowed before v0.1.16 (projectsearch.cpp never actually called the Rust core). Now it's true.
- 🪟 **`Ctrl+Shift+A` toggles the AI dock** without auto-opening the file explorer. Explorer only appears when Coding Mode is explicitly ticked.
- 📝 **.desktop file renamed** to `Notepatra` with an "inspired by Notepad++" comment (no more "clone of" framing).

### Fixed
- 🧪 **CI "Build Notepatra" is green again** on Linux + Linux-ARM. `test_llamacpp` and `test_ai_context` are now added to the explicit `cmake --build --target` list in `.github/workflows/build.yml` — before, CTest tried to run executables the job never built, so every recent push was red with "test_llamacpp ***Not Run***".
- 🖥️ **Terminal alignment fixes** — replaced `QTextEdit::append()` (which forces a blank line between writes) with cursor-positioned `insertHtml` + explicit `<br>`, so streamed output, prompt echos, and `[exit N]` markers line up on consecutive rows. Bare `cd` now means `$HOME` to match zsh/bash.
- 🖼️ **Website's "Notepatra in 60 seconds" GIF is now real** — replaced the play-button placeholder with `docs/screenshots/tour.gif` captured from a running Notepatra (Welcome tab with logo → editor with syntax highlighting → Project Search with live results → AI Assistant with Ollama auto-detected).

### Internal
- 🧪 **New test: `test_ai_context`** — 21 assertions covering the workspace-context block builder. Runs headless, no Qt Widgets dependency.
- 🏗️ **Split `src/ai_context.{h,cpp}`** out of `aipanel.cpp` — pure, testable module; no QtWidgets/QtNetwork/QScintilla dependency.

---

## [0.1.15] — 2026-04-20

Quality-of-life polish on top of v0.1.14. Theme-aware everywhere · AI Coding Mode + Backend picker · colourful ANSI terminal · modern REST client · real screenshots on the website.

### Added
- 🤖 **AI Coding Mode toggle** — ON = system prompt becomes "return ONLY modified code, no prose, no fences, preserve indentation"; Replace Selection drops clean code straight into the editor (modern AI-assistant style).
- 🤖 **AI Backend picker** in the top bar — seven one-click presets: Ollama · llama.cpp (GGUF) · OpenRouter (cloud) · LM Studio · Jan · OpenAI · Custom. Selecting auto-fills the URL and refreshes the model list. OpenRouter now two clicks instead of buried in Settings.
- 🖥️ **Terminal ANSI SGR parser** — renders ls / grep / git / cargo / npm output in colour instead of raw `\033[32m` gibberish. Injects `CLICOLOR=1`, `FORCE_COLOR=1`, `TERM=xterm-256color`. Honours `$SHELL` env var and shows which shell is running in the banner.
- 🖥️ **zsh-style terminal prompt** — Clay-orange directory name + teal ❯ in a rounded pill, path collapsed to `~` or `.../dir1/dir2` for deep paths.
- 🌐 **Modern REST Client** — Postman/Thunder-Client layout: method dropdown + URL input + Send + Headers/Body tabs + colour-coded status badge (2xx green / 3xx blue / 4xx amber / 5xx red) showing `200 OK · 43 ms · 1.2 KB`.
- 💾 **Git SOURCE CONTROL chrome** — branch pill, commit message box, Ctrl+Enter commits, 17 old buttons collapsed behind ↻↓↑⋯ toolbar with `⋯ More` dropdown.
- 🖱️ **System theme default** for fresh installs — detects macOS `AppleInterfaceStyle`, Windows `AppsUseLightTheme`, GNOME `color-scheme`. Settings → Theme adds "System (follow OS)".
- 🆘 **Help → "How the AI Assistant works…"** entry with setup guide for all three backends.
- 📂 **Tools menu section headers** — ── AI ── · ── Search ── · ── Workflow ── · ── Formatters ──.
- 🖼️ **Real screenshots on notepatra.org** — captured via xdotool + gnome-screenshot; replaced the CSS illustration.
- 🧪 **test_llamacpp** regression test — self-contained mock OpenAI server verifies the llama.cpp / OpenAI-compat wire format (7/7 tests pass).

### Changed
- 🎨 **Every panel is now theme-aware**: AI Assistant · Search Results · Markdown Preview · Hex Editor · Formatter panels · Compare · Welcome (rebuilds on theme switch). Light theme uses Clay palette; Dark uses VS-Code-like greys.
- 🌐 **Website AI promoted** — AI is the first nav tab, AI section moved above Features, AI Assistant is the anchor card in the Features grid.

### Fixed
- AI Assistant hardcoded dark colours — now picks up Light/Dark from Config::theme.
- Search Results tree hardcoded light colours — was unreadable in Dark mode.
- Markdown Preview mixed dark/light colours — now consistent in both themes.
- Hex Editor info label hardcoded light — matches panel theme.


## [0.1.14] — 2026-04-20

The **MSI release** — Windows `notepatra-0.1.14.msi` finally ships after four WiX debug cycles (CNDL0005 → LGHT0091 → LGHT0094 → LGHT0130). Plus a wave of UX polish that stacked up since v0.1.13.

### Added
- 🪟 **Windows MSI installer** (`notepatra-0.1.14.msi`, ~37 MB). Per-machine install, `MajorUpgrade` via stable `UpgradeCode`, 27 file-type associations via unified `Notepatra.Document` ProgId, system PATH entry, Start Menu shortcut, optional Desktop shortcut, launch-after-install checkbox, Add/Remove Programs entry with icon + help URL + home URL.
- 🔍 **Project Search** — new top-level tool. `Tools → Project Search` / `Ctrl+Shift+G`. Threaded recursive search across file names AND contents. No size limit (streams line-by-line), any text-based language, exact `line:col` coordinates, double-click jumps caret to the matched character, skips binary files via NUL-byte heuristic, cancellable anytime.
- 🤖 **Universal local AI** — `Settings → Preferences → AI` now lets users pick any of: Ollama (default), llama.cpp (loads GGUF directly), or OpenAI-compat (LM Studio, Jan, vLLM, KoboldCpp, llamafile, text-generation-webui, OpenRouter, OpenAI itself). New `OllamaClient::Backend` enum dispatches per backend. Bearer-token auth for authed endpoints via `Config::aiApiKey`.
- 🎉 **Welcome tab** — first-launch UX with hero, quick actions (New / Open / Open Folder), recent files, 3×3 feature grid (each card launches its menu action), 16-shortcut keyboard reference, theme-aware, rebuilds on theme switch.
- 💾 **VS Code-style Git panel** — SOURCE CONTROL header, branch pill, commit-message `QPlainTextEdit`, big green Commit button, `Ctrl+Enter` commits.
- 🖱️ **Clickable status bar** — Language / Encoding / EOL indicators pop the matching change-menu at cursor.
- 📅 **Edit → Insert** — five date/time formats (Ctrl+F5).
- 🧰 **Portable-zip file associations** — `notepatra-windows-x64.zip` bundles `register-associations.bat` / `unregister-associations.bat`; one double-click adds Notepatra to Windows "Open with" for 28 extensions (HKCU only, no admin).

### Changed
- 📂 **Menu reorganisation**: `Tools` = every built-in feature · `Plugins` = user-installable extensions only · `Utilities` = small helpers (Hash, Measurement) · `Help` (was `?`).
- 🎨 **Theme-aware formatter panels** — JSON / HTML / Bracket / SQL tabs now read `Config::theme` at construction. Light Clay palette or Dark grays to match the editor.
- 🔀 **Compare polish** — files-identical popup + ✕ Close button + line:col pinpoint jumps + word-level LCS diff with dark mode.
- 🌐 **Website** — new Apple-inspired product showcase + pillars, scroll progress bar, sticky download CTA, scroll-triggered fade-ins, animated stat counters, full llama.cpp + OpenAI-compat documentation, truth-audit of all stats.

### Fixed
- Status bar `Pos` indicator was showing line number twice (`%1` used for both fields).
- Duplicate `Ctrl+Shift+S` shortcut — Save All moved to `Ctrl+Alt+S`.
- Auto-complete `Config::autoComplete` and `Config::autoCompleteThreshold` settings now actually take effect.
- Macro recording state survived tab switches — now ends cleanly.
- `CompareDialog` memory leak — added `Qt::WA_DeleteOnClose`.
- Welcome tab card-clipping — replaced `QPushButton` with `ClickableCard` QFrame subclass.
- macOS Tahoe silent-launch — Info.plist, entitlements.plist, hardened-runtime re-sign.

### Verifying this release
Same as previous — SHA-256, cosign, SLSA. See [SECURITY.md](https://github.com/singhpratech/notepatra/blob/main/SECURITY.md).


## [0.1.13] — 2026-04-20

Follow-up to v0.1.12 — ships the features that landed on `main` right after the v0.1.12 tag: Welcome tab, compare Files-identical popup + Close button, WiX MSI build fix, portable-zip file-association helpers, and the Apple-inspired website polish. No behaviour changes to what v0.1.12 already delivered — this release is purely additive.

### Added
- 🎉 **Welcome tab on first launch.** New users no longer see a blank "new 1" editor with no idea what Notepatra does. The Welcome tab shows: hero + tagline + version, three quick actions (New / Open file / Open folder), clickable recent files list, a 3×3 feature grid (AI · Terminal · Compare · JSON · HTML · SQL · Bracket · REST · Git) where clicking any card launches the feature directly, a 16-shortcut keyboard reference, a tip about Ollama setup, and a "Don't show again" checkbox that persists to `Config::showWelcomeOnStartup`. Theme-aware.
- 🔀 **Compare: "Files are identical" popup + ✕ Close button.** When the two files have zero differences the stats label now shows "✓ Files are identical — N lines" in green, and a modal dialog pops up once ("The two files are identical. No differences found.") with "Close comparison" / "Keep open" buttons. A new ✕ Close button on the compare toolbar works in both contexts (dialog window or tab) via a new `CompareWidget::closeRequested()` signal. Matches Notepad++'s ComparePlus behaviour.
- 🪟 **Windows MSI installer actually builds.** The WiX `CNDL0005` schema error at `installers/windows.wxs:77` (invalid `util:InternetShortcut` nested inside `<File>`) is fixed. The MSI step was silent-passing via `continue-on-error: true` in v0.1.12 so no `.msi` artifact shipped; v0.1.13 ships `notepatra-0.1.13.msi` alongside the NSIS `.exe` and portable `.zip`.
- 🧰 **`register-associations.bat` / `unregister-associations.bat`** bundled inside `notepatra-windows-x64.zip`. Portable-zip users can double-click these to register Notepatra in Windows "Open with" for 28 file extensions (HKCU only, no admin). Same UX Notepad++ gives portable users.

### Changed
- 🎨 **Website polish (Apple-inspired).** `notepatra.org` gets a CSS-only product showcase below the hero (macOS-style traffic-light chrome, file tree, syntax-highlighted code, AI Assistant panel with Ollama status indicator, subtle 3D tilt) and a new "Designed for people who write code" pillars row (⚡ Instant · 🛡 Private · ✦ Everything built-in). Hero typography refined with tighter letter-spacing (-0.03em) and larger max font-size. Palette unchanged — still Clay.
- 📚 **docs.html consistency sweep.** Removed every remaining `v0.1.9` reference from the documentation site (`notepatra-setup-0.1.9.exe` → `notepatra-setup-0.1.13.exe`, topbar "v0.1.9 docs" → "v0.1.13 docs").


## [0.1.12] — 2026-04-20

Major quality-of-life release. Fixes the macOS Tahoe silent-launch failure, adds enterprise-grade Windows MSI installer, upgrades the file compare to word-level diff with dark-mode support, and makes AI features CPU-friendly for 16 GB laptops. Five UI bug fixes included.

### Fixed
- 🍎 **macOS Tahoe (26.0) silent launch failure.** Ad-hoc-signed apps without hardened runtime + entitlements + proper Info.plist keys would silently refuse to launch on double-click — no error dialog, nothing happens. Shipped without paying Apple's $99/yr Developer ID tax: added `resources/Info.plist.in` with `LSMinimumSystemVersion=11.0`, `NSPrincipalClass=NSApplication`, `NSHighResolutionCapable`, `LSArchitecturePriority=[arm64, x86_64]`, file-type associations for 12 UTIs; added `resources/entitlements.plist` with `cs.allow-jit`, `cs.allow-unsigned-executable-memory`, `cs.disable-library-validation`, `cs.allow-dyld-environment-variables`, `files.user-selected.read-write`, `network.client`; CI now re-signs every bundled dylib / framework / plugin with `--options runtime` first, then signs the main bundle with `--options runtime --entitlements` and verifies via `codesign -v`; `install.sh` now strips ALL xattrs (quarantine + provenance + macl), re-signs with hardened runtime + embedded entitlements, and shows Tahoe-specific right-click-Open instructions based on `sw_vers -productVersion`.
- 🔧 **Status bar `Pos` indicator was showing the line number instead of the character offset.** Bug was in `statusbar.cpp:56` — `QString("Ln : %1   Col : %2   Pos : %1")` used `%1` twice. Now threads the real character position through `cursorPositionUpdated(line, col, pos)` via `SendScintilla(SCI_GETCURRENTPOS)`.
- ⌨️ **Duplicate `Ctrl+Shift+S` shortcut.** Both "Save As..." and "Save All" used it — only the first registered. Save All moved to `Ctrl+Alt+S`.
- ✏️ **Auto-completion settings had no effect.** `Config::autoComplete` and `Config::autoCompleteThreshold` existed but `editor.cpp` hardcoded `setAutoCompletionThreshold(3)`. Now reads Config and passes `AcsNone` threshold -1 when disabled.
- 🧠 **Macro recording state survived across tab switches.** Recording on tab A would continue firing on tab B because the current-tab-changed signal didn't stop recording. Now ends recording cleanly, saves the macro, and updates menu state.
- 🪟 **CompareDialog memory leak.** `dlg->show()` with no deletion. Added `Qt::WA_DeleteOnClose`.

### Added
- 🔀 **Word-level intra-line compare diff.** Previous impl used primitive common-prefix + common-suffix matching — a single middle-token change would flag the entire rest of the line. New impl tokenizes each line by word boundaries (letters/digits/underscore runs, punctuation as single tokens), runs a DP-based LCS on the token arrays, and highlights the specific tokens that differ. Removed tokens highlighted in red on the LEFT pane; added tokens highlighted in green on the RIGHT pane. Matches ComparePlus (Notepad++) convention. Pure-whitespace tokens are skipped so only meaningful words light up.
- 🌓 **Compare dark-mode support.** Entire compare panel (nav bar, line markers, margins, headers, splitter, symbol margin, intra-line indicators) now reads `Config::theme` and switches between a high-saturation dark palette (`#1E4D2B` forest green / `#5A1D1D` dark crimson / `#4A3A10` amber brown) and a punchier light palette (`#C8F0C4` / `#FBCBCB` / `#FFECB0`). Colours picked to be visually distinct from each other AND from typical syntax highlighting.
- 🪟 **Windows MSI installer.** `installers/windows.wxs` — WiX v3 authoring with per-machine install, `MajorUpgrade` via stable `UpgradeCode`, ARP entries with icon + help URL, file-type associations for 26 extensions (`.txt`, `.log`, `.md`, `.json`, `.xml`, `.yaml`, `.ini`, `.conf`, `.cfg`, `.csv`, `.py`, `.js`, `.ts`, `.cpp`, `.c`, `.h`, `.hpp`, `.rs`, `.go`, `.java`, `.cs`, `.sql`, `.html`, `.css`, `.sh`, `.ps1`), system PATH entry, Start Menu shortcut, optional Desktop shortcut, launch-after-install checkbox. CI builds it via `heat.exe → candle → light` with `continue-on-error: true` so NSIS + portable zip still ship if WiX has a hiccup. MSI gets SHA256SUMS entry, cosign signature, SLSA provenance, attached to the GitHub release.
- 🤖 **CPU-friendly Ollama defaults for 16 GB laptops.** `num_ctx` lowered from 8k to 4k (saves ~5 GB on 7B models), `num_predict` capped at 2048, `keep_alive: "5m"` added so the model stays loaded in RAM between prompts (re-loading a 3B model from disk takes 10-15s on CPU). AI panel auto-picks the smallest installed model on first run, priority: `qwen2.5-coder:3b → qwen2.5:3b → gemma2:2b → gemma3:4b → llama3.2:3b → phi3.5:3.8b → 7B models`. "No models installed" error now lists 5 small-model pull commands with sizes instead of just recommending `qwen2.5:7b`.

### Changed
- 📄 **Uninstall script at repo root.** `uninstall.sh` copied alongside `install.sh` for symmetry — users no longer have to hunt inside `docs/`.
- 🏷️ **GitHub repo metadata.** Description rewritten to `Native C++/Rust Notepad++ alternative for Linux/Windows/macOS — 5 MB binary, 100+ file types, AI-powered formatters via local Ollama, free forever.`; homepage wired to `https://notepatra.org`; 20 topics added (`notepad`, `notepad-plus-plus`, `text-editor`, `code-editor`, `ai`, `ollama`, `local-ai`, `cpp`, `rust`, `qt5`, `qscintilla`, `cross-platform`, `linux`, `windows`, `macos`, `lightweight`, `developer-tools`, `ide`, `free`, `open-source`).
- 🗺️ **Sitemap expanded** — added `docs.html`, `#install`, `#compare` URLs; bumped `lastmod` dates.
- 📖 **README + website** updated to document word-level compare + MSI installer row + Tahoe install instructions.


## [0.1.11] — 2026-04-11

Hotfix release — v0.1.10 shipped a macOS DMG that crashed on launch.

### Fixed
- 💥 **Fix macOS crash-at-launch on v0.1.10 DMG.** The bundled `libqscintilla2_qt5.15.dylib` still had absolute Homebrew paths in its `LC_LOAD_DYLIB` entries (e.g. `/opt/homebrew/*/QtPrintSupport.framework/Versions/5/QtPrintSupport` — yes, with a literal `*` in the path, a known QScintilla-on-Homebrew quirk where qmake bakes its rpath glob into the install_name). dyld failed with `Library not loaded: ... Reason: tried: ... (no such file)` the moment Notepatra.app launched on any user's Mac. The `Create DMG` CI step now:
  1. Runs `macdeployqt` first so the main binary gets an `@executable_path/../Frameworks` rpath.
  2. Copies QScintilla into `Contents/Frameworks/` **after** macdeployqt.
  3. Runs `install_name_tool -id @rpath/libqscintilla2_qt5.15.dylib` on the copy.
  4. Walks `otool -L` output for libqscintilla2 and rewrites every `/opt/homebrew/*` or `/usr/local/*` `LC_LOAD_DYLIB` entry to `@rpath/...` — catches framework-style references and plain dylib deps.
  5. Force-copies `QtPrintSupport.framework` into the bundle if macdeployqt skipped it (it normally does, since the main notepatra binary does not link QtPrintSupport directly — only libqscintilla2 does, and macdeployqt's dep walker doesn't see into dylibs it doesn't recognize).
  6. Runs the same install_name rewriting on QtPrintSupport.
  7. Audits the final bundle with `otool -L | grep /opt/homebrew` and fails loudly if any leftover absolute Homebrew path is still present.
  8. Re-signs the whole bundle ad-hoc (`codesign --force --deep --sign -`) so all modified load commands have a fresh signature and dyld accepts them.

### Changed
- 🌐 **Homepage simplified** — the "Uninstall" section has been moved off `notepatra.org/` and lives on the documentation site at `notepatra.org/docs.html#uninstall` only. Keeps the landing page focused on download + features.

### Verifying this release
Same as previous — SHA-256, cosign, SLSA. See SECURITY.md.


## [0.1.10] — 2026-04-11

### Fixed
- 🍎 **macOS installer is no longer broken.** `install.sh` used to blindly save every download as `notepatra.tar.gz` and run `tar xzf` on it, which failed with `tar: Error opening archive: Unrecognized archive format` when the release asset was a `.dmg` — i.e. every macOS install since we moved to DMG. The script now inspects the download URL, writes the correct file extension, mounts DMGs with `hdiutil attach`, and copies `Notepatra.app` out with `ditto`. Verified end-to-end on macOS Tahoe.
- 🔐 **macOS Tahoe / Sequoia / Sonoma Gatekeeper "Notepatra is damaged" error.** Because we're not (yet) Apple-notarized, the quarantine xattr that `curl` stamps on the DMG causes Gatekeeper to refuse to launch the bundle. The installer now runs `xattr -dr com.apple.quarantine` and `codesign --force --deep --sign -` after copying the app, which re-anchors the bundle and lets it open on first double-click. Verified on Tahoe.
- 🔗 **`notepatra` CLI shortcut on macOS.** After installing the .app, the installer now symlinks `/Applications/Notepatra.app/Contents/MacOS/notepatra` into `~/.local/bin/notepatra` and ensures `~/.local/bin` is on `$PATH` in `.zshrc` / `.bash_profile`, so `notepatra file.py` just works from any terminal.

### Added
- 🧹 **`uninstall.sh` and `uninstall.ps1`** served from https://notepatra.org. One-liner clean removal for every supported install path:
  ```
  curl -fsSL https://notepatra.org/uninstall.sh | sh         # macOS + Linux
  irm     https://notepatra.org/uninstall.ps1 | iex          # Windows
  ```
  On macOS this removes `/Applications/Notepatra.app`, the `~/.local/bin/notepatra` symlink, and `~/Library/Preferences/com.notepatra.editor.plist` / saved-state / caches. On Linux it removes the binary, the `.desktop` entry, every hicolor icon size, `~/.config/notepatra`, and runs `gtk-update-icon-cache` + `update-desktop-database`. On Windows it calls the NSIS uninstaller if present, then manually wipes `%LOCALAPPDATA%\Notepatra`, Start Menu + Desktop shortcuts, the user PATH entry, the HKCU Uninstall registry key, and `%APPDATA%\Notepatra`. Explicitly leaves Ollama, any pulled models, system Qt5 packages, and files you edited alone.
- 📄 **Dedicated "Uninstall" section** on https://notepatra.org with three per-platform cards covering *every* install path — install.sh / manual tarball / build-from-source on Linux; install.sh / DMG drag on macOS; NSIS installer / install.ps1 / portable zip on Windows. Every card lists the exact `rm` / registry commands and a "Left alone" list so users know what the uninstaller does and does not touch. Plus a Privacy-guarantee callout: "Notepatra never sends telemetry. Uninstalling removes *only* the binary, shortcuts, and your local config — nothing was ever phoned home, so there's nothing to revoke."

### Changed
- 🎨 **Website re-themed to match Claude.ai.** The dark "matrix" theme is replaced with Anthropic's warm "Clay" palette — bone `#F5F4EE` page background, `#FAF9F5` card surfaces, Clay orange `#CC785C` accent, near-black warm text `#141413`, Söhne / Inter font stack, hairline `#E8E6DC` borders. All section backgrounds, gradients, code blocks, install tabs, primary/secondary buttons, and hero gradient retuned. Legacy CSS variable names (`--green`, `--blue`, `--darker`, etc.) kept as aliases so ~hundreds of existing element rules didn't need to be rewritten.

### Verifying this release
Same as previous — SHA-256 in `SHA256SUMS`, cosign keyless signatures, SLSA build provenance. See `SECURITY.md`.


## [0.1.9] — 2026-04-11

### Added
- 📚 **Comprehensive documentation site** at `docs/docs.html` — Anthropic-style layout with fixed sidebar, scroll-spy navigation, 40+ anchored sections covering every plugin, every keyboard shortcut, AI pipeline internals, and build-from-source recipes for Linux/macOS/Windows.
- 🔤 **Centralized font system** — new `src/fonts.h` exposes `notepatraUiFont()` and `notepatraCodeFont()` so every panel, editor, and dialog picks the same soothing base font (JetBrains Mono / Cascadia Code / Menlo / Consolas with platform fallbacks) and size. No more mismatched fonts between the editor and the plugin panels.
- 🧰 **Lexer utilities module** — new `src/lexerutils.{h,cpp}` consolidates per-language lexer resolution and style application that was previously duplicated across editor.cpp and mainwindow.cpp.
- 📏 **Editor rulers + crosshair overlay** — optional vertical ruler bands at configurable columns (80/100/120) and a horizontal/vertical crosshair that follows the caret. Toggled via View menu.
- 🎤 **Voice input in AI Assistant** — new microphone button on the chat panel records audio via `arecord`, transcribes via local whisper.cpp / `whisper` CLI, and pastes the transcript into the input line. Graceful fall-back to a text error bubble if neither tool is installed.
- 🧪 **`test_compare_widget.cpp`** — new CTest target that exercises the paired-row + character-level diff logic on ~20 scenarios (pure inserts, pure deletes, modifications, mixed blocks, trailing newline edge-cases).
- 🐧 **Linux ARM64 build target** in CI — v0.1.9 now ships a fourth artifact `notepatra-linux-arm64.tar.gz` alongside Linux x64, macOS ARM64, and Windows x64.

### Changed
- 🪚 **Massive internal refactor (~3200 lines changed across 25 files).** Non-functional split of god-files into focused units: font helpers out of mainwindow into `fonts.h`, lexer matching out of editor into `lexerutils`, compare widget rewritten as a single `CompareWidget` class with a real `CompareNavBar`, git panel rewritten to stream `git status --porcelain=v2 -z` + `git diff --numstat` instead of parsing human-readable output.
- 🎨 **Plugin panels share a unified `FormatterPanel` base** — JSON Tools, HTML Tools, Bracket Tools, and SQL Formatter all inherit the same status banner, session log, action button layout, and Show Diff button wiring. Adding a new formatter plugin is now ~50 lines.
- 📜 **Git panel** — now supports stage/unstage at line granularity (not just file), diff preview per file, inline commit message editor, and a push/pull/fetch toolbar. Replaces the previous read-only git status list.
- 🤖 **AI Assistant chat** — transcript stored as a proper `QVector<ChatMessage>` with `Role::User / Assistant / Error` so re-rendering is deterministic. Streaming tokens now accumulate into `m_currentAssistantText` instead of appending directly to the HTML, which fixes a rare duplicate-token bug when the model emitted `<think>` blocks mid-stream.
- 🎨 **Notepad++ palette** — `applyNotepadPlusPalette()` now also re-applies the `STYLE_BRACELIGHT` / `STYLE_BRACEBAD` colors after `setLexer()` so brace-match highlighting survives language switches (previously the lexer reset them to default).

### Fixed
- Brace highlighting disappeared after switching language — re-applied in `editor.cpp::applyLexer` after `setLexer()`.
- Horizontal scrollbar in Compare panels no longer feedback-loops when one side is narrower than the other.
- About dialog version was hardcoded — now reads `QApplication::applicationVersion()` from the `NOTEPATRA_VERSION` compile define.
- JSON Tools: broken input was being auto-pretty-printed on paste, mangling the very content the user wanted to fix. `FormatterPanel::setInput` no longer auto-formats.

### Verifying this release
Same as previous — SHA-256 in `SHA256SUMS`, cosign keyless signatures, SLSA build provenance attestations. See `SECURITY.md`.


## [0.1.8] — 2026-04-09

### Fixed
- 🎨 **Compare panel rewritten as a true ComparePlus-style side-by-side diff.** Inspired by Pavel Nedev's [ComparePlus](https://github.com/pnedev/comparePlus) plugin for Notepad++. Specifically:
  - **Modified rows are paired** at the same visual line — when the diff produces N consecutive deletes followed by M consecutive adds, they're merged into `min(N,M)` paired modified rows (kind=3) instead of being shown as separate delete-then-add blocks.
  - **Character-level highlighting** within modified rows — common-prefix + common-suffix detection finds the EXACT changed characters. Only those bytes get the colored indicator (red on left, green on right). The rest of the line stays plain.
  - **Soft `#FFFBE6` pale yellow** background on modified rows so the character-level red/green stands out.
  - **Soft mint `#D4F4D4`** for added lines, **soft salmon `#F4D4D4`** for deleted, **light blue `#E8F0F8`** placeholder background on the empty side.
  - **Symbol margin** (18px wide) with per-row icons: pink `~` Circle marker for modified, green `+` Plus marker for added, red `−` Minus marker for deleted.
  - **Custom per-row line numbers** via `TextMargin` so the LEFT panel shows the original LEFT-source line numbers and the RIGHT panel shows the original RIGHT-source line numbers — they diverge cleanly when there are insertions/deletions. Empty placeholder rows show a green `+` instead of a number.
  - **No syntax highlighting on context lines** — soft `#606060` mid-gray text everywhere so the diff markers are the only thing that draws the eye.
  - **Soft `#A0A0A0` line numbers** on `#F8F8F8` margin background.
  - **Both vertical AND horizontal scrollbars synced** — drag either and both panels move together.
- 🪟 **`Plugins → ComparePlus`** added as a separate menu entry alongside `Compare (inbuilt)`. Both use the same shared `openComparePicker()` helper and the same `CompareWidget` — different tab labels so users can have multiple compare tabs open at once and tell them apart.
- 📊 **Show Diff button works for ANY action** in JSON / HTML / Bracket Tools — Format / Minify / Fix+Format / AI Fix all populate the panel's `m_lastFixInput` / `m_lastFixOutput` via `recordFix()` so the diff button enables for every transformation, not just AI Fix.
- 🤖 **AI Fix (Ollama) in JSON Tools actually works for thinking models like Qwen3 / DeepSeek-R1.** v0.1.7 sent the prompt and waited for tokens, but if the model emitted `<think>...</think>` reasoning before the JSON, the cleanup pipeline ran `RustCore::formatJson` on the whole thing (including the thinking blocks) and the parse failed → user saw nothing. Three-layer fix:
  1. **`OllamaClient::generate()` now passes `"think": false`** in the `/api/generate` request body. Modern Ollama honors this and skips thinking entirely. Older Ollama / non-thinking models ignore the field harmlessly.
  2. **System prompt also appends `/no_think`** as a belt-and-braces signal — some models honor this slash-command instead of the API field.
  3. **Defensive `<think>...</think>` regex strip** in the JSON Tools cleanup pipeline catches any thinking that leaks through.
  4. **Leading-prose trim** finds the first `{` or `[` and discards anything before it, so models that say "Here is the fixed JSON: {...}" still produce parseable output.
- 🤖 **AI Fix availability check no longer races.** v0.1.7 used `OllamaStatus::isAvailable()` which returned a stale cached value because the constructor's async `/api/tags` fetch hadn't completed yet. v0.1.8 uses `OllamaClient::isAvailable()` which is synchronous (3-second QEventLoop + QTimer) and returns the actual current state.

### Added
- 🤖 **"Show Diff" button in JSON Tools** — appears next to the AI Fix button, disabled until an AI Fix completes. Click it to open a side-by-side Compare tab showing the **original (broken) JSON on the left** and the **AI-fixed JSON on the right**. Built on the existing `CompareWidget` so colors + diff navigation work the same as the regular Compare plugin. Answers the user's question "what was changed?".
- 🤖 **JSON Tools status banner now shows the change summary** after AI Fix: `✓ AI fix complete — 98 chars (was 60, +38), 8 lines (was 2). Click 'Show Diff' to see changes.`
- 🤖 **"Show thinking" checkbox in JSON Tools and AI Assistant panels.** Default OFF for JSON Tools (thinking breaks the JSON parser); user can toggle ON if they want to see reasoning. Default OFF for AI Assistant too — toggle ON for explanation tasks where reasoning is useful.
- 💬 **AI Assistant rewritten as a proper chat-bubble UI.**
  - User prompts → right-aligned blue bubbles with `YOU` header
  - Assistant responses → left-aligned gray bubbles with the model name as header (`qwen3.5:9b`) and a teal left border
  - Streaming tokens flow into the active assistant bubble in real time
  - **Clear chat** button to wipe history
  - **Show thinking** toggle in the same row
  - Auto-scroll to bottom on new tokens
  - Errors render as red error bubbles
  - The chat persists across multiple sends so users can have a multi-turn conversation
- 🧪 **`test_aifix.cpp`** — new end-to-end test that hits a real local Ollama daemon, runs the EXACT same cleanup pipeline the JSON Tools button triggers, and verifies the result is valid JSON. Skipped (exit 0) if Ollama isn't running so CI stays green on runners without it.
- 🛠 **`scripts/bump_version.sh` no longer mangles the keyboard shortcuts table** — the version-history table insertion now requires a `| Version | Date | Highlights |` header match before inserting into the next `|---|---|---|` separator, so it can't accidentally clobber other 3-column tables.
- 📋 **Session log with smart change descriptions** — every Format / Minify / Fix+Format / AI Fix click logs an entry with the action name, before/after sizes, and a per-character description like `+2 commas, +1 brace, −4 single→double` so users see exactly what each operation changed without opening the diff view.
- 🗄 **SQL Formatter dialect dropdown** — ANSI / T-SQL (SQL Server) / PL/SQL (Oracle) / MySQL / PostgreSQL / SQLite. Each dialect adds its own keyword set on top of ANSI keywords so dialect-specific keywords paint blue when typed or pasted.
- 📎 **Attach button in AI Assistant** accepts ANY file: images (base64 → vision models), PDF (`pdftotext`), DOCX/PPTX/XLSX (`unzip` + tag strip), text/code (raw, capped at 100 KB). Vision models like llava, llama3.2-vision, qwen2-vl actually see the image; non-vision models silently ignore the field.
- ⌨ **Smart strict prompt** — model-agnostic prompt that works with Qwen3, Gemma, Llama, Mistral, Codellama, Phi, DeepSeek-R1. For Gemma/Phi-like models that ignore system prompts, the rules are also folded into the user prompt. Tells the model to PRESERVE original line order, key order, indentation — make MINIMAL changes — no reformatting.
- 🐛 **`notepatra --version`** no longer hard-coded — driven by `NOTEPATRA_VERSION` compile-time define from `CMakeLists.txt project()`. About dialog also reads it.
- 🪟 **`Plugins → ComparePlus`** menu entry — separate from `Compare (inbuilt)`, both share the same picker + widget.
- 🧪 **`test_fmtpanel_diff.cpp`** — direct unit test of `FormatterPanel::recordFix()` proving the Show Diff button enables for any action including AI Fix.
- 📁 **10 broken JSON test files** in `test-files/test01–10*.json` — verified end-to-end that AI Fix produces valid parseable JSON for all of them.

### Verified locally on Linux GUI before shipping
1. Built notepatra binary with all changes
2. Launched under `$DISPLAY=:10.0` with a broken JSON file
3. Drove the GUI via `xdotool`: opened Plugins menu → JSON Tools → captured Scintilla panel via Xlib `get_image`
4. Clicked AI Fix button (window-relative coordinates)
5. Captured 18 seconds of frames during the Ollama response
6. **Verified**: status banner went `✓ 86 chars formatted on open` → `Asking qwen3.5:9b to fix the JSON...` → `✓ AI fix complete — 98 chars`. Panel content went from broken JSON to fixed JSON with quotes around `age`, comma between `"reading"`/`"hiking"`, multi-line array.

### Verifying this release
Same as previous — SHA-256, cosign, SLSA. See `SECURITY.md`.


## [0.1.7] — 2026-04-09

### Fixed
- 🪟 **Windows MSVC compile error in `sqlfmtpanel.cpp`.** v0.1.6 introduced the SQL dialect dropdown which uses `SendScintilla(SCI_SETKEYWORDS, …, const char*)`. On MSVC x64 the call was ambiguous between two overloads — `(unsigned int, unsigned long, void*)` and `(unsigned int, uintptr_t, const char*)` — because `unsigned long` is 32-bit but `uintptr_t` is 64-bit on Windows, so neither was a strictly better match. Cast the wParam to `(uintptr_t)0` to make the `(uintptr_t, const char*)` overload an exact match. Linux/GCC accepted the original call because `unsigned long` and `uintptr_t` are the same width on Linux x64. v0.1.6 built green on Linux + macOS but failed Windows CI before publishing a release.

### Carryover from v0.1.6 (which never published)
All v0.1.6 work ships in this release — see the v0.1.6 entry below for the full list.

### Verifying this release
Same as previous — SHA-256, cosign, SLSA. See `SECURITY.md`.


## [0.1.6] — 2026-04-09

### Fixed
- 🐛 **JSON Tools / HTML Tools / Bracket Tools panels now show real-time feedback on every button press.** Previously the format buttons silently did nothing if the editor was empty when the panel was opened — `m_inputText` was set ONCE at panel-open time and any subsequent paste into the editable Scintilla output panel was ignored. Now `inputText()` reads the current panel content first, falls back to the seeded input. Every button shows status: `"Running Format on N chars..."` → `"✓ Format done — N chars, M lines"` or a clear error.
- 🐛 **JSON Tools panel: text typed into the panel was rendering white-on-white** (same root cause as the v0.1.1 Windows lexer bug). Fixed by calling `applyNotepadPlusPalette()` on the panel's lexer + explicit black foreground / white paper fallback.
- 🐛 **AI Fix (Ollama) in JSON Tools now reports status clearly.** Was silently failing if Ollama wasn't running. Now: re-checks Ollama on click, shows "Ollama not running" or "No model selected" messages, and prints `"✓ AI fix complete — N chars"` on success.
- 🎨 **Default font feels less aggressive.** Bumped Consolas from 11pt to 10pt across editor, formatter panels, SQL panel, and compare view. Removed bold from operators (`+`, `-`, `=` etc), preprocessor (`#include`, `#define`), class names, function names, and HTML tags — Notepad++'s default theme only bolds keywords + Markdown headers, not everything. Page now feels lighter.
- 🐛 **Compare picker now lists unsaved tabs with a `● unsaved` marker** so users can compare in-progress work without saving first. Untitled tabs marked `● untitled`.

### Added
- 🗄 **SQL Formatter panel now has a Dialect dropdown** with ANSI SQL, T-SQL (SQL Server), PL/SQL (Oracle), MySQL, PostgreSQL, SQLite. Each dialect adds its own keyword set on top of ANSI keywords (DECLARE/MERGE/OUTPUT for T-SQL, PLS_INTEGER/SYSDATE for PL/SQL, AUTO_INCREMENT/MEDIUMINT for MySQL, etc.) so dialect-specific keywords paint blue when typed or pasted. Switching dialects re-colourises the visible buffer immediately.
- 📊 **BIG status banner in JSON / HTML / SQL formatter panels** — colored, bold, 36px tall, replaces the silent old behavior. Every button click updates it with progress + result counts, every error shows a red banner with the reason.

### Verifying this release
Same as previous — SHA-256, cosign, SLSA. See `SECURITY.md`.


## [0.1.5] — 2026-04-09

### Fixed
- 🪟 **NSIS installer script now compiles and ships.** v0.1.4's `installers/windows.nsi` failed in CI with `Invalid command: "${GetSize}"` because `FileFunc.nsh` was included but `GetSize` was never `!insertmacro`-d, and the `!include` lines were at the bottom of the script (NSIS is single-pass — every macro must be inserted before its first use). Moved all `!include` and `!insertmacro` directives (`MUI2`, `LogicLib`, `FileFunc/GetSize`, `WordFunc/WordReplace/un.WordReplace`) to the top of the file.

### Added (carryover from v0.1.4 — never published a Release)
- 🪟 **Proper Windows installer** — `notepatra-setup-0.1.5.exe` with HKCU Uninstall registry entry, generated `uninstall.exe`, Start Menu + Desktop shortcuts, optional PATH integration. See v0.1.4 entry below for full details.
- 🪟 `install.ps1` PowerShell installer also writes the Uninstall registry key + drops `uninstall.ps1`.
- 📊 Live 3-platform download counter on website footer using 🐧 / 🍎 / 🪟 icons.
- 🐛 `notepatra --version` no longer hard-coded to v0.1.0 — driven by `NOTEPATRA_VERSION` compile-time define from CMake project version.
- 🛠 `scripts/bump_version.sh` — single-command release bump (used for the first time on this release).

### Verifying this release
Same as previous — SHA-256, cosign, SLSA. See `SECURITY.md`.


## [0.1.4] — 2026-04-09

### Added
- 🪟 **Proper Windows installer** — `notepatra-setup-0.1.4.exe` (NSIS MUI2). v0.1.0–v0.1.3 only shipped a portable zip, so Notepatra never appeared in Windows Settings → Apps → Installed apps and couldn't be uninstalled the normal way. The new installer:
  - Installs to `%LOCALAPPDATA%\Notepatra` per-user (no UAC prompt)
  - Writes the `HKCU\…\Uninstall\Notepatra` registry key with `DisplayName`, `DisplayVersion`, `Publisher`, `InstallLocation`, `DisplayIcon`, `UninstallString`, `EstimatedSize`, `URLInfoAbout`, `HelpLink` so it appears properly in "Installed apps"
  - Generates `uninstall.exe` that removes files + registry + shortcuts + PATH entry
  - Creates Start Menu shortcuts under "Notepatra" + optional Desktop shortcut
  - Optionally adds `notepatra` to user PATH (Components page lets user opt out)
  - Cosign-signed and SLSA-attested same as the zip
- 🪟 **`install.ps1` (PowerShell one-liner installer) now also writes the Uninstall registry key** and drops an `uninstall.ps1` next to the binary, so users who run `irm https://notepatra.org/install.ps1 | iex` also get a proper "Installed apps" entry without having to download the .exe installer.
- 📊 **Live download counter on the website footer** — pulls from the GitHub Releases API on every page load and shows per-platform totals (🐧 Linux / 🍎 macOS / 🪟 Windows) using the platform icons. Sums every binary across every release (excluding `.sig`/`.pem` signature siblings).
- 📦 The portable `.zip` is still available on the release page for users who want it (USB drives, restricted environments, or "I don't want anything in my registry").

### Fixed
- 🔗 Stale `v0.1.0` references on the website homepage (JSON-LD `softwareVersion`, hero badge, SHA256SUMS link) bumped to current version.

### Verifying this release
Same as 0.1.3 — SHA-256, cosign, SLSA. The new installer `.exe` is included in `SHA256SUMS` and has its own `.sig`/`.pem` cosign artifacts.

---

## [0.1.3] — 2026-04-09

### Fixed
- 🎨 **C++ / C / C# / JavaScript preprocessor directives now paint brown-bold on all platforms.** v0.1.2's palette function matched on `description().contains("preproc")` but the QScintilla lexer description is literally `"Pre-processor block"` (with a hyphen), so the substring check missed it and `#include` / `#define` / `#if` lines rendered in default black instead of Notepad++'s `#804000` brown. Now also matches `"pre-proc"` and `"processor"` as substrings.
- 🧪 **Extracted the Notepad++ palette into `src/npp_palette.{h,cpp}`** as a free function so it can be unit-tested without pulling in the full Editor + Rust core link graph. `Editor::applyNotepadPlusPalette` now delegates to the free function.

### Added
- ✅ **`test_palette.cpp`** — per-style color verification test that instantiates every QsciLexer we ship (C++, JS, Python, SQL, JSON, Bash, Markdown, …), applies the Notepad++ palette, and asserts exact RGB colors + bold/italic for keyword / comment / number / string / operator / preprocessor / secondary-keyword styles. Caught the preprocessor-hyphen bug above.
- ✅ **`test_ollama.cpp`** — end-to-end test that hits a real local Ollama daemon to verify `OllamaClient::isAvailable()` (QEventLoop+QTimer probe), `OllamaClient::listModels()` parses `/api/tags` correctly, and `setModel()` / `model()` round-trip. Skipped (exit 0) if Ollama isn't running so CI stays green on runners without Ollama.

### Verifying this release
Same pipeline as 0.1.2 — SHA-256, cosign, SLSA. See `SECURITY.md`.

---

## [0.1.2] — 2026-04-09

### Fixed
- 🎨 **Syntax highlighting on Windows now paints keywords, strings, comments, numbers, and operators.** v0.1.1's Windows binary loaded the right QScintilla lexers but rendered almost nothing visually — keywords stayed black, strings stayed black, comments stayed black. The root cause was that QScintilla's built-in default per-style colors aren't reliably set on Windows when a lexer is assigned cold. Notepatra now explicitly paints every style slot in the Notepad++ default palette (keywords blue+bold, comments green+italic, strings gray, numbers orange, operators bold, preprocessor brown) using each lexer's own `description()` so the palette applies to all 40+ languages without hard-coding per-lexer style constants. Switching language via the Language menu now highlights immediately.
- 🤖 **AI Assistant: Ollama model list is now dynamic.** Previous versions hard-coded a list that usually didn't match what the user actually had installed (e.g. the default was `qwen3.5:9b` but many users have `qwen2.5:7b` or `llama3.2`). The panel now calls Ollama's `/api/tags` endpoint on open and populates the dropdown with whatever models are actually installed. Added a ↻ refresh button and a status line that shows "Ollama: N models detected" or an error ("Ollama not running. Start it: ollama serve") instead of silently failing.
- 🤖 **Ollama availability probe reliability on Windows.** `QNetworkReply::waitForReadyRead()` is unreliable for localhost sockets on Windows; replaced with a `QEventLoop` + `QTimer` pattern that has a hard 3-second timeout and properly reports whether the probe finished.
- ⌨ **Ctrl+B now actually jumps between matching braces** (Notepad++ "Go to Matching Brace"). Previously it only highlighted the pair and selected the range — the caret never moved, so pressing it again did nothing visible. Now the caret moves to the matching brace so pressing Ctrl+B again swivels back to the original position.
- 📝 Removed the cursor-movement hook that auto-cleared brace highlight on every tiny caret move — that hook was hiding Ctrl+B's effect instantly.

### Verifying this release
Same as 0.1.1 — SHA-256 checksums in `SHA256SUMS`, cosign signatures on every artifact, SLSA build provenance attestations. See `SECURITY.md`.

---

## [0.1.1] — 2026-04-06

### Fixed
- 🪟 **Windows: Markdown / SQL / JSON syntax highlighting now works.** v0.1.0's Windows binary used a third-party CMake wrapper for QScintilla that was missing the Lexilla bindings. The lexer C++ classes existed but were no-op stubs at runtime. Switched back to Riverbank's official QScintilla 2.14.1 source via qmake/nmake — same source path Linux and macOS already used.
- 🪟 **Windows: notepatra.exe now has an embedded icon and version info.** v0.1.0 shipped without `resources/notepatra.rc` and `resources/notepatra.ico`, so MSVC's resource compiler had nothing to embed. Generated a multi-resolution `.ico` (16/24/32/48/64/128/256) and a Windows resource script with full VERSIONINFO (CompanyName, FileDescription, LegalCopyright, ProductVersion). Right-click → Properties → Details now shows real metadata.
- 🍎 **macOS: Notepatra.app now has an embedded icon.** Generated a proper `notepatra.icns` with all required Apple icon sizes (16/32/128/256/512/1024) plus retina @2x variants. Finder now shows the real icon, not the generic app icon.
- 🐧 **Linux: launcher icon now resolves through hicolor theme.** v0.1.0's `install.sh` set `Icon=accessories-text-editor` in the desktop entry, so launchers showed a generic editor icon. Now downloads the Notepatra PNGs into `~/.local/share/icons/hicolor/<size>x<size>/apps/notepatra.png` for sizes 16/32/48/64/128/256 and runs `gtk-update-icon-cache`. Desktop entry uses `Icon=notepatra` which resolves through the hicolor theme search path.
- 📝 **JSON files with CRLF line endings were misclassified as JavaScript.** `editor.cpp` had a CRLF-blind heuristic: `trimmed.startsWith("{\n")`. On Windows, JSON files almost always have CRLF line endings, so the second character is `\r` not `\n`. Replaced with a CRLF-agnostic check. Affects all platforms.
- 📝 Empty `#ifdef HAS_LEXER_COFFEESCRIPT` block in `editor.cpp` had no body — added the missing `QsciLexerCoffeeScript` instantiation.
- 📝 The Diff lexer was incorrectly wrapped in `#ifdef HAS_LEXER_D` (the D language guard) — removed the wrong wrap. Diff highlighting now works.

### Added
- 🛡 **`SECURITY.md`** with full vulnerability disclosure policy, threat model, and verification guide for SHA-256 + cosign + SLSA.
- 🛡 **RFC 9116 `/.well-known/security.txt`** with contact, policy, and acknowledgments URLs.
- 🛡 **GitHub private vulnerability reporting** enabled.
- 🔐 **SHA-256 checksums** generated for every release artifact and shipped as `SHA256SUMS`.
- 🔐 **Cosign signatures (Sigstore)** — keyless OIDC signing tied to the official `singhpratech/notepatra` GitHub Actions workflow, certs recorded in the public Rekor transparency log.
- 🔐 **SLSA build provenance attestations** — cryptographically links each binary to the git commit + workflow file + runner environment.
- 🔐 **`install.sh` and `install.ps1` now verify SHA-256 before extracting** and refuse to install on mismatch.
- ✅ **Lexer smoke test** (`test_lexers.cpp`) runs in CI on all 3 platforms via a CMake target. Catches the class of bug where a lexer is instantiated but is a no-op stub.
- ✅ **Windows runtime smoke test** — `notepatra.exe --version` actually runs in CI after DLL bundling.
- 🔍 **CodeQL static analysis** workflow runs on every PR + weekly cron with `security-extended` query pack.
- 🤖 **Dependabot weekly** scans for cargo and github-actions updates.
- 📊 **Daily download stats** — `https://notepatra.org/stats.json` updated automatically every 06:00 UTC.
- 🪪 **Plain-English warranty disclaimer** in README and website footer (GPL-3.0 §15 and §16 in plain English).
- 📜 **Version History section** on the website (Notepad++ style, append-only).
- 🚦 **IndexNow ping workflow** — notifies Bing/Yandex/Seznam/Naver on every docs/ push.
- 🌐 **Website security headers** — Content-Security-Policy, X-Content-Type-Options, Referrer-Policy, Permissions-Policy via meta tags.

### Changed
- 🐧 **macOS Intel** is no longer shipped as a pre-built binary. Apple stopped selling Intel Macs in 2023 and the GitHub Actions `macos-13` runner has been unreliable. macOS Apple Silicon (M1/M2/M3/M4) covers all current Macs. Intel users can build from source.
- 🪟 **Windows download is bigger** because it now bundles the full Qt runtime + the Qt platforms plugin manually (instead of relying on `windeployqt`'s unreliable transitive dependency scan). Trade-off: ~5 MB larger zip in exchange for the binary actually starting on every Windows install.
- 📦 **Per-version release notes** — every release on GitHub Releases now uses `release_notes/<tag>.md` as its body instead of auto-generated commit titles.

### Honest about what's still NOT done (in `SECURITY.md`)
- ❌ Authenticode code signing on Windows (requires ~$300/year EV cert)
- ❌ Apple notarization on macOS ($99/year Apple Developer)
- ❌ LSP support (planned for v0.2.0)
- ❌ Linux ARM64 builds (planned for v0.1.2)
- ❌ Pinning every GitHub Action by commit SHA (Dependabot helps)

### Verifying this release

```sh
# Quick: SHA-256
sha256sum -c SHA256SUMS --ignore-missing

# Better: Sigstore
cosign verify-blob \
  --certificate-identity-regexp '^https://github.com/singhpratech/notepatra/' \
  --certificate-oidc-issuer 'https://token.actions.githubusercontent.com' \
  --certificate notepatra-linux-x64.tar.gz.pem \
  --signature  notepatra-linux-x64.tar.gz.sig \
  notepatra-linux-x64.tar.gz

# Best: SLSA
gh attestation verify notepatra-linux-x64.tar.gz --owner singhpratech
```

Full guide in [SECURITY.md](SECURITY.md).

---

## [0.1.0] — 2026-04-06

### First Public Release

**Core**
- Native C++ (Qt5 + QScintilla) editor with Rust core library
- 100+ file types with 44 language lexers
- Memory-mapped file I/O handles files up to 2 GB (full visibility, no truncation)
- Aho-Corasick search engine (Rust) for fast literal matching
- Myers diff algorithm (Rust) for file comparison
- 5.1 MB standalone binary
- 105/105 automated tests passing
- Cross-platform: Linux, macOS (Intel + Apple Silicon), Windows

**Editor**
- Tabbed editing with drag, reorder, middle-click close, double-click new tab
- Tab right-click: Close, Close Others, Close Left/Right, Save, Save As, Rename, Copy Full Path, Copy Filename, Copy Directory, Open Folder, Open Terminal, Read-Only, Color Tag (7 colors + custom)
- 3 themes: Light, Dark, Monokai (Settings > Theme, persisted)
- Session persistence — reopens all files, cursor positions, window size on restart
- Crash recovery — auto-saves unsaved work every 10 seconds, restores on crash
- File change detection — notifies when external programs modify open files
- Recent Files menu (persisted across sessions)
- Drag-and-drop file open
- Double-click word highlight (all occurrences in orange)
- Ctrl+B brace matching — highlights both braces + selects everything between
- Macro recording — Start (Ctrl+Shift+R), Stop (Ctrl+Shift+T), Playback (Ctrl+Shift+P), Run Multiple Times, Save/Load .macro files
- Code folding, bookmarks, auto-complete, indent guides, line numbers
- Custom scrollbars (rounded, modern)
- Pastel green current line highlight
- Word count in status bar
- Encoding conversion (UTF-8, ANSI, ISO-8859-1, UTF-16)
- Git gutter auto-refresh on save

**Languages (44 lexers)**
- Python, JavaScript, CoffeeScript, C, C++, C#, D, Java, HTML/PHP, CSS, XML, JSON, SQL, Bash, Batch, Ruby, Perl, Lua, TCL, Fortran, Fortran77, MATLAB, Octave, IDL, NASM, MASM, Verilog, VHDL, TeX, PostScript, POV-Ray, Spice, AVS, Properties, PO, IntelHex, SRecord, Markdown, YAML, Diff, Pascal, CMake, Makefile
- SQL variants: T-SQL, PL/SQL, MySQL, PostgreSQL, SQLite

**Plugins (inbuilt)**
- JSON Tools — Format, Minify, Fix+Format (Rust), AI Fix (Ollama)
  - Fixes: missing braces, trailing commas, single quotes, unquoted keys, missing `{` after `[`, nested object detection
  - Preserves original key order
  - Detailed fix report showing every issue found
- HTML Tools — Format (2/4 spaces), Minify, Fix+Format, AI Fix (Ollama)
  - Fixes: unclosed tags, missing closers, broken nesting
- Bracket Tools — Check (with line numbers), Auto-Fix, AI Fix (Ollama)
  - Detects: mismatched (), [], {}, begin/end, if/fi, do/done
- SQL Formatter — UPPERCASE/lowercase keywords, configurable indent
- Compare / Diff — pick any two tabs or tab vs file
  - Side-by-side Scintilla editors with syntax highlighting
  - +/- markers, Prev/Next navigation
  - Ignore whitespace, case, empty lines
- Git Integration — changed files panel, branch display, Push/Pull/Refresh, Open on GitHub, git gutter margins

**AI Integration (Ollama — local, private, no cloud)**
- AI Assistant panel (Ctrl+Shift+A) with 8 actions: Explain, Find Bugs, Refactor, Write Tests, Add Comments, Generate Docs, Optimize, Translate
- AI Fix button in JSON, HTML, and Bracket tools — hybrid approach (regex for speed, AI for intelligence)
- Ollama status indicator (green/red dot) with model selector dropdown
- Default model: qwen3.5:9b, also supports: gemma4:e4b, llama3.2:3b, codellama:7b, deepseek-coder-v2:16b, mistral:7b, starcoder2:7b
- Setup instructions shown when Ollama not available

**Search**
- 5-tab Find/Replace: Find, Replace, Find in Files, Mark, Go to Line/Offset
- 3 search modes: Normal, Extended (\n, \r, \t, \xNN), Regular expression
- Find All in Current Document — results in bottom panel, double-click to jump
- Find All in All Opened Documents
- Replace All in All Opened Documents
- Find in Files — recursive directory search with file filters
- Mark All with visual indicators
- Search history (last 20 searches)

**Features**
- Built-in Terminal — opens as tab, real bash/cmd/zsh commands, cd works
- REST Client — send HTTP requests, see responses with pretty JSON
- Hex Editor — color-coded hex dump (offset, hex bytes, ASCII columns)
- Markdown Converter — selection to table, list, code block, bold, italic, link, heading, HTML-to-markdown
- File Explorer sidebar (Ctrl+Shift+E)
- Function List panel — lists functions/classes, double-click to navigate
- Preferences dialog (6 tabs: General, Editing, Margins, New Document, Tab Settings, Auto-Completion)

**Plugin System**
- User plugins via shared libraries (.so Linux, .dylib macOS, .dll Windows)
- Simple C API: export `notepatra_plugin_name()` and `notepatra_plugin_run()` to create a plugin
- Plugins appear in menu with author/version info

**CLI**
- `notepatra --version` — show version
- `notepatra --help` — show usage
- `notepatra --line N file` — open file at line N
- `notepatra --theme Dark` — start with specific theme
- `notepatra file1 file2 ...` — open multiple files

**Install**
- One-command install: `curl -fsSL https://notepatra.org/install.sh | sh`
- Windows: `irm https://notepatra.org/install.ps1 | iex`
- GitHub Actions CI builds Linux x64, macOS ARM64, macOS x64, Windows x64
- Auto-creates GitHub Releases with downloadable binaries on tag push

**Security**
- Zero API keys or secrets in code or git history
- Ollama connects only to localhost (no external network)
- Plugin loading restricted to user-controlled directory
- Crash handler catches SIGSEGV/SIGABRT, saves recovery data
- No telemetry, no analytics, no phone-home

---

_Envisioned by Prateek Singh. Inspired by Notepad++. Built by Claude._
