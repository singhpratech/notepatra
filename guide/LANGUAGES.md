# Languages, phonetic typing and the On-Screen Keyboard

Notepatra speaks your language and types your script, on any physical keyboard. The illustrated version of this page is [notepatra.org/languages.html](https://notepatra.org/languages.html).

## The interface in 10 languages

- English, हिन्दी (Hindi), 日本語 (Japanese), 한국어 (Korean), Français, Español, Deutsch, Português (Brasil), 简体中文 (Simplified Chinese) and Русский (Russian).
- Pick one in **Settings > Preferences > General > Language > Interface language** (on a Mac: **Notepatra > Preferences… > General > Language**, or press ⌘,) and click OK or Apply. Menus, docks, dialogs, the status bar and the Welcome tab change at once, in every window. **No restart.** Your tabs, edits, undo history, the AI conversation, the Find text and the terminals stay as they are.
- Translated: menus, dialogs, the status bar, the Welcome tab, Preferences, Find and Replace, Project Search, the AI panel, Tahni (git), Compare, the database dialogs, the formatters, the REST client and the MCP approval cards. Qt's own standard buttons and dialogs follow your language too.
- What AI models and MCP clients receive stays in English (tool results, errors, the instructions sent to models), so every model and every MCP client behaves the same whichever language you pick.
- Noter is not translated yet.

### Hindi goes further

- The numbers Notepatra reports (line and column in the status bar, Find and Project Search counts, View > Summary) use Devanagari digits: `पंक्ति : ७ स्तंभ : १`. One setting, **Numbers**, brings back 0–9. Your files, the line-number margin and anything you copy keep 0–9.
- Qt ships no Hindi translation of its own buttons, so Notepatra brings one: standard dialogs say ठीक है and रद्द करें.
- With the Hindi interface, phonetic typing turns on by itself where you write text: plain text and Markdown files, new tabs, Noter and the AI prompt. It stays off in code files and in number, URL and password fields. **Turn on typing automatically in text** in Preferences switches this behaviour, in any interface language.
- **Hindi word suggestions** as you type: words from the document first, then from your other open documents, then from a built-in list of 50,000 common Hindi words. At most 10, best first; Tab takes one.

## Phonetic typing

Press `Ctrl+Shift+Space` (`Cmd+Shift+Space` on macOS), or use Edit > Phonetic Typing, and type a language in Latin letters. A list at the caret offers up to eight spellings; Space or punctuation inserts the highlighted one, Esc keeps the Latin letters.

| Language | How you type it |
|---|---|
| Hindi, Marathi, Bengali, Gujarati, Punjabi, Tamil, Telugu, Kannada, Malayalam | Phonetic Latin: `kaam` → काम, `kya` → क्या |
| Russian | Translit: `privet` → привет, `zh` ж, `shh` щ |
| Korean | 2-set keyboard or romanization → Hangul |
| Japanese | Romaji → hiragana and katakana (no kanji) |
| Chinese | Pinyin with tone marks: `ni3` → `nǐ` (no characters) |
| French, Spanish, German, Portuguese | Accents: `e'` → é, `n~` → ñ, `u"` → ü |

It works in the editor, the Find dialog, Go to Line and the AI prompt box, never in password fields, and in a code file it composes only inside comments and strings.

## On-Screen Keyboard

- **Tools > On-Screen Keyboard**, `Ctrl+Alt+K` (`Cmd+Option+K` on macOS), or the keyboard button in the status bar and at the bottom of every dialog or panel window with a text field.
- **21 layouts**: English (US); Hindi InScript and Hindi phonetic; InScript for Marathi, Bengali, Gujarati, Punjabi, Tamil, Telugu, Kannada and Malayalam; Korean 2-set; Japanese JIS kana and romaji; Chinese pinyin; French AZERTY; German QWERTZ; Spanish (Spain); Portuguese (Brazil, ABNT2); Russian ЙЦУКЕН and Russian translit.
- Types into **every text field of the app, into dialogs, and into the terminal's command line**, without taking focus. When a dialog opens, the keyboard moves onto it and comes back when it closes. Never into a password field.
- Click the keys, or choose **Type on your keyboard**: each physical key types what the chosen layout has in its place, and lights up.
- Float it (move, resize, make it see-through) or dock it at the bottom of the window. It remembers its layout, mode, position and docking.
- It cannot reach the operating system's own file dialogs or the Emoji & Symbols picker; your physical keys still work there.

## Emoji & Symbols, and Alt+X

- **Edit > Insert > Emoji & Symbols...**, `Ctrl+Shift+;`, or the editor's right-click menu. Search by English name and keyword, browse categories, pick a skin tone or a recent one. Emoji up to Emoji 15.1, plus a Characters section: punctuation, spaces and joiners, arrows, math, currency, Devanagari, box drawing, shapes and marks.
- Inserts at every caret as one undo step; Shift+Enter keeps the picker open.
- **Alt+X** (`Cmd+Option+X` on macOS): type `20B9` and press Alt+X to get ₹; press it after a character to see its code.
- **Edit > Normalize Unicode (NFC)** gives one spelling to text that looks the same but is stored two ways, and Find matches such text either way.

---

[Back to the README](../README.md) · [All guides](README.md) · [notepatra.org/languages.html](https://notepatra.org/languages.html)
