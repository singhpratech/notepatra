<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="en" sourcelanguage="en">
<context>
    <name>AIPanel</name>
    <message numerus="yes">
        <location filename="../src/aipanel.cpp" line="+2489"/>
        <source>Ollama: %n model(s) detected · using %1</source>
        <extracomment>%n = number of models, %1 = selected model</extracomment>
        <translation>
            <numerusform>Ollama: %n model detected · using %1</numerusform>
            <numerusform>Ollama: %n models detected · using %1</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+801"/>
        <source>%n tab(s)</source>
        <translation>
            <numerusform>%n tab</numerusform>
            <numerusform>%n tabs</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n file(s)</source>
        <translation>
            <numerusform>%n file</numerusform>
            <numerusform>%n files</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+10"/>
        <source>%n redacted</source>
        <translation>
            <numerusform>%n redacted</numerusform>
            <numerusform>%n redacted</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+76"/>
        <source> · %n credential(s) redacted</source>
        <translation>
            <numerusform> · %n credential redacted</numerusform>
            <numerusform> · %n credentials redacted</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+820"/>
        <source>⚠ Redacted %n credential(s) from outgoing prompt — rotate any real secrets</source>
        <translation>
            <numerusform>⚠ Redacted %n credential from outgoing prompt — rotate any real secrets</numerusform>
            <numerusform>⚠ Redacted %n credentials from outgoing prompt — rotate any real secrets</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1225"/>
        <source>&lt;img src=&apos;:/icons/database.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;b&gt;%n conn(s)&lt;/b&gt;</source>
        <translation>
            <numerusform>&lt;img src=&apos;:/icons/database.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;b&gt;%n conn&lt;/b&gt;</numerusform>
            <numerusform>&lt;img src=&apos;:/icons/database.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;b&gt;%n conns&lt;/b&gt;</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2439"/>
        <source>applied, %n row(s) changed</source>
        <translation>
            <numerusform>applied, %n row changed</numerusform>
            <numerusform>applied, %n rows changed</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>DbConnectionsDialog</name>
    <message numerus="yes">
        <location filename="../src/dbconnections.cpp" line="+2940"/>
        <source>You are about to delete &lt;b&gt;all %n&lt;/b&gt; saved database connection(s). The saved-connections file will be wiped.</source>
        <translation>
            <numerusform>You are about to delete &lt;b&gt;all %n&lt;/b&gt; saved database connection. The saved-connections file will be wiped.</numerusform>
            <numerusform>You are about to delete &lt;b&gt;all %n&lt;/b&gt; saved database connections. The saved-connections file will be wiped.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+4"/>
        <source>You are about to remove &lt;b&gt;%n&lt;/b&gt; saved database connection(s) (was %1, now %2). The change writes immediately to disk.</source>
        <extracomment>%n = connections removed, %1 = count before, %2 = count after</extracomment>
        <translation>
            <numerusform>You are about to remove &lt;b&gt;%n&lt;/b&gt; saved database connection (was %1, now %2). The change writes immediately to disk.</numerusform>
            <numerusform>You are about to remove &lt;b&gt;%n&lt;/b&gt; saved database connections (was %1, now %2). The change writes immediately to disk.</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>DbTreeDialog</name>
    <message numerus="yes">
        <location filename="../src/dbtree.cpp" line="+489"/>
        <source>%n tables</source>
        <translation>
            <numerusform>%n table</numerusform>
            <numerusform>%n tables</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>%n cols</source>
        <translation>
            <numerusform>%n col</numerusform>
            <numerusform>%n cols</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>DiagramEditor</name>
    <message numerus="yes">
        <location filename="../src/diagram/diagram_editor.cpp" line="+200"/>
        <source>%n node(s)</source>
        <translation>
            <numerusform>%n node</numerusform>
            <numerusform>%n nodes</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n edge(s)</source>
        <translation>
            <numerusform>%n edge</numerusform>
            <numerusform>%n edges</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+4"/>
        <source>%1 · (%n node(s))</source>
        <extracomment>%1 is a .npd parse error (English; it is shared with the AI and MCP tools).</extracomment>
        <translation>
            <numerusform>%1 · (%n node)</numerusform>
            <numerusform>%1 · (%n nodes)</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>Editor</name>
    <message numerus="yes">
        <location filename="../src/editor.cpp" line="+585"/>
        <source>%1 cannot store %n character(s) in this document, starting on line %2: %3. Saving in %1 would replace them with &apos;?&apos;. Keep the file in UTF-8 instead (Encoding &gt; Convert to &gt; UTF-8).</source>
        <extracomment>%1 = encoding name, %2 = line number, %3 = the characters with their code points.</extracomment>
        <translation>
            <numerusform>%1 cannot store %n character in this document, starting on line %2: %3. Saving in %1 would replace it with &apos;?&apos;. Keep the file in UTF-8 instead (Encoding &gt; Convert to &gt; UTF-8).</numerusform>
            <numerusform>%1 cannot store %n characters in this document, starting on line %2: %3. Saving in %1 would replace them with &apos;?&apos;. Keep the file in UTF-8 instead (Encoding &gt; Convert to &gt; UTF-8).</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>FindReplaceDialog</name>
    <message numerus="yes">
        <location filename="../src/findreplace.cpp" line="+812"/>
        <source>Count: %n match(es) for &quot;%1&quot;</source>
        <translation>
            <numerusform>Count: %n match for &quot;%1&quot;</numerusform>
            <numerusform>Count: %n matches for &quot;%1&quot;</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+57"/>
        <source>Find All in Current Document: %n hit(s)</source>
        <translation>
            <numerusform>Find All in Current Document: %n hit</numerusform>
            <numerusform>Find All in Current Document: %n hits</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+55"/>
        <location line="+291"/>
        <source>%n hit(s)</source>
        <translation>
            <numerusform>%n hit</numerusform>
            <numerusform>%n hits</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="-290"/>
        <location line="+198"/>
        <location line="+93"/>
        <source>%n file(s)</source>
        <translation>
            <numerusform>%n file</numerusform>
            <numerusform>%n files</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="-135"/>
        <source>Replace All: %n occurrence(s) replaced</source>
        <translation>
            <numerusform>Replace All: %n occurrence replaced</numerusform>
            <numerusform>Replace All: %n occurrences replaced</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+41"/>
        <source>%n occurrence(s)</source>
        <translation>
            <numerusform>%n occurrence</numerusform>
            <numerusform>%n occurrences</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+147"/>
        <source>Marked first %1 of %n occurrence(s) — capped for performance on large files</source>
        <translation>
            <numerusform>Marked first %1 of %n occurrence — capped for performance on large files</numerusform>
            <numerusform>Marked first %1 of %n occurrences — capped for performance on large files</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+4"/>
        <source>Marked %n occurrence(s)</source>
        <translation>
            <numerusform>Marked %n occurrence</numerusform>
            <numerusform>Marked %n occurrences</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>FontPackDialog</name>
    <message numerus="yes">
        <location filename="../src/fontpack_dialog.cpp" line="+237"/>
        <source>Downloading %n font(s)…</source>
        <translation>
            <numerusform>Downloading %n font…</numerusform>
            <numerusform>Downloading %n fonts…</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+19"/>
        <source>Removed %n font(s). Currently-rendered text keeps the previous family until you restart Notepatra.</source>
        <translation>
            <numerusform>Removed %n font. Currently-rendered text keeps the previous family until you restart Notepatra.</numerusform>
            <numerusform>Removed %n fonts. Currently-rendered text keeps the previous family until you restart Notepatra.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+33"/>
        <source>Done — installed %n font(s).</source>
        <translation>
            <numerusform>Done — installed %n font.</numerusform>
            <numerusform>Done — installed %n fonts.</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>FormatterPanel</name>
    <message numerus="yes">
        <location filename="../src/fmtpanel.cpp" line="+473"/>
        <source>%n comma(s)</source>
        <extracomment>Change summary; a + or − sign is put directly before it.</extracomment>
        <translation>
            <numerusform>%n comma</numerusform>
            <numerusform>%n commas</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>%n brace(s)</source>
        <extracomment>Change summary; a + or − sign is put directly before it.</extracomment>
        <translation>
            <numerusform>%n brace</numerusform>
            <numerusform>%n braces</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>%n bracket(s)</source>
        <extracomment>Change summary; a + or − sign is put directly before it.</extracomment>
        <translation>
            <numerusform>%n bracket</numerusform>
            <numerusform>%n brackets</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n quote(s)</source>
        <extracomment>Change summary; a + or − sign is put directly before it.</extracomment>
        <translation>
            <numerusform>%n quote</numerusform>
            <numerusform>%n quotes</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>+%n single quote(s)</source>
        <translation>
            <numerusform>+%n single quote</numerusform>
            <numerusform>+%n single quotes</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>%n colon(s)</source>
        <extracomment>Change summary; a + or − sign is put directly before it.</extracomment>
        <translation>
            <numerusform>%n colon</numerusform>
            <numerusform>%n colons</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>GitPanel</name>
    <message numerus="yes">
        <location filename="../src/gitpanel.cpp" line="+1104"/>
        <source>… and %n more</source>
        <translation>
            <numerusform>… and %n more</numerusform>
            <numerusform>… and %n more</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+4"/>
        <source>This is not tracked by Git, so discarding it permanently deletes %n file(s) from disk (git clean -f). They cannot be recovered:
%1</source>
        <extracomment>%1 = the list of files, one per line.</extracomment>
        <translation>
            <numerusform>This is not tracked by Git, so discarding it permanently deletes %n file from disk (git clean -f). It cannot be recovered:
%1</numerusform>
            <numerusform>This is not tracked by Git, so discarding it permanently deletes %n files from disk (git clean -f). They cannot be recovered:
%1</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>%n nested repository folder(s) are left in place.</source>
        <translation>
            <numerusform>%n nested repository folder is left in place.</numerusform>
            <numerusform>%n nested repository folders are left in place.</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>InlineEditDialog</name>
    <message numerus="yes">
        <location filename="../src/inlineedit.cpp" line="+71"/>
        <source>%1 · %n line(s)</source>
        <extracomment>%1 = language name, %n = number of selected lines</extracomment>
        <translation>
            <numerusform>%1 · %n line</numerusform>
            <numerusform>%1 · %n lines</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>MainWindow</name>
    <message numerus="yes">
        <location filename="../src/mainwindow.cpp" line="+6753"/>
        <source>Macro played %n time(s).</source>
        <translation>
            <numerusform>Macro played %n time.</numerusform>
            <numerusform>Macro played %n times.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+362"/>
        <source>Noter — %n reminder(s) fired while you were away</source>
        <translation>
            <numerusform>Noter — %n reminder fired while you were away</numerusform>
            <numerusform>Noter — %n reminders fired while you were away</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>McpBridge</name>
    <message numerus="yes">
        <location filename="../src/mcp_bridge.cpp" line="+3783"/>
        <source>save_all: save %n modified file(s) to disk</source>
        <translation>
            <numerusform>save_all: save %n modified file to disk</numerusform>
            <numerusform>save_all: save %n modified files to disk</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>%n modified file(s)</source>
        <translation>
            <numerusform>%n modified file</numerusform>
            <numerusform>%n modified files</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n untitled tab(s)</source>
        <translation>
            <numerusform>%n untitled tab</numerusform>
            <numerusform>%n untitled tabs</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+47"/>
        <source>%1 in &apos;%2&apos;: %1 the last %n edit(s)</source>
        <extracomment>%1 is the verb name undo or redo (kept in English), %2 the tab, %n the number of edits.</extracomment>
        <translation>
            <numerusform>%1 in &apos;%2&apos;: %1 the last %n edit</numerusform>
            <numerusform>%1 in &apos;%2&apos;: %1 the last %n edits</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>apply_edit in %1 open tab(s): %2 (%n match(es) in total)</source>
        <extracomment>%1 = number of open tabs, %2 = the edit; %n = matches in total.</extracomment>
        <translation type="vanished">
            <numerusform>apply_edit in %1 open tab(s): %2 (%n match in total)</numerusform>
            <numerusform>apply_edit in %1 open tab(s): %2 (%n matches in total)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+467"/>
        <source>apply_edit in %1: %2 (%n match(es) in total)</source>
        <extracomment>%1 = &quot;N open tab(s)&quot;, %2 = the edit; %n = matches in total.</extracomment>
        <translation>
            <numerusform>apply_edit in %1: %2 (%n match in total)</numerusform>
            <numerusform>apply_edit in %1: %2 (%n matches in total)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n open tab(s)</source>
        <translation>
            <numerusform>%n open tab</numerusform>
            <numerusform>%n open tabs</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+4"/>
        <source>apply_edit in &apos;%1&apos;: %2 (%n match(es))</source>
        <translation>
            <numerusform>apply_edit in &apos;%1&apos;: %2 (%n match)</numerusform>
            <numerusform>apply_edit in &apos;%1&apos;: %2 (%n matches)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+575"/>
        <source>git add in %1: stage %n file(s)</source>
        <translation>
            <numerusform>git add in %1: stage %n file</numerusform>
            <numerusform>git add in %1: stage %n files</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>git reset in %1: unstage %n file(s) (the working copy is kept)</source>
        <translation>
            <numerusform>git reset in %1: unstage %n file (the working copy is kept)</numerusform>
            <numerusform>git reset in %1: unstage %n files (the working copy is kept)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>git checkout -- in %1: discard the uncommitted changes in %n file(s)</source>
        <translation>
            <numerusform>git checkout -- in %1: discard the uncommitted changes in %n file</numerusform>
            <numerusform>git checkout -- in %1: discard the uncommitted changes in %n files</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+37"/>
        <source>git commit on branch &apos;%1&apos; in %2: %n staged file(s); hooks run</source>
        <translation>
            <numerusform>git commit on branch &apos;%1&apos; in %2: %n staged file; hooks run</numerusform>
            <numerusform>git commit on branch &apos;%1&apos; in %2: %n staged files; hooks run</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+93"/>
        <source>git stash push -u in %1: set aside the changes in %n file(s), untracked ones included</source>
        <translation>
            <numerusform>git stash push -u in %1: set aside the changes in %n file, untracked ones included</numerusform>
            <numerusform>git stash push -u in %1: set aside the changes in %n files, untracked ones included</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+4"/>
        <source>git stash push -u in %1: set aside the changes in %n file(s), untracked ones included (&apos;%2&apos;)</source>
        <extracomment>%2 is the stash message the client supplied.</extracomment>
        <translation>
            <numerusform>git stash push -u in %1: set aside the changes in %n file, untracked ones included (&apos;%2&apos;)</numerusform>
            <numerusform>git stash push -u in %1: set aside the changes in %n files, untracked ones included (&apos;%2&apos;)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+264"/>
        <source>snooze the reminder on note &apos;%1&apos; for %n minute(s), until %2</source>
        <translation>
            <numerusform>snooze the reminder on note &apos;%1&apos; for %n minute, until %2</numerusform>
            <numerusform>snooze the reminder on note &apos;%1&apos; for %n minutes, until %2</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>OllamaStatus</name>
    <message numerus="yes">
        <location filename="../src/ollamastatus.h" line="+66"/>
        <source>Ollama running (%n model(s))</source>
        <translation>
            <numerusform>Ollama running (%n model)</numerusform>
            <numerusform>Ollama running (%n models)</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>ProjectSearch</name>
    <message numerus="yes">
        <source>%1 hits in %n file(s)</source>
        <translation type="vanished">
            <numerusform>%1 hits in %n file</numerusform>
            <numerusform>%1 hits in %n files</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;Found %1 matches across %n file(s).&lt;/b&gt;</source>
        <translation type="vanished">
            <numerusform>&lt;b&gt;Found %1 matches across %n file.&lt;/b&gt;</numerusform>
            <numerusform>&lt;b&gt;Found %1 matches across %n files.&lt;/b&gt;</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location filename="../src/projectsearch.cpp" line="+1527"/>
        <source>%n match(es)</source>
        <translation>
            <numerusform>%n match</numerusform>
            <numerusform>%n matches</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+17"/>
        <source>&lt;b&gt;Found %1 across %n file(s).&lt;/b&gt;</source>
        <extracomment>%1 = &quot;N match(es)&quot;.</extracomment>
        <translation>
            <numerusform>&lt;b&gt;Found %1 across %n file.&lt;/b&gt;</numerusform>
            <numerusform>&lt;b&gt;Found %1 across %n files.&lt;/b&gt;</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+5"/>
        <source>Scanned %1 of %2 files (%3%). %n file(s) still to go.&lt;br&gt;&lt;br&gt;Continuing may use 500&amp;nbsp;MB+ of RAM and take longer. What do you want to do?</source>
        <translation>
            <numerusform>Scanned %1 of %2 files (%3%). %n file still to go.&lt;br&gt;&lt;br&gt;Continuing may use 500&amp;nbsp;MB+ of RAM and take longer. What do you want to do?</numerusform>
            <numerusform>Scanned %1 of %2 files (%3%). %n files still to go.&lt;br&gt;&lt;br&gt;Continuing may use 500&amp;nbsp;MB+ of RAM and take longer. What do you want to do?</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+327"/>
        <source>No matches — scanned %n file(s), %1 lines in %2.</source>
        <translation>
            <numerusform>No matches — scanned %n file, %1 lines in %2.</numerusform>
            <numerusform>No matches — scanned %n files, %1 lines in %2.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+9"/>
        <source>⏸ Stopped at user request — showing %1 across %n file(s) · %2 lines scanned · %3. Search again to see more results.</source>
        <extracomment>%1 = &quot;N match(es)&quot;.</extracomment>
        <translation>
            <numerusform>⏸ Stopped at user request — showing %1 across %n file · %2 lines scanned · %3. Search again to see more results.</numerusform>
            <numerusform>⏸ Stopped at user request — showing %1 across %n files · %2 lines scanned · %3. Search again to see more results.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+7"/>
        <source>✓ %1 across %n file(s) · scanned %2, %3 lines in %4.</source>
        <extracomment>%1 = &quot;N match(es)&quot;, %2 = &quot;N file(s)&quot; scanned.</extracomment>
        <translation>
            <numerusform>✓ %1 across %n file · scanned %2, %3 lines in %4.</numerusform>
            <numerusform>✓ %1 across %n files · scanned %2, %3 lines in %4.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+30"/>
        <source>No matches · scanned %n file(s) in %1.</source>
        <translation>
            <numerusform>No matches · scanned %n file in %1.</numerusform>
            <numerusform>No matches · scanned %n files in %1.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>Stopped at your request · kept %1 across %n file(s) · %2.</source>
        <extracomment>%1 = &quot;N match(es)&quot;.</extracomment>
        <translation>
            <numerusform>Stopped at your request · kept %1 across %n file · %2.</numerusform>
            <numerusform>Stopped at your request · kept %1 across %n files · %2.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>Found %1 across %n file(s) in %2.</source>
        <extracomment>%1 = &quot;N match(es)&quot;.</extracomment>
        <translation>
            <numerusform>Found %1 across %n file in %2.</numerusform>
            <numerusform>Found %1 across %n files in %2.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>⏸ Stopped at user request — showing %1 matches across %n file(s) · %2 lines scanned · %3. Search again to see more results.</source>
        <translation type="vanished">
            <numerusform>⏸ Stopped at user request — showing %1 matches across %n file · %2 lines scanned · %3. Search again to see more results.</numerusform>
            <numerusform>⏸ Stopped at user request — showing %1 matches across %n files · %2 lines scanned · %3. Search again to see more results.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>✓ %1 matches across %n file(s) · scanned %2 files, %3 lines in %4.</source>
        <translation type="vanished">
            <numerusform>✓ %1 matches across %n file · scanned %2 files, %3 lines in %4.</numerusform>
            <numerusform>✓ %1 matches across %n files · scanned %2 files, %3 lines in %4.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+49"/>
        <source>%n hit(s)</source>
        <translation>
            <numerusform>%n hit</numerusform>
            <numerusform>%n hits</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="-453"/>
        <location line="+454"/>
        <source>%n file(s)</source>
        <translation>
            <numerusform>%n file</numerusform>
            <numerusform>%n files</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>RestClient</name>
    <message numerus="yes">
        <location filename="../src/restclient.cpp" line="+771"/>
        <source>Not sent: undefined variable(s) %1</source>
        <extracomment>%1 = the variable name(s), comma-separated; the count picks the plural form</extracomment>
        <translation>
            <numerusform>Not sent: undefined variable %1</numerusform>
            <numerusform>Not sent: undefined variables %1</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>SearchResultsPanel</name>
    <message numerus="yes">
        <location filename="../src/searchresults.cpp" line="+459"/>
        <source>%n hit(s)</source>
        <translation>
            <numerusform>%n hit</numerusform>
            <numerusform>%n hits</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n file(s)</source>
        <translation>
            <numerusform>%n file</numerusform>
            <numerusform>%n files</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+24"/>
        <source>  %1 (%n hit(s))</source>
        <extracomment>Search results file row: %1 = file name, %n = number of hits.</extracomment>
        <translation>
            <numerusform>  %1 (%n hit)</numerusform>
            <numerusform>  %1 (%n hits)</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>SqlFmtPanel</name>
    <message numerus="yes">
        <location filename="../src/sqlfmtpanel.cpp" line="+544"/>
        <source>Fixed in %1 s with %2 char(s) changed</source>
        <extracomment>%1 is seconds, %2 a signed character delta such as +12 or -3.</extracomment>
        <translation>
            <numerusform>Fixed in %1 s with %2 char changed</numerusform>
            <numerusform>Fixed in %1 s with %2 chars changed</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>SqlNotebookWidget</name>
    <message numerus="yes">
        <location filename="../src/sql_notebook.cpp" line="+49"/>
        <source>... (%n more lines)</source>
        <extracomment>Shown under a cut-off SQL cell preview; %n is the number of hidden lines.</extracomment>
        <translation>
            <numerusform>... (%n more line)</numerusform>
            <numerusform>... (%n more lines)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+590"/>
        <source>%n row(s) in %1 ms (truncated: showing the first %2 rows)</source>
        <translation>
            <numerusform>%n row in %1 ms (truncated: showing the first %2 rows)</numerusform>
            <numerusform>%n rows in %1 ms (truncated: showing the first %2 rows)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n row(s) in %1 ms</source>
        <translation>
            <numerusform>%n row in %1 ms</numerusform>
            <numerusform>%n rows in %1 ms</numerusform>
        </translation>
    </message>
</context>
</TS>
