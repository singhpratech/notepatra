<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="ru" sourcelanguage="en">
<context>
    <name>AIPanel</name>
    <message>
        <location filename="../src/aipanel.cpp" line="+404"/>
        <source>&lt;div style=&apos;float:right;&apos;&gt;&lt;a href=&apos;copy-code://message/%1/block/%2&apos; style=&apos;color:#4EC9B0;font-size:10px;font-weight:600;text-decoration:none;padding:2px 8px;border-radius:8px;background:rgba(78,201,176,0.15);&apos;&gt;⧉ Copy code&lt;/a&gt;&lt;/div&gt;</source>
        <translation>&lt;div style=&apos;float:right;&apos;&gt;&lt;a href=&apos;copy-code://message/%1/block/%2&apos; style=&apos;color:#4EC9B0;font-size:10px;font-weight:600;text-decoration:none;padding:2px 8px;border-radius:8px;background:rgba(78,201,176,0.15);&apos;&gt;⧉ Копировать код&lt;/a&gt;&lt;/div&gt;</translation>
    </message>
    <message>
        <location line="+330"/>
        <source>Expand the AI panel to take the full window. Click again to restore. (F11)</source>
        <translation>Развернуть панель ИИ на всё окно. Нажмите ещё раз, чтобы восстановить. (F11)</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Close the AI dock (session stays — press Reset to clear chat)</source>
        <translation>Закрыть панель ИИ (сеанс сохраняется — нажмите «Сбросить», чтобы очистить чат)</translation>
    </message>
    <message>
        <location line="+70"/>
        <source>Local Ollama daemon · 11434</source>
        <translation>Локальная служба Ollama · 11434</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Hosted Ollama models · gpt-oss:120b · qwen3-coder:480b · deepseek-v3.1:671b</source>
        <translation>Облачные модели Ollama · gpt-oss:120b · qwen3-coder:480b · deepseek-v3.1:671b</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Self-hosted GGUF · llama-server on 8080</source>
        <translation>Собственный GGUF-сервер · llama-server на порту 8080</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>367 models routed across providers · paste OpenRouter key in Settings</source>
        <translation>367 моделей у разных поставщиков · вставьте ключ OpenRouter в настройках</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>OpenAI direct · GPT-4o / GPT-5 / o-series</source>
        <translation>OpenAI напрямую · GPT-4o / GPT-5 / серия o</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Azure OpenAI · enterprise Azure resource + deployment</source>
        <translation>Azure OpenAI · корпоративный ресурс Azure + развёртывание</translation>
    </message>
    <message>
        <location line="+129"/>
        <source>⚠ No %1 API key saved. Click &lt;b&gt;⚙ Settings&lt;/b&gt; next to the model dropdown to add one — both OpenRouter and OpenAI keys can be saved side by side.</source>
        <extracomment>%1 = AI provider name (OpenRouter, OpenAI, ...)</extracomment>
        <translation>⚠ API-ключ %1 не сохранён. Нажмите &lt;b&gt;⚙ Настройки&lt;/b&gt; рядом со списком моделей, чтобы добавить его — ключи OpenRouter и OpenAI можно сохранить одновременно.</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>✓ %1 connected · key %2 · click &lt;b&gt;⚙&lt;/b&gt; to change or remove</source>
        <extracomment>%1 = AI provider name, %2 = masked API key</extracomment>
        <translation>✓ %1 подключён · ключ %2 · нажмите &lt;b&gt;⚙&lt;/b&gt;, чтобы изменить или удалить его</translation>
    </message>
    <message>
        <location line="+48"/>
        <source>type to search (e.g. claude · xai · gpt · gemini)</source>
        <translation>поиск (например, claude · xai · gpt · gemini)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Refresh model list from the selected backend</source>
        <translation>Обновить список моделей из выбранного бэкенда</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>⚙ Settings</source>
        <translation>⚙ Настройки</translation>
    </message>
    <message>
        <source>AI Settings — manage OpenRouter / OpenAI keys</source>
        <translation type="vanished">Настройки ИИ — управление ключами OpenRouter / OpenAI</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Reset</source>
        <translation>Сбросить</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Reset the AI Assistant session</source>
        <translation>Сбросить сеанс ИИ-помощника</translation>
    </message>
    <message>
        <location line="+57"/>
        <source>Chat</source>
        <comment>AI mode</comment>
        <translation>Чат</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>General chat assistant — explain code, brainstorm, ask anything. Default mode. No agentic file edits, no DB tools.</source>
        <translation>Обычный чат-помощник — объяснить код, обсудить идеи, спросить что угодно. Режим по умолчанию. Без автономной правки файлов и без инструментов для баз данных.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Coding</source>
        <comment>AI mode</comment>
        <translation>Код</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Coding Agent — full agentic mode: read/write files, search workspace, apply diffs, run shell commands. Returns code, applies changes.</source>
        <translation>Агент для программирования — полностью автономный режим: чтение и запись файлов, поиск по рабочей области, применение различий, выполнение команд оболочки. Возвращает код и применяет изменения.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Data</source>
        <comment>AI mode</comment>
        <translation>Данные</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Data Analyst — query CSVs and saved DB connections, generate charts inline. Best with capable models (banner appears if a smaller model is loaded).</source>
        <translation>Аналитик данных — запросы к CSV и сохранённым подключениям к базам данных, графики прямо в чате. Лучше всего работает с мощными моделями (при загрузке небольшой модели появится предупреждение).</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Think</source>
        <comment>checkbox: show the model&apos;s reasoning</comment>
        <translation>Рассуждения</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+91"/>
        <source>Show the model&apos;s reasoning blocks (Qwen3, DeepSeek-R1). Off = faster, cleaner answers. On = see how the model thinks.</source>
        <translation>Показывать блоки рассуждений модели (Qwen3, DeepSeek-R1). Выкл. — ответы быстрее и чище. Вкл. — видно, как модель рассуждает.</translation>
    </message>
    <message>
        <location line="-82"/>
        <location line="+12"/>
        <source>Auto-attach open file</source>
        <translation>Прикреплять открытый файл</translation>
    </message>
    <message>
        <location line="-1"/>
        <source>Auto-attaching open file</source>
        <translation>Открытый файл прикрепляется</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>ON — the AI can see your currently-open file (path, language, and content) and any other open editor tabs. Click to revoke.</source>
        <translation>ВКЛ. — ИИ видит текущий открытый файл (путь, синтаксис и содержимое) и остальные открытые вкладки редактора. Нажмите, чтобы отозвать доступ.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>OFF — your open file is not attached to your messages, and the AI is not told which file is open. With a workspace folder open and a model that supports tools, it can still read files in that folder with its read tools when it needs to. Click to attach the open file automatically.</source>
        <translation>ВЫКЛ. — открытый файл не прикрепляется к вашим сообщениям, и ИИ не сообщается, какой файл открыт. Если открыта папка рабочей области и модель поддерживает инструменты, ИИ всё равно может при необходимости читать файлы этой папки своими инструментами чтения. Нажмите, чтобы автоматически прикреплять открытый файл.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Open file is now attached to AI messages</source>
        <translation>Открытый файл теперь прикрепляется к сообщениям ИИ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open file is no longer attached to AI messages</source>
        <translation>Открытый файл больше не прикрепляется к сообщениям ИИ</translation>
    </message>
    <message>
        <location line="+41"/>
        <location line="+8337"/>
        <source>Coding Mode · e.g. Refactor this function / Add types / Translate to TypeScript</source>
        <translation>Режим «Код» · например: Отрефакторить эту функцию / Добавить типы / Перевести на TypeScript</translation>
    </message>
    <message>
        <location line="-8336"/>
        <location line="+8337"/>
        <source>Data Mode · e.g. summarize this CSV / show top 10 customers / chart revenue by month</source>
        <translation>Режим «Данные» · например: кратко описать этот CSV / показать топ-10 клиентов / график выручки по месяцам</translation>
    </message>
    <message>
        <location line="-8336"/>
        <location line="+8337"/>
        <source>Type a message and press Enter to send…</source>
        <translation>Введите сообщение и нажмите Enter, чтобы отправить…</translation>
    </message>
    <message>
        <source>Disabled while Coding Mode is on — Coding Mode forces code-only output, so reasoning blocks would interfere with the [Apply] button paste. Switch to Chat or Data to use thinking mode.</source>
        <translation type="vanished">Недоступно, пока включён режим «Код» — в нём выводится только код, и блоки рассуждений помешали бы вставке кнопкой [Применить]. Чтобы видеть рассуждения, переключитесь в режим «Чат» или «Данные».</translation>
    </message>
    <message>
        <location line="-8054"/>
        <source>Manage Connections…</source>
        <translation>Управление подключениями…</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Add, edit, and test database connections for the query_sql tool. SQLite ships built-in; install Qt SQL plugins for Postgres/MySQL/SQL Server.</source>
        <translation>Добавление, изменение и проверка подключений к базам данных для инструмента query_sql. SQLite встроена; для Postgres/MySQL/SQL Server установите плагины Qt SQL.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Browse Schemas…</source>
        <translation>Обзор схем…</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Lazy-load tables/columns from any saved DB connection. Right-click a table to pin its schema for the next AI question.</source>
        <translation>Загрузка таблиц и столбцов из любого сохранённого подключения к базе данных по требованию. Щёлкните таблицу правой кнопкой, чтобы закрепить её схему для следующего вопроса к ИИ.</translation>
    </message>
    <message>
        <location line="+160"/>
        <location line="+128"/>
        <source>▸ Quick actions</source>
        <translation>▸ Быстрые действия</translation>
    </message>
    <message>
        <location line="-119"/>
        <source>Show/hide the 8 one-click prompt buttons (Explain · Find Bugs · Refactor · …) and the Insert / Replace / Copy apply row.</source>
        <translation>Показать или скрыть 8 кнопок быстрых запросов (Объяснить · Найти ошибки · Рефакторинг · …) и строку применения «Вставить / Заменить / Копировать».</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Explain</source>
        <translation>Объяснить</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find Bugs</source>
        <translation>Найти ошибки</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Refactor</source>
        <translation>Рефакторинг</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Write Tests</source>
        <translation>Написать тесты</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Add Comments</source>
        <translation>Добавить комментарии</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Generate Docs</source>
        <translation>Создать документацию</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Optimize</source>
        <translation>Оптимизировать</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Translate</source>
        <comment>quick action: translate code to another language</comment>
        <translation>Перевести</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Fix JSON</source>
        <translation>Исправить JSON</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Fix HTML</source>
        <translation>Исправить HTML</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Fix SQL</source>
        <translation>Исправить SQL</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Strict minimal-change fix for the selection (or current file). Won&apos;t add fields, won&apos;t reformat, won&apos;t restructure.</source>
        <translation>Строго минимальное исправление выделенного фрагмента (или текущего файла). Без добавления полей, переформатирования и изменения структуры.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Tip: For larger or repeated fixes, open Tools → JSON Tools (or HTML / SQL) — dedicated panel with side-by-side diff, regex-first repair, AI fallback.</source>
        <translation>Совет: для крупных или повторяющихся исправлений откройте Инструменты → JSON-инструменты (или HTML / SQL) — отдельная панель со сравнением рядом, исправлением сначала регулярными выражениями и ИИ как запасным вариантом.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Insert at Cursor</source>
        <translation>Вставить в позицию курсора</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Replace Selection</source>
        <translation>Заменить выделенное</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy</source>
        <translation>Копировать</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>▾ Quick actions</source>
        <translation>▾ Быстрые действия</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>Context:</source>
        <translation>Контекст:</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+1526"/>
        <source>none sent</source>
        <translation>не отправлен</translation>
    </message>
    <message>
        <location line="-1501"/>
        <source>Attach image, PDF, DOCX, PPTX, code, or any text file as context</source>
        <translation>Прикрепить изображение, PDF, DOCX, PPTX, код или любой текстовый файл как контекст</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Attach file</source>
        <translation>Прикрепить файл</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Speech to text</source>
        <translation>Голосовой ввод</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Ask anything about your code, or paste a snippet…</source>
        <translation>Спросите что угодно о своём коде или вставьте фрагмент…</translation>
    </message>
    <message>
        <location line="+138"/>
        <source>Send</source>
        <translation>Отправить</translation>
    </message>
    <message>
        <location line="+15"/>
        <location line="+8476"/>
        <source>Stop</source>
        <translation>Остановить</translation>
    </message>
    <message>
        <location line="-8410"/>
        <source>Ask</source>
        <comment>AI segment: read-only</comment>
        <translation>Вопрос</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Ask — read-only. The AI can read workspace files on demand but never writes to disk. Picks how the CURRENT conversation behaves; the Chat / Coding / Data buttons above pick the AI INTENT.</source>
        <translation>Вопрос — только чтение. ИИ может читать файлы рабочей области по требованию, но никогда не записывает на диск. Определяет поведение ТЕКУЩЕГО разговора; кнопки «Чат» / «Код» / «Данные» выше задают НАЗНАЧЕНИЕ ИИ.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Compose</source>
        <comment>AI segment: review edits</comment>
        <translation>Правки</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Compose — tools enabled but write_file / apply_diff are forced to dry_run. Proposed edits land in the Edit Plan list (inline below the chat) for you to review + Apply.</source>
        <translation>Правки — инструменты включены, но write_file / apply_diff принудительно работают в режиме dry_run. Предлагаемые правки попадают в список «План правок» (под чатом), где вы их проверяете и применяете.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Agent</source>
        <comment>AI segment: autonomous</comment>
        <translation>Агент</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Agent — the model runs tools in a loop. Reads run on their own; each write shows an Approve card before it touches disk.</source>
        <translation>Агент — модель вызывает инструменты в цикле. Чтение выполняется само; перед каждой записью на диск появляется карточка подтверждения.</translation>
    </message>
    <message>
        <location line="+204"/>
        <location line="+2850"/>
        <source>AI request failed.</source>
        <translation>Ошибка запроса к ИИ.</translation>
    </message>
    <message>
        <location line="-2816"/>
        <source>● Loaded: %1</source>
        <extracomment>%1 = model name currently loaded in llama-server</extracomment>
        <translation>● Загружена: %1</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>— llama-server installed but not running · pick a GGUF below —</source>
        <translation>— llama-server установлен, но не запущен · выберите GGUF ниже —</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>— llama.cpp not installed · pick one to download a GGUF —</source>
        <translation>— llama.cpp не установлен · выберите модель, чтобы скачать GGUF —</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Tiny code model — fast on CPU. ~1 GB. Great default.</source>
        <translation>Маленькая модель для кода — быстро работает на CPU. ~1 ГБ. Отличный вариант по умолчанию.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Best small-model coding choice. ~4.7 GB.</source>
        <translation>Лучшая небольшая модель для программирования. ~4,7 ГБ.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Excellent code model — needs 16 GB+ RAM. ~8.4 GB.</source>
        <translation>Отличная модель для кода — нужно 16 ГБ ОЗУ и больше. ~8,4 ГБ.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>General-purpose chat model from Alibaba.</source>
        <translation>Универсальная чат-модель от Alibaba.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Small, fast Meta model. ~2 GB. Good for short chats.</source>
        <translation>Маленькая быстрая модель Meta. ~2 ГБ. Хороша для коротких диалогов.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Capable mid-size Meta model. ~4.9 GB.</source>
        <translation>Мощная модель Meta среднего размера. ~4,9 ГБ.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Microsoft&apos;s smart compact model. ~9 GB.</source>
        <translation>Умная компактная модель Microsoft. ~9 ГБ.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Google&apos;s smallest Gemma — great on weak hardware. ~1.6 GB.</source>
        <translation>Самая маленькая Gemma от Google — хорошо работает на слабом оборудовании. ~1,6 ГБ.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Google&apos;s mid-size Gemma. ~5.8 GB.</source>
        <translation>Gemma среднего размера от Google. ~5,8 ГБ.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Mistral&apos;s classic 7B chat model. ~4.4 GB.</source>
        <translation>Классическая чат-модель Mistral 7B. ~4,4 ГБ.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>MoE coding model — only 2.4B active params. ~10 GB.</source>
        <translation>MoE-модель для кода — активно только 2,4 млрд параметров. ~10 ГБ.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Compact code completion model. ~2 GB.</source>
        <translation>Компактная модель автодополнения кода. ~2 ГБ.</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>%1 · %2 · %3 GB / RAM
%4

GGUF URL: %5</source>
        <extracomment>%1 = model, %2 = parameter count, %3 = RAM range, %4 = description, %5 = download URL</extracomment>
        <translation>%1 · %2 · %3 ГБ / ОЗУ
%4

URL GGUF: %5</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>llama.cpp · loaded %1 · plus %2 catalog options below</source>
        <translation>llama.cpp · загружена %1 · вариантов из каталога ниже: ещё %2</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>llama-server is installed but not running. Pick a GGUF below and run `llama-server -m &lt;file&gt;`, then click ↻.</source>
        <translation>llama-server установлен, но не запущен. Выберите GGUF ниже, выполните `llama-server -m &lt;file&gt;` и нажмите ↻.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>llama.cpp not installed. Install it (brew install llama.cpp · or build from github.com/ggml-org/llama.cpp), pick a GGUF below, and run `llama-server -m &lt;file&gt;`.</source>
        <translation>llama.cpp не установлен. Установите его (brew install llama.cpp · или соберите из github.com/ggml-org/llama.cpp), выберите GGUF ниже и выполните `llama-server -m &lt;file&gt;`.</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>(loading OpenRouter catalog…)</source>
        <extracomment>AI panel model box while the OpenRouter model list loads.</extracomment>
        <translation>(загрузка каталога OpenRouter…)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>(loading OpenAI catalog…)</source>
        <translation>(загрузка каталога OpenAI…)</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>(no models installed)</source>
        <extracomment>AI panel model box: Ollama runs but has no models.</extracomment>
        <translation>(модели не установлены)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Ollama running but no models. Pull a small one: ollama pull qwen2.5-coder:3b</source>
        <translation>Ollama запущена, но моделей нет. Скачайте небольшую: ollama pull qwen2.5-coder:3b</translation>
    </message>
    <message numerus="yes">
        <location line="+29"/>
        <source>Ollama: %n model(s) detected · using %1</source>
        <extracomment>%n = number of models, %1 = selected model</extracomment>
        <translation>
            <numerusform>Ollama: обнаружена %n модель · используется %1</numerusform>
            <numerusform>Ollama: обнаружено %n модели · используется %1</numerusform>
            <numerusform>Ollama: обнаружено %n моделей · используется %1</numerusform>
        </translation>
    </message>
    <message>
        <location line="+72"/>
        <source>Showing cached %1 catalog (%2 models, %3 h old). Click ↻ to refresh from %4 API.</source>
        <extracomment>%1 = provider, %2 = model count, %3 = age in hours, %4 = API host</extracomment>
        <translation>Показан кэшированный каталог %1 (моделей: %2, возраст %3 ч). Нажмите ↻, чтобы обновить из API %4.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>OpenRouter API unreachable — paste API key + click ↻, or type a custom model id (e.g. anthropic/claude-3.5-sonnet)</source>
        <translation>API OpenRouter недоступен — вставьте API-ключ и нажмите ↻ или введите свой идентификатор модели (например, anthropic/claude-3.5-sonnet)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>OpenAI API unreachable — paste API key + click ↻, or type a custom model id (e.g. gpt-4o)</source>
        <translation>API OpenAI недоступен — вставьте API-ключ и нажмите ↻ или введите свой идентификатор модели (например, gpt-4o)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>llama.cpp not running — pick a model below and run `llama-server -m &lt;file&gt;`</source>
        <translation>llama.cpp не запущен — выберите модель ниже и выполните `llama-server -m &lt;file&gt;`</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>(Ollama offline)</source>
        <extracomment>AI panel model box: the Ollama server does not answer.</extracomment>
        <translation>(Ollama не в сети)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Run `ollama serve` (or start the Ollama app); then click ↻ to refresh</source>
        <translation>Выполните `ollama serve` (или запустите приложение Ollama), затем нажмите ↻, чтобы обновить</translation>
    </message>
    <message>
        <location line="+159"/>
        <source>AI client not ready</source>
        <translation>ИИ-клиент не готов</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Detecting Ollama models...</source>
        <translation>Поиск моделей Ollama...</translation>
    </message>
    <message>
        <location line="+122"/>
        <source>could not open file</source>
        <translation>не удалось открыть файл</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>image format not recognised by Qt</source>
        <translation>формат изображения не распознан Qt</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>file is %1 KB — truncated to 100 KB</source>
        <translation>размер файла %1 КБ — обрезан до 100 КБ</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>pdftotext not installed (apt install poppler-utils)</source>
        <translation>pdftotext не установлен (apt install poppler-utils)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>PDF text extraction returned empty (scanned PDF?)</source>
        <translation>Извлечение текста из PDF дало пустой результат (отсканированный PDF?)</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>unzip not installed (apt install unzip)</source>
        <translation>unzip не установлен (apt install unzip)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>could not extract %1 from %2</source>
        <translation>не удалось извлечь %1 из %2</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>unsupported file kind: %1</source>
        <translation>неподдерживаемый тип файла: %1</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Attachment removed</source>
        <translation>Вложение удалено</translation>
    </message>
    <message>
        <location line="+80"/>
        <source>Speech-to-text is still transcribing the last recording</source>
        <translation>Голосовой ввод ещё распознаёт последнюю запись</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Stopping microphone capture…</source>
        <translation>Остановка записи с микрофона…</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>STT unavailable: arecord not installed on this system</source>
        <translation>Голосовой ввод недоступен: в системе не установлен arecord</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+57"/>
        <source>STT unavailable: install local whisper CLI first</source>
        <translation>Голосовой ввод недоступен: сначала установите локальный whisper CLI</translation>
    </message>
    <message>
        <location line="-51"/>
        <source>STT unavailable: no writable temp directory</source>
        <translation>Голосовой ввод недоступен: нет временной папки, доступной для записи</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>STT unavailable: could not start microphone recorder</source>
        <translation>Голосовой ввод недоступен: не удалось запустить запись с микрофона</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Recording… click Stop to transcribe with local whisper</source>
        <translation>Запись… нажмите «Остановить», чтобы распознать речь локальным whisper</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>STT recording failed or was too short</source>
        <translation>Голосовой ввод: запись не удалась или слишком короткая</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Transcribing speech locally…</source>
        <translation>Локальное распознавание речи…</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>STT unavailable: could not start whisper CLI</source>
        <translation>Голосовой ввод недоступен: не удалось запустить whisper CLI</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>STT transcription failed — whisper CLI did not return a transcript</source>
        <translation>Голосовой ввод: распознавание не удалось — whisper CLI не вернул текст</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>STT transcription returned empty text</source>
        <translation>Голосовой ввод: распознавание вернуло пустой текст</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>✓ Speech transcribed into the AI prompt box</source>
        <translation>✓ Речь распознана и вставлена в поле запроса ИИ</translation>
    </message>
    <message>
        <location line="+96"/>
        <source>AI reads files on demand  ▸</source>
        <translation>ИИ читает файлы по требованию  ▸</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>In Coding mode the AI reads your workspace files as it needs them (read_file / search tools). Click to see what, if anything, is prepended to this message.</source>
        <translation>В режиме «Код» ИИ читает файлы рабочей области по мере необходимости (инструменты read_file / поиска). Нажмите, чтобы увидеть, что добавляется в начало этого сообщения (если что-то добавляется).</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>workspace only  ▸</source>
        <translation>только рабочая область  ▸</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Only the workspace location is shared; no file contents are prepended to this message.</source>
        <translation>Передаётся только расположение рабочей области; содержимое файлов в начало сообщения не добавляется.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>No workspace is open, so no codebase context is attached to this message.</source>
        <translation>Рабочая область не открыта, поэтому контекст кодовой базы к этому сообщению не прикреплён.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>this file</source>
        <translation>этот файл</translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>%n tab(s)</source>
        <translation>
            <numerusform>%n вкладка</numerusform>
            <numerusform>%n вкладки</numerusform>
            <numerusform>%n вкладок</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n file(s)</source>
        <translation>
            <numerusform>%n файл</numerusform>
            <numerusform>%n файла</numerusform>
            <numerusform>%n файлов</numerusform>
        </translation>
    </message>
    <message>
        <location line="+7"/>
        <source>workspace</source>
        <translation>рабочая область</translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>%n redacted</source>
        <translation>
            <numerusform>скрыто: %n</numerusform>
            <numerusform>скрыто: %n</numerusform>
            <numerusform>скрыто: %n</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Click to see exactly what&apos;s sent to the model (and exclude parts).</source>
        <translation>Нажмите, чтобы увидеть, что именно отправляется модели (и исключить части).</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Context sent to the model</source>
        <translation>Контекст, отправляемый модели</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Current file</source>
        <translation>Текущий файл</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Other open tabs</source>
        <translation>Другие открытые вкладки</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Workspace file tree</source>
        <translation>Дерево файлов рабочей области</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Include:</source>
        <translation>Включить:</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>No fixed context block is prepended to this message. In Coding mode the AI reads your workspace files on demand via the read_file / search tools (the Include toggles below apply when a block IS prepended, e.g. for Explain / Refactor actions).</source>
        <translation>Фиксированный блок контекста в начало сообщения не добавляется. В режиме «Код» ИИ читает файлы рабочей области по требованию через инструменты read_file / поиска (переключатели «Включить» ниже действуют, когда блок ДОБАВЛЯЕТСЯ, например для действий «Объяснить» / «Рефакторинг»).</translation>
    </message>
    <message>
        <source>Nothing is prepended — the privacy gate is off, or this message doesn&apos;t trigger workspace context.</source>
        <translation type="vanished">Ничего не добавляется — защита конфиденциальности выключена, или это сообщение не требует контекста рабочей области.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>~%1 KB · ~%2 tokens%3 prepended to your message.</source>
        <translation>~%1 КБ · ~%2 ток.%3 добавляется в начало вашего сообщения.</translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source> · %n credential(s) redacted</source>
        <translation>
            <numerusform> · скрыты учётные данные: %n</numerusform>
            <numerusform> · скрыты учётные данные: %n</numerusform>
            <numerusform> · скрыты учётные данные: %n</numerusform>
        </translation>
    </message>
    <message>
        <location line="+5"/>
        <source>(no context attached)</source>
        <translation>(контекст не прикреплён)</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Close</source>
        <translation>Закрыть</translation>
    </message>
    <message>
        <location line="+277"/>
        <source>AI panel not ready — try again in a moment</source>
        <translation>Панель ИИ не готова — повторите попытку через несколько секунд</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>No Ollama model selected</source>
        <translation>Модель Ollama не выбрана</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No Ollama model selected.

1. Install Ollama: https://ollama.com
2. Start it: ollama serve
3. Pull a model. On CPU-only / 16 GB RAM laptops, small
   models run fast and don&apos;t swap. Pick one:

     ollama pull qwen2.5-coder:3b   (~2 GB, best for code)
     ollama pull qwen2.5:3b         (~2 GB, general)
     ollama pull gemma2:2b          (~1.6 GB, smallest)
     ollama pull gemma3:4b          (~3 GB, newer)
     ollama pull llama3.2:3b        (~2 GB, Meta)

4. Click the refresh button above</source>
        <translation>Модель Ollama не выбрана.

1. Установите Ollama: https://ollama.com
2. Запустите её: ollama serve
3. Скачайте модель. На ноутбуках только с CPU / 16 ГБ ОЗУ небольшие
   модели работают быстро и не уходят в подкачку. Выберите одну:

     ollama pull qwen2.5-coder:3b   (~2 ГБ, лучшая для кода)
     ollama pull qwen2.5:3b         (~2 ГБ, универсальная)
     ollama pull gemma2:2b          (~1,6 ГБ, самая маленькая)
     ollama pull gemma3:4b          (~3 ГБ, новее)
     ollama pull llama3.2:3b        (~2 ГБ, Meta)

4. Нажмите кнопку обновления выше</translation>
    </message>
    <message>
        <location line="+36"/>
        <source>Coding Mode needs an open folder so I can read/edit your files. Open one via File → Open Folder as Workspace... (or drag a folder onto the window), then ask again. If you just want to chat about code in general (no file ops), switch to Chat mode.</source>
        <translation>Режиму «Код» нужна открытая папка, чтобы я мог читать и изменять ваши файлы. Откройте её через Файл → Открыть папку как рабочую область... (или перетащите папку в окно) и спросите снова. Если хотите просто поговорить о коде в целом (без работы с файлами), переключитесь в режим «Чат».</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Data Mode needs something to analyse. Open or attach a CSV / TSV file (paperclip button next to the input), or click Manage Connections… in the Data row above to add a database connection, then ask again.</source>
        <translation>Режиму «Данные» нужно, что анализировать. Откройте или прикрепите файл CSV / TSV (кнопка со скрепкой рядом с полем ввода) или нажмите «Управление подключениями…» в строке «Данные» выше, чтобы добавить подключение к базе данных, и спросите снова.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Select the code you want this action to work on, then try again. The AI can&apos;t see the rest of your file unless you switch to Coding mode and turn on Auto-attach open file.</source>
        <translation>Выделите код, с которым должно работать это действие, и повторите попытку. ИИ не видит остальную часть файла, если не переключиться в режим «Код» и не включить «Прикреплять открытый файл».</translation>
    </message>
    <message>
        <location line="+267"/>
        <source>Explain this code:</source>
        <extracomment>AI chat: the user&apos;s bubble for the Explain quick action; the code follows.</extracomment>
        <translation>Объяснить этот код:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Find bugs in:</source>
        <extracomment>AI chat: the user&apos;s bubble for the Find Bugs quick action; the code follows.</extracomment>
        <translation>Найти ошибки в:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Refactor:</source>
        <extracomment>AI chat: the user&apos;s bubble for the Refactor quick action; the code follows.</extracomment>
        <translation>Рефакторинг:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Write unit tests for:</source>
        <extracomment>AI chat: the user&apos;s bubble for the Write Tests quick action; the code follows.</extracomment>
        <translation>Написать модульные тесты для:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Add comments to:</source>
        <extracomment>AI chat: the user&apos;s bubble for the Add Comments quick action; the code follows.</extracomment>
        <translation>Добавить комментарии к:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Generate docs for:</source>
        <extracomment>AI chat: the user&apos;s bubble for the Generate Docs quick action; the code follows.</extracomment>
        <translation>Создать документацию для:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Optimize:</source>
        <extracomment>AI chat: the user&apos;s bubble for the Optimize quick action; the code follows.</extracomment>
        <translation>Оптимизировать:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Translate Python ↔ JavaScript:</source>
        <extracomment>AI chat: the user&apos;s bubble for the Translate quick action; the code follows.</extracomment>
        <translation>Перевести Python ↔ JavaScript:</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Fix %1 (minimal change):</source>
        <extracomment>AI chat: the user&apos;s bubble for Fix JSON / HTML / SQL; %1 = JSON, HTML or SQL; the code follows.</extracomment>
        <translation>Исправить %1 (минимальные изменения):</translation>
    </message>
    <message>
        <location line="+71"/>
        <source>✗ attachment error: %1</source>
        <translation>✗ ошибка вложения: %1</translation>
    </message>
    <message numerus="yes">
        <location line="+49"/>
        <source>⚠ Redacted %n credential(s) from outgoing prompt — rotate any real secrets</source>
        <translation>
            <numerusform>⚠ Из исходящего запроса скрыты учётные данные (%n) — смените все настоящие секреты</numerusform>
            <numerusform>⚠ Из исходящего запроса скрыты учётные данные (%n) — смените все настоящие секреты</numerusform>
            <numerusform>⚠ Из исходящего запроса скрыты учётные данные (%n) — смените все настоящие секреты</numerusform>
        </translation>
    </message>
    <message>
        <location line="+356"/>
        <source>AI Assistant session reset (active mode only)</source>
        <translation>Сеанс ИИ-помощника сброшен (только активный режим)</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Stop recording and transcribe the captured speech locally</source>
        <translation>Остановить запись и локально распознать записанную речь</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Record speech and transcribe it locally with whisper CLI</source>
        <translation>Записать речь и локально распознать её с помощью whisper CLI</translation>
    </message>
    <message>
        <location line="+79"/>
        <location line="+83"/>
        <source>⧉ copy</source>
        <translation>⧉ копировать</translation>
    </message>
    <message>
        <location line="-80"/>
        <source>Copy this message to the clipboard</source>
        <translation>Копировать это сообщение в буфер обмена</translation>
    </message>
    <message>
        <location line="+61"/>
        <location line="+1251"/>
        <source>⏱ %1 tok · %2 tok/s · %3 s</source>
        <translation>⏱ %1 ток. · %2 ток./с · %3 с</translation>
    </message>
    <message>
        <location line="-1246"/>
        <location line="+1251"/>
        <source>⏱ %1 tok · %2 s</source>
        <translation>⏱ %1 ток. · %2 с</translation>
    </message>
    <message>
        <location line="-1247"/>
        <source>⏱ %1 s</source>
        <translation>⏱ %1 с</translation>
    </message>
    <message>
        <location line="+137"/>
        <source>⚠ Chart spec error: %1</source>
        <translation>⚠ Ошибка спецификации графика: %1</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>ERROR</source>
        <translation>ОШИБКА</translation>
    </message>
    <message>
        <location line="+57"/>
        <source>✓ Response copied to clipboard</source>
        <translation>✓ Ответ скопирован в буфер обмена</translation>
    </message>
    <message>
        <location line="-1362"/>
        <location line="+1583"/>
        <location line="+3253"/>
        <source>%1 %2 (%3 KB) — will be included as context. Click chip to remove.</source>
        <extracomment>%1 = file-type badge such as [pdf], %2 = file name, %3 = size in KB</extracomment>
        <translation>%1 %2 (%3 КБ) — будет добавлен как контекст. Нажмите на значок, чтобы удалить.</translation>
    </message>
    <message>
        <location line="-7565"/>
        <source>(detecting…)</source>
        <extracomment>AI panel model box while the model list is being fetched.</extracomment>
        <translation>(поиск…)</translation>
    </message>
    <message>
        <location line="+53"/>
        <source>AI Settings: the context limit and the OpenRouter and OpenAI keys</source>
        <translation>Настройки ИИ: лимит контекста и ключи OpenRouter и OpenAI</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>AI Settings: the context limit</source>
        <translation>Настройки ИИ: лимит контекста</translation>
    </message>
    <message>
        <location line="+2483"/>
        <source>Not sent: you stopped it while it waited for the server; your question is back in the input.</source>
        <translation>Не отправлено: вы нажали «Остановить», пока вопрос ждал ответа сервера; ваш вопрос возвращён в поле ввода.</translation>
    </message>
    <message>
        <location line="+44"/>
        <location line="+83"/>
        <location line="+139"/>
        <source>Asking the server about this model…</source>
        <translation>Запрос сведений об этой модели у сервера…</translation>
    </message>
    <message>
        <location line="-115"/>
        <source>%1 was not attached again: %2 is attached now.</source>
        <translation>Файл %1 не прикреплён повторно: сейчас прикреплён %2.</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>Not sent: the mode changed while your question waited; it is back in the input.</source>
        <translation>Не отправлено: пока вопрос ждал отправки, изменился режим; вопрос возвращён в поле ввода.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Not sent: another model was picked while your question waited; it is back in the input.</source>
        <translation>Не отправлено: пока вопрос ждал отправки, была выбрана другая модель; вопрос возвращён в поле ввода.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Not sent: the backend changed while your question waited; it is back in the input.</source>
        <translation>Не отправлено: пока вопрос ждал отправки, изменился бэкенд; вопрос возвращён в поле ввода.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+5811"/>
        <source>Not sent: the segment changed while your question waited; it is back in the input.</source>
        <translation>Не отправлено: пока вопрос ждал отправки, изменился выбор «Вопрос / Правки / Агент»; вопрос возвращён в поле ввода.</translation>
    </message>
    <message>
        <location line="-5631"/>
        <source>The model changed while your question waited; nothing was sent. Your question is back in the input.</source>
        <translation>Пока вопрос ждал отправки, изменилась модель; ничего не отправлено. Ваш вопрос возвращён в поле ввода.</translation>
    </message>
    <message>
        <location line="+761"/>
        <source>AI Assistant session reset (active mode only).</source>
        <translation>Сеанс ИИ-помощника сброшен (только активный режим).</translation>
    </message>
    <message>
        <location line="+629"/>
        <source>✓ Attached (drop): %1 (%2)</source>
        <extracomment>%2 = attachment kind keyword (image, pdf, docx, pptx, xlsx, text)</extracomment>
        <translation>✓ Прикреплено (перетаскиванием): %1 (%2)</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>No databases attached. Click &lt;b&gt;Manage Connections…&lt;/b&gt; to add one — the model only sees data sources listed here.</source>
        <translation>Базы данных не подключены. Нажмите &lt;b&gt;Управление подключениями…&lt;/b&gt;, чтобы добавить, — модель видит только перечисленные здесь источники данных.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>&lt;b&gt;%1&lt;/b&gt; (%2 tables)</source>
        <translation>&lt;b&gt;%1&lt;/b&gt; (таблиц: %2)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&lt;b&gt;%1&lt;/b&gt; (in use elsewhere in Notepatra just now)</source>
        <translation>&lt;b&gt;%1&lt;/b&gt; (сейчас используется в другой части Notepatra)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&lt;b&gt;%1&lt;/b&gt; &lt;span style=&apos;color:#c0392b&apos;&gt;(can&apos;t connect)&lt;/span&gt;</source>
        <translation>&lt;b&gt;%1&lt;/b&gt; &lt;span style=&apos;color:#c0392b&apos;&gt;(не удаётся подключиться)&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✓ Attached: %1 — visible to the model via &lt;code&gt;query_sql&lt;/code&gt;.</source>
        <translation>✓ Прикреплено: %1 — доступно модели через &lt;code&gt;query_sql&lt;/code&gt;.</translation>
    </message>
    <message>
        <location line="+69"/>
        <source>free</source>
        <comment>model price</comment>
        <translation>бесплатно</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>$%1/$%2 per M</source>
        <extracomment>Price per million tokens: %1 = input, %2 = output</extracomment>
        <translation>$%1/$%2 за 1 млн</translation>
    </message>
    <message>
        <location line="+46"/>
        <source>── %1  (%2 models) ──</source>
        <translation>── %1  (моделей: %2) ──</translation>
    </message>
    <message>
        <location line="+36"/>
        <source>%1

%2

Context: %3 tokens · Pricing: %4</source>
        <translation>%1

%2

Контекст: %3 ток. · Цена: %4</translation>
    </message>
    <message>
        <location line="+49"/>
        <source>%1 — %2 models from live API · grouped by provider · type a custom id to override</source>
        <translation>%1 — моделей из API: %2 · сгруппированы по поставщикам · введите свой идентификатор, чтобы выбрать другую</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Data Analyst Mode</source>
        <translation>Режим аналитика данных</translation>
    </message>
    <message>
        <location line="+9"/>
        <location line="+149"/>
        <source>Hide</source>
        <translation>Скрыть</translation>
    </message>
    <message>
        <location line="-146"/>
        <location line="+149"/>
        <source>Don&apos;t show this card again — you can re-enable it from Preferences</source>
        <translation>Больше не показывать эту карточку — её можно снова включить в параметрах</translation>
    </message>
    <message>
        <location line="-122"/>
        <source>&lt;img src=&apos;:/icons/database.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;i&gt;no connections&lt;/i&gt;</source>
        <translation>&lt;img src=&apos;:/icons/database.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;i&gt;нет подключений&lt;/i&gt;</translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>&lt;img src=&apos;:/icons/database.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;b&gt;%n conn(s)&lt;/b&gt;</source>
        <translation>
            <numerusform>&lt;img src=&apos;:/icons/database.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;b&gt;%n подключение&lt;/b&gt;</numerusform>
            <numerusform>&lt;img src=&apos;:/icons/database.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;b&gt;%n подключения&lt;/b&gt;</numerusform>
            <numerusform>&lt;img src=&apos;:/icons/database.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;b&gt;%n подключений&lt;/b&gt;</numerusform>
        </translation>
    </message>
    <message>
        <location line="+16"/>
        <location line="+5"/>
        <location line="+130"/>
        <location line="+5"/>
        <source>(no model)</source>
        <translation>(нет модели)</translation>
    </message>
    <message>
        <location line="-128"/>
        <source>Manage…</source>
        <translation>Управление…</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>&lt;i&gt;Model too small for multi-table SQL. Try &lt;code&gt;ollama pull qwen2.5-coder:14b&lt;/code&gt; or a cloud model (Claude Sonnet · GPT-5 · Gemini 2.5 Pro · DeepSeek-V3).&lt;/i&gt;</source>
        <translation>&lt;i&gt;Модель слишком мала для SQL с несколькими таблицами. Попробуйте &lt;code&gt;ollama pull qwen2.5-coder:14b&lt;/code&gt; или облачную модель (Claude Sonnet · GPT-5 · Gemini 2.5 Pro · DeepSeek-V3).&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>&lt;i&gt;Tips: drop a CSV in editor · ask about saved DBs · charts render inline&lt;/i&gt;</source>
        <translation>&lt;i&gt;Советы: перетащите CSV в редактор · спрашивайте о сохранённых БД · графики выводятся прямо в чате&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+49"/>
        <source>Coding Mode</source>
        <translation>Режим «Код»</translation>
    </message>
    <message>
        <location line="+40"/>
        <source>&lt;img src=&apos;:/icons/bot.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  Model:  &lt;b&gt;%1&lt;/b&gt;  &lt;img src=&apos;:/icons/check.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;</source>
        <translation>&lt;img src=&apos;:/icons/bot.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  Модель:  &lt;b&gt;%1&lt;/b&gt;  &lt;img src=&apos;:/icons/check.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;img src=&apos;:/icons/bot.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  Model:  &lt;b&gt;%1&lt;/b&gt;  &lt;img src=&apos;:/icons/alert-triangle.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;</source>
        <translation>&lt;img src=&apos;:/icons/bot.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  Модель:  &lt;b&gt;%1&lt;/b&gt;  &lt;img src=&apos;:/icons/alert-triangle.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;</translation>
    </message>
    <message>
        <location line="+79"/>
        <source>&lt;img src=&apos;:/icons/git-branch.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;i&gt;(couldn&apos;t read git)&lt;/i&gt;</source>
        <translation>&lt;img src=&apos;:/icons/git-branch.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;i&gt;(не удалось прочитать git)&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>%1 modified</source>
        <translation>изменено: %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 ahead</source>
        <translation>впереди: %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 behind</source>
        <translation>позади: %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>clean</source>
        <comment>git status: no changes</comment>
        <translation>без изменений</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;img src=&apos;:/icons/git-branch.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;i&gt;no workspace&lt;/i&gt;</source>
        <translation>&lt;img src=&apos;:/icons/git-branch.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;i&gt;нет рабочей области&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&lt;img src=&apos;:/icons/git-branch.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;i&gt;not a repo&lt;/i&gt;</source>
        <translation>&lt;img src=&apos;:/icons/git-branch.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;i&gt;не репозиторий&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Initialize repo</source>
        <translation>Создать репозиторий</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Initialize git repository?</source>
        <translation>Создать git-репозиторий?</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Run &lt;code&gt;git init&lt;/code&gt; in:&lt;br&gt;&lt;b&gt;%1&lt;/b&gt;&lt;br&gt;&lt;br&gt;This creates a &lt;code&gt;.git/&lt;/code&gt; folder so the AI can use git tools (log, diff, blame, status) on this workspace.</source>
        <translation>Выполнить &lt;code&gt;git init&lt;/code&gt; в папке:&lt;br&gt;&lt;b&gt;%1&lt;/b&gt;&lt;br&gt;&lt;br&gt;Будет создана папка &lt;code&gt;.git/&lt;/code&gt;, чтобы ИИ мог использовать инструменты git (log, diff, blame, status) в этой рабочей области.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>git not installed (apt install git)</source>
        <translation>git не установлен (apt install git)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✓ Initialized git repo in %1</source>
        <translation>✓ Git-репозиторий создан в %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>git init failed: %1</source>
        <translation>Ошибка git init: %1</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>unknown error</source>
        <translation>неизвестная ошибка</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>&lt;i&gt;For agentic git / file edits, use a tool-capable model: Claude Sonnet · GPT-4o / GPT-5 · Gemini 2.5 Pro · qwen2.5-coder.&lt;/i&gt;</source>
        <translation>&lt;i&gt;Для автономной работы с git и файлами используйте модель с поддержкой инструментов: Claude Sonnet · GPT-4o / GPT-5 · Gemini 2.5 Pro · qwen2.5-coder.&lt;/i&gt;</translation>
    </message>
    <message>
        <source>&lt;i&gt;Tips: &lt;b&gt;Ctrl+I&lt;/b&gt; in editor · &lt;b&gt;@path/to/file.py&lt;/b&gt; · &lt;b&gt;Composer&lt;/b&gt; tab for multi-file edits&lt;/i&gt;</source>
        <translation type="vanished">&lt;i&gt;Советы: &lt;b&gt;Ctrl+I&lt;/b&gt; в редакторе · &lt;b&gt;@path/to/file.py&lt;/b&gt; · вкладка &lt;b&gt;Правки&lt;/b&gt; для правки нескольких файлов&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>Assistant reply copied</source>
        <translation>Ответ помощника скопирован</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Code block copied</source>
        <translation>Блок кода скопирован</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Could not copy that code block</source>
        <translation>Не удалось скопировать этот блок кода</translation>
    </message>
    <message>
        <location line="+61"/>
        <source>⏱ generating…</source>
        <translation>⏱ генерация…</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>⏱ generating… %1 s</source>
        <translation>⏱ генерация… %1 с</translation>
    </message>
    <message>
        <location line="+111"/>
        <source>Connection lost mid-response</source>
        <translation>Соединение потеряно во время ответа</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The model stopped unexpectedly</source>
        <translation>Модель неожиданно остановилась</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Hit the model&apos;s output/context limit</source>
        <translation>Достигнут лимит вывода или контекста модели</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Blocked by the provider&apos;s content filter</source>
        <translation>Заблокировано фильтром содержимого поставщика</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Response cut off</source>
        <translation>Ответ оборван</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Older tool results in this turn were replaced by a short note.</source>
        <translation>Более ранние результаты инструментов в этом ответе заменены краткой пометкой.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Earlier steps of this turn were reduced to one line each.</source>
        <translation>Более ранние шаги этого ответа сокращены до одной строки каждый.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Large tool results were cut.</source>
        <translation>Большие результаты инструментов обрезаны.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Some results of the last step did not fit and were left out.</source>
        <translation>Часть результатов последнего шага не поместилась и пропущена.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Long arguments of the last step&apos;s tool calls were left out.</source>
        <translation>Длинные аргументы вызовов инструментов последнего шага пропущены.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Earlier messages of this chat were left out.</source>
        <translation>Более ранние сообщения этого чата пропущены.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Context shortened to fit the model&apos;s context window.</source>
        <translation>Контекст сокращён, чтобы поместиться в контекстное окно модели.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The turn grew too long to keep using tools, so the assistant was asked to answer with what it has.</source>
        <translation>Ответ стал слишком длинным, чтобы и дальше использовать инструменты, поэтому помощника попросили ответить на основе того, что у него есть.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The assistant may need to read something again.</source>
        <translation>Помощнику может понадобиться прочитать что-то повторно.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Context truncated: a request filled the model&apos;s context window, so Ollama dropped its start and the model did not see all of it.</source>
        <translation>Контекст усечён: запрос заполнил контекстное окно модели, поэтому Ollama отбросила его начало, и модель увидела его не полностью.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Start a new chat, or raise the Context limit in AI Settings if your machine has the memory.</source>
        <translation>Начните новый чат или увеличьте лимит контекста в настройках ИИ, если на компьютере достаточно памяти.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Start a new chat, or use a model with a larger context window.</source>
        <translation>Начните новый чат или используйте модель с большим контекстным окном.</translation>
    </message>
    <message>
        <location line="+55"/>
        <source>Response cut off — %1</source>
        <translation>Ответ оборван — %1</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+40"/>
        <source>Retry</source>
        <translation>Повторить</translation>
    </message>
    <message>
        <location line="-6"/>
        <source>Your question is back in the input.</source>
        <extracomment>Under a request that was not sent because it does not fit the model&apos;s window; the question the user typed is back in the input box.</extracomment>
        <translation>Ваш вопрос возвращён в поле ввода.</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>A question is waiting to be sent; Retry works once it is sent, or after Stop.</source>
        <translation>Вопрос ждёт отправки; «Повторить» заработает, когда он будет отправлен, или после нажатия «Остановить».</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Retry sends the same request to %1 on the server it went to; the backend or server has changed since. Send the question again instead.</source>
        <translation>«Повторить» отправляет тот же запрос модели %1 на тот сервер, куда он был отправлен, но с тех пор бэкенд или сервер изменился. Вместо этого отправьте вопрос заново.</translation>
    </message>
    <message>
        <location line="+115"/>
        <source>Ask Notepatra</source>
        <translation>Спросите Notepatra</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>General assistant — it can&apos;t read your files or write to disk. Switch to Coding mode to work on the workspace.</source>
        <translation>Обычный помощник — не может читать ваши файлы или записывать на диск. Чтобы работать с рабочей областью, переключитесь в режим «Код».</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Try:</source>
        <translation>Попробуйте:</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Explain this error message and how to fix it</source>
        <translation>Объясни это сообщение об ошибке и как её исправить</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Write a regular expression that matches an email address</source>
        <translation>Напиши регулярное выражение, которое находит адрес электронной почты</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Summarize the text I&apos;m about to paste</source>
        <translation>Кратко изложи текст, который я сейчас вставлю</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Click to put this prompt in the input</source>
        <translation>Нажмите, чтобы поместить этот запрос в поле ввода</translation>
    </message>
    <message>
        <location line="+105"/>
        <source>(tool budget used up)</source>
        <translation>(лимит вызовов инструментов исчерпан)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>not run</source>
        <translation>не выполнено</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>(budget exhausted)</source>
        <translation>(лимит исчерпан)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>skipped</source>
        <translation>пропущено</translation>
    </message>
    <message>
        <location line="+22"/>
        <location line="+11"/>
        <source>(repeated call)</source>
        <translation>(повторный вызов)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>✗ already returned this output</source>
        <translation>✗ этот результат уже был возвращён</translation>
    </message>
    <message>
        <location line="+40"/>
        <source>(malformed args)</source>
        <translation>(неверные аргументы)</translation>
    </message>
    <message>
        <location line="+60"/>
        <source>✗ denied (read-only mode)</source>
        <translation>✗ отклонено (режим только для чтения)</translation>
    </message>
    <message>
        <location line="+465"/>
        <source>&lt;b&gt;%1&lt;/b&gt; &amp;nbsp; &lt;span style=&apos;color:%2;&apos;&gt;%3&lt;/span&gt; &amp;nbsp; &lt;span style=&apos;color:%4;&apos;&gt;modifies data&lt;/span&gt;</source>
        <extracomment>%1 = tool name, %3 = connection or CSV file; %2/%4 are colours</extracomment>
        <translation>&lt;b&gt;%1&lt;/b&gt; &amp;nbsp; &lt;span style=&apos;color:%2;&apos;&gt;%3&lt;/span&gt; &amp;nbsp; &lt;span style=&apos;color:%4;&apos;&gt;изменяет данные&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+155"/>
        <source>&lt;span style=&apos;color:%1;&apos;&gt;✗ Query failed.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:%1;&apos;&gt;✗ Ошибка запроса.&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;span style=&apos;color:%1;&apos;&gt;✗ Write failed.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:%1;&apos;&gt;✗ Ошибка записи.&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&lt;span style=&apos;color:%1;&apos;&gt;✓ Approved — query executed.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:%1;&apos;&gt;✓ Одобрено — запрос выполнен.&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;span style=&apos;color:%1;&apos;&gt;✓ Approved — written to disk.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:%1;&apos;&gt;✓ Одобрено — записано на диск.&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+35"/>
        <source>&lt;span style=&apos;color:%1;&apos;&gt;✗ Rejected — not run.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:%1;&apos;&gt;✗ Отклонено — не выполнено.&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+81"/>
        <location line="+3086"/>
        <source>Cancelled.</source>
        <translation>Отменено.</translation>
    </message>
    <message>
        <location line="-2967"/>
        <source>Waiting for %1…</source>
        <translation>Ожидание, пока освободится %1…</translation>
    </message>
    <message>
        <location line="+63"/>
        <source>A query waited for %1, and did not run.</source>
        <translation>Запрос ждал, пока освободится %1, и не был выполнен.</translation>
    </message>
    <message>
        <location line="+191"/>
        <source>Stopping… waiting for the database to report what happened.</source>
        <translation>Остановка… ожидание, пока база данных сообщит результат.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Stop requested, but this database cannot cancel a statement that is already running. The outcome will be shown here when it ends.</source>
        <translation>Остановка запрошена, но эта база данных не может отменить уже выполняющуюся инструкцию. Результат будет показан здесь, когда она завершится.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Waiting for %1; it starts when that ends. Stop cancels it.</source>
        <translation>Ожидание, пока освободится %1; изменение начнётся после этого. «Остановить» отменит его.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Still applying after you moved on. The outcome will be shown here when it ends.</source>
        <translation>Всё ещё применяется, хотя вы уже перешли дальше. Результат будет показан здесь по завершении.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Applying…</source>
        <translation>Применение…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Waiting for the change approved before it; it still runs after you moved on, and the outcome will be shown here.</source>
        <translation>Ожидание изменения, одобренного перед этим; оно будет выполнено, хотя вы уже перешли дальше, а результат будет показан здесь.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Waiting for the change approved before it…</source>
        <translation>Ожидание изменения, одобренного перед этим…</translation>
    </message>
    <message>
        <location line="+194"/>
        <source>not run: stopped before it started, nothing was changed</source>
        <translation>не выполнено: остановлено до начала, ничего не изменено</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>not run: its connection was changed after you approved it; nothing was changed</source>
        <translation>не выполнено: подключение изменили после вашего одобрения; ничего не изменено</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>not run: no connection had this name when you approved it; nothing was changed</source>
        <translation>не выполнено: при вашем одобрении подключения с таким именем не было; ничего не изменено</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>still running when Notepatra closed; its outcome is not known</source>
        <translation>ещё выполнялось при закрытии Notepatra; результат неизвестен</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>interrupted; the database rolled it back (it reports: %1)</source>
        <translation>прервано; база данных откатила изменения (её сообщение: %1)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>failed; the database reports: %1</source>
        <translation>не удалось; сообщение базы данных: %1</translation>
    </message>
    <message numerus="yes">
        <location line="+21"/>
        <source>applied, %n row(s) changed</source>
        <translation>
            <numerusform>применено, изменена %n строка</numerusform>
            <numerusform>применено, изменены %n строки</numerusform>
            <numerusform>применено, изменено %n строк</numerusform>
        </translation>
    </message>
    <message>
        <location line="+4"/>
        <source>applied</source>
        <translation>применено</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>%1 %2.</source>
        <extracomment>The outcome line on an approved data change&apos;s card. %1 = a check mark (it worked) or a cross (it did not); %2 = the outcome, such as &quot;Applied, 3 row(s) changed&quot; or &quot;Not run: …&quot;. End it with your language&apos;s own full stop.</extracomment>
        <translation>%1 %2.</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>An approved statement was not run: Notepatra was closing before it started (%1). Nothing was changed.</source>
        <translation>Одобренная инструкция не выполнена: до её начала уже шло закрытие Notepatra (%1). Ничего не изменено.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>An approved statement was still running when Notepatra closed (%1); its outcome is not known.</source>
        <translation>Одобренная инструкция ещё выполнялась при закрытии Notepatra (%1); результат неизвестен.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>An approved statement from an earlier step was not run: Stop came before it started (%1). Nothing was changed.</source>
        <translation>Одобренная инструкция из более раннего шага не выполнена: «Остановить» было нажато до её начала (%1). Ничего не изменено.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>An approved statement from an earlier step finished after you moved on: %1 : %2.</source>
        <translation>Одобренная инструкция из более раннего шага завершилась, когда вы уже перешли дальше: %1 : %2.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>An approved change of a conversation in another mode has ended; its outcome is shown there.</source>
        <translation>Одобренное изменение в разговоре другого режима завершилось; его результат показан там.</translation>
    </message>
    <message>
        <location line="+204"/>
        <source>AI client unavailable — tool-call results dropped.</source>
        <translation>ИИ-клиент недоступен — результаты вызовов инструментов отброшены.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>The turn ended: the backend or model changed while it ran.</source>
        <translation>Ответ прерван: во время его выполнения изменился бэкенд или модель.</translation>
    </message>
    <message>
        <location line="+46"/>
        <source>Attach file as context</source>
        <translation>Прикрепить файл как контекст</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>All files (*);;Images (*.png *.jpg *.jpeg *.webp *.gif *.bmp);;Documents (*.pdf *.docx *.pptx *.xlsx *.odt);;Text (*.txt *.md *.json *.yaml *.toml *.csv *.xml *.html *.css);;Code (*.py *.js *.ts *.cpp *.h *.c *.rs *.go *.java *.sql *.sh)</source>
        <extracomment>File-dialog filters: translate the names only, keep every (*.ext) pattern and ;; unchanged</extracomment>
        <translation>Все файлы (*);;Изображения (*.png *.jpg *.jpeg *.webp *.gif *.bmp);;Документы (*.pdf *.docx *.pptx *.xlsx *.odt);;Текст (*.txt *.md *.json *.yaml *.toml *.csv *.xml *.html *.css);;Код (*.py *.js *.ts *.cpp *.h *.c *.rs *.go *.java *.sql *.sh)</translation>
    </message>
    <message>
        <location line="+48"/>
        <source>✓ Attached: %1 (%2)</source>
        <extracomment>%2 = attachment kind keyword (image, pdf, docx, pptx, xlsx, text)</extracomment>
        <translation>✓ Прикреплено: %1 (%2)</translation>
    </message>
    <message>
        <location line="+61"/>
        <source>  AI  ·  CODING  ·  AGENT</source>
        <translation>  ИИ  ·  КОД  ·  АГЕНТ</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Agent mode — the AI writes files directly to disk.</source>
        <translation>Режим «Агент» — ИИ записывает файлы прямо на диск.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>  AI  ·  CODING  ·  COMPOSE</source>
        <translation>  ИИ  ·  КОД  ·  ПРАВКИ</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Compose mode — edits are proposed for your review before any write.</source>
        <translation>Режим «Правки» — изменения предлагаются вам на проверку до любой записи.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>  AI  ·  CODING  ·  ASK</source>
        <translation>  ИИ  ·  КОД  ·  ВОПРОС</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Ask mode — read-only. Reads files on demand; no file edits.</source>
        <translation>Режим «Вопрос» — только чтение. Файлы читаются по требованию; правки файлов не выполняются.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>  AI  ·  DATA</source>
        <translation>  ИИ  ·  ДАННЫЕ</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Data analyst — queries your CSV files / database connections.</source>
        <translation>Аналитик данных — выполняет запросы к вашим CSV-файлам и подключениям к базам данных.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Chat — plain conversation; no file tools.</source>
        <translation>Чат — обычный разговор; без инструментов для работы с файлами.</translation>
    </message>
    <message>
        <location line="+362"/>
        <source>OpenRouter  ·  recommended for variety</source>
        <translation>OpenRouter  ·  рекомендуется для широкого выбора</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>367+ models — Claude, GPT, Gemini, DeepSeek, Llama, Qwen — one key</source>
        <translation>367+ моделей — Claude, GPT, Gemini, DeepSeek, Llama, Qwen — один ключ</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Direct OpenAI access — GPT-4o, GPT-5, o-series reasoning</source>
        <translation>Прямой доступ к OpenAI — GPT-4o, GPT-5, рассуждающие модели серии o</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Ollama Cloud  ·  hosted big models</source>
        <translation>Ollama Cloud  ·  крупные модели в облаке</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>your Ollama Cloud key</source>
        <translation>ваш ключ Ollama Cloud</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>gpt-oss:120b · qwen3-coder:480b · deepseek-v3.1:671b — subscription based</source>
        <translation>gpt-oss:120b · qwen3-coder:480b · deepseek-v3.1:671b — по подписке</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Azure OpenAI  ·  enterprise</source>
        <translation>Azure OpenAI  ·  для предприятий</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>your Azure OpenAI key</source>
        <translation>ваш ключ Azure OpenAI</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Resource + deployment routing · uses api-key header (not Bearer)</source>
        <translation>Маршрутизация по ресурсу и развёртыванию · использует заголовок api-key (не Bearer)</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Get a key at &lt;a href=&quot;%1&quot; style=&quot;color:#0B5BAF; text-decoration:none;&quot;&gt;&lt;b&gt;%1&lt;/b&gt;&lt;/a&gt;, paste it below, then click &lt;b&gt;Test&lt;/b&gt; or &lt;b&gt;Save&lt;/b&gt;.</source>
        <translation>Получите ключ на &lt;a href=&quot;%1&quot; style=&quot;color:#0B5BAF; text-decoration:none;&quot;&gt;&lt;b&gt;%1&lt;/b&gt;&lt;/a&gt;, вставьте его ниже и нажмите &lt;b&gt;Проверить&lt;/b&gt; или &lt;b&gt;Сохранить&lt;/b&gt;.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>&lt;i style=&quot;color:#777;&quot;&gt;Already ran &lt;code style=&quot;background:#EFEDE3; padding:1px 4px; border-radius:2px;&quot;&gt;ollama signin&lt;/code&gt;? Pick the &lt;b&gt;Ollama&lt;/b&gt; backend instead — your local daemon proxies &lt;code&gt;:cloud&lt;/code&gt; models automatically. This section is for using Ollama Cloud without the local CLI.&lt;/i&gt;</source>
        <translation>&lt;i style=&quot;color:#777;&quot;&gt;Уже выполнили &lt;code style=&quot;background:#EFEDE3; padding:1px 4px; border-radius:2px;&quot;&gt;ollama signin&lt;/code&gt;? Тогда выберите бэкенд &lt;b&gt;Ollama&lt;/b&gt; — локальная служба автоматически проксирует модели &lt;code&gt;:cloud&lt;/code&gt;. Этот раздел нужен, чтобы использовать Ollama Cloud без локального CLI.&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Resource name:</source>
        <translation>Имя ресурса:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>e.g. my-org-gpt</source>
        <translation>например, my-org-gpt</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Deployment:</source>
        <translation>Развёртывание:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>e.g. gpt-4o-prod</source>
        <translation>например, gpt-4o-prod</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>API version:</source>
        <translation>Версия API:</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Paste your %1 key here</source>
        <translation>Вставьте сюда ключ %1</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Test</source>
        <comment>verb: test the API key</comment>
        <translation>Проверить</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Send a /v1/models probe with this key without saving it</source>
        <translation>Отправить пробный запрос /v1/models с этим ключом, не сохраняя его</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Save</source>
        <translation>Сохранить</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Validate, then save locally</source>
        <translation>Проверить и сохранить локально</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Forget</source>
        <translation>Забыть</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remove this key from your local config</source>
        <translation>Удалить этот ключ из локальной конфигурации</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>&lt;i style=&quot;color:#888;&quot;&gt;No key saved yet.&lt;/i&gt;</source>
        <translation>&lt;i style=&quot;color:#888;&quot;&gt;Ключ ещё не сохранён.&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;i style=&quot;color:#666;&quot;&gt;Saved key: &lt;code&gt;%1&lt;/code&gt;&lt;/i&gt;</source>
        <translation>&lt;i style=&quot;color:#666;&quot;&gt;Сохранённый ключ: &lt;code&gt;%1&lt;/code&gt;&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+58"/>
        <source>&lt;i&gt;(no key saved)&lt;/i&gt;</source>
        <translation>&lt;i&gt;(ключ не сохранён)&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>&lt;i&gt;Validating against the provider…&lt;/i&gt;</source>
        <translation>&lt;i&gt;Проверка у поставщика…&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>✗ Resource name required</source>
        <translation>✗ Требуется имя ресурса</translation>
    </message>
    <message>
        <location line="+47"/>
        <source>✓ Valid &amp;amp; saved · %1 models reachable</source>
        <translation>✓ Ключ верный и сохранён · доступно моделей: %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✓ Test passed · %1 models reachable · click Save to persist</source>
        <translation>✓ Проверка пройдена · доступно моделей: %1 · нажмите «Сохранить», чтобы сохранить ключ</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Invalid key (HTTP 401)</source>
        <translation>Неверный ключ (HTTP 401)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Forbidden (HTTP 403)</source>
        <translation>Доступ запрещён (HTTP 403)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Rate limited (HTTP 429)</source>
        <translation>Превышен лимит запросов (HTTP 429)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✗ %1 — key not saved</source>
        <translation>✗ %1 — ключ не сохранён</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>AI Settings — Cloud Providers</source>
        <translation>Настройки ИИ — облачные поставщики</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>&lt;b&gt;Configure cloud AI providers.&lt;/b&gt;&lt;br&gt;Both keys can be saved at once — Notepatra picks the right one based on which backend you select in the panel. Keys are stored locally only (in &lt;code&gt;~/.config/notepatra/notepatra.conf&lt;/code&gt;) and never synced or transmitted except as the &lt;code&gt;Authorization: Bearer&lt;/code&gt; header on requests to the provider you chose.</source>
        <translation>&lt;b&gt;Настройка облачных поставщиков ИИ.&lt;/b&gt;&lt;br&gt;Можно сохранить оба ключа сразу — Notepatra выберет нужный в зависимости от бэкенда, выбранного на панели. Ключи хранятся только локально (в &lt;code&gt;~/.config/notepatra/notepatra.conf&lt;/code&gt;), никуда не синхронизируются и передаются только в заголовке &lt;code&gt;Authorization: Bearer&lt;/code&gt; в запросах к выбранному вами поставщику.</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>AI Settings</source>
        <translation>Настройки ИИ</translation>
    </message>
    <message>
        <location line="+87"/>
        <source>Context limit (tokens):</source>
        <translation>Лимит контекста (токены):</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Default (%1)</source>
        <translation>По умолчанию (%1)</translation>
    </message>
    <message>
        <location line="+765"/>
        <source>Its output will be sent to the AI service at %1.</source>
        <extracomment>%1 = host name of the AI service, such as openrouter.ai</extracomment>
        <translation>Вывод команды будет отправлен в ИИ-сервис %1.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Its output will be sent to Ollama&apos;s cloud service, where the model %1 runs.</source>
        <extracomment>%1 = model name</extracomment>
        <translation>Вывод команды будет отправлен в облачный сервис Ollama, где работает модель %1.</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>✗ not available in this mode</source>
        <translation>✗ недоступно в этом режиме</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✗ already declined</source>
        <translation>✗ уже отклонено</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>✗ already ran; nothing changed since</source>
        <translation>✗ уже выполнялась; с тех пор ничего не изменилось</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>✗ command limit for this turn</source>
        <translation>✗ исчерпан лимит команд на этот ход</translation>
    </message>
    <message numerus="yes">
        <location line="+95"/>
        <source>%n min</source>
        <extracomment>Time limit of a project command, shown after &quot;time limit&quot;</extracomment>
        <translation>
            <numerusform>%n мин</numerusform>
            <numerusform>%n мин</numerusform>
            <numerusform>%n мин</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+0"/>
        <source>%n s</source>
        <translation>
            <numerusform>%n с</numerusform>
            <numerusform>%n с</numerusform>
            <numerusform>%n с</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>in %1 · time limit %2</source>
        <extracomment>Heading of a project-command card, after its title. %1 = folder name (the project&apos;s name for its top folder); %2 = time limit, such as &quot;2 min&quot;</extracomment>
        <translation>в %1 · лимит времени %2</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Run a command</source>
        <extracomment>Title of the card where the user approves a command the AI agent wants to run</extracomment>
        <translation>Выполнить команду</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The agent wants to run this command in your project. Check it, edit it if needed, then choose Run or Don&apos;t run.</source>
        <translation>Агент хочет выполнить эту команду в вашем проекте. Проверьте её, при необходимости измените, затем выберите «Выполнить» или «Не выполнять».</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Ran without asking: you allowed this exact command again in this conversation.</source>
        <translation>Выполнено без запроса: вы разрешили повторять именно эту команду в этом разговоре.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>You edited the command before it ran.</source>
        <translation>Вы изменили команду перед выполнением.</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Runs with %1 in %2. It gets no keyboard input.</source>
        <extracomment>%1 = shell name (bash, zsh, pwsh, cmd...); %2 = full folder path</extracomment>
        <translation>Выполняется через %1 в %2. Ввод с клавиатуры ей недоступен.</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Allow this exact command again in this conversation</source>
        <translation>Разрешить повторять именно эту команду в этом разговоре</translation>
    </message>
    <message>
        <location line="+28"/>
        <location line="+236"/>
        <source>[earlier output is not shown here; Open full output has all of it]</source>
        <translation>[более ранний вывод здесь не показан; весь вывод — в «Открыть весь вывод»]</translation>
    </message>
    <message>
        <location line="-222"/>
        <source>Run</source>
        <translation>Выполнить</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Don&apos;t run</source>
        <translation>Не выполнять</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Open full output</source>
        <translation>Открыть весь вывод</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>Look closely before running it: this command %1.</source>
        <extracomment>%1 = what the command may do, such as &quot;deletes files outside the project folder&quot; (several are separated by semicolons)</extracomment>
        <translation>Внимательно проверьте перед выполнением: эта команда %1.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Type a command to run.</source>
        <translation>Введите команду для выполнения.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Stopping… (ending it and everything it started)</source>
        <translation>Остановка… (завершается команда и всё, что она запустила)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Running… Stop ends it and everything it started.</source>
        <translation>Выполняется… «Остановить» завершит команду и всё, что она запустила.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>✗ Not run: you chose Don&apos;t run.</source>
        <translation>✗ Не выполнено: вы выбрали «Не выполнять».</translation>
    </message>
    <message>
        <location line="+132"/>
        <source>✗ Could not start %1: %2</source>
        <extracomment>%1 = shell name, %2 = the system&apos;s reason</extracomment>
        <translation>✗ Не удалось запустить %1: %2</translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>✗ Timed out after %n s; it was stopped with everything it started.</source>
        <translation>
            <numerusform>✗ Время истекло через %n с; команда остановлена вместе со всем, что она запустила.</numerusform>
            <numerusform>✗ Время истекло через %n с; команда остановлена вместе со всем, что она запустила.</numerusform>
            <numerusform>✗ Время истекло через %n с; команда остановлена вместе со всем, что она запустила.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Stopped after %1 s: the AI panel was closed.</source>
        <translation>Остановлено через %1 с: панель ИИ закрыта.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Stopped after %1 s.</source>
        <translation>Остановлено через %1 с.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>✗ Ended abnormally after %1 s.</source>
        <translation>✗ Аварийное завершение через %1 с.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>✓ Finished in %1 s (exit code 0).</source>
        <translation>✓ Завершено за %1 с (код выхода 0).</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>✗ Exit code %1 after %2 s.</source>
        <translation>✗ Код выхода %1 через %2 с.</translation>
    </message>
    <message>
        <location line="+88"/>
        <source>The saved output could not be opened: %1</source>
        <translation>Не удалось открыть сохранённый вывод: %1</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Command output</source>
        <translation>Вывод команды</translation>
    </message>
    <message>
        <source>Local Ollama models only. Default: %1 tokens (%2 for the first message of a plain Chat, which Ollama answers as a single prompt), or the model&apos;s own smaller trained window; a larger Modelfile num_ctx is used too. Set a value to let the assistant use the model&apos;s window up to this limit. A larger window lets the model see more and uses more memory. A Modelfile num_ctx smaller than the default does not lower it: set a smaller limit here for that. Cloud and other servers use the window they report.</source>
        <translation type="vanished">Только для локальных моделей Ollama. По умолчанию: %1 ток. (%2 ток. для первого сообщения в обычном режиме «Чат», на которое Ollama отвечает как на единый запрос) или меньшее окно, на котором обучена сама модель; больший num_ctx из Modelfile тоже используется. Задайте значение, чтобы помощник мог использовать окно модели вплоть до этого лимита. Чем больше окно, тем больше видит модель и тем больше памяти расходуется. num_ctx из Modelfile, меньший значения по умолчанию, не уменьшает окно: для этого задайте здесь меньший лимит. Облачные и другие серверы используют окно, о котором они сообщают.</translation>
    </message>
    <message>
        <location line="-1292"/>
        <source>Compose · proposed edits land in the Edit Plan for review</source>
        <translation>Правки · предлагаемые изменения попадают в план правок для проверки</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Agent · autonomous loop · edits hit disk on the fly</source>
        <translation>Агент · автономный цикл · правки сразу записываются на диск</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>(empty path)</source>
        <translation>(пустой путь)</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>%1 (refused: non-absolute path, %2)</source>
        <translation>%1 (отклонено: путь не абсолютный, %2)</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>%1 (refused: protected path)</source>
        <translation>%1 (отклонено: защищённый путь)</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>%1 (not written: the current file could not be read)</source>
        <translation>%1 (не записано: не удалось прочитать текущий файл)</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>%1 (not written: the new text has characters %2 cannot encode; the file was not changed)</source>
        <extracomment>%1 = file path, %2 = encoding name</extracomment>
        <translation>%1 (не записано: в новом тексте есть символы, которые нельзя закодировать в %2; файл не изменён)</translation>
    </message>
    <message>
        <source>Composer Apply: %1 wrote, %2 failed:</source>
        <translation type="vanished">Применение правок: записано %1, ошибок %2:</translation>
    </message>
    <message>
        <location line="+203"/>
        <source>%1 (delete failed)</source>
        <translation>%1 (не удалось удалить)</translation>
    </message>
    <message>
        <location line="+59"/>
        <source>Undo apply: %1 reverted, %2 failed:</source>
        <translation>Отмена применения: откачено %1, ошибок %2:</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>Please select a model to start chatting. Pick one from the dropdown above — Ollama runs locally on your machine, or click ⚙ to add an API key for OpenRouter / OpenAI / Azure / Ollama Cloud.</source>
        <translation>Выберите модель, чтобы начать чат. Выберите её в списке выше — Ollama работает локально на вашем компьютере; или нажмите ⚙, чтобы добавить API-ключ для OpenRouter / OpenAI / Azure / Ollama Cloud.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Please select a model to start chatting. Pick one from the dropdown above — Ollama runs locally on your machine.</source>
        <translation>Выберите модель, чтобы начать чат. Выберите её в списке выше — Ollama работает локально на вашем компьютере.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Ollama is offline. Open a terminal and run `ollama serve`, then click ↻ Refresh above. Alternatively, switch the backend dropdown to llama.cpp / OpenRouter / OpenAI / Azure to use a different runner.</source>
        <translation>Ollama не запущена. Откройте терминал и выполните `ollama serve`, затем нажмите ↻ Обновить выше. Или выберите в списке бэкендов llama.cpp / OpenRouter / OpenAI / Azure, чтобы использовать другой движок.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Ollama is running but has no models installed yet. Run `ollama pull qwen2.5-coder:7b` for code work (~5 GB), or `ollama pull llama3.2:3b` for a lightweight chat model (~2 GB). Then click ↻ Refresh above.</source>
        <translation>Ollama запущена, но модели ещё не установлены. Выполните `ollama pull qwen2.5-coder:7b` для работы с кодом (~5 ГБ) или `ollama pull llama3.2:3b` для лёгкой чат-модели (~2 ГБ). Затем нажмите ↻ Обновить выше.</translation>
    </message>
    <message>
        <source>This backend needs an API key. Click ⚙ Settings (top of the AI dock) to paste your key for OpenRouter / OpenAI / Azure / Ollama Cloud, save, and pick a model from the dropdown.</source>
        <translation type="vanished">Этому бэкенду нужен API-ключ. Нажмите ⚙ Настройки (вверху панели ИИ), вставьте ключ для OpenRouter / OpenAI / Azure / Ollama Cloud, сохраните его и выберите модель в списке.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Detecting available models… If this hangs, click ↻ Refresh or switch the backend dropdown.</source>
        <translation>Поиск доступных моделей… Если это затянулось, нажмите ↻ Обновить или выберите другой бэкенд в списке.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Pick a model first — see the dropdown above</source>
        <translation>Сначала выберите модель — см. список выше</translation>
    </message>
    <message>
        <location line="+65"/>
        <source>⚠ Chart error: %1</source>
        <translation>⚠ Ошибка графика: %1</translation>
    </message>
    <message>
        <location line="+60"/>
        <source>On Windows: download &lt;code&gt;notepatra-windows-x64-full.zip&lt;/code&gt; (or the &lt;code&gt;notepatra-full-*.msi&lt;/code&gt;) from the Releases page below and run it in place of your current install.</source>
        <translation>В Windows: скачайте &lt;code&gt;notepatra-windows-x64-full.zip&lt;/code&gt; (или &lt;code&gt;notepatra-full-*.msi&lt;/code&gt;) на странице выпусков ниже и запустите его вместо текущей установки.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;b&gt;Inline Vega-Lite charts aren&apos;t available on macOS.&lt;/b&gt; Homebrew&apos;s &lt;code&gt;qt@5&lt;/code&gt; no longer ships QtWebEngine and there is no Apple-Silicon Qt5 WebEngine, so the macOS Full build is DuckDB-only. You can still copy this chart&apos;s spec with &lt;b&gt;View JSON instead&lt;/b&gt;, and the model&apos;s fenced &lt;code&gt;```chart&lt;/code&gt; blocks already render inline natively (QtCharts) on macOS.</source>
        <translation>&lt;b&gt;Встроенные графики Vega-Lite недоступны в macOS.&lt;/b&gt; Пакет &lt;code&gt;qt@5&lt;/code&gt; в Homebrew больше не включает QtWebEngine, а Qt5 WebEngine для Apple Silicon не существует, поэтому сборка Full для macOS включает только DuckDB. Спецификацию этого графика по-прежнему можно скопировать кнопкой &lt;b&gt;Показать JSON&lt;/b&gt;, а блоки &lt;code&gt;```chart&lt;/code&gt; от модели в macOS уже отображаются прямо в чате встроенными средствами (QtCharts).</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>On Linux: download the file named &lt;code&gt;notepatra-linux-x64-full&lt;/code&gt; (or &lt;code&gt;-linux-arm64-full&lt;/code&gt; for ARM), make it executable, and replace your existing &lt;code&gt;notepatra&lt;/code&gt; binary (typically &lt;code&gt;~/.local/bin/notepatra&lt;/code&gt; or &lt;code&gt;/usr/local/bin/notepatra&lt;/code&gt;).</source>
        <translation>В Linux: скачайте файл &lt;code&gt;notepatra-linux-x64-full&lt;/code&gt; (или &lt;code&gt;-linux-arm64-full&lt;/code&gt; для ARM), сделайте его исполняемым и замените им текущий исполняемый файл &lt;code&gt;notepatra&lt;/code&gt; (обычно &lt;code&gt;~/.local/bin/notepatra&lt;/code&gt; или &lt;code&gt;/usr/local/bin/notepatra&lt;/code&gt;).</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Install Charts Pack</source>
        <translation>Установить пакет графиков</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&lt;p&gt;&lt;b&gt;Inline Vega-Lite charts ship in the &quot;full&quot; build flavor (Linux and Windows).&lt;/b&gt;&lt;/p&gt;&lt;p&gt;Notepatra ships two binaries per release:&lt;/p&gt;&lt;ul&gt;&lt;li&gt;&lt;b&gt;Lite&lt;/b&gt; — what you&apos;re running now. The native &lt;code&gt;chart&lt;/code&gt; renderer (QtCharts) works everywhere; inline Vega-Lite (&lt;code&gt;generate_chart&lt;/code&gt;) charts do not.&lt;/li&gt;&lt;li&gt;&lt;b&gt;Full&lt;/b&gt; — bundles the DuckDB engine on every platform, plus QtWebEngine for inline Vega-Lite charts on &lt;b&gt;Linux and Windows&lt;/b&gt; (macOS Full is DuckDB-only).&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;%1&lt;/p&gt;&lt;p&gt;Your settings, chat history, and connections are preserved when you swap binaries — they live in your config folder, not the binary itself.&lt;/p&gt;</source>
        <extracomment>%1 = platform-specific install instruction</extracomment>
        <translation>&lt;p&gt;&lt;b&gt;Встроенные графики Vega-Lite входят в сборку «full» (Linux и Windows).&lt;/b&gt;&lt;/p&gt;&lt;p&gt;В каждом выпуске Notepatra есть две сборки:&lt;/p&gt;&lt;ul&gt;&lt;li&gt;&lt;b&gt;Lite&lt;/b&gt; — та, что запущена сейчас. Встроенный модуль графиков &lt;code&gt;chart&lt;/code&gt; (QtCharts) работает везде; встроенные графики Vega-Lite (&lt;code&gt;generate_chart&lt;/code&gt;) — нет.&lt;/li&gt;&lt;li&gt;&lt;b&gt;Full&lt;/b&gt; — включает движок DuckDB на всех платформах, а также QtWebEngine для встроенных графиков Vega-Lite в &lt;b&gt;Linux и Windows&lt;/b&gt; (сборка Full для macOS включает только DuckDB).&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;%1&lt;/p&gt;&lt;p&gt;Ваши настройки, история чатов и подключения сохраняются при замене исполняемого файла — они хранятся в папке конфигурации, а не в самом файле программы.&lt;/p&gt;</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Open Releases Page</source>
        <translation>Открыть страницу выпусков</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Cancel</source>
        <translation>Отмена</translation>
    </message>
    <message>
        <location line="-2913"/>
        <source>This query changes data. Review the SQL before it runs.</source>
        <translation>Этот запрос изменяет данные. Проверьте SQL перед выполнением.</translation>
    </message>
    <message>
        <location line="-6045"/>
        <source>Disabled while Coding Mode is on — Coding Mode forces code-only output, so reasoning blocks would interfere with Insert at Cursor / Replace Selection. Switch to Chat or Data to use thinking mode.</source>
        <translation>Недоступно, пока включён режим «Код» — в нём выводится только код, и блоки рассуждений помешали бы командам «Вставить в позицию курсора» / «Заменить выделенное». Чтобы видеть рассуждения, переключитесь в режим «Чат» или «Данные».</translation>
    </message>
    <message>
        <location line="+2240"/>
        <source>Nothing is prepended — Auto-attach open file is off, or this message doesn&apos;t trigger workspace context.</source>
        <translation>Ничего не добавляется — «Прикреплять открытый файл» выключено, или это сообщение не требует контекста рабочей области.</translation>
    </message>
    <message>
        <location line="+2468"/>
        <source>&lt;i&gt;Tips: &lt;b&gt;Ctrl+I&lt;/b&gt; in editor · &lt;b&gt;@path/to/file.py&lt;/b&gt; · &lt;b&gt;Compose&lt;/b&gt; (Coding mode) for multi-file edits&lt;/i&gt;</source>
        <translation>&lt;i&gt;Советы: &lt;b&gt;Ctrl+I&lt;/b&gt; в редакторе · &lt;b&gt;@path/to/file.py&lt;/b&gt; · &lt;b&gt;Правки&lt;/b&gt; (режим «Код») для изменений в нескольких файлах&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+1338"/>
        <source>Agent wants to write this file. Review before it hits disk.</source>
        <translation>Агент хочет записать этот файл. Проверьте изменения до записи на диск.</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>✓ Run query</source>
        <translation>✓ Выполнить запрос</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>✓ Approve</source>
        <translation>✓ Одобрить</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Approve all writes this turn</source>
        <translation>Одобрить все записи в этом ответе</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reject</source>
        <translation>Отклонить</translation>
    </message>
    <message>
        <location line="+2164"/>
        <source>Local Ollama models only. Default: %1 tokens, or the model&apos;s own smaller trained window; a larger Modelfile num_ctx is used too. Set a value to let the assistant use the model&apos;s window up to this limit. A larger window lets the model see more and uses more memory. A Modelfile num_ctx smaller than the default does not lower it: set a smaller limit here for that. Cloud and other servers use the window they report.</source>
        <translation>Только для локальных моделей Ollama. По умолчанию: %1 ток. или меньшее окно, на котором обучена сама модель; больший num_ctx из Modelfile тоже используется. Задайте значение, чтобы помощник мог использовать окно модели вплоть до этого лимита. Чем больше окно, тем больше видит модель и тем больше памяти расходуется. num_ctx из Modelfile, меньший значения по умолчанию, не уменьшает окно: для этого задайте здесь меньший лимит. Облачные и другие серверы используют окно, о котором они сообщают.</translation>
    </message>
    <message>
        <location line="+252"/>
        <source>Compose Apply: %1 wrote, %2 failed:</source>
        <translation>Применение правок: записано %1, ошибок %2:</translation>
    </message>
    <message>
        <location line="+105"/>
        <source>Undo apply — files changed since apply</source>
        <translation>Отмена применения — файлы изменились после применения</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>These files changed since you applied them. Reverting will discard those changes:%1</source>
        <translation>Эти файлы изменились после того, как вы применили правки. При откате эти изменения будут потеряны:%1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Revert them anyway, or skip them and revert only the unchanged files?</source>
        <translation>Всё равно откатить их или пропустить и откатить только неизменённые файлы?</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Revert anyway</source>
        <translation>Всё равно откатить</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Skip changed files</source>
        <translation>Пропустить изменённые файлы</translation>
    </message>
</context>
<context>
    <name>AgentCommand</name>
    <message>
        <location filename="../src/agent_command.cpp" line="+450"/>
        <source>asks for administrator (root) rights</source>
        <translation>запрашивает права администратора (root)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>deletes files outside the project folder</source>
        <translation>удаляет файлы вне папки проекта</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>deletes everything in the project folder</source>
        <translation>удаляет всё в папке проекта</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>deletes a path built from a variable, which may expand to something unexpected</source>
        <translation>удаляет путь, собранный из переменной, которая может развернуться во что-то неожиданное</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>runs a script downloaded from the internet</source>
        <translation>запускает скрипт, скачанный из интернета</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>force-pushes or deletes branches on a remote repository</source>
        <translation>принудительно отправляет или удаляет ветки в удалённом репозитории</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>throws away uncommitted changes or git history</source>
        <translation>отбрасывает незафиксированные изменения или историю git</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>can erase or reformat a disk</source>
        <translation>может стереть или переформатировать диск</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>shuts down or restarts the computer</source>
        <translation>выключает или перезагружает компьютер</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>changes file permissions broadly or outside the project folder</source>
        <translation>массово меняет права доступа к файлам или меняет их вне папки проекта</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>ends other programs running on this computer</source>
        <translation>завершает другие программы на этом компьютере</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>starts processes without limit and can freeze the computer</source>
        <translation>запускает процессы без ограничений и может подвесить компьютер</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>writes files outside the project folder</source>
        <translation>записывает файлы вне папки проекта</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>reads or uses a credentials file</source>
        <translation>читает или использует файл с учётными данными</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>publishes to a public registry or release page</source>
        <translation>публикует в общедоступный реестр или на страницу выпусков</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>reaches the network (downloads or uploads)</source>
        <translation>обращается к сети (скачивает или загружает данные)</translation>
    </message>
    <message numerus="yes">
        <location line="+1032"/>
        <source>[%n characters of output were not shown here; Open full output has everything]</source>
        <translation>
            <numerusform>[%n символ вывода здесь не показан; весь вывод — в «Открыть весь вывод»]</numerusform>
            <numerusform>[%n символа вывода здесь не показаны; весь вывод — в «Открыть весь вывод»]</numerusform>
            <numerusform>[%n символов вывода здесь не показаны; весь вывод — в «Открыть весь вывод»]</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>AiLogDialog</name>
    <message>
        <location filename="../src/ai_log_dialog.cpp" line="+53"/>
        <source>AI Interaction Log</source>
        <translation>Журнал взаимодействия с ИИ</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Backend:</source>
        <translation>Бэкенд:</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+12"/>
        <source>(all)</source>
        <translation>(все)</translation>
    </message>
    <message>
        <location line="-2"/>
        <source>Mode:</source>
        <translation>Режим:</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Model:</source>
        <translation>Модель:</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>substring match — empty = all</source>
        <translation>поиск по подстроке — пусто = все</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Refresh</source>
        <translation>Обновить</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Export JSON…</source>
        <translation>Экспорт JSON…</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Prune now</source>
        <translation>Очистить сейчас</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Log AI interactions (7-day rotation)</source>
        <translation>Вести журнал взаимодействия с ИИ (хранение 7 дней)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>When ON, every request/response sent to any cloud or local LLM is recorded into ~/.config/notepatra/ai-logs/interactions.db. Rows older than 7 days are auto-pruned. Total DB size capped at 50 MB. Credentials are scrubbed before write.</source>
        <translation>Если ВКЛЮЧЕНО, каждый запрос и ответ любой облачной или локальной LLM записывается в ~/.config/notepatra/ai-logs/interactions.db. Записи старше 7 дней удаляются автоматически. Общий размер базы ограничен 50 МБ. Учётные данные удаляются перед записью.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>When</source>
        <translation>Время</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Backend</source>
        <translation>Бэкенд</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Model</source>
        <translation>Модель</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Mode</source>
        <translation>Режим</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Role</source>
        <translation>Роль</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Preview</source>
        <translation>Просмотр</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Tokens/Time</source>
        <translation>Токены/время</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Select a row to view the full content.</source>
        <translation>Выберите строку, чтобы увидеть полное содержимое.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Close</source>
        <translation>Закрыть</translation>
    </message>
    <message>
        <location line="+53"/>
        <source>%1 tok</source>
        <translation>%1 ток.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>%1 ms</source>
        <translation>%1 мс</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>When        : </source>
        <extracomment>Field labels in the detail pane, padded so the colons line up.</extracomment>
        <translation>Время        : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Session     : </source>
        <translation>Сеанс        : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Backend     : </source>
        <translation>Бэкенд       : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Model       : </source>
        <translation>Модель       : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Mode        : </source>
        <translation>Режим        : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Role        : </source>
        <translation>Роль         : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Prompt tok  : </source>
        <translation>Ток. запроса : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Eval tok    : </source>
        <translation>Ток. ответа  : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Elapsed ms  : </source>
        <translation>Прошло, мс   : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Tool        : </source>
        <translation>Инструмент   : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Tool args   :
</source>
        <translation>Аргументы    :
</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Tool result :
</source>
        <translation>Результат    :
</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Content     :
</source>
        <translation>Содержимое   :
</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Error       :
</source>
        <translation>Ошибка       :
</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Export AI interaction log</source>
        <translation>Экспорт журнала взаимодействия с ИИ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>JSON files (*.json);;All files (*)</source>
        <translation>Файлы JSON (*.json);;Все файлы (*)</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Export failed</source>
        <translation>Ошибка экспорта</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not open %1 for writing</source>
        <translation>Не удалось открыть %1 для записи</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Export complete</source>
        <translation>Экспорт завершён</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Wrote %1 events to %2</source>
        <translation>В %2 записано событий: %1</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Pruned</source>
        <translation>Очищено</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Rows older than 7 days dropped. DB size now %1 KB.</source>
        <translation>Записи старше 7 дней удалены. Размер базы сейчас %1 КБ.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Logging disabled</source>
        <translation>Журнал отключён</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>AI interaction recording is now OFF. Existing rows are preserved but no new events will be written until you re-enable it with this toggle.</source>
        <translation>Запись взаимодействия с ИИ теперь ВЫКЛЮЧЕНА. Существующие записи сохранены, но новые события не будут записываться, пока вы снова не включите запись этим переключателем.</translation>
    </message>
    <message>
        <source>AI interaction recording is now OFF. Existing rows are preserved but no new events will be written until you re-enable from this toggle or Settings → Privacy.</source>
        <translation type="vanished">Запись взаимодействия с ИИ теперь ВЫКЛЮЧЕНА. Существующие записи сохранены, но новые события не будут записываться, пока вы снова не включите запись этим переключателем или в разделе Настройки → Конфиденциальность.</translation>
    </message>
</context>
<context>
    <name>ChartModalDialog</name>
    <message>
        <location filename="../src/chart_modal.cpp" line="+32"/>
        <source>Chart Viewer</source>
        <translation>Просмотр графика</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Could not render chart: %1</source>
        <translation>Не удалось отрисовать график: %1</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>unknown error</source>
        <translation>неизвестная ошибка</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>Copy image</source>
        <translation>Копировать изображение</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Export…</source>
        <translation>Экспорт…</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>PNG · 1x (screen size)</source>
        <translation>PNG · 1x (размер экрана)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>PNG · 2x (high-DPI)</source>
        <translation>PNG · 2x (высокое разрешение)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>PNG · 4x (poster)</source>
        <translation>PNG · 4x (плакат)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>SVG · vector — interactive in browser</source>
        <translation>SVG · вектор — интерактивный в браузере</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>HTML · fully interactive (hover/zoom)</source>
        <translation>HTML · полностью интерактивный (наведение/масштаб)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Spec JSON — paste into vega-editor</source>
        <translation>JSON-спецификация — вставьте в vega-editor</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>SVG · Full build only (Linux/Windows)</source>
        <translation>SVG · только в сборке Full (Linux/Windows)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>HTML · Full build only (Linux/Windows)</source>
        <translation>HTML · только в сборке Full (Linux/Windows)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Close</source>
        <translation>Закрыть</translation>
    </message>
    <message>
        <location line="+39"/>
        <location line="+59"/>
        <location line="+38"/>
        <location line="+29"/>
        <location line="+23"/>
        <location line="+14"/>
        <source>Save failed</source>
        <translation>Не удалось сохранить</translation>
    </message>
    <message>
        <location line="-162"/>
        <location line="+59"/>
        <location line="+38"/>
        <location line="+29"/>
        <location line="+23"/>
        <location line="+14"/>
        <source>Could not write %1</source>
        <translation>Не удалось записать %1</translation>
    </message>
    <message>
        <location line="-160"/>
        <location line="+59"/>
        <location line="+90"/>
        <location line="+15"/>
        <source>Saved → %1</source>
        <translation>Сохранено → %1</translation>
    </message>
    <message>
        <location line="-150"/>
        <source>Copy failed — chart not ready.</source>
        <translation>Не удалось скопировать — график ещё не готов.</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+13"/>
        <source>Image copied to clipboard</source>
        <translation>Изображение скопировано в буфер обмена</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Save chart as PNG</source>
        <translation>Сохранить график как PNG</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>PNG Image (*.png)</source>
        <translation>Изображение PNG (*.png)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Rendering %1× PNG…</source>
        <translation>Отрисовка PNG %1×…</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+38"/>
        <source>Export failed</source>
        <translation>Ошибка экспорта</translation>
    </message>
    <message>
        <location line="-37"/>
        <location line="+38"/>
        <source>Vega-Lite chart did not finish rendering.</source>
        <translation>График Vega-Lite не завершил отрисовку.</translation>
    </message>
    <message>
        <location line="-14"/>
        <location line="+26"/>
        <source>SVG export</source>
        <translation>Экспорт в SVG</translation>
    </message>
    <message>
        <location line="-25"/>
        <source>SVG export requires the Charts Pack (Vega-Lite renderer).</source>
        <translation>Для экспорта в SVG нужен пакет графиков (отрисовщик Vega-Lite).</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Save chart as SVG</source>
        <translation>Сохранить график как SVG</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>SVG Image (*.svg)</source>
        <translation>Изображение SVG (*.svg)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Rendering SVG…</source>
        <translation>Отрисовка SVG…</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Saved → %1 (open in a browser to interact)</source>
        <translation>Сохранено → %1 (откройте в браузере для интерактивной работы)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>SVG export requires the Charts Pack.</source>
        <translation>Для экспорта в SVG нужен пакет графиков.</translation>
    </message>
    <message>
        <location line="+8"/>
        <location line="+20"/>
        <source>HTML export</source>
        <translation>Экспорт в HTML</translation>
    </message>
    <message>
        <location line="-19"/>
        <location line="+20"/>
        <source>Interactive HTML export requires the Charts Pack.</source>
        <translation>Для экспорта в интерактивный HTML нужен пакет графиков.</translation>
    </message>
    <message>
        <location line="-16"/>
        <source>Save chart as interactive HTML</source>
        <translation>Сохранить график как интерактивный HTML</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>HTML Document (*.html)</source>
        <translation>Документ HTML (*.html)</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Saved → %1 (full hover/zoom in a browser)</source>
        <translation>Сохранено → %1 (наведение и масштабирование в браузере)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Save chart spec as JSON</source>
        <translation>Сохранить спецификацию графика как JSON</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>JSON spec (*.json)</source>
        <translation>JSON-спецификация (*.json)</translation>
    </message>
</context>
<context>
    <name>ChartRender</name>
    <message>
        <location filename="../src/chartrender.cpp" line="+260"/>
        <source>line/scatter spec needs &apos;x&apos; and &apos;y&apos; column names.</source>
        <translation>Для спецификации line/scatter нужны имена столбцов &apos;x&apos; и &apos;y&apos;.</translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+105"/>
        <location line="+128"/>
        <location line="+40"/>
        <location line="+74"/>
        <location line="+91"/>
        <location line="+80"/>
        <location line="+79"/>
        <source>data array is empty.</source>
        <translation>массив data пуст.</translation>
    </message>
    <message>
        <location line="-497"/>
        <source>bar spec needs &apos;x&apos; and &apos;y&apos; column names.</source>
        <translation>Для спецификации bar нужны имена столбцов &apos;x&apos; и &apos;y&apos;.</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>no usable rows for bar chart.</source>
        <translation>нет пригодных строк для столбчатой диаграммы.</translation>
    </message>
    <message>
        <location line="+108"/>
        <source>pie spec needs &apos;label&apos; + &apos;value&apos; (or &apos;x&apos; + &apos;y&apos;) column names.</source>
        <translation>Для спецификации pie нужны имена столбцов &apos;label&apos; + &apos;value&apos; (или &apos;x&apos; + &apos;y&apos;).</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>no usable rows for pie chart.</source>
        <translation>нет пригодных строк для круговой диаграммы.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>area spec needs &apos;x&apos; and &apos;y&apos; column names.</source>
        <translation>Для спецификации area нужны имена столбцов &apos;x&apos; и &apos;y&apos;.</translation>
    </message>
    <message>
        <location line="+75"/>
        <source>horizontal-bar spec needs &apos;x&apos; (category) and &apos;y&apos; (value) column names.</source>
        <translation>Для спецификации horizontal-bar нужны имена столбцов &apos;x&apos; (категория) и &apos;y&apos; (значение).</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>no usable rows for horizontal-bar chart.</source>
        <translation>нет пригодных строк для горизонтальной столбчатой диаграммы.</translation>
    </message>
    <message>
        <location line="+62"/>
        <source>multi-bar spec needs &apos;x&apos; (category) column name.</source>
        <translation>Для спецификации multi-bar нужно имя столбца &apos;x&apos; (категория).</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>multi-bar spec needs &apos;y&apos; = array of value column names.</source>
        <translation>Для спецификации multi-bar нужно &apos;y&apos; = массив имён столбцов значений.</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>value</source>
        <extracomment>Value-axis title when a chart plots several value columns.</extracomment>
        <translation>значение</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>histogram spec needs &apos;x&apos; (numeric column) name.</source>
        <translation>Для спецификации histogram нужно имя столбца &apos;x&apos; (числового).</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>no numeric values in column &apos;%1&apos;.</source>
        <translation>нет числовых значений в столбце &apos;%1&apos;.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>freq(%1)</source>
        <extracomment>Histogram bar-set name; %1 is the column name.</extracomment>
        <translation>частота(%1)</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Distribution of %1</source>
        <extracomment>Default histogram title; %1 is the column name.</extracomment>
        <translation>Распределение %1</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>frequency</source>
        <translation>частота</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>boxplot spec needs &apos;x&apos; (category) and &apos;y&apos; (numeric) column names.</source>
        <translation>Для спецификации boxplot нужны имена столбцов &apos;x&apos; (категория) и &apos;y&apos; (числовой).</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>no usable rows for boxplot.</source>
        <translation>нет пригодных строк для диаграммы размаха.</translation>
    </message>
    <message>
        <location line="+169"/>
        <source>&lt;br&gt;%1% of %2 total</source>
        <extracomment>Bar hover; %1 is a percentage, %2 the category total.</extracomment>
        <translation>&lt;br&gt;%1% от суммы %2</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>&lt;b&gt;%1&lt;/b&gt;&lt;br&gt;min %2 · Q1 %3&lt;br&gt;med %4&lt;br&gt;Q3 %5 · max %6</source>
        <extracomment>Box-plot hover: minimum, first quartile, median, third quartile, maximum.</extracomment>
        <translation>&lt;b&gt;%1&lt;/b&gt;&lt;br&gt;мин %2 · Q1 %3&lt;br&gt;медиана %4&lt;br&gt;Q3 %5 · макс %6</translation>
    </message>
    <message>
        <location line="+111"/>
        <source>View larger · export PNG/SVG/HTML/Spec</source>
        <translation>Увеличить · экспорт PNG/SVG/HTML/спецификации</translation>
    </message>
    <message>
        <location line="+81"/>
        <source>%1 charts need the WebEngine-backed Vega renderer, which isn&apos;t available on macOS. Use a bar / line / scatter ```chart block instead.</source>
        <extracomment>%1 is a chart type keyword such as heatmap (not translated).</extracomment>
        <translation>Для графиков %1 нужен отрисовщик Vega на базе WebEngine, недоступный в macOS. Используйте вместо этого блок ```chart типа bar / line / scatter.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 charts need the Full build (Linux/Windows) for the WebEngine-backed Vega renderer; the native ```chart types render in any build.</source>
        <extracomment>%1 is a chart type keyword such as heatmap (not translated).</extracomment>
        <translation>Для графиков %1 нужна сборка Full (Linux/Windows) с отрисовщиком Vega на базе WebEngine; встроенные типы ```chart отрисовываются в любой сборке.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Unsupported chart type: %1</source>
        <translation>Неподдерживаемый тип графика: %1</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>View larger · save as PNG · copy</source>
        <translation>Увеличить · сохранить как PNG · копировать</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>Chart spec JSON parse error: %1</source>
        <translation>Ошибка разбора JSON-спецификации графика: %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Chart spec must be a JSON object.</source>
        <translation>Спецификация графика должна быть JSON-объектом.</translation>
    </message>
</context>
<context>
    <name>CompareDialog</name>
    <message>
        <location filename="../src/compare.cpp" line="+1555"/>
        <source>Compare — %1 ↔ %2</source>
        <translation>Сравнение — %1 ↔ %2</translation>
    </message>
</context>
<context>
    <name>CompareWidget</name>
    <message>
        <location line="-872"/>
        <source>Lock Editing</source>
        <translation>Заблокировать правку</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Editing is unlocked. Lock to freeze the panes and recompare.</source>
        <translation>Правка разблокирована. Заблокируйте, чтобы зафиксировать панели и сравнить заново.</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+34"/>
        <source>Unlock Editing</source>
        <translation>Разблокировать правку</translation>
    </message>
    <message>
        <location line="-33"/>
        <source>Locked by default. Unlock to edit the compare panes directly.</source>
        <translation>По умолчанию заблокировано. Разблокируйте, чтобы править панели сравнения напрямую.</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>&lt; Prev</source>
        <translation>&lt; Назад</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Next &gt;</source>
        <translation>Далее &gt;</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Recompare</source>
        <translation>Сравнить заново</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Close</source>
        <translation>Закрыть</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Close the compare view</source>
        <translation>Закрыть сравнение</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Ignore spaces</source>
        <translation>Игнорировать пробелы</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Ignore case</source>
        <translation>Игнорировать регистр</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Ignore empty lines</source>
        <translation>Игнорировать пустые строки</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Diff only</source>
        <translation>Только различия</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>ON (default): show only Added / Deleted / Changed rows. Untick to see the full files with matching lines included. Original line numbers are preserved in the gutter either way.</source>
        <translation>ВКЛ (по умолчанию): показывать только добавленные / удалённые / изменённые строки. Снимите флажок, чтобы видеть файлы целиком вместе с совпадающими строками. Исходные номера строк в любом случае сохраняются на поле слева.</translation>
    </message>
    <message>
        <location line="+86"/>
        <source>Left file</source>
        <translation>Левый файл</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Right file</source>
        <translation>Правый файл</translation>
    </message>
    <message>
        <location line="+182"/>
        <source>These files differ too much to compare line by line quickly; the changes shown may not be the smallest set.</source>
        <translation>Эти файлы слишком сильно различаются, чтобы быстро сравнить их построчно; показанные изменения могут не быть наименьшим набором.</translation>
    </message>
    <message>
        <location line="+266"/>
        <source>✓ Files are identical — %1 lines</source>
        <translation>✓ Файлы идентичны — строк: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>+%1 added   -%2 removed   %3 diffs   %4 lines</source>
        <translation>Добавлено: +%1   удалено: -%2   различий: %3   строк: %4</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Notepatra — Compare</source>
        <translation>Notepatra — сравнение</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The two files are identical.

No differences found.</source>
        <translation>Файлы идентичны.

Различий не найдено.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Close comparison</source>
        <translation>Закрыть сравнение</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Keep open</source>
        <translation>Оставить открытым</translation>
    </message>
    <message>
        <location line="+47"/>
        <location line="+13"/>
        <source>Diff %1/%2</source>
        <translation>Различие %1/%2</translation>
    </message>
    <message>
        <location line="+146"/>
        <source>Hunk %1/%2  ·  rows %3–%4</source>
        <translation>Фрагмент %1/%2  ·  строки %3–%4</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Jump →</source>
        <translation>Перейти →</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Scroll the diff to this hunk</source>
        <translation>Прокрутить различия к этому фрагменту</translation>
    </message>
</context>
<context>
    <name>CurlConvert</name>
    <message>
        <location filename="../src/curl_convert.cpp" line="+152"/>
        <source>Unterminated &apos; quote.</source>
        <translation>Незакрытая кавычка &apos;.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Unterminated $&apos; quote.</source>
        <translation>Незакрытая кавычка $&apos;.</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Unterminated &quot; quote.</source>
        <translation>Незакрытая кавычка &quot;.</translation>
    </message>
    <message>
        <location line="+113"/>
        <source>Not a curl command (it must start with curl).</source>
        <translation>Это не команда curl (она должна начинаться с curl).</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Ignored -H &apos;%1&apos; (curl uses it to remove a header).</source>
        <translation>Пропущено -H &apos;%1&apos; (в curl так удаляют заголовок).</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Ignored malformed header: %1</source>
        <translation>Пропущен некорректный заголовок: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Body from file %1 was not read; paste the body into the Body tab.</source>
        <translation>Тело из файла %1 не прочитано; вставьте тело на вкладку «Тело».</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>--data-urlencode %1 reads a file; it was not read.</source>
        <translation>--data-urlencode %1 читает файл; он не был прочитан.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>--json %1 reads a file; it was not read.</source>
        <translation>--json %1 читает файл; он не был прочитан.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>-u without a password: the Authorization header uses an empty password.</source>
        <translation>-u без пароля: заголовок Authorization использует пустой пароль.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Cookie file %1 was not read.</source>
        <translation>Файл cookie %1 не прочитан.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>-k ignored: TLS certificate checks stay on.</source>
        <translation>-k пропущен: проверка TLS-сертификатов остаётся включённой.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>-L noted: the REST client shows redirects instead of following them.</source>
        <translation>-L учтён: REST-клиент показывает перенаправления, а не следует им.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>-F (multipart form) is not supported; that part was skipped.</source>
        <translation>-F (multipart-форма) не поддерживается; эта часть пропущена.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Ignored extra URL: %1</source>
        <translation>Пропущен лишний URL: %1</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Option %1 needs a value.</source>
        <translation>Параметру %1 нужно значение.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Option -%1 needs a value.</source>
        <translation>Параметру -%1 нужно значение.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>No URL found in the curl command.</source>
        <translation>В команде curl не найден URL.</translation>
    </message>
</context>
<context>
    <name>DbConnectionsDialog</name>
    <message>
        <location filename="../src/dbconnections.cpp" line="+2717"/>
        <source>Database Connections</source>
        <translation>Подключения к базам данных</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>+ New</source>
        <translation>+ Создать</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Delete</source>
        <translation>Удалить</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>(custom — pick a driver below)</source>
        <translation>(другое — выберите драйвер ниже)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>SQL Server (localhost, ODBC)</source>
        <translation>SQL Server (локальный, ODBC)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>SQL Server (Notepatra local Docker, port 14330)</source>
        <translation>SQL Server (локальный Docker Notepatra, порт 14330)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>SQL Server Express (named instance, ODBC)</source>
        <translation>SQL Server Express (именованный экземпляр, ODBC)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Azure SQL Database (ODBC)</source>
        <translation>База данных Azure SQL (ODBC)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>PostgreSQL (localhost)</source>
        <translation>PostgreSQL (локальный)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>MySQL / MariaDB (localhost)</source>
        <translation>MySQL / MariaDB (локальный)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>SQLite (file on disk)</source>
        <translation>SQLite (файл на диске)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>DuckDB (file or :memory:)</source>
        <translation>DuckDB (файл или :memory:)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>default</source>
        <translation>по умолчанию</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Browse...</source>
        <translation>Обзор...</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Preset:</source>
        <translation>Шаблон:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Name:</source>
        <translation>Имя:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Driver:</source>
        <translation>Драйвер:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Host:</source>
        <translation>Хост:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Port:</source>
        <translation>Порт:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Database:</source>
        <translation>База данных:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Username:</source>
        <translation>Имя пользователя:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Password:</source>
        <translation>Пароль:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Options:</source>
        <translation>Параметры:</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Save Changes</source>
        <translation>Сохранить изменения</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Test</source>
        <translation>Проверить</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Drivers not installed on this system: %1.</source>
        <translation>В системе не установлены драйверы: %1.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>All drivers available.</source>
        <translation>Все драйверы доступны.</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>All sources (*.duckdb *.db *.csv *.parquet *.json);;DuckDB files (*.duckdb *.db);;CSV (*.csv);;Parquet (*.parquet);;JSON (*.json *.ndjson);;All files (*)</source>
        <translation>Все источники (*.duckdb *.db *.csv *.parquet *.json);;Файлы DuckDB (*.duckdb *.db);;CSV (*.csv);;Parquet (*.parquet);;JSON (*.json *.ndjson);;Все файлы (*)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>SQLite databases (*.db *.sqlite *.sqlite3);;All files (*)</source>
        <translation>Базы данных SQLite (*.db *.sqlite *.sqlite3);;Все файлы (*)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Select database file</source>
        <translation>Выберите файл базы данных</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>(unnamed)</source>
        <translation>(без имени)</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>New connection %1</source>
        <extracomment>Default name of a newly added database connection; %1 is its number.</extracomment>
        <translation>Новое подключение %1</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Delete connection?</source>
        <translation>Удалить подключение?</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Delete &apos;%1&apos;? This cannot be undone.</source>
        <translation>Удалить «%1»? Это действие нельзя отменить.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Saved changes (not yet written to disk — click OK to commit).</source>
        <translation>Изменения сохранены (ещё не записаны на диск — нажмите ОК, чтобы применить).</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>✓ Connected successfully.</source>
        <translation>✓ Подключение установлено.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>✗ %1</source>
        <translation>✗ %1</translation>
    </message>
    <message numerus="yes">
        <location line="+26"/>
        <source>You are about to delete &lt;b&gt;all %n&lt;/b&gt; saved database connection(s). The saved-connections file will be wiped.</source>
        <translation>
            <numerusform>Вы собираетесь удалить &lt;b&gt;все сохранённые подключения к базам данных (%n)&lt;/b&gt;. Файл сохранённых подключений будет очищен.</numerusform>
            <numerusform>Вы собираетесь удалить &lt;b&gt;все сохранённые подключения к базам данных (%n)&lt;/b&gt;. Файл сохранённых подключений будет очищен.</numerusform>
            <numerusform>Вы собираетесь удалить &lt;b&gt;все сохранённые подключения к базам данных (%n)&lt;/b&gt;. Файл сохранённых подключений будет очищен.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+4"/>
        <source>You are about to remove &lt;b&gt;%n&lt;/b&gt; saved database connection(s) (was %1, now %2). The change writes immediately to disk.</source>
        <extracomment>%n = connections removed, %1 = count before, %2 = count after</extracomment>
        <translation>
            <numerusform>Вы собираетесь удалить &lt;b&gt;%n&lt;/b&gt; сохранённое подключение к базе данных (было %1, станет %2). Изменение сразу записывается на диск.</numerusform>
            <numerusform>Вы собираетесь удалить &lt;b&gt;%n&lt;/b&gt; сохранённых подключения к базам данных (было %1, станет %2). Изменение сразу записывается на диск.</numerusform>
            <numerusform>Вы собираетесь удалить &lt;b&gt;%n&lt;/b&gt; сохранённых подключений к базам данных (было %1, станет %2). Изменение сразу записывается на диск.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Confirm deletion</source>
        <translation>Подтверждение удаления</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&lt;b&gt;This cannot be undone.&lt;/b&gt; Continue?</source>
        <translation>&lt;b&gt;Это действие нельзя отменить.&lt;/b&gt; Продолжить?</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Save failed</source>
        <translation>Не удалось сохранить</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not write %1</source>
        <translation>Не удалось записать %1</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>/path/to/your.db</source>
        <translation>/путь/к/базе.db</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Optional: QSQLITE_OPEN_URI=1, QSQLITE_BUSY_TIMEOUT=5000, etc.</source>
        <translation>Необязательно: QSQLITE_OPEN_URI=1, QSQLITE_BUSY_TIMEOUT=5000 и т. д.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>:memory:    or    /path/to/file.duckdb    or    /path/to/file.csv    or    /path/to/file.parquet    or    s3://bucket/key</source>
        <translation>:memory:    или    /путь/к/файлу.duckdb    или    /путь/к/файлу.csv    или    /путь/к/файлу.parquet    или    s3://bucket/key</translation>
    </message>
    <message>
        <source>:memory:    or    /path/to.duckdb    or    /path/to.csv    or    /path/to.parquet    or    s3://bucket/key</source>
        <translation type="vanished">:memory:    или    /путь/к.duckdb    или    /путь/к.csv    или    /путь/к.parquet    или    s3://bucket/key</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>S3 only: region;access_key_id;secret;session_token  (leave empty for non-S3)</source>
        <translation>Только для S3: region;access_key_id;secret;session_token  (оставьте пустым, если не S3)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>e.g. master, NotepatraTest, tempdb</source>
        <translation>например: master, NotepatraTest, tempdb</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>127.0.0.1   (or SERVER\INSTANCE for named instances)</source>
        <translation>127.0.0.1   (или SERVER\INSTANCE для именованных экземпляров)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>sa   (leave empty for Windows Auth)</source>
        <translation>sa   (оставьте пустым для проверки подлинности Windows)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>DRIVER={ODBC Driver 18 for SQL Server};Encrypt=no   (add Trusted_Connection=yes for Windows Auth)</source>
        <translation>DRIVER={ODBC Driver 18 for SQL Server};Encrypt=no   (добавьте Trusted_Connection=yes для проверки подлинности Windows)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>e.g. postgres, myapp_dev</source>
        <translation>например: postgres, myapp_dev</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+8"/>
        <source>127.0.0.1</source>
        <translation>127.0.0.1</translation>
    </message>
    <message>
        <location line="-7"/>
        <source>postgres</source>
        <translation>напр. postgres</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Optional: sslmode=disable;connect_timeout=10  (use sslmode=require for production / managed PG)</source>
        <translation>Необязательно: sslmode=disable;connect_timeout=10  (используйте sslmode=require для рабочих / управляемых PG)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>e.g. mysql, myapp_dev</source>
        <translation>например: mysql, myapp_dev</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>root</source>
        <translation>напр. root</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Optional: SSL_CA=/path/to/ca.pem;MYSQL_OPT_CONNECT_TIMEOUT=10</source>
        <translation>Необязательно: SSL_CA=/path/to/ca.pem;MYSQL_OPT_CONNECT_TIMEOUT=10</translation>
    </message>
    <message>
        <location line="+57"/>
        <source>paste from MSSQL_SA_PASSWORD in docker/sql-server-local.yml</source>
        <translation>вставьте из MSSQL_SA_PASSWORD в docker/sql-server-local.yml</translation>
    </message>
    <message>
        <location line="+77"/>
        <source>&lt;b&gt;SQL Server / ODBC driver is missing.&lt;/b&gt;&lt;br&gt;&lt;b&gt;Linux (Debian/Ubuntu):&lt;/b&gt; install Qt&apos;s ODBC plugin &lt;i&gt;and&lt;/i&gt; Microsoft&apos;s ODBC driver:&lt;br&gt;&lt;code&gt;sudo apt-get install libqt5sql5-odbc unixodbc-dev&lt;/code&gt;&lt;br&gt;&lt;code&gt;curl https://packages.microsoft.com/keys/microsoft.asc | sudo gpg --dearmor -o /usr/share/keyrings/microsoft-prod.gpg&lt;/code&gt;&lt;br&gt;&lt;code&gt;sudo ACCEPT_EULA=Y apt-get install msodbcsql18&lt;/code&gt;&lt;br&gt;&lt;b&gt;macOS:&lt;/b&gt; &lt;code&gt;brew tap microsoft/mssql-release &amp;amp;&amp;amp; HOMEBREW_ACCEPT_EULA=Y brew install msodbcsql18 unixodbc&lt;/code&gt;&lt;br&gt;&lt;b&gt;Windows:&lt;/b&gt; already bundled with Qt — restart Notepatra.</source>
        <translation>&lt;b&gt;Отсутствует драйвер SQL Server / ODBC.&lt;/b&gt;&lt;br&gt;&lt;b&gt;Linux (Debian/Ubuntu):&lt;/b&gt; установите ODBC-плагин Qt &lt;i&gt;и&lt;/i&gt; ODBC-драйвер Microsoft:&lt;br&gt;&lt;code&gt;sudo apt-get install libqt5sql5-odbc unixodbc-dev&lt;/code&gt;&lt;br&gt;&lt;code&gt;curl https://packages.microsoft.com/keys/microsoft.asc | sudo gpg --dearmor -o /usr/share/keyrings/microsoft-prod.gpg&lt;/code&gt;&lt;br&gt;&lt;code&gt;sudo ACCEPT_EULA=Y apt-get install msodbcsql18&lt;/code&gt;&lt;br&gt;&lt;b&gt;macOS:&lt;/b&gt; &lt;code&gt;brew tap microsoft/mssql-release &amp;amp;&amp;amp; HOMEBREW_ACCEPT_EULA=Y brew install msodbcsql18 unixodbc&lt;/code&gt;&lt;br&gt;&lt;b&gt;Windows:&lt;/b&gt; уже входит в состав Qt — перезапустите Notepatra.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>&lt;b&gt;PostgreSQL driver is missing.&lt;/b&gt;&lt;br&gt;&lt;b&gt;Linux:&lt;/b&gt; &lt;code&gt;sudo apt-get install libqt5sql5-psql&lt;/code&gt;&lt;br&gt;&lt;b&gt;macOS:&lt;/b&gt; already bundled with &lt;code&gt;brew install qt@5&lt;/code&gt;&lt;br&gt;&lt;b&gt;Windows:&lt;/b&gt; already bundled with Qt — restart Notepatra.</source>
        <translation>&lt;b&gt;Отсутствует драйвер PostgreSQL.&lt;/b&gt;&lt;br&gt;&lt;b&gt;Linux:&lt;/b&gt; &lt;code&gt;sudo apt-get install libqt5sql5-psql&lt;/code&gt;&lt;br&gt;&lt;b&gt;macOS:&lt;/b&gt; уже входит в &lt;code&gt;brew install qt@5&lt;/code&gt;&lt;br&gt;&lt;b&gt;Windows:&lt;/b&gt; уже входит в состав Qt — перезапустите Notepatra.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&lt;b&gt;MySQL driver is missing.&lt;/b&gt;&lt;br&gt;&lt;b&gt;Linux:&lt;/b&gt; &lt;code&gt;sudo apt-get install libqt5sql5-mysql&lt;/code&gt;&lt;br&gt;&lt;b&gt;macOS:&lt;/b&gt; already bundled with &lt;code&gt;brew install qt@5&lt;/code&gt;&lt;br&gt;&lt;b&gt;Windows:&lt;/b&gt; already bundled with Qt — restart Notepatra.</source>
        <translation>&lt;b&gt;Отсутствует драйвер MySQL.&lt;/b&gt;&lt;br&gt;&lt;b&gt;Linux:&lt;/b&gt; &lt;code&gt;sudo apt-get install libqt5sql5-mysql&lt;/code&gt;&lt;br&gt;&lt;b&gt;macOS:&lt;/b&gt; уже входит в &lt;code&gt;brew install qt@5&lt;/code&gt;&lt;br&gt;&lt;b&gt;Windows:&lt;/b&gt; уже входит в состав Qt — перезапустите Notepatra.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&lt;b&gt;DuckDB isn&apos;t in this Lite build.&lt;/b&gt; Download the &lt;b&gt;Full&lt;/b&gt; release — Linux, macOS and Windows Full all bundle the DuckDB v1.1.3 engine next to the binary. (Developers can also build the Full flavor from source with &lt;code&gt;-DNOTEPATRA_FULL=ON&lt;/code&gt;.)</source>
        <translation>&lt;b&gt;DuckDB нет в этой сборке Lite.&lt;/b&gt; Скачайте выпуск &lt;b&gt;Full&lt;/b&gt; — во всех сборках Full для Linux, macOS и Windows движок DuckDB v1.1.3 поставляется рядом с исполняемым файлом. (Разработчики также могут собрать вариант Full из исходного кода с &lt;code&gt;-DNOTEPATRA_FULL=ON&lt;/code&gt;.)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;b&gt;%1 plugin is not available on this system.&lt;/b&gt;</source>
        <translation>&lt;b&gt;Плагин %1 недоступен в этой системе.&lt;/b&gt;</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>&lt;b&gt;Tip:&lt;/b&gt; for a local SQL Server, run &lt;code&gt;bash scripts/sql-server-local-setup.sh&lt;/code&gt; to spin up a Docker container + seed a sample DB. Named instances (&lt;code&gt;SERVER\SQLEXPRESS&lt;/code&gt;) use the SQL Browser service — leave Port at &lt;i&gt;default&lt;/i&gt;. Windows Auth: clear Username + add &lt;code&gt;Trusted_Connection=yes&lt;/code&gt; in Options.</source>
        <translation>&lt;b&gt;Совет:&lt;/b&gt; для локального SQL Server выполните &lt;code&gt;bash scripts/sql-server-local-setup.sh&lt;/code&gt;, чтобы запустить контейнер Docker и заполнить пример базы данных. Именованные экземпляры (&lt;code&gt;SERVER\SQLEXPRESS&lt;/code&gt;) используют службу SQL Browser — оставьте в поле «Порт» значение &lt;i&gt;по умолчанию&lt;/i&gt;. Проверка подлинности Windows: очистите «Имя пользователя» и добавьте &lt;code&gt;Trusted_Connection=yes&lt;/code&gt; в «Параметры».</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>&lt;b&gt;Tip:&lt;/b&gt; for managed Postgres (RDS, Cloud SQL, Neon), add &lt;code&gt;sslmode=require&lt;/code&gt; in Options. For Unix-socket connections, leave Host empty and put the socket dir in Options as &lt;code&gt;host=/var/run/postgresql&lt;/code&gt;.</source>
        <translation>&lt;b&gt;Совет:&lt;/b&gt; для управляемого Postgres (RDS, Cloud SQL, Neon) добавьте &lt;code&gt;sslmode=require&lt;/code&gt; в «Параметры». Для подключения через Unix-сокет оставьте «Хост» пустым и укажите папку сокета в «Параметрах» как &lt;code&gt;host=/var/run/postgresql&lt;/code&gt;.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&lt;b&gt;Tip:&lt;/b&gt; for TLS-required servers (RDS, PlanetScale), add &lt;code&gt;SSL_CA=/path/to/ca.pem&lt;/code&gt; in Options. For Unix sockets, set Host to an empty string and add &lt;code&gt;UNIX_SOCKET=/var/run/mysqld/mysqld.sock&lt;/code&gt; in Options.</source>
        <translation>&lt;b&gt;Совет:&lt;/b&gt; для серверов, требующих TLS (RDS, PlanetScale), добавьте &lt;code&gt;SSL_CA=/path/to/ca.pem&lt;/code&gt; в «Параметры». Для Unix-сокетов задайте пустую строку в поле «Хост» и добавьте &lt;code&gt;UNIX_SOCKET=/var/run/mysqld/mysqld.sock&lt;/code&gt; в «Параметры».</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&lt;b&gt;Tip:&lt;/b&gt; SQLite is file-based — no host / port / credentials. Use &lt;b&gt;Browse…&lt;/b&gt; to pick the .db file. The file is created if it doesn&apos;t exist on first connect.</source>
        <translation>&lt;b&gt;Совет:&lt;/b&gt; SQLite хранит данные в файле — без хоста, порта и учётных данных. Нажмите &lt;b&gt;Обзор…&lt;/b&gt;, чтобы выбрать файл .db. Если файла нет, он будет создан при первом подключении.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;b&gt;Tip:&lt;/b&gt; the Database field accepts &lt;code&gt;:memory:&lt;/code&gt;, a .duckdb file, or a path to CSV / Parquet / JSON / S3 — DuckDB reads them all directly. For S3 sources, fill Options with &lt;code&gt;region;access_key_id;secret;session_token&lt;/code&gt;.</source>
        <translation>&lt;b&gt;Совет:&lt;/b&gt; поле «База данных» принимает &lt;code&gt;:memory:&lt;/code&gt;, файл .duckdb или путь к CSV / Parquet / JSON / S3 — DuckDB читает их все напрямую. Для источников S3 заполните «Параметры» строкой &lt;code&gt;region;access_key_id;secret;session_token&lt;/code&gt;.</translation>
    </message>
</context>
<context>
    <name>DbTreeDialog</name>
    <message>
        <location filename="../src/dbtree.cpp" line="+282"/>
        <source>Database Browser</source>
        <translation>Обозреватель баз данных</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Browse your saved database connections. Click a connection to load its tables (lazy — only fetched on click). Right-click a table for schema export, sampling, or quick queries.</source>
        <translation>Просмотр сохранённых подключений к базам данных. Щёлкните подключение, чтобы загрузить его таблицы (отложенно — только по щелчку). Щёлкните таблицу правой кнопкой, чтобы экспортировать схему, получить выборку или выполнить быстрые запросы.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Connection:</source>
        <translation>Подключение:</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>(no connections saved)</source>
        <translation>(нет сохранённых подключений)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>↻ Refresh</source>
        <translation>↻ Обновить</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Re-introspect the selected connection</source>
        <translation>Заново прочитать структуру выбранного подключения</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Filter:</source>
        <translation>Фильтр:</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>type to filter tables / columns</source>
        <translation>введите текст для фильтра таблиц / столбцов</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Object</source>
        <translation>Объект</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Type</source>
        <translation>Тип</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Detail</source>
        <translation>Подробности</translation>
    </message>
    <message>
        <source>No DB connections saved. Add one in Tools → Database Connections.</source>
        <translation type="vanished">Нет сохранённых подключений к БД. Добавьте подключение в «Инструменты → Подключения к базам данных».</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>Click a connection to load its schema.</source>
        <translation>Щёлкните подключение, чтобы загрузить его схему.</translation>
    </message>
    <message>
        <location line="+12"/>
        <location line="+36"/>
        <source>(click to load)</source>
        <translation>(щёлкните для загрузки)</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>✗ Connection &apos;%1&apos; not found</source>
        <translation>✗ Подключение «%1» не найдено</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Loading schema for %1 …</source>
        <translation>Загрузка схемы для %1 …</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>✗ %1</source>
        <translation>✗ %1</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>(default)</source>
        <comment>database schema</comment>
        <translation>(по умолчанию)</translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n tables</source>
        <translation>
            <numerusform>%n таблица</numerusform>
            <numerusform>%n таблицы</numerusform>
            <numerusform>%n таблиц</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>%n cols</source>
        <translation>
            <numerusform>%n столбец</numerusform>
            <numerusform>%n столбца</numerusform>
            <numerusform>%n столбцов</numerusform>
        </translation>
    </message>
    <message>
        <location line="-28"/>
        <source>✗ %1: %2</source>
        <translation>✗ %1: %2</translation>
    </message>
    <message>
        <location line="-86"/>
        <source>No DB connections saved. Add one with Manage Connections… in the AI panel&apos;s Data row.</source>
        <translation>Нет сохранённых подключений к БД. Добавьте подключение кнопкой «Управление подключениями…» в строке «Данные» панели ИИ.</translation>
    </message>
    <message>
        <location line="+92"/>
        <source>(no tables)</source>
        <translation>(нет таблиц)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 connected — 0 tables</source>
        <translation>%1: подключено, таблиц: 0</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>%1 connected — %2 tables across %3 schemas</source>
        <translation>%1: подключено — таблиц: %2, схем: %3</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Send schema to AI</source>
        <translation>Отправить схему в ИИ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sample 10 rows (clipboard)</source>
        <translation>Выборка 10 строк (буфер обмена)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy SELECT * (clipboard)</source>
        <translation>Копировать SELECT * (буфер обмена)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✓ Schema for %1 pinned for next AI prompt</source>
        <translation>✓ Схема %1 закреплена для следующего запроса к ИИ</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>✓ SELECT … LIMIT 10 copied to clipboard</source>
        <translation>✓ SELECT … LIMIT 10 скопирован в буфер обмена</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>✓ SELECT * copied to clipboard</source>
        <translation>✓ SELECT * скопирован в буфер обмена</translation>
    </message>
</context>
<context>
    <name>DiagramAiDialog</name>
    <message>
        <location filename="../src/diagram/diagram_ai_dialog.cpp" line="+66"/>
        <source>Generate diagram with AI</source>
        <translation>Создать диаграмму с помощью ИИ</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Model:</source>
        <translation>Модель:</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Describe the diagram you want:</source>
        <translation>Опишите нужную диаграмму:</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>e.g. A user-login flow: enter credentials, validate, go to the dashboard on success or show an error and retry. Users are stored in a database.</source>
        <translation>например: процесс входа пользователя: ввод учётных данных, проверка, переход на панель управления при успехе или показ ошибки и повтор. Пользователи хранятся в базе данных.</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+47"/>
        <source>Generate</source>
        <translation>Создать</translation>
    </message>
    <message>
        <location line="-40"/>
        <source>Review — edit freely before inserting:</source>
        <translation>Проверка — отредактируйте при необходимости перед вставкой:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Generated .npd appears here for review.</source>
        <translation>Созданный .npd появится здесь для проверки.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Insert</source>
        <translation>Вставить</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Generating…</source>
        <translation>Создание…</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Type a description first.</source>
        <translation>Сначала введите описание.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Generating with the local model…</source>
        <translation>Создание с помощью локальной модели…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Generating with %1…</source>
        <translation>Создание с помощью %1…</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Review the .npd above, then Insert (or Generate again).</source>
        <translation>Проверьте .npd выше, затем нажмите «Вставить» (или «Создать» ещё раз).</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Generation failed: %1</source>
        <translation>Ошибка создания: %1</translation>
    </message>
</context>
<context>
    <name>DiagramEditor</name>
    <message>
        <location filename="../src/diagram/diagram_editor.cpp" line="+49"/>
        <source>New</source>
        <comment>menu button: new diagram from a template</comment>
        <translation>Создать</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Start a new diagram from a template</source>
        <translation>Создать диаграмму по шаблону</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Flow chart</source>
        <translation>Блок-схема</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>ER diagram</source>
        <translation>ER-диаграмма</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>System design</source>
        <translation>Архитектура системы</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Open</source>
        <comment>verb: open a diagram file</comment>
        <translation>Открыть</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Open a .npd diagram file</source>
        <translation>Открыть файл диаграммы .npd</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Save</source>
        <translation>Сохранить</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Save the .npd source</source>
        <translation>Сохранить исходный текст .npd</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>AI Generate</source>
        <translation>ИИ-генерация</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Describe a diagram in words; review the generated .npd before inserting</source>
        <translation>Опишите диаграмму словами; проверьте созданный .npd перед вставкой</translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+222"/>
        <source>Import Mermaid</source>
        <translation>Импорт Mermaid</translation>
    </message>
    <message>
        <location line="-220"/>
        <source>Paste a Mermaid flowchart and convert it to .npd</source>
        <translation>Вставьте блок-схему Mermaid и преобразуйте её в .npd</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Export</source>
        <translation>Экспорт</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Export the rendered diagram</source>
        <translation>Экспортировать готовую диаграмму</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Fit</source>
        <comment>button: fit the diagram to the view</comment>
        <translation>Вписать</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Fit the diagram to the view</source>
        <translation>Вписать диаграмму в область просмотра</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Help</source>
        <translation>Справка</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>How to create a diagram + .npd syntax (shapes, icons, arrows)</source>
        <translation>Как создать диаграмму + синтаксис .npd (фигуры, значки, стрелки)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>New diagram</source>
        <translation>Новая диаграмма</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Write .npd here — or pick New ▾ for a template.

node a (Start)
node b [Process]
a -&gt; b : go</source>
        <extracomment>The lines after the blank line are .npd source code: keep them unchanged.</extracomment>
        <translation>Пишите .npd здесь — или выберите «Создать ▾» для шаблона.

node a (Start)
node b [Process]
a -&gt; b : go</translation>
    </message>
    <message>
        <location line="+73"/>
        <source>%1 · %2 · parsed clean</source>
        <extracomment>%1 = &quot;N node(s)&quot;, %2 = &quot;N edge(s)&quot;</extracomment>
        <translation>%1 · %2 · разобрано без ошибок</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n node(s)</source>
        <translation>
            <numerusform>%n узел</numerusform>
            <numerusform>%n узла</numerusform>
            <numerusform>%n узлов</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n edge(s)</source>
        <translation>
            <numerusform>%n связь</numerusform>
            <numerusform>%n связи</numerusform>
            <numerusform>%n связей</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+4"/>
        <source>%1 · (%n node(s))</source>
        <extracomment>%1 is a .npd parse error (English; it is shared with the AI and MCP tools).</extracomment>
        <translation>
            <numerusform>%1 · (%n узел)</numerusform>
            <numerusform>%1 · (%n узла)</numerusform>
            <numerusform>%1 · (%n узлов)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+17"/>
        <location line="+4"/>
        <source>Open diagram</source>
        <translation>Открыть диаграмму</translation>
    </message>
    <message>
        <location line="-4"/>
        <source>Notepatra diagram (*.npd);;All files (*)</source>
        <translation>Диаграмма Notepatra (*.npd);;Все файлы (*)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Could not read:
%1</source>
        <translation>Не удалось прочитать:
%1</translation>
    </message>
    <message>
        <location line="+12"/>
        <location line="+18"/>
        <source>Save diagram</source>
        <translation>Сохранить диаграмму</translation>
    </message>
    <message>
        <location line="-17"/>
        <source>Notepatra diagram (*.npd)</source>
        <translation>Диаграмма Notepatra (*.npd)</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Could not write:
%1</source>
        <translation>Не удалось записать:
%1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Could not write:
%1

%2</source>
        <translation>Не удалось записать:
%1

%2</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Export diagram</source>
        <translation>Экспорт диаграммы</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 (*.%2);;All files (*)</source>
        <extracomment>File-dialog filter; %1 is a format name such as PNG, %2 its extension.</extracomment>
        <translation>%1 (*.%2);;Все файлы (*)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Exported %1</source>
        <translation>Экспортировано: %1</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Paste a Mermaid flowchart, then Import:</source>
        <translation>Вставьте блок-схему Mermaid и нажмите «Импорт»:</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Import</source>
        <translation>Импорт</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Nothing to import.</source>
        <translation>Нечего импортировать.</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Diagrams — how to create one</source>
        <translation>Диаграммы — как создать</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>
&lt;h2&gt;Three ways to create a diagram&lt;/h2&gt;
&lt;ol&gt;
&lt;li&gt;&lt;b&gt;AI Generate&lt;/b&gt; — click it, describe what you want in plain English
    (&quot;a login flow with validation; users in a database&quot;), review the generated
    diagram, then Insert. &lt;i&gt;No syntax to learn.&lt;/i&gt;&lt;/li&gt;
&lt;li&gt;&lt;b&gt;New&lt;/b&gt; — start from a Flow, ER, or System template and tweak it.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Write .npd&lt;/b&gt; in the left pane — the canvas on the right updates as you type.
    (Or &lt;b&gt;Import Mermaid&lt;/b&gt; if you already have a Mermaid flowchart.)&lt;/li&gt;
&lt;/ol&gt;

&lt;h3&gt;Shapes — the outline around a node&lt;/h3&gt;
&lt;pre&gt;node a (Start)          pill   — start / end
node b [Process]        box    — default
node c {Valid?}         diamond — decision
node d ([Users])        cylinder — database&lt;/pre&gt;

&lt;h3&gt;Icons — rich glyphs&lt;/h3&gt;
&lt;pre&gt;icon db :database &quot;Users DB&quot;&lt;/pre&gt;
&lt;p&gt;Icon names: &lt;code&gt;database, server, user, patient, hospital, document,
cloud, gear, table, process, decision, chart&lt;/code&gt;.&lt;/p&gt;

&lt;h3&gt;Arrows &amp;amp; connections&lt;/h3&gt;
&lt;pre&gt;a -&amp;gt; b                  arrow a to b
a -&amp;gt; b : yes            arrow with a label (space before the colon)
a &amp;lt;-&amp;gt; b : sync          bidirectional (label optional)
a -.-&amp;gt; b                dashed — async / optional / best-effort
a &amp;lt;.-&amp;gt; b                dashed both ways
a -&amp;gt; b -&amp;gt; c : ok        chain — a to b, then b to c; label rides the last hop&lt;/pre&gt;
&lt;p&gt;Colours go on &lt;b&gt;node&lt;/b&gt; lines (see below), not on connection lines.&lt;/p&gt;

&lt;h3&gt;Keep shapes clean — detail on hover&lt;/h3&gt;
&lt;pre&gt;node dash [Dashboard] :: &quot;Loads the saved session and open tabs&quot;&lt;/pre&gt;
&lt;p&gt;Short text stays in the shape; the full text shows when you hover the node.&lt;/p&gt;

&lt;h3&gt;Colour individual symbols (optional)&lt;/h3&gt;
&lt;pre&gt;node start (Start) green
node proc  [Process] #1565c0
node check {Valid?} orange
node err   [Error] red&lt;/pre&gt;
&lt;p&gt;Add a colour &lt;b&gt;after the shape&lt;/b&gt; — a &lt;code&gt;#hex&lt;/code&gt; value (&lt;code&gt;#1565c0&lt;/code&gt;)
or a common name (green, blue, orange, red, teal, purple…). On a &lt;b&gt;light&lt;/b&gt; palette
(paper, slate) the node is &lt;b&gt;tinted&lt;/b&gt;: a soft wash of the colour, a full-strength
border and the normal dark text. On a &lt;b&gt;dark&lt;/b&gt; palette the node is filled solid with
auto-contrast text. Either way it stays readable. Nodes with no colour keep the
diagram &lt;b&gt;palette&lt;/b&gt;, so leaving them all uncoloured gives the clean monochrome look.&lt;/p&gt;
&lt;p&gt;Colour works on &lt;b&gt;every node type and every diagram&lt;/b&gt; — boxes, pills, decisions,
database cylinders (&lt;code&gt;node t ([Table]) green&lt;/code&gt;) and icons
(&lt;code&gt;icon db :database &quot;DB&quot; #1565c0&lt;/code&gt;) in flow, ER &lt;em&gt;and&lt;/em&gt; system diagrams alike.
The colour goes after the shape and before any &lt;code&gt;::&lt;/code&gt; hover.&lt;/p&gt;

&lt;h3&gt;Group, annotate, explain&lt;/h3&gt;
&lt;pre&gt;group &quot;Edge tier&quot; : cdn api      draws a labelled container behind those nodes
note api &quot;Rate-limited to 100 rps&quot;   a small card pinned beside the node
legend dashed &quot;async&quot;            legend row — a dashed-line swatch
legend #cc785c &quot;hot path&quot;        legend row — a colour swatch&lt;/pre&gt;
&lt;p&gt;Every id in a &lt;code&gt;group&lt;/code&gt; must be a real node, and a node can be in
&lt;b&gt;one&lt;/b&gt; group only. The legend box appears only when you write at least one
&lt;code&gt;legend&lt;/code&gt; line.&lt;/p&gt;

&lt;h3&gt;Title, direction, palette, caption&lt;/h3&gt;
&lt;pre&gt;diagram flow            flow | er | system
title &quot;User Login&quot;
direction LR            TB (top-down, default) | LR (left-to-right)
palette auto            auto | paper | slate | clay | ocean | forest | mono | default
textbox &quot;A caption shown under the diagram.&quot;&lt;/pre&gt;
&lt;p&gt;&lt;b&gt;auto&lt;/b&gt; (the default when you write no palette line) follows the app theme:
the light &lt;b&gt;paper&lt;/b&gt; palette in a light theme, the dark &lt;b&gt;default&lt;/b&gt; one in a
dark theme. &lt;b&gt;paper&lt;/b&gt; and &lt;b&gt;slate&lt;/b&gt; are light; the rest are dark.&lt;/p&gt;

&lt;h3&gt;Canvas &amp;amp; export&lt;/h3&gt;
&lt;p&gt;Drag to pan, scroll to zoom, double-click to fit. Export the rendered diagram
with the &lt;b&gt;Export&lt;/b&gt; button — &lt;b&gt;PNG, JPEG and PDF&lt;/b&gt; on every build, plus
&lt;b&gt;SVG, HTML and WebP&lt;/b&gt; where your Qt has the Svg module / WebP image plugin.
The menu only lists formats this build can actually write.&lt;/p&gt;

&lt;h3&gt;A complete example&lt;/h3&gt;
&lt;pre&gt;diagram flow
title &quot;User Login&quot;
palette auto
node start (Start) green
node check {Valid?} orange
node dash [Dashboard] #1565c0 :: &quot;Loads saved session + tabs&quot;
icon db :database &quot;Users&quot;
start -&amp;gt; check
check -&amp;gt; dash : yes
check -&amp;gt; start : no
dash -&amp;gt; db&lt;/pre&gt;
</source>
        <extracomment>Rich-text help page: translate the prose; keep the HTML tags and the .npd source lines inside &lt;pre&gt; and &lt;code&gt; unchanged.</extracomment>
        <translation>
&lt;h2&gt;Три способа создать диаграмму&lt;/h2&gt;
&lt;ol&gt;
&lt;li&gt;&lt;b&gt;ИИ-генерация&lt;/b&gt; — нажмите кнопку, опишите обычными словами, что вам нужно
    («процесс входа с проверкой; пользователи в базе данных»), проверьте созданную
    диаграмму и нажмите «Вставить». &lt;i&gt;Учить синтаксис не нужно.&lt;/i&gt;&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Создать&lt;/b&gt; — начните с шаблона блок-схемы, ER-диаграммы или архитектуры системы и доработайте его.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Пишите .npd&lt;/b&gt; в левой панели — холст справа обновляется по мере ввода.
    (Или &lt;b&gt;Импорт Mermaid&lt;/b&gt;, если у вас уже есть блок-схема Mermaid.)&lt;/li&gt;
&lt;/ol&gt;

&lt;h3&gt;Фигуры — контур вокруг узла&lt;/h3&gt;
&lt;pre&gt;node a (Start)          овал    — начало / конец
node b [Process]        прямоугольник — по умолчанию
node c {Valid?}         ромб    — решение
node d ([Users])        цилиндр — база данных&lt;/pre&gt;

&lt;h3&gt;Значки — выразительные символы&lt;/h3&gt;
&lt;pre&gt;icon db :database &quot;Users DB&quot;&lt;/pre&gt;
&lt;p&gt;Имена значков: &lt;code&gt;database, server, user, patient, hospital, document,
cloud, gear, table, process, decision, chart&lt;/code&gt;.&lt;/p&gt;

&lt;h3&gt;Стрелки и связи&lt;/h3&gt;
&lt;pre&gt;a -&amp;gt; b                  стрелка от a к b
a -&amp;gt; b : yes            стрелка с подписью (пробел перед двоеточием)
a &amp;lt;-&amp;gt; b : sync          двунаправленная (подпись необязательна)
a -.-&amp;gt; b                пунктир — асинхронно / необязательно / по возможности
a &amp;lt;.-&amp;gt; b                пунктир в обе стороны
a -&amp;gt; b -&amp;gt; c : ok        цепочка — от a к b, затем от b к c; подпись у последнего звена&lt;/pre&gt;
&lt;p&gt;Цвета задаются в строках &lt;b&gt;node&lt;/b&gt; (см. ниже), а не в строках связей.&lt;/p&gt;

&lt;h3&gt;Фигуры без лишнего текста — подробности при наведении&lt;/h3&gt;
&lt;pre&gt;node dash [Dashboard] :: &quot;Loads the saved session and open tabs&quot;&lt;/pre&gt;
&lt;p&gt;Короткий текст остаётся в фигуре; полный текст появляется при наведении на узел.&lt;/p&gt;

&lt;h3&gt;Цвет отдельных узлов (необязательно)&lt;/h3&gt;
&lt;pre&gt;node start (Start) green
node proc  [Process] #1565c0
node check {Valid?} orange
node err   [Error] red&lt;/pre&gt;
&lt;p&gt;Укажите цвет &lt;b&gt;после фигуры&lt;/b&gt; — значение &lt;code&gt;#hex&lt;/code&gt; (&lt;code&gt;#1565c0&lt;/code&gt;)
или распространённое название (green, blue, orange, red, teal, purple…). В &lt;b&gt;светлой&lt;/b&gt; палитре
(paper, slate) узел &lt;b&gt;тонируется&lt;/b&gt;: мягкая заливка цветом, граница полной насыщенности
и обычный тёмный текст. В &lt;b&gt;тёмной&lt;/b&gt; палитре узел заливается сплошным цветом
с автоматически контрастным текстом. В обоих случаях он остаётся читаемым. Узлы без цвета сохраняют
&lt;b&gt;палитру&lt;/b&gt; диаграммы, поэтому если не раскрашивать ни один, получится чистый монохромный вид.&lt;/p&gt;
&lt;p&gt;Цвет работает для &lt;b&gt;любого типа узла и любой диаграммы&lt;/b&gt; — прямоугольников, овалов, ромбов,
цилиндров баз данных (&lt;code&gt;node t ([Table]) green&lt;/code&gt;) и значков
(&lt;code&gt;icon db :database &quot;DB&quot; #1565c0&lt;/code&gt;) — как в блок-схемах, так и в ER-диаграммах &lt;em&gt;и&lt;/em&gt; схемах архитектуры.
Цвет ставится после фигуры и перед подсказкой &lt;code&gt;::&lt;/code&gt;.&lt;/p&gt;

&lt;h3&gt;Группы, примечания, пояснения&lt;/h3&gt;
&lt;pre&gt;group &quot;Edge tier&quot; : cdn api      рисует подписанный контейнер за этими узлами
note api &quot;Rate-limited to 100 rps&quot;   небольшая карточка рядом с узлом
legend dashed &quot;async&quot;            строка легенды — образец пунктирной линии
legend #cc785c &quot;hot path&quot;        строка легенды — образец цвета&lt;/pre&gt;
&lt;p&gt;Каждый id в &lt;code&gt;group&lt;/code&gt; должен быть существующим узлом, а узел может входить
только в &lt;b&gt;одну&lt;/b&gt; группу. Блок легенды появляется, только если есть хотя бы одна
строка &lt;code&gt;legend&lt;/code&gt;.&lt;/p&gt;

&lt;h3&gt;Заголовок, направление, палитра, подпись&lt;/h3&gt;
&lt;pre&gt;diagram flow            flow | er | system
title &quot;User Login&quot;
direction LR            TB (сверху вниз, по умолчанию) | LR (слева направо)
palette auto            auto | paper | slate | clay | ocean | forest | mono | default
textbox &quot;A caption shown under the diagram.&quot;&lt;/pre&gt;
&lt;p&gt;&lt;b&gt;auto&lt;/b&gt; (по умолчанию, если строки palette нет) следует теме приложения:
светлая палитра &lt;b&gt;paper&lt;/b&gt; в светлой теме, тёмная &lt;b&gt;default&lt;/b&gt; —
в тёмной. &lt;b&gt;paper&lt;/b&gt; и &lt;b&gt;slate&lt;/b&gt; светлые; остальные тёмные.&lt;/p&gt;

&lt;h3&gt;Холст и экспорт&lt;/h3&gt;
&lt;p&gt;Перетаскивайте для прокрутки, колёсиком меняйте масштаб, двойной щелчок — вписать. Экспортируйте готовую диаграмму
кнопкой &lt;b&gt;Экспорт&lt;/b&gt; — &lt;b&gt;PNG, JPEG и PDF&lt;/b&gt; в любой сборке, а также
&lt;b&gt;SVG, HTML и WebP&lt;/b&gt;, если в вашем Qt есть модуль Svg / плагин изображений WebP.
В меню перечислены только форматы, которые эта сборка действительно может записать.&lt;/p&gt;

&lt;h3&gt;Полный пример&lt;/h3&gt;
&lt;pre&gt;diagram flow
title &quot;User Login&quot;
palette auto
node start (Start) green
node check {Valid?} orange
node dash [Dashboard] #1565c0 :: &quot;Loads saved session + tabs&quot;
icon db :database &quot;Users&quot;
start -&amp;gt; check
check -&amp;gt; dash : yes
check -&amp;gt; start : no
dash -&amp;gt; db&lt;/pre&gt;
</translation>
    </message>
</context>
<context>
    <name>DiagramView</name>
    <message>
        <location filename="../src/diagram/diagram_view.cpp" line="+83"/>
        <source>Diagram preview — type .npd on the left</source>
        <translation>Предпросмотр диаграммы — введите .npd слева</translation>
    </message>
</context>
<context>
    <name>DuckDb</name>
    <message>
        <location filename="../src/ai_tools.cpp" line="+2032"/>
        <source>an approved change from the AI assistant</source>
        <translation>одобренное изменение от ИИ-помощника</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>a query from the AI assistant</source>
        <translation>запрос от ИИ-помощника</translation>
    </message>
    <message>
        <location filename="../src/dbconnections.cpp" line="-894"/>
        <source>a table listing</source>
        <translation>получение списка таблиц</translation>
    </message>
    <message>
        <location filename="../src/dbtree.cpp" line="-343"/>
        <source>the database tree</source>
        <translation>обозреватель баз данных</translation>
    </message>
    <message>
        <location filename="../src/duckdb_client.cpp" line="+97"/>
        <source>DuckDB, which %1 is using to run statements with writes allowed</source>
        <translation>DuckDB, который %1 использует для выполнения инструкций с разрешённой записью</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>DuckDB, which %1 is using</source>
        <translation>DuckDB, который использует %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>DuckDB, which %1 is waiting to use for statements with writes allowed</source>
        <translation>DuckDB, который %1 ожидает для выполнения инструкций с разрешённой записью</translation>
    </message>
    <message>
        <location line="+26"/>
        <location line="+144"/>
        <location line="+149"/>
        <source>another query</source>
        <translation>другой запрос</translation>
    </message>
    <message>
        <location line="-158"/>
        <source>the database file, which %1 is using</source>
        <translation>файл базы данных, который использует %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>the database file, which %1 is waiting to write to</source>
        <translation>файл базы данных, запись в который ожидает %1</translation>
    </message>
    <message>
        <location filename="../src/mcp_host_control.cpp" line="+755"/>
        <location line="+81"/>
        <location line="+36"/>
        <location line="+36"/>
        <location line="+224"/>
        <source>a query from an MCP client</source>
        <translation>запрос от MCP-клиента</translation>
    </message>
    <message>
        <location line="-1"/>
        <source>a change approved for an MCP client</source>
        <translation>изменение, одобренное для MCP-клиента</translation>
    </message>
    <message>
        <location filename="../src/sql_notebook.cpp" line="+587"/>
        <source>the SQL notebook</source>
        <translation>SQL-блокнот</translation>
    </message>
</context>
<context>
    <name>EditPlanList</name>
    <message>
        <location filename="../src/edit_plan.cpp" line="+375"/>
        <source>Apply All</source>
        <translation>Применить все</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Write every file in the plan to disk</source>
        <translation>Записать на диск все файлы плана</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Apply Selected</source>
        <translation>Применить выбранные</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Write only checked files</source>
        <translation>Записать только отмеченные файлы</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Reject All</source>
        <translation>Отклонить все</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Discard the plan without writing any files</source>
        <translation>Отменить план, не записывая файлы</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>↶ Undo apply</source>
        <translation>↶ Отменить применение</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Restore the files from the last Apply to their previous content</source>
        <translation>Вернуть файлам из последнего применения прежнее содержимое</translation>
    </message>
</context>
<context>
    <name>EditPlanRow</name>
    <message>
        <location line="-190"/>
        <source>Include in Apply Selected</source>
        <translation>Включить в «Применить выбранные»</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>✓ applied</source>
        <translation>✓ применено</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Diff</source>
        <translation>Различия</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show before/after preview</source>
        <translation>Показать сравнение «до/после»</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Remove this edit from the plan</source>
        <translation>Убрать эту правку из плана</translation>
    </message>
</context>
<context>
    <name>Editor</name>
    <message>
        <location filename="../src/editor.cpp" line="+338"/>
        <source>%1 px, %2 px</source>
        <extracomment>Crosshair readout: %1 = x, %2 = y position in pixels</extracomment>
        <translation>%1 пкс, %2 пкс</translation>
    </message>
    <message numerus="yes">
        <location line="+530"/>
        <source>%1 cannot store %n character(s) in this document, starting on line %2: %3. Saving in %1 would replace them with &apos;?&apos;. Keep the file in UTF-8 instead (Encoding &gt; Convert to &gt; UTF-8).</source>
        <extracomment>%1 = encoding name, %2 = line number, %3 = the characters with their code points.</extracomment>
        <translation>
            <numerusform>%1 не может сохранить %n символ этого документа, начиная со строки %2: %3. При сохранении в %1 такие символы будут заменены на «?». Оставьте файл в UTF-8 (Кодировки &gt; Преобразовать в &gt; UTF-8).</numerusform>
            <numerusform>%1 не может сохранить %n символа этого документа, начиная со строки %2: %3. При сохранении в %1 такие символы будут заменены на «?». Оставьте файл в UTF-8 (Кодировки &gt; Преобразовать в &gt; UTF-8).</numerusform>
            <numerusform>%1 не может сохранить %n символов этого документа, начиная со строки %2: %3. При сохранении в %1 такие символы будут заменены на «?». Оставьте файл в UTF-8 (Кодировки &gt; Преобразовать в &gt; UTF-8).</numerusform>
        </translation>
    </message>
    <message>
        <location line="+888"/>
        <source>Select a hex code such as 1F525, or one character.</source>
        <translation>Выделите шестнадцатеричный код, например 1F525, или один символ.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Type a hex code such as 1F525 before the caret first.</source>
        <translation>Сначала введите перед курсором шестнадцатеричный код, например 1F525.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 is a surrogate code point, not a character.</source>
        <translation>%1 — суррогатная кодовая точка, а не символ.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 is a noncharacter and cannot be inserted.</source>
        <translation>%1 — несимвол Unicode, его нельзя вставить.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>U+0000 (NUL) cannot be inserted.</source>
        <translation>U+0000 (NUL) нельзя вставить.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 is a control character and is not inserted this way.</source>
        <translation>%1 — управляющий символ; таким способом он не вставляется.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Unicode ends at U+10FFFF.</source>
        <translation>Unicode заканчивается на U+10FFFF.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 is not an assigned character.</source>
        <translation>%1 — неназначенная кодовая точка.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>The document is read-only.</source>
        <translation>Документ доступен только для чтения.</translation>
    </message>
    <message>
        <location line="+533"/>
        <source>&quot;%1&quot; was not opened: %2 GB exceeds your %3 GB memory limit. Raise it in Preferences → Editing → Large files, then open the file again.</source>
        <translation>«%1» не открыт: %2 ГБ превышает ваш лимит памяти %3 ГБ. Увеличьте его в разделе «Параметры → Правка → Большие файлы» и откройте файл снова.</translation>
    </message>
    <message>
        <location line="+8"/>
        <location line="+22"/>
        <source>Large file</source>
        <translation>Большой файл</translation>
    </message>
    <message>
        <location line="-21"/>
        <source>&quot;%1&quot; is %2 GB, larger than your %3 GB memory limit.

Notepatra can open it, but loading needs roughly that much free RAM and may be slow or fail on a low-memory system. You can raise the limit in Preferences → Editing → Large files.

Open it anyway?</source>
        <translation>«%1» имеет размер %2 ГБ — больше вашего лимита памяти %3 ГБ.

Notepatra может его открыть, но для загрузки нужно примерно столько же свободной оперативной памяти, и в системе с малым объёмом памяти это может быть медленно или завершиться ошибкой. Лимит можно увеличить в разделе «Параметры → Правка → Большие файлы».

Всё равно открыть?</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>&quot;%1&quot;: %2</source>
        <translation>«%1»: %2</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Error</source>
        <translation>Ошибка</translation>
    </message>
    <message>
        <location line="+669"/>
        <source>Unknown encoding</source>
        <translation>Неизвестная кодировка</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not find a codec for %1. Falling back to UTF-8.</source>
        <translation>Не найден кодек для %1. Используется UTF-8.</translation>
    </message>
    <message>
        <location line="+198"/>
        <source>Pixel rulers</source>
        <translation>Пиксельные линейки</translation>
    </message>
    <message>
        <location line="+614"/>
        <source>&amp;Undo</source>
        <translation>&amp;Отменить</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&amp;Redo</source>
        <translation>&amp;Повторить</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Cu&amp;t</source>
        <translation>&amp;Вырезать</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&amp;Copy</source>
        <translation>&amp;Копировать</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&amp;Paste</source>
        <translation>Вст&amp;авить</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Emoji &amp;&amp; &amp;Symbols...</source>
        <translation>&amp;Эмодзи &amp;&amp; символы...</translation>
    </message>
    <message>
        <source>&amp;Emoji &amp;&amp; Symbols...</source>
        <translation type="vanished">&amp;Эмодзи &amp;&amp; символы...</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Select &amp;All</source>
        <translation>Выделить вс&amp;ё</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Toggle &amp;Line Comment  (no syntax for %1)</source>
        <translation>Переключить &amp;строчный комментарий  (нет синтаксиса для %1)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle &amp;Line Comment  (%1)</source>
        <translation>Переключить &amp;строчный комментарий  (%1)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Toggle &amp;Block Comment  (no syntax for %1)</source>
        <translation>Переключить &amp;блочный комментарий  (нет синтаксиса для %1)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle &amp;Block Comment  (%1 %2)</source>
        <translation>Переключить &amp;блочный комментарий  (%1 %2)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Comm&amp;ent Line</source>
        <translation>&amp;Закомментировать строку</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>U&amp;ncomment Line</source>
        <translation>&amp;Раскомментировать строку</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Uncomment Bl&amp;ock</source>
        <translation>Раско&amp;мментировать блок</translation>
    </message>
    <message>
        <source>&amp;Comment Line</source>
        <translation type="vanished">&amp;Закомментировать строку</translation>
    </message>
    <message>
        <source>&amp;Uncomment Line</source>
        <translation type="vanished">&amp;Раскомментировать строку</translation>
    </message>
    <message>
        <location line="-4"/>
        <source>Co&amp;mment Block</source>
        <translation>Закомментировать б&amp;лок</translation>
    </message>
    <message>
        <source>Un&amp;comment Block</source>
        <translation type="vanished">Раскомм&amp;ентировать блок</translation>
    </message>
    <message>
        <location line="-1574"/>
        <source>Opening &quot;%1&quot; takes about %2 of memory, and %3 is free right now. The system may slow down or close other programs.

Open it anyway?</source>
        <translation>Для открытия «%1» нужно около %2 памяти, а сейчас свободно %3. Система может замедлиться или закрыть другие программы.

Всё равно открыть?</translation>
    </message>
    <message>
        <location line="+505"/>
        <source>Format JSON</source>
        <translation>Форматировать JSON</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Pretty-print the JSON into short, editable lines. The file changes only when you save.</source>
        <translation>Отформатировать JSON в короткие редактируемые строки. Файл изменится только при сохранении.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Edit anyway</source>
        <translation>Всё равно редактировать</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show the long lines whole and allow editing. The editor may stop responding for a long time.</source>
        <translation>Показать длинные строки целиком и разрешить правку. Редактор может надолго перестать отвечать.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Formatting the JSON...</source>
        <translation>Форматирование JSON...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The JSON was not formatted: %1</source>
        <translation>JSON не отформатирован: %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>This file has a %1 line. Editing it would be very slow, so it is shown read-only, cut into short lines.</source>
        <translation>В этом файле есть строка размером %1. Её правка была бы очень медленной, поэтому файл показан только для чтения и разбит на короткие строки.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The cuts are only on screen: saving and copying keep the file&apos;s own text. Search does not find text that runs across a cut.</source>
        <translation>Разбиение есть только на экране: при сохранении и копировании остаётся исходный текст файла. Поиск не находит текст, который проходит через место разбиения.</translation>
    </message>
</context>
<context>
    <name>EmojiPicker</name>
    <message>
        <location filename="../src/emoji_picker.cpp" line="+320"/>
        <source>Recent</source>
        <translation>Недавние</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Smileys</source>
        <translation>Смайлики</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>People</source>
        <translation>Люди</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Animals &amp; Nature</source>
        <translation>Животные и природа</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Food &amp; Drink</source>
        <translation>Еда и напитки</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Travel &amp; Places</source>
        <translation>Путешествия и места</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Activities</source>
        <translation>Занятия</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Objects</source>
        <translation>Предметы</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Symbols</source>
        <translation>Символы</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Flags</source>
        <translation>Флаги</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+20"/>
        <source>Characters</source>
        <translation>Знаки</translation>
    </message>
    <message>
        <location line="-15"/>
        <source>Punctuation</source>
        <translation>Пунктуация</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Spaces and joiners</source>
        <translation>Пробелы и соединители</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Arrows</source>
        <translation>Стрелки</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Math</source>
        <translation>Математика</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Currency</source>
        <translation>Валюты</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Devanagari</source>
        <translation>Деванагари</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Box drawing</source>
        <translation>Псевдографика</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Shapes and marks</source>
        <translation>Фигуры и знаки</translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+1"/>
        <source>Search emoji and symbols</source>
        <translation>Поиск эмодзи и символов</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Categories</source>
        <translation>Категории</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>No skin tone</source>
        <translation>Без тона кожи</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Light skin tone</source>
        <translation>Светлый тон кожи</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Medium-light skin tone</source>
        <translation>Средне-светлый тон кожи</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Medium skin tone</source>
        <translation>Средний тон кожи</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Medium-dark skin tone</source>
        <translation>Средне-тёмный тон кожи</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Dark skin tone</source>
        <translation>Тёмный тон кожи</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Enter or click: insert. Shift+Enter or Shift+click: insert and stay open. Ctrl+PgDn / Ctrl+PgUp: next or previous category.</source>
        <translation>Enter или щелчок: вставить. Shift+Enter или Shift+click: вставить и не закрывать. Ctrl+PgDn / Ctrl+PgUp: следующая или предыдущая категория.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Install a colour emoji font to see these in colour.</source>
        <translation>Установите цветной шрифт эмодзи, чтобы видеть их в цвете.</translation>
    </message>
    <message>
        <location line="+178"/>
        <source>No matches</source>
        <translation>Нет совпадений</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Nothing inserted yet</source>
        <translation>Пока ничего не вставлено</translation>
    </message>
    <message>
        <location line="+31"/>
        <source>The editor this was opened for is closed.</source>
        <translation>Редактор, для которого было открыто это окно, уже закрыт.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>The document is read-only.</source>
        <translation>Документ доступен только для чтения.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>This field is read-only.</source>
        <translation>Это поле доступно только для чтения.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>This does not fit in the field.</source>
        <translation>Это не помещается в поле.</translation>
    </message>
</context>
<context>
    <name>FileExplorer</name>
    <message>
        <location filename="../src/fileexplorer.cpp" line="+197"/>
        <source>Hide &quot;%1&quot;</source>
        <translation>Скрыть «%1»</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Show hidden (%1)</source>
        <translation>Показать скрытые (%1)</translation>
    </message>
</context>
<context>
    <name>FindReplaceDialog</name>
    <message>
        <location filename="../src/findreplace.cpp" line="+271"/>
        <source>Find / Replace</source>
        <translation>Найти / Заменить</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>Find</source>
        <translation>Найти</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Replace</source>
        <translation>Заменить</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find in Files</source>
        <translation>Найти в файлах</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Mark</source>
        <translation>Пометить</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Go to</source>
        <translation>Перейти</translation>
    </message>
    <message>
        <location line="+33"/>
        <location line="+108"/>
        <location line="+98"/>
        <location line="+68"/>
        <source>Find what:</source>
        <translation>Найти:</translation>
    </message>
    <message>
        <location line="-260"/>
        <location line="+113"/>
        <source>Match &amp;case</source>
        <translation>&amp;Учитывать регистр</translation>
    </message>
    <message>
        <location line="-112"/>
        <location line="+113"/>
        <source>Match &amp;whole word only</source>
        <translation>Только слово &amp;целиком</translation>
    </message>
    <message>
        <location line="-112"/>
        <location line="+113"/>
        <source>Wra&amp;p around</source>
        <translation>&amp;Зациклить поиск</translation>
    </message>
    <message>
        <location line="-105"/>
        <location line="+113"/>
        <source>Search Mode</source>
        <translation>Режим поиска</translation>
    </message>
    <message>
        <source>&amp;Normal</source>
        <translation type="vanished">&amp;Обычный</translation>
    </message>
    <message>
        <location line="-109"/>
        <source>E&amp;xtended (\n, \r, \t, \0, \x...)</source>
        <translation>&amp;Расширенный (\n, \r, \t, \0, \x...)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Regular &amp;expression</source>
        <translation>Ре&amp;гулярное выражение</translation>
    </message>
    <message>
        <source>. matches &amp;newline</source>
        <translation type="vanished">. соответствует &amp;переводу строки</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Direction</source>
        <translation>Направление</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&amp;Up</source>
        <translation>&amp;Вверх</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Down</source>
        <translation>В&amp;низ</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>In se&amp;lection</source>
        <translation>В в&amp;ыделенном</translation>
    </message>
    <message>
        <location line="+14"/>
        <location line="+88"/>
        <source>Find &amp;Next</source>
        <translation>Найти &amp;далее</translation>
    </message>
    <message>
        <location line="-87"/>
        <source>Find Pre&amp;vious</source>
        <translation>Найти ран&amp;ее</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Coun&amp;t</source>
        <translation>Подс&amp;читать</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find All in Current</source>
        <translation>Найти все в текущем</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find All in All &amp;Opened</source>
        <translation>Найти все во всех от&amp;крытых</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+87"/>
        <location line="+92"/>
        <location line="+47"/>
        <location line="+47"/>
        <source>Close</source>
        <translation>Закрыть</translation>
    </message>
    <message>
        <location line="-230"/>
        <source>Replace with:</source>
        <translation>Заменить на:</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Normal</source>
        <translation>Обычный</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Extended</source>
        <translation>Расширенный</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+94"/>
        <location line="+48"/>
        <source>Regex</source>
        <translation>Рег. выражения</translation>
    </message>
    <message>
        <location line="-136"/>
        <source>In selection</source>
        <translation>В выделенном</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>&amp;Replace</source>
        <translation>За&amp;менить</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Replace &amp;All</source>
        <translation>Заменить &amp;все</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Replace All in All &amp;Opened</source>
        <translation>Заменить все во всех от&amp;крытых</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>Directory:</source>
        <translation>Папка:</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Filters:</source>
        <translation>Фильтры:</translation>
    </message>
    <message>
        <location line="+10"/>
        <location line="+48"/>
        <source>Match case</source>
        <translation>Учитывать регистр</translation>
    </message>
    <message>
        <location line="-47"/>
        <location line="+48"/>
        <source>Whole word</source>
        <translation>Слово целиком</translation>
    </message>
    <message>
        <location line="-46"/>
        <source>In all sub-folders</source>
        <translation>Во всех вложенных папках</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Hidden folders</source>
        <translation>Скрытые папки</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Find All</source>
        <translation>Найти все</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Select Directory</source>
        <translation>Выбор папки</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Purge for each search</source>
        <translation>Очищать перед каждым поиском</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Mark All</source>
        <translation>Пометить все</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Clear All Marks</source>
        <translation>Снять все пометки</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>All marks cleared</source>
        <translation>Все пометки сняты</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Line</source>
        <translation>Строка</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Offset</source>
        <translation>Смещение</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Enter line number or byte offset...</source>
        <translation>Введите номер строки или смещение в байтах...</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Go</source>
        <translation>Перейти</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Enter a whole number of 1 or more</source>
        <translation>Введите целое число не меньше 1</translation>
    </message>
    <message>
        <location line="+62"/>
        <location line="+194"/>
        <source>No editor tab active</source>
        <translation>Нет активной вкладки редактора</translation>
    </message>
    <message>
        <location line="-189"/>
        <source>Type something to find</source>
        <translation>Введите текст для поиска</translation>
    </message>
    <message>
        <location line="+31"/>
        <source>Found: &quot;%1&quot;</source>
        <translation>Найдено: «%1»</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Reached end of document — &quot;%1&quot; not found further</source>
        <translation>Достигнут конец документа — «%1» дальше не найдено</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reached start of document — &quot;%1&quot; not found further</source>
        <translation>Достигнуто начало документа — «%1» дальше не найдено</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Reached end of document — press Find Next again to wrap to top</source>
        <translation>Достигнут конец документа — нажмите «Найти далее» ещё раз, чтобы продолжить с начала</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reached start of document — press Find Previous again to wrap to bottom</source>
        <translation>Достигнуто начало документа — нажмите «Найти ранее» ещё раз, чтобы продолжить с конца</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Search wrapped — resumed from top: &quot;%1&quot;</source>
        <translation>Поиск продолжен с начала: «%1»</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Search wrapped — resumed from bottom: &quot;%1&quot;</source>
        <translation>Поиск продолжен с конца: «%1»</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Not found anywhere: &quot;%1&quot;</source>
        <translation>Нигде не найдено: «%1»</translation>
    </message>
    <message numerus="yes">
        <location line="+456"/>
        <source>Marked first %1 of %n occurrence(s) — capped for performance on large files</source>
        <translation>
            <numerusform>Помечены первые %1 из %n вхождения — ограничение ради производительности на больших файлах</numerusform>
            <numerusform>Помечены первые %1 из %n вхождений — ограничение ради производительности на больших файлах</numerusform>
            <numerusform>Помечены первые %1 из %n вхождений — ограничение ради производительности на больших файлах</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+4"/>
        <source>Marked %n occurrence(s)</source>
        <translation>
            <numerusform>Помечено %n вхождение</numerusform>
            <numerusform>Помечено %n вхождения</numerusform>
            <numerusform>Помечено %n вхождений</numerusform>
        </translation>
    </message>
    <message>
        <source>Count: %1 match(es) for &quot;%2&quot;</source>
        <translation type="vanished">Подсчёт: «%2» — совпадений: %1</translation>
    </message>
    <message>
        <location line="-418"/>
        <source>Untitled</source>
        <translation>Без имени</translation>
    </message>
    <message numerus="yes">
        <location line="+21"/>
        <source>Find All in Current Document: %n hit(s)</source>
        <translation>
            <numerusform>Найти все в текущем документе: %n совпадение</numerusform>
            <numerusform>Найти все в текущем документе: %n совпадения</numerusform>
            <numerusform>Найти все в текущем документе: %n совпадений</numerusform>
        </translation>
    </message>
    <message>
        <location line="+46"/>
        <source>Find All in All Opened: %1 in %2</source>
        <comment>%1 = N hit(s), %2 = M file(s)</comment>
        <translation>Найти все во всех открытых: %1 (%2)</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <location line="+290"/>
        <source>%n hit(s)</source>
        <translation>
            <numerusform>%n совпадение</numerusform>
            <numerusform>%n совпадения</numerusform>
            <numerusform>%n совпадений</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="-289"/>
        <location line="+195"/>
        <location line="+95"/>
        <source>%n file(s)</source>
        <translation>
            <numerusform>%n файл</numerusform>
            <numerusform>%n файла</numerusform>
            <numerusform>%n файлов</numerusform>
        </translation>
    </message>
    <message>
        <location line="-97"/>
        <source>Replace All in Opened: %1 across %2</source>
        <comment>%1 = N occurrence(s), %2 = M file(s)</comment>
        <translation>Заменить все в открытых: %1 (%2)</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n occurrence(s)</source>
        <translation>
            <numerusform>%n вхождение</numerusform>
            <numerusform>%n вхождения</numerusform>
            <numerusform>%n вхождений</numerusform>
        </translation>
    </message>
    <message>
        <location line="+94"/>
        <source>Find in Files: %1 in %2</source>
        <comment>%1 = N hit(s), %2 = M file(s)</comment>
        <translation>Найти в файлах: %1 (%2)</translation>
    </message>
    <message>
        <location line="-205"/>
        <location line="+31"/>
        <source>Replaced 1 occurrence — next match selected</source>
        <translation>Заменено 1 вхождение — выделено следующее совпадение</translation>
    </message>
    <message>
        <location line="-704"/>
        <source>No&amp;rmal</source>
        <translation>&amp;Обычный</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>. matches newl&amp;ine</source>
        <translation>. соответствует &amp;переводу строки</translation>
    </message>
    <message numerus="yes">
        <location line="+489"/>
        <source>Count: %n match(es) for &quot;%1&quot;</source>
        <translation>
            <numerusform>Подсчёт: %n совпадение для «%1»</numerusform>
            <numerusform>Подсчёт: %n совпадения для «%1»</numerusform>
            <numerusform>Подсчёт: %n совпадений для «%1»</numerusform>
        </translation>
    </message>
    <message>
        <location line="+161"/>
        <source>This match depends on the text around it and cannot be replaced on its own; use Replace All</source>
        <translation>Это совпадение зависит от окружающего текста и не может быть заменено по отдельности; используйте «Заменить все»</translation>
    </message>
    <message>
        <location line="+18"/>
        <location line="+31"/>
        <source>Replaced 1 occurrence — no further matches</source>
        <translation>Заменено 1 вхождение — других совпадений нет</translation>
    </message>
    <message>
        <location line="-29"/>
        <location line="+31"/>
        <source>Next match selected — press Replace again to replace it</source>
        <translation>Выделено следующее совпадение — нажмите «Заменить» ещё раз, чтобы заменить его</translation>
    </message>
    <message>
        <location line="-29"/>
        <location line="+31"/>
        <source>Not found: &quot;%1&quot;</source>
        <translation>Не найдено: «%1»</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Replace All: 0 occurrences replaced</source>
        <translation>Заменить все: заменено 0 вхождений</translation>
    </message>
    <message numerus="yes">
        <location line="+10"/>
        <source>Replace All: %n occurrence(s) replaced</source>
        <translation>
            <numerusform>Заменить все: заменено %n вхождение</numerusform>
            <numerusform>Заменить все: заменено %n вхождения</numerusform>
            <numerusform>Заменить все: заменено %n вхождений</numerusform>
        </translation>
    </message>
    <message>
        <location line="+131"/>
        <source>Find in Files: 0 hits for &quot;%1&quot;</source>
        <translation>Найти в файлах: 0 совпадений для «%1»</translation>
    </message>
    <message>
        <source>Marked first %1 of %2 occurrence(s) — capped for performance on large files</source>
        <translation type="vanished">Помечены первые %1 из %2 вхождений — ограничение ради производительности на больших файлах</translation>
    </message>
    <message>
        <source>Marked %1 occurrence(s)</source>
        <translation type="vanished">Помечено вхождений: %1</translation>
    </message>
</context>
<context>
    <name>FontPackDialog</name>
    <message>
        <location filename="../src/fontpack_dialog.cpp" line="+23"/>
        <source>Code · Monospace</source>
        <translation>Код · Моноширинные</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>UI · Sans-serif</source>
        <translation>Интерфейс · Без засечек</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Serif · Prose</source>
        <translation>С засечками · Для текста</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Display · Distinctive</source>
        <translation>Декоративные · Выразительные</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Regular</source>
        <translation>Обычный</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Bold</source>
        <translation>Полужирный</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Italic</source>
        <translation>Курсив</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Manage Fonts</source>
        <translation>Управление шрифтами</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;b&gt;Notepatra Font Pack&lt;/b&gt; — install premium open-source fonts on demand. Files are downloaded to &lt;code&gt;%1&lt;/code&gt; and registered with Qt immediately (no restart needed). All fonts are SIL OFL 1.1, Apache 2.0, or MIT — redistributable and royalty-free.</source>
        <translation>&lt;b&gt;Notepatra Font Pack&lt;/b&gt; — установка качественных шрифтов с открытой лицензией по требованию. Файлы загружаются в &lt;code&gt;%1&lt;/code&gt; и сразу регистрируются в Qt (перезапуск не нужен). Все шрифты распространяются по лицензиям SIL OFL 1.1, Apache 2.0 или MIT — их можно свободно распространять без отчислений.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Font</source>
        <translation>Шрифт</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Variant</source>
        <translation>Начертание</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Size</source>
        <translation>Размер</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>License</source>
        <translation>Лицензия</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Origin</source>
        <translation>Источник</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Status</source>
        <translation>Состояние</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Select all</source>
        <translation>Выбрать все</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Select none</source>
        <translation>Снять выбор</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Remove selected</source>
        <translation>Удалить выбранные</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Install selected</source>
        <translation>Установить выбранные</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Close</source>
        <translation>Закрыть</translation>
    </message>
    <message>
        <location line="+58"/>
        <source>Installed</source>
        <translation>Установлен</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Not installed</source>
        <translation>Не установлен</translation>
    </message>
    <message>
        <location line="+44"/>
        <location line="+26"/>
        <source>No fonts selected</source>
        <translation>Шрифты не выбраны</translation>
    </message>
    <message>
        <location line="-25"/>
        <source>Tick the fonts you want to install, then click Install.</source>
        <translation>Отметьте шрифты, которые нужно установить, и нажмите «Установить».</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Selected fonts are already installed.</source>
        <translation>Выбранные шрифты уже установлены.</translation>
    </message>
    <message numerus="yes">
        <location line="+10"/>
        <source>Downloading %n font(s)…</source>
        <translation>
            <numerusform>Загрузка %n шрифта…</numerusform>
            <numerusform>Загрузка %n шрифтов…</numerusform>
            <numerusform>Загрузка %n шрифтов…</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+19"/>
        <source>Removed %n font(s). Currently-rendered text keeps the previous family until you restart Notepatra.</source>
        <translation>
            <numerusform>Удалён %n шрифт. Уже отображаемый текст сохраняет прежнее семейство шрифтов до перезапуска Notepatra.</numerusform>
            <numerusform>Удалено %n шрифта. Уже отображаемый текст сохраняет прежнее семейство шрифтов до перезапуска Notepatra.</numerusform>
            <numerusform>Удалено %n шрифтов. Уже отображаемый текст сохраняет прежнее семейство шрифтов до перезапуска Notepatra.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+33"/>
        <source>Done — installed %n font(s).</source>
        <translation>
            <numerusform>Готово — установлен %n шрифт.</numerusform>
            <numerusform>Готово — установлено %n шрифта.</numerusform>
            <numerusform>Готово — установлено %n шрифтов.</numerusform>
        </translation>
    </message>
    <message>
        <source>Downloading %1 font(s)…</source>
        <translation type="vanished">Загрузка шрифтов: %1…</translation>
    </message>
    <message>
        <location line="-44"/>
        <source>Tick the fonts you want to remove, then click Remove.</source>
        <translation>Отметьте шрифты, которые нужно удалить, и нажмите «Удалить».</translation>
    </message>
    <message>
        <source>Removed %1 font(s). Currently-rendered text keeps the previous family until you restart Notepatra.</source>
        <translation type="vanished">Удалено шрифтов: %1. Уже отображаемый текст сохраняет прежнее семейство шрифтов до перезапуска Notepatra.</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Downloading %1 %2 — %3 / %4</source>
        <translation>Загрузка %1 %2 — %3 / %4</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Failed: %1 %2 — %3</source>
        <translation>Ошибка: %1 %2 — %3</translation>
    </message>
    <message>
        <source>Done — installed %1 font(s).</source>
        <translation type="vanished">Готово — установлено шрифтов: %1.</translation>
    </message>
</context>
<context>
    <name>FormatterPanel</name>
    <message>
        <location filename="../src/fmtpanel.cpp" line="+149"/>
        <source>Show Diff</source>
        <translation>Показать различия</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Open a side-by-side compare of the last action&apos;s input vs output</source>
        <translation>Открыть параллельное сравнение входных и выходных данных последнего действия</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>No transformation recorded yet — click Format / Fix / AI Fix first</source>
        <translation>Преобразований ещё не было — сначала нажмите «Форматировать», «Исправить» или «ИИ-исправление»</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Diff: %1</source>
        <translation>Различия: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copy Output</source>
        <translation>Копировать результат</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Nothing to copy — panel is empty</source>
        <translation>Нечего копировать — панель пуста</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copied %1 chars to clipboard</source>
        <translation>Скопировано символов в буфер обмена: %1</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Paste content into the panel below, then click a button above</source>
        <translation>Вставьте содержимое в панель ниже и нажмите кнопку выше</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>Session log</source>
        <translation>Журнал сеанса</translation>
    </message>
    <message>
        <location line="+126"/>
        <source>Loaded %1 chars, %2 lines — click a button to transform</source>
        <translation>Загружено: %1 симв., %2 стр. — нажмите кнопку для преобразования</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Empty input — paste content into the panel below first</source>
        <translation>Пустой ввод — сначала вставьте содержимое в панель ниже</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Running %1 on %2 chars...</source>
        <extracomment>%1 is the action (button) name, %2 a character count.</extracomment>
        <translation>Выполняется «%1» (%2 симв.)...</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Failed: %1 — %2</source>
        <translation>Ошибка: %1 — %2</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Failed: %1 (unknown error)</source>
        <translation>Ошибка: %1 (неизвестная ошибка)</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Not changed: %1 — %2</source>
        <translation>Без изменений: %1 — %2</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>not changed: %1</source>
        <translation>без изменений: %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Failed: %1 returned empty output</source>
        <translation>Ошибка: %1 вернул пустой результат</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Done: %1 — %2</source>
        <translation>Готово: %1 — %2</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Done: %1 — %2 chars, %3 lines (%4). Click Show Diff to see changes.</source>
        <extracomment>%1 action name, %2 chars, %3 lines, %4 a short list of changes.</extracomment>
        <translation>Готово: %1 — %2 симв., %3 стр. (%4). Нажмите «Показать различия», чтобы увидеть изменения.</translation>
    </message>
    <message numerus="yes">
        <location line="+32"/>
        <source>%n comma(s)</source>
        <extracomment>Change summary; a + or − sign is put directly before it.</extracomment>
        <translation>
            <numerusform>%n запятая</numerusform>
            <numerusform>%n запятые</numerusform>
            <numerusform>%n запятых</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>%n brace(s)</source>
        <extracomment>Change summary; a + or − sign is put directly before it.</extracomment>
        <translation>
            <numerusform>%n фигурная скобка</numerusform>
            <numerusform>%n фигурные скобки</numerusform>
            <numerusform>%n фигурных скобок</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>%n bracket(s)</source>
        <extracomment>Change summary; a + or − sign is put directly before it.</extracomment>
        <translation>
            <numerusform>%n квадратная скобка</numerusform>
            <numerusform>%n квадратные скобки</numerusform>
            <numerusform>%n квадратных скобок</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n quote(s)</source>
        <extracomment>Change summary; a + or − sign is put directly before it.</extracomment>
        <translation>
            <numerusform>%n кавычка</numerusform>
            <numerusform>%n кавычки</numerusform>
            <numerusform>%n кавычек</numerusform>
        </translation>
    </message>
    <message>
        <location line="+4"/>
        <source>−%1 single→double</source>
        <extracomment>%1 is a count of single quotes turned into double quotes.</extracomment>
        <translation>−%1 одинарных→двойные</translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>+%n single quote(s)</source>
        <translation>
            <numerusform>+%n одинарная кавычка</numerusform>
            <numerusform>+%n одинарные кавычки</numerusform>
            <numerusform>+%n одинарных кавычек</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>%n colon(s)</source>
        <extracomment>Change summary; a + or − sign is put directly before it.</extracomment>
        <translation>
            <numerusform>%n двоеточие</numerusform>
            <numerusform>%n двоеточия</numerusform>
            <numerusform>%n двоеточий</numerusform>
        </translation>
    </message>
    <message>
        <location line="+6"/>
        <source>%1%2 lines</source>
        <extracomment>%1 is + or −, %2 a count of lines.</extracomment>
        <translation>строк: %1%2</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>no structural changes</source>
        <translation>без структурных изменений</translation>
    </message>
    <message>
        <location line="+82"/>
        <source>[%1] %2: %3 → %4 chars (%5)</source>
        <extracomment>Session-log entry: [time] action: before → after chars (delta).</extracomment>
        <translation>[%1] %2: %3 → %4 симв. (%5)</translation>
    </message>
</context>
<context>
    <name>FormatterTools</name>
    <message>
        <location filename="../src/formatter_tools.cpp" line="+60"/>
        <source>no mis-nested or stray tags found; re-indented with 2 spaces (whitespace only)</source>
        <translation>неправильно вложенных или лишних тегов не найдено; отступы перестроены по 2 пробела (только пробельные символы)</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Format (2 spaces)</source>
        <translation>Форматировать (2 пробела)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Format (4 spaces)</source>
        <translation>Форматировать (4 пробела)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+16"/>
        <source>Minify</source>
        <translation>Сжать</translation>
    </message>
    <message>
        <location line="-15"/>
        <source>Check + Format</source>
        <translation>Проверить + форматировать</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Format</source>
        <translation>Форматировать</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Fix + Format</source>
        <translation>Исправить + форматировать</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Check</source>
        <translation>Проверить</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Auto-Fix</source>
        <translation>Автоисправление</translation>
    </message>
</context>
<context>
    <name>FunctionList</name>
    <message>
        <location filename="../src/functionlist.cpp" line="+15"/>
        <source>  Function List</source>
        <translation>  Список функций</translation>
    </message>
    <message>
        <location line="+60"/>
        <source>Classes</source>
        <translation>Классы</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Functions</source>
        <translation>Функции</translation>
    </message>
</context>
<context>
    <name>GitConfirmDialog</name>
    <message>
        <location filename="../src/gittool_dialogs.cpp" line="+718"/>
        <source>Cancel</source>
        <translation>Отмена</translation>
    </message>
    <message>
        <location line="-15"/>
        <source>delete</source>
        <translation>удалить</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Type %1 to go ahead:</source>
        <translation>Введите %1, чтобы продолжить:</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Type %1 to go ahead</source>
        <translation>Введите %1, чтобы продолжить</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>This cannot be taken back with one click, so it asks for a word first.</source>
        <translation>Это нельзя отменить одним щелчком, поэтому сначала нужно ввести слово.</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Type %1 above first.</source>
        <translation>Сначала введите %1 выше.</translation>
    </message>
</context>
<context>
    <name>GitConnectDialog</name>
    <message>
        <location line="+670"/>
        <source>Clone a repository</source>
        <translation>Клонировать репозиторий</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Connect to a server</source>
        <translation>Подключиться к серверу</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Copies a repository from a server, or from another folder, onto this computer with its whole history. Paste the address from the host&apos;s Code or Clone button.</source>
        <translation>Копирует репозиторий с сервера или из другой папки на этот компьютер вместе со всей историей. Вставьте адрес, скопированный кнопкой Code или Clone на сайте хостинга.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>A remote is the copy of this repository on a server (GitHub, GitLab, your company&apos;s server). Paste the address from the host&apos;s Code or Clone button.</source>
        <translation>Удалённый репозиторий (remote) — это копия этого репозитория на сервере (GitHub, GitLab, сервер вашей компании). Вставьте адрес, скопированный кнопкой Code или Clone на сайте хостинга.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>A short name for this server. &quot;origin&quot; is the usual name for the main one.</source>
        <translation>Короткое имя для этого сервера. Основной обычно называют «origin».</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Name:</source>
        <translation>Имя:</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Repository address</source>
        <translation>Адрес репозитория</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Address:</source>
        <translation>Адрес:</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Sign in with:</source>
        <translation>Способ входа:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>HTTPS (user name + token)</source>
        <translation>HTTPS (имя пользователя + токен)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Works everywhere. Git asks for your password or access token the first time.</source>
        <translation>Работает везде. Git спросит пароль или токен доступа при первом подключении.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>SSH (key)</source>
        <translation>SSH (ключ)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Uses a key on this computer; no password to type once the key is added to your account.</source>
        <translation>Использует ключ на этом компьютере; после добавления ключа в ваш аккаунт пароль вводить не нужно.</translation>
    </message>
    <message>
        <location line="+15"/>
        <location line="+299"/>
        <source>optional</source>
        <translation>необязательно</translation>
    </message>
    <message>
        <location line="-298"/>
        <source>Your account user name, or leave blank when using a personal access token (GitLab uses oauth2, GitHub uses x-access-token).</source>
        <translation>Имя пользователя учётной записи или оставьте пустым для персонального токена доступа (GitLab использует oauth2, GitHub — x-access-token).</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>User name:</source>
        <translation>Имя пользователя:</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Access token</source>
        <translation>Токен доступа</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>optional (access token)</source>
        <translation>необязательно (токен доступа)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Personal access token for private GitLab, GitHub or other HTTPS repositories. Never written to the remote URL or git config.</source>
        <translation>Персональный токен доступа для приватных HTTPS-репозиториев GitLab, GitHub и других. Никогда не записывается в URL или конфигурацию git.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Show</source>
        <translation>Показать</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show the access token as you type it.</source>
        <translation>Показывать токен доступа при вводе.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Access token:</source>
        <translation>Токен доступа:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remember me on this computer</source>
        <translation>Запомнить меня на этом компьютере</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Saves your sign-in to your system&apos;s git credential manager after it succeeds. Notepatra never stores tokens on disk itself.</source>
        <translation>Сохраняет данные входа в системный менеджер учётных данных git после успешного входа. Notepatra сам никогда не хранит токены на диске.</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Paste a personal access token above for private repositories, or leave it blank and Notepatra will ask when needed. Tokens are kept in memory only unless Remember me is ticked.</source>
        <translation>Вставьте персональный токен доступа выше для приватных репозиториев или оставьте поле пустым — Notepatra спросит при необходимости. Токены хранятся только в памяти, если не отмечено «Запомнить меня».</translation>
    </message>
    <message>
        <source>Turns on your system&apos;s git credential manager, which keeps the password or token after the first use. Notepatra never stores it.</source>
        <translation type="vanished">Включает системный диспетчер учётных данных git, который хранит пароль или токен после первого использования. Notepatra его никогда не сохраняет.</translation>
    </message>
    <message>
        <source>Most hosts want an access token instead of your password. Git asks for it the first time you fetch or push; Notepatra never sees or stores it.</source>
        <translation type="vanished">Большинство хостингов требуют токен доступа вместо пароля. Git запросит его при первом получении или отправке; Notepatra его никогда не видит и не хранит.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Create a key with Key Gen</source>
        <translation>Создать ключ в «Генераторе паролей»</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Opens Notepatra&apos;s Key Gen on its SSH key page.</source>
        <translation>Открывает «Генератор паролей» Notepatra на странице SSH-ключей.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy public key</source>
        <translation>Копировать открытый ключ</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copies the public half of the key, to paste into your host&apos;s settings.</source>
        <translation>Копирует открытую часть ключа, чтобы вставить её в настройки хостинга.</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Public key copied. Paste it into your host&apos;s SSH key settings.</source>
        <translation>Открытый ключ скопирован. Вставьте его в настройки SSH-ключей на сайте хостинга.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Save in:</source>
        <translation>Сохранить в:</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Browse...</source>
        <translation>Обзор...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Choose the folder to clone into.</source>
        <translation>Выберите папку для клонирования.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Clone into</source>
        <translation>Клонировать в</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Test connection</source>
        <translation>Проверить подключение</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Checks that the address works and that you can sign in, without changing anything.</source>
        <translation>Проверяет, что адрес работает и вы можете войти, ничего не меняя.</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+189"/>
        <source>Cancel</source>
        <translation>Отмена</translation>
    </message>
    <message>
        <location line="-187"/>
        <location line="+189"/>
        <source>Close without changing anything.</source>
        <translation>Закрыть, ничего не меняя.</translation>
    </message>
    <message>
        <location line="-188"/>
        <source>Clone</source>
        <translation>Клонировать</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Connect</source>
        <translation>Подключить</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copies the repository and opens the folder.</source>
        <translation>Копирует репозиторий и открывает папку.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Adds the server as a remote of this repository.</source>
        <translation>Добавляет сервер как удалённый репозиторий этого репозитория.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Paste the repository&apos;s address first.</source>
        <translation>Сначала вставьте адрес репозитория.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Give the remote a name, for example origin.</source>
        <translation>Дайте удалённому репозиторию имя, например origin.</translation>
    </message>
    <message>
        <location line="+117"/>
        <source>Paste an https:// or git@ address.</source>
        <translation>Вставьте адрес вида https:// или git@.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>A repository in a folder on this computer: no sign-in needed.</source>
        <translation>Репозиторий в папке на этом компьютере: вход не нужен.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Host: %1 · Protocol: %2</source>
        <translation>Хост: %1 · Протокол: %2</translation>
    </message>
    <message>
        <source>No SSH key found in %1. Create one with Key Gen, then add its public half to your account.</source>
        <translation type="vanished">SSH-ключ в %1 не найден. Создайте его в «Генераторе паролей», затем добавьте его открытую часть в свой аккаунт.</translation>
    </message>
    <message>
        <source>Key in use: %1</source>
        <translation type="vanished">Используемый ключ: %1</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Open %1&apos;s Add SSH key page</source>
        <translation>Открыть страницу добавления SSH-ключа на %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Open %1&apos;s Access Tokens page</source>
        <translation>Открыть страницу токенов доступа %1</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>optional (%1)</source>
        <translation>необязательно (%1)</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Stop</source>
        <translation>Остановить</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Stop the check or the download now.</source>
        <translation>Остановить проверку или загрузку сейчас.</translation>
    </message>
</context>
<context>
    <name>GitDialogs</name>
    <message>
        <source>Cancel</source>
        <translation type="obsolete">Отмена</translation>
    </message>
    <message>
        <location line="-1138"/>
        <source>Close this without changing anything.</source>
        <translation>Закрыть, ничего не меняя.</translation>
    </message>
</context>
<context>
    <name>GitEngine</name>
    <message>
        <location filename="../src/git_engine.cpp" line="+155"/>
        <source>The address has a password in it, and Notepatra keeps no copy of passwords, so this can&apos;t be undone here. Change the address in the server settings if you need to.</source>
        <translation>В адресе есть пароль, а Notepatra не хранит копий паролей, поэтому здесь это отменить нельзя. При необходимости измените адрес в настройках сервера.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Another git program is working in this repository right now (it holds a lock file). Wait for it to finish, then try again. If no git program is running, the lock was left behind by a crash: delete %1, then try again.</source>
        <translation>В этом репозитории сейчас работает другая программа git (она удерживает файл блокировки). Дождитесь её завершения и повторите попытку. Если никакая программа git не запущена, блокировка осталась после сбоя: удалите %1 и повторите попытку.</translation>
    </message>
    <message>
        <location line="+44"/>
        <source>the .lock file git names</source>
        <translation>файл .lock, указанный git</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>ssh won&apos;t use the key %1: other people on this computer can read the file. Choose the key under SSH key and press Make it private (or run chmod 600 on it), then try again.</source>
        <translation>ssh не будет использовать ключ %1: другие пользователи этого компьютера могут прочитать файл. Выберите ключ в поле «SSH-ключ», нажмите «Ограничить доступ» (или выполните для него chmod 600), затем повторите попытку.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>The passphrase for your SSH key wasn&apos;t given, so the server couldn&apos;t sign you in. Try again and type the key&apos;s passphrase.</source>
        <translation>Парольная фраза для вашего SSH-ключа не была введена, поэтому войти на сервер не удалось. Повторите попытку и введите парольную фразу ключа.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>The server&apos;s SSH key isn&apos;t trusted on this computer yet. Connect once from the terminal (ssh -T) to accept it, then try again.</source>
        <translation>SSH-ключ сервера ещё не признан доверенным на этом компьютере. Подключитесь один раз из терминала (ssh -T), чтобы принять его, затем повторите попытку.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The server didn&apos;t accept your SSH key. Add the key&apos;s public half to your account on the server (Copy public key), or choose the key that is there, then try again.</source>
        <translation>Сервер не принял ваш SSH-ключ. Добавьте открытую часть ключа в свой аккаунт на сервере («Копировать открытый ключ») или выберите ключ, который там уже есть, затем повторите попытку.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The server needs you to sign in. Set up an SSH key, or turn on &quot;Remember me&quot; so git&apos;s credential manager can ask you once, then try again.</source>
        <translation>Сервер требует входа. Настройте SSH-ключ или включите «Запомнить меня», чтобы диспетчер учётных данных git спросил вас один раз, затем повторите попытку.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Couldn&apos;t reach the server. Check the address and your connection, then try again.</source>
        <translation>Не удалось связаться с сервером. Проверьте адрес и подключение, затем повторите попытку.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Git couldn&apos;t find that repository, branch or file. Check the name or address.</source>
        <translation>Git не нашёл такой репозиторий, ветку или файл. Проверьте имя или адрес.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Some files have conflicts. Pick a side for each file (or edit it), mark it resolved, then Continue. Or Abort to go back.</source>
        <translation>В некоторых файлах есть конфликты. Для каждого файла выберите сторону (или отредактируйте его), отметьте как решённый, затем нажмите «Продолжить». Или «Прервать», чтобы вернуться.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Some files still have conflicts. Resolve or discard them first, then try again.</source>
        <translation>В некоторых файлах ещё остались конфликты. Сначала разрешите или отбросьте их, затем повторите попытку.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Your unsaved changes to some files would be overwritten. Commit (Save version), stash or discard them first.</source>
        <translation>Ваши несохранённые изменения в некоторых файлах будут перезаписаны. Сначала сделайте коммит («Сохранить версию»), спрячьте или отбросьте их.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>The server has newer commits than you. Pull (Get latest) first, then push again.</source>
        <translation>На сервере есть коммиты новее ваших. Сначала нажмите «Извлечь (взять новое)», затем отправьте снова.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The server branch changed since Notepatra last looked, so nothing was changed there. Fetch, check what changed, then decide again.</source>
        <translation>Ветка на сервере изменилась с тех пор, как Notepatra последний раз её проверял, поэтому там ничего не изменено. Нажмите «Получить», посмотрите, что изменилось, и решите заново.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Git isn&apos;t installed or isn&apos;t on the PATH. Install git, then restart Notepatra.</source>
        <translation>Git не установлен или его нет в PATH. Установите git и перезапустите Notepatra.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>%1 was cancelled.</source>
        <translation>%1: отменено.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 took too long and was stopped.</source>
        <translation>%1 — слишком долго, операция остановлена.</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>%1 failed: %2</source>
        <translation>%1 — ошибка: %2</translation>
    </message>
    <message>
        <location line="+3"/>
        <location filename="../src/git_engine_undo.cpp" line="+281"/>
        <source>Git said: %1</source>
        <translation>Сообщение Git: %1</translation>
    </message>
    <message>
        <location line="+149"/>
        <source>git could not be started</source>
        <translation>не удалось запустить git</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>(stopped: took too long)</source>
        <translation>(остановлено: слишком долго)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>(cancelled)</source>
        <translation>(отменено)</translation>
    </message>
    <message>
        <location line="+228"/>
        <source>it stopped with status %1</source>
        <translation>процесс завершился с кодом %1</translation>
    </message>
    <message>
        <location line="+94"/>
        <source>Patches are being applied (git am) in this repository. Finish with git am --continue, or stop with git am --abort, then try again.</source>
        <translation>В этом репозитории применяются патчи (git am). Завершите командой git am --continue или остановите командой git am --abort, затем повторите попытку.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>A merge is in progress. Finish it (Continue) or abort it first, then try again.</source>
        <translation>Идёт слияние. Сначала завершите его («Продолжить») или прервите, затем повторите попытку.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>A rebase or history rewrite is in progress. Finish it (Continue) or abort it first, then try again.</source>
        <translation>Идёт перебазирование или переписывание истории. Сначала завершите его («Продолжить») или прервите, затем повторите попытку.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>A cherry-pick is in progress. Finish it (Continue) or abort it first, then try again.</source>
        <translation>Идёт cherry-pick. Сначала завершите его («Продолжить») или прервите, затем повторите попытку.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>A revert is in progress. Finish it (Continue) or abort it first, then try again.</source>
        <translation>Идёт откат коммита (revert). Сначала завершите его («Продолжить») или прервите, затем повторите попытку.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>A bisect is in progress (git bisect). End it with git bisect reset first, then try again.</source>
        <translation>Идёт поиск ошибки (git bisect). Сначала завершите его командой git bisect reset, затем повторите попытку.</translation>
    </message>
    <message>
        <location line="+185"/>
        <source>the saved versions are no longer in the repository (a clean-up such as git gc removed them), so nothing was changed</source>
        <translation>сохранённых версий больше нет в репозитории (их удалила очистка, например git gc), поэтому ничего не изменено</translation>
    </message>
    <message>
        <location line="+515"/>
        <source>%1 is a folder now (it was a file). Move it out of the way first; nothing was changed.</source>
        <translation>%1 теперь папка (раньше был файл). Сначала переместите его в другое место; ничего не изменено.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>%1 is a file now (it was a folder). Move it out of the way first; nothing was changed.</source>
        <translation>%1 теперь файл (раньше была папка). Сначала переместите её в другое место; ничего не изменено.</translation>
    </message>
    <message>
        <location line="+246"/>
        <source>both deleted</source>
        <translation>удалён с обеих сторон</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>added by us</source>
        <translation>добавлен нами</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>deleted by them</source>
        <translation>удалён ими</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>added by them</source>
        <translation>добавлен ими</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>deleted by us</source>
        <translation>удалён нами</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>both added</source>
        <translation>добавлен с обеих сторон</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>both modified</source>
        <translation>изменён с обеих сторон</translation>
    </message>
    <message>
        <location line="+169"/>
        <source>The folder doesn&apos;t exist.</source>
        <translation>Папка не существует.</translation>
    </message>
    <message>
        <location line="+7"/>
        <location filename="../src/mcp_bridge_git.cpp" line="+553"/>
        <source>Git isn&apos;t installed or isn&apos;t on the PATH.</source>
        <translation>Git не установлен или его нет в PATH.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+150"/>
        <location line="+221"/>
        <location line="+13"/>
        <location line="+272"/>
        <location line="+90"/>
        <location line="+2081"/>
        <location filename="../src/git_engine_extra.cpp" line="+171"/>
        <source>This folder isn&apos;t a git repository.</source>
        <translation>Эта папка не является git-репозиторием.</translation>
    </message>
    <message>
        <source>The %1 it started is still in progress: Continue or Abort it.</source>
        <translation type="vanished">Начатая операция (%1) ещё не завершена: продолжите или прервите её.</translation>
    </message>
    <message>
        <location line="-2778"/>
        <source>git&apos;s lock file %1 is still there. If no git program is running, delete it, then go on.</source>
        <translation>Файл блокировки git %1 всё ещё на месте. Если ни одна программа git не запущена, удалите его и продолжайте.</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Notepatra stopped while this was running (it was closed or crashed).</source>
        <translation>Notepatra был остановлен во время выполнения (закрыт или аварийно завершился).</translation>
    </message>
    <message>
        <location line="+160"/>
        <source>Once it is done, Undo again finishes the job.</source>
        <translation>Когда операция завершится, нажмите «Отменить» ещё раз, чтобы закончить.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Your post-checkout hook reported a problem afterwards (what was done stands): %1</source>
        <translation>Ваш хук post-checkout сообщил о проблеме после выполнения (сделанное остаётся в силе): %1</translation>
    </message>
    <message>
        <location line="+43"/>
        <source>Nothing changed, so there is nothing to undo.</source>
        <translation>Ничего не изменилось, отменять нечего.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The action failed, so there is nothing to undo.</source>
        <translation>Действие не удалось, отменять нечего.</translation>
    </message>
    <message>
        <location line="+74"/>
        <location filename="../src/git_engine_undo.cpp" line="+14"/>
        <source>That activity entry no longer exists.</source>
        <translation>Этой записи журнала действий больше нет.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location filename="../src/git_engine_undo.cpp" line="+2"/>
        <source>This was already undone.</source>
        <translation>Это уже отменено.</translation>
    </message>
    <message>
        <location line="+252"/>
        <source>Test the connection</source>
        <translation>Проверить подключение</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Enter a server address.</source>
        <translation>Введите адрес сервера.</translation>
    </message>
    <message numerus="yes">
        <location line="+20"/>
        <source>The server didn&apos;t answer within %n second(s). Check the address and your network, then try again.</source>
        <translation>
            <numerusform>Сервер не ответил в течение %n секунды. Проверьте адрес и сеть, затем повторите попытку.</numerusform>
            <numerusform>Сервер не ответил в течение %n секунд. Проверьте адрес и сеть, затем повторите попытку.</numerusform>
            <numerusform>Сервер не ответил в течение %n секунд. Проверьте адрес и сеть, затем повторите попытку.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Connection test</source>
        <translation>Проверка подключения</translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>Connected. The server has %n branch(es).</source>
        <translation>
            <numerusform>Подключено. На сервере %n ветка.</numerusform>
            <numerusform>Подключено. На сервере %n ветки.</numerusform>
            <numerusform>Подключено. На сервере %n веток.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+18"/>
        <location line="+845"/>
        <location line="+535"/>
        <location line="+22"/>
        <location line="+121"/>
        <location filename="../src/git_engine_extra.cpp" line="+16"/>
        <location filename="../src/git_engine_undo.cpp" line="+1096"/>
        <source>Unknown commit %1.</source>
        <translation>Неизвестный коммит %1.</translation>
    </message>
    <message>
        <location line="-1433"/>
        <source>Choose a file inside the repository.</source>
        <translation>Выберите файл внутри репозитория.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>%1 doesn&apos;t exist in your files.</source>
        <translation>%1 нет среди ваших файлов.</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+22"/>
        <source>%1 is too big to show here.</source>
        <translation>Файл %1 слишком велик, чтобы показать его здесь.</translation>
    </message>
    <message>
        <location line="-11"/>
        <source>Unknown revision %1.</source>
        <translation>Неизвестная ревизия %1.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>%1 isn&apos;t in that version.</source>
        <translation>%1 нет в этой версии.</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Switch to %1 (checkout)</source>
        <translation>Переключиться на %1 (checkout)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>There is no branch, tag or commit named &quot;%1&quot;.</source>
        <translation>Нет ветки, тега или коммита с именем «%1».</translation>
    </message>
    <message>
        <location line="+43"/>
        <source>Switching to %1</source>
        <translation>Переключение на %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>You&apos;re now on branch %1. Your files show that branch&apos;s version.</source>
        <translation>Теперь вы на ветке %1. Файлы показывают версию этой ветки.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>You&apos;re now looking at %1 directly (no branch). Create a branch here if you want to keep new commits.</source>
        <translation>Теперь вы смотрите на %1 напрямую (без ветки). Создайте здесь ветку, если хотите сохранить новые коммиты.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Switch back to %1.</source>
        <translation>Вернуться на %1.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Create branch %1</source>
        <translation>Создать ветку %1</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&quot;%1&quot; can&apos;t be a branch name. Use letters, numbers, - and /, without spaces.</source>
        <translation>«%1» не может быть именем ветки. Используйте буквы, цифры, - и / без пробелов.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>A branch named %1 already exists.</source>
        <translation>Ветка с именем %1 уже существует.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Unknown starting point.</source>
        <translation>Неизвестная начальная точка.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Creating branch %1</source>
        <translation>Создание ветки %1</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Made a new branch %1 and switched to it. New commits go there.</source>
        <translation>Создана новая ветка %1, выполнено переключение на неё. Новые коммиты попадут туда.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Made a new branch %1 at %2.</source>
        <translation>Создана новая ветка %1 на %2.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Delete branch %1 again.</source>
        <translation>Снова удалить ветку %1.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Rename branch %1 to %2</source>
        <translation>Переименовать ветку %1 в %2</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&quot;%1&quot; can&apos;t be a branch name.</source>
        <translation>«%1» не может быть именем ветки.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Renaming branch %1</source>
        <translation>Переименование ветки %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Branch %1 is now called %2.</source>
        <translation>Ветка %1 теперь называется %2.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Rename %1 back to %2.</source>
        <translation>Переименовать %1 обратно в %2.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Delete branch %1</source>
        <translation>Удалить ветку %1</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+108"/>
        <source>There is no local branch named %1.</source>
        <translation>Нет локальной ветки с именем %1.</translation>
    </message>
    <message>
        <location line="-96"/>
        <source>Branch %1 has commits that no other branch has. Delete it anyway? (Undo can bring it back.)</source>
        <translation>В ветке %1 есть коммиты, которых нет ни в одной другой ветке. Всё равно удалить? («Отменить» может её вернуть.)</translation>
    </message>
    <message>
        <location line="+5"/>
        <location filename="../src/git_engine_undo.cpp" line="-839"/>
        <source>Deleting branch %1</source>
        <translation>Удаление ветки %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Deleted branch %1 (it was at %2). Its commits are kept for Undo.</source>
        <translation>Ветка %1 удалена (она была на %2). Её коммиты сохранены для отмены.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Bring branch %1 back at %2.</source>
        <translation>Вернуть ветку %1 на %2.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Track %1 as %2</source>
        <translation>Отслеживать %1 как %2</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>There is no server branch %1. Fetch first.</source>
        <translation>Ветки %1 на сервере нет. Сначала нажмите «Получить».</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Can&apos;t use %1 as the local branch name (it is taken or invalid).</source>
        <translation>Нельзя использовать %1 как имя локальной ветки (оно занято или недопустимо).</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Tracking %1</source>
        <translation>Отслеживание %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Made local branch %1 that follows %2 on the server.</source>
        <translation>Создана локальная ветка %1, которая следует за %2 на сервере.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Delete local branch %1 again.</source>
        <translation>Снова удалить локальную ветку %1.</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Link %1 to %2</source>
        <translation>Связать %1 с %2</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Linking %1</source>
        <translation>Связывание %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 no longer follows a server branch.</source>
        <translation>%1 больше не следует за веткой на сервере.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>%1 now follows %2: Pull and Push use it.</source>
        <translation>%1 теперь следует за %2: её используют «Извлечь» и «Отправить».</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Put back %1&apos;s previous link.</source>
        <translation>Вернуть прежнюю связь %1.</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>Stage %1</source>
        <translation>Индексировать %1</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>Stage %n file(s)</source>
        <translation>
            <numerusform>Индексировать %n файл</numerusform>
            <numerusform>Индексировать %n файла</numerusform>
            <numerusform>Индексировать %n файлов</numerusform>
        </translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+63"/>
        <location line="+83"/>
        <location line="+857"/>
        <source>No files were chosen.</source>
        <translation>Файлы не выбраны.</translation>
    </message>
    <message>
        <location line="-990"/>
        <location line="+28"/>
        <source>Staging</source>
        <translation>Индексирование</translation>
    </message>
    <message numerus="yes">
        <location line="-24"/>
        <source>Marked %n file(s) to go into the next commit.</source>
        <translation>
            <numerusform>%n файл отмечен для следующего коммита.</numerusform>
            <numerusform>%n файла отмечены для следующего коммита.</numerusform>
            <numerusform>%n файлов отмечены для следующего коммита.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+28"/>
        <source>Unstage them again.</source>
        <translation>Снова убрать их из индекса.</translation>
    </message>
    <message>
        <location line="-21"/>
        <source>Stage all changes</source>
        <translation>Индексировать все изменения</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>There are no changes to stage.</source>
        <translation>Нет изменений для индексирования.</translation>
    </message>
    <message numerus="yes">
        <location line="+11"/>
        <source>Marked all changes (%n file(s)) to go into the next commit.</source>
        <translation>
            <numerusform>Все изменения (%n файл) отмечены для следующего коммита.</numerusform>
            <numerusform>Все изменения (%n файла) отмечены для следующего коммита.</numerusform>
            <numerusform>Все изменения (%n файлов) отмечены для следующего коммита.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Unstage %1</source>
        <translation>Убрать из индекса %1</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>Unstage %n file(s)</source>
        <translation>
            <numerusform>Убрать из индекса %n файл</numerusform>
            <numerusform>Убрать из индекса %n файла</numerusform>
            <numerusform>Убрать из индекса %n файлов</numerusform>
        </translation>
    </message>
    <message>
        <location line="+26"/>
        <location line="+40"/>
        <source>Unstaging</source>
        <translation>Удаление из индекса</translation>
    </message>
    <message numerus="yes">
        <location line="-37"/>
        <source>Took %n file(s) out of the next commit. The files keep your changes.</source>
        <translation>
            <numerusform>%n файл убран из следующего коммита. Изменения в файле сохранены.</numerusform>
            <numerusform>%n файла убраны из следующего коммита. Изменения в файлах сохранены.</numerusform>
            <numerusform>%n файлов убраны из следующего коммита. Изменения в файлах сохранены.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+7"/>
        <location line="+38"/>
        <source>Stage them again.</source>
        <translation>Снова индексировать их.</translation>
    </message>
    <message>
        <location line="-31"/>
        <source>Unstage everything</source>
        <translation>Убрать всё из индекса</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Nothing is staged.</source>
        <translation>Ничего не индексировано.</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Nothing is staged now. The files keep your changes.</source>
        <translation>Теперь ничего не индексировано. Изменения в файлах сохранены.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Discard changes to %1</source>
        <translation>Отбросить изменения в %1</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>Discard changes to %n file(s)</source>
        <translation>
            <numerusform>Отбросить изменения в %n файле</numerusform>
            <numerusform>Отбросить изменения в %n файлах</numerusform>
            <numerusform>Отбросить изменения в %n файлах</numerusform>
        </translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Those files have no changes to discard.</source>
        <translation>В этих файлах нет изменений, которые можно отбросить.</translation>
    </message>
    <message>
        <location line="+9"/>
        <location line="+111"/>
        <source>Couldn&apos;t save a safety copy first, so nothing was discarded: %1</source>
        <translation>Не удалось сначала сохранить страховочную копию, поэтому ничего не отброшено: %1</translation>
    </message>
    <message>
        <location line="-86"/>
        <source>Bring the discarded changes back from the safety copy.</source>
        <translation>Вернуть отброшенные изменения из страховочной копии.</translation>
    </message>
    <message>
        <location line="+10"/>
        <location line="+121"/>
        <source>Part of it was done before git stopped; Undo brings it all back from the safety copy.</source>
        <translation>Часть работы была выполнена до остановки git; «Отменить» вернёт всё из страховочной копии.</translation>
    </message>
    <message>
        <location line="-109"/>
        <location line="+103"/>
        <source>Discarding</source>
        <translation>Отбрасывание изменений</translation>
    </message>
    <message>
        <location line="-76"/>
        <source>Deleting new files</source>
        <translation>Удаление новых файлов</translation>
    </message>
    <message numerus="yes">
        <location line="+5"/>
        <source>Threw away the changes to %n file(s); they match the last commit again. A safety copy is kept, so Undo brings the changes back.</source>
        <translation>
            <numerusform>Изменения в %n файле отброшены; файлы снова совпадают с последним коммитом. Сохранена страховочная копия, поэтому «Отменить» вернёт изменения.</numerusform>
            <numerusform>Изменения в %n файлах отброшены; файлы снова совпадают с последним коммитом. Сохранена страховочная копия, поэтому «Отменить» вернёт изменения.</numerusform>
            <numerusform>Изменения в %n файлах отброшены; файлы снова совпадают с последним коммитом. Сохранена страховочная копия, поэтому «Отменить» вернёт изменения.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+4"/>
        <source>There were no changes to keep a copy of.</source>
        <translation>Не было изменений, копию которых нужно сохранить.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Discard all changes</source>
        <translation>Отбросить все изменения</translation>
    </message>
    <message>
        <source>Finish or abort the %1 in progress first.</source>
        <translation type="vanished">Сначала завершите или прервите текущую операцию (%1).</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>There are no changes to discard.</source>
        <translation>Нет изменений, которые можно отбросить.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Bring every discarded change back from the safety copy.</source>
        <translation>Вернуть все отброшенные изменения из страховочной копии.</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>Threw away every change, new files too. A safety copy is kept, so Undo brings it all back.</source>
        <translation>Все изменения отброшены, включая новые файлы. Сохранена страховочная копия, поэтому «Отменить» вернёт всё.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Threw away every change to tracked files. A safety copy is kept, so Undo brings it all back.</source>
        <translation>Все изменения в отслеживаемых файлах отброшены. Сохранена страховочная копия, поэтому «Отменить» вернёт всё.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Reset to %1 (%2)</source>
        <translation>Сбросить до %1 (%2)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Unknown reset mode %1.</source>
        <translation>Неизвестный режим сброса %1.</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Couldn&apos;t save a safety copy first, so nothing was reset: %1</source>
        <translation>Не удалось сначала сохранить страховочную копию, поэтому сброс не выполнен: %1</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Reset</source>
        <translation>Сброс</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Moved the branch back to %1. Undo moves it forward again.</source>
        <translation>Ветка перемещена назад на %1. «Отменить» вернёт её вперёд.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Move the branch back to %1.</source>
        <translation>Переместить ветку назад на %1.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Amend the last commit</source>
        <translation>Исправить последний коммит</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Commit (Save version)</source>
        <translation>Коммит (сохранить версию)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Write a short note saying what changed.</source>
        <translation>Напишите короткое описание того, что изменилось.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>There is no commit to amend yet.</source>
        <translation>Пока нет коммита, который можно исправить.</translation>
    </message>
    <message>
        <location line="+9"/>
        <location line="+86"/>
        <source>Couldn&apos;t write the commit message: %1</source>
        <translation>Не удалось записать сообщение коммита: %1</translation>
    </message>
    <message>
        <location line="-71"/>
        <source>Nothing is staged. Stage the files to save first.</source>
        <translation>Ничего не индексировано. Сначала индексируйте файлы, которые нужно сохранить.</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+78"/>
        <source>Git needs your name and email before the first commit. Set them in the Identity step.</source>
        <translation>Перед первым коммитом Git нужны ваше имя и email. Укажите их на шаге «Представьтесь git».</translation>
    </message>
    <message>
        <location line="-74"/>
        <source>Commit</source>
        <translation>Коммит</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Replaced the last commit with %1 (new note and staged files).</source>
        <translation>Последний коммит заменён на %1 (новое описание и индексированные файлы).</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Saved a version %1 on %2 with your note. It is only on this computer until you Push.</source>
        <translation>Сохранена версия %1 на %2 с вашим описанием. Она есть только на этом компьютере, пока вы не нажмёте «Отправить».</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>(no branch)</source>
        <translation>(без ветки)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Put the commit back as it was before the amend; the amended changes stay staged.</source>
        <translation>Вернуть коммит в состояние до исправления; исправленные изменения остаются индексированными.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Take the commit back; its changes stay staged, nothing is lost.</source>
        <translation>Отменить коммит; его изменения остаются индексированными, ничего не теряется.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Restore version %1</source>
        <translation>Восстановить версию %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Unknown version %1.</source>
        <translation>Неизвестная версия %1.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Some files still have conflicts. Resolve them (or discard them) first, then restore.</source>
        <translation>В некоторых файлах ещё есть конфликты. Сначала разрешите (или отбросьте) их, затем восстановите версию.</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Saving a version</source>
        <translation>Сохранение версии</translation>
    </message>
    <message>
        <location line="+41"/>
        <location filename="../src/git_engine_undo.cpp" line="+514"/>
        <location filename="../src/sqlfmtpanel.cpp" line="+304"/>
        <location line="+41"/>
        <source>Nothing was changed.</source>
        <translation>Ничего не изменено.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Not everything could be put back yet. Undo puts your files, staging and branch back as they were.</source>
        <translation>Пока не всё удалось вернуть. «Отменить» вернёт ваши файлы, индекс и ветку в прежнее состояние.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Put your files, staging and branch back as they were before the restore.</source>
        <translation>Вернуть файлы, индекс и ветку в состояние до восстановления.</translation>
    </message>
    <message>
        <location line="+11"/>
        <location filename="../src/git_engine_undo.cpp" line="-451"/>
        <location line="+81"/>
        <location line="+847"/>
        <source>Couldn&apos;t save a safety copy first, so nothing changed: %1</source>
        <translation>Не удалось сначала сохранить страховочную копию, поэтому ничего не изменилось: %1</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Saving your current files</source>
        <translation>Сохранение текущих файлов</translation>
    </message>
    <message>
        <source>Saved before restoring %1</source>
        <translation type="vanished">Сохранено перед восстановлением %1</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Restoring</source>
        <translation>Восстановление</translation>
    </message>
    <message>
        <source>Restored the version %1</source>
        <translation type="vanished">Восстановлена версия %1</translation>
    </message>
    <message>
        <location line="-3518"/>
        <source>ssh won&apos;t use your SSH key: other people on this computer can read the key file. Choose the key under SSH key and press Make it private (or run chmod 600 on it), then try again.</source>
        <translation>ssh не будет использовать ваш SSH-ключ: другие пользователи этого компьютера могут прочитать файл ключа. Выберите ключ в поле «SSH-ключ», нажмите «Ограничить доступ» (или выполните для него chmod 600), затем повторите попытку.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Sign-in was cancelled. Try again and enter your user name and access token.</source>
        <translation>Вход отменён. Повторите попытку и введите имя пользователя и токен доступа.</translation>
    </message>
    <message>
        <location line="+94"/>
        <source>The server&apos;s SSH key is not the one this computer trusted before. That can mean someone is between you and the server. Don&apos;t go on: ask whoever runs the server whether its key changed.</source>
        <translation>SSH-ключ сервера не тот, которому этот компьютер доверял раньше. Это может значить, что между вами и сервером кто-то есть. Не продолжайте: спросите у того, кто обслуживает сервер, не менялся ли его ключ.</translation>
    </message>
    <message>
        <location line="+3433"/>
        <source>Your files are back as they were in %1, saved as a new version. The versions in between are kept.</source>
        <translation>Ваши файлы снова такие, какими были в %1, и сохранены как новая версия. Промежуточные версии сохраняются.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Go back to your files as they were before the restore.</source>
        <translation>Вернуть файлы в состояние до восстановления.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Stash changes (put aside)</source>
        <translation>Спрятать изменения (отложить)</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>There are no changes to stash.</source>
        <translation>Нет изменений, которые можно спрятать.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+12"/>
        <source>Stash</source>
        <translation>Спрятать изменения</translation>
    </message>
    <message>
        <location line="-5"/>
        <source>Put your changes aside; your files match the last commit now. Pop the stash to bring them back.</source>
        <translation>Ваши изменения отложены; файлы теперь совпадают с последним коммитом. Чтобы вернуть изменения, верните спрятанное (pop).</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Your changes were put in a stash before git stopped. Undo brings them back.</source>
        <translation>Ваши изменения были спрятаны до остановки git. «Отменить» вернёт их.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Bring the stashed changes back (pop).</source>
        <translation>Вернуть спрятанные изменения (pop).</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Pop stash %1 (bring back)</source>
        <translation>Вернуть спрятанное %1 (pop)</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+54"/>
        <location filename="../src/git_engine_extra.cpp" line="-139"/>
        <source>There is no stash %1.</source>
        <translation>Спрятанных изменений %1 нет.</translation>
    </message>
    <message>
        <location line="-37"/>
        <source>Pop stash</source>
        <translation>Возврат спрятанного</translation>
    </message>
    <message>
        <location line="+2"/>
        <location filename="../src/git_engine_extra.cpp" line="+25"/>
        <source>The stash conflicts with your files. It is still kept. Fix the conflicts or Undo to go back.</source>
        <translation>Спрятанные изменения конфликтуют с вашими файлами. Они по-прежнему сохранены. Исправьте конфликты или нажмите «Отменить», чтобы вернуться.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Put your files back as before the pop.</source>
        <translation>Вернуть файлы в состояние до возврата спрятанного.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Brought the stashed changes back into your files and removed the stash.</source>
        <translation>Спрятанные изменения возвращены в файлы и удалены из списка спрятанного.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Put the changes back into the stash.</source>
        <translation>Снова спрятать изменения.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Delete stash %1</source>
        <translation>Удалить спрятанное %1</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Delete stash</source>
        <translation>Удаление спрятанного</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Deleted the stash &quot;%1&quot;. A copy is kept for Undo.</source>
        <translation>Спрятанное «%1» удалено. Копия сохранена для отмены.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Put the stash back.</source>
        <translation>Вернуть спрятанное.</translation>
    </message>
    <message numerus="yes">
        <location line="+39"/>
        <source>%n file(s) have conflicts. Pick a side for each (or edit it), mark it resolved, then Continue. Or Abort, or Undo.</source>
        <translation>
            <numerusform>Конфликт в %n файле. Для каждого выберите сторону (или отредактируйте файл), отметьте как решённый, затем нажмите «Продолжить». Или «Прервать», или «Отменить».</numerusform>
            <numerusform>Конфликты в %n файлах. Для каждого выберите сторону (или отредактируйте файл), отметьте как решённый, затем нажмите «Продолжить». Или «Прервать», или «Отменить».</numerusform>
            <numerusform>Конфликты в %n файлах. Для каждого выберите сторону (или отредактируйте файл), отметьте как решённый, затем нажмите «Продолжить». Или «Прервать», или «Отменить».</numerusform>
        </translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Abort and go back to how things were before.</source>
        <translation>Прервать и вернуть всё как было.</translation>
    </message>
    <message>
        <location line="+9"/>
        <location filename="../src/git_engine_extra.cpp" line="+68"/>
        <source>Already up to date; nothing changed.</source>
        <translation>Уже актуально; ничего не изменилось.</translation>
    </message>
    <message>
        <location line="+9"/>
        <location filename="../src/git_engine_extra.cpp" line="+13"/>
        <source>Move %1 back to %2 (your uncommitted work is kept).</source>
        <translation>Переместить %1 назад на %2 (незафиксированная работа сохраняется).</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Merge %1 into the current branch</source>
        <translation>Слить %1 в текущую ветку</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Unknown branch or commit %1.</source>
        <translation>Неизвестная ветка или коммит %1.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Merge</source>
        <translation>Слияние</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Brought the changes from %1 into this branch.</source>
        <translation>Изменения из %1 перенесены в эту ветку.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Revert %1 (undo it with a new commit)</source>
        <translation>Откатить %1 (отменить новым коммитом)</translation>
    </message>
    <message>
        <location line="+12"/>
        <location filename="../src/git_engine_undo.cpp" line="-487"/>
        <source>Revert</source>
        <translation>Откат</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Made a new commit that undoes %1. History is kept, so this is safe even after a push.</source>
        <translation>Создан новый коммит, отменяющий %1. История сохраняется, поэтому это безопасно даже после отправки.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Copy commit %1 here (cherry-pick)</source>
        <translation>Скопировать коммит %1 сюда (cherry-pick)</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Cherry-pick</source>
        <translation>Копирование коммита</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copied the changes of %1 onto this branch as a new commit.</source>
        <translation>Изменения из %1 скопированы в эту ветку новым коммитом.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Resolve %1 (keep %2)</source>
        <translation>Разрешить %1 (оставить %2)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Choose ours or theirs.</source>
        <translation>Выберите нашу или их версию.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>%1 has no conflict.</source>
        <translation>В %1 нет конфликта.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Couldn&apos;t save a safety copy of %1 first, so nothing changed: %2</source>
        <translation>Не удалось сначала сохранить страховочную копию %1, поэтому ничего не изменилось: %2</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Resolving %1</source>
        <translation>Разрешение %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Kept your version of %1 and marked it resolved.</source>
        <translation>Оставлена ваша версия %1, файл отмечен как решённый.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Took the incoming version of %1 and marked it resolved.</source>
        <translation>Взята входящая версия %1, файл отмечен как решённый.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Put the conflict back in %1, with the file as it was.</source>
        <translation>Вернуть конфликт в %1 и прежнее состояние файла.</translation>
    </message>
    <message numerus="yes">
        <location line="+7"/>
        <source>Mark %n file(s) resolved</source>
        <translation>
            <numerusform>Отметить %n файл как решённый</numerusform>
            <numerusform>Отметить %n файла как решённые</numerusform>
            <numerusform>Отметить %n файлов как решённые</numerusform>
        </translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Marking resolved</source>
        <translation>Отметка решённых</translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>Marked %n file(s) as resolved with their current content.</source>
        <translation>
            <numerusform>%n файл отмечен как решённый с текущим содержимым.</numerusform>
            <numerusform>%n файла отмечены как решённые с текущим содержимым.</numerusform>
            <numerusform>%n файлов отмечены как решённые с текущим содержимым.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Mark them as conflicted again; their content stays as it is.</source>
        <translation>Снова отметить их как конфликтующие; содержимое остаётся как есть.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Create tag %1</source>
        <translation>Создать тег %1</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&quot;%1&quot; can&apos;t be a tag name.</source>
        <translation>«%1» не может быть именем тега.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Tag %1 already exists.</source>
        <translation>Тег %1 уже существует.</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Creating tag %1</source>
        <translation>Создание тега %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Labelled %1 as %2.</source>
        <translation>%1 отмечен тегом %2.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Delete tag %1 again.</source>
        <translation>Снова удалить тег %1.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Delete tag %1</source>
        <translation>Удалить тег %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>There is no tag %1.</source>
        <translation>Тега %1 нет.</translation>
    </message>
    <message>
        <location line="+6"/>
        <location filename="../src/git_engine_undo.cpp" line="-185"/>
        <source>Deleting tag %1</source>
        <translation>Удаление тега %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Deleted tag %1 on this computer.</source>
        <translation>Тег %1 удалён на этом компьютере.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Bring tag %1 back.</source>
        <translation>Вернуть тег %1.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Push tag %1 to %2</source>
        <translation>Отправить тег %1 на %2</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Unknown remote or tag.</source>
        <translation>Неизвестный сервер или тег.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Pushing tag %1</source>
        <translation>Отправка тега %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Uploaded tag %1 to %2.</source>
        <translation>Тег %1 отправлен на %2.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Delete tag %1 from %2.</source>
        <translation>Удалить тег %1 с %2.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Delete the tag from the server</source>
        <translation>Удалить тег с сервера</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Others may already have downloaded it.</source>
        <translation>Возможно, другие уже скачали его.</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Add server %1</source>
        <translation>Добавить сервер %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Use a simple name (like origin) and the repository&apos;s address.</source>
        <translation>Используйте простое имя (например, origin) и адрес репозитория.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Adding server %1</source>
        <translation>Добавление сервера %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>A server named %1 already exists.</source>
        <translation>Сервер с именем %1 уже существует.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>This repository now knows the server %1 as &quot;%2&quot;. Fetch or Push to use it.</source>
        <translation>Теперь этот репозиторий знает сервер %1 как «%2». Чтобы использовать его, нажмите «Получить» или «Отправить».</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Remove server %1 again.</source>
        <translation>Снова удалить сервер %1.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Remove server %1</source>
        <translation>Удалить сервер %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Unknown server %1.</source>
        <translation>Неизвестный сервер %1.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>There is no server named %1.</source>
        <translation>Сервера с именем %1 нет.</translation>
    </message>
    <message>
        <location line="+51"/>
        <location filename="../src/git_engine_undo.cpp" line="+29"/>
        <source>Removing server %1</source>
        <translation>Удаление сервера %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>This repository no longer knows the server %1. Nothing on the server changed.</source>
        <translation>Этот репозиторий больше не знает сервер %1. На сервере ничего не изменилось.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Add server %1 back as it was.</source>
        <translation>Вернуть сервер %1 в прежнем виде.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Rename server %1 to %2</source>
        <translation>Переименовать сервер %1 в %2</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Use a simple name like origin.</source>
        <translation>Используйте простое имя, например origin.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Renaming server %1</source>
        <translation>Переименование сервера %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Server %1 is now called %2.</source>
        <translation>Сервер %1 теперь называется %2.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Rename server %1 back to %2.</source>
        <translation>Переименовать сервер %1 обратно в %2.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Change the address of %1</source>
        <translation>Изменить адрес %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Enter the repository&apos;s address.</source>
        <translation>Введите адрес репозитория.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Changing the address of %1</source>
        <translation>Изменение адреса %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>%1 now points to %2.</source>
        <translation>%1 теперь указывает на %2.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Point %1 back to %2.</source>
        <translation>Снова направить %1 на %2.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Fetch (Check the server for news)</source>
        <translation>Получить (проверить новое на сервере)</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Fetch</source>
        <translation>Получение</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Downloaded what&apos;s new on the servers. Your files and branches didn&apos;t change; Pull to bring changes in.</source>
        <translation>Новое с серверов скачано. Ваши файлы и ветки не изменились; чтобы внести изменения, нажмите «Извлечь».</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Fetch only downloads; nothing of yours changed.</source>
        <translation>«Получить» только скачивает; у вас ничего не изменилось.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Pull (Get latest)</source>
        <translation>Извлечь (взять новое)</translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+174"/>
        <location filename="../src/git_engine_extra.cpp" line="-57"/>
        <source>Unknown server or branch.</source>
        <translation>Неизвестный сервер или ветка.</translation>
    </message>
    <message>
        <location line="-169"/>
        <location line="+47"/>
        <location filename="../src/git_engine_extra.cpp" line="+6"/>
        <source>You&apos;re not on a branch. Switch to a branch first.</source>
        <translation>Вы не на ветке. Сначала переключитесь на ветку.</translation>
    </message>
    <message>
        <location line="-31"/>
        <location filename="../src/git_engine_extra.cpp" line="+19"/>
        <source>This branch isn&apos;t linked to a server branch yet. Push it with &quot;link to server&quot; first, or choose the server and branch to pull.</source>
        <translation>Эта ветка ещё не связана с веткой на сервере. Сначала отправьте её с параметром «связать с сервером» или выберите сервер и ветку для извлечения.</translation>
    </message>
    <message>
        <location line="+4"/>
        <location filename="../src/git_engine_extra.cpp" line="+14"/>
        <source>Pull</source>
        <translation>Извлечение</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Got the latest changes from the server and merged them into your branch.</source>
        <translation>Последние изменения получены с сервера и слиты с вашей веткой.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Push (Upload)</source>
        <translation>Отправить (на сервер)</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>There is no local branch %1 (make a commit first).</source>
        <translation>Локальной ветки %1 нет (сначала сделайте коммит).</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Add a server first (Connect a host), then push.</source>
        <translation>Сначала добавьте сервер («Подключить хостинг»), затем отправляйте.</translation>
    </message>
    <message>
        <location line="+39"/>
        <location filename="../src/git_engine_undo.cpp" line="+178"/>
        <source>Push</source>
        <translation>Отправка</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The server already had everything; nothing was uploaded.</source>
        <translation>На сервере уже всё было; ничего не отправлено.</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Uploaded branch %1 to %2 as a new branch there.</source>
        <translation>Ветка %1 отправлена на %2 как новая ветка.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Uploaded your new commits on %1 to %2 (%3 to %4).</source>
        <translation>Ваши новые коммиты в %1 отправлены на %2 (с %3 на %4).</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>A push can&apos;t be taken back silently. Choose Revert and push (safe), or move the server back.</source>
        <translation>Отправку нельзя тихо отменить. Выберите «Откатить и отправить» (безопасно) или верните сервер назад.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Revert and push (safe)</source>
        <translation>Откатить и отправить (безопасно)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Makes new commits that undo the uploaded ones and uploads them. History is kept, so nobody&apos;s copy breaks.</source>
        <translation>Создаёт новые коммиты, отменяющие отправленные, и отправляет их. История сохраняется, поэтому ни у кого копия не сломается.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Delete the branch from the server</source>
        <translation>Удалить ветку с сервера</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Move the server back</source>
        <translation>Вернуть сервер назад</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Deletes %1 on %2. Anyone who already downloaded it keeps a copy.</source>
        <translation>Удаляет %1 на %2. У тех, кто уже скачал её, останется копия.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Moves %1 on %2 back to %3 with --force-with-lease. Anyone who already downloaded the new commits will have problems; use only if nobody else uses this branch.</source>
        <translation>Возвращает %1 на %2 к %3 с --force-with-lease. У тех, кто уже скачал новые коммиты, возникнут проблемы; используйте, только если этой веткой больше никто не пользуется.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Delete %1 from server %2</source>
        <translation>Удалить %1 с сервера %2</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Deleting %1 from the server</source>
        <translation>Удаление %1 с сервера</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Deleted branch %1 on %2.</source>
        <translation>Ветка %1 на %2 удалена.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Notepatra had no copy of that branch (fetch first next time), so it can&apos;t be put back.</source>
        <translation>У Notepatra не было копии этой ветки (в следующий раз сначала нажмите «Получить»), поэтому её нельзя вернуть.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Upload branch %1 to %2 again at %3.</source>
        <translation>Снова отправить ветку %1 на %2 в состоянии %3.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Clone %1</source>
        <translation>Клонировать %1</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Choose a repository address and an empty or new folder.</source>
        <translation>Выберите адрес репозитория и пустую или новую папку.</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Clone</source>
        <translation>Клонирование</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Downloaded the repository into %1.</source>
        <translation>Репозиторий скачан в %1.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>To undo a clone, delete the folder %1.</source>
        <translation>Чтобы отменить клонирование, удалите папку %1.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Turn on versions for this folder (git init)</source>
        <translation>Включить версии для этой папки (git init)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Choose an existing folder.</source>
        <translation>Выберите существующую папку.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Versions are already on for this folder.</source>
        <translation>Версии для этой папки уже включены.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Turning on versions</source>
        <translation>Включение версий</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>This folder now keeps versions. Nothing is saved yet: save a version to start the timeline.</source>
        <translation>Теперь эта папка хранит версии. Пока ничего не сохранено: сохраните версию, чтобы начать историю.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>To turn versions off again, delete the hidden .git folder in %1.</source>
        <translation>Чтобы снова отключить версии, удалите скрытую папку .git в %1.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Set your name and email</source>
        <translation>Указать имя и email</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Enter your name and an email address.</source>
        <translation>Введите имя и адрес email.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Setting your identity</source>
        <translation>Настройка имени и email</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Your commits will be signed as %1 &lt;%2&gt;.</source>
        <translation>Ваши коммиты будут подписаны как %1 &lt;%2&gt;.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Put back the previous name and email.</source>
        <translation>Вернуть прежние имя и email.</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>Remember me (sign-in)</source>
        <translation>Запомнить меня (вход)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Setting up sign-in</source>
        <translation>Настройка входа</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Git will remember your sign-in in memory for an hour. No keychain helper was found on this computer; nothing is written to disk.</source>
        <translation>Git будет помнить ваш вход в памяти в течение часа. Связка ключей на этом компьютере не найдена; на диск ничего не записывается.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Git will remember your sign-in in this computer&apos;s keychain (%1). Notepatra never stores passwords or tokens itself.</source>
        <translation>Git будет помнить ваш вход в связке ключей этого компьютера (%1). Сам Notepatra никогда не хранит пароли и токены.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Put back the previous sign-in setting.</source>
        <translation>Вернуть прежнюю настройку входа.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Save sign-in in keychain</source>
        <translation>Сохранить вход в связке ключей</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Couldn&apos;t save your sign-in to this computer&apos;s keychain. Your token is still remembered in memory until you quit Notepatra.</source>
        <translation>Не удалось сохранить вход в связке ключей этого компьютера. Токен остаётся в памяти до закрытия Notepatra.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Git saved your sign-in for %1 in this computer&apos;s keychain. Notepatra never stores passwords or tokens itself.</source>
        <translation>Git сохранил ваши данные входа для %1 в связке ключей этого компьютера. Notepatra сам никогда не хранит пароли и токены.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Let ssh choose the SSH key</source>
        <translation>Позволить ssh выбрать SSH-ключ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Use the SSH key %1</source>
        <translation>Использовать SSH-ключ %1</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>%1 isn&apos;t an SSH private key.</source>
        <translation>%1 — не закрытый SSH-ключ.</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>Choosing the SSH key</source>
        <translation>Выбор SSH-ключа</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>ssh chooses the key again for this repository: ssh-agent, ~/.ssh/config, then the usual key files.</source>
        <translation>ssh снова сам выбирает ключ для этого репозитория: ssh-agent, ~/.ssh/config, затем обычные файлы ключей.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>This repository signs in to servers with the SSH key %1, in Notepatra and in your terminal. If the key has a passphrase, Notepatra asks for it when it connects.</source>
        <translation>Этот репозиторий выполняет вход на серверы с SSH-ключом %1 — в Notepatra и в вашем терминале. Если у ключа есть парольная фраза, Notepatra спросит её при подключении.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Put back the previous SSH key setting.</source>
        <translation>Вернуть прежнюю настройку SSH-ключа.</translation>
    </message>
    <message>
        <location filename="../src/git_engine_extra.cpp" line="-94"/>
        <source>Apply stash %1 (keep it)</source>
        <translation>Применить спрятанное %1 (оставить в списке)</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Put your files back as before the apply (the stash stays in the list).</source>
        <translation>Вернуть файлы в состояние до применения (спрятанное остаётся в списке).</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Apply stash</source>
        <translation>Применение спрятанного</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Brought the stashed changes back into your files. The stash is still in the list.</source>
        <translation>Спрятанные изменения возвращены в файлы. Они по-прежнему в списке.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Pull (Get latest, fast-forward only)</source>
        <translation>Извлечь (взять новое, только перемотка)</translation>
    </message>
    <message>
        <location line="+38"/>
        <source>Your branch and the server&apos;s branch have both moved on, so a fast-forward isn&apos;t possible. Nothing changed. Pull with a merge to combine them.</source>
        <translation>И ваша ветка, и ветка на сервере ушли вперёд, поэтому перемотка невозможна. Ничего не изменилось. Чтобы объединить их, извлеките изменения со слиянием.</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Moved %1 forward to the server&apos;s latest commit.</source>
        <translation>%1 перемотана вперёд до последнего коммита на сервере.</translation>
    </message>
    <message>
        <location line="+27"/>
        <location filename="../src/git_engine_undo.cpp" line="+295"/>
        <source>Switch to a branch first.</source>
        <translation>Сначала переключитесь на ветку.</translation>
    </message>
    <message>
        <location line="+5"/>
        <location filename="../src/git_engine_undo.cpp" line="+9"/>
        <source>Select the commits to change.</source>
        <translation>Выберите коммиты, которые нужно изменить.</translation>
    </message>
    <message>
        <location line="+34"/>
        <location filename="../src/git_engine_undo.cpp" line="+23"/>
        <source>Select a continuous run of commits that ends with the newest one.</source>
        <translation>Выберите непрерывный ряд коммитов, заканчивающийся самым новым.</translation>
    </message>
    <message>
        <location line="+14"/>
        <location filename="../src/git_engine_undo.cpp" line="+14"/>
        <source>These commits include a merge. Rewriting merges isn&apos;t supported; pick newer commits.</source>
        <translation>Среди этих коммитов есть слияние. Переписывание слияний не поддерживается; выберите более новые коммиты.</translation>
    </message>
    <message>
        <location line="+28"/>
        <location filename="../src/git_engine_undo.cpp" line="+62"/>
        <source>A squashed commit needs a kept commit before it to join.</source>
        <translation>Объединяемому коммиту нужен предшествующий оставляемый коммит, к которому его присоединить.</translation>
    </message>
    <message>
        <location line="+9"/>
        <location filename="../src/git_engine_undo.cpp" line="+12"/>
        <source>Write the new message for %1.</source>
        <translation>Напишите новое сообщение для %1.</translation>
    </message>
    <message>
        <location line="+8"/>
        <location filename="../src/git_engine_undo.cpp" line="+10"/>
        <source>The very first commit can&apos;t be split.</source>
        <translation>Самый первый коммит нельзя разделить.</translation>
    </message>
    <message>
        <location line="+20"/>
        <location filename="../src/git_engine_undo.cpp" line="+20"/>
        <source>At least one commit must stay.</source>
        <translation>Должен остаться хотя бы один коммит.</translation>
    </message>
    <message numerus="yes">
        <location line="+21"/>
        <source>%n commit(s) after the rewrite.</source>
        <translation>
            <numerusform>После переписывания: %n коммит.</numerusform>
            <numerusform>После переписывания: %n коммита.</numerusform>
            <numerusform>После переписывания: %n коммитов.</numerusform>
        </translation>
    </message>
    <message>
        <location filename="../src/git_engine_undo.cpp" line="-1447"/>
        <source>The previous branch had no commits yet, so Notepatra can&apos;t switch back to it.</source>
        <translation>В предыдущей ветке ещё не было коммитов, поэтому Notepatra не может вернуться на неё.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Switching back</source>
        <translation>Возврат на прежнюю ветку</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Already back at %1.</source>
        <translation>Уже на %1.</translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+250"/>
        <source>Switch back to %1 first, then Undo.</source>
        <translation>Сначала вернитесь на %1, затем нажмите «Отменить».</translation>
    </message>
    <message>
        <location line="-245"/>
        <source>The branch has moved since (newer commits). Undo the newer actions first.</source>
        <translation>С тех пор ветка сдвинулась (появились новые коммиты). Сначала отмените более новые действия.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>These commits are already on the server, so they can&apos;t be taken back quietly. Use Revert instead.</source>
        <translation>Эти коммиты уже на сервере, поэтому их нельзя тихо отменить. Используйте «Откатить».</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Moving back</source>
        <translation>Перемещение назад</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Moved back, but couldn&apos;t put your staged changes back: %1</source>
        <translation>Перемещено назад, но не удалось вернуть индексированные изменения: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Moved %1 back to %2. Uncommitted work was kept.</source>
        <translation>%1 перемещена назад на %2. Незафиксированная работа сохранена.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Restoring settings</source>
        <translation>Восстановление настроек</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Put the previous settings back.</source>
        <translation>Вернуть прежние настройки.</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Putting the staged changes back</source>
        <translation>Возврат индексированных изменений</translation>
    </message>
    <message>
        <location line="+45"/>
        <source>History is back, but some of your changes couldn&apos;t be put back from the safety copy (%1): %2</source>
        <translation>История возвращена, но часть ваших изменений не удалось вернуть из страховочной копии (%1): %2</translation>
    </message>
    <message numerus="yes">
        <location line="+14"/>
        <source>%n file(s) have conflicts. Fix them, mark them resolved, then Continue. Or Abort / Undo to go back.</source>
        <translation>
            <numerusform>Конфликт в %n файле. Исправьте конфликты, отметьте файлы как решённые, затем нажмите «Продолжить». Или «Прервать» / «Отменить», чтобы вернуться.</numerusform>
            <numerusform>Конфликты в %n файлах. Исправьте конфликты, отметьте файлы как решённые, затем нажмите «Продолжить». Или «Прервать» / «Отменить», чтобы вернуться.</numerusform>
            <numerusform>Конфликты в %n файлах. Исправьте конфликты, отметьте файлы как решённые, затем нажмите «Продолжить». Или «Прервать» / «Отменить», чтобы вернуться.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Stopped at %1 so you can split it: its changes are now unstaged. Stage and commit them in parts, then Continue.</source>
        <translation>Остановлено на %1, чтобы вы могли его разделить: его изменения теперь не индексированы. Индексируйте и зафиксируйте их по частям, затем нажмите «Продолжить».</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>The rewrite is paused. Continue when ready, or Abort.</source>
        <translation>Переписывание приостановлено. Когда будете готовы, нажмите «Продолжить» или «Прервать».</translation>
    </message>
    <message>
        <location line="+36"/>
        <source>Choose how to undo this: %1.</source>
        <translation>Выберите, как это отменить: %1.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>%1: %2 Confirm to go ahead.</source>
        <translation>%1: %2 Подтвердите, чтобы продолжить.</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>An undo can&apos;t be undone from here; do the action again if you need it.</source>
        <translation>Отмену нельзя отменить отсюда; при необходимости выполните действие снова.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>The branch has moved since this commit. Undo the newer actions first.</source>
        <translation>С тех пор как был сделан этот коммит, ветка сдвинулась. Сначала отмените более новые действия.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>This commit is already on the server, so it can&apos;t be taken back quietly. Use Revert to undo it with a new commit.</source>
        <translation>Этот коммит уже на сервере, поэтому его нельзя тихо отменить. Используйте «Откатить», чтобы отменить его новым коммитом.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Undo commit</source>
        <translation>Отмена коммита</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Took the commit back. Its changes are staged, so nothing is lost.</source>
        <translation>Коммит отменён. Его изменения индексированы, поэтому ничего не потеряно.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Putting the staging back</source>
        <translation>Возврат индекса</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+43"/>
        <source>Your files, staging and branch are back as they were before the restore.</source>
        <translation>Ваши файлы, индекс и ветка возвращены в состояние до восстановления.</translation>
    </message>
    <message>
        <location line="-36"/>
        <source>Another %1 is in progress now, not the one this entry started. Finish or abort it first.</source>
        <translation>Сейчас идёт другая операция (%1), а не та, которую начала эта запись. Сначала завершите или прервите её.</translation>
    </message>
    <message>
        <location line="+9"/>
        <location line="+921"/>
        <location line="+17"/>
        <source>Abort</source>
        <translation>Прервать</translation>
    </message>
    <message>
        <location line="-915"/>
        <source>Going back before the saved version</source>
        <translation>Возврат к состоянию до сохранённой версии</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Another rebase is in progress now, not this rewrite. Finish or abort it first.</source>
        <translation>Сейчас идёт другое перебазирование, а не это переписывание. Сначала завершите или прервите его.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Abort the rewrite</source>
        <translation>Прервать переписывание</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Stopped the rewrite; history is as before.</source>
        <translation>Переписывание остановлено; история прежняя.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>History is back as it was before the rewrite (%1).</source>
        <translation>История возвращена к состоянию до переписывания (%1).</translation>
    </message>
    <message>
        <location line="+12"/>
        <location line="+44"/>
        <source>Switched back, but couldn&apos;t restore your changes: %1</source>
        <translation>Возврат выполнен, но не удалось восстановить ваши изменения: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Switched back.</source>
        <translation>Возврат на прежнюю ветку выполнен.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Branch %1 has new commits since; delete it yourself if you mean to.</source>
        <translation>С тех пор в ветке %1 появились новые коммиты; если вы действительно этого хотите, удалите её сами.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Branch %1 is already gone.</source>
        <translation>Ветки %1 уже нет.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Deleted branch %1 again.</source>
        <translation>Ветка %1 снова удалена.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Renaming back</source>
        <translation>Обратное переименование</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Branch is called %1 again.</source>
        <translation>Ветка снова называется %1.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>A branch named %1 exists again, so it wasn&apos;t replaced.</source>
        <translation>Ветка с именем %1 снова существует, поэтому она не заменена.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Branch %1 is back at %2.</source>
        <translation>Ветка %1 снова на %2.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Couldn&apos;t restore the staging area: %1</source>
        <translation>Не удалось восстановить индекс: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The staging area is back as it was.</source>
        <translation>Индекс возвращён в прежнее состояние.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>The branch has moved since. Switch back to the commit you were on (%1) first.</source>
        <translation>С тех пор ветка сдвинулась. Сначала вернитесь на коммит, на котором вы были (%1).</translation>
    </message>
    <message>
        <location line="+23"/>
        <location line="+158"/>
        <source>Couldn&apos;t restore the files: %1</source>
        <translation>Не удалось восстановить файлы: %1</translation>
    </message>
    <message>
        <location line="-155"/>
        <source>Brought the discarded changes back.</source>
        <translation>Отброшенные изменения возвращены.</translation>
    </message>
    <message>
        <location line="+14"/>
        <location line="+120"/>
        <source>The branch has moved since. Undo the newer actions first.</source>
        <translation>С тех пор ветка сдвинулась. Сначала отмените более новые действия.</translation>
    </message>
    <message>
        <location line="-96"/>
        <source>Undo reset</source>
        <translation>Отмена сброса</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Moved back, but couldn&apos;t restore your changes: %1</source>
        <translation>Перемещено назад, но не удалось восстановить ваши изменения: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The branch is back at %1.</source>
        <translation>Ветка снова на %1.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>That stash is gone, so there is nothing to bring back.</source>
        <translation>Этих спрятанных изменений больше нет, возвращать нечего.</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Bringing the stash back</source>
        <translation>Восстановление спрятанного</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Your files were left as they were; the stash is still there.</source>
        <translation>Ваши файлы оставлены как были; спрятанное по-прежнему на месте.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Your files could not be put back (%1); the safety copy has them.</source>
        <translation>Не удалось вернуть ваши файлы (%1); они есть в страховочной копии.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Your stashed changes are back in your files, but not staged: what was staged no longer fits. A copy of the stash is kept (%1).</source>
        <translation>Спрятанные изменения возвращены в файлы, но не индексированы: прежнее индексированное состояние больше не подходит. Копия спрятанного сохранена (%1).</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Your stashed changes are back in your files.</source>
        <translation>Спрятанные изменения возвращены в ваши файлы.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The stash had been removed from the list outside Notepatra; it was brought back from the copy Notepatra keeps.</source>
        <translation>Спрятанное было удалено из списка вне Notepatra; оно восстановлено из копии, которую хранит Notepatra.</translation>
    </message>
    <message>
        <location line="+15"/>
        <location line="+27"/>
        <source>Putting the stash back</source>
        <translation>Возврат в спрятанное</translation>
    </message>
    <message>
        <location line="-6"/>
        <source>The changes are back in the stash and your files are as before.</source>
        <translation>Изменения снова спрятаны, а ваши файлы в прежнем состоянии.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>The stash is back (at the top of the list).</source>
        <translation>Спрятанное снова в списке (наверху).</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The merge (or rebase, cherry-pick, revert) is finished, so the conflict can&apos;t come back.</source>
        <translation>Слияние (или перебазирование, cherry-pick, откат) завершено, поэтому конфликт вернуть нельзя.</translation>
    </message>
    <message>
        <location line="+49"/>
        <source>Putting the conflict back</source>
        <translation>Возврат конфликта</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Marked as conflicted again; the files are as you left them.</source>
        <translation>Снова отмечено как конфликт; файлы остались такими, какими вы их оставили.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The conflict is back, with the file as it was before.</source>
        <translation>Конфликт возвращён, файл в прежнем состоянии.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Tag %1 has changed since; it was left alone.</source>
        <translation>Тег %1 с тех пор изменился; он не тронут.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Deleted tag %1 again.</source>
        <translation>Тег %1 снова удалён.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>A tag named %1 exists again, so it wasn&apos;t replaced.</source>
        <translation>Тег с именем %1 снова существует, поэтому он не заменён.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Tag %1 is back.</source>
        <translation>Тег %1 возвращён.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Deleting the tag from the server</source>
        <translation>Удаление тега с сервера</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Deleted tag %1 from %2.</source>
        <translation>Тег %1 удалён с %2.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Server %1 is removed again.</source>
        <translation>Сервер %1 снова удалён.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>A server named %1 exists again, so it was left alone.</source>
        <translation>Сервер с именем %1 снова существует, поэтому он не тронут.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Adding server %1 back</source>
        <translation>Возврат сервера %1</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Server %1 is back with its settings.</source>
        <translation>Сервер %1 возвращён вместе с настройками.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Renaming the server back</source>
        <translation>Обратное переименование сервера</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Server is called %1 again.</source>
        <translation>Сервер снова называется %1.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Restoring the address</source>
        <translation>Восстановление адреса</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>%1 points to %2 again.</source>
        <translation>%1 снова указывает на %2.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Uploading the branch again</source>
        <translation>Повторная отправка ветки</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Branch %1 is back on %2.</source>
        <translation>Ветка %1 снова на %2.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Moving the server back</source>
        <translation>Возврат сервера назад</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Deleted %1 from %2.</source>
        <translation>Удалено: %1 с %2.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>%1 on %2 is back at %3. Your local branch still has the commits; Reset it too if you want them gone here.</source>
        <translation>%1 на %2 снова на %3. В вашей локальной ветке коммиты остались; если хотите убрать их и здесь, сбросьте и её.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Switch to %1 first, then Undo.</source>
        <translation>Сначала переключитесь на %1, затем нажмите «Отменить».</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>The upload contains a merge, which can&apos;t be reverted in one step. Revert the merge commit from History instead.</source>
        <translation>Отправка содержит слияние, которое нельзя откатить за один шаг. Вместо этого откатите коммит слияния из «Истории».</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>You have unsaved changes in files the upload changed (%1). Commit (Save version), stash or discard them first, then Undo.</source>
        <translation>В файлах, которые изменила отправка, есть ваши несохранённые изменения (%1). Сначала сделайте коммит («Сохранить версию»), спрячьте или отбросьте их, затем нажмите «Отменить».</translation>
    </message>
    <message>
        <location line="+35"/>
        <source>The revert commits are made locally; push again when ready.</source>
        <translation>Коммиты отката созданы локально; когда будете готовы, отправьте снова.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Made commits that undo the upload and pushed them. History is kept.</source>
        <translation>Созданы коммиты, отменяющие отправку, и они отправлены. История сохранена.</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>%1 has moved again since; undo the newer actions first.</source>
        <translation>С тех пор %1 снова сдвинулась; сначала отмените более новые действия.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>%1 has commits that are already on the server. Use Revert instead.</source>
        <translation>В %1 есть коммиты, которые уже на сервере. Используйте «Откатить».</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Restoring %1</source>
        <translation>Восстановление %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Branches and tags are back as they were before the command.</source>
        <translation>Ветки и теги возвращены в состояние до команды.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Unknown undo kind %1.</source>
        <translation>Неизвестный тип отмены %1.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Undo: %1</source>
        <translation>Отмена: %1</translation>
    </message>
    <message numerus="yes">
        <location line="+48"/>
        <source>%n file(s) you had deleted are back and were kept, as they have changed since or couldn&apos;t be removed: %1</source>
        <translation>
            <numerusform>%n удалённый вами файл возвращён и сохранён, так как он с тех пор изменился или его не удалось удалить: %1</numerusform>
            <numerusform>%n удалённых вами файла возвращены и сохранены, так как они с тех пор изменились или их не удалось удалить: %1</numerusform>
            <numerusform>%n удалённых вами файлов возвращены и сохранены, так как они с тех пор изменились или их не удалось удалить: %1</numerusform>
        </translation>
    </message>
    <message>
        <location line="+18"/>
        <location line="+65"/>
        <source>Continue</source>
        <translation>Продолжить</translation>
    </message>
    <message>
        <location line="-60"/>
        <location line="+129"/>
        <source>Nothing is in progress.</source>
        <translation>Нет незавершённых операций.</translation>
    </message>
    <message numerus="yes">
        <location line="-102"/>
        <source>%n file(s) still have conflicts. Resolve them first.</source>
        <translation>
            <numerusform>В %n файле ещё есть конфликты. Сначала разрешите их.</numerusform>
            <numerusform>В %n файлах ещё есть конфликты. Сначала разрешите их.</numerusform>
            <numerusform>В %n файлах ещё есть конфликты. Сначала разрешите их.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+51"/>
        <source>Abort and go back to how things were.</source>
        <translation>Прервать и вернуть всё как было.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Finished. %1 is at %2.</source>
        <translation>Готово. %1 на %2.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>This was started outside Notepatra, so the starting point isn&apos;t known.</source>
        <translation>Это было начато вне Notepatra, поэтому начальная точка неизвестна.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Go back to %1, before it all started.</source>
        <translation>Вернуться к %1, до того как всё началось.</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>Stopped and went back to how things were before.</source>
        <translation>Остановлено, всё возвращено как было.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>An abort can&apos;t be undone, but a safety copy of your files was saved (%1).</source>
        <translation>Прерывание нельзя отменить, но страховочная копия ваших файлов сохранена (%1).</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>nothing to save</source>
        <translation>сохранять нечего</translation>
    </message>
    <message numerus="yes">
        <location line="+10"/>
        <source>Rewrite history (%n commit(s))</source>
        <translation>
            <numerusform>Переписать историю (%n коммит)</numerusform>
            <numerusform>Переписать историю (%n коммита)</numerusform>
            <numerusform>Переписать историю (%n коммитов)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+58"/>
        <source>%n of these commits are already on the server. Rewriting them changes history that others may have. Use Revert instead, or confirm to rewrite (you&apos;ll need to push with force-with-lease afterwards).</source>
        <translation>
            <numerusform>%n из этих коммитов уже на сервере. Их переписывание изменит историю, которая может быть у других. Используйте «Откатить» или подтвердите переписывание (потом нужно будет отправить с force-with-lease).</numerusform>
            <numerusform>%n из этих коммитов уже на сервере. Их переписывание изменит историю, которая может быть у других. Используйте «Откатить» или подтвердите переписывание (потом нужно будет отправить с force-with-lease).</numerusform>
            <numerusform>%n из этих коммитов уже на сервере. Их переписывание изменит историю, которая может быть у других. Используйте «Откатить» или подтвердите переписывание (потом нужно будет отправить с force-with-lease).</numerusform>
        </translation>
    </message>
    <message>
        <location line="+88"/>
        <location line="+15"/>
        <source>Couldn&apos;t prepare the rewrite: %1</source>
        <translation>Не удалось подготовить переписывание: %1</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>Put history back as it was before the rewrite (%1).</source>
        <translation>Вернуть историю к состоянию до переписывания (%1).</translation>
    </message>
    <message>
        <location line="+15"/>
        <location line="+33"/>
        <location line="+21"/>
        <source>Rewrite</source>
        <translation>Переписывание</translation>
    </message>
    <message>
        <location line="-52"/>
        <location line="+56"/>
        <source>The rewrite didn&apos;t start; nothing changed.</source>
        <translation>Переписывание не началось; ничего не изменилось.</translation>
    </message>
    <message>
        <location line="-42"/>
        <source>Your uncommitted changes are safe in the newest stash entry; apply it to get them back.</source>
        <translation>Ваши незафиксированные изменения в безопасности в самой новой записи спрятанного; примените её, чтобы вернуть их.</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>The rewrite couldn&apos;t go through, so everything is back as it was.</source>
        <translation>Переписывание не удалось выполнить, поэтому всё возвращено как было.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The rewrite was taken back; nothing changed.</source>
        <translation>Переписывание отменено; ничего не изменилось.</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Rewrote the history of %1. These commits were on the server, so push with force-with-lease to update it. Undo restores the old history.</source>
        <translation>История %1 переписана. Эти коммиты были на сервере, поэтому отправьте с force-with-lease, чтобы обновить его. «Отменить» восстановит прежнюю историю.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Rewrote the history of %1. Undo restores the old history.</source>
        <translation>История %1 переписана. «Отменить» восстановит прежнюю историю.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Rewrote history, but your uncommitted changes conflicted when put back. They are safe in the stash.</source>
        <translation>История переписана, но при возврате ваших незафиксированных изменений возник конфликт. Они в безопасности в спрятанном.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Switched from %1 to %2.</source>
        <translation>Переключено с %1 на %2.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Created tag %1.</source>
        <translation>Создан тег %1.</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Created branch %1.</source>
        <translation>Создана ветка %1.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Deleted tag %1.</source>
        <translation>Удалён тег %1.</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Deleted branch %1.</source>
        <translation>Удалена ветка %1.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Moved %1 from %2 to %3.</source>
        <translation>%1: перемещено с %2 на %3.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Ran in terminal: %1</source>
        <translation>Выполнено в терминале: %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Interrupted: %1</source>
        <translation>Прервано: %1</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Notepatra couldn&apos;t see the repository before and after.</source>
        <translation>Notepatra не смог увидеть репозиторий до и после.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>This command didn&apos;t move any branch or tag, so there is nothing Notepatra can undo for it. File changes are in Changes.</source>
        <translation>Эта команда не сдвинула ни одну ветку или тег, поэтому Notepatra нечего для неё отменять. Изменения файлов — в разделе «Изменения».</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Put branches and tags back as they were before the command.</source>
        <translation>Вернуть ветки и теги в состояние до команды.</translation>
    </message>
</context>
<context>
    <name>GitHistoryModel</name>
    <message>
        <location filename="../src/git_history_model.cpp" line="+290"/>
        <source>Message</source>
        <translation>Сообщение</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Author</source>
        <translation>Автор</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Date</source>
        <translation>Дата</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Commit</source>
        <translation>Коммит</translation>
    </message>
</context>
<context>
    <name>GitHost</name>
    <message>
        <location filename="../src/git_host.cpp" line="+111"/>
        <source>This computer</source>
        <translation>Этот компьютер</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Git server</source>
        <translation>Git-сервер</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>a folder on this computer</source>
        <translation>папка на этом компьютере</translation>
    </message>
</context>
<context>
    <name>GitHttpAuthDialog</name>
    <message>
        <location filename="../src/gittool_dialogs.cpp" line="+577"/>
        <source>Sign in to %1</source>
        <translation>Войти в %1</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Git server</source>
        <translation>Сервер Git</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Enter your user name and personal access token (or password) for %1.</source>
        <translation>Введите имя пользователя и персональный токен доступа (или пароль) для %1.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Enter your user name and personal access token (or password) for %1 (%2).</source>
        <translation>Введите имя пользователя и персональный токен доступа (или пароль) для %1 (%2).</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>User name</source>
        <translation>Имя пользователя</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>optional (%1)</source>
        <translation>необязательно (%1)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>User name:</source>
        <translation>Имя пользователя:</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Access token or password</source>
        <translation>Токен доступа или пароль</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Personal access token or password</source>
        <translation>Персональный токен доступа или пароль</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show</source>
        <translation>Показать</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show the token as you type it.</source>
        <translation>Показывать токен при вводе.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Access token:</source>
        <translation>Токен доступа:</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Open %1&apos;s Access Tokens page</source>
        <translation>Открыть страницу токенов доступа %1</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Remember it until I quit Notepatra (kept in memory only, never saved)</source>
        <translation>Запомнить до выхода из Notepatra (только в памяти, не сохраняется)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Fetch, Pull and Push won&apos;t ask again until you quit. Quitting forgets it.</source>
        <translation>Fetch, Pull и Push не будут спрашивать снова до выхода. При выходе всё забывается.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Save in this computer&apos;s keychain (git credential manager)</source>
        <translation>Сохранить в связке ключей этого компьютера (менеджер учётных данных git)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Hands the token to your system&apos;s git credential manager after sign-in succeeds. Notepatra never writes tokens to disk itself.</source>
        <translation>Передаёт токен в системный менеджер учётных данных git после успешного входа. Notepatra сам никогда не записывает токены на диск.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Cancel</source>
        <translation>Отмена</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Don&apos;t sign in: this connection fails.</source>
        <translation>Не входить: это подключение завершится ошибкой.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sign in</source>
        <translation>Войти</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Hand this user name and token to git for this connection.</source>
        <translation>Передать это имя пользователя и токен git для данного подключения.</translation>
    </message>
    <message>
        <location line="+33"/>
        <source>Paste your personal access token (or type your password).</source>
        <translation>Вставьте персональный токен доступа (или введите пароль).</translation>
    </message>
</context>
<context>
    <name>GitMergeDialog</name>
    <message>
        <location line="+474"/>
        <source>Couldn&apos;t see what %1 brings in: %2</source>
        <translation>Не удалось узнать, что принесёт %1: %2</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Nothing to bring in: %1 already has everything in %2.</source>
        <translation>Переносить нечего: в %1 уже есть всё из %2.</translation>
    </message>
    <message numerus="yes">
        <location line="+9"/>
        <source>This brings in more than %n commit(s), the newest first:</source>
        <translation>
            <numerusform>Будет перенесено больше %n коммита, сначала новые:</numerusform>
            <numerusform>Будет перенесено больше %n коммитов, сначала новые:</numerusform>
            <numerusform>Будет перенесено больше %n коммитов, сначала новые:</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>This brings in %n commit(s):</source>
        <translation>
            <numerusform>Будет перенесён %n коммит:</numerusform>
            <numerusform>Будут перенесены %n коммита:</numerusform>
            <numerusform>Будут перенесены %n коммитов:</numerusform>
        </translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Merge a branch</source>
        <translation>Слияние ветки</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Bring changes into &lt;b&gt;%1&lt;/b&gt; from:</source>
        <translation>Перенести изменения в &lt;b&gt;%1&lt;/b&gt; из:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Branch to merge</source>
        <translation>Ветка для слияния</translation>
    </message>
    <message>
        <location line="+15"/>
        <location line="+5"/>
        <source>Looking at what %1 brings in...</source>
        <translation>Смотрю, что принесёт %1...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Git joins the two lines of work. If both changed the same lines you choose which to keep, and Undo puts things back.</source>
        <translation>Git объединит две линии работы. Если обе изменили одни и те же строки, вы выберете, что оставить, а «Отменить» вернёт всё назад.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Cancel</source>
        <translation>Отмена</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Merge</source>
        <translation>Слить</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Bring the chosen branch&apos;s commits into yours. Undo in Activity takes the merge back.</source>
        <translation>Перенести коммиты выбранной ветки в вашу. «Отменить» в разделе «Действия» отменяет слияние.</translation>
    </message>
</context>
<context>
    <name>GitOfficeDiff</name>
    <message numerus="yes">
        <location filename="../src/git_office_diff.cpp" line="+40"/>
        <source>[%n more character(s) not shown]</source>
        <translation>
            <numerusform>[ещё %n символ не показан]</numerusform>
            <numerusform>[ещё %n символа не показаны]</numerusform>
            <numerusform>[ещё %n символов не показаны]</numerusform>
        </translation>
    </message>
    <message>
        <location line="+84"/>
        <source>Cell</source>
        <translation>Ячейка</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Before</source>
        <translation>До</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>After</source>
        <translation>После</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Change</source>
        <translation>Изменение</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>edited</source>
        <translation>изменено</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>added</source>
        <translation>добавлено</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>removed</source>
        <translation>удалено</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>new sheet</source>
        <translation>новый лист</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>sheet removed</source>
        <translation>лист удалён</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>no cell changed</source>
        <translation>ячейки не изменились</translation>
    </message>
    <message numerus="yes">
        <location line="+0"/>
        <source>%n cell(s) changed</source>
        <translation>
            <numerusform>изменена %n ячейка</numerusform>
            <numerusform>изменены %n ячейки</numerusform>
            <numerusform>изменено %n ячеек</numerusform>
        </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>tab moved, %1</source>
        <translation>вкладка перемещена, %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>renamed, %1</source>
        <translation>переименован, %1</translation>
    </message>
    <message numerus="yes">
        <location line="+24"/>
        <source>%n more changed cell(s) in this sheet are not shown.</source>
        <translation>
            <numerusform>Ещё %n изменённая ячейка этого листа не показана.</numerusform>
            <numerusform>Ещё %n изменённые ячейки этого листа не показаны.</numerusform>
            <numerusform>Ещё %n изменённых ячеек этого листа не показаны.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+8"/>
        <source>%n cell(s) changed in this version.</source>
        <translation>
            <numerusform>В этой версии изменена %n ячейка.</numerusform>
            <numerusform>В этой версии изменены %n ячейки.</numerusform>
            <numerusform>В этой версии изменено %n ячеек.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No cell changed; the sheet tabs were reordered.</source>
        <translation>Ячейки не изменились; изменён порядок вкладок листов.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No cell changed.</source>
        <translation>Ячейки не изменились.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Compares cell values and formulas. Formatting, comments, charts, merged cells and whether a sheet is hidden are not compared; dates show as the number stored in the file.</source>
        <translation>Сравниваются значения и формулы ячеек. Форматирование, примечания, диаграммы, объединённые ячейки и скрытость листов не сравниваются; даты показываются как числа, хранящиеся в файле.</translation>
    </message>
    <message numerus="yes">
        <location line="+14"/>
        <source>%n more sheet(s) are not shown.</source>
        <translation>
            <numerusform>Ещё %n лист не показан.</numerusform>
            <numerusform>Ещё %n листа не показаны.</numerusform>
            <numerusform>Ещё %n листов не показаны.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Showing %1 of %2 changed cells.</source>
        <translation>Показано изменённых ячеек: %1 из %2.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>heading %1</source>
        <translation>заголовок %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>list item</source>
        <translation>элемент списка</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>table row</source>
        <translation>строка таблицы</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>body text</source>
        <translation>основной текст</translation>
    </message>
    <message>
        <location line="+71"/>
        <source>(was %1)</source>
        <translation>(было: %1)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>No paragraph changed.</source>
        <translation>Абзацы не изменились.</translation>
    </message>
    <message numerus="yes">
        <location line="+0"/>
        <source>%n paragraph(s) changed.</source>
        <translation>
            <numerusform>Изменён %n абзац.</numerusform>
            <numerusform>Изменены %n абзаца.</numerusform>
            <numerusform>Изменено %n абзацев.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Compares the body text: paragraphs, headings, lists, tables and text boxes. Headers, footers, footnotes, endnotes, comments and formatting are not compared.</source>
        <translation>Сравнивается основной текст: абзацы, заголовки, списки, таблицы и надписи. Колонтитулы, сноски, концевые сноски, примечания и форматирование не сравниваются.</translation>
    </message>
    <message numerus="yes">
        <location line="+47"/>
        <source>... %n unchanged paragraph(s) ...</source>
        <translation>
            <numerusform>... %n неизменённый абзац ...</numerusform>
            <numerusform>... %n неизменённых абзаца ...</numerusform>
            <numerusform>... %n неизменённых абзацев ...</numerusform>
        </translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Showing %1 of %2 changed paragraphs.</source>
        <translation>Показано изменённых абзацев: %1 из %2.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>One version is a spreadsheet and the other a text document, so they can&apos;t be compared.</source>
        <translation>Одна версия — электронная таблица, а другая — текстовый документ, поэтому их нельзя сравнить.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The file is empty.</source>
        <translation>Файл пуст.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The file is protected with a password, so its contents can&apos;t be compared.</source>
        <translation>Файл защищён паролем, поэтому его содержимое нельзя сравнить.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>This is an old-style .xls or .doc file. Only .xlsx, .ods, .docx and .odt can be compared.</source>
        <translation>Это файл старого формата .xls или .doc. Сравнивать можно только .xlsx, .ods, .docx и .odt.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The file isn&apos;t a Word, Excel or OpenDocument file.</source>
        <translation>Это не файл Word, Excel или OpenDocument.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>This kind of Office file can&apos;t be compared yet.</source>
        <translation>Такой тип файлов Office пока нельзя сравнивать.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The file is too large to compare here.</source>
        <translation>Файл слишком велик для сравнения здесь.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The file is damaged or not a valid Office file.</source>
        <translation>Файл повреждён или не является допустимым файлом Office.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The file couldn&apos;t be compared.</source>
        <translation>Не удалось сравнить файл.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Old version: %1</source>
        <translation>Старая версия: %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>New version: %1</source>
        <translation>Новая версия: %1</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>New binary file, %1 bytes.</source>
        <translation>Новый двоичный файл, байт: %1.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Binary file deleted (it had %1 bytes).</source>
        <translation>Двоичный файл удалён (в нём было байт: %1).</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Binary file changed: %1 bytes before, %2 bytes now.</source>
        <translation>Двоичный файл изменён: байт было %1, теперь %2.</translation>
    </message>
</context>
<context>
    <name>GitPassphraseDialog</name>
    <message>
        <location filename="../src/gittool_dialogs.cpp" line="-805"/>
        <source>Unlock SSH key</source>
        <translation>Разблокировать SSH-ключ</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Your SSH key is locked with a passphrase. Type it so git can sign in to the server.</source>
        <translation>Ваш SSH-ключ защищён парольной фразой. Введите её, чтобы git мог войти на сервер.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Your SSH key is locked with a passphrase. Type it so git can sign in to the server (%1).</source>
        <translation>Ваш SSH-ключ защищён парольной фразой. Введите её, чтобы git мог войти на сервер (%1).</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Passphrase:</source>
        <translation>Парольная фраза:</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Passphrase</source>
        <translation>Парольная фраза</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Show</source>
        <translation>Показать</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show the passphrase as you type it.</source>
        <translation>Показывать парольную фразу при вводе.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Remember it until I quit Notepatra (kept in memory only, never saved)</source>
        <translation>Запомнить до выхода из Notepatra (только в памяти, никогда не сохраняется)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Fetch, Pull and Push won&apos;t ask again until you quit. Quitting forgets it.</source>
        <translation>«Получить», «Извлечь» и «Отправить» больше не будут спрашивать её, пока вы не выйдете из программы. При выходе она забывается.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>This key&apos;s older file format can&apos;t be checked here: if the passphrase is wrong, ssh asks again.</source>
        <translation>Старый формат файла этого ключа здесь проверить нельзя: если парольная фраза неверна, ssh спросит снова.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Cancel</source>
        <translation>Отмена</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Don&apos;t unlock the key: this connection fails.</source>
        <translation>Не разблокировать ключ: это подключение не удастся.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Unlock</source>
        <translation>Разблокировать</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Check the passphrase and hand it to ssh for this connection.</source>
        <translation>Проверить парольную фразу и передать её ssh для этого подключения.</translation>
    </message>
    <message>
        <location line="+35"/>
        <source>Type the key&apos;s passphrase.</source>
        <translation>Введите парольную фразу ключа.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>That passphrase doesn&apos;t unlock this key. Check it (Caps Lock?) and try again.</source>
        <translation>Эта парольная фраза не разблокирует ключ. Проверьте её (Caps Lock?) и повторите попытку.</translation>
    </message>
</context>
<context>
    <name>GitResetDialog</name>
    <message>
        <location line="+1148"/>
        <source>Reset to %1</source>
        <translation>Сброс до %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Move &lt;b&gt;%1&lt;/b&gt; back to commit %2. Commits after it leave the branch (Undo brings them back).</source>
        <translation>Переместить &lt;b&gt;%1&lt;/b&gt; назад на коммит %2. Последующие коммиты уйдут из ветки («Отменить» вернёт их).</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Soft: keep the changes, ready to commit again</source>
        <translation>Мягкий (soft): сохранить изменения, готовые к новому коммиту</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Mixed: keep the changes as unsaved edits</source>
        <translation>Смешанный (mixed): сохранить изменения как несохранённые правки</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Hard: throw the changes away</source>
        <translation>Жёсткий (hard): отбросить изменения</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Hard reset also throws away every change you have not committed. Those can&apos;t be brought back.</source>
        <translation>Жёсткий сброс также отбрасывает все изменения, которые вы не зафиксировали. Их нельзя будет вернуть.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Cancel</source>
        <translation>Отмена</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reset</source>
        <translation>Сбросить</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Move your branch to this commit as chosen above. A copy of your files is kept, so Undo in Activity brings them back.</source>
        <translation>Переместить вашу ветку на этот коммит, как выбрано выше. Копия ваших файлов сохраняется, поэтому «Отменить» в разделе «Действия» вернёт их.</translation>
    </message>
</context>
<context>
    <name>GitRewriteDialog</name>
    <message>
        <location line="-457"/>
        <location line="+52"/>
        <source>Reword</source>
        <translation>Изменить сообщение</translation>
    </message>
    <message>
        <location line="-50"/>
        <location line="+51"/>
        <source>Squash</source>
        <translation>Объединить</translation>
    </message>
    <message>
        <location line="-49"/>
        <location line="+51"/>
        <source>Drop</source>
        <translation>Удалить</translation>
    </message>
    <message>
        <location line="-49"/>
        <location line="+50"/>
        <source>Split</source>
        <translation>Разделить</translation>
    </message>
    <message>
        <location line="-46"/>
        <location line="+41"/>
        <source>Keep</source>
        <translation>Оставить</translation>
    </message>
    <message>
        <location line="-33"/>
        <location line="+131"/>
        <location line="+274"/>
        <source>Rewrite history</source>
        <translation>Переписать историю</translation>
    </message>
    <message>
        <location line="-395"/>
        <source>Change the most recent commits on this branch. Nothing happens until you press Rewrite history, and the whole rewrite can be undone from the activity log.</source>
        <translation>Изменение последних коммитов этой ветки. Ничего не произойдёт, пока вы не нажмёте «Переписать историю», а всё переписывание можно отменить из журнала действий.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Commits (newest first)</source>
        <translation>Коммиты (сначала новые)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Action</source>
        <translation>Действие</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Commit</source>
        <translation>Коммит</translation>
    </message>
    <message>
        <location line="+0"/>
        <location line="+274"/>
        <source>Message</source>
        <translation>Сообщение</translation>
    </message>
    <message>
        <location line="-272"/>
        <source>Commits to rewrite</source>
        <translation>Коммиты для переписывания</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Keep the commit as it is.</source>
        <translation>Оставить коммит как есть.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Change the commit&apos;s message.</source>
        <translation>Изменить сообщение коммита.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Join the commit into the older one below it.</source>
        <translation>Присоединить коммит к более старому под ним.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remove the commit and its changes.</source>
        <translation>Удалить коммит и его изменения.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Stop at this commit with its changes unsaved, so you can save them as several commits, then press Continue.</source>
        <translation>Остановиться на этом коммите, оставив его изменения несохранёнными, чтобы сохранить их несколькими коммитами, затем нажать «Продолжить».</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Move up (newer)</source>
        <translation>Выше (новее)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Move up</source>
        <translation>Вверх</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Move down (older)</source>
        <translation>Ниже (старее)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Move down</source>
        <translation>Вниз</translation>
    </message>
    <message>
        <location line="+19"/>
        <location line="+6"/>
        <source>New message</source>
        <translation>Новое сообщение</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Preview: the new history</source>
        <translation>Предпросмотр: новая история</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Preview of the new history</source>
        <translation>Предпросмотр новой истории</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Rewrite anyway. I will force-push, and everyone else must fetch again.</source>
        <translation>Всё равно переписать. Я выполню принудительную отправку, а всем остальным придётся заново получить изменения.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Revert instead (safe)</source>
        <translation>Вместо этого откатить (безопасно)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Adds new commits that undo the dropped ones; nothing on the server is rewritten.</source>
        <translation>Добавляет новые коммиты, отменяющие удалённые; на сервере ничего не переписывается.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Cancel</source>
        <translation>Отмена</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Rewrite the commits as shown above. Undo in Activity puts the old history back.</source>
        <translation>Переписать коммиты, как показано выше. «Отменить» в разделе «Действия» вернёт старую историю.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>These commits are on a server. Tick the box to rewrite anyway, or use Revert.</source>
        <translation>Эти коммиты есть на сервере. Отметьте флажок, чтобы всё равно переписать, или используйте «Откатить».</translation>
    </message>
    <message>
        <location line="+45"/>
        <source>The oldest commit here has nothing older to join. Select one more commit below it in History first.</source>
        <translation>Самому старому коммиту здесь не к чему присоединиться. Сначала выберите в «Истории» ещё один коммит под ним.</translation>
    </message>
    <message>
        <location line="+112"/>
        <source>Message of the joined commit</source>
        <translation>Сообщение объединённого коммита</translation>
    </message>
    <message>
        <location line="+57"/>
        <source>%1  (split into several commits)</source>
        <translation>%1  (разделить на несколько коммитов)</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>... older history stays as it is</source>
        <translation>... более старая история остаётся как есть</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Some of these commits are already on a server. Rewriting them means a force push, and anyone who has them must fetch again.</source>
        <translation>Некоторые из этих коммитов уже на сервере. Их переписывание означает принудительную отправку, и всем, у кого они есть, придётся заново получить изменения.</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Rewriting...</source>
        <translation>Переписывание...</translation>
    </message>
</context>
<context>
    <name>GitSsh</name>
    <message>
        <location filename="../src/git_ssh.cpp" line="+737"/>
        <source>There is no server key to trust.</source>
        <translation>Ключа сервера нет — доверять нечему.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Couldn&apos;t create the folder %1.</source>
        <translation>Не удалось создать папку %1.</translation>
    </message>
    <message>
        <location line="+17"/>
        <location line="+3"/>
        <source>Couldn&apos;t write %1: %2</source>
        <translation>Не удалось записать %1: %2</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>That isn&apos;t an SSH address.</source>
        <translation>Это не SSH-адрес.</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>ssh-keyscan wasn&apos;t found, so the server&apos;s key couldn&apos;t be read.</source>
        <translation>ssh-keyscan не найден, поэтому прочитать ключ сервера не удалось.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>The server didn&apos;t answer with an SSH key. Check the address and your connection.</source>
        <translation>Сервер не ответил SSH-ключом. Проверьте адрес и подключение.</translation>
    </message>
</context>
<context>
    <name>GitSshKeyDialog</name>
    <message>
        <location filename="../src/gittool_dialogs.cpp" line="-953"/>
        <source>SSH key for this repository</source>
        <translation>SSH-ключ для этого репозитория</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Fetch, Pull and Push over SSH sign in with this key, here and in your terminal (git&apos;s core.sshCommand). You can undo the change in History.</source>
        <translation>«Получить», «Извлечь» и «Отправить» по SSH выполняют вход с этим ключом — здесь и в вашем терминале (core.sshCommand в git). Изменение можно отменить в «Истории».</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Cancel</source>
        <translation>Отмена</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close without changing anything.</source>
        <translation>Закрыть, ничего не меняя.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Use this key</source>
        <translation>Использовать этот ключ</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Save the choice in this repository&apos;s git settings.</source>
        <translation>Сохранить выбор в настройках git этого репозитория.</translation>
    </message>
</context>
<context>
    <name>GitSshKeyPicker</name>
    <message>
        <location line="-493"/>
        <source>SSH key:</source>
        <translation>SSH-ключ:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>SSH key</source>
        <translation>SSH-ключ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The private key git signs in with. The list shows every key in %1; Browse picks one from anywhere else.</source>
        <translation>Закрытый ключ, с которым git выполняет вход. В списке все ключи из %1; «Обзор» позволяет выбрать ключ из любого другого места.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Browse...</source>
        <translation>Обзор...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Choose a private key file from anywhere on this computer.</source>
        <translation>Выбрать файл закрытого ключа в любом месте на этом компьютере.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Make it private</source>
        <translation>Ограничить доступ</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Lets only you read the key file (chmod 600). ssh refuses a key that other people on this computer can read.</source>
        <translation>Делает файл ключа доступным для чтения только вам (chmod 600). ssh отказывается использовать ключ, который могут прочитать другие пользователи этого компьютера.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>This folder doesn&apos;t keep file permissions (a USB stick or a shared drive?). Copy the key into %1 or another folder of yours, then choose it there.</source>
        <translation>Эта папка не хранит права доступа к файлам (флешка или общий диск?). Скопируйте ключ в %1 или другую свою папку, затем выберите его там.</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Let ssh choose (ssh-agent, ~/.ssh/config, the usual key files)</source>
        <translation>Позволить ssh выбрать (ssh-agent, ~/.ssh/config, обычные файлы ключей)</translation>
    </message>
    <message>
        <location line="+8"/>
        <location line="+12"/>
        <source>passphrase</source>
        <translation>парольная фраза</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Choose your SSH private key</source>
        <translation>Выберите закрытый SSH-ключ</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>%1 is the public half. Choose the private key file next to it (the same name without .pub).</source>
        <translation>%1 — это открытая часть. Выберите файл закрытого ключа рядом с ним (то же имя без .pub).</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>%1 isn&apos;t an SSH private key.</source>
        <translation>%1 — не закрытый SSH-ключ.</translation>
    </message>
    <message>
        <location line="+43"/>
        <source>No usual key file (id_ed25519, id_rsa...) in %1. Choose your key above, or create one with Key Gen.</source>
        <translation>В %1 нет обычных файлов ключей (id_ed25519, id_rsa...). Выберите ключ выше или создайте его в «Генераторе паролей».</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>ssh tries the keys in ssh-agent, then %1.</source>
        <translation>ssh пробует ключи из ssh-agent, затем %1.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Locked with a passphrase: Notepatra asks for it when it connects.</source>
        <translation>Защищён парольной фразой: Notepatra спросит её при подключении.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No passphrase.</source>
        <translation>Без парольной фразы.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Other people on this computer can read this key file, so ssh won&apos;t use it. Make it private first.</source>
        <translation>Другие пользователи этого компьютера могут прочитать этот файл ключа, поэтому ssh не будет его использовать. Сначала нажмите «Ограничить доступ».</translation>
    </message>
</context>
<context>
    <name>GitTagDialog</name>
    <message>
        <location line="+1339"/>
        <source>Tag %1</source>
        <translation>Тег для %1</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Name:</source>
        <translation>Имя:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>optional note</source>
        <translation>необязательное описание</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Note:</source>
        <translation>Описание:</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>A tag is a name for this exact version, such as a release number. Push the tag to share it.</source>
        <translation>Тег — это имя для этой конкретной версии, например номер выпуска. Чтобы поделиться тегом, отправьте его.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Cancel</source>
        <translation>Отмена</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Create tag</source>
        <translation>Создать тег</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Name this commit. Push the tag to share it.</source>
        <translation>Дать этому коммиту имя. Чтобы поделиться тегом, отправьте его.</translation>
    </message>
</context>
<context>
    <name>GitTextDialog</name>
    <message>
        <location line="-1565"/>
        <source>Cancel</source>
        <translation>Отмена</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>OK</source>
        <translation>ОК</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Use what you typed above.</source>
        <translation>Использовать то, что вы ввели выше.</translation>
    </message>
</context>
<context>
    <name>GitToolWidget</name>
    <message>
        <location filename="../src/gittool.cpp" line="+343"/>
        <source>just now</source>
        <translation>только что</translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n minute(s) ago</source>
        <translation>
            <numerusform>%n минуту назад</numerusform>
            <numerusform>%n минуты назад</numerusform>
            <numerusform>%n минут назад</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n hour(s) ago</source>
        <translation>
            <numerusform>%n час назад</numerusform>
            <numerusform>%n часа назад</numerusform>
            <numerusform>%n часов назад</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n day(s) ago</source>
        <translation>
            <numerusform>%n день назад</numerusform>
            <numerusform>%n дня назад</numerusform>
            <numerusform>%n дней назад</numerusform>
        </translation>
    </message>
    <message>
        <location line="+7"/>
        <source>terminal</source>
        <translation>терминал</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>MCP</source>
        <translation>MCP</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>button</source>
        <translation>кнопка</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Conflict</source>
        <translation>Конфликт</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>New</source>
        <translation>Новый</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Added</source>
        <translation>Добавлен</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Deleted</source>
        <translation>Удалён</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Renamed</source>
        <translation>Переименован</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copied</source>
        <translation>Скопирован</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Type changed</source>
        <translation>Изменён тип</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Changed</source>
        <translation>Изменён</translation>
    </message>
    <message>
        <location line="+105"/>
        <source>%1 by %2 · %3</source>
        <translation>%1 — автор %2 · %3</translation>
    </message>
    <message>
        <location line="+61"/>
        <source>Cancel</source>
        <translation>Отмена</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Stop the git command that is running now.</source>
        <translation>Остановить выполняемую сейчас команду git.</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Hide this message</source>
        <translation>Скрыть это сообщение</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Hide message</source>
        <translation>Скрыть сообщение</translation>
    </message>
    <message>
        <location line="+94"/>
        <source>Open another folder or repository</source>
        <translation>Открыть другую папку или репозиторий</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open another folder</source>
        <translation>Открыть другую папку</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+1433"/>
        <location line="+4"/>
        <source>Tahni</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Tahni</translation>
    </message>
    <message>
        <location line="-1428"/>
        <source>The branch you&apos;re on. ↑ commits not uploaded yet, ↓ commits on the server you don&apos;t have yet.</source>
        <translation>Ваша текущая ветка. ↑ — коммиты, ещё не отправленные на сервер, ↓ — коммиты на сервере, которых у вас ещё нет.</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+3779"/>
        <source>Fetch</source>
        <translation>Получить</translation>
    </message>
    <message>
        <location line="-3778"/>
        <source>Check the server for new commits without changing your files (git fetch).</source>
        <translation>Проверить, есть ли на сервере новые коммиты, не меняя ваши файлы (git fetch).</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Pull (Get latest)</source>
        <translation>Извлечь (взять новое)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+2072"/>
        <source>Download the server&apos;s new commits and merge them into this branch (git pull).</source>
        <translation>Скачать новые коммиты с сервера и слить их с этой веткой (git pull).</translation>
    </message>
    <message>
        <location line="-2069"/>
        <location line="+205"/>
        <location line="+1855"/>
        <source>Push (Upload)</source>
        <translation>Отправить (на сервер)</translation>
    </message>
    <message>
        <location line="-2059"/>
        <location line="+2062"/>
        <source>Upload your saved versions (commits) to the server (git push).</source>
        <translation>Отправить сохранённые версии (коммиты) на сервер (git push).</translation>
    </message>
    <message>
        <location line="-2060"/>
        <source>Merge...</source>
        <translation>Слить...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Bring another branch&apos;s changes into this one (git merge).</source>
        <translation>Перенести изменения из другой ветки в эту (git merge).</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Clone...</source>
        <translation>Клонировать...</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+1172"/>
        <source>Copy a repository from a server onto this computer (git clone).</source>
        <translation>Скопировать репозиторий с сервера на этот компьютер (git clone).</translation>
    </message>
    <message>
        <location line="-1167"/>
        <source>Simple</source>
        <translation>Простой</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Simple: save versions and bring old ones back.</source>
        <translation>Простой: сохраняйте версии и возвращайте старые.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Full</source>
        <translation>Полный</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Full: branches, history, remotes, tags and more.</source>
        <translation>Полный: ветки, история, серверы, теги и не только.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Guide</source>
        <translation>Пошагово</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Step by step: your name, a host, the first commit and the first push.</source>
        <translation>Пошагово: ваше имя, хостинг, первый коммит и первая отправка.</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+280"/>
        <source>Terminal</source>
        <translation>Терминал</translation>
    </message>
    <message>
        <location line="-279"/>
        <source>Show or hide your own terminal, open in this repository.</source>
        <translation>Показать или скрыть собственный терминал, открытый в этом репозитории.</translation>
    </message>
    <message>
        <location line="+10"/>
        <location line="+616"/>
        <source>More</source>
        <translation>Ещё</translation>
    </message>
    <message>
        <location line="-615"/>
        <location line="+616"/>
        <source>The buttons that do not fit in this window</source>
        <translation>Кнопки, которые не помещаются в этом окне</translation>
    </message>
    <message>
        <location line="-610"/>
        <source>Read the repository again</source>
        <translation>Перечитать репозиторий</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Refresh</source>
        <translation>Обновить</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Open a folder</source>
        <translation>Открыть папку</translation>
    </message>
    <message>
        <location line="+45"/>
        <source>Tell git who you are</source>
        <translation>Представьтесь git</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Your name and email go on every commit you make.</source>
        <translation>Ваши имя и email добавляются к каждому вашему коммиту.</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+1"/>
        <source>Your name</source>
        <translation>Ваше имя</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>you@example.com</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>you@example.com</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Your email</source>
        <translation>Ваш email</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save</source>
        <translation>Сохранить</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Saves your name and email for all your repositories (git config --global).</source>
        <translation>Сохраняет ваши имя и email для всех ваших репозиториев (git config --global).</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Connect a host</source>
        <translation>Подключить хостинг</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Make an empty repository on your host, then paste its address.</source>
        <translation>Создайте пустой репозиторий на хостинге, затем вставьте его адрес.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Host</source>
        <translation>Хостинг</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Create repository</source>
        <translation>Создать репозиторий</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Opens the host&apos;s &quot;new repository&quot; page in your browser.</source>
        <translation>Открывает в браузере страницу «новый репозиторий» на хостинге.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+263"/>
        <source>Connect...</source>
        <translation>Подключить...</translation>
    </message>
    <message>
        <location line="-263"/>
        <source>Paste the new repository&apos;s address.</source>
        <translation>Вставьте адрес нового репозитория.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Save your first version</source>
        <translation>Сохраните первую версию</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Tick the files, write what you did, press Commit.</source>
        <translation>Отметьте файлы, опишите, что вы сделали, и нажмите «Коммит».</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Go to changes</source>
        <translation>К изменениям</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Shows the files you changed.</source>
        <translation>Показывает изменённые вами файлы.</translation>
    </message>
    <message>
        <location line="+7"/>
        <location line="+291"/>
        <location line="+2396"/>
        <location line="+77"/>
        <source>Turn on versions for this folder first.</source>
        <translation>Сначала включите версии для этой папки.</translation>
    </message>
    <message>
        <location line="-2756"/>
        <source>Upload it (push)</source>
        <translation>Отправить (push)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sends your commits to the host so they&apos;re safe and shareable.</source>
        <translation>Отправляет коммиты на хостинг, чтобы они были в сохранности и ими можно было делиться.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Upload your commits to the server (git push).</source>
        <translation>Отправить ваши коммиты на сервер (git push).</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Words you will see: a commit is a saved version · push uploads your versions · pull downloads other people&apos;s · a branch is a separate line of work you can merge back. Hover any button to see what it does.</source>
        <translation>Термины, которые вы увидите: коммит — сохранённая версия · «отправить» (push) выгружает ваши версии · «извлечь» (pull) скачивает версии других · ветка — отдельная линия работы, которую потом можно слить обратно. Наведите указатель на любую кнопку, чтобы узнать, что она делает.</translation>
    </message>
    <message>
        <location line="+21"/>
        <location line="+28"/>
        <location line="+3"/>
        <location line="+2058"/>
        <location line="+4"/>
        <source>Abort</source>
        <translation>Прервать</translation>
    </message>
    <message>
        <location line="-2093"/>
        <source>Stop and put everything back as it was before.</source>
        <translation>Остановить и вернуть всё как было.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+2082"/>
        <location line="+4"/>
        <location line="+4"/>
        <source>Continue</source>
        <translation>Продолжить</translation>
    </message>
    <message>
        <location line="-2090"/>
        <source>Finish once every conflict is resolved.</source>
        <translation>Завершить, когда все конфликты будут разрешены.</translation>
    </message>
    <message numerus="yes">
        <location line="+10"/>
        <source>%n file(s) still have conflicts. Keep mine, keep theirs, or edit the file and press Mark resolved.</source>
        <translation>
            <numerusform>В %n файле ещё есть конфликты. Оставьте свою версию, их версию или отредактируйте файл и нажмите «Отметить решённым».</numerusform>
            <numerusform>В %n файлах ещё есть конфликты. Оставьте свою версию, их версию или отредактируйте файл и нажмите «Отметить решённым».</numerusform>
            <numerusform>В %n файлах ещё есть конфликты. Оставьте свою версию, их версию или отредактируйте файл и нажмите «Отметить решённым».</numerusform>
        </translation>
    </message>
    <message>
        <source>Stop and put the files back as they were before it started?</source>
        <translation type="vanished">Остановить и вернуть файлы в состояние до начала?</translation>
    </message>
    <message>
        <location line="+274"/>
        <source>Branches, remotes, tags and stashes</source>
        <translation>Ветки, серверы, теги и спрятанное</translation>
    </message>
    <message>
        <location line="+39"/>
        <location line="+1"/>
        <source>New branch name</source>
        <translation>Имя новой ветки</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Create</source>
        <translation>Создать</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Make a new branch from where you are now and switch to it.</source>
        <translation>Создать новую ветку от текущего места и переключиться на неё.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>+ Add remote</source>
        <translation>+ Добавить сервер</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Connect this repository to a server (GitHub, GitLab, ...).</source>
        <translation>Подключить этот репозиторий к серверу (GitHub, GitLab, ...).</translation>
    </message>
    <message>
        <location line="+9"/>
        <location line="+1"/>
        <source>Stash note</source>
        <translation>Описание спрятанного</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Stash</source>
        <translation>Спрятать</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Put your uncommitted changes aside so the files are clean; Pop brings them back (git stash).</source>
        <translation>Отложить незафиксированные изменения, чтобы файлы стали чистыми; «Вернуть» возвращает их (git stash).</translation>
    </message>
    <message>
        <location line="-288"/>
        <location line="+326"/>
        <location line="+40"/>
        <source>History</source>
        <translation>История</translation>
    </message>
    <message>
        <location line="-29"/>
        <location line="+3314"/>
        <source>Reword...</source>
        <translation>Изменить сообщение...</translation>
    </message>
    <message>
        <location line="-3314"/>
        <source>Change the message of the selected commits.</source>
        <translation>Изменить сообщение выбранных коммитов.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+3313"/>
        <source>Squash...</source>
        <translation>Объединить...</translation>
    </message>
    <message>
        <location line="-3313"/>
        <source>Join the selected commits into one.</source>
        <translation>Объединить выбранные коммиты в один.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+3312"/>
        <source>Drop...</source>
        <translation>Удалить...</translation>
    </message>
    <message>
        <location line="-3312"/>
        <source>Remove the selected commits from this branch.</source>
        <translation>Удалить выбранные коммиты из этой ветки.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Reorder or split...</source>
        <translation>Переставить или разделить...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Move commits up or down, or split one into several. Shows the new history before anything changes.</source>
        <translation>Переместить коммиты вверх или вниз или разделить один на несколько. Новая история показывается до каких-либо изменений.</translation>
    </message>
    <message>
        <location line="-341"/>
        <location line="+453"/>
        <location line="+1493"/>
        <source>Changes</source>
        <translation>Изменения</translation>
    </message>
    <message>
        <location line="-1490"/>
        <source>Tick all</source>
        <translation>Отметить все</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Include every changed file in the next commit (git add -A).</source>
        <translation>Включить все изменённые файлы в следующий коммит (git add -A).</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Untick all</source>
        <translation>Снять все</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Include nothing yet (git reset).</source>
        <translation>Пока ничего не включать (git reset).</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Discard all...</source>
        <translation>Отбросить все...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Throw away every uncommitted change. Notepatra keeps a copy first, so Undo brings them back.</source>
        <translation>Отбросить все незафиксированные изменения. Notepatra сначала сохраняет копию, поэтому «Отменить» вернёт их.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Discard all changes</source>
        <translation>Отбросить все изменения</translation>
    </message>
    <message>
        <source>Throw away every change you have not committed, new files included? Notepatra keeps a copy first, so Undo in the activity log brings them back.</source>
        <translation type="vanished">Отбросить все незафиксированные изменения, включая новые файлы? Notepatra сначала сохраняет копию, поэтому «Отменить» в журнале действий вернёт их.</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+3192"/>
        <source>Discard</source>
        <translation>Отбросить</translation>
    </message>
    <message>
        <location line="-3181"/>
        <source>Changed files</source>
        <translation>Изменённые файлы</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+132"/>
        <location line="+205"/>
        <source>File</source>
        <translation>Файл</translation>
    </message>
    <message>
        <location line="-337"/>
        <source>Status</source>
        <translation>Состояние</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Ticked files go into the next commit. Click a file to see what changed.</source>
        <translation>Отмеченные файлы попадут в следующий коммит. Щёлкните файл, чтобы увидеть изменения.</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>Describe what you changed</source>
        <translation>Опишите, что вы изменили</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Commit message</source>
        <translation>Сообщение коммита</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Commit &amp;&amp; Push</source>
        <translation>Коммит &amp;&amp; отправка</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save a version and upload it to the server in one go.</source>
        <translation>Сохранить версию и сразу отправить её на сервер.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Save the ticked files as a new version with your message (git commit). Nothing ticked: every change goes in. %1 in the message does the same.</source>
        <translation>Сохранить отмеченные файлы как новую версию с вашим сообщением (git commit). Если ничего не отмечено, войдут все изменения. %1 в поле сообщения делает то же самое.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Commit (Save version)</source>
        <translation>Коммит (сохранить версию)</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Commit</source>
        <translation>Коммит</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Select a commit in History to see who changed what.</source>
        <translation>Выберите коммит в «Истории», чтобы увидеть, кто что изменил.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Files in this commit</source>
        <translation>Файлы в этом коммите</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Click a file to compare it with the version before.</source>
        <translation>Щёлкните файл, чтобы сравнить его с предыдущей версией.</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Checkout</source>
        <translation>Перейти</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Look at the files exactly as they were in this commit.</source>
        <translation>Посмотреть файлы точно такими, какими они были в этом коммите.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+2976"/>
        <source>Revert</source>
        <translation>Откатить</translation>
    </message>
    <message>
        <location line="-2975"/>
        <source>Add a new commit that undoes this one. Safe for commits already on a server.</source>
        <translation>Добавить новый коммит, отменяющий этот. Безопасно для коммитов, которые уже на сервере.</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+2978"/>
        <source>Cherry-pick</source>
        <translation>Перенести</translation>
    </message>
    <message>
        <location line="-2978"/>
        <source>Copy this commit&apos;s changes onto your branch.</source>
        <translation>Скопировать изменения этого коммита в вашу ветку.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Tag...</source>
        <translation>Тег...</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Give this commit a name, such as v1.0.</source>
        <translation>Дать этому коммиту имя, например v1.0.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Reset here...</source>
        <translation>Сбросить сюда...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Move your branch back to this commit (soft, mixed or hard).</source>
        <translation>Переместить вашу ветку назад на этот коммит (soft, mixed или hard).</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Check out %1</source>
        <translation>Перейти на %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Your files will show this old version, outside any branch. Switch back to a branch to keep working, or create a branch here.</source>
        <translation>Ваши файлы покажут эту старую версию вне какой-либо ветки. Чтобы продолжить работу, вернитесь на ветку или создайте ветку здесь.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+2739"/>
        <location line="+138"/>
        <source>Check out</source>
        <translation>Перейти</translation>
    </message>
    <message>
        <location line="-2837"/>
        <source>HEAD</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>HEAD</translation>
    </message>
    <message>
        <location line="+43"/>
        <source>Save a version whenever you like. Compare any two, or bring an old one back. Word and Excel files show what changed inside them.</source>
        <translation>Сохраняйте версию, когда захотите. Сравнивайте любые две или возвращайте старую. Для файлов Word и Excel видно, что изменилось внутри.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>What did you change? (optional)</source>
        <translation>Что вы изменили? (необязательно)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Version note</source>
        <translation>Описание версии</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save a version</source>
        <translation>Сохранить версию</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Saves every file in this folder as a new version.</source>
        <translation>Сохраняет все файлы этой папки как новую версию.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Saved versions</source>
        <translation>Сохранённые версии</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>See changes</source>
        <translation>Посмотреть изменения</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Show what changed in this version.</source>
        <translation>Показать, что изменилось в этой версии.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+2196"/>
        <source>Restore this version</source>
        <translation>Восстановить эту версию</translation>
    </message>
    <message>
        <location line="-2195"/>
        <source>Bring every file back to this version. Your current state is saved as a version first, so nothing is lost.</source>
        <translation>Вернуть все файлы к этой версии. Текущее состояние сначала сохраняется как версия, поэтому ничего не теряется.</translation>
    </message>
    <message>
        <location line="+29"/>
        <location line="+5"/>
        <source>Files in this version</source>
        <translation>Файлы в этой версии</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Change</source>
        <translation>Изменение</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Click a file to see what changed.</source>
        <translation>Щёлкните файл, чтобы увидеть изменения.</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Keep versions of your work</source>
        <translation>Храните версии своей работы</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Turn on versions for this folder</source>
        <translation>Включить версии для этой папки</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Starts keeping versions of this folder (git init). Nothing is uploaded anywhere.</source>
        <translation>Начинает хранить версии этой папки (git init). Ничего никуда не отправляется.</translation>
    </message>
    <message>
        <location line="-732"/>
        <location line="+735"/>
        <source>Clone a repository...</source>
        <translation>Клонировать репозиторий...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open another folder...</source>
        <translation>Открыть другую папку...</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Pick a different folder.</source>
        <translation>Выбрать другую папку.</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Back</source>
        <translation>Назад</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Back to the list</source>
        <translation>Назад к списку</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>What changed</source>
        <translation>Что изменилось</translation>
    </message>
    <message>
        <location line="+23"/>
        <location line="+40"/>
        <source>Git activity</source>
        <translation>Действия Git</translation>
    </message>
    <message>
        <location line="-39"/>
        <location line="+2"/>
        <source>what the buttons ran, and what it did</source>
        <translation>что запускали кнопки и к чему это привело</translation>
    </message>
    <message>
        <location line="-1354"/>
        <location line="+1362"/>
        <location line="+30"/>
        <location line="+2207"/>
        <location line="+136"/>
        <location line="+13"/>
        <location line="+5"/>
        <source>Undo</source>
        <translation>Отменить</translation>
    </message>
    <message>
        <location line="-4207"/>
        <source>What you can do with this row (the same menu as a right-click)</source>
        <translation>Что можно сделать с этой строкой (то же меню, что по правому щелчку)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Row menu</source>
        <translation>Меню строки</translation>
    </message>
    <message>
        <location line="+453"/>
        <source>Put things back as they were before this. You type the word undo to confirm.</source>
        <translation>Вернуть всё как было до этого. Для подтверждения нужно ввести слово «отменить».</translation>
    </message>
    <message>
        <location line="+377"/>
        <source>Stop and put the files back as they were before it started? The merge or rebase can&apos;t be picked up again afterwards.</source>
        <translation>Остановить и вернуть файлы в состояние до начала? Слияние или перебазирование потом не продолжить.</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Every version saved, newest first, with its branches. Select one to see what it changed.</source>
        <translation>Все сохранённые версии, сначала новые, с их ветками. Выберите версию, чтобы увидеть её изменения.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The files you changed since the last version: tick them, say what you did, Commit.</source>
        <translation>Файлы, изменённые с последней версии: отметьте их, опишите, что сделали, и нажмите «Коммит».</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Branches</source>
        <translation>Ветки</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Branches, servers, tags and stashes. Right-click one for what you can do with it.</source>
        <translation>Ветки, серверы, теги и спрятанное. Щёлкните элемент правой кнопкой, чтобы увидеть, что с ним можно сделать.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Connect</source>
        <translation>Подключение</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Where this repository syncs: the server&apos;s address, your SSH key, cloning.</source>
        <translation>Где синхронизируется этот репозиторий: адрес сервера, ваш SSH-ключ, клонирование.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Your own terminal, open in this repository.</source>
        <translation>Ваш собственный терминал, открытый в этом репозитории.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Activity</source>
        <translation>Действия</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>What every button ran and what it did, with Undo for each.</source>
        <translation>Что запускала каждая кнопка и к чему это привело; у каждого действия есть «Отменить».</translation>
    </message>
    <message>
        <location line="+11"/>
        <location line="+69"/>
        <source>Focus</source>
        <translation>Фокус</translation>
    </message>
    <message>
        <source>Give this task the whole tab: the bar above and the guide go (Ctrl+Alt+F; Esc brings them back).</source>
        <translation type="vanished">Отдать этой задаче всю вкладку: панель сверху и «Пошагово» скрываются (Ctrl+Alt+F; Esc возвращает их).</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Leave focus</source>
        <translation>Выйти из фокуса</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>Where this repository syncs</source>
        <translation>Где синхронизируется этот репозиторий</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Add a server, or change one, and test that you can sign in.</source>
        <translation>Добавить или изменить сервер и проверить, что вы можете войти.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Choose the SSH key this repository signs in with: any key file, in any folder.</source>
        <translation>Выбрать SSH-ключ, с которым этот репозиторий входит на сервер: любой файл ключа в любой папке.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copy a repository from a server to a folder you choose.</source>
        <translation>Скопировать репозиторий с сервера в выбранную вами папку.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>More for each server (change its address, rename, remove, open it in the browser) is in Branches: right-click the server.</source>
        <translation>Остальные действия с сервером (изменить адрес, переименовать, убрать, открыть в браузере) — в разделе «Ветки»: щёлкните сервер правой кнопкой.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Not connected to a server yet. Connect... adds one, so you can upload (push) and get the latest (pull).</source>
        <translation>Сервер пока не подключён. «Подключить...» добавит его, чтобы можно было отправлять изменения (push) и брать новое (pull).</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>%1 to get, %2 to upload</source>
        <translation>%1 — для получения, %2 — для отправки</translation>
    </message>
    <message>
        <location line="+307"/>
        <source>Throw away every change you have not committed, new files included? Notepatra keeps a copy for at least 14 days, so Undo in Activity brings them back.</source>
        <translation>Отбросить все незафиксированные изменения, включая новые файлы? Notepatra хранит копию не меньше 14 дней, поэтому «Отменить» в разделе «Действия» вернёт их.</translation>
    </message>
    <message>
        <location line="+464"/>
        <source>Put things back as they were before the selected action.</source>
        <translation>Вернуть всё в состояние до выбранного действия.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Show the activity log and the terminal</source>
        <translation>Показать журнал действий и терминал</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Time</source>
        <translation>Время</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>What</source>
        <translation>Что</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>From</source>
        <translation>Источник</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Result</source>
        <translation>Результат</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Commands and output</source>
        <translation>Команды и вывод</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Select an action to see the exact commands, their output, and what it did.</source>
        <translation>Выберите действие, чтобы увидеть точные команды, их вывод и результат.</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Your terminal</source>
        <translation>Ваш терминал</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+2"/>
        <source>type any command; the panels above follow along</source>
        <translation>введите любую команду; панели выше будут обновляться</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>opening...</source>
        <translation>открытие...</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Git is not installed on this computer. Install it from git-scm.com, then open this tab again.</source>
        <translation>Git не установлен на этом компьютере. Установите его с git-scm.com, затем снова откройте эту вкладку.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open a file from a project, or choose a folder.</source>
        <translation>Откройте файл из проекта или выберите папку.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 is your home folder. Choose a project folder inside it to keep versions of.</source>
        <translation>%1 — ваша домашняя папка. Выберите внутри неё папку проекта, версии которой нужно хранить.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 doesn&apos;t keep versions yet. Turn them on to save versions of your files and bring old ones back; nothing is uploaded unless you connect a server.</source>
        <translation>%1 пока не хранит версии. Включите их, чтобы сохранять версии файлов и возвращать старые; ничего не отправляется, пока вы не подключите сервер.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>no versions yet</source>
        <translation>версий пока нет</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Tahni · %1</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Tahni · %1</translation>
    </message>
    <message numerus="yes">
        <location line="+70"/>
        <source>%n commit(s) loaded, more as you scroll</source>
        <translation>
            <numerusform>Загружен %n коммит, остальные — при прокрутке</numerusform>
            <numerusform>Загружено %n коммита, остальные — при прокрутке</numerusform>
            <numerusform>Загружено %n коммитов, остальные — при прокрутке</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n commit(s)</source>
        <translation>
            <numerusform>%n коммит</numerusform>
            <numerusform>%n коммита</numerusform>
            <numerusform>%n коммитов</numerusform>
        </translation>
    </message>
    <message>
        <location line="+202"/>
        <source>Make the window taller to see this step&apos;s buttons.</source>
        <translation>Увеличьте высоту окна, чтобы увидеть кнопки этого шага.</translation>
    </message>
    <message>
        <location line="+328"/>
        <source>Git couldn&apos;t read this repository. Was the folder moved or deleted?</source>
        <translation>Git не удалось прочитать этот репозиторий. Возможно, папку переместили или удалили?</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Git couldn&apos;t read this repository: %1</source>
        <translation>Git не удалось прочитать этот репозиторий: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>No versions saved yet. Press Save a version to keep the first one.</source>
        <translation>Сохранённых версий пока нет. Нажмите «Сохранить версию», чтобы сохранить первую.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Nothing changed since the last version.</source>
        <translation>С последней версии ничего не изменилось.</translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n file(s) changed since the last version.</source>
        <translation>
            <numerusform>С последней версии изменился %n файл.</numerusform>
            <numerusform>С последней версии изменились %n файла.</numerusform>
            <numerusform>С последней версии изменилось %n файлов.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Versions of %1</source>
        <translation>Версии %1</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>no branch (%1)</source>
        <translation>без ветки (%1)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>(not on a server yet)</source>
        <translation>(ещё не на сервере)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Publish branch</source>
        <translation>Опубликовать ветку</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Upload this branch to the server for the first time (git push -u).</source>
        <translation>Впервые отправить эту ветку на сервер (git push -u).</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>This branch isn&apos;t connected to a server branch yet. Publish it first.</source>
        <translation>Эта ветка ещё не связана с веткой на сервере. Сначала опубликуйте её.</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>Local branches</source>
        <translation>Локальные ветки</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>local only</source>
        <translation>только локально</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 is only on this computer. Right-click &gt; Publish to upload it.</source>
        <translation>%1 есть только на этом компьютере. Чтобы отправить её, щёлкните правой кнопкой &gt; «Опубликовать».</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>%1 follows %2. Click to switch to it.</source>
        <translation>%1 следует за %2. Щёлкните, чтобы переключиться на неё.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>You&apos;re on %1.</source>
        <translation>Вы на %1.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Remotes</source>
        <translation>Серверы</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>%1 on the server. Double-click to work on it here.</source>
        <translation>%1 на сервере. Дважды щёлкните, чтобы работать с ней здесь.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>No server yet</source>
        <translation>Сервера пока нет</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Tags</source>
        <translation>Теги</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Stashes</source>
        <translation>Спрятанное</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Right-click it, or press Enter, to Pop (bring back) or Drop (throw away).</source>
        <translation>Щёлкните правой кнопкой или нажмите Enter, чтобы вернуть (pop) или удалить (drop).</translation>
    </message>
    <message>
        <location line="+59"/>
        <location line="+239"/>
        <source>Renamed from %1</source>
        <translation>Переименован из %1</translation>
    </message>
    <message>
        <location line="-231"/>
        <source>Changes: couldn&apos;t be read</source>
        <translation>Изменения: не удалось прочитать</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Changes: none, everything is saved</source>
        <translation>Изменения: нет, всё сохранено</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+2"/>
        <source>Changes (%1)</source>
        <translation>Изменения (%1)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>this version (no branch is checked out)</source>
        <translation>этой версии (вы не на ветке)</translation>
    </message>
    <message numerus="yes">
        <location line="+5"/>
        <source>Commit will save %n changed file(s) as a new version on %1.</source>
        <translation>
            <numerusform>«Коммит» сохранит %n изменённый файл как новую версию в %1.</numerusform>
            <numerusform>«Коммит» сохранит %n изменённых файла как новую версию в %1.</numerusform>
            <numerusform>«Коммит» сохранит %n изменённых файлов как новую версию в %1.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>Commit will save %n ticked file(s) as a new version on %1; the other changes stay as they are.</source>
        <translation>
            <numerusform>«Коммит» сохранит %n отмеченный файл как новую версию в %1; остальные изменения останутся как есть.</numerusform>
            <numerusform>«Коммит» сохранит %n отмеченных файла как новую версию в %1; остальные изменения останутся как есть.</numerusform>
            <numerusform>«Коммит» сохранит %n отмеченных файлов как новую версию в %1; остальные изменения останутся как есть.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Commit and Push also uploads it to %1. Nothing is lost: Undo takes a commit back.</source>
        <translation>«Коммит и отправка» также отправит её на %1. Ничего не теряется: коммит можно отменить кнопкой «Отменить».</translation>
    </message>
    <message>
        <location line="+44"/>
        <source>Merging into %1</source>
        <translation>Слияние в %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Merging %1 into %2</source>
        <translation>Слияние %1 в %2</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Continue merge</source>
        <translation>Продолжить слияние</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Abort merge</source>
        <translation>Прервать слияние</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>History rewrite paused, so you can split a commit: save the pieces as commits, then Continue</source>
        <translation>Переписывание истории приостановлено, чтобы вы могли разделить коммит: сохраните части как коммиты, затем нажмите «Продолжить»</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Rewriting history</source>
        <translation>Переписывание истории</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Abort rewrite</source>
        <translation>Прервать переписывание</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copying a commit (cherry-pick)</source>
        <translation>Копирование коммита (cherry-pick)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Reverting a commit</source>
        <translation>Откат коммита</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>&lt;b&gt;%1&lt;/b&gt; — resolve the conflicts, then continue</source>
        <translation>&lt;b&gt;%1&lt;/b&gt; — разрешите конфликты, затем продолжите</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Keep mine</source>
        <translation>Оставить мою</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Use your version of %1.</source>
        <translation>Использовать вашу версию %1.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Keep theirs</source>
        <translation>Оставить их</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Use the incoming version of %1.</source>
        <translation>Использовать входящую версию %1.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Open in editor</source>
        <translation>Открыть в редакторе</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Choose line by line in the editor, then press Mark resolved.</source>
        <translation>Выберите строки в редакторе, затем нажмите «Отметить решённым».</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Mark resolved</source>
        <translation>Отметить решённым</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>You fixed %1 by hand: use it as it is now.</source>
        <translation>Вы исправили %1 вручную: использовать как есть.</translation>
    </message>
    <message>
        <location line="+31"/>
        <source>%1 still has conflict markers (&lt;&lt;&lt;&lt;&lt;&lt;&lt; or &gt;&gt;&gt;&gt;&gt;&gt;&gt;). Choose a side, or edit them out first.</source>
        <translation>В %1 ещё есть маркеры конфликта (&lt;&lt;&lt;&lt;&lt;&lt;&lt; или &gt;&gt;&gt;&gt;&gt;&gt;&gt;). Выберите сторону или сначала удалите их.</translation>
    </message>
    <message numerus="yes">
        <location line="+15"/>
        <source>and %n more file(s)</source>
        <translation>
            <numerusform>и ещё %n файл</numerusform>
            <numerusform>и ещё %n файла</numerusform>
            <numerusform>и ещё %n файлов</numerusform>
        </translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Finish.</source>
        <translation>Завершить.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Resolve every file first.</source>
        <translation>Сначала разрешите конфликты во всех файлах.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Step %1 done</source>
        <translation>Шаг %1 выполнен</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Step %1 to do</source>
        <translation>Шаг %1 не выполнен</translation>
    </message>
    <message>
        <location line="+88"/>
        <source>%1 &lt;%2&gt;
%3 · %4</source>
        <translation>%1 &lt;%2&gt;
%3 · %4</translation>
    </message>
    <message numerus="yes">
        <location line="+23"/>
        <source>%n file(s) in this version</source>
        <translation>
            <numerusform>%n файл в этой версии</numerusform>
            <numerusform>%n файла в этой версии</numerusform>
            <numerusform>%n файлов в этой версии</numerusform>
        </translation>
    </message>
    <message>
        <location line="+14"/>
        <source>%1 in %2</source>
        <translation>%1 в %2</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>(nothing)</source>
        <translation>(ничего)</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>%1: your changes</source>
        <translation>%1: ваши изменения</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Last commit</source>
        <translation>Последний коммит</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Working copy</source>
        <translation>Рабочая копия</translation>
    </message>
    <message>
        <location line="+60"/>
        <source>Comparing...</source>
        <translation>Сравнение...</translation>
    </message>
    <message>
        <location line="+72"/>
        <source>Are you sure?</source>
        <translation>Вы уверены?</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Go ahead</source>
        <translation>Продолжить</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>Reading the server&apos;s key...</source>
        <translation>Чтение ключа сервера...</translation>
    </message>
    <message>
        <location line="+33"/>
        <source>Done.</source>
        <translation>Готово.</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>%1: done.</source>
        <translation>%1: готово.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>That didn&apos;t work.</source>
        <translation>Не получилось.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Use Add remote &gt; Test connection to check the address and sign-in.</source>
        <translation>Используйте «Добавить сервер» &gt; «Проверить подключение», чтобы проверить адрес и вход.</translation>
    </message>
    <message>
        <location line="+89"/>
        <source>Connect a server first: Add remote, then Push.</source>
        <translation>Сначала подключите сервер: «Добавить сервер», затем «Отправить».</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>There is no other branch to merge yet.</source>
        <translation>Пока нет другой ветки для слияния.</translation>
    </message>
    <message>
        <location line="+80"/>
        <location line="+117"/>
        <source>Checking %1...</source>
        <translation>Проверка %1...</translation>
    </message>
    <message>
        <location line="-100"/>
        <location line="+115"/>
        <source>Connected. The repository is there and you can read it.</source>
        <translation>Подключено. Репозиторий на месте, и у вас есть доступ на чтение.</translation>
    </message>
    <message>
        <source>The server wants you to sign in. For HTTPS, git asks for your token the first time; for SSH, add your public key to your account.</source>
        <translation type="vanished">Сервер требует входа. Для HTTPS git запросит ваш токен при первом подключении; для SSH добавьте открытый ключ в свой аккаунт.</translation>
    </message>
    <message>
        <location line="-110"/>
        <source>Nothing found at that address. Check it, and that the repository exists and you have access.</source>
        <translation>По этому адресу ничего не найдено. Проверьте адрес, а также что репозиторий существует и у вас есть доступ.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Couldn&apos;t reach the server. Check your internet connection and the address.</source>
        <translation>Не удалось связаться с сервером. Проверьте подключение к интернету и адрес.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Adding %1...</source>
        <translation>Добавление %1...</translation>
    </message>
    <message>
        <location line="+103"/>
        <source>Choose a folder that doesn&apos;t exist yet; the copy goes there.</source>
        <translation>Выберите папку, которой ещё нет; копия будет создана в ней.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Cloning...</source>
        <translation>Клонирование...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Clone</source>
        <translation>Клонировать</translation>
    </message>
    <message>
        <location line="+46"/>
        <source>Turning on versions</source>
        <translation>Включение версий</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Write a short message saying what you changed.</source>
        <translation>Напишите короткое сообщение о том, что вы изменили.</translation>
    </message>
    <message>
        <location line="+48"/>
        <source>Version of %1</source>
        <translation>Версия от %1</translation>
    </message>
    <message>
        <location line="+43"/>
        <source>Bring every file back to the version from %1? Your current files are saved as a version first, so you can come back to them.</source>
        <translation>Вернуть все файлы к версии от %1? Текущие файлы сначала сохраняются как версия, так что к ним можно будет вернуться.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Restore</source>
        <translation>Восстановить</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Select one or more commits in History first.</source>
        <translation>Сначала выберите один или несколько коммитов в «Истории».</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Switch to a branch first; history is rewritten on a branch.</source>
        <translation>Сначала переключитесь на ветку; история переписывается в ветке.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Only commits of the current branch, counted from the newest, can be rewritten. Pick commits on %1.</source>
        <translation>Переписать можно только коммиты текущей ветки, считая от самого нового. Выберите коммиты в %1.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>The range includes a merge commit (%1); merges can&apos;t be rewritten here.</source>
        <translation>В диапазон входит коммит слияния (%1); здесь слияния переписать нельзя.</translation>
    </message>
    <message>
        <location line="+126"/>
        <source>done</source>
        <translation>выполнено</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>failed</source>
        <translation>ошибка</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>paused</source>
        <translation>приостановлено</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>undone</source>
        <translation>отменено</translation>
    </message>
    <message>
        <location line="+23"/>
        <location line="+59"/>
        <location line="+3"/>
        <source>Already undone.</source>
        <translation>Уже отменено.</translation>
    </message>
    <message>
        <location line="-60"/>
        <location line="+62"/>
        <source>Nothing to undo.</source>
        <translation>Отменять нечего.</translation>
    </message>
    <message>
        <location line="-56"/>
        <location line="+64"/>
        <source>What this did: %1</source>
        <translation>Что было сделано: %1</translation>
    </message>
    <message>
        <location line="-57"/>
        <source>exit 0</source>
        <translation>код 0</translation>
    </message>
    <message>
        <location line="+0"/>
        <location line="+63"/>
        <source>exit %1</source>
        <translation>код %1</translation>
    </message>
    <message>
        <location line="-26"/>
        <source>Select an action in the list to undo it.</source>
        <translation>Выберите действие в списке, чтобы отменить его.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>from the %1</source>
        <translation>источник: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Problem: %1</source>
        <translation>Проблема: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>ok</source>
        <translation>ок</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>That action is already undone.</source>
        <translation>Это действие уже отменено.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>That action is no longer in the log.</source>
        <translation>Этого действия больше нет в журнале.</translation>
    </message>
    <message>
        <location line="+12"/>
        <location line="+13"/>
        <source>Undo anyway</source>
        <translation>Всё равно отменить</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Undo: %1</source>
        <translation>Отмена: %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>This puts things back as they were before: %1</source>
        <translation>Всё вернётся к состоянию до этого действия: %1</translation>
    </message>
    <message>
        <location line="+55"/>
        <source>Switch to %1</source>
        <translation>Переключиться на %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>%1

Switch anyway? Notepatra keeps a copy of your edits first, so Undo brings them back.</source>
        <translation>%1

Всё равно переключиться? Notepatra сначала сохраняет копию ваших правок, поэтому «Отменить» вернёт их.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Switch anyway</source>
        <translation>Всё равно переключиться</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Publish to %1</source>
        <translation>Опубликовать на %1</translation>
    </message>
    <message>
        <location line="+8"/>
        <location line="+103"/>
        <source>Merge into %1</source>
        <translation>Слить в %1</translation>
    </message>
    <message>
        <location line="-101"/>
        <location line="+68"/>
        <source>Rename...</source>
        <translation>Переименовать...</translation>
    </message>
    <message>
        <location line="-67"/>
        <source>Rename branch</source>
        <translation>Переименовать ветку</translation>
    </message>
    <message>
        <location line="+0"/>
        <location line="+68"/>
        <source>New name for %1:</source>
        <translation>Новое имя для %1:</translation>
    </message>
    <message>
        <location line="-57"/>
        <source>Delete...</source>
        <translation>Удалить...</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+8"/>
        <source>Delete branch</source>
        <translation>Удалить ветку</translation>
    </message>
    <message>
        <location line="-7"/>
        <source>Delete the branch %1 on this computer? Undo brings it back.</source>
        <translation>Удалить ветку %1 на этом компьютере? «Отменить» вернёт её.</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+128"/>
        <source>Delete</source>
        <translation>Удалить</translation>
    </message>
    <message>
        <location line="-122"/>
        <source>Delete anyway</source>
        <translation>Всё равно удалить</translation>
    </message>
    <message>
        <location line="+10"/>
        <location line="+72"/>
        <source>Push %1 here</source>
        <translation>Отправить %1 сюда</translation>
    </message>
    <message>
        <location line="-64"/>
        <source>Copy address</source>
        <translation>Копировать адрес</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Open on %1</source>
        <translation>Открыть на %1</translation>
    </message>
    <message>
        <location line="+95"/>
        <source>Delete tag...</source>
        <translation>Удалить тег...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Delete the tag %1 on this computer? Undo brings it back.</source>
        <translation>Удалить тег %1 на этом компьютере? «Отменить» вернёт его.</translation>
    </message>
    <message>
        <location line="+100"/>
        <source>Throw away your changes to %1? Notepatra keeps a copy for at least 14 days, so Undo in Activity brings them back.</source>
        <translation>Отбросить ваши изменения в %1? Notepatra хранит копию не меньше 14 дней, поэтому «Отменить» в разделе «Действия» вернёт их.</translation>
    </message>
    <message>
        <location line="-3536"/>
        <location line="+3348"/>
        <source>SSH key...</source>
        <translation>SSH-ключ...</translation>
    </message>
    <message>
        <location line="-3465"/>
        <source>Give this task the whole tab: the bar above and the guide go (%1; Esc brings them back).</source>
        <extracomment>%1 is the Focus shortcut, e.g. Ctrl+Alt+F.</extracomment>
        <translation>Отдать этой задаче всю вкладку: панель сверху и «Пошагово» скрываются (%1; Esc возвращает их).</translation>
    </message>
    <message>
        <location line="+2683"/>
        <source>The server wants you to sign in. Paste an access token above and try again, or switch to SSH and add your public key.</source>
        <translation>Сервер требует входа. Вставьте токен доступа выше и повторите попытку, или переключитесь на SSH и добавьте открытый ключ.</translation>
    </message>
    <message>
        <location line="+784"/>
        <source>Change address...</source>
        <translation>Изменить адрес...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Change address</source>
        <translation>Изменить адрес</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>New address for %1:</source>
        <translation>Новый адрес для %1:</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Rename remote</source>
        <translation>Переименовать сервер</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Remove...</source>
        <translation>Убрать...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remove remote</source>
        <translation>Убрать сервер</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Forget the server %1? Nothing on the server is deleted.</source>
        <translation>Забыть сервер %1? На сервере ничего не удаляется.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remove</source>
        <translation>Убрать</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Work on it here (track)</source>
        <translation>Работать с ней здесь (track)</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Delete on server...</source>
        <translation>Удалить на сервере...</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+4"/>
        <source>Delete on server</source>
        <translation>Удалить на сервере</translation>
    </message>
    <message>
        <location line="-3"/>
        <source>Delete the branch %1 from the server %2? Other people lose it too. Undo can put it back.</source>
        <translation>Удалить ветку %1 с сервера %2? Она пропадёт и у других. «Отменить» может её вернуть.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Push tag to %1</source>
        <translation>Отправить тег на %1</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Delete tag</source>
        <translation>Удалить тег</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Pop (bring back)</source>
        <translation>Вернуть (pop)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Apply (keep it in the list)</source>
        <translation>Применить (оставить в списке)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Drop (throw away)...</source>
        <translation>Удалить (drop)...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Drop stash</source>
        <translation>Удалить спрятанное</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Throw away these put-aside changes? Undo brings them back.</source>
        <translation>Выбросить эти отложенные изменения? «Отменить» вернёт их.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Drop</source>
        <translation>Удалить</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Create branch here...</source>
        <translation>Создать ветку здесь...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>New branch</source>
        <translation>Новая ветка</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Name of the new branch at %1:</source>
        <translation>Имя новой ветки на %1:</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>Copy commit id</source>
        <translation>Копировать ID коммита</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Show changes</source>
        <translation>Показать изменения</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open file</source>
        <translation>Открыть файл</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Discard changes...</source>
        <translation>Отбросить изменения...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Discard changes</source>
        <translation>Отбросить изменения</translation>
    </message>
    <message>
        <source>Throw away your changes to %1? Notepatra keeps a copy first, so Undo brings them back.</source>
        <translation type="vanished">Отбросить ваши изменения в %1? Notepatra сначала сохраняет копию, поэтому «Отменить» вернёт их.</translation>
    </message>
</context>
<context>
    <name>GitTrustHostDialog</name>
    <message>
        <location filename="../src/gittool_dialogs.cpp" line="-102"/>
        <source>Trust this server?</source>
        <translation>Доверять этому серверу?</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>This computer hasn&apos;t connected to &lt;b&gt;%1&lt;/b&gt; before, and its key couldn&apos;t be read.</source>
        <translation>Этот компьютер ещё не подключался к &lt;b&gt;%1&lt;/b&gt;, и прочитать его ключ не удалось.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>This computer hasn&apos;t connected to &lt;b&gt;%1&lt;/b&gt; before. ssh only signs in to a server you have said you trust. The server identifies itself with:</source>
        <translation>Этот компьютер ещё не подключался к &lt;b&gt;%1&lt;/b&gt;. ssh входит только на серверы, которым вы подтвердили доверие. Сервер представляется так:</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>The server key&apos;s fingerprint. Select it to copy.</source>
        <translation>Отпечаток ключа сервера. Выделите его, чтобы скопировать.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>You can also accept it from a terminal: ssh -T git@%1</source>
        <translation>Принять его можно и из терминала: ssh -T git@%1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>This is NOT the key %1 publishes. Something between you and the server may be answering in its place. Don&apos;t go on from this network.</source>
        <translation>Это НЕ тот ключ, который публикует %1. Возможно, кто-то между вами и сервером отвечает вместо него. Не продолжайте из этой сети.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>This matches the key %1 publishes.</source>
        <translation>Совпадает с ключом, который публикует %1.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Compare it with the fingerprint the server&apos;s owner publishes (hosts list theirs in their SSH help) before you trust it.</source>
        <translation>Прежде чем доверять, сравните его с отпечатком, который публикует владелец сервера (хостинги приводят свои отпечатки в справке по SSH).</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Trusting it adds the server to this computer&apos;s list of known servers (known_hosts). Then your key&apos;s passphrase is asked for, if it has one.</source>
        <translation>Доверие добавит сервер в список известных серверов этого компьютера (known_hosts). Затем будет запрошена парольная фраза вашего ключа, если она есть.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Cancel</source>
        <translation>Отмена</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Don&apos;t connect. Nothing is changed.</source>
        <translation>Не подключаться. Ничего не изменится.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Trust and continue</source>
        <translation>Доверять и продолжить</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Remember this server and go on with what you started.</source>
        <translation>Запомнить этот сервер и продолжить начатое.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>There is no key that can be trusted.</source>
        <translation>Нет ключа, которому можно доверять.</translation>
    </message>
</context>
<context>
    <name>GitUndoDialog</name>
    <message>
        <location line="+1612"/>
        <source>Undo: %1</source>
        <translation>Отмена: %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>This puts things back as they were before:</source>
        <translation>Всё вернётся к состоянию до этого действия:</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>How should this be undone?</source>
        <translation>Как это отменить?</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>This rewrites the branch on the server. Anyone who already fetched it will have commits the server no longer has.</source>
        <translation>Это перепишет ветку на сервере. У тех, кто уже получил её, будут коммиты, которых на сервере больше нет.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>I understand, move the server back</source>
        <translation>Я понимаю, вернуть сервер назад</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>undo</source>
        <translation>отменить</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Type %1 to go ahead:</source>
        <translation>Введите %1, чтобы продолжить:</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Type %1 to go ahead</source>
        <translation>Введите %1, чтобы продолжить</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Undo changes your files or branches, so it asks for a word first.</source>
        <translation>«Отменить» меняет ваши файлы или ветки, поэтому сначала нужно ввести слово.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Cancel</source>
        <translation>Отмена</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Undo</source>
        <translation>Отменить</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Put things back as described above. Type the word first.</source>
        <translation>Вернуть всё, как описано выше. Сначала введите слово.</translation>
    </message>
    <message>
        <location line="+59"/>
        <source>Put things back as described above.</source>
        <translation>Вернуть всё, как описано выше.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Type %1 above first.</source>
        <translation>Сначала введите %1 выше.</translation>
    </message>
</context>
<context>
    <name>GutterHunkPopup</name>
    <message>
        <location filename="../src/gutter_hunk_popup.cpp" line="+78"/>
        <source>Hunk · lines %1–%2</source>
        <translation>Фрагмент · строки %1–%2</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Deletion at line %1</source>
        <translation>Удаление в строке %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Hunk · line %1</source>
        <translation>Фрагмент · строка %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Stage Hunk</source>
        <translation>Индексировать фрагмент</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Revert Hunk</source>
        <translation>Откатить фрагмент</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy Diff</source>
        <translation>Копировать различия</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>git apply --cached for this hunk only</source>
        <translation>git apply --cached только для этого фрагмента</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>git apply --reverse — discard this hunk in the working copy</source>
        <translation>git apply --reverse — отменить этот фрагмент в рабочей копии</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy unified-diff text to clipboard</source>
        <translation>Копировать различия в формате unified diff в буфер обмена</translation>
    </message>
    <message>
        <location line="+62"/>
        <source>Stage failed (%1): %2</source>
        <translation>Не удалось индексировать (%1): %2</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Revert failed (%1): %2</source>
        <translation>Не удалось откатить (%1): %2</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Cannot synthesize patch (%1).</source>
        <translation>Не удалось сформировать патч (%1).</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Copied!</source>
        <translation>Скопировано!</translation>
    </message>
</context>
<context>
    <name>HexEditorDialog</name>
    <message>
        <location filename="../src/hexeditor.cpp" line="+20"/>
        <source>Hex Editor — %1</source>
        <translation>Hex-редактор — %1</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Close</source>
        <translation>Закрыть</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Error: Cannot open file</source>
        <translation>Ошибка: не удалось открыть файл</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>File: %1 | Size: %2 bytes | Showing: %3 bytes</source>
        <translation>Файл: %1 | Размер: %2 байт | Показано: %3 байт</translation>
    </message>
    <message>
        <location line="+46"/>
        <source>&lt;br&gt;&lt;span style=&apos;color:#DCDCAA;&apos;&gt;[Showing first %1 of %2 bytes]&lt;/span&gt;</source>
        <translation>&lt;br&gt;&lt;span style=&apos;color:#DCDCAA;&apos;&gt;[Показаны первые %1 из %2 байт]&lt;/span&gt;</translation>
    </message>
</context>
<context>
    <name>HttpEditorSupport</name>
    <message>
        <location filename="../src/http_editor_support.cpp" line="+98"/>
        <source>Send Request</source>
        <translation>Отправить запрос</translation>
    </message>
</context>
<context>
    <name>HttpFile</name>
    <message>
        <location filename="../src/http_file.cpp" line="+370"/>
        <source>%1 at offset %2</source>
        <translation>%1 (смещение %2)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>top level is not an object</source>
        <translation>верхний уровень не является объектом</translation>
    </message>
</context>
<context>
    <name>InlineEditDialog</name>
    <message>
        <location filename="../src/inlineedit.cpp" line="+51"/>
        <source>Inline Edit</source>
        <translation>Встроенная правка</translation>
    </message>
    <message numerus="yes">
        <location line="+20"/>
        <source>%1 · %n line(s)</source>
        <extracomment>%1 = language name, %n = number of selected lines</extracomment>
        <translation>
            <numerusform>%1 · %n строка</numerusform>
            <numerusform>%1 · %n строки</numerusform>
            <numerusform>%1 · %n строк</numerusform>
        </translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Tell me what you want… (e.g. &quot;convert to async/await&quot;, &quot;add error handling&quot;, &quot;rewrite as one expression&quot;)</source>
        <translation>Опишите, что нужно сделать… (например, «преобразовать в async/await», «добавить обработку ошибок», «переписать одним выражением»)</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+36"/>
        <location line="+52"/>
        <source>Cancel</source>
        <translation>Отмена</translation>
    </message>
    <message>
        <location line="-87"/>
        <source>Send</source>
        <translation>Отправить</translation>
    </message>
    <message>
        <location line="+23"/>
        <location line="+148"/>
        <source>Generating…</source>
        <translation>Генерация…</translation>
    </message>
    <message>
        <location line="-89"/>
        <source>&lt;span style=&apos;color:%1&apos;&gt;red&lt;/span&gt; = removed · &lt;span style=&apos;color:%2&apos;&gt;green&lt;/span&gt; = added</source>
        <translation>&lt;span style=&apos;color:%1&apos;&gt;красный&lt;/span&gt; = удалено · &lt;span style=&apos;color:%2&apos;&gt;зелёный&lt;/span&gt; = добавлено</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Apply</source>
        <translation>Применить</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Close</source>
        <translation>Закрыть</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Retry</source>
        <translation>Повторить</translation>
    </message>
    <message>
        <location line="+92"/>
        <source>AI returned an empty response. Try a different instruction or model.</source>
        <translation>ИИ вернул пустой ответ. Попробуйте другую инструкцию или модель.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>AI request failed: %1</source>
        <translation>Ошибка ИИ-запроса: %1</translation>
    </message>
</context>
<context>
    <name>InstallKind</name>
    <message>
        <location filename="../src/install_kind.cpp" line="+99"/>
        <source>MSI installer</source>
        <translation>установщик MSI</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>per-user setup</source>
        <translation>установка для пользователя</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>portable zip</source>
        <translation>переносной zip</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>unknown</source>
        <comment>install kind</comment>
        <translation>неизвестно</translation>
    </message>
</context>
<context>
    <name>MainWindow</name>
    <message>
        <location filename="../src/mainwindow.cpp" line="+1014"/>
        <source>&lt;h1&gt;Notepatra Help Guide&lt;/h1&gt;
&lt;p&gt;Open this guide from the top &lt;b&gt;?&lt;/b&gt; menu whenever you need to understand what a built-in tool does or where a feature lives. The icon row exposes the major workflows quickly; the menus expose the rest of the editor.&lt;/p&gt;

</source>
        <translation>&lt;h1&gt;Справочное руководство Notepatra&lt;/h1&gt;
&lt;p&gt;Открывайте это руководство из меню &lt;b&gt;?&lt;/b&gt; вверху, когда нужно понять, что делает встроенный инструмент или где находится функция. Ряд значков даёт быстрый доступ к основным сценариям работы, а в меню находится всё остальное.&lt;/p&gt;

</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&lt;h2&gt;Getting Started&lt;/h2&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Create and open files:&lt;/b&gt; Use &lt;code&gt;Ctrl+N&lt;/code&gt;, &lt;code&gt;Ctrl+O&lt;/code&gt;, drag and drop, or the File menu.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Save and restore work:&lt;/b&gt; Session restore and crash recovery are built in. Modified files are autosaved to recovery storage.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Workspace navigation:&lt;/b&gt; Open a folder as a workspace and browse files from the sidebar with &lt;code&gt;Ctrl+Shift+E&lt;/code&gt;.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Status bar:&lt;/b&gt; The bottom bar shows line, column, language, encoding, EOL mode, line count, length, and word count.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Where features live:&lt;/b&gt; use the icon row for the main built-in tools, the &lt;b&gt;Tools&lt;/b&gt; menu for the built-in tools and formatter panels, the &lt;b&gt;Utilities&lt;/b&gt; menu for smaller helpers, and the &lt;b&gt;Plugins&lt;/b&gt; menu for plugins you install. On macOS, Utilities and Plugins are at the end of the Tools menu.&lt;/li&gt;
&lt;/ul&gt;

</source>
        <translation>&lt;h2&gt;Начало работы&lt;/h2&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Создание и открытие файлов:&lt;/b&gt; используйте &lt;code&gt;Ctrl+N&lt;/code&gt;, &lt;code&gt;Ctrl+O&lt;/code&gt;, перетаскивание или меню «Файл».&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Сохранение и восстановление работы:&lt;/b&gt; восстановление сеанса и восстановление после сбоя встроены. Изменённые файлы автоматически сохраняются в хранилище восстановления.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Навигация по рабочей области:&lt;/b&gt; откройте папку как рабочую область и просматривайте файлы на боковой панели с помощью &lt;code&gt;Ctrl+Shift+E&lt;/code&gt;.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Строка состояния:&lt;/b&gt; нижняя строка показывает строку, столбец, синтаксис, кодировку, формат конца строк, число строк, длину и число слов.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Где находятся функции:&lt;/b&gt; ряд значков — для основных встроенных инструментов, меню &lt;b&gt;Инструменты&lt;/b&gt; — для встроенных инструментов и панелей форматировщиков, меню &lt;b&gt;Утилиты&lt;/b&gt; — для небольших вспомогательных функций, меню &lt;b&gt;Плагины&lt;/b&gt; — для установленных вами плагинов. В macOS «Утилиты» и «Плагины» находятся в конце меню «Инструменты».&lt;/li&gt;
&lt;/ul&gt;

</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>&lt;h2&gt;Core Editing&lt;/h2&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Syntax highlighting:&lt;/b&gt; Use the Language menu or file extension detection. Notepatra supports a broad lexer set including Python, JavaScript, C/C++, Java, SQL, JSON, HTML, CSS, Bash, YAML, Markdown, Lua, and many more.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Code editing tools:&lt;/b&gt; Undo/redo, multi-tab editing, brace matching, bookmarks, line duplication, line moving, comment toggling, whitespace cleanup, EOL conversion, and case conversion are built in.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Search:&lt;/b&gt; Find, replace, regex search, find in files, go to line, bookmark navigation, and results panel navigation are integrated.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;View controls:&lt;/b&gt; Word wrap, fold/unfold, whitespace and EOL markers, indent guides, zoom, and full screen are available from the View menu.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Themes and fonts:&lt;/b&gt; switch between Light, Dark, and Monokai from &lt;b&gt;Settings &amp;gt; Theme&lt;/b&gt;. The default editor fonts are tuned to be calmer and easier on the eyes across the app.&lt;/li&gt;
&lt;/ul&gt;

</source>
        <translation>&lt;h2&gt;Основы редактирования&lt;/h2&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Подсветка синтаксиса:&lt;/b&gt; используйте меню «Синтаксис» или определение по расширению файла. Notepatra поддерживает широкий набор лексеров, включая Python, JavaScript, C/C++, Java, SQL, JSON, HTML, CSS, Bash, YAML, Markdown, Lua и многие другие.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Инструменты редактирования кода:&lt;/b&gt; отмена и повтор, работа с несколькими вкладками, подсветка парных скобок, закладки, дублирование и перемещение строк, переключение комментариев, очистка пробелов, преобразование концов строк и изменение регистра встроены.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Поиск:&lt;/b&gt; поиск, замена, поиск по регулярным выражениям, поиск в файлах, переход к строке, навигация по закладкам и по панели результатов встроены.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Управление видом:&lt;/b&gt; перенос строк, свёртка и развёртка, отображение пробелов и концов строк, направляющие отступов, масштаб и полноэкранный режим доступны в меню «Вид».&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Темы и шрифты:&lt;/b&gt; переключайтесь между светлой, тёмной темой и Monokai в меню &lt;b&gt;Настройки &amp;gt; Тема&lt;/b&gt;. Шрифты редактора по умолчанию подобраны так, чтобы во всём приложении текст выглядел спокойнее и меньше утомлял глаза.&lt;/li&gt;
&lt;/ul&gt;

</translation>
    </message>
    <message>
        <source>&lt;h2&gt;Built-In Tool Row&lt;/h2&gt;
&lt;h3&gt;AI Assistant&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;Opens in a tab and works with local Ollama models.&lt;/li&gt;
&lt;li&gt;Use it to explain code, find bugs, refactor, generate tests, add comments, translate, optimize, and draft docs.&lt;/li&gt;
&lt;li&gt;The paperclip button attaches text files, images, PDFs, and Office documents as extra prompt context.&lt;/li&gt;
&lt;li&gt;The microphone button supports speech-to-text when local recording and &lt;code&gt;whisper&lt;/code&gt; CLI are available.&lt;/li&gt;
&lt;li&gt;The &lt;code&gt;Reset&lt;/code&gt; button clears the visible chat and the assistant session state.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;AI Interaction Log:&lt;/b&gt; every request and response to any AI backend — local or cloud, including Noter&apos;s Extract — is recorded for 7 days in &lt;b&gt;Features &amp;gt; AI Interaction Log…&lt;/b&gt;, a browsable, credential-scrubbed audit table. It is on by default and can be turned off in &lt;b&gt;Settings &amp;gt; AI&lt;/b&gt;.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Terminal&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;Opens a built-in terminal tab, typically rooted to the current file’s directory.&lt;/li&gt;
&lt;li&gt;Useful for build commands, git, package managers, and quick shell work.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Compare&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;Open side-by-side file or tab comparisons from the Compare entry.&lt;/li&gt;
&lt;li&gt;Navigation buttons move between differences, and &lt;code&gt;Recompare&lt;/code&gt; recalculates the diff after changes.&lt;/li&gt;
&lt;li&gt;Modified rows and character-level edits are highlighted separately so you can spot both changed lines and changed characters.&lt;/li&gt;
&lt;li&gt;Use the lock toggle to unlock the panes, make fixes directly in compare mode, then press &lt;code&gt;Recompare&lt;/code&gt;.&lt;/li&gt;
&lt;li&gt;The overview bar gives you a quick visual map of where differences live across the file pair.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;JSON / HTML / SQL / Brackets&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;JSON Tools:&lt;/b&gt; format, minify, fix malformed JSON, compare before/after output, and optionally use local AI fixing.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;HTML Tools:&lt;/b&gt; format and clean up HTML-oriented content in a dedicated tool panel.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;SQL Formatter:&lt;/b&gt; uppercase/lowercase SQL formatting and before/after compare support.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Bracket Tools:&lt;/b&gt; bracket matching and structural editing helpers for code cleanup.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;REST and Git&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;REST Client:&lt;/b&gt; in a &lt;code&gt;.http&lt;/code&gt; / &lt;code&gt;.rest&lt;/code&gt; file, &lt;code&gt;%9&lt;/code&gt; (Tools &amp;gt; Send Request) sends the request under the caret; &lt;code&gt;{{variables}}&lt;/code&gt;, environments from &lt;code&gt;http-client.env.json&lt;/code&gt;, Import cURL / Copy as cURL and a request history.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Git gutter:&lt;/b&gt; modified files show changed-line markers directly in the editor margin.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Noter&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;code&gt;Ctrl+Alt+N&lt;/code&gt; (or the icon row, or &lt;b&gt;Features &amp;gt; Noter — Meeting Thinkpad&lt;/b&gt;) toggles Noter: it opens the tab, and pressing it again while the tab is focused closes it. Noter is a two-pane meeting workspace (notes list on the left, editor on the right). Fully local — notes live under &lt;code&gt;~/Documents/Notepatra/Noter/&lt;/code&gt;, with no accounts and no bots.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;+ Noter&lt;/b&gt; (or &lt;code&gt;Ctrl+Alt+M&lt;/code&gt;) creates a note. A small top toolbar inserts &lt;b&gt;Action Items&lt;/b&gt; / &lt;b&gt;What I plan&lt;/b&gt; / &lt;b&gt;To-dos&lt;/b&gt; section headers and checkbox bullets; click a checkbox to mark it done and strike the line through.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Extract&lt;/b&gt; (footer button or &lt;code&gt;Ctrl+Alt+E&lt;/code&gt;) runs your configured AI backend over the note and returns a short &lt;b&gt;summary&lt;/b&gt; plus &lt;b&gt;action items, decisions, questions and risks&lt;/b&gt;. An action that mentions a time (&quot;ship the build 10am tomorrow&quot;) comes back with that date/time pre-filled.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Reminders:&lt;/b&gt; right-click a note to set a reminder, or schedule action items straight from Extract (each with a calendar + time picker). Every reminder appears in the central &lt;b&gt;Reminders&lt;/b&gt; section of the sidebar, grouped &lt;i&gt;Overdue / Today / This week / Later&lt;/i&gt; — click to open the note, the pencil to change the time, the ✕ to delete. Desktop notifications fire at the due time whenever Notepatra is running — the Noter tab does not need to be open. Reminders that come due while Notepatra is closed arrive as a single catch-up notification on the next launch. Re-running Extract flags items already scheduled so you don&apos;t get duplicates.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Noter shortcuts&lt;/b&gt; (active while the Noter tab has focus): &lt;code&gt;Ctrl+Alt+M&lt;/code&gt; new note, &lt;code&gt;Ctrl+Alt+J&lt;/code&gt; jump to the note search box (quick-switch between notes), &lt;code&gt;Ctrl+Alt+E&lt;/code&gt; Extract, &lt;code&gt;Ctrl+Alt+T&lt;/code&gt; jump to the Reminders section in the sidebar, &lt;code&gt;Ctrl+Alt+B&lt;/code&gt; show/hide the sidebar, &lt;code&gt;Ctrl+Alt+P&lt;/code&gt; pop the current note out into its own window, &lt;code&gt;F4&lt;/code&gt; toggle the checkbox on the current line. &lt;code&gt;Ctrl+Alt+N&lt;/code&gt; toggles the Noter tab itself from anywhere.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Password Generator&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;The icon row (next to &lt;b&gt;AI&lt;/b&gt;) or &lt;b&gt;Tools &amp;gt; Password Generator — Passwords / Passphrases / SSH keys&lt;/b&gt; toggles it: pressing it again while the tab is focused closes it. It runs entirely offline — there is no wordlist download, no network call, and no backend.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Three pages&lt;/b&gt;, chosen from the left rail with &lt;code&gt;Alt+1&lt;/code&gt;, &lt;code&gt;Alt+2&lt;/code&gt; and &lt;code&gt;Alt+3&lt;/code&gt;. &lt;i&gt;Password&lt;/i&gt; draws single characters from a-z, A-Z, 0-9 and a shell-safe symbol set (quotes, backslash, backtick and pipe are left out so a password survives being pasted into a command line, a YAML file or a connection string); you can add your own characters, exclude the look-alikes &lt;code&gt;0 O 1 l I&lt;/code&gt;, and require at least one character from every set. &lt;i&gt;Passphrase&lt;/i&gt; joins words from a 2,048-word built-in list, so each word is worth exactly 11 bits.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;SSH key.&lt;/b&gt; Generates an OpenSSH pair — Ed25519 (recommended), ECDSA P-256 / P-384, RSA 3072 / 4096, or RSA 2048 (legacy) — with an optional passphrase that encrypts the private key the same way &lt;code&gt;ssh-keygen&lt;/code&gt; does. The comment is left &lt;b&gt;empty&lt;/b&gt; on purpose: &lt;code&gt;ssh-keygen&lt;/code&gt; would put &lt;code&gt;user@host&lt;/code&gt; there, which copies your username and machine name into every &lt;code&gt;authorized_keys&lt;/code&gt; the key is pasted into. The public line and its SHA256 fingerprint are shown at once; the private key stays hidden until you tick &lt;b&gt;Show private key&lt;/b&gt;. &lt;b&gt;Save private key…&lt;/b&gt; sets the file to &lt;code&gt;0600&lt;/code&gt; before writing, refuses to overwrite, and writes the &lt;code&gt;.pub&lt;/code&gt; beside it. Generation happens off the UI thread, so RSA-4096 takes a few seconds without freezing the window.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;The bits figure is the real one.&lt;/b&gt; It is the base-2 logarithm of how many distinct values the current settings can produce, not a guess at how complicated the result looks. Ticking &lt;b&gt;At least one from each set&lt;/b&gt; makes the number drop slightly — that is correct, because the guarantee rules out every password that misses a set.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Nothing is stored.&lt;/b&gt; The tab is not an editor, so nothing it shows is written to &lt;code&gt;session.json&lt;/code&gt;, sent to an AI backend, or readable by a connected MCP client. Nothing reaches the disk unless you choose &lt;b&gt;Save private key…&lt;/b&gt;. &lt;b&gt;Copy&lt;/b&gt; puts the value on the system clipboard and takes it back after 30 seconds, unless you copied something else in the meantime — that wipe arms for the private key, not for the public one. Use &lt;b&gt;Insert into editor&lt;/b&gt; or &lt;b&gt;Open in new tab&lt;/b&gt; when you do want it in a file.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Randomness&lt;/b&gt; comes from the operating system&apos;s random source through the Rust core, for passwords, passphrases and keys alike.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Preview Pane&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;View &amp;gt; Preview Pane&lt;/b&gt; (&lt;code&gt;%7&lt;/code&gt;, or &lt;b&gt;Preview&lt;/b&gt; in the icon row) opens a pane beside the editor that renders the current tab and follows you when you switch tabs.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Markdown&lt;/b&gt; and &lt;b&gt;HTML&lt;/b&gt; tabs render live as you type.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;HTML rendering:&lt;/b&gt; the Lite edition and every macOS build use basic rendering (older HTML and a small part of CSS, no scripts); the header then says &lt;b&gt;HTML preview (basic)&lt;/b&gt;. The Full edition on Linux and Windows uses a browser engine with scripts off and nothing loaded from the network, and falls back to basic rendering for files over about 1.5 MB. A line under the header says which one you are seeing.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Open in browser&lt;/b&gt; in the pane header (HTML tabs only) opens the saved file in your default browser, which shows the real page. It shows the last saved version, so save first; an untitled tab has to be saved before it can be opened.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Jupyter notebooks&lt;/b&gt; (&lt;code&gt;.ipynb&lt;/code&gt;) show read-only: markdown and code cells with their saved outputs.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;SQL notebooks:&lt;/b&gt; a SQL file split on &lt;code&gt;-- %%&lt;/code&gt; lines becomes a list of cells. Pick a saved connection, then press &lt;b&gt;Run&lt;/b&gt; on a cell, &lt;b&gt;Run All&lt;/b&gt;, or &lt;code&gt;%8&lt;/code&gt; in the editor to run the cell at the cursor. Cells run one at a time.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Data Analyst&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;A mode of the AI dock: open the dock (&lt;code&gt;%3&lt;/code&gt;) and choose &lt;b&gt;Data&lt;/b&gt;. Ask about your data in plain words; the assistant queries CSV files and your saved database connections and draws charts inline in the chat.&lt;/li&gt;
&lt;li&gt;Data mode needs at least one saved connection. Add one with &lt;b&gt;Manage Connections…&lt;/b&gt; in the Data row: SQLite, PostgreSQL, MySQL or SQL Server, plus DuckDB in the Full edition.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Diagram&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Tools &amp;gt; Diagram — Flow / ER / System (.npd)&lt;/b&gt; (or &lt;b&gt;Diagram&lt;/b&gt; in the icon row) toggles a Diagram tab: &lt;code&gt;.npd&lt;/code&gt; text on one side, a live canvas on the other.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;New&lt;/b&gt; starts from a Flow chart, ER diagram or System design template. &lt;b&gt;AI Generate&lt;/b&gt; turns a description into &lt;code&gt;.npd&lt;/code&gt; that you review before it is inserted; &lt;b&gt;Import Mermaid&lt;/b&gt; converts a pasted Mermaid flowchart.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Export&lt;/b&gt; writes PNG, JPEG or PDF, plus SVG and HTML when the build includes Qt SVG.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;MCP sidecar (notepatra-mcp)&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;code&gt;notepatra-mcp&lt;/code&gt; is a separate, optional program that lets Claude Desktop, Claude Code and other MCP clients see your open tabs, search, read Noter notes and, with your approval, edit and save.&lt;/li&gt;
&lt;li&gt;Install it with &lt;code&gt;cargo install notepatra-mcp&lt;/code&gt; or from the release page, then register it with your client using the &lt;code&gt;--socket&lt;/code&gt; flag so it talks to the running editor.&lt;/li&gt;
&lt;li&gt;It is local only: the client starts it over stdio and it reaches Notepatra through a per-user local socket (a named pipe on Windows).&lt;/li&gt;
&lt;li&gt;Every write shows an &lt;b&gt;Approve / Deny&lt;/b&gt; card inside Notepatra and is denied automatically if you do not answer. Credential files (SSH keys, &lt;code&gt;.env&lt;/code&gt;, &lt;code&gt;*.pem&lt;/code&gt; and similar) are never readable through it.&lt;/li&gt;
&lt;li&gt;Setup snippets for each client: &lt;a href=&quot;https://notepatra.org/mcp.html&quot;&gt;notepatra.org/mcp.html&lt;/a&gt;.&lt;/li&gt;
&lt;/ul&gt;

</source>
        <translation type="vanished">&lt;h2&gt;Ряд встроенных инструментов&lt;/h2&gt;
&lt;h3&gt;ИИ-помощник&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;Открывается во вкладке и работает с локальными моделями Ollama.&lt;/li&gt;
&lt;li&gt;С его помощью можно объяснять код, искать ошибки, выполнять рефакторинг, создавать тесты, добавлять комментарии, переводить, оптимизировать и готовить черновики документации.&lt;/li&gt;
&lt;li&gt;Кнопка со скрепкой прикрепляет текстовые файлы, изображения, PDF и документы Office как дополнительный контекст запроса.&lt;/li&gt;
&lt;li&gt;Кнопка микрофона включает голосовой ввод, если доступны локальная запись звука и программа командной строки &lt;code&gt;whisper&lt;/code&gt;.&lt;/li&gt;
&lt;li&gt;Кнопка &lt;code&gt;Сбросить&lt;/code&gt; очищает видимый чат и состояние сеанса помощника.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Журнал взаимодействия с ИИ:&lt;/b&gt; каждый запрос и ответ любого ИИ-бэкенда — локального или облачного, включая функцию Extract в Noter, — хранится 7 дней в &lt;b&gt;Инструменты &amp;gt; Журнал взаимодействия с ИИ…&lt;/b&gt;: это таблица аудита, которую можно просматривать и из которой удалены учётные данные. Журнал включён по умолчанию; его можно отключить в &lt;b&gt;Настройки &amp;gt; ИИ&lt;/b&gt;.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Терминал&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;Открывает вкладку встроенного терминала, обычно в папке текущего файла.&lt;/li&gt;
&lt;li&gt;Удобен для команд сборки, git, менеджеров пакетов и быстрой работы в оболочке.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Сравнение&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;Пункт «Сравнить» открывает сравнение файлов или вкладок бок о бок.&lt;/li&gt;
&lt;li&gt;Кнопки навигации переходят между различиями, а &lt;code&gt;Сравнить заново&lt;/code&gt; пересчитывает различия после изменений.&lt;/li&gt;
&lt;li&gt;Изменённые строки и правки на уровне символов подсвечиваются по-разному, поэтому видны и изменённые строки, и изменённые символы.&lt;/li&gt;
&lt;li&gt;Переключателем блокировки разблокируйте панели, исправьте текст прямо в режиме сравнения, затем нажмите &lt;code&gt;Сравнить заново&lt;/code&gt;.&lt;/li&gt;
&lt;li&gt;Обзорная полоса показывает наглядную карту того, где в паре файлов находятся различия.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;JSON / HTML / SQL / скобки&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;JSON-инструменты:&lt;/b&gt; форматирование, сжатие, исправление некорректного JSON, сравнение результата до и после и, при желании, исправление с помощью локального ИИ.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;HTML-инструменты:&lt;/b&gt; форматирование и очистка HTML-содержимого в отдельной панели.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;SQL-форматировщик:&lt;/b&gt; форматирование SQL в верхнем или нижнем регистре и сравнение до и после.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Инструменты для скобок:&lt;/b&gt; поиск парных скобок и помощь в структурном редактировании для приведения кода в порядок.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;REST и Git&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;REST-клиент:&lt;/b&gt; в файле &lt;code&gt;.http&lt;/code&gt; / &lt;code&gt;.rest&lt;/code&gt; сочетание &lt;code&gt;%9&lt;/code&gt; (Инструменты &amp;gt; Отправить запрос) отправляет запрос под курсором; поддерживаются &lt;code&gt;{{variables}}&lt;/code&gt;, окружения из &lt;code&gt;http-client.env.json&lt;/code&gt;, «Импорт cURL» / «Копировать как cURL» и история запросов.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Git-метки на полях:&lt;/b&gt; в изменённых файлах изменённые строки отмечаются прямо на поле редактора.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Noter&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;code&gt;Ctrl+Alt+N&lt;/code&gt; (или ряд значков, или &lt;b&gt;Инструменты &amp;gt; Noter — блокнот для встреч&lt;/b&gt;) включает и выключает Noter: открывает вкладку, а повторное нажатие, когда вкладка активна, закрывает её. Noter — двухпанельное рабочее пространство для встреч (список заметок слева, редактор справа). Всё полностью локально: заметки хранятся в &lt;code&gt;~/Documents/Notepatra/Noter/&lt;/code&gt;, без учётных записей и без ботов.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;+ Noter&lt;/b&gt; (или &lt;code&gt;Ctrl+Alt+M&lt;/code&gt;) создаёт заметку. Небольшая панель инструментов сверху вставляет заголовки разделов &lt;b&gt;Action Items&lt;/b&gt; / &lt;b&gt;What I plan&lt;/b&gt; / &lt;b&gt;To-dos&lt;/b&gt; и пункты с флажками; щёлкните флажок, чтобы отметить пункт выполненным и зачеркнуть строку.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Extract&lt;/b&gt; (кнопка внизу или &lt;code&gt;Ctrl+Alt+E&lt;/code&gt;) обрабатывает заметку настроенным ИИ-бэкендом и возвращает краткое &lt;b&gt;резюме&lt;/b&gt;, а также &lt;b&gt;задачи, решения, вопросы и риски&lt;/b&gt;. Задача, в которой упомянуто время («выпустить сборку завтра в 10 утра»), возвращается с уже заполненными датой и временем.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Напоминания:&lt;/b&gt; щёлкните заметку правой кнопкой мыши, чтобы задать напоминание, или запланируйте задачи прямо из Extract (у каждой есть календарь и выбор времени). Все напоминания отображаются в центральном разделе &lt;b&gt;Reminders&lt;/b&gt; боковой панели, сгруппированные как &lt;i&gt;Overdue / Today / This week / Later&lt;/i&gt;: щёлкните, чтобы открыть заметку, карандаш — чтобы изменить время, ✕ — чтобы удалить. Уведомления на рабочем столе появляются в назначенное время, пока Notepatra запущен, — вкладку Noter открывать не нужно. Напоминания, срок которых наступил, пока Notepatra был закрыт, приходят одним сводным уведомлением при следующем запуске. Повторный запуск Extract помечает уже запланированные пункты, чтобы не было дубликатов.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Сочетания клавиш Noter&lt;/b&gt; (действуют, когда фокус на вкладке Noter): &lt;code&gt;Ctrl+Alt+M&lt;/code&gt; — новая заметка, &lt;code&gt;Ctrl+Alt+J&lt;/code&gt; — переход к полю поиска заметок (быстрое переключение между заметками), &lt;code&gt;Ctrl+Alt+E&lt;/code&gt; — Extract, &lt;code&gt;Ctrl+Alt+T&lt;/code&gt; — переход к разделу Reminders на боковой панели, &lt;code&gt;Ctrl+Alt+B&lt;/code&gt; — показать или скрыть боковую панель, &lt;code&gt;Ctrl+Alt+P&lt;/code&gt; — открыть текущую заметку в отдельном окне, &lt;code&gt;F4&lt;/code&gt; — переключить флажок в текущей строке. &lt;code&gt;Ctrl+Alt+N&lt;/code&gt; включает и выключает саму вкладку Noter из любого места.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Генератор паролей&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;Ряд значков (рядом с &lt;b&gt;ИИ&lt;/b&gt;) или &lt;b&gt;Инструменты &amp;gt; Генератор паролей — пароли / парольные фразы / SSH-ключи&lt;/b&gt; открывает его; повторное нажатие, когда вкладка активна, закрывает её. Он работает полностью автономно: список слов не загружается, сетевых запросов нет, бэкенда нет.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Три страницы&lt;/b&gt; выбираются на левой панели сочетаниями &lt;code&gt;Alt+1&lt;/code&gt;, &lt;code&gt;Alt+2&lt;/code&gt; и &lt;code&gt;Alt+3&lt;/code&gt;. &lt;i&gt;Пароль&lt;/i&gt; составляется из отдельных символов a-z, A-Z, 0-9 и набора символов, безопасных для оболочки (кавычки, обратная косая черта, обратный апостроф и вертикальная черта исключены, чтобы пароль можно было вставить в командную строку, файл YAML или строку подключения); можно добавить свои символы, исключить похожие символы &lt;code&gt;0 O 1 l I&lt;/code&gt; и требовать хотя бы один символ из каждого набора. &lt;i&gt;Парольная фраза&lt;/i&gt; составляется из слов встроенного списка из 2048 слов, поэтому каждое слово даёт ровно 11 бит.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;SSH-ключ.&lt;/b&gt; Создаёт пару ключей OpenSSH — Ed25519 (рекомендуется), ECDSA P-256 / P-384, RSA 3072 / 4096 или RSA 2048 (устаревший) — с необязательной парольной фразой, которая шифрует закрытый ключ так же, как это делает &lt;code&gt;ssh-keygen&lt;/code&gt;. Комментарий намеренно оставлен &lt;b&gt;пустым&lt;/b&gt;: &lt;code&gt;ssh-keygen&lt;/code&gt; записал бы туда &lt;code&gt;user@host&lt;/code&gt;, и ваши имя пользователя и имя компьютера попали бы в каждый файл &lt;code&gt;authorized_keys&lt;/code&gt;, куда вставлен ключ. Строка открытого ключа и его отпечаток SHA256 показываются сразу; закрытый ключ скрыт, пока вы не установите флажок &lt;b&gt;Показать закрытый ключ&lt;/b&gt;. &lt;b&gt;Сохранить закрытый ключ…&lt;/b&gt; устанавливает для файла права &lt;code&gt;0600&lt;/code&gt; до записи, отказывается перезаписывать существующий файл и записывает рядом файл &lt;code&gt;.pub&lt;/code&gt;. Генерация выполняется вне потока интерфейса, поэтому RSA-4096 занимает несколько секунд, не замораживая окно.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Число бит — настоящее.&lt;/b&gt; Это двоичный логарифм количества различных значений, которые могут дать текущие настройки, а не оценка того, насколько сложным выглядит результат. Если установить флажок &lt;b&gt;Хотя бы один из каждого набора&lt;/b&gt;, число немного уменьшится — это правильно, потому что такая гарантия исключает все пароли, в которых нет символов какого-либо набора.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Ничего не сохраняется.&lt;/b&gt; Эта вкладка — не редактор, поэтому ничего из показанного в ней не записывается в &lt;code&gt;session.json&lt;/code&gt;, не отправляется ИИ-бэкенду и недоступно подключённому MCP-клиенту. На диск ничего не попадает, пока вы не выберете &lt;b&gt;Сохранить закрытый ключ…&lt;/b&gt;. &lt;b&gt;Копировать&lt;/b&gt; помещает значение в системный буфер обмена и забирает его обратно через 30 секунд, если за это время вы не скопировали что-то другое; такая очистка срабатывает для закрытого ключа, но не для открытого. Используйте &lt;b&gt;Вставить в редактор&lt;/b&gt; или &lt;b&gt;Открыть в новой вкладке&lt;/b&gt;, если значение действительно нужно в файле.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Случайность&lt;/b&gt; берётся из системного источника случайных чисел через ядро на Rust — одинаково для паролей, парольных фраз и ключей.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Панель просмотра&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Вид &amp;gt; Панель просмотра&lt;/b&gt; (&lt;code&gt;%7&lt;/code&gt; или &lt;b&gt;Просмотр&lt;/b&gt; в ряду значков) открывает рядом с редактором панель, которая отображает текущую вкладку и следует за вами при переключении вкладок.&lt;/li&gt;
&lt;li&gt;Вкладки &lt;b&gt;Markdown&lt;/b&gt; и &lt;b&gt;HTML&lt;/b&gt; отображаются в реальном времени по мере ввода.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Отображение HTML:&lt;/b&gt; редакция Lite и все сборки для macOS используют базовое отображение (старый HTML и небольшая часть CSS, без скриптов); тогда в заголовке написано &lt;b&gt;Просмотр HTML (базовый)&lt;/b&gt;. Редакция Full в Linux и Windows использует браузерный движок с отключёнными скриптами и без загрузки чего-либо из сети, а для файлов больше примерно 1,5 МБ переходит на базовое отображение. Строка под заголовком сообщает, какой вариант вы видите.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Открыть в браузере&lt;/b&gt; в заголовке панели (только для вкладок HTML) открывает сохранённый файл в браузере по умолчанию, который показывает настоящую страницу. Показывается последняя сохранённая версия, поэтому сначала сохраните файл; вкладку без имени нужно сохранить, прежде чем её можно будет открыть.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Блокноты Jupyter&lt;/b&gt; (&lt;code&gt;.ipynb&lt;/code&gt;) показываются только для чтения: ячейки Markdown и кода с сохранёнными результатами.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;SQL-блокноты:&lt;/b&gt; SQL-файл, разделённый строками &lt;code&gt;-- %%&lt;/code&gt;, превращается в список ячеек. Выберите сохранённое подключение, затем нажмите &lt;b&gt;Выполнить&lt;/b&gt; в ячейке, &lt;b&gt;Выполнить все&lt;/b&gt; или &lt;code&gt;%8&lt;/code&gt; в редакторе, чтобы выполнить ячейку под курсором. Ячейки выполняются по одной.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Аналитик данных&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;Это режим панели ИИ: откройте панель (&lt;code&gt;%3&lt;/code&gt;) и выберите &lt;b&gt;Данные&lt;/b&gt;. Задавайте вопросы о своих данных простыми словами; помощник выполняет запросы к CSV-файлам и сохранённым подключениям к базам данных и рисует графики прямо в чате.&lt;/li&gt;
&lt;li&gt;Для режима «Данные» нужно хотя бы одно сохранённое подключение. Добавьте его кнопкой &lt;b&gt;Управление подключениями…&lt;/b&gt; в строке «Данные»: SQLite, PostgreSQL, MySQL или SQL Server, а в редакции Full также DuckDB.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Диаграмма&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Инструменты &amp;gt; Диаграмма — блок-схема / ER / архитектура (.npd)&lt;/b&gt; (или &lt;b&gt;Диаграмма&lt;/b&gt; в ряду значков) открывает и закрывает вкладку диаграммы: текст &lt;code&gt;.npd&lt;/code&gt; с одной стороны и живой холст с другой.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Создать&lt;/b&gt; начинает с шаблона блок-схемы, ER-диаграммы или архитектуры системы. &lt;b&gt;ИИ-генерация&lt;/b&gt; превращает описание в &lt;code&gt;.npd&lt;/code&gt;, который вы проверяете перед вставкой; &lt;b&gt;Импорт Mermaid&lt;/b&gt; преобразует вставленную блок-схему Mermaid.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Экспорт&lt;/b&gt; сохраняет в PNG, JPEG или PDF, а также в SVG и HTML, если сборка включает Qt SVG.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Сопутствующая программа MCP (notepatra-mcp)&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;code&gt;notepatra-mcp&lt;/code&gt; — отдельная необязательная программа, которая позволяет Claude Desktop, Claude Code и другим MCP-клиентам видеть открытые вкладки, выполнять поиск, читать заметки Noter и — с вашего одобрения — редактировать и сохранять.&lt;/li&gt;
&lt;li&gt;Установите её командой &lt;code&gt;cargo install notepatra-mcp&lt;/code&gt; или со страницы выпусков, затем зарегистрируйте в своём клиенте с флагом &lt;code&gt;--socket&lt;/code&gt;, чтобы она связывалась с запущенным редактором.&lt;/li&gt;
&lt;li&gt;Она работает только локально: клиент запускает её через stdio, а она подключается к Notepatra через локальный сокет пользователя (именованный канал в Windows).&lt;/li&gt;
&lt;li&gt;Каждая операция записи показывает в Notepatra карточку &lt;b&gt;Одобрить / Отклонить&lt;/b&gt; и автоматически отклоняется, если вы не ответите. Файлы с учётными данными (SSH-ключи, &lt;code&gt;.env&lt;/code&gt;, &lt;code&gt;*.pem&lt;/code&gt; и т. п.) через неё никогда не читаются.&lt;/li&gt;
&lt;li&gt;Примеры настройки для каждого клиента: &lt;a href=&quot;https://notepatra.org/mcp.html&quot;&gt;notepatra.org/mcp.html&lt;/a&gt;.&lt;/li&gt;
&lt;/ul&gt;

</translation>
    </message>
    <message>
        <source>&lt;h2&gt;Tools, Utilities, and Panels&lt;/h2&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Markdown tools:&lt;/b&gt; convert selections into lists, tables, headings, links, and code blocks.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Hex viewer:&lt;/b&gt; open a saved file in hex view.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Hash tools:&lt;/b&gt; MD5, SHA-1, SHA-256, and SHA-512 are available under &lt;b&gt;Tools&lt;/b&gt;.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Base64 tools:&lt;/b&gt; encode or decode selected text directly from the &lt;b&gt;Tools&lt;/b&gt; menu.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Measurement tools:&lt;/b&gt; &lt;b&gt;Tools &amp;gt; Measurement&lt;/b&gt; lets you turn document rulers and a crosshair pixel measure on or off when you need them.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Encoding tools:&lt;/b&gt; UTF-8, BOM, UTF-16, legacy encodings, and EOL conversion are built into the menu bar workflow.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Macros:&lt;/b&gt; record and replay editor actions from the &lt;b&gt;Macro&lt;/b&gt; menu.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Plugins:&lt;/b&gt; the built-in formatter panels are in the Tools menu; the Plugins menu lists any compatible plugins you install.&lt;/li&gt;
&lt;/ul&gt;

</source>
        <translation type="vanished">&lt;h2&gt;Инструменты, утилиты и панели&lt;/h2&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Инструменты Markdown:&lt;/b&gt; преобразование выделенного текста в списки, таблицы, заголовки, ссылки и блоки кода.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Hex-просмотр:&lt;/b&gt; откройте сохранённый файл в шестнадцатеричном виде.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Хеш-функции:&lt;/b&gt; MD5, SHA-1, SHA-256 и SHA-512 доступны в меню &lt;b&gt;Инструменты&lt;/b&gt;.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Base64:&lt;/b&gt; кодируйте и декодируйте выделенный текст прямо из меню &lt;b&gt;Инструменты&lt;/b&gt;.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Инструменты измерения:&lt;/b&gt; в меню &lt;b&gt;Инструменты &amp;gt; Измерение&lt;/b&gt; можно включать и выключать линейки документа и пиксельное перекрестие, когда они нужны.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Кодировки:&lt;/b&gt; UTF-8, BOM, UTF-16, устаревшие кодировки и преобразование концов строк встроены в меню.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Макросы:&lt;/b&gt; записывайте и воспроизводите действия редактора из меню &lt;b&gt;Макросы&lt;/b&gt;.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Плагины:&lt;/b&gt; встроенные панели форматировщиков находятся в меню «Инструменты»; меню «Плагины» показывает установленные совместимые плагины.&lt;/li&gt;
&lt;/ul&gt;

</translation>
    </message>
    <message>
        <location line="+122"/>
        <source>&lt;h2&gt;Language and Lexer Behavior&lt;/h2&gt;
&lt;ul&gt;
&lt;li&gt;Language detection follows file extensions where possible, but you can override it at any time from the &lt;b&gt;Language&lt;/b&gt; menu.&lt;/li&gt;
&lt;li&gt;If a file uses an uncommon extension, set the language manually once and work with the correct lexer, folding, and keyword highlighting immediately.&lt;/li&gt;
&lt;li&gt;The same language and theme styling is intended to stay consistent across Linux, Windows, macOS, and Linux ARM builds.&lt;/li&gt;
&lt;/ul&gt;

</source>
        <translation>&lt;h2&gt;Синтаксис и поведение лексеров&lt;/h2&gt;
&lt;ul&gt;
&lt;li&gt;Синтаксис определяется по расширению файла, когда это возможно, но его можно в любой момент изменить в меню &lt;b&gt;Синтаксис&lt;/b&gt;.&lt;/li&gt;
&lt;li&gt;Если у файла необычное расширение, один раз выберите синтаксис вручную — и сразу получите правильный лексер, свёртку и подсветку ключевых слов.&lt;/li&gt;
&lt;li&gt;Оформление синтаксиса и тем должно быть одинаковым в сборках для Linux, Windows, macOS и Linux ARM.&lt;/li&gt;
&lt;/ul&gt;

</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>&lt;h2&gt;Useful Shortcuts&lt;/h2&gt;
&lt;ul&gt;
&lt;li&gt;&lt;code&gt;Ctrl+N&lt;/code&gt; new file, &lt;code&gt;Ctrl+O&lt;/code&gt; open, &lt;code&gt;Ctrl+S&lt;/code&gt; save, &lt;code&gt;Ctrl+W&lt;/code&gt; close tab&lt;/li&gt;
&lt;li&gt;&lt;code&gt;Ctrl+F&lt;/code&gt; find, &lt;code&gt;%4&lt;/code&gt; replace, &lt;code&gt;Ctrl+Shift+F&lt;/code&gt; find in files, &lt;code&gt;Ctrl+G&lt;/code&gt; go to line&lt;/li&gt;
&lt;li&gt;&lt;code&gt;%3&lt;/code&gt; AI Assistant, &lt;code&gt;%5&lt;/code&gt; Terminal, &lt;code&gt;Ctrl+Shift+R&lt;/code&gt; REST Client, &lt;code&gt;%9&lt;/code&gt; Send Request (.http), &lt;code&gt;Ctrl+Shift+E&lt;/code&gt; Workspace&lt;/li&gt;
&lt;li&gt;&lt;code&gt;Ctrl+Alt+N&lt;/code&gt; toggle Noter, &lt;code&gt;Ctrl+Alt+M&lt;/code&gt; new note in Noter (full Noter shortcut list in the Noter section above)&lt;/li&gt;
&lt;li&gt;&lt;code&gt;%6&lt;/code&gt; full screen, &lt;code&gt;Ctrl+=&lt;/code&gt; / &lt;code&gt;Ctrl+-&lt;/code&gt; zoom, &lt;code&gt;Ctrl+0&lt;/code&gt; reset zoom&lt;/li&gt;
&lt;/ul&gt;

</source>
        <translation>&lt;h2&gt;Полезные сочетания клавиш&lt;/h2&gt;
&lt;ul&gt;
&lt;li&gt;&lt;code&gt;Ctrl+N&lt;/code&gt; — новый файл, &lt;code&gt;Ctrl+O&lt;/code&gt; — открыть, &lt;code&gt;Ctrl+S&lt;/code&gt; — сохранить, &lt;code&gt;Ctrl+W&lt;/code&gt; — закрыть вкладку&lt;/li&gt;
&lt;li&gt;&lt;code&gt;Ctrl+F&lt;/code&gt; — найти, &lt;code&gt;%4&lt;/code&gt; — заменить, &lt;code&gt;Ctrl+Shift+F&lt;/code&gt; — найти в файлах, &lt;code&gt;Ctrl+G&lt;/code&gt; — перейти к строке&lt;/li&gt;
&lt;li&gt;&lt;code&gt;%3&lt;/code&gt; — ИИ-помощник, &lt;code&gt;%5&lt;/code&gt; — терминал, &lt;code&gt;Ctrl+Shift+R&lt;/code&gt; — REST-клиент, &lt;code&gt;%9&lt;/code&gt; — отправить запрос (.http), &lt;code&gt;Ctrl+Shift+E&lt;/code&gt; — рабочая область&lt;/li&gt;
&lt;li&gt;&lt;code&gt;Ctrl+Alt+N&lt;/code&gt; — показать или скрыть Noter, &lt;code&gt;Ctrl+Alt+M&lt;/code&gt; — новая заметка в Noter (полный список сочетаний Noter — в разделе Noter выше)&lt;/li&gt;
&lt;li&gt;&lt;code&gt;%6&lt;/code&gt; — полноэкранный режим, &lt;code&gt;Ctrl+=&lt;/code&gt; / &lt;code&gt;Ctrl+-&lt;/code&gt; — масштаб, &lt;code&gt;Ctrl+0&lt;/code&gt; — сбросить масштаб&lt;/li&gt;
&lt;/ul&gt;

</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>&lt;h2&gt;Practical Tip&lt;/h2&gt;
&lt;p&gt;If you are unsure where a feature lives, first check the &lt;b&gt;Help&lt;/b&gt; menu for this guide and the shortcut list. Then use the icon row for the main workflows and the &lt;b&gt;Tools&lt;/b&gt; and &lt;b&gt;Utilities&lt;/b&gt; menus for the deeper editing and utility commands.&lt;/p&gt;
</source>
        <translation>&lt;h2&gt;Практический совет&lt;/h2&gt;
&lt;p&gt;Если не знаете, где находится функция, сначала загляните в меню &lt;b&gt;Справка&lt;/b&gt; — там это руководство и список сочетаний клавиш. Затем используйте ряд значков для основных сценариев работы, а меню &lt;b&gt;Инструменты&lt;/b&gt; и &lt;b&gt;Утилиты&lt;/b&gt; — для более сложных команд редактирования и вспомогательных команд.&lt;/p&gt;
</translation>
    </message>
    <message>
        <location line="+265"/>
        <source>Toggle File Explorer · visible inside the AI dock when on (Ctrl+Shift+E)</source>
        <translation>Показать или скрыть проводник файлов · отображается внутри панели ИИ, когда включён (Ctrl+Shift+E)</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>FILES</source>
        <translation>ФАЙЛЫ</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Click to toggle file explorer</source>
        <translation>Нажмите, чтобы показать или скрыть проводник файлов</translation>
    </message>
    <message>
        <location line="+95"/>
        <source>Coding Mode — open something to work on</source>
        <translation>Режим «Код» — откройте что-нибудь для работы</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&lt;b&gt;Coding Mode&lt;/b&gt; works best with a folder or file open so the AI can read, edit, and run git operations against real workspace files.</source>
        <translation>&lt;b&gt;Режим «Код»&lt;/b&gt; лучше всего работает с открытой папкой или файлом: тогда ИИ может читать, редактировать и выполнять операции git над реальными файлами рабочей области.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Pick one — you can always change later:</source>
        <translation>Выберите вариант — его всегда можно изменить позже:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open Folder…</source>
        <translation>Открыть папку…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Open File…</source>
        <translation>Открыть файл…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Skip — continue without a workspace</source>
        <translation>Пропустить — продолжить без рабочей области</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Open Folder as Workspace</source>
        <translation>Открыть папку как рабочую область</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Open File(s)</source>
        <translation>Открыть файлы</translation>
    </message>
    <message>
        <location line="+2243"/>
        <location line="+27"/>
        <source>Save failed</source>
        <translation>Не удалось сохранить</translation>
    </message>
    <message>
        <location filename="../src/save_report.h" line="+44"/>
        <source>Could not write to:

%1</source>
        <translation>Не удалось записать файл:

%1</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="-1955"/>
        <source>Restoring session...</source>
        <translation>Восстановление сеанса...</translation>
    </message>
    <message>
        <location line="+1639"/>
        <source>Could not open: %1 (not found or not a file)</source>
        <translation>Не удалось открыть: %1 (не найден или не является файлом)</translation>
    </message>
    <message>
        <source>Could not write to:

%1

The file may be read-only, locked by another application, or you may lack write permission.</source>
        <translation type="vanished">Не удалось записать файл:

%1

Возможно, файл доступен только для чтения, заблокирован другим приложением или у вас нет прав на запись.</translation>
    </message>
    <message>
        <location line="+374"/>
        <source>Save As</source>
        <translation>Сохранить как</translation>
    </message>
    <message>
        <source>Could not write to:

%1

The path may be invalid, the target drive read-only, or you may lack write permission.</source>
        <translation type="vanished">Не удалось записать файл:

%1

Возможно, путь недопустим, целевой диск доступен только для чтения или у вас нет прав на запись.</translation>
    </message>
    <message>
        <location line="+70"/>
        <location line="+55"/>
        <source>Save</source>
        <translation>Сохранить</translation>
    </message>
    <message>
        <location line="-54"/>
        <location line="+55"/>
        <source>Save changes to %1?</source>
        <translation>Сохранить изменения в %1?</translation>
    </message>
    <message>
        <source>Could not write to:

%1

Close cancelled — your edits are still in the tab.</source>
        <translation type="vanished">Не удалось записать файл:

%1

Закрытие отменено — ваши правки по-прежнему во вкладке.</translation>
    </message>
    <message>
        <location line="-39"/>
        <source>Save File</source>
        <translation>Сохранить файл</translation>
    </message>
    <message>
        <source>Could not write to:

%1

Close cancelled.</source>
        <translation type="vanished">Не удалось записать файл:

%1

Закрытие отменено.</translation>
    </message>
    <message>
        <location line="+202"/>
        <location line="+16"/>
        <location line="+5"/>
        <source>Rename</source>
        <translation>Переименовать</translation>
    </message>
    <message>
        <location line="-20"/>
        <source>New filename:</source>
        <translation>Новое имя файла:</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>&quot;%1&quot; is not a valid file name. A name cannot contain a path separator.</source>
        <translation>«%1» — недопустимое имя файла. Имя не может содержать разделитель пути.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>A file named &quot;%1&quot; already exists in this folder.

Nothing was renamed.</source>
        <translation>Файл с именем «%1» уже существует в этой папке.

Ничего не переименовано.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Rename failed</source>
        <translation>Не удалось переименовать</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not rename &quot;%1&quot; to &quot;%2&quot;.

%3</source>
        <translation>Не удалось переименовать «%1» в «%2».

%3</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>&amp;File</source>
        <translation>&amp;Файл</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;New</source>
        <translation>&amp;Новый</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Open...</source>
        <translation>&amp;Открыть...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Open</source>
        <translation>Открыть</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>All Files (*)</source>
        <comment>file dialog filter: translate the words only; keep (*) and add no other ASCII parentheses</comment>
        <translation>Все файлы (*)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open Folder as Workspace...</source>
        <translation>Открыть папку как рабочую область...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open Folder</source>
        <translation>Открыть папку</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Reload from Disk</source>
        <translation>Перезагрузить с диска</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&amp;Save</source>
        <translation>&amp;Сохранить</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save &amp;As...</source>
        <translation>Сохранить &amp;как...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save a Copy As...</source>
        <translation>Сохранить копию как...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Save a Copy As</source>
        <translation>Сохранить копию как</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Save All</source>
        <translation>Сохранить все</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Rename...</source>
        <translation>Переименовать...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&amp;Close</source>
        <translation>&amp;Закрыть</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close All</source>
        <translation>Закрыть все</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close All BUT This</source>
        <translation>Закрыть все, кроме текущей</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Close All to the Left</source>
        <translation>Закрыть все слева</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Close All to the Right</source>
        <translation>Закрыть все справа</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&amp;Print...</source>
        <translation>&amp;Печать...</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Recent &amp;Files</source>
        <translation>Недавние &amp;файлы</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>E&amp;xit</source>
        <translation>В&amp;ыход</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&amp;Edit</source>
        <translation>&amp;Правка</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Undo</source>
        <translation>&amp;Отменить</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Redo</source>
        <translation>&amp;Повторить</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Cu&amp;t</source>
        <translation>&amp;Вырезать</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Copy</source>
        <translation>&amp;Копировать</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Paste</source>
        <translation>Вст&amp;авить</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Delete</source>
        <translation>&amp;Удалить</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Select &amp;All</source>
        <translation>Вы&amp;делить всё</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy to Clipboard</source>
        <translation>Копировать в буфер обмена</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy Full Path</source>
        <translation>Копировать полный путь</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy Filename</source>
        <translation>Копировать имя файла</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy Directory</source>
        <translation>Копировать путь к папке</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Convert Case to</source>
        <translation>Изменить регистр</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;UPPERCASE</source>
        <translation>&amp;ВЕРХНИЙ РЕГИСТР</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&amp;lowercase</source>
        <translation>&amp;нижний регистр</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&amp;Proper Case</source>
        <translation>&amp;Каждое Слово С Заглавной</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&amp;Sentence case</source>
        <translation>Как в &amp;предложениях</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&amp;iNVERT cASE</source>
        <translation>&amp;иНВЕРТИРОВАТЬ рЕГИСТР</translation>
    </message>
    <message>
        <source>Line Opera&amp;tions</source>
        <translation type="vanished">Операции со с&amp;троками</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>&amp;Duplicate Current Line</source>
        <translation>&amp;Дублировать текущую строку</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>D&amp;elete Current Line</source>
        <translation>&amp;Удалить текущую строку</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Move Line &amp;Up</source>
        <translation>Переместить строку &amp;вверх</translation>
    </message>
    <message>
        <source>Move Line &amp;Down</source>
        <translation type="vanished">Переместить строку в&amp;низ</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Sort Lexicographically &amp;Ascending</source>
        <translation>Сортировать лексикографически по возр&amp;астанию</translation>
    </message>
    <message>
        <source>Sort Lexicographically &amp;Descending</source>
        <translation type="vanished">Сортировать лексикографически по уб&amp;ыванию</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Sort as &amp;Integers Ascending</source>
        <translation>Сортировать как &amp;целые числа по возрастанию</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Sort as Integers Descending</source>
        <translation>Сортировать как целые числа по убыванию</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Sort by &amp;Length Ascending</source>
        <translation>Сортировать по дл&amp;ине по возрастанию</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Sort by Length Descending</source>
        <translation>Сортировать по длине по убыванию</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&amp;Remove Duplicate Lines</source>
        <translation>Удалить &amp;повторяющиеся строки</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Remove Consecutive Duplicate Lines</source>
        <translation>Удалить подряд идущие повторяющиеся строки</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Remove Empty Lines</source>
        <translation>Удалить пустые строки</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Remove Blank Lines</source>
        <translation>Удалить пустые строки и строки из пробелов</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>&amp;Join Lines</source>
        <translation>&amp;Объединить строки</translation>
    </message>
    <message>
        <source>&amp;Reverse Line Order</source>
        <translation type="vanished">Обра&amp;тный порядок строк</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Comment/Uncomment</source>
        <translation>Закомментировать/раскомментировать</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle &amp;Line Comment</source>
        <translation>Переключить &amp;строчный комментарий</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Toggle &amp;Block Comment</source>
        <translation>Переключить &amp;блочный комментарий</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>&amp;Comment Line</source>
        <translation>&amp;Закомментировать строку</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&amp;Uncomment Line</source>
        <translation>&amp;Раскомментировать строку</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Co&amp;mment Block</source>
        <translation>Закомментировать бл&amp;ок</translation>
    </message>
    <message>
        <source>Un&amp;comment Block</source>
        <translation type="vanished">Раскомментировать бло&amp;к</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Blank Operations</source>
        <translation>Операции с пробелами</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Trim &amp;Trailing Space</source>
        <translation>Удалить пробелы в &amp;конце строк</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Trim &amp;Leading Space</source>
        <translation>Удалить пробелы в &amp;начале строк</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Trim &amp;Both</source>
        <translation>Удалить пробелы с &amp;обеих сторон</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>TAB to &amp;Space</source>
        <translation>TAB в &amp;пробелы</translation>
    </message>
    <message>
        <source>Space to TA&amp;B</source>
        <translation type="vanished">Пробелы в TA&amp;B</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>EOL Conversion</source>
        <translation>Формат конца строк</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Insert</source>
        <translation>Вставка</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Date &amp;Time (short)  — 2026-04-20 13:45</source>
        <translation>Дата и &amp;время (краткий формат)  — 2026-04-20 13:45</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&amp;Date (yyyy-MM-dd)</source>
        <translation>&amp;Дата (yyyy-MM-dd)</translation>
    </message>
    <message>
        <source>Date (long)  — April 20, 2026</source>
        <translation type="vanished">Дата (полный формат)  — April 20, 2026</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>T&amp;ime (HH:mm:ss)</source>
        <translation>Вре&amp;мя (HH:mm:ss)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>ISO 8601 timestamp</source>
        <translation>Метка времени ISO 8601</translation>
    </message>
    <message>
        <location line="+77"/>
        <source>&amp;Search</source>
        <translation>П&amp;оиск</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Find...</source>
        <translation>&amp;Найти...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find in Files...</source>
        <translation>Найти в файлах...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find &amp;Next</source>
        <translation>Найти &amp;далее</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Find &amp;Previous</source>
        <translation>Найти &amp;ранее</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&amp;Replace...</source>
        <translation>&amp;Заменить...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Mark...</source>
        <translation>По&amp;метить...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&amp;Go to Line...</source>
        <translation>Перейти к &amp;строке...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Go to Matching &amp;Brace</source>
        <translation>Перейти к парной ско&amp;бке</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Bookmarks</source>
        <translation>Закладки</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle Bookmark</source>
        <translation>Переключить закладку</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Next Bookmark</source>
        <translation>Следующая закладка</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Previous Bookmark</source>
        <translation>Предыдущая закладка</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Clear All Bookmarks</source>
        <translation>Удалить все закладки</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&amp;View</source>
        <translation>&amp;Вид</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Always on Top</source>
        <translation>Поверх всех окон</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Toggle Full-Screen Mode</source>
        <translation>Полноэкранный режим</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Preview Pane</source>
        <translation>Панель просмотра</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>Run SQL Cell</source>
        <translation>Выполнить SQL-ячейку</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Run SQL Cell and Advance</source>
        <translation>Выполнить SQL-ячейку и перейти к следующей</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>Show Symbol</source>
        <translation>Отображение символов</translation>
    </message>
    <message>
        <location line="+38"/>
        <source>Show Space and Tab</source>
        <translation>Показывать пробелы и табуляции</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show End of Line</source>
        <translation>Показывать концы строк</translation>
    </message>
    <message>
        <source>Show Non-Printing Characters</source>
        <translation type="vanished">Показывать непечатаемые символы</translation>
    </message>
    <message>
        <source>Reveal invisible Unicode characters such as ZWSP, NBSP and bidirectional controls</source>
        <translation type="vanished">Показывать невидимые символы Юникода, например ZWSP, NBSP и управляющие символы направления текста</translation>
    </message>
    <message>
        <source>Show Control Characters &amp;&amp; Unicode EOL</source>
        <translation type="vanished">Показывать управляющие символы &amp;&amp; концы строк Юникода</translation>
    </message>
    <message>
        <source>Reveal C0/C1 control characters and NEL, LS and PS</source>
        <translation type="vanished">Показывать управляющие символы C0/C1, а также NEL, LS и PS</translation>
    </message>
    <message>
        <source>Show Every Other Invisible Character</source>
        <translation type="vanished">Показывать все прочие невидимые символы</translation>
    </message>
    <message>
        <source>Everything Notepad++&apos;s tables miss: variation selectors, tag characters, Hangul fillers and the rest of Unicode&apos;s format category</source>
        <translation type="vanished">Всё, что упускают таблицы Notepad++: селекторы вариантов, символы тегов, заполнители хангыля и остальная категория форматирующих символов Юникода</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Show All Characters</source>
        <translation>Показывать все символы</translation>
    </message>
    <message>
        <source>Non-Printing Character Display</source>
        <translation type="vanished">Отображение непечатаемых символов</translation>
    </message>
    <message>
        <source>Abbreviation</source>
        <translation type="vanished">Сокращение</translation>
    </message>
    <message>
        <location line="+38"/>
        <source>Draw U+200B as &quot;ZWSP&quot;</source>
        <translation>Показывать U+200B как «ZWSP»</translation>
    </message>
    <message>
        <source>Codepoint</source>
        <translation type="vanished">Кодовая точка</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Draw U+200B as &quot;U+200B&quot;</source>
        <translation>Показывать U+200B как «U+200B»</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Show Indent Guide</source>
        <translation>Показывать направляющие отступов</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Show Wrap Symbol</source>
        <translation>Показывать символ переноса</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Zoom</source>
        <translation>Масштаб</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Zoom In</source>
        <translation>Увеличить</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Zoom Out</source>
        <translation>Уменьшить</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Restore Default Zoom</source>
        <translation>Восстановить масштаб</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Word Wrap</source>
        <translation>Перенос строк</translation>
    </message>
    <message>
        <location line="+26"/>
        <location line="+1"/>
        <source>Fold All</source>
        <translation>Свернуть все</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Unfold All</source>
        <translation>Развернуть все</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Summary...</source>
        <translation>Сводка...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Summary</source>
        <translation>Сводка</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Path: %1
Lines: %2
Length: %3
Language: %4
Encoding: %5
EOL: %6</source>
        <translation>Путь: %1
Строк: %2
Длина: %3
Синтаксис: %4
Кодировка: %5
Конец строки: %6</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>(unsaved)</source>
        <translation>(не сохранён)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Folder as Workspace</source>
        <translation>Папка как рабочая область</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Folder as Workspace requires Coding mode in the AI dock.</source>
        <translation>Для режима «Папка как рабочая область» нужен режим «Код» в панели ИИ.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Function List</source>
        <translation>Список функций</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>&amp;Tools</source>
        <translation>&amp;Инструменты</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>AI</source>
        <translation>ИИ</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Dock AI Assistant on Right</source>
        <translation>ИИ-помощник справа</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Toggle the AI Assistant as a right-side panel — 3-column layout with file tree on left, editor in middle.</source>
        <translation>Показать/скрыть ИИ-помощника в виде правой панели — трёхколоночная раскладка: дерево файлов слева, редактор посередине.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>AI Assistant</source>
        <translation>ИИ-помощник</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Toggle the AI Assistant dock (right side). Persistent chat that sees all your open files + workspace. Configure backends in Settings → Preferences → AI.</source>
        <translation>Показать/скрыть панель ИИ-помощника (справа). Постоянный чат, который видит все открытые файлы и рабочую область. Бэкенды настраиваются в меню Настройки → Параметры → ИИ.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>AI Interaction Log…</source>
        <translation>Журнал взаимодействия с ИИ…</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Audit every request/response sent to cloud or local LLMs in the last 7 days. SQLite-backed, credential-scrubbed, opt-out-able.</source>
        <translation>Просмотр всех запросов и ответов облачных и локальных LLM за последние 7 дней. Хранится в SQLite, учётные данные вычищаются, ведение журнала можно отключить.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Search</source>
        <translation>Поиск</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Recursively search file names AND file contents across a folder tree, streamed to a clickable tree.</source>
        <translation>Рекурсивный поиск по именам И содержимому файлов во всём дереве папок, результаты по мере поступления выводятся в дерево с переходом по щелчку.</translation>
    </message>
    <message>
        <location line="-3"/>
        <location line="+45"/>
        <source>Project Search</source>
        <translation>Поиск по проекту</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Workflow</source>
        <translation>Рабочий процесс</translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+12"/>
        <source>Terminal</source>
        <translation>Терминал</translation>
    </message>
    <message>
        <location line="-9"/>
        <source>Opens a terminal in a new tab.</source>
        <translation>Открывает терминал в новой вкладке.</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Markdown Converter</source>
        <translation>Конвертер Markdown</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Selection → Markdown Table</source>
        <translation>Выделенное → таблица Markdown</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Selection → Markdown List</source>
        <translation>Выделенное → список Markdown</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Selection → Markdown Code Block</source>
        <translation>Выделенное → блок кода Markdown</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Selection → Bold</source>
        <translation>Выделенное → полужирный</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Selection → Italic</source>
        <translation>Выделенное → курсив</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Selection → Link</source>
        <translation>Выделенное → ссылка</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Selection → Heading</source>
        <translation>Выделенное → заголовок</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>HTML → Markdown (strip tags)</source>
        <translation>HTML → Markdown (удалить теги)</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>REST Client (.http)</source>
        <translation>REST-клиент (.http)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Opens REST client in a new tab. Select HTTP request first.</source>
        <translation>Открывает REST-клиент в новой вкладке. Сначала выделите HTTP-запрос.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>REST Client</source>
        <translation>REST-клиент</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Send Request</source>
        <translation>Отправить запрос</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Send the request under the caret in a .http or .rest file to the REST Client.</source>
        <translation>Отправить в REST-клиент запрос, на котором стоит курсор, в файле .http или .rest.</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>Noter — Meeting Thinkpad (toggle)</source>
        <translation>Noter — блокнот для встреч (показать/скрыть)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Toggle Noter — meeting notes with AI Extract (summary + action items) and reminders that fire while Notepatra is running. New note: Ctrl+Alt+M.</source>
        <translation>Показать/скрыть Noter — заметки встреч с ИИ-извлечением (сводка + задачи) и напоминаниями, которые срабатывают, пока Notepatra запущен. Новая заметка: Ctrl+Alt+M.</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Diagram — Flow / ER / System (.npd)</source>
        <translation>Диаграмма — блок-схема / ER / архитектура (.npd)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Author flow charts, ER diagrams and system designs in .npd text with a live canvas preview, AI generation, and PNG/SVG/PDF/HTML export.</source>
        <translation>Создание блок-схем, ER-диаграмм и схем архитектуры систем в текстовом формате .npd с живым предпросмотром, ИИ-генерацией и экспортом в PNG/SVG/PDF/HTML.</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>Password Generator — Passwords / Passphrases / SSH keys</source>
        <translation>Генератор паролей — пароли / парольные фразы / SSH-ключи</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Generate random passwords, word passphrases or SSH key pairs (Ed25519, ECDSA, RSA) from the OS random source, with a live entropy readout. Nothing is written to disk until you save a key, and the clipboard self-clears.</source>
        <translation>Генерация случайных паролей, парольных фраз из слов или пар SSH-ключей (Ed25519, ECDSA, RSA) из системного источника случайных чисел с отображением энтропии в реальном времени. Ничего не записывается на диск, пока вы не сохраните ключ, а буфер обмена очищается автоматически.</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>Hex Editor — View Binary</source>
        <translation>Hex-редактор — просмотр двоичных данных</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Hex Editor</source>
        <translation>Hex-редактор</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Save the file first to view in hex mode.</source>
        <translation>Чтобы открыть файл в hex-режиме, сначала сохраните его.</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>How AI Assistant Works...</source>
        <translation>Как работает ИИ-помощник...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>AI Assistant — How It Works</source>
        <translation>ИИ-помощник — как это работает</translation>
    </message>
    <message>
        <source>AI ASSISTANT (Ollama Integration)

Prerequisites:
  1. Install Ollama:  curl -fsSL https://ollama.com/install.sh | sh
  2. Pull a model:    ollama pull qwen3.5:9b
  3. Start server:    ollama serve

Usage:
  1. Select code in the editor
  2. Open AI panel:  Ctrl+Shift+A
  3. Click an action:
       Explain     — explains what the code does
       Find Bugs   — spots issues and suggests fixes
       Refactor    — rewrites code cleaner
       Write Tests — generates unit tests
       Add Comments — annotates the code
       Generate Docs — adds docstrings/JSDoc
       Optimize    — performance improvements
       Translate   — converts to another language
  4. Or type any custom prompt
  5. Click &apos;Insert at Cursor&apos; or &apos;Replace Selection&apos;

Models: qwen3.5:9b (default), llama3.2:3b, codellama:7b,
        deepseek-coder:6.7b, mistral:7b, phi3:mini

All processing is LOCAL. Nothing leaves your machine.</source>
        <translation type="vanished">ИИ-ПОМОЩНИК (интеграция с Ollama)

Требования:
  1. Установите Ollama:  curl -fsSL https://ollama.com/install.sh | sh
  2. Загрузите модель:   ollama pull qwen3.5:9b
  3. Запустите сервер:   ollama serve

Использование:
  1. Выделите код в редакторе
  2. Откройте панель ИИ:  Ctrl+Shift+A
  3. Нажмите действие:
       Объяснить     — объясняет, что делает код
       Найти ошибки  — находит проблемы и предлагает исправления
       Рефакторинг   — переписывает код чище
       Написать тесты — создаёт модульные тесты
       Добавить комментарии — комментирует код
       Создать документацию — добавляет docstring/JSDoc
       Оптимизировать — улучшает производительность
       Перевести     — переводит на другой язык
  4. Или введите любой свой запрос
  5. Нажмите «Вставить в позицию курсора» или «Заменить выделенное»

Модели: qwen3.5:9b (по умолчанию), llama3.2:3b, codellama:7b,
        deepseek-coder:6.7b, mistral:7b, phi3:mini

Вся обработка ЛОКАЛЬНАЯ. Ничего не покидает ваш компьютер.</translation>
    </message>
    <message>
        <location line="-4340"/>
        <source>&lt;h2&gt;Built-In Tool Row&lt;/h2&gt;
&lt;h3&gt;AI Assistant&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;Opens as a panel on the right and works with local models (Ollama, llama.cpp) or a cloud backend you add in the AI panel.&lt;/li&gt;
&lt;li&gt;Use it to explain code, find bugs, refactor, generate tests, add comments, translate, optimize, and draft docs.&lt;/li&gt;
&lt;li&gt;The paperclip button attaches text files, images, PDFs, and Office documents as extra prompt context.&lt;/li&gt;
&lt;li&gt;The microphone button supports speech-to-text when local recording and &lt;code&gt;whisper&lt;/code&gt; CLI are available.&lt;/li&gt;
&lt;li&gt;The &lt;code&gt;Reset&lt;/code&gt; button clears the visible chat and the assistant session state.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;AI Interaction Log:&lt;/b&gt; every request and response to any AI backend — local or cloud, including Noter&apos;s Extract — is recorded for 7 days in &lt;b&gt;Tools &amp;gt; AI Interaction Log…&lt;/b&gt;, a browsable, credential-scrubbed audit table. It is on by default and can be turned off with &lt;b&gt;Log AI interactions&lt;/b&gt; in that window.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Terminal&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;Opens a built-in terminal tab, typically rooted to the current file’s directory.&lt;/li&gt;
&lt;li&gt;Useful for build commands, git, package managers, and quick shell work.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Compare&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;Open side-by-side file or tab comparisons from the Compare entry.&lt;/li&gt;
&lt;li&gt;Navigation buttons move between differences, and &lt;code&gt;Recompare&lt;/code&gt; recalculates the diff after changes.&lt;/li&gt;
&lt;li&gt;Modified rows and character-level edits are highlighted separately so you can spot both changed lines and changed characters.&lt;/li&gt;
&lt;li&gt;Use the lock toggle to unlock the panes, make fixes directly in compare mode, then press &lt;code&gt;Recompare&lt;/code&gt;.&lt;/li&gt;
&lt;li&gt;The overview bar gives you a quick visual map of where differences live across the file pair.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;JSON / HTML / SQL / Brackets&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;JSON Tools:&lt;/b&gt; format, minify, fix malformed JSON, compare before/after output, and optionally use local AI fixing.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;HTML Tools:&lt;/b&gt; format and clean up HTML-oriented content in a dedicated tool panel.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;SQL Formatter:&lt;/b&gt; uppercase/lowercase SQL formatting and before/after compare support.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Bracket Tools:&lt;/b&gt; bracket matching and structural editing helpers for code cleanup.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;REST and Git&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;REST Client:&lt;/b&gt; in a &lt;code&gt;.http&lt;/code&gt; / &lt;code&gt;.rest&lt;/code&gt; file, &lt;code&gt;%9&lt;/code&gt; (Tools &amp;gt; Send Request) sends the request under the caret; &lt;code&gt;{{variables}}&lt;/code&gt;, environments from &lt;code&gt;http-client.env.json&lt;/code&gt;, Import cURL / Copy as cURL and a request history.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Git gutter:&lt;/b&gt; modified files show changed-line markers directly in the editor margin.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Noter&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;code&gt;Ctrl+Alt+N&lt;/code&gt; (or the icon row, or &lt;b&gt;Tools &amp;gt; Noter — Meeting Thinkpad&lt;/b&gt;) toggles Noter: it opens the tab, and pressing it again while the tab is focused closes it. Noter is a two-pane meeting workspace (notes list on the left, editor on the right). Fully local — notes live under &lt;code&gt;~/Documents/Notepatra/Noter/&lt;/code&gt;, with no accounts and no bots.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;+ Noter&lt;/b&gt; (or &lt;code&gt;Ctrl+Alt+M&lt;/code&gt;) creates a note. A small top toolbar inserts &lt;b&gt;Action Items&lt;/b&gt; / &lt;b&gt;What I plan&lt;/b&gt; / &lt;b&gt;To-dos&lt;/b&gt; section headers and checkbox bullets; click a checkbox to mark it done and strike the line through.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Extract&lt;/b&gt; (footer button or &lt;code&gt;Ctrl+Alt+E&lt;/code&gt;) runs your configured AI backend over the note and returns a short &lt;b&gt;summary&lt;/b&gt; plus &lt;b&gt;action items, decisions, questions and risks&lt;/b&gt;. An action that mentions a time (&quot;ship the build 10am tomorrow&quot;) comes back with that date/time pre-filled.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Reminders:&lt;/b&gt; right-click a note to set a reminder, or schedule action items straight from Extract (each with a calendar + time picker). Every reminder appears in the central &lt;b&gt;Reminders&lt;/b&gt; section of the sidebar, grouped &lt;i&gt;Overdue / Today / This week / Later&lt;/i&gt; — click to open the note, the pencil to change the time, the ✕ to delete. Desktop notifications fire at the due time whenever Notepatra is running — the Noter tab does not need to be open. Reminders that come due while Notepatra is closed arrive as a single catch-up notification on the next launch. Re-running Extract flags items already scheduled so you don&apos;t get duplicates.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Noter shortcuts&lt;/b&gt; (active while the Noter tab has focus): &lt;code&gt;Ctrl+Alt+M&lt;/code&gt; new note, &lt;code&gt;Ctrl+Alt+J&lt;/code&gt; jump to the note search box (quick-switch between notes), &lt;code&gt;Ctrl+Alt+E&lt;/code&gt; Extract, &lt;code&gt;Ctrl+Alt+T&lt;/code&gt; jump to the Reminders section in the sidebar, &lt;code&gt;Ctrl+Alt+B&lt;/code&gt; show/hide the sidebar, &lt;code&gt;Ctrl+Alt+P&lt;/code&gt; pop the current note out into its own window, &lt;code&gt;F4&lt;/code&gt; toggle the checkbox on the current line. &lt;code&gt;Ctrl+Alt+N&lt;/code&gt; toggles the Noter tab itself from anywhere.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Password Generator&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;The icon row (next to &lt;b&gt;AI&lt;/b&gt;) or &lt;b&gt;Tools &amp;gt; Password Generator — Passwords / Passphrases / SSH keys&lt;/b&gt; toggles it: pressing it again while the tab is focused closes it. It runs entirely offline — there is no wordlist download, no network call, and no backend.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Three pages&lt;/b&gt;, chosen from the left rail with &lt;code&gt;Alt+1&lt;/code&gt;, &lt;code&gt;Alt+2&lt;/code&gt; and &lt;code&gt;Alt+3&lt;/code&gt;. &lt;i&gt;Password&lt;/i&gt; draws single characters from a-z, A-Z, 0-9 and a shell-safe symbol set (quotes, backslash, backtick and pipe are left out so a password survives being pasted into a command line, a YAML file or a connection string); you can add your own characters, exclude the look-alikes &lt;code&gt;0 O 1 l I&lt;/code&gt;, and require at least one character from every set. &lt;i&gt;Passphrase&lt;/i&gt; joins words from a 2,048-word built-in list, so each word is worth exactly 11 bits.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;SSH key.&lt;/b&gt; Generates an OpenSSH pair — Ed25519 (recommended), ECDSA P-256 / P-384, RSA 3072 / 4096, or RSA 2048 (legacy) — with an optional passphrase that encrypts the private key the same way &lt;code&gt;ssh-keygen&lt;/code&gt; does. The comment is left &lt;b&gt;empty&lt;/b&gt; on purpose: &lt;code&gt;ssh-keygen&lt;/code&gt; would put &lt;code&gt;user@host&lt;/code&gt; there, which copies your username and machine name into every &lt;code&gt;authorized_keys&lt;/code&gt; the key is pasted into. The public line and its SHA256 fingerprint are shown at once; the private key stays hidden until you tick &lt;b&gt;Show private key&lt;/b&gt;. &lt;b&gt;Save private key…&lt;/b&gt; sets the file to &lt;code&gt;0600&lt;/code&gt; before writing, refuses to overwrite, and writes the &lt;code&gt;.pub&lt;/code&gt; beside it. Generation happens off the UI thread, so RSA-4096 takes a few seconds without freezing the window.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;The bits figure is the real one.&lt;/b&gt; It is the base-2 logarithm of how many distinct values the current settings can produce, not a guess at how complicated the result looks. Ticking &lt;b&gt;At least one from each set&lt;/b&gt; makes the number drop slightly — that is correct, because the guarantee rules out every password that misses a set.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Nothing is stored.&lt;/b&gt; The tab is not an editor, so nothing it shows is written to &lt;code&gt;session.json&lt;/code&gt;, sent to an AI backend, or readable by a connected MCP client. Nothing reaches the disk unless you choose &lt;b&gt;Save private key…&lt;/b&gt;. &lt;b&gt;Copy&lt;/b&gt; puts the value on the system clipboard and takes it back after 30 seconds, unless you copied something else in the meantime — that wipe arms for the private key, not for the public one. Use &lt;b&gt;Insert into editor&lt;/b&gt; or &lt;b&gt;Open in new tab&lt;/b&gt; when you do want it in a file.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Randomness&lt;/b&gt; comes from the operating system&apos;s random source through the Rust core, for passwords, passphrases and keys alike.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Preview Pane&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;View &amp;gt; Preview Pane&lt;/b&gt; (&lt;code&gt;%7&lt;/code&gt;, or &lt;b&gt;Preview&lt;/b&gt; in the icon row) opens a pane beside the editor that renders the current tab and follows you when you switch tabs.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Markdown&lt;/b&gt; and &lt;b&gt;HTML&lt;/b&gt; tabs render live as you type.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;HTML rendering:&lt;/b&gt; the Lite edition and every macOS build use basic rendering (older HTML and a small part of CSS, no scripts); the header then says &lt;b&gt;HTML preview (basic)&lt;/b&gt;. The Full edition on Linux and Windows uses a browser engine with scripts off and nothing loaded from the network, and falls back to basic rendering for files over about 1.5 MB. A line under the header says which one you are seeing.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Open in browser&lt;/b&gt; in the pane header (HTML tabs only) opens the saved file in your default browser, which shows the real page. It shows the last saved version, so save first; an untitled tab has to be saved before it can be opened.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Jupyter notebooks&lt;/b&gt; (&lt;code&gt;.ipynb&lt;/code&gt;) show read-only: markdown and code cells with their saved outputs.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;SQL notebooks:&lt;/b&gt; a SQL file split on &lt;code&gt;-- %%&lt;/code&gt; lines becomes a list of cells. Pick a saved connection, then press &lt;b&gt;Run&lt;/b&gt; on a cell, &lt;b&gt;Run All&lt;/b&gt;, or &lt;code&gt;%8&lt;/code&gt; in the editor to run the cell at the cursor. Cells run one at a time.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Data Analyst&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;A mode of the AI dock: open the dock (&lt;code&gt;%3&lt;/code&gt;) and choose &lt;b&gt;Data&lt;/b&gt;. Ask about your data in plain words; the assistant queries CSV files and your saved database connections and draws charts inline in the chat.&lt;/li&gt;
&lt;li&gt;Data mode needs at least one saved connection. Add one with &lt;b&gt;Manage Connections…&lt;/b&gt; in the Data row: SQLite, PostgreSQL, MySQL or SQL Server, plus DuckDB in the Full edition.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Diagram&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Tools &amp;gt; Diagram — Flow / ER / System (.npd)&lt;/b&gt; (or &lt;b&gt;Diagram&lt;/b&gt; in the icon row) toggles a Diagram tab: &lt;code&gt;.npd&lt;/code&gt; text on one side, a live canvas on the other.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;New&lt;/b&gt; starts from a Flow chart, ER diagram or System design template. &lt;b&gt;AI Generate&lt;/b&gt; turns a description into &lt;code&gt;.npd&lt;/code&gt; that you review before it is inserted; &lt;b&gt;Import Mermaid&lt;/b&gt; converts a pasted Mermaid flowchart.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Export&lt;/b&gt; writes PNG, JPEG or PDF, plus SVG and HTML when the build includes Qt SVG.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;MCP sidecar (notepatra-mcp)&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;code&gt;notepatra-mcp&lt;/code&gt; is a separate, optional program that lets Claude Desktop, Claude Code and other MCP clients see your open tabs, search, read Noter notes and, with your approval, edit and save.&lt;/li&gt;
&lt;li&gt;Install it with &lt;code&gt;cargo install notepatra-mcp&lt;/code&gt; or from the release page, then register it with your client using the &lt;code&gt;--socket&lt;/code&gt; flag so it talks to the running editor.&lt;/li&gt;
&lt;li&gt;It is local only: the client starts it over stdio and it reaches Notepatra through a per-user local socket (a named pipe on Windows).&lt;/li&gt;
&lt;li&gt;Every write shows an &lt;b&gt;Approve / Deny&lt;/b&gt; card inside Notepatra and is denied automatically if you do not answer. Credential files (SSH keys, &lt;code&gt;.env&lt;/code&gt;, &lt;code&gt;*.pem&lt;/code&gt; and similar) are never readable through it.&lt;/li&gt;
&lt;li&gt;Setup snippets for each client: &lt;a href=&quot;https://notepatra.org/mcp.html&quot;&gt;notepatra.org/mcp.html&lt;/a&gt;.&lt;/li&gt;
&lt;/ul&gt;

</source>
        <translation>&lt;h2&gt;Ряд встроенных инструментов&lt;/h2&gt;
&lt;h3&gt;ИИ-помощник&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;Открывается панелью справа и работает с локальными моделями (Ollama, llama.cpp) или с облачным бэкендом, который вы добавите в панели ИИ.&lt;/li&gt;
&lt;li&gt;С его помощью можно объяснять код, искать ошибки, выполнять рефакторинг, создавать тесты, добавлять комментарии, переводить, оптимизировать и готовить черновики документации.&lt;/li&gt;
&lt;li&gt;Кнопка со скрепкой прикрепляет текстовые файлы, изображения, PDF и документы Office как дополнительный контекст запроса.&lt;/li&gt;
&lt;li&gt;Кнопка микрофона включает голосовой ввод, если доступны локальная запись звука и программа командной строки &lt;code&gt;whisper&lt;/code&gt;.&lt;/li&gt;
&lt;li&gt;Кнопка &lt;code&gt;Сбросить&lt;/code&gt; очищает видимый чат и состояние сеанса помощника.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Журнал взаимодействия с ИИ:&lt;/b&gt; каждый запрос и ответ любого ИИ-бэкенда — локального или облачного, включая функцию Extract в Noter, — хранится 7 дней в &lt;b&gt;Инструменты &amp;gt; Журнал взаимодействия с ИИ…&lt;/b&gt;: это таблица аудита, которую можно просматривать и из которой удалены учётные данные. Журнал включён по умолчанию; его можно отключить флажком &lt;b&gt;Вести журнал взаимодействия с ИИ&lt;/b&gt; в этом окне.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Терминал&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;Открывает вкладку встроенного терминала, обычно в папке текущего файла.&lt;/li&gt;
&lt;li&gt;Удобен для команд сборки, git, менеджеров пакетов и быстрой работы в оболочке.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Сравнение&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;Пункт «Сравнить» открывает сравнение файлов или вкладок бок о бок.&lt;/li&gt;
&lt;li&gt;Кнопки навигации переходят между различиями, а &lt;code&gt;Сравнить заново&lt;/code&gt; пересчитывает различия после изменений.&lt;/li&gt;
&lt;li&gt;Изменённые строки и правки на уровне символов подсвечиваются по-разному, поэтому видны и изменённые строки, и изменённые символы.&lt;/li&gt;
&lt;li&gt;Переключателем блокировки разблокируйте панели, исправьте текст прямо в режиме сравнения, затем нажмите &lt;code&gt;Сравнить заново&lt;/code&gt;.&lt;/li&gt;
&lt;li&gt;Обзорная полоса показывает наглядную карту того, где в паре файлов находятся различия.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;JSON / HTML / SQL / скобки&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;JSON-инструменты:&lt;/b&gt; форматирование, сжатие, исправление некорректного JSON, сравнение результата до и после и, при желании, исправление с помощью локального ИИ.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;HTML-инструменты:&lt;/b&gt; форматирование и очистка HTML-содержимого в отдельной панели.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;SQL-форматировщик:&lt;/b&gt; форматирование SQL в верхнем или нижнем регистре и сравнение до и после.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Инструменты для скобок:&lt;/b&gt; поиск парных скобок и помощь в структурном редактировании для приведения кода в порядок.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;REST и Git&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;REST-клиент:&lt;/b&gt; в файле &lt;code&gt;.http&lt;/code&gt; / &lt;code&gt;.rest&lt;/code&gt; сочетание &lt;code&gt;%9&lt;/code&gt; (Инструменты &amp;gt; Отправить запрос) отправляет запрос под курсором; поддерживаются &lt;code&gt;{{variables}}&lt;/code&gt;, окружения из &lt;code&gt;http-client.env.json&lt;/code&gt;, «Импорт cURL» / «Копировать как cURL» и история запросов.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Git-метки на полях:&lt;/b&gt; в изменённых файлах изменённые строки отмечаются прямо на поле редактора.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Noter&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;code&gt;Ctrl+Alt+N&lt;/code&gt; (или ряд значков, или &lt;b&gt;Инструменты &amp;gt; Noter — блокнот для встреч&lt;/b&gt;) включает и выключает Noter: открывает вкладку, а повторное нажатие, когда вкладка активна, закрывает её. Noter — двухпанельное рабочее пространство для встреч (список заметок слева, редактор справа). Всё полностью локально: заметки хранятся в &lt;code&gt;~/Documents/Notepatra/Noter/&lt;/code&gt;, без учётных записей и без ботов.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;+ Noter&lt;/b&gt; (или &lt;code&gt;Ctrl+Alt+M&lt;/code&gt;) создаёт заметку. Небольшая панель инструментов сверху вставляет заголовки разделов &lt;b&gt;Action Items&lt;/b&gt; / &lt;b&gt;What I plan&lt;/b&gt; / &lt;b&gt;To-dos&lt;/b&gt; и пункты с флажками; щёлкните флажок, чтобы отметить пункт выполненным и зачеркнуть строку.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Extract&lt;/b&gt; (кнопка внизу или &lt;code&gt;Ctrl+Alt+E&lt;/code&gt;) обрабатывает заметку настроенным ИИ-бэкендом и возвращает краткое &lt;b&gt;резюме&lt;/b&gt;, а также &lt;b&gt;задачи, решения, вопросы и риски&lt;/b&gt;. Задача, в которой упомянуто время («выпустить сборку завтра в 10 утра»), возвращается с уже заполненными датой и временем.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Напоминания:&lt;/b&gt; щёлкните заметку правой кнопкой мыши, чтобы задать напоминание, или запланируйте задачи прямо из Extract (у каждой есть календарь и выбор времени). Все напоминания отображаются в центральном разделе &lt;b&gt;Reminders&lt;/b&gt; боковой панели, сгруппированные как &lt;i&gt;Overdue / Today / This week / Later&lt;/i&gt;: щёлкните, чтобы открыть заметку, карандаш — чтобы изменить время, ✕ — чтобы удалить. Уведомления на рабочем столе появляются в назначенное время, пока Notepatra запущен, — вкладку Noter открывать не нужно. Напоминания, срок которых наступил, пока Notepatra был закрыт, приходят одним сводным уведомлением при следующем запуске. Повторный запуск Extract помечает уже запланированные пункты, чтобы не было дубликатов.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Сочетания клавиш Noter&lt;/b&gt; (действуют, когда фокус на вкладке Noter): &lt;code&gt;Ctrl+Alt+M&lt;/code&gt; — новая заметка, &lt;code&gt;Ctrl+Alt+J&lt;/code&gt; — переход к полю поиска заметок (быстрое переключение между заметками), &lt;code&gt;Ctrl+Alt+E&lt;/code&gt; — Extract, &lt;code&gt;Ctrl+Alt+T&lt;/code&gt; — переход к разделу Reminders на боковой панели, &lt;code&gt;Ctrl+Alt+B&lt;/code&gt; — показать или скрыть боковую панель, &lt;code&gt;Ctrl+Alt+P&lt;/code&gt; — открыть текущую заметку в отдельном окне, &lt;code&gt;F4&lt;/code&gt; — переключить флажок в текущей строке. &lt;code&gt;Ctrl+Alt+N&lt;/code&gt; включает и выключает саму вкладку Noter из любого места.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Генератор паролей&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;Ряд значков (рядом с &lt;b&gt;ИИ&lt;/b&gt;) или &lt;b&gt;Инструменты &amp;gt; Генератор паролей — пароли / парольные фразы / SSH-ключи&lt;/b&gt; открывает его; повторное нажатие, когда вкладка активна, закрывает её. Он работает полностью автономно: список слов не загружается, сетевых запросов нет, бэкенда нет.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Три страницы&lt;/b&gt; выбираются на левой панели сочетаниями &lt;code&gt;Alt+1&lt;/code&gt;, &lt;code&gt;Alt+2&lt;/code&gt; и &lt;code&gt;Alt+3&lt;/code&gt;. &lt;i&gt;Пароль&lt;/i&gt; составляется из отдельных символов a-z, A-Z, 0-9 и набора символов, безопасных для оболочки (кавычки, обратная косая черта, обратный апостроф и вертикальная черта исключены, чтобы пароль можно было вставить в командную строку, файл YAML или строку подключения); можно добавить свои символы, исключить похожие символы &lt;code&gt;0 O 1 l I&lt;/code&gt; и требовать хотя бы один символ из каждого набора. &lt;i&gt;Парольная фраза&lt;/i&gt; составляется из слов встроенного списка из 2048 слов, поэтому каждое слово даёт ровно 11 бит.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;SSH-ключ.&lt;/b&gt; Создаёт пару ключей OpenSSH — Ed25519 (рекомендуется), ECDSA P-256 / P-384, RSA 3072 / 4096 или RSA 2048 (устаревший) — с необязательной парольной фразой, которая шифрует закрытый ключ так же, как это делает &lt;code&gt;ssh-keygen&lt;/code&gt;. Комментарий намеренно оставлен &lt;b&gt;пустым&lt;/b&gt;: &lt;code&gt;ssh-keygen&lt;/code&gt; записал бы туда &lt;code&gt;user@host&lt;/code&gt;, и ваши имя пользователя и имя компьютера попали бы в каждый файл &lt;code&gt;authorized_keys&lt;/code&gt;, куда вставлен ключ. Строка открытого ключа и его отпечаток SHA256 показываются сразу; закрытый ключ скрыт, пока вы не установите флажок &lt;b&gt;Показать закрытый ключ&lt;/b&gt;. &lt;b&gt;Сохранить закрытый ключ…&lt;/b&gt; устанавливает для файла права &lt;code&gt;0600&lt;/code&gt; до записи, отказывается перезаписывать существующий файл и записывает рядом файл &lt;code&gt;.pub&lt;/code&gt;. Генерация выполняется вне потока интерфейса, поэтому RSA-4096 занимает несколько секунд, не замораживая окно.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Число бит — настоящее.&lt;/b&gt; Это двоичный логарифм количества различных значений, которые могут дать текущие настройки, а не оценка того, насколько сложным выглядит результат. Если установить флажок &lt;b&gt;Хотя бы один из каждого набора&lt;/b&gt;, число немного уменьшится — это правильно, потому что такая гарантия исключает все пароли, в которых нет символов какого-либо набора.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Ничего не сохраняется.&lt;/b&gt; Эта вкладка — не редактор, поэтому ничего из показанного в ней не записывается в &lt;code&gt;session.json&lt;/code&gt;, не отправляется ИИ-бэкенду и недоступно подключённому MCP-клиенту. На диск ничего не попадает, пока вы не выберете &lt;b&gt;Сохранить закрытый ключ…&lt;/b&gt;. &lt;b&gt;Копировать&lt;/b&gt; помещает значение в системный буфер обмена и забирает его обратно через 30 секунд, если за это время вы не скопировали что-то другое; такая очистка срабатывает для закрытого ключа, но не для открытого. Используйте &lt;b&gt;Вставить в редактор&lt;/b&gt; или &lt;b&gt;Открыть в новой вкладке&lt;/b&gt;, если значение действительно нужно в файле.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Случайность&lt;/b&gt; берётся из системного источника случайных чисел через ядро на Rust — одинаково для паролей, парольных фраз и ключей.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Панель просмотра&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Вид &amp;gt; Панель просмотра&lt;/b&gt; (&lt;code&gt;%7&lt;/code&gt; или &lt;b&gt;Просмотр&lt;/b&gt; в ряду значков) открывает рядом с редактором панель, которая отображает текущую вкладку и следует за вами при переключении вкладок.&lt;/li&gt;
&lt;li&gt;Вкладки &lt;b&gt;Markdown&lt;/b&gt; и &lt;b&gt;HTML&lt;/b&gt; отображаются в реальном времени по мере ввода.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Отображение HTML:&lt;/b&gt; редакция Lite и все сборки для macOS используют базовое отображение (старый HTML и небольшая часть CSS, без скриптов); тогда в заголовке написано &lt;b&gt;Просмотр HTML (базовый)&lt;/b&gt;. Редакция Full в Linux и Windows использует браузерный движок с отключёнными скриптами и без загрузки чего-либо из сети, а для файлов больше примерно 1,5 МБ переходит на базовое отображение. Строка под заголовком сообщает, какой вариант вы видите.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Открыть в браузере&lt;/b&gt; в заголовке панели (только для вкладок HTML) открывает сохранённый файл в браузере по умолчанию, который показывает настоящую страницу. Показывается последняя сохранённая версия, поэтому сначала сохраните файл; вкладку без имени нужно сохранить, прежде чем её можно будет открыть.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Блокноты Jupyter&lt;/b&gt; (&lt;code&gt;.ipynb&lt;/code&gt;) показываются только для чтения: ячейки Markdown и кода с сохранёнными результатами.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;SQL-блокноты:&lt;/b&gt; SQL-файл, разделённый строками &lt;code&gt;-- %%&lt;/code&gt;, превращается в список ячеек. Выберите сохранённое подключение, затем нажмите &lt;b&gt;Выполнить&lt;/b&gt; в ячейке, &lt;b&gt;Выполнить все&lt;/b&gt; или &lt;code&gt;%8&lt;/code&gt; в редакторе, чтобы выполнить ячейку под курсором. Ячейки выполняются по одной.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Аналитик данных&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;Это режим панели ИИ: откройте панель (&lt;code&gt;%3&lt;/code&gt;) и выберите &lt;b&gt;Данные&lt;/b&gt;. Задавайте вопросы о своих данных простыми словами; помощник выполняет запросы к CSV-файлам и сохранённым подключениям к базам данных и рисует графики прямо в чате.&lt;/li&gt;
&lt;li&gt;Для режима «Данные» нужно хотя бы одно сохранённое подключение. Добавьте его кнопкой &lt;b&gt;Управление подключениями…&lt;/b&gt; в строке «Данные»: SQLite, PostgreSQL, MySQL или SQL Server, а в редакции Full также DuckDB.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Диаграмма&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Инструменты &amp;gt; Диаграмма — блок-схема / ER / архитектура (.npd)&lt;/b&gt; (или &lt;b&gt;Диаграмма&lt;/b&gt; в ряду значков) открывает и закрывает вкладку диаграммы: текст &lt;code&gt;.npd&lt;/code&gt; с одной стороны и живой холст с другой.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Создать&lt;/b&gt; начинает с шаблона блок-схемы, ER-диаграммы или архитектуры системы. &lt;b&gt;ИИ-генерация&lt;/b&gt; превращает описание в &lt;code&gt;.npd&lt;/code&gt;, который вы проверяете перед вставкой; &lt;b&gt;Импорт Mermaid&lt;/b&gt; преобразует вставленную блок-схему Mermaid.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Экспорт&lt;/b&gt; сохраняет в PNG, JPEG или PDF, а также в SVG и HTML, если сборка включает Qt SVG.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Сопутствующая программа MCP (notepatra-mcp)&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;code&gt;notepatra-mcp&lt;/code&gt; — отдельная необязательная программа, которая позволяет Claude Desktop, Claude Code и другим MCP-клиентам видеть открытые вкладки, выполнять поиск, читать заметки Noter и — с вашего одобрения — редактировать и сохранять.&lt;/li&gt;
&lt;li&gt;Установите её командой &lt;code&gt;cargo install notepatra-mcp&lt;/code&gt; или со страницы выпусков, затем зарегистрируйте в своём клиенте с флагом &lt;code&gt;--socket&lt;/code&gt;, чтобы она связывалась с запущенным редактором.&lt;/li&gt;
&lt;li&gt;Она работает только локально: клиент запускает её через stdio, а она подключается к Notepatra через локальный сокет пользователя (именованный канал в Windows).&lt;/li&gt;
&lt;li&gt;Каждая операция записи показывает в Notepatra карточку &lt;b&gt;Одобрить / Отклонить&lt;/b&gt; и автоматически отклоняется, если вы не ответите. Файлы с учётными данными (SSH-ключи, &lt;code&gt;.env&lt;/code&gt;, &lt;code&gt;*.pem&lt;/code&gt; и т. п.) через неё никогда не читаются.&lt;/li&gt;
&lt;li&gt;Примеры настройки для каждого клиента: &lt;a href=&quot;https://notepatra.org/mcp.html&quot;&gt;notepatra.org/mcp.html&lt;/a&gt;.&lt;/li&gt;
&lt;/ul&gt;

</translation>
    </message>
    <message>
        <location line="+92"/>
        <source>&lt;h3&gt;Tahni (git)&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Tahni&lt;/b&gt; is the built-in git client. The &lt;b&gt;Tahni&lt;/b&gt; button in the icon row, &lt;b&gt;Tools &amp;gt; Tahni&lt;/b&gt; or &lt;code&gt;%1&lt;/code&gt; opens it for the current file&apos;s folder: save versions, switch and merge branches, read the history, push and pull, with &lt;b&gt;Undo&lt;/b&gt; for every action.&lt;/li&gt;
&lt;li&gt;It runs &lt;code&gt;git&lt;/code&gt;, which must be installed. &lt;b&gt;Git activity&lt;/b&gt; lists the git commands each button ran; &lt;b&gt;Your terminal&lt;/b&gt; takes any git command, and the panels follow.&lt;/li&gt;
&lt;/ul&gt;

</source>
        <translation>&lt;h3&gt;Tahni (git)&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Tahni&lt;/b&gt; — встроенный git-клиент. Кнопка &lt;b&gt;Tahni&lt;/b&gt; в ряду значков, &lt;b&gt;Инструменты &amp;gt; Tahni&lt;/b&gt; или &lt;code&gt;%1&lt;/code&gt; открывают его для папки текущего файла: сохраняйте версии, переключайте и сливайте ветки, читайте историю, отправляйте и извлекайте изменения, а любое действие можно &lt;b&gt;Отменить&lt;/b&gt;.&lt;/li&gt;
&lt;li&gt;Он запускает &lt;code&gt;git&lt;/code&gt;, который должен быть установлен. &lt;b&gt;Действия Git&lt;/b&gt; показывает команды git, которые выполнила каждая кнопка; &lt;b&gt;Ваш терминал&lt;/b&gt; принимает любую команду git, а панели обновляются вслед за ней.&lt;/li&gt;
&lt;/ul&gt;

</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>&lt;h2&gt;Tools, Utilities, and Panels&lt;/h2&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Markdown tools:&lt;/b&gt; convert selections into lists, tables, headings, links, and code blocks.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Hex viewer:&lt;/b&gt; open a saved file in hex view.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Hash tools:&lt;/b&gt; MD5, SHA-1, SHA-256, and SHA-512 are available under &lt;b&gt;Utilities&lt;/b&gt;.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Base64 tools:&lt;/b&gt; encode or decode selected text directly from the &lt;b&gt;Utilities&lt;/b&gt; menu.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Measurement tools:&lt;/b&gt; &lt;b&gt;Utilities &amp;gt; Measurement&lt;/b&gt; lets you turn document rulers and a crosshair pixel measure on or off when you need them.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Encoding tools:&lt;/b&gt; UTF-8, BOM, UTF-16, legacy encodings, and EOL conversion are built into the menu bar workflow.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Macros:&lt;/b&gt; record and replay editor actions from the &lt;b&gt;Macro&lt;/b&gt; menu.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Plugins:&lt;/b&gt; the built-in formatter panels are in the Tools menu; the Plugins menu lists any compatible plugins you install.&lt;/li&gt;
&lt;/ul&gt;

</source>
        <translation>&lt;h2&gt;Инструменты, утилиты и панели&lt;/h2&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Инструменты Markdown:&lt;/b&gt; преобразование выделенного текста в списки, таблицы, заголовки, ссылки и блоки кода.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Hex-просмотр:&lt;/b&gt; откройте сохранённый файл в шестнадцатеричном виде.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Хеш-функции:&lt;/b&gt; MD5, SHA-1, SHA-256 и SHA-512 доступны в меню &lt;b&gt;Утилиты&lt;/b&gt;.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Base64:&lt;/b&gt; кодируйте и декодируйте выделенный текст прямо из меню &lt;b&gt;Утилиты&lt;/b&gt;.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Инструменты измерения:&lt;/b&gt; в меню &lt;b&gt;Утилиты &amp;gt; Измерение&lt;/b&gt; можно включать и выключать линейки документа и пиксельное перекрестие, когда они нужны.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Кодировки:&lt;/b&gt; UTF-8, BOM, UTF-16, устаревшие кодировки и преобразование концов строк встроены в меню.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Макросы:&lt;/b&gt; записывайте и воспроизводите действия редактора из меню &lt;b&gt;Макросы&lt;/b&gt;.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Плагины:&lt;/b&gt; встроенные панели форматировщиков находятся в меню «Инструменты»; меню «Плагины» показывает установленные совместимые плагины.&lt;/li&gt;
&lt;/ul&gt;

</translation>
    </message>
    <message>
        <location line="+2697"/>
        <source>Save as UTF-8</source>
        <translation>Сохранить в UTF-8</translation>
    </message>
    <message>
        <location line="+44"/>
        <source>The file may be read-only, locked by another application, or you may lack write permission.</source>
        <translation>Возможно, файл доступен только для чтения, заблокирован другим приложением или у вас нет прав на запись.</translation>
    </message>
    <message>
        <location line="+80"/>
        <source>The path may be invalid, the target drive read-only, or you may lack write permission.</source>
        <translation>Возможно, путь недопустим, целевой диск доступен только для чтения или у вас нет прав на запись.</translation>
    </message>
    <message>
        <location line="+36"/>
        <source>Close cancelled — your edits are still in the tab.</source>
        <translation>Закрытие отменено — ваши правки остались во вкладке.</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Close cancelled.</source>
        <translation>Закрытие отменено.</translation>
    </message>
    <message>
        <location line="+159"/>
        <source>Could not save the current changes first.</source>
        <translation>Не удалось сначала сохранить текущие изменения.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not save the current changes first: %1</source>
        <translation>Не удалось сначала сохранить текущие изменения: %1</translation>
    </message>
    <message>
        <location line="+40"/>
        <source>Nothing was renamed.</source>
        <translation>Ничего не переименовано.</translation>
    </message>
    <message>
        <location line="+103"/>
        <source>The other files are still saved.</source>
        <translation>Остальные файлы всё равно будут сохранены.</translation>
    </message>
    <message>
        <location line="+84"/>
        <source>Normali&amp;ze Unicode (NFC)</source>
        <translation>&amp;Нормализовать Unicode (NFC)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Unicode in the selection normalized to NFC</source>
        <translation>Unicode в выделенном фрагменте нормализован к NFC</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Unicode in the document normalized to NFC</source>
        <translation>Unicode в документе нормализован к NFC</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The selection is already in NFC</source>
        <translation>Выделенный фрагмент уже в NFC</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The document is already in NFC</source>
        <translation>Документ уже в NFC</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&amp;Line Operations</source>
        <translation>Операции со с&amp;троками</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Move Line Do&amp;wn</source>
        <translation>Переместить строку в&amp;низ</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Sort Lexicographically Desce&amp;nding</source>
        <translation>Сортировать лексикографически по уб&amp;ыванию</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Delete lines that have no characters at all. Lines with only spaces or tabs stay.</source>
        <translation>Удалить строки, в которых нет ни одного символа. Строки только из пробелов или табуляций остаются.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Delete empty lines and lines that have only whitespace (spaces, tabs).</source>
        <translation>Удалить пустые строки и строки, содержащие только пробельные символы (пробелы, табуляции).</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Re&amp;verse Line Order</source>
        <translation>Обра&amp;тный порядок строк</translation>
    </message>
    <message>
        <location line="+31"/>
        <source>Uncomment Bl&amp;ock</source>
        <translation>Раскомментировать бло&amp;к</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Space to T&amp;AB</source>
        <translation>П&amp;робелы в TAB</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Date (long)  — %1</source>
        <extracomment>%1 = an example long date (20 April 2026) as it will be inserted.</extracomment>
        <translation>Дата (полный формат)  — %1</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>&amp;Emoji &amp;&amp; Symbols...</source>
        <translation>&amp;Эмодзи &amp;&amp; символы...</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+13"/>
        <source>This field is read-only.</source>
        <translation>Это поле доступно только для чтения.</translation>
    </message>
    <message>
        <location line="-5"/>
        <source>Toggle &amp;Unicode Code / Character</source>
        <extracomment>Shortcut Alt+X: no top-level menu (File, Edit, ...) may use X as its Alt letter.</extracomment>
        <translation>&amp;Переключить код Unicode / символ</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Hex code before the caret (1F525 or U+1F525) to its character, or the character before the caret to its code</source>
        <translation>Шестнадцатеричный код перед курсором (1F525 или U+1F525) — в символ, или символ перед курсором — в его код</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Phonetic T&amp;yping</source>
        <translation>&amp;Фонетический ввод</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&amp;Phonetic Typing</source>
        <translation>&amp;Фонетический ввод</translation>
    </message>
    <message>
        <location line="+226"/>
        <source>Show Control Characters and Line Breaks</source>
        <translation>Показывать управляющие символы и разрывы строк</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Control characters such as ESC and BEL, and the line breaks that are not CR or LF: vertical tab, form feed, next line, line and paragraph separator</source>
        <translation>Управляющие символы, такие как ESC и BEL, и разрывы строк, отличные от CR и LF: вертикальная табуляция, перевод страницы, следующая строка, разделители строк и абзацев</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show Format Characters and Special Spaces</source>
        <translation>Показывать символы форматирования и особые пробелы</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Zero-width and bidirectional formatting characters, the byte order mark, tag characters, and every space other than the plain one</source>
        <translation>Символы нулевой ширины и двунаправленного форматирования, метка порядка байтов, символы-теги и все пробелы, кроме обычного</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show Default-Ignorable Characters</source>
        <translation>Показывать игнорируемые по умолчанию символы</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Characters Unicode lets a font draw as nothing: variation selectors, Hangul fillers, joiners and the format characters among them</source>
        <translation>Символы, которые Unicode разрешает шрифту не отображать: селекторы вариантов, заполнители хангыля, соединители и входящие в их число символы форматирования</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Symbol Labels</source>
        <translation>Подписи символов</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Short Name</source>
        <translation>Краткое имя</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Code Point</source>
        <translation>Кодовая точка</translation>
    </message>
    <message>
        <location line="+255"/>
        <location filename="../src/mainwindow_gittool.cpp" line="+151"/>
        <source>Tahni</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Tahni</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Opens Tahni, the built-in git client: save versions, branches, history, push and pull, with Undo for every action.</source>
        <translation>Открывает Tahni, встроенный git-клиент: сохранение версий, ветки, история, отправка и извлечение, а любое действие можно отменить.</translation>
    </message>
    <message>
        <location line="+225"/>
        <source>On-Screen Keyboard</source>
        <translation>Экранная клавиатура</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>A keyboard for every supported language that types into the editor: click its keys, or type on yours through its layout.</source>
        <translation>Клавиатура для каждого поддерживаемого языка, которая печатает в редактор: нажимайте её клавиши мышью или печатайте на своей клавиатуре по её раскладке.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>AI ASSISTANT (Ollama Integration)

Prerequisites:
  1. Install Ollama:  curl -fsSL https://ollama.com/install.sh | sh
  2. Pull a model:    ollama pull qwen2.5-coder:3b
  3. Start server:    ollama serve

Usage:
  1. Select code in the editor
  2. Open AI panel:  Ctrl+Shift+A
  3. Click an action:
       Explain     — explains what the code does
       Find Bugs   — spots issues and suggests fixes
       Refactor    — rewrites code cleaner
       Write Tests — generates unit tests
       Add Comments — annotates the code
       Generate Docs — adds docstrings/JSDoc
       Optimize    — performance improvements
       Translate   — converts to another language
  4. Or type any custom prompt
  5. Click &apos;Insert at Cursor&apos; or &apos;Replace Selection&apos;

Models: qwen2.5-coder:3b (default), llama3.2:3b, codellama:7b,
        deepseek-coder:6.7b, mistral:7b, phi3:mini

With Ollama, all processing is local. Nothing leaves your machine.</source>
        <translation>ИИ-ПОМОЩНИК (интеграция с Ollama)

Требования:
  1. Установите Ollama:  curl -fsSL https://ollama.com/install.sh | sh
  2. Загрузите модель:   ollama pull qwen2.5-coder:3b
  3. Запустите сервер:   ollama serve

Использование:
  1. Выделите код в редакторе
  2. Откройте панель ИИ:  Ctrl+Shift+A
  3. Нажмите действие:
       Объяснить     — объясняет, что делает код
       Найти ошибки  — находит проблемы и предлагает исправления
       Рефакторинг   — переписывает код чище
       Написать тесты — создаёт модульные тесты
       Добавить комментарии — комментирует код
       Создать документацию — добавляет docstring/JSDoc
       Оптимизировать — улучшает производительность
       Перевести     — переводит на другой язык
  4. Или введите любой свой запрос
  5. Нажмите «Вставить в позицию курсора» или «Заменить выделенное»

Модели: qwen2.5-coder:3b (по умолчанию), llama3.2:3b, codellama:7b,
        deepseek-coder:6.7b, mistral:7b, phi3:mini

С Ollama вся обработка выполняется локально. Ничего не покидает ваш компьютер.</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>How REST Client Works...</source>
        <translation>Как работает REST-клиент...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>REST Client — How It Works</source>
        <translation>REST-клиент — как это работает</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>REST CLIENT (.http files)

Write HTTP requests in your editor:

  GET https://api.github.com/users/octocat
  Authorization: Bearer YOUR_TOKEN

  ###

  POST https://api.example.com/data
  Content-Type: application/json

  {&quot;name&quot;: &quot;test&quot;, &quot;value&quot;: 42}

Usage:
  1. Save the file as .http or .rest
  2. Put the caret in a request and press %1
     (or click the green marker, or right-click &gt; Send Request)
  3. The REST Client tab shows status, body and headers

Variables: @name = value lines, {{name}} anywhere, and
environments from http-client.env.json next to the file.
### separates multiple requests in one file</source>
        <translation>REST-КЛИЕНТ (файлы .http)

Пишите HTTP-запросы прямо в редакторе:

  GET https://api.github.com/users/octocat
  Authorization: Bearer YOUR_TOKEN

  ###

  POST https://api.example.com/data
  Content-Type: application/json

  {&quot;name&quot;: &quot;test&quot;, &quot;value&quot;: 42}

Использование:
  1. Сохраните файл как .http или .rest
  2. Поставьте курсор в запрос и нажмите %1
     (или щёлкните зелёный маркер, или правый щелчок &gt; Отправить запрос)
  3. Вкладка REST-клиента показывает статус, тело и заголовки

Переменные: строки @name = value, {{name}} в любом месте и
окружения из http-client.env.json рядом с файлом.
### разделяет несколько запросов в одном файле</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>F&amp;ormat</source>
        <translation>Фор&amp;мат</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>E&amp;ncoding</source>
        <translation>&amp;Кодировки</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Reinterpret bytes as</source>
        <translation>Интерпретировать байты как</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Discard unsaved changes?</source>
        <translation>Отменить несохранённые изменения?</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reinterpreting bytes as %1 will reload the file from disk and discard your unsaved edits.

Continue?</source>
        <translation>Повторная интерпретация байтов как %1 перезагрузит файл с диска, и ваши несохранённые правки будут потеряны.

Продолжить?</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Encoding error</source>
        <translation>Ошибка кодировки</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not reload the file as %1. The codec may not be available.</source>
        <translation>Не удалось перезагрузить файл в кодировке %1. Возможно, кодек недоступен.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Convert to</source>
        <translation>Преобразовать в</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Cannot convert</source>
        <translation>Невозможно преобразовать</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Convert to UTF-8 (legacy shortcut)</source>
        <translation>Преобразовать в UTF-8 (прежний пункт меню)</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>&amp;Language</source>
        <translation>&amp;Синтаксис</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>SQL Dialects</source>
        <translation>Диалекты SQL</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>More Languages</source>
        <translation>Другие языки</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Settin&amp;gs</source>
        <translation>&amp;Настройки</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Preferences...</source>
        <translation>&amp;Параметры...</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Manage &amp;Fonts...</source>
        <translation>Управление &amp;шрифтами...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Download premium open-source fonts (JetBrains Mono, Fira Code, Cascadia Code, IBM Plex, Inter, Source Serif, …) to use as the editor or UI font.</source>
        <translation>Скачать качественные шрифты с открытой лицензией (JetBrains Mono, Fira Code, Cascadia Code, IBM Plex, Inter, Source Serif, …) для редактора или интерфейса.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>&amp;Theme</source>
        <translation>&amp;Тема</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>System (follow OS)</source>
        <translation>Системная (как в ОС)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Light</source>
        <comment>theme</comment>
        <translation>Светлая</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Dark</source>
        <comment>theme</comment>
        <translation>Тёмная</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Tab Settings</source>
        <translation>Табуляция</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Use Spaces</source>
        <translation>Использовать пробелы</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Use Tabs</source>
        <translation>Использовать табуляцию</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Tab Width: %1</source>
        <translation>Ширина табуляции: %1</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Util&amp;ities</source>
        <translation>&amp;Утилиты</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Measurement</source>
        <translation>Измерение</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Document Rulers</source>
        <translation>Линейки документа</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Crosshair Pixel Measure</source>
        <translation>Пиксельное измерение перекрестием</translation>
    </message>
    <message>
        <location line="+11"/>
        <location line="+7"/>
        <source>Hash</source>
        <translation>Хеш</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Base64 Encode</source>
        <translation>Кодировать в Base64</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Base64 Decode</source>
        <translation>Декодировать из Base64</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>URL Encode</source>
        <translation>URL-кодирование</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>URL Decode</source>
        <translation>URL-декодирование</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Format SQL</source>
        <translation>Форматировать SQL</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Format SQL (lowercase)</source>
        <translation>Форматировать SQL (нижний регистр)</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Compare with File...</source>
        <translation>Сравнить с файлом...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Select file to compare</source>
        <translation>Выберите файл для сравнения</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Current</source>
        <comment>compare pane: the current tab</comment>
        <translation>Текущий</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Compare Two Open Tabs...</source>
        <translation>Сравнить две открытые вкладки...</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+2782"/>
        <source>Compare</source>
        <translation>Сравнить</translation>
    </message>
    <message>
        <location line="-2782"/>
        <source>Need at least 2 open tabs to compare.</source>
        <translation>Для сравнения нужны как минимум 2 открытые вкладки.</translation>
    </message>
    <message>
        <location line="+35"/>
        <source>Formatters</source>
        <translation>Форматировщики</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>SQL Formatter (inbuilt)</source>
        <translation>SQL-форматировщик (встроенный)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>SQL Formatter</source>
        <translation>SQL-форматировщик</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Compare (inbuilt)</source>
        <translation>Сравнение (встроенное)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Compare two files or tabs side by side, with every difference marked.</source>
        <translation>Сравнение двух файлов или вкладок бок о бок, все различия отмечены.</translation>
    </message>
    <message>
        <source>Working copy</source>
        <translation type="vanished">Рабочая копия</translation>
    </message>
    <message>
        <source>Resolve conflicts — %1</source>
        <translation type="vanished">Разрешение конфликтов — %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>JSON Tools (inbuilt)</source>
        <translation>JSON-инструменты (встроенные)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+252"/>
        <source>JSON Tools</source>
        <translation>JSON-инструменты</translation>
    </message>
    <message>
        <location line="-237"/>
        <location line="+261"/>
        <location line="+218"/>
        <source>Show thinking (slower, may break format)</source>
        <translation>Показывать рассуждения (медленнее, может нарушить формат)</translation>
    </message>
    <message>
        <location line="-474"/>
        <location line="+148"/>
        <location line="+47"/>
        <location line="+16"/>
        <location line="+8"/>
        <location line="+4"/>
        <location line="+38"/>
        <location line="+120"/>
        <location line="+42"/>
        <location line="+8"/>
        <location line="+4"/>
        <location line="+4"/>
        <location line="+40"/>
        <location line="+122"/>
        <location line="+36"/>
        <location line="+2"/>
        <location line="+5"/>
        <source>AI Fix (Ollama)</source>
        <translation>ИИ-исправление (Ollama)</translation>
    </message>
    <message>
        <location line="-626"/>
        <location line="+254"/>
        <location line="+218"/>
        <source>Before</source>
        <translation>До</translation>
    </message>
    <message>
        <location line="-472"/>
        <location line="+254"/>
        <location line="+218"/>
        <source>After</source>
        <translation>После</translation>
    </message>
    <message>
        <location line="-446"/>
        <source>Empty input — paste JSON into the panel below first</source>
        <translation>Пустой ввод — сначала вставьте JSON в панель ниже</translation>
    </message>
    <message>
        <location line="+12"/>
        <location line="+242"/>
        <location line="+218"/>
        <source>Ollama not running — start it: ollama serve</source>
        <translation>Ollama не запущена — запустите её: ollama serve</translation>
    </message>
    <message>
        <location line="-459"/>
        <location line="+242"/>
        <location line="+218"/>
        <source>Ollama is not running.

Setup:
  1. Install:  curl -fsSL https://ollama.com/install.sh | sh
  2. Pull:     ollama pull qwen2.5:7b
  3. Start:    ollama serve
  4. Click AI Fix again</source>
        <translation>Ollama не запущена.

Настройка:
  1. Установка:  curl -fsSL https://ollama.com/install.sh | sh
  2. Модель:     ollama pull qwen2.5:7b
  3. Запуск:     ollama serve
  4. Снова нажмите «ИИ-исправление»</translation>
    </message>
    <message>
        <location line="-444"/>
        <location line="+240"/>
        <location line="+218"/>
        <source>No models installed — run: ollama pull qwen2.5:7b</source>
        <translation>Модели не установлены — выполните: ollama pull qwen2.5:7b</translation>
    </message>
    <message>
        <location line="-451"/>
        <source>Asking %1 to fix the JSON (with reasoning)...</source>
        <translation>Запрос к %1 на исправление JSON (с рассуждениями)...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Asking %1 to fix the JSON...</source>
        <translation>Запрос к %1 на исправление JSON...</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+240"/>
        <location line="+218"/>
        <source>Asking %1...
</source>
        <translation>Запрос к %1...
</translation>
    </message>
    <message>
        <location line="-396"/>
        <location line="+233"/>
        <location line="+220"/>
        <source>AI Fixing...</source>
        <translation>ИИ исправляет...</translation>
    </message>
    <message>
        <location line="-413"/>
        <location line="+224"/>
        <location line="+218"/>
        <source>(model returned empty response after stripping)

Raw response:
%1</source>
        <translation>(после очистки модель вернула пустой ответ)

Исходный ответ:
%1</translation>
    </message>
    <message>
        <location line="-441"/>
        <location line="+224"/>
        <location line="+218"/>
        <source>Failed: AI Fix returned an empty reply — try a different model or enable Show thinking</source>
        <translation>Ошибка: ИИ-исправление вернуло пустой ответ — попробуйте другую модель или включите «Показывать рассуждения»</translation>
    </message>
    <message>
        <location line="-436"/>
        <source>Failed: AI Fix — the model&apos;s reply is not valid JSON: %1 (the reply is shown below)</source>
        <translation>Ошибка: ИИ-исправление — ответ модели не является корректным JSON: %1 (ответ показан ниже)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>reply is not valid JSON: %1</source>
        <translation>ответ не является корректным JSON: %1</translation>
    </message>
    <message>
        <location line="+11"/>
        <location line="+213"/>
        <location line="+214"/>
        <source>Done: AI Fix — %1 chars, %2 lines (%3). Click Show Diff to see changes.</source>
        <translation>Готово: ИИ-исправление — символов: %1, строк: %2 (%3). Нажмите «Показать различия», чтобы увидеть изменения.</translation>
    </message>
    <message>
        <location line="-410"/>
        <location line="+216"/>
        <location line="+205"/>
        <source>Failed: AI Fix — %1</source>
        <translation>Ошибка: ИИ-исправление — %1</translation>
    </message>
    <message>
        <location line="-420"/>
        <location line="+216"/>
        <location line="+205"/>
        <source>Error: %1

Is Ollama running? Try: ollama serve</source>
        <translation>Ошибка: %1

Ollama запущена? Попробуйте: ollama serve</translation>
    </message>
    <message>
        <location line="-408"/>
        <source>HTML Tools (inbuilt)</source>
        <translation>HTML-инструменты (встроенные)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+208"/>
        <source>HTML Tools</source>
        <translation>HTML-инструменты</translation>
    </message>
    <message>
        <location line="-157"/>
        <source>Empty input — paste HTML into the panel below first</source>
        <translation>Пустой ввод — сначала вставьте HTML в панель ниже</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Asking %1 to fix the HTML (with reasoning)...</source>
        <translation>Запрос к %1 на исправление HTML (с рассуждениями)...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Asking %1 to fix the HTML...</source>
        <translation>Запрос к %1 на исправление HTML...</translation>
    </message>
    <message>
        <location line="+106"/>
        <source>Not formatted: AI Fix — the formatter could not follow the model&apos;s HTML: %1 (the reply is shown below as is)</source>
        <translation>Не отформатировано: ИИ-исправление — форматировщик не смог разобрать HTML модели: %1 (ответ показан ниже без изменений)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>reply not formatted: %1</source>
        <translation>ответ не отформатирован: %1</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Bracket Tools (inbuilt)</source>
        <translation>Инструменты для скобок (встроенные)</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+192"/>
        <source>Bracket Tools</source>
        <translation>Инструменты для скобок</translation>
    </message>
    <message>
        <location line="-144"/>
        <source>Empty input — paste code into the panel below first</source>
        <translation>Пустой ввод — сначала вставьте код в панель ниже</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Asking %1 to fix brackets (with reasoning)...</source>
        <translation>Запрос к %1 на исправление скобок (с рассуждениями)...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Asking %1 to fix brackets...</source>
        <translation>Запрос к %1 на исправление скобок...</translation>
    </message>
    <message>
        <location line="+125"/>
        <source>Pl&amp;ugins</source>
        <translation>П&amp;лагины</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>(no user plugins installed)</source>
        <translation>(пользовательские плагины не установлены)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Run: %1 v%2</source>
        <translation>Запустить: %1 v%2</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Open Plugins Folder</source>
        <translation>Открыть папку плагинов</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>How to Write a Plugin...</source>
        <translation>Как написать плагин...</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Write a Plugin</source>
        <translation>Написание плагина</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Notepatra Plugin API

Create myplugin.cpp:

  extern &quot;C&quot; {
    const char* notepatra_plugin_name() { return &quot;Name&quot;; }
    char* notepatra_plugin_run(const char* text, int len) {
      // transform text, return malloc&apos;d result
    }
  }

Compile:  %1
Drop in:  %2/
Restart Notepatra.</source>
        <extracomment>%1 = compiler command line, %2 = the plugins folder path.</extracomment>
        <translation>API плагинов Notepatra

Создайте myplugin.cpp:

  extern &quot;C&quot; {
    const char* notepatra_plugin_name() { return &quot;Name&quot;; }
    char* notepatra_plugin_run(const char* text, int len) {
      // преобразовать text, вернуть результат, выделенный через malloc
    }
  }

Компиляция:  %1
Поместите в:  %2/
Перезапустите Notepatra.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>&amp;Macro</source>
        <translation>&amp;Макросы</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Start &amp;Recording</source>
        <translation>&amp;Начать запись</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Macro recording started...</source>
        <translation>Запись макроса начата...</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>S&amp;top Recording</source>
        <translation>&amp;Остановить запись</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Macro recording stopped.</source>
        <translation>Запись макроса остановлена.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&amp;Playback</source>
        <translation>&amp;Воспроизвести</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+13"/>
        <source>No macro recorded.</source>
        <translation>Макрос не записан.</translation>
    </message>
    <message>
        <location line="-7"/>
        <source>Macro played.</source>
        <translation>Макрос воспроизведён.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Run &amp;Multiple Times...</source>
        <translation>Выполнить несколько &amp;раз...</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Run Macro Multiple Times</source>
        <translation>Выполнение макроса несколько раз</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Number of times to run:</source>
        <translation>Сколько раз выполнить:</translation>
    </message>
    <message numerus="yes">
        <location line="+5"/>
        <source>Macro played %n time(s).</source>
        <translation>
            <numerusform>Макрос воспроизведён %n раз.</numerusform>
            <numerusform>Макрос воспроизведён %n раза.</numerusform>
            <numerusform>Макрос воспроизведён %n раз.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+232"/>
        <source>

GIT
  %1Tahni (versions, branches, Undo)</source>
        <translation>

GIT
  %1Tahni (версии, ветки, отмена)</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>&lt;h2 style=&apos;margin:0 0 6px 0;&apos;&gt;%1 v%2&lt;/h2&gt;&lt;p style=&apos;color:#888; margin:0 0 14px 0;&apos;&gt;The first editor built for the AI era.&lt;/p&gt;&lt;p&gt;A blazing-fast native code editor for Linux, macOS, and Windows.&lt;br&gt;Native C++ + Rust. No Electron.&lt;br&gt;%3 file extensions · %4 language lexers. Plugin system. 2 GB files.&lt;br&gt;6 AI backends — Ollama / llama.cpp / OpenRouter / Ollama Cloud / OpenAI / Azure OpenAI. Zero telemetry.&lt;/p&gt;&lt;p&gt;Website: &lt;a href=&apos;https://notepatra.org&apos;&gt;notepatra.org&lt;/a&gt;&lt;br&gt;Source: &lt;a href=&apos;https://github.com/singhpratech/notepatra&apos;&gt;github.com/singhpratech/notepatra&lt;/a&gt;&lt;/p&gt;&lt;p style=&apos;color:#888; font-size:11px; margin-top:14px;&apos;&gt;Envisioned by &lt;a href=&apos;https://theaivibe.org/about&apos;&gt;Prateek Singh&lt;/a&gt;. Built with Claude.&lt;/p&gt;</source>
        <extracomment>%1 = product name, %2 = version number, %3 = file extension count, %4 = lexer count.</extracomment>
        <translation>&lt;h2 style=&apos;margin:0 0 6px 0;&apos;&gt;%1 v%2&lt;/h2&gt;&lt;p style=&apos;color:#888; margin:0 0 14px 0;&apos;&gt;Первый редактор, созданный для эпохи ИИ.&lt;/p&gt;&lt;p&gt;Молниеносный нативный редактор кода для Linux, macOS и Windows.&lt;br&gt;Нативный C++ + Rust. Без Electron.&lt;br&gt;Расширений файлов: %3 · лексеров языков: %4. Система плагинов. Файлы до 2 ГБ.&lt;br&gt;6 ИИ-бэкендов — Ollama / llama.cpp / OpenRouter / Ollama Cloud / OpenAI / Azure OpenAI. Никакой телеметрии.&lt;/p&gt;&lt;p&gt;Сайт: &lt;a href=&apos;https://notepatra.org&apos;&gt;notepatra.org&lt;/a&gt;&lt;br&gt;Исходный код: &lt;a href=&apos;https://github.com/singhpratech/notepatra&apos;&gt;github.com/singhpratech/notepatra&lt;/a&gt;&lt;/p&gt;&lt;p style=&apos;color:#888; font-size:11px; margin-top:14px;&apos;&gt;Идея — &lt;a href=&apos;https://theaivibe.org/about&apos;&gt;Prateek Singh&lt;/a&gt;. Создано с помощью Claude.&lt;/p&gt;</translation>
    </message>
    <message>
        <location line="+2434"/>
        <source>Typing: %1</source>
        <extracomment>Status bar while phonetic typing is on; %1 = the language in its own script.</extracomment>
        <translation>Ввод: %1</translation>
    </message>
    <message>
        <source>Macro played %1 time(s).</source>
        <translation type="vanished">Макрос воспроизведён раз: %1.</translation>
    </message>
    <message>
        <location line="-2698"/>
        <source>&amp;Save Current Macro...</source>
        <translation>&amp;Сохранить текущий макрос...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>No macro to save.</source>
        <translation>Нет макроса для сохранения.</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+10"/>
        <source>Save Macro</source>
        <translation>Сохранить макрос</translation>
    </message>
    <message>
        <location line="-10"/>
        <location line="+17"/>
        <source>Macro Files (*.macro);;All Files (*)</source>
        <comment>file dialog filters: translate the words only; keep the (*.macro) and (*) patterns, the ;; separator, and add no other ASCII parentheses</comment>
        <translation>Файлы макросов (*.macro);;Все файлы (*)</translation>
    </message>
    <message>
        <location line="-9"/>
        <source>Macro saved to %1</source>
        <translation>Макрос сохранён в %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Could not write to %1</source>
        <translation>Не удалось записать в %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&amp;Load Macro...</source>
        <translation>&amp;Загрузить макрос...</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+4"/>
        <location line="+12"/>
        <source>Load Macro</source>
        <translation>Загрузить макрос</translation>
    </message>
    <message>
        <location line="-12"/>
        <source>Could not read %1</source>
        <translation>Не удалось прочитать %1</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Macro loaded from %1</source>
        <translation>Макрос загружен из %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Invalid macro file.</source>
        <translation>Недопустимый файл макроса.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>&amp;Run</source>
        <translation>&amp;Запуск</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Run...</source>
        <translation>Выполнить...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Run</source>
        <translation>Выполнить</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Command:</source>
        <translation>Команда:</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Open Containing Folder</source>
        <translation>Открыть папку с файлом</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Open in Terminal</source>
        <translation>Открыть в терминале</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>&amp;Window</source>
        <translation>Окн&amp;а</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Windows...</source>
        <translation>Окна...</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Windows</source>
        <comment>dialog title: list of open tabs</comment>
        <translation>Окна</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>&amp;Help</source>
        <translation>Сп&amp;равка</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Feature and Tool Guide...</source>
        <translation>Руководство по функциям и инструментам...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Notepatra Help Guide</source>
        <translation>Справочное руководство Notepatra</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Open the built-in help guide to Notepatra&apos;s features and tools</source>
        <translation>Открыть встроенное руководство по функциям и инструментам Notepatra</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Documentation</source>
        <translation>Документация</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Open the online documentation at notepatra.org/docs.html</source>
        <translation>Открыть онлайн-документацию на notepatra.org/docs.html</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Show Welcome Tab</source>
        <translation>Показать вкладку приветствия</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Open the Welcome tab (or switch to it if it is already open)</source>
        <translation>Открыть вкладку приветствия (или переключиться на неё, если она уже открыта)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>How the AI Assistant works…</source>
        <translation>Как работает ИИ-помощник…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>How the AI Assistant works</source>
        <translation>Как работает ИИ-помощник</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&lt;h3&gt;Notepatra AI is local-first&lt;/h3&gt;&lt;p&gt;By default, your code &lt;b&gt;never leaves your machine&lt;/b&gt;. No mandatory API key, no telemetry. The default backend is local (Ollama / llama.cpp).&lt;/p&gt;&lt;p style=&apos;color:#888; font-size:11px;&apos;&gt;You can &lt;em&gt;opt in&lt;/em&gt; to cloud LLMs (OpenAI, OpenRouter, Anthropic-via-proxy, Gemini-via-OpenRouter, etc.) via the OpenAI-compatible backend — those requests leave your machine if you choose them.&lt;/p&gt;&lt;p&gt;Pick a backend in &lt;b&gt;Settings → Preferences → AI&lt;/b&gt;:&lt;/p&gt;&lt;ul&gt;&lt;li&gt;&lt;b&gt;Ollama&lt;/b&gt; (easiest) — install from &lt;a href=&apos;https://ollama.com&apos;&gt;ollama.com&lt;/a&gt;, run &lt;code&gt;ollama serve&lt;/code&gt;, pull a small model: &lt;code&gt;ollama pull qwen2.5-coder:3b&lt;/code&gt;.&lt;/li&gt;&lt;li&gt;&lt;b&gt;llama.cpp&lt;/b&gt; (most control) — grab any &lt;code&gt;.gguf&lt;/code&gt; from &lt;a href=&apos;https://huggingface.co&apos;&gt;huggingface.co&lt;/a&gt; and run &lt;code&gt;llama-server -m model.gguf --port 8080&lt;/code&gt;.&lt;/li&gt;&lt;li&gt;&lt;b&gt;OpenAI-compat&lt;/b&gt; — works with LM Studio, Jan, vLLM, KoboldCpp, llamafile, text-generation-webui, OpenRouter, or OpenAI itself. Paste the base URL (and API key if needed).&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;Once a backend is reachable, the AI panel model dropdown auto-populates and you can click &lt;b&gt;Explain / Find Bugs / Refactor / Write Tests&lt;/b&gt; or type a custom prompt.&lt;/p&gt;&lt;p&gt;For CPU-only / 16 GB laptops, Notepatra auto-picks the smallest installed model: qwen2.5-coder:3b → qwen2.5:3b → gemma2:2b → gemma3:4b → llama3.2:3b.&lt;/p&gt;&lt;p&gt;Shortcut: &lt;b&gt;%1&lt;/b&gt;&lt;/p&gt;&lt;p&gt;Full docs: &lt;a href=&apos;https://notepatra.org/docs.html#ai-overview&apos;&gt;notepatra.org/docs.html#ai-overview&lt;/a&gt;&lt;/p&gt;</source>
        <translation>&lt;h3&gt;ИИ в Notepatra работает локально&lt;/h3&gt;&lt;p&gt;По умолчанию ваш код &lt;b&gt;никогда не покидает ваш компьютер&lt;/b&gt;. Никаких обязательных API-ключей, никакой телеметрии. Бэкенд по умолчанию — локальный (Ollama / llama.cpp).&lt;/p&gt;&lt;p style=&apos;color:#888; font-size:11px;&apos;&gt;Вы можете &lt;em&gt;по желанию&lt;/em&gt; подключить облачные LLM (OpenAI, OpenRouter, Anthropic через прокси, Gemini через OpenRouter и др.) через OpenAI-совместимый бэкенд — такие запросы покидают ваш компьютер, если вы их выбрали.&lt;/p&gt;&lt;p&gt;Выберите бэкенд в разделе &lt;b&gt;Настройки → Параметры → ИИ&lt;/b&gt;:&lt;/p&gt;&lt;ul&gt;&lt;li&gt;&lt;b&gt;Ollama&lt;/b&gt; (проще всего) — установите с &lt;a href=&apos;https://ollama.com&apos;&gt;ollama.com&lt;/a&gt;, запустите &lt;code&gt;ollama serve&lt;/code&gt;, скачайте небольшую модель: &lt;code&gt;ollama pull qwen2.5-coder:3b&lt;/code&gt;.&lt;/li&gt;&lt;li&gt;&lt;b&gt;llama.cpp&lt;/b&gt; (максимум контроля) — возьмите любой файл &lt;code&gt;.gguf&lt;/code&gt; с &lt;a href=&apos;https://huggingface.co&apos;&gt;huggingface.co&lt;/a&gt; и запустите &lt;code&gt;llama-server -m model.gguf --port 8080&lt;/code&gt;.&lt;/li&gt;&lt;li&gt;&lt;b&gt;OpenAI-compat&lt;/b&gt; — работает с LM Studio, Jan, vLLM, KoboldCpp, llamafile, text-generation-webui, OpenRouter или с самим OpenAI. Вставьте базовый URL (и API-ключ, если нужен).&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;Когда бэкенд доступен, список моделей в панели ИИ заполняется автоматически, и можно нажать &lt;b&gt;Объяснить / Найти ошибки / Рефакторинг / Написать тесты&lt;/b&gt; или ввести свой запрос.&lt;/p&gt;&lt;p&gt;На ноутбуках без GPU и с 16 ГБ памяти Notepatra автоматически выбирает самую маленькую установленную модель: qwen2.5-coder:3b → qwen2.5:3b → gemma2:2b → gemma3:4b → llama3.2:3b.&lt;/p&gt;&lt;p&gt;Сочетание клавиш: &lt;b&gt;%1&lt;/b&gt;&lt;/p&gt;&lt;p&gt;Полная документация: &lt;a href=&apos;https://notepatra.org/docs.html#ai-overview&apos;&gt;notepatra.org/docs.html#ai-overview&lt;/a&gt;&lt;/p&gt;</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>Explains Notepatra&apos;s three AI backends: Ollama, llama.cpp, OpenAI-compat.</source>
        <translation>Описание трёх ИИ-бэкендов Notepatra: Ollama, llama.cpp, OpenAI-compat.</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+4"/>
        <source>Keyboard Shortcuts</source>
        <translation>Сочетания клавиш</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>FILE
  Ctrl+N          New
  Ctrl+O          Open
  Ctrl+S          Save
  Ctrl+Shift+S    Save As
  Ctrl+W          Close
  Ctrl+P          Print

EDIT
  Ctrl+Z          Undo
  Ctrl+Y          Redo
  Ctrl+D          Duplicate Line
  Ctrl+Shift+K    Delete Line
  Ctrl+Shift+Up   Move Line Up
  Ctrl+Shift+Down Move Line Down
  Ctrl+/          Toggle Comment
  Ctrl+Shift+U    UPPERCASE
  Ctrl+U          lowercase

SEARCH
  Ctrl+F          Find
  %1Replace
  Ctrl+Shift+F    Find in Files
  F3              Find Next
  Shift+F3        Find Previous
  Ctrl+G          Go to Line
  Ctrl+B          Go to Matching Brace
  Ctrl+F2         Toggle Bookmark
  F2              Next Bookmark

VIEW
  %2Full Screen
  Ctrl+=          Zoom In
  Ctrl+-          Zoom Out
  Ctrl+0          Zoom Reset
  Alt+0           Fold All
  Alt+Shift+0     Unfold All

PANELS
  %3Terminal
  %4AI Assistant
  Ctrl+Shift+R    REST Client
  %5Send Request (.http)
  Ctrl+Shift+E    File Explorer
  Ctrl+Shift+M    Record Macro (Macro menu)

TABS
  Ctrl+Tab        Next Tab
  Ctrl+Shift+Tab  Previous Tab
  Middle-click    Close Tab
  Double-click    New Tab (on empty area)</source>
        <translation>ФАЙЛ
  Ctrl+N          Создать
  Ctrl+O          Открыть
  Ctrl+S          Сохранить
  Ctrl+Shift+S    Сохранить как
  Ctrl+W          Закрыть
  Ctrl+P          Печать

ПРАВКА
  Ctrl+Z          Отменить
  Ctrl+Y          Повторить
  Ctrl+D          Дублировать строку
  Ctrl+Shift+K    Удалить строку
  Ctrl+Shift+Up   Переместить строку вверх
  Ctrl+Shift+Down Переместить строку вниз
  Ctrl+/          Переключить комментарий
  Ctrl+Shift+U    ВЕРХНИЙ РЕГИСТР
  Ctrl+U          нижний регистр

ПОИСК
  Ctrl+F          Найти
  %1Заменить
  Ctrl+Shift+F    Найти в файлах
  F3              Найти далее
  Shift+F3        Найти ранее
  Ctrl+G          Перейти к строке
  Ctrl+B          Перейти к парной скобке
  Ctrl+F2         Переключить закладку
  F2              Следующая закладка

ВИД
  %2Полноэкранный режим
  Ctrl+=          Увеличить
  Ctrl+-          Уменьшить
  Ctrl+0          Сбросить масштаб
  Alt+0           Свернуть всё
  Alt+Shift+0     Развернуть всё

ПАНЕЛИ
  %3Терминал
  %4ИИ-помощник
  Ctrl+Shift+R    REST-клиент
  %5Отправить запрос (.http)
  Ctrl+Shift+E    Проводник
  Ctrl+Shift+M    Запись макроса (меню «Макросы»)

ВКЛАДКИ
  Ctrl+Tab        Следующая вкладка
  Ctrl+Shift+Tab  Предыдущая вкладка
  Средний щелчок  Закрыть вкладку
  Двойной щелчок  Новая вкладка (на пустом месте)</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>

TYPING
  %1Phonetic Typing on/off</source>
        <translation>

ВВОД
  %1Фонетический ввод вкл./выкл.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>
  %1On-Screen Keyboard</source>
        <translation>
  %1Экранная клавиатура</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>

INSERT
  %1Emoji &amp; Symbols
  %2Hex code &lt;-&gt; character (as in Word)</source>
        <translation>

ВСТАВКА
  %1Эмодзи и символы
  %2Шестнадцатеричный код &lt;-&gt; символ (как в Word)</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Check for Updates...</source>
        <translation>Проверить обновления...</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Notepatra on GitHub</source>
        <translation>Notepatra на GitHub</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Latest Release...</source>
        <translation>Последний выпуск...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Report an Issue...</source>
        <translation>Сообщить о проблеме...</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>About Notepatra</source>
        <translation>О программе Notepatra</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>About %1</source>
        <translation>О программе %1</translation>
    </message>
    <message>
        <source>&lt;h2 style=&apos;margin:0 0 6px 0;&apos;&gt;%1 v%2&lt;/h2&gt;&lt;p style=&apos;color:#888; margin:0 0 14px 0;&apos;&gt;The first editor built for the AI era.&lt;/p&gt;&lt;p&gt;A blazing-fast native code editor for Linux, macOS, and Windows.&lt;br&gt;Native C++ + Rust. No Electron.&lt;br&gt;238 file extensions · 82 language lexers. Plugin system. 2 GB files.&lt;br&gt;6 AI backends — Ollama / llama.cpp / OpenRouter / Ollama Cloud / OpenAI / Azure OpenAI. Zero telemetry.&lt;/p&gt;&lt;p&gt;🌐 Website: &lt;a href=&apos;https://notepatra.org&apos;&gt;notepatra.org&lt;/a&gt;&lt;br&gt;💻 Source: &lt;a href=&apos;https://github.com/singhpratech/notepatra&apos;&gt;github.com/singhpratech/notepatra&lt;/a&gt;&lt;/p&gt;&lt;p style=&apos;color:#888; font-size:11px; margin-top:14px;&apos;&gt;Envisioned by &lt;a href=&apos;https://theaivibe.org/about&apos;&gt;Prateek Singh&lt;/a&gt;. Built with Claude.&lt;/p&gt;</source>
        <extracomment>%1 = product name, %2 = version number.</extracomment>
        <translation type="vanished">&lt;h2 style=&apos;margin:0 0 6px 0;&apos;&gt;%1 v%2&lt;/h2&gt;&lt;p style=&apos;color:#888; margin:0 0 14px 0;&apos;&gt;Первый редактор, созданный для эпохи ИИ.&lt;/p&gt;&lt;p&gt;Молниеносный нативный редактор кода для Linux, macOS и Windows.&lt;br&gt;Нативный C++ + Rust. Без Electron.&lt;br&gt;238 расширений файлов · 82 лексера языков. Система плагинов. Файлы до 2 ГБ.&lt;br&gt;6 ИИ-бэкендов — Ollama / llama.cpp / OpenRouter / Ollama Cloud / OpenAI / Azure OpenAI. Никакой телеметрии.&lt;/p&gt;&lt;p&gt;🌐 Сайт: &lt;a href=&apos;https://notepatra.org&apos;&gt;notepatra.org&lt;/a&gt;&lt;br&gt;💻 Исходный код: &lt;a href=&apos;https://github.com/singhpratech/notepatra&apos;&gt;github.com/singhpratech/notepatra&lt;/a&gt;&lt;/p&gt;&lt;p style=&apos;color:#888; font-size:11px; margin-top:14px;&apos;&gt;Идея — &lt;a href=&apos;https://theaivibe.org/about&apos;&gt;Prateek Singh&lt;/a&gt;. Создано с помощью Claude.&lt;/p&gt;</translation>
    </message>
    <message>
        <location line="+87"/>
        <source>Noter reminder</source>
        <translation>Напоминание Noter</translation>
    </message>
    <message numerus="yes">
        <location line="+9"/>
        <source>Noter — %n reminder(s) fired while you were away</source>
        <translation>
            <numerusform>Noter — пока вас не было, сработало %n напоминание</numerusform>
            <numerusform>Noter — пока вас не было, сработало %n напоминания</numerusform>
            <numerusform>Noter — пока вас не было, сработало %n напоминаний</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>
…and %1 more</source>
        <translation>
…и ещё %1</translation>
    </message>
    <message>
        <location line="+70"/>
        <source>Diagram</source>
        <translation>Диаграмма</translation>
    </message>
    <message>
        <source>No editor tab to insert into — open a file first.</source>
        <translation type="vanished">Нет вкладки редактора для вставки — сначала откройте файл.</translation>
    </message>
    <message>
        <source>Inserted into &quot;%1&quot;. It is an editor buffer now — it will be written to the session file if you leave it open.</source>
        <translation type="vanished">Вставлено в «%1». Теперь это буфер редактора — если оставить его открытым, он будет записан в файл сеанса.</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Opened as an editor tab. This is no longer covered by the generator&apos;s guarantees — an unsaved buffer is written to the session file and its contents reach the AI context.</source>
        <translation>Открыто как вкладка редактора. Гарантии генератора на неё больше не распространяются — несохранённый буфер записывается в файл сеанса, а его содержимое попадает в контекст ИИ.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Password Generator</source>
        <translation>Генератор паролей</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Built-in Tools</source>
        <translation>Встроенные инструменты</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Search</source>
        <comment>toolbar button</comment>
        <translation>Поиск</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Recursively search file names + contents (Ctrl+Shift+G)</source>
        <translation>Рекурсивный поиск по именам и содержимому файлов (Ctrl+Shift+G)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Toggle AI Assistant dock (%1) — ON / OFF</source>
        <translation>Показать/скрыть панель ИИ-помощника (%1) — ВКЛ / ВЫКЛ</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Password</source>
        <comment>toolbar button</comment>
        <translation>Пароль</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle Password Generator — passwords, passphrases and SSH keys, offline — ON / OFF</source>
        <translation>Показать/скрыть генератор паролей — пароли, парольные фразы и SSH-ключи, офлайн — ВКЛ / ВЫКЛ</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Terminal</source>
        <comment>toolbar button</comment>
        <translation>Терминал</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open the built-in terminal</source>
        <translation>Открыть встроенный терминал</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open Tahni, the git client: branches, history, commit, push and pull</source>
        <translation>Открыть Tahni, git-клиент: ветки, история, коммит, отправка и извлечение</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Compare</source>
        <comment>toolbar button</comment>
        <translation>Сравнить</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open Compare</source>
        <translation>Открыть сравнение</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open JSON Tools</source>
        <translation>Открыть JSON-инструменты</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open HTML Tools</source>
        <translation>Открыть HTML-инструменты</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open SQL Formatter</source>
        <translation>Открыть SQL-форматировщик</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Brackets</source>
        <comment>toolbar button</comment>
        <translation>Скобки</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open Bracket Tools</source>
        <translation>Открыть инструменты для скобок</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open REST Client</source>
        <translation>Открыть REST-клиент</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Toggle Noter — meeting thinkpad (Ctrl+Alt+N) — ON / OFF</source>
        <translation>Показать/скрыть Noter — блокнот для встреч (Ctrl+Alt+N) — ВКЛ / ВЫКЛ</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Diagram</source>
        <comment>toolbar button</comment>
        <translation>Диаграмма</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle Diagram — flow / ER / system (.npd) — ON / OFF</source>
        <translation>Показать/скрыть диаграммы — блок-схемы / ER / архитектура (.npd) — ВКЛ / ВЫКЛ</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Preview</source>
        <comment>toolbar button</comment>
        <translation>Просмотр</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle Preview — Markdown / HTML / .ipynb / SQL cells (%1) — ON / OFF</source>
        <translation>Показать/скрыть просмотр — Markdown / HTML / .ipynb / SQL-ячейки (%1) — ВКЛ / ВЫКЛ</translation>
    </message>
    <message>
        <location line="+38"/>
        <source>Open a file first</source>
        <translation>Сначала откройте файл</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Select code first, then press Ctrl+I</source>
        <translation>Сначала выделите код, затем нажмите Ctrl+I</translation>
    </message>
    <message>
        <location line="+101"/>
        <source>Unsaved edits from the last session were not replayed: %1.</source>
        <translation>Несохранённые правки из прошлого сеанса не были воспроизведены: %1.</translation>
    </message>
    <message>
        <location line="+265"/>
        <source>Another Notepatra window is restoring your saved session — this window opened separately and won&apos;t auto-save the session.</source>
        <translation>Другое окно Notepatra восстанавливает сохранённый сеанс — это окно открыто отдельно и не будет автоматически сохранять сеанс.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>The previous Notepatra session didn&apos;t finish restoring — likely a file in your tab list hung on open.
Your tab list is preserved at:
%1
To retry, remove the problematic entry from that file, then rename it back to session.json.</source>
        <translation>Предыдущий сеанс Notepatra не завершил восстановление — вероятно, один из файлов в списке вкладок завис при открытии.
Список вкладок сохранён в:
%1
Чтобы повторить попытку, удалите проблемную запись из этого файла и переименуйте его обратно в session.json.</translation>
    </message>
    <message>
        <location line="+88"/>
        <source>The latest edits of tab &quot;%1&quot; were not replayed: %2.</source>
        <translation>Последние правки вкладки «%1» не были воспроизведены: %2.</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>Session tab dropped — file could not be read: %1</source>
        <translation>Вкладка сеанса пропущена — не удалось прочитать файл: %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+86"/>
        <source>Session tab dropped — file no longer exists: %1</source>
        <translation>Вкладка сеанса пропущена — файл больше не существует: %1</translation>
    </message>
    <message>
        <location line="+145"/>
        <source>…and %1 more</source>
        <translation>…и ещё %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Notepatra — startup notices</source>
        <translation>Notepatra — уведомления при запуске</translation>
    </message>
    <message>
        <location line="+202"/>
        <source>File Deleted</source>
        <translation>Файл удалён</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The Git action took &quot;%1&quot; out of the folder.

Keep this file in editor?</source>
        <translation>Действие Git убрало «%1» из папки.

Оставить этот файл в редакторе?</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The file &quot;%1&quot; has been deleted by another program.

Keep this file in editor?</source>
        <translation>Файл «%1» был удалён другой программой.

Оставить этот файл в редакторе?</translation>
    </message>
    <message>
        <location line="+49"/>
        <source>File Changed</source>
        <translation>Файл изменён</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The Git action changed &quot;%1&quot;, and its tab has changes you have not saved.

Do you want to reload it?

  Yes = Reload from disk (lose your changes)
  No = Keep your version</source>
        <translation>Действие Git изменило «%1», а на его вкладке есть несохранённые изменения.

Перезагрузить файл?

  Да = перезагрузить с диска (ваши изменения будут потеряны)
  Нет = оставить вашу версию</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>The file &quot;%1&quot; has been modified by another program.

Do you want to reload it?

  Yes = Reload from disk (lose your changes)
  No = Keep your version</source>
        <translation>Файл «%1» был изменён другой программой.

Перезагрузить его?

  Да = перезагрузить с диска (ваши изменения будут потеряны)
  Нет = оставить вашу версию</translation>
    </message>
    <message>
        <location line="+167"/>
        <source>Clear Recent Files</source>
        <translation>Очистить недавние файлы</translation>
    </message>
    <message>
        <location line="+76"/>
        <location line="+435"/>
        <source>Open file(s)</source>
        <translation>Открыть файлы</translation>
    </message>
    <message>
        <location line="-431"/>
        <location line="+435"/>
        <source>Open folder</source>
        <translation>Открыть папку</translation>
    </message>
    <message>
        <location line="-424"/>
        <location line="+435"/>
        <source>Workspace: %1</source>
        <translation>Рабочая область: %1</translation>
    </message>
    <message>
        <location line="-432"/>
        <location line="+435"/>
        <source>Workspace set to %1 — enable Coding mode in the AI dock (%2) to browse it.</source>
        <translation>Рабочая область: %1 — включите режим «Код» на панели ИИ (%2), чтобы просматривать её.</translation>
    </message>
    <message>
        <location line="-364"/>
        <source>Tab %1: %2</source>
        <extracomment>Compare picker entry: %1 = tab number, %2 = tab or file name.</extracomment>
        <translation>Вкладка %1: %2</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Tab %1: %2 ● untitled</source>
        <translation>Вкладка %1: %2 ● без имени</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Tab %1: %2 ● unsaved</source>
        <translation>Вкладка %1: %2 ● не сохранена</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Open at least 1 file first.</source>
        <translation>Сначала откройте хотя бы 1 файл.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Browse file from disk...</source>
        <translation>Выбрать файл на диске...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>%1 — Select LEFT file</source>
        <translation>%1 — выберите ЛЕВЫЙ файл</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Left side:</source>
        <translation>Левая сторона:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>%1 — Select RIGHT file</source>
        <translation>%1 — выберите ПРАВЫЙ файл</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Right side:</source>
        <translation>Правая сторона:</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Select LEFT file</source>
        <translation>Выберите ЛЕВЫЙ файл</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Select RIGHT file</source>
        <translation>Выберите ПРАВЫЙ файл</translation>
    </message>
    <message>
        <location line="+286"/>
        <source>Welcome</source>
        <translation>Добро пожаловать</translation>
    </message>
    <message>
        <location line="+132"/>
        <location line="+50"/>
        <location line="+28"/>
        <location line="+15"/>
        <location line="+18"/>
        <source>Check for Updates</source>
        <translation>Проверка обновлений</translation>
    </message>
    <message>
        <location line="-107"/>
        <source>&lt;b&gt;Secure connection unavailable on this system.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra can&apos;t reach GitHub over HTTPS because the OpenSSL runtime isn&apos;t present. Open the release page in your browser to download the latest version manually.</source>
        <translation>&lt;b&gt;Защищённое соединение недоступно в этой системе.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra не может подключиться к GitHub по HTTPS, так как отсутствует среда выполнения OpenSSL. Откройте страницу выпусков в браузере, чтобы скачать последнюю версию вручную.</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+54"/>
        <source>Open Releases Page</source>
        <translation>Открыть страницу выпусков</translation>
    </message>
    <message>
        <location line="-53"/>
        <location line="+54"/>
        <source>Close</source>
        <translation>Закрыть</translation>
    </message>
    <message>
        <location line="-9"/>
        <source>&lt;b&gt;Could not reach GitHub.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Reason: &lt;code&gt;%1&lt;/code&gt;&lt;br&gt;&lt;br&gt;%2</source>
        <extracomment>%1 = the network error, %2 = a one-sentence hint.</extracomment>
        <translation>&lt;b&gt;Не удалось подключиться к GitHub.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Причина: &lt;code&gt;%1&lt;/code&gt;&lt;br&gt;&lt;br&gt;%2</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>This looks like a TLS/SSL problem — the OpenSSL runtime may be missing. Open the Releases page in your browser to download manually.</source>
        <translation>Похоже на проблему с TLS/SSL — возможно, отсутствует среда выполнения OpenSSL. Откройте страницу выпусков в браузере, чтобы скачать вручную.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Check your internet connection and try again.</source>
        <translation>Проверьте подключение к интернету и повторите попытку.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>GitHub returned an unexpected response. Try again later.</source>
        <translation>GitHub вернул неожиданный ответ. Повторите попытку позже.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>GitHub returned a response with no release tag.</source>
        <translation>GitHub вернул ответ без тега выпуска.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>You&apos;re on the latest version.

Notepatra v%1</source>
        <translation>У вас последняя версия.

Notepatra v%1</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>&lt;b&gt;A new version of Notepatra is available.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Installed: &lt;code&gt;v%1&lt;/code&gt;&lt;br&gt;Latest:&amp;nbsp;&amp;nbsp;&amp;nbsp;&amp;nbsp; &lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;Click &lt;b&gt;Download&lt;/b&gt; to open the release page in your browser.</source>
        <translation>&lt;b&gt;Доступна новая версия Notepatra.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Установлена: &lt;code&gt;v%1&lt;/code&gt;&lt;br&gt;Последняя:&amp;nbsp;&amp;nbsp;&amp;nbsp;&amp;nbsp; &lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;Нажмите &lt;b&gt;Скачать&lt;/b&gt;, чтобы открыть страницу выпуска в браузере.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Update Available</source>
        <translation>Доступно обновление</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Download</source>
        <translation>Скачать</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Release Notes</source>
        <translation>Примечания к выпуску</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Later</source>
        <translation>Позже</translation>
    </message>
    <message>
        <location line="-4182"/>
        <source>Word wrap stays off for files over %1 MB: wrapping them would make the editor freeze.</source>
        <translation>Перенос строк остаётся выключенным для файлов больше %1 МБ: перенос заморозил бы редактор.</translation>
    </message>
    <message>
        <location line="+2713"/>
        <source>The unsaved text of tab &quot;%1&quot; could not be restored: its recovery file is missing.</source>
        <translation>Не удалось восстановить несохранённый текст вкладки «%1»: файл восстановления отсутствует.</translation>
    </message>
    <message>
        <location filename="../src/mainwindow_gittool.cpp" line="-37"/>
        <source>Resolve conflicts - %1</source>
        <translation>Разрешение конфликтов - %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>All conflicts resolved. Save the file, then press Mark resolved in Tahni.</source>
        <translation>Все конфликты разрешены. Сохраните файл, затем нажмите «Отметить решённым» в Tahni.</translation>
    </message>
</context>
<context>
    <name>McpBridge</name>
    <message>
        <location filename="../src/mcp_bridge.cpp" line="+560"/>
        <source>The text is %1 characters long; the preview leaves out %2 characters in the middle.</source>
        <translation>Длина текста — %1 симв.; в предпросмотре пропущено символов в середине: %2.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>
[... %1 characters not shown ...]
</source>
        <translation>
[... скрыто символов: %1 ...]
</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The text is %1 lines (%2 characters) long; the preview leaves out %3 lines in the middle.</source>
        <translation>Длина текста — %1 стр. (%2 симв.); в предпросмотре пропущено строк в середине: %3.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>
[... %1 lines not shown ...]
</source>
        <translation>
[... скрыто строк: %1 ...]
</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>... and %1 more</source>
        <translation>... и ещё %1</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>[code points: %1]</source>
        <extracomment>Approval card: %1 lists the branch name&apos;s characters as U+XXXX code points.</extracomment>
        <translation>[кодовые точки: %1]</translation>
    </message>
    <message>
        <location line="+1757"/>
        <source>insert %1 chars into &apos;%2&apos; at line %3, col %4</source>
        <translation>вставить %1 симв. в «%2» в строке %3, столбце %4</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>insert %1 chars into &apos;%2&apos; at the cursor</source>
        <translation>вставить %1 симв. в «%2» в позиции курсора</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>(empty text)</source>
        <translation>(пустой текст)</translation>
    </message>
    <message>
        <location line="+48"/>
        <source>replace the selection in &apos;%1&apos; with %2 chars</source>
        <translation>заменить выделенное в «%1» на %2 симв.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>(delete the selection)</source>
        <translation>(удалить выделенное)</translation>
    </message>
    <message>
        <location line="+97"/>
        <source>replace every &apos;%1&apos; with &apos;%2&apos; in &apos;%3&apos;</source>
        <translation>заменить все вхождения «%1» на «%2» в «%3»</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>replace the first &apos;%1&apos; with &apos;%2&apos; in &apos;%3&apos;</source>
        <translation>заменить первое вхождение «%1» на «%2» в «%3»</translation>
    </message>
    <message>
        <location line="+7"/>
        <location line="+1890"/>
        <source>Find:
</source>
        <extracomment>Card preview heading; the text to find follows on the next line.</extracomment>
        <translation>Найти:
</translation>
    </message>
    <message>
        <location line="-1888"/>
        <location line="+1890"/>
        <source>

Replace with:
</source>
        <extracomment>Card preview heading; the replacement text follows.</extracomment>
        <translation>

Заменить на:
</translation>
    </message>
    <message>
        <location line="-1889"/>
        <source>(nothing: the match is deleted)</source>
        <translation>(ничего: совпадение удаляется)</translation>
    </message>
    <message>
        <location line="+106"/>
        <source>OVERWRITE — save &apos;%1&apos; to %2</source>
        <translation>ПЕРЕЗАПИСЬ — сохранить «%1» в %2</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>save &apos;%1&apos; to %2</source>
        <translation>сохранить «%1» в %2</translation>
    </message>
    <message>
        <location line="+329"/>
        <source>create note &apos;%1&apos; (%2 chars)</source>
        <translation>создать заметку «%1» (%2 симв.)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>(empty body)</source>
        <translation>(пустое содержимое)</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>append %1 chars to &apos;%2&apos;</source>
        <translation>добавить %1 симв. в конец «%2»</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>set reminder on &apos;%1&apos; for %2</source>
        <translation>установить напоминание для «%1» на %2</translation>
    </message>
    <message>
        <location line="+82"/>
        <location line="+377"/>
        <location line="+101"/>
        <location line="+1626"/>
        <source>OVERWRITE existing file: %1</source>
        <translation>ПЕРЕЗАПИСЬ существующего файла: %1</translation>
    </message>
    <message>
        <location line="-2101"/>
        <source>export &apos;%1&apos; as %2 to %3</source>
        <translation>экспортировать «%1» как %2 в %3</translation>
    </message>
    <message>
        <location line="+131"/>
        <source>REPLACE the diagram source of &apos;%1&apos; with %2 chars (the canvas re-renders)</source>
        <translation>ЗАМЕНИТЬ исходный текст диаграммы «%1» на %2 симв. (холст перерисуется)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>(empty source)</source>
        <translation>(пустой исходный текст)</translation>
    </message>
    <message>
        <location line="+240"/>
        <source>export query results from &apos;%1&apos; to %2</source>
        <translation>экспортировать результаты запроса из «%1» в %2</translation>
    </message>
    <message>
        <location line="+100"/>
        <source>export a chart as %1 to %2</source>
        <translation>экспортировать график как %1 в %2</translation>
    </message>
    <message>
        <location line="+194"/>
        <source>close_tab: close &apos;%1&apos; and DISCARD its unsaved changes (they will be lost)</source>
        <translation>close_tab: закрыть «%1» и ОТБРОСИТЬ несохранённые изменения (они будут потеряны)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>close_tab: close &apos;%1&apos;. This kind of tab cannot report whether it holds unsaved work; anything typed or running in it is lost</source>
        <translation>close_tab: закрыть «%1». Вкладка этого типа не может сообщить, есть ли в ней несохранённая работа; всё введённое или выполняемое в ней будет потеряно</translation>
    </message>
    <message>
        <source>save_all: save %1 modified file(s) to disk</source>
        <translation type="vanished">save_all: сохранить на диск изменённые файлы (%1)</translation>
    </message>
    <message>
        <source>save_all: save %1 modified file(s) to disk (%2 untitled tab(s) skipped)</source>
        <translation type="vanished">save_all: сохранить на диск изменённые файлы (%1); пропущено вкладок без имени: %2</translation>
    </message>
    <message>
        <source>%1 in &apos;%2&apos;: %1 the last %3 edit(s)</source>
        <extracomment>%1 is the verb name undo or redo (kept in English), %2 the tab, %3 a count.</extracomment>
        <translation type="vanished">%1 в «%2»: %1 — последние правки (%3)</translation>
    </message>
    <message>
        <location line="+125"/>
        <source>transform_lines in &apos;%1&apos;: %2 on the selection</source>
        <extracomment>%2 is a line operation name (kept in English).</extracomment>
        <translation>transform_lines в «%1»: %2 для выделенного</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>transform_lines in &apos;%1&apos;: %2 on the whole document</source>
        <translation>transform_lines в «%1»: %2 для всего документа</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>convert_case in &apos;%1&apos;: %2 case on the selection</source>
        <extracomment>%2 is a case mode name: upper, lower, proper, sentence or invert (kept in English).</extracomment>
        <translation>convert_case в «%1»: регистр %2 для выделенного</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>convert_case in &apos;%1&apos;: %2 case on the whole document</source>
        <translation>convert_case в «%1»: регистр %2 для всего документа</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>comment_lines in &apos;%1&apos;: %2 %3 comments on lines %4-%5</source>
        <extracomment>%2 is toggle, comment or uncomment; %3 is line or block (both kept in English).</extracomment>
        <translation>comment_lines в «%1»: %2 — комментарии %3, строки %4-%5</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>line_edit in &apos;%1&apos;: %2 line %3</source>
        <extracomment>%2 is duplicate, delete, move_up or move_down (kept in English).</extracomment>
        <translation>line_edit в «%1»: %2 — строка %3</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>set_eol in &apos;%1&apos;: line endings to %2, converting every existing line ending</source>
        <extracomment>%2 is CRLF, LF or CR.</extracomment>
        <translation>set_eol в «%1»: концы строк %2 с преобразованием всех существующих</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>set_eol in &apos;%1&apos;: line endings to %2, for new lines only</source>
        <translation>set_eol в «%1»: концы строк %2 только для новых строк</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>set_encoding in &apos;%1&apos;: save as %2 from now on (the text is unchanged; the tab becomes modified)</source>
        <translation>set_encoding в «%1»: впредь сохранять в %2 (текст не меняется; вкладка помечается как изменённая)</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>set_encoding in &apos;%1&apos;: RELOAD from disk decoded as %2 (UNSAVED CHANGES WILL BE LOST)</source>
        <translation>set_encoding в «%1»: ПЕРЕЗАГРУЗИТЬ с диска в кодировке %2 (НЕСОХРАНЁННЫЕ ИЗМЕНЕНИЯ БУДУТ ПОТЕРЯНЫ)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>set_encoding in &apos;%1&apos;: RELOAD from disk decoded as %2</source>
        <translation>set_encoding в «%1»: ПЕРЕЗАГРУЗИТЬ с диска в кодировке %2</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>reload_tab: reload &apos;%1&apos; from disk (UNSAVED CHANGES WILL BE LOST)</source>
        <translation>reload_tab: перезагрузить «%1» с диска (НЕСОХРАНЁННЫЕ ИЗМЕНЕНИЯ БУДУТ ПОТЕРЯНЫ)</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>rename_file: rename %1 to &apos;%2&apos; in the same folder (its unsaved changes are saved first)</source>
        <translation>rename_file: переименовать %1 в «%2» в той же папке (несохранённые изменения сначала будут сохранены)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>rename_file: rename %1 to &apos;%2&apos; in the same folder</source>
        <translation>rename_file: переименовать %1 в «%2» в той же папке</translation>
    </message>
    <message>
        <location line="+321"/>
        <source>regex</source>
        <extracomment>Search-mode flag on an approval card, listed with commas before &quot;match&quot;.</extracomment>
        <translation>рег. выражение</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>literal</source>
        <translation>буквально</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>case-sensitive</source>
        <translation>с учётом регистра</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>case-insensitive</source>
        <translation>без учёта регистра</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>whole word</source>
        <translation>слово целиком</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>replace every %1 match of &apos;%2&apos; with &apos;%3&apos;</source>
        <extracomment>%1 is a comma-separated list of search flags (regex, case-sensitive, ...).</extracomment>
        <translation>заменить каждое совпадение (%1) «%2» на «%3»</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>replace the first %1 match of &apos;%2&apos; with &apos;%3&apos;</source>
        <translation>заменить первое совпадение (%1) «%2» на «%3»</translation>
    </message>
    <message>
        <source>apply_edit in %1 open tab(s): %2 (%3 match(es) in total)</source>
        <translation type="vanished">apply_edit в открытых вкладках (%1): %2 (всего совпадений: %3)</translation>
    </message>
    <message>
        <source>apply_edit in &apos;%1&apos;: %2 (%3 match(es))</source>
        <translation type="vanished">apply_edit в «%1»: %2 (совпадений: %3)</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>(nothing: each match is deleted)</source>
        <translation>(ничего: каждое совпадение удаляется)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>

Matches per tab:
</source>
        <translation>

Совпадения по вкладкам:
</translation>
    </message>
    <message>
        <location line="+203"/>
        <source>AI tool (MCP) requests: %1</source>
        <extracomment>Approval card heading; %1 describes the requested change.</extracomment>
        <translation>Запрос ИИ-инструмента (MCP): %1</translation>
    </message>
    <message>
        <location line="+50"/>
        <source>Approve</source>
        <translation>Одобрить</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Deny</source>
        <translation>Отклонить</translation>
    </message>
    <message>
        <location line="+49"/>
        <source>Auto-deny in %1:%2</source>
        <translation>Автоотклонение через %1:%2</translation>
    </message>
    <message>
        <source>git add in %1: stage %2 file(s)</source>
        <translation type="vanished">git add в %1: индексировать файлы (%2)</translation>
    </message>
    <message>
        <source>git reset in %1: unstage %2 file(s) (the working copy is kept)</source>
        <translation type="vanished">git reset в %1: отменить индексирование файлов (%2); рабочая копия сохраняется</translation>
    </message>
    <message>
        <source>git checkout -- in %1: discard the uncommitted changes in %2 file(s)</source>
        <translation type="vanished">git checkout -- в %1: отбросить незафиксированные изменения в файлах (%2)</translation>
    </message>
    <message>
        <source>Data loss: the working-tree changes in these files are thrown away and cannot be recovered. Each file goes back to its staged (or last committed) content; staged changes are kept and untracked files are never touched.</source>
        <translation type="vanished">Потеря данных: изменения рабочей копии в этих файлах отбрасываются без возможности восстановления. Каждый файл возвращается к индексированному (или последнему зафиксированному) содержимому; индексированные изменения сохраняются, а неотслеживаемые файлы не затрагиваются.</translation>
    </message>
    <message>
        <location filename="../src/mcp_bridge_git.cpp" line="+381"/>
        <source>Staged files on the credential deny-list: %1</source>
        <translation>Индексированные файлы из запретного списка учётных данных: %1</translation>
    </message>
    <message>
        <source>git commit on branch &apos;%1&apos; in %2: %3 staged file(s); hooks run</source>
        <translation type="vanished">git commit в ветке «%1» в %2: индексированных файлов: %3; выполняются хуки</translation>
    </message>
    <message numerus="yes">
        <location line="-77"/>
        <source>discard the uncommitted changes (staged and unstaged) in %n file(s) in %1</source>
        <translation>
            <numerusform>отбросить незафиксированные изменения (индексированные и неиндексированные) в %n файле в %1</numerusform>
            <numerusform>отбросить незафиксированные изменения (индексированные и неиндексированные) в %n файлах в %1</numerusform>
            <numerusform>отбросить незафиксированные изменения (индексированные и неиндексированные) в %n файлах в %1</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>and delete %n untracked file(s)</source>
        <translation>
            <numerusform>и удалить %n неотслеживаемый файл</numerusform>
            <numerusform>и удалить %n неотслеживаемых файла</numerusform>
            <numerusform>и удалить %n неотслеживаемых файлов</numerusform>
        </translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Deleted:</source>
        <translation>Удаляются:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Data loss risk: the uncommitted changes in these files are thrown away (staged ones too). A safety copy is kept, so Undo in Tahni (or git_undo) can bring them back.</source>
        <translation>Риск потери данных: незафиксированные изменения в этих файлах отбрасываются (в том числе индексированные). Сохраняется страховочная копия, поэтому «Отменить» в Tahni (или git_undo) может их вернуть.</translation>
    </message>
    <message numerus="yes">
        <location line="+70"/>
        <source>git commit --amend on branch &apos;%1&apos; in %2: replace the last commit (%n staged file(s) added); hooks run</source>
        <translation>
            <numerusform>git commit --amend в ветке «%1» в %2: заменить последний коммит (добавляется %n индексированный файл); выполняются хуки</numerusform>
            <numerusform>git commit --amend в ветке «%1» в %2: заменить последний коммит (добавляются %n индексированных файла); выполняются хуки</numerusform>
            <numerusform>git commit --amend в ветке «%1» в %2: заменить последний коммит (добавляется %n индексированных файлов); выполняются хуки</numerusform>
        </translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Message:
%1

Staged files:
%2</source>
        <translation>Сообщение:
%1

Индексированные файлы:
%2</translation>
    </message>
    <message>
        <location line="+65"/>
        <source>create branch &apos;%1&apos; at the current commit of &apos;%2&apos; in %3 and switch to it</source>
        <translation>создать ветку «%1» на текущем коммите «%2» в %3 и переключиться на неё</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>create branch &apos;%1&apos; at the current commit of &apos;%2&apos; in %3</source>
        <translation>создать ветку «%1» на текущем коммите «%2» в %3</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>create branch &apos;%1&apos; at &apos;%2&apos; in %3 and switch to it</source>
        <translation>создать ветку «%1» на «%2» в %3 и переключиться на неё</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>create branch &apos;%1&apos; at &apos;%2&apos; in %3</source>
        <translation>создать ветку «%1» на «%2» в %3</translation>
    </message>
    <message>
        <location line="+66"/>
        <source>switch branch in %1: &apos;%2&apos; -&gt; &apos;%3&apos; (git refuses if it would overwrite local changes; open files reload from disk)</source>
        <translation>переключить ветку в %1: «%2» -&gt; «%3» (git откажет, если это перезапишет локальные изменения; открытые файлы перезагрузятся с диска)</translation>
    </message>
    <message numerus="yes">
        <location line="+79"/>
        <source>git stash push in %1: set aside the changes in %n tracked file(s) (untracked files stay)</source>
        <translation>
            <numerusform>git stash push в %1: спрятать изменения в %n отслеживаемом файле (неотслеживаемые файлы остаются)</numerusform>
            <numerusform>git stash push в %1: спрятать изменения в %n отслеживаемых файлах (неотслеживаемые файлы остаются)</numerusform>
            <numerusform>git stash push в %1: спрятать изменения в %n отслеживаемых файлах (неотслеживаемые файлы остаются)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+33"/>
        <source>git stash drop in %1: delete stash@{%2} (&apos;%3&apos;)</source>
        <translation>git stash drop в %1: удалить stash@{%2} («%3»)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>A copy is kept, so Undo in Tahni (or git_undo) can bring the stash back.</source>
        <translation>Копия сохраняется, поэтому «Отменить» в Tahni (или git_undo) может вернуть спрятанные изменения.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>git stash %1 in %2: re-apply stash@{%3} (&apos;%4&apos;) and drop it if it applies cleanly</source>
        <extracomment>%1 is the git stash action, pop or apply (kept in English).</extracomment>
        <translation>git stash %1 в %2: повторно применить stash@{%3} («%4») и удалить его, если он применится чисто</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>git stash %1 in %2: re-apply stash@{%3} (&apos;%4&apos;) and keep it</source>
        <translation>git stash %1 в %2: повторно применить stash@{%3} («%4») и сохранить его</translation>
    </message>
    <message numerus="yes">
        <location line="+39"/>
        <source>git fetch --all --prune in %1: download what is new from %n remote(s) (network; your files and branches do not change)</source>
        <translation>
            <numerusform>git fetch --all --prune в %1: скачать новое с %n удалённого репозитория (сеть; ваши файлы и ветки не меняются)</numerusform>
            <numerusform>git fetch --all --prune в %1: скачать новое с %n удалённых репозиториев (сеть; ваши файлы и ветки не меняются)</numerusform>
            <numerusform>git fetch --all --prune в %1: скачать новое с %n удалённых репозиториев (сеть; ваши файлы и ветки не меняются)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+372"/>
        <source>undo in %1: %2</source>
        <translation>отмена в %1: %2</translation>
    </message>
    <message numerus="yes">
        <location line="+390"/>
        <source>rewrite history of &apos;%1&apos; in %2: the newest %n commit(s) become %3</source>
        <translation>
            <numerusform>переписать историю «%1» в %2: %n последний коммит станет %3</numerusform>
            <numerusform>переписать историю «%1» в %2: %n последних коммита станут %3</numerusform>
            <numerusform>переписать историю «%1» в %2: %n последних коммитов станут %3</numerusform>
        </translation>
    </message>
    <message>
        <source>Commit ids change. A backup is kept, so Undo in the Git tool (or git_undo) puts the history back.</source>
        <translation type="vanished">ID коммитов изменятся. Сохраняется резервная копия, поэтому «Отменить» в инструменте Git (или git_undo) вернёт историю.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Commit ids change. A backup is kept, so Undo in Tahni (or git_undo) puts the history back.</source>
        <translation>ID коммитов изменятся. Сохраняется резервная копия, поэтому «Отменить» в Tahni (или git_undo) вернёт историю.</translation>
    </message>
    <message numerus="yes">
        <location line="+4"/>
        <source>%n of these commits are already on the server.</source>
        <translation>
            <numerusform>%n из этих коммитов уже на сервере.</numerusform>
            <numerusform>%n из этих коммитов уже на сервере.</numerusform>
            <numerusform>%n из этих коммитов уже на сервере.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+36"/>
        <source>git merge --no-ff &apos;%1&apos; into &apos;%2&apos; in %3 (always makes a merge commit; stops on conflicts)</source>
        <translation>git merge --no-ff «%1» в «%2» в %3 (всегда создаёт коммит слияния; останавливается при конфликтах)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>git merge &apos;%1&apos; into &apos;%2&apos; in %3 (stops on conflicts)</source>
        <translation>git merge «%1» в «%2» в %3 (останавливается при конфликтах)</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>git revert %1 in %2: add a new commit on &apos;%3&apos; that undoes it (stops on conflicts)</source>
        <translation>git revert %1 в %2: добавить в «%3» новый коммит, который его отменяет (останавливается при конфликтах)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>git cherry-pick %1 in %2: copy it onto &apos;%3&apos; as a new commit (stops on conflicts)</source>
        <translation>git cherry-pick %1 в %2: скопировать его в «%3» как новый коммит (останавливается при конфликтах)</translation>
    </message>
    <message numerus="yes">
        <location line="+70"/>
        <source>mark %n file(s) as resolved in %1 (git add)</source>
        <translation>
            <numerusform>отметить %n файл как решённый в %1 (git add)</numerusform>
            <numerusform>отметить %n файла как решённые в %1 (git add)</numerusform>
            <numerusform>отметить %n файлов как решённые в %1 (git add)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+16"/>
        <source>resolve %n conflicted file(s) in %1 by keeping our side (the current branch)</source>
        <translation>
            <numerusform>разрешить конфликты в %n файле в %1, оставив нашу сторону (текущая ветка)</numerusform>
            <numerusform>разрешить конфликты в %n файлах в %1, оставив нашу сторону (текущая ветка)</numerusform>
            <numerusform>разрешить конфликты в %n файлах в %1, оставив нашу сторону (текущая ветка)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>resolve %n conflicted file(s) in %1 by keeping their side (the incoming change)</source>
        <translation>
            <numerusform>разрешить конфликты в %n файле в %1, оставив их сторону (входящее изменение)</numerusform>
            <numerusform>разрешить конфликты в %n файлах в %1, оставив их сторону (входящее изменение)</numerusform>
            <numerusform>разрешить конфликты в %n файлах в %1, оставив их сторону (входящее изменение)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The other side&apos;s changes in these files are dropped. Undo in Tahni (or git_undo) brings them back.</source>
        <translation>Изменения другой стороны в этих файлах отбрасываются. «Отменить» в Tahni (или git_undo) вернёт их.</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>continue the %1 in progress in %2</source>
        <translation>продолжить текущую операцию (%1) в %2</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>abort the %1 in progress in %2 and go back to how things were before it started</source>
        <translation>прервать текущую операцию (%1) в %2 и вернуть всё как было до её начала</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Changes made while resolving are thrown away. A safety copy of your files is kept.</source>
        <translation>Изменения, сделанные при разрешении, отбрасываются. Сохраняется страховочная копия ваших файлов.</translation>
    </message>
    <message>
        <location line="+53"/>
        <source>create tag &apos;%1&apos; at %2 in %3</source>
        <translation>создать тег «%1» на %2 в %3</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>create annotated tag &apos;%1&apos; at %2 in %3</source>
        <translation>создать аннотированный тег «%1» на %2 в %3</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>delete tag &apos;%1&apos; in %2 (only here, not on the server)</source>
        <translation>удалить тег «%1» в %2 (только здесь, не на сервере)</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>git push %1 tag &apos;%2&apos; from %3 (network)</source>
        <translation>git push %1 тег «%2» из %3 (сеть)</translation>
    </message>
    <message>
        <location line="+91"/>
        <source>check that %1 answers (git ls-remote; network; nothing changes)</source>
        <translation>проверить, что %1 отвечает (git ls-remote; сеть; ничего не меняется)</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>git remote add &apos;%1&apos; %2 in %3</source>
        <translation>git remote add «%1» %2 в %3</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>point remote &apos;%1&apos; at %2 in %3</source>
        <translation>направить удалённый репозиторий «%1» на %2 в %3</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>rename remote &apos;%1&apos; to &apos;%2&apos; in %3</source>
        <translation>переименовать удалённый репозиторий «%1» в «%2» в %3</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>remove remote &apos;%1&apos; from %2</source>
        <translation>удалить удалённый репозиторий «%1» из %2</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Its remote-tracking branches go too. Undo in Tahni (or git_undo) adds it back.</source>
        <translation>Его ветки отслеживания тоже удаляются. «Отменить» в Tahni (или git_undo) добавит его обратно.</translation>
    </message>
    <message>
        <location line="+82"/>
        <source>create local branch &apos;%1&apos; tracking &apos;%2&apos; in %3 and switch to it</source>
        <translation>создать локальную ветку «%1», отслеживающую «%2», в %3 и переключиться на неё</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>create local branch &apos;%1&apos; tracking &apos;%2&apos; in %3</source>
        <translation>создать локальную ветку «%1», отслеживающую «%2», в %3</translation>
    </message>
    <message>
        <location line="+40"/>
        <source>git push -u %1 %2 in %3: publish &apos;%2&apos; and link it (network; never forced)</source>
        <translation>git push -u %1 %2 в %3: опубликовать «%2» и связать её (сеть; никогда не принудительно)</translation>
    </message>
    <message>
        <location line="+53"/>
        <source>delete branch &apos;%1&apos; on the server &apos;%2&apos; (from %3; network)</source>
        <translation>удалить ветку «%1» на сервере «%2» (из %3; сеть)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Notepatra has no copy of this branch, so it cannot be restored afterwards.</source>
        <translation>У Notepatra нет копии этой ветки, поэтому потом её нельзя будет восстановить.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>It goes for everyone using the server. Undo in Tahni (or git_undo) can upload it again.</source>
        <translation>Она пропадёт для всех, кто пользуется сервером. «Отменить» в Tahni (или git_undo) может отправить её снова.</translation>
    </message>
    <message>
        <location line="+65"/>
        <source>rename branch &apos;%1&apos; to &apos;%2&apos; in %3</source>
        <translation>переименовать ветку «%1» в «%2» в %3</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>delete branch &apos;%1&apos; in %2, even if it has commits no other branch has (it was at %3)</source>
        <translation>удалить ветку «%1» в %2, даже если в ней есть коммиты, которых нет ни в одной другой ветке (она была на %3)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>delete branch &apos;%1&apos; in %2 (it was at %3)</source>
        <translation>удалить ветку «%1» в %2 (она была на %3)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Its last commit is kept, so Undo in Tahni (or git_undo) can bring the branch back.</source>
        <translation>Её последний коммит сохраняется, поэтому «Отменить» в Tahni (или git_undo) может вернуть ветку.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>link branch &apos;%1&apos; to &apos;%2&apos; in %3 (pull and push use it)</source>
        <translation>связать ветку «%1» с «%2» в %3 (её используют pull и push)</translation>
    </message>
    <message>
        <location line="+94"/>
        <source>git reset --%1 in %2: move &apos;%3&apos; to %4</source>
        <translation>git reset --%1 в %2: переместить «%3» на %4</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Commits that leave the branch:</source>
        <translation>Коммиты, которые уйдут из ветки:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Uncommitted changes thrown away:</source>
        <translation>Отбрасываемые незафиксированные изменения:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Data loss risk: uncommitted changes in tracked files are thrown away. A safety copy is kept, so Undo in Tahni (or git_undo) can bring them back.</source>
        <translation>Риск потери данных: незафиксированные изменения в отслеживаемых файлах отбрасываются. Сохраняется страховочная копия, поэтому «Отменить» в Tahni (или git_undo) может их вернуть.</translation>
    </message>
    <message>
        <location line="+45"/>
        <source>set your git name and email for every repository (global) to %1 &lt;%2&gt;</source>
        <translation>задать имя и email git для всех репозиториев (глобально): %1 &lt;%2&gt;</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>set your git name and email for %3 to %1 &lt;%2&gt;</source>
        <translation>задать имя и email git для %3: %1 &lt;%2&gt;</translation>
    </message>
    <message>
        <location line="+94"/>
        <source>git clone %1 into %2 (network)</source>
        <translation>git clone %1 в %2 (сеть)</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>git init in %1: start keeping versions of this folder</source>
        <translation>git init в %1: начать хранить версии этой папки</translation>
    </message>
    <message>
        <source>git stash push -u in %1: set aside the changes in %2 file(s), untracked ones included</source>
        <translation type="vanished">git stash push -u в %1: спрятать изменения в файлах (%2), включая неотслеживаемые</translation>
    </message>
    <message>
        <source>git stash push -u in %1: set aside the changes in %2 file(s), untracked ones included (&apos;%3&apos;)</source>
        <extracomment>%3 is the stash message the client supplied.</extracomment>
        <translation type="vanished">git stash push -u в %1: спрятать изменения в файлах (%2), включая неотслеживаемые («%3»)</translation>
    </message>
    <message>
        <location line="-1846"/>
        <source>git stash %1 in %2: re-apply the latest stash (stash@{0}) and drop it if it applies cleanly</source>
        <extracomment>%1 is the git stash action, pop or apply (kept in English).</extracomment>
        <translation>git stash %1 в %2: повторно применить последние спрятанные изменения (stash@{0}) и удалить их, если они применятся без конфликтов</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>git stash %1 in %2: re-apply the latest stash (stash@{0}) and keep it</source>
        <translation>git stash %1 в %2: повторно применить последние спрятанные изменения (stash@{0}) и сохранить их</translation>
    </message>
    <message>
        <location line="-37"/>
        <location line="+1160"/>
        <source>Message:
</source>
        <translation>Сообщение:
</translation>
    </message>
    <message>
        <source>git fetch from remote &apos;%1&apos; in %2 (network)</source>
        <translation type="vanished">git fetch из удалённого репозитория «%1» в %2 (сеть)</translation>
    </message>
    <message>
        <location line="-1005"/>
        <source>git pull --ff-only: fast-forward &apos;%1&apos; to &apos;%2&apos; in %3 (network; refused if the branches diverged)</source>
        <translation>git pull --ff-only: перемотать «%1» до «%2» в %3 (сеть; отказ, если ветки разошлись)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>git pull: merge &apos;%2&apos; into &apos;%1&apos; in %3 (network; may create a merge commit or stop on conflicts)</source>
        <translation>git pull: слить «%2» в «%1» в %3 (сеть; может создать коммит слияния или остановиться при конфликтах)</translation>
    </message>
    <message>
        <location line="+89"/>
        <source>git push -u: send &apos;%1&apos; to &apos;%2&apos; in %3 and link them (network; never forced)</source>
        <translation>git push -u: отправить «%1» в «%2» в %3 и связать их (сеть; никогда не принудительно)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>git push: send &apos;%1&apos; to &apos;%2&apos; in %3 (network; never forced)</source>
        <translation>git push: отправить «%1» в «%2» в %3 (сеть; без принудительной отправки)</translation>
    </message>
    <message>
        <location filename="../src/mcp_bridge.cpp" line="+243"/>
        <source>stage hunk %1 of %2 (%3) into the git index</source>
        <translation>добавить фрагмент %1 файла %2 (%3) в индекс git</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>revert hunk %1 of %2 (%3) in the working copy</source>
        <translation>откатить фрагмент %1 файла %2 (%3) в рабочей копии</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Data loss: the lines this hunk added or changed are removed from the file and cannot be recovered.</source>
        <translation>Потеря данных: строки, добавленные или изменённые этим фрагментом, удаляются из файла без возможности восстановления.</translation>
    </message>
    <message>
        <location line="+60"/>
        <source>resolve conflict %1 in %2 (lines %3-%4) taking both sides (ours, then theirs), then save the file</source>
        <translation>разрешить конфликт %1 в %2 (строки %3-%4), взяв обе стороны (наши, затем их), и сохранить файл</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>resolve conflict %1 in %2 (lines %3-%4) taking %5, then save the file</source>
        <extracomment>%5 is ours or theirs (kept in English).</extracomment>
        <translation>разрешить конфликт %1 в %2 (строки %3-%4), взяв %5, и сохранить файл</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>(the region becomes empty)</source>
        <translation>(область станет пустой)</translation>
    </message>
    <message>
        <location line="+74"/>
        <source>unknown</source>
        <extracomment>Shown on an approval card when a reminder&apos;s due time is unknown.</extracomment>
        <translation>неизвестно</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>delete the reminder on note &apos;%1&apos; (due %2)</source>
        <translation>удалить напоминание заметки «%1» (срок: %2)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>dismiss the reminder on note &apos;%1&apos; (due %2); it will not fire again</source>
        <translation>закрыть напоминание заметки «%1» (срок: %2); оно больше не сработает</translation>
    </message>
    <message>
        <source>snooze the reminder on note &apos;%1&apos; for %2 minute(s), until %3</source>
        <translation type="vanished">отложить напоминание заметки «%1» на %2 мин, до %3</translation>
    </message>
    <message numerus="yes">
        <location line="-1244"/>
        <source>save_all: save %n modified file(s) to disk</source>
        <translation>
            <numerusform>save_all: сохранить на диск %n изменённый файл</numerusform>
            <numerusform>save_all: сохранить на диск %n изменённых файла</numerusform>
            <numerusform>save_all: сохранить на диск %n изменённых файлов</numerusform>
        </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>save_all: save %1 to disk (%2 skipped)</source>
        <extracomment>%1 = &quot;N modified file(s)&quot;, %2 = &quot;N untitled tab(s)&quot;.</extracomment>
        <translation>save_all: сохранить на диск %1 (пропущено: %2)</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n modified file(s)</source>
        <translation>
            <numerusform>%n изменённый файл</numerusform>
            <numerusform>%n изменённых файла</numerusform>
            <numerusform>%n изменённых файлов</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n untitled tab(s)</source>
        <translation>
            <numerusform>%n вкладка без имени</numerusform>
            <numerusform>%n вкладки без имени</numerusform>
            <numerusform>%n вкладок без имени</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+47"/>
        <source>%1 in &apos;%2&apos;: %1 the last %n edit(s)</source>
        <extracomment>%1 is the verb name undo or redo (kept in English), %2 the tab, %n the number of edits.</extracomment>
        <translation>
            <numerusform>%1 в «%2»: %1 — %n последняя правка</numerusform>
            <numerusform>%1 в «%2»: %1 — %n последние правки</numerusform>
            <numerusform>%1 в «%2»: %1 — %n последних правок</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>apply_edit in %1 open tab(s): %2 (%n match(es) in total)</source>
        <extracomment>%1 = number of open tabs, %2 = the edit; %n = matches in total.</extracomment>
        <translation type="vanished">
            <numerusform>apply_edit в открытых вкладках (%1): %2 (всего %n совпадение)</numerusform>
            <numerusform>apply_edit в открытых вкладках (%1): %2 (всего %n совпадения)</numerusform>
            <numerusform>apply_edit в открытых вкладках (%1): %2 (всего %n совпадений)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+467"/>
        <source>apply_edit in %1: %2 (%n match(es) in total)</source>
        <extracomment>%1 = &quot;N open tab(s)&quot;, %2 = the edit; %n = matches in total.</extracomment>
        <translation>
            <numerusform>apply_edit в %1: %2 (всего %n совпадение)</numerusform>
            <numerusform>apply_edit в %1: %2 (всего %n совпадения)</numerusform>
            <numerusform>apply_edit в %1: %2 (всего %n совпадений)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n open tab(s)</source>
        <translation>
            <numerusform>%n открытой вкладке</numerusform>
            <numerusform>%n открытых вкладках</numerusform>
            <numerusform>%n открытых вкладках</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+4"/>
        <source>apply_edit in &apos;%1&apos;: %2 (%n match(es))</source>
        <translation>
            <numerusform>apply_edit в «%1»: %2 (%n совпадение)</numerusform>
            <numerusform>apply_edit в «%1»: %2 (%n совпадения)</numerusform>
            <numerusform>apply_edit в «%1»: %2 (%n совпадений)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location filename="../src/mcp_bridge_git.cpp" line="-676"/>
        <source>git add in %1: stage %n file(s)</source>
        <translation>
            <numerusform>git add в %1: индексировать %n файл</numerusform>
            <numerusform>git add в %1: индексировать %n файла</numerusform>
            <numerusform>git add в %1: индексировать %n файлов</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+34"/>
        <source>git reset in %1: unstage %n file(s) (the working copy is kept)</source>
        <translation>
            <numerusform>git reset в %1: отменить индексирование %n файла (рабочая копия сохраняется)</numerusform>
            <numerusform>git reset в %1: отменить индексирование %n файлов (рабочая копия сохраняется)</numerusform>
            <numerusform>git reset в %1: отменить индексирование %n файлов (рабочая копия сохраняется)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>git checkout -- in %1: discard the uncommitted changes in %n file(s)</source>
        <translation type="vanished">
            <numerusform>git checkout -- в %1: отбросить незафиксированные изменения в %n файле</numerusform>
            <numerusform>git checkout -- в %1: отбросить незафиксированные изменения в %n файлах</numerusform>
            <numerusform>git checkout -- в %1: отбросить незафиксированные изменения в %n файлах</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+163"/>
        <source>git commit on branch &apos;%1&apos; in %2: %n staged file(s); hooks run</source>
        <translation>
            <numerusform>git commit в ветке «%1» в %2: %n индексированный файл; выполняются хуки</numerusform>
            <numerusform>git commit в ветке «%1» в %2: %n индексированных файла; выполняются хуки</numerusform>
            <numerusform>git commit в ветке «%1» в %2: %n индексированных файлов; выполняются хуки</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+149"/>
        <source>switch branch in %1: &apos;%2&apos; -&gt; &apos;%3&apos;, throwing away the uncommitted changes in %n file(s) (open files reload from disk)</source>
        <translation>
            <numerusform>переключить ветку в %1: «%2» -&gt; «%3», отбросив незафиксированные изменения в %n файле (открытые файлы перезагружаются с диска)</numerusform>
            <numerusform>переключить ветку в %1: «%2» -&gt; «%3», отбросив незафиксированные изменения в %n файлах (открытые файлы перезагружаются с диска)</numerusform>
            <numerusform>переключить ветку в %1: «%2» -&gt; «%3», отбросив незафиксированные изменения в %n файлах (открытые файлы перезагружаются с диска)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Data loss risk: uncommitted changes are thrown away. A safety copy is kept, so Undo in Tahni (or git_undo) can bring them back.</source>
        <translation>Риск потери данных: незафиксированные изменения отбрасываются. Сохраняется страховочная копия, поэтому «Отменить» в Tahni (или git_undo) может их вернуть.</translation>
    </message>
    <message numerus="yes">
        <location line="+57"/>
        <source>git stash push -u in %1: set aside the changes in %n file(s), untracked ones included</source>
        <translation>
            <numerusform>git stash push -u в %1: спрятать изменения в %n файле, включая неотслеживаемые</numerusform>
            <numerusform>git stash push -u в %1: спрятать изменения в %n файлах, включая неотслеживаемые</numerusform>
            <numerusform>git stash push -u в %1: спрятать изменения в %n файлах, включая неотслеживаемые</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+5"/>
        <source>git stash push -u in %1: set aside the changes in %n file(s), untracked ones included (&apos;%2&apos;)</source>
        <translation>
            <numerusform>git stash push -u в %1: спрятать изменения в %n файле, включая неотслеживаемые («%2»)</numerusform>
            <numerusform>git stash push -u в %1: спрятать изменения в %n файлах, включая неотслеживаемые («%2»)</numerusform>
            <numerusform>git stash push -u в %1: спрятать изменения в %n файлах, включая неотслеживаемые («%2»)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location filename="../src/mcp_bridge.cpp" line="+725"/>
        <source>snooze the reminder on note &apos;%1&apos; for %n minute(s), until %2</source>
        <translation>
            <numerusform>отложить напоминание заметки «%1» на %n минуту, до %2</numerusform>
            <numerusform>отложить напоминание заметки «%1» на %n минуты, до %2</numerusform>
            <numerusform>отложить напоминание заметки «%1» на %n минут, до %2</numerusform>
        </translation>
    </message>
    <message>
        <location line="+47"/>
        <source>rename note &apos;%1&apos; to &apos;%2&apos; (the file is renamed to match)</source>
        <translation>переименовать заметку «%1» в «%2» (файл переименовывается соответственно)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>move note &apos;%1&apos; to the Noter Trash (restore_note brings it back)</source>
        <translation>переместить заметку «%1» в корзину Noter (restore_note вернёт её)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>restore note &apos;%1&apos; from the Noter Trash to the Inbox</source>
        <translation>восстановить заметку «%1» из корзины Noter во «Входящие»</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>This cannot be undone: the note and its backup copies are deleted from disk.</source>
        <translation>Это нельзя отменить: заметка и её резервные копии удаляются с диска.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>permanently delete note &apos;%1&apos; from the Noter Trash</source>
        <translation>безвозвратно удалить заметку «%1» из корзины Noter</translation>
    </message>
    <message>
        <location line="+53"/>
        <source>export note &apos;%1&apos; as %2 to %3 (images go to a .assets folder next to it)</source>
        <translation>экспортировать заметку «%1» как %2 в %3 (изображения — в папку .assets рядом с ней)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>export note &apos;%1&apos; as %2 to %3</source>
        <translation>экспортировать заметку «%1» как %2 в %3</translation>
    </message>
    <message>
        <location line="+243"/>
        <source>change preference %1: %2 -&gt; %3 (applied to every open editor and saved)</source>
        <extracomment>%1 is a preference key (kept in English); %2 and %3 the old and new values.</extracomment>
        <translation>изменить параметр %1: %2 -&gt; %3 (применяется ко всем открытым редакторам и сохраняется)</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>set the workspace folder to %1 (was: %2). Read tools such as search_project and the git tools then see the files under it.</source>
        <translation>сделать папкой рабочей области %1 (было: %2). Инструменты чтения, например search_project и инструменты git, будут видеть файлы в ней.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>none</source>
        <comment>no previous workspace folder</comment>
        <translation>нет</translation>
    </message>
    <message>
        <location line="+48"/>
        <source>driver %1, database %2</source>
        <extracomment>Approval card: a saved database connection. %1 is a Qt SQL driver name.</extracomment>
        <translation>драйвер %1, база данных %2</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>driver %1, database %2, host %3</source>
        <extracomment>Approval card: a saved database connection. %3 is host or host:port.</extracomment>
        <translation>драйвер %1, база данных %2, хост %3</translation>
    </message>
    <message>
        <location line="+93"/>
        <source>This changes data in the database. Notepatra cannot undo it.</source>
        <translation>Это изменяет данные в базе данных. Notepatra не может это отменить.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>run SQL on connection &apos;%1&apos; (%2): 1 statement</source>
        <translation>выполнить SQL в подключении «%1» (%2): 1 инструкция</translation>
    </message>
    <message>
        <location line="+48"/>
        <source>delete the saved database connection &apos;%1&apos; (%2). The database itself is not touched.</source>
        <translation>удалить сохранённое подключение к базе данных «%1» (%2). Сама база данных не затрагивается.</translation>
    </message>
    <message>
        <location line="+110"/>
        <source>The saved password and connection options are cleared because the server or account changes; the user re-enters them in Manage Connections.</source>
        <translation>Сохранённый пароль и параметры подключения очищаются, так как меняется сервер или учётная запись; пользователь вводит их заново в окне «Управление подключениями».</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>add the database connection &apos;%1&apos; (no password is stored; the user enters it in Manage Connections)</source>
        <translation>добавить подключение к базе данных «%1» (пароль не сохраняется; пользователь вводит его в окне «Управление подключениями»)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>update the database connection &apos;%1&apos;</source>
        <translation>изменить подключение к базе данных «%1»</translation>
    </message>
    <message>
        <location line="+10"/>
        <location line="+4"/>
        <source>loopback: this machine</source>
        <translation>петлевой адрес: этот компьютер</translation>
    </message>
    <message>
        <location line="-1"/>
        <source>resolved by DNS when sent</source>
        <translation>определяется через DNS при отправке</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>link-local network address</source>
        <translation>локальный адрес канала (link-local)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>private network address</source>
        <translation>адрес частной сети</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>public address</source>
        <translation>публичный адрес</translation>
    </message>
    <message>
        <location line="+150"/>
        <source>send HTTP %1 to %2://%3%4%5</source>
        <extracomment>%1 is the HTTP method; %2://%3%4%5 together form the URL (scheme, host, :port, path).</extracomment>
        <translation>отправить HTTP %1 на %2://%3%4%5</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Host: %1 (%2)</source>
        <extracomment>%2 says what kind of address the host is (loopback, private network, ...).</extracomment>
        <translation>Хост: %1 (%2)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Query string: %1 characters (not shown)</source>
        <translation>Строка запроса: %1 симв. (не показана)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Headers: %1</source>
        <translation>Заголовки: %1</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>none</source>
        <comment>no HTTP headers</comment>
        <translation>нет</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Body: %1 bytes</source>
        <translation>Тело: %1 байт</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Variables from: the .http file only (no environment)</source>
        <translation>Переменные из: только файл .http (без окружения)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Variables from: environment &apos;%1&apos; and the .http file</source>
        <translation>Переменные из: окружение «%1» и файл .http</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Exactly this request is sent: variables were resolved for this card and are not resolved again. Redirects are not followed; 30 s timeout. The REST Client tab shows the response; its own request fields are left as they are.</source>
        <translation>Отправляется именно этот запрос: переменные подставлены для этой карточки и повторно не подставляются. Перенаправления не выполняются; тайм-аут 30 с. Ответ показывается на вкладке REST-клиента; её собственные поля запроса остаются без изменений.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>History keeps the request as written ({{variables}} unexpanded) with secrets as &lt;redacted&gt;: secret headers (Authorization, Cookie, any *key* header), URL user-info and token-like query values, and secret-named fields of a JSON or form body; any other body is kept only if it is under 4 KB of text.</source>
        <translation>В истории запрос сохраняется в исходном виде ({{variables}} не раскрываются), а секреты заменяются на &lt;redacted&gt;: секретные заголовки (Authorization, Cookie, любой заголовок с *key*), данные пользователя в URL и похожие на токены значения параметров запроса, а также поля тела JSON или формы с секретными именами; любое другое тело сохраняется, только если это текст меньше 4 КБ.</translation>
    </message>
    <message>
        <location line="+36"/>
        <source>clear the recent files list (%1 entries; the files themselves are not touched)</source>
        <translation>очистить список недавних файлов (записей: %1; сами файлы не затрагиваются)</translation>
    </message>
</context>
<context>
    <name>MergeHelperWidget</name>
    <message>
        <location filename="../src/merge_helper_widget.cpp" line="+122"/>
        <source>ours</source>
        <comment>git merge: our side of a conflict</comment>
        <translation>наши</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>theirs</source>
        <comment>git merge: their side of a conflict</comment>
        <translation>их</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Conflict %1/%2 — %3 ↔ %4 (line %5)</source>
        <translation>Конфликт %1/%2 — %3 ↔ %4 (строка %5)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Take ours</source>
        <translation>Взять наши</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Take theirs</source>
        <translation>Взять их</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Take both</source>
        <translation>Взять оба</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Jump →</source>
        <translation>Перейти →</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>▼ Conflict %1/%2  —  ours: %3   theirs: %4</source>
        <translation>▼ Конфликт %1/%2  —  наши: %3   их: %4</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>incoming</source>
        <translation>входящие</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Merge helper — no editor attached.</source>
        <translation>Помощник слияния — редактор не подключён.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>(unsaved buffer)</source>
        <translation>(несохранённый буфер)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✓ %1 — no remaining conflicts</source>
        <translation>✓ %1 — конфликтов не осталось</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Resolve conflicts in %1 — %2 remaining</source>
        <translation>Разрешение конфликтов в %1 — осталось: %2</translation>
    </message>
</context>
<context>
    <name>MermaidImport</name>
    <message>
        <location filename="../src/diagram/mermaid_import.cpp" line="+168"/>
        <source>Supported: Mermaid flowcharts, i.e. text that starts with &quot;flowchart&quot; or &quot;graph&quot; (TD, TB, BT, LR or RL).</source>
        <translation>Поддерживаются блок-схемы Mermaid, то есть текст, начинающийся с &quot;flowchart&quot; или &quot;graph&quot; (TD, TB, BT, LR или RL).</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>there is no Mermaid text to import</source>
        <translation>Нет текста Mermaid для импорта</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Mermaid &quot;%1&quot; diagrams cannot be imported. %2</source>
        <extracomment>%1 = a Mermaid diagram type (sequenceDiagram, ...), %2 = the &quot;Supported: ...&quot; sentence.</extracomment>
        <translation>Диаграммы Mermaid типа &quot;%1&quot; импортировать нельзя. %2</translation>
    </message>
    <message>
        <location line="+148"/>
        <source>the Mermaid flowchart has no nodes or edges to import</source>
        <translation>В блок-схеме Mermaid нет узлов или связей для импорта</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>found no Mermaid flowchart nodes or edges to import. %1</source>
        <extracomment>%1 = the &quot;Supported: ...&quot; sentence.</extracomment>
        <translation>Не найдено узлов или связей блок-схемы Mermaid для импорта. %1</translation>
    </message>
</context>
<context>
    <name>NotebookRender</name>
    <message>
        <location filename="../src/notebook_render.cpp" line="+185"/>
        <source>invalid notebook JSON: %1</source>
        <translation>недопустимый JSON блокнота: %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>invalid notebook JSON: top level is not an object</source>
        <translation>недопустимый JSON блокнота: верхний уровень не является объектом</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>unsupported nbformat %1 (only nbformat 4 is supported)</source>
        <translation>неподдерживаемый nbformat %1 (поддерживается только nbformat 4)</translation>
    </message>
    <message>
        <location line="+83"/>
        <source>(empty notebook)</source>
        <translation>(пустой блокнот)</translation>
    </message>
</context>
<context>
    <name>NotepatraFontPack::Installer</name>
    <message>
        <location filename="../src/fontpack.cpp" line="+229"/>
        <source>blocked by cloud-free policy — copy the font file into %1 manually</source>
        <translation>заблокировано политикой без облака — скопируйте файл шрифта в %1 вручную</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>cancelled</source>
        <translation>отменено</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>payload too small (%1 bytes) — upstream may have returned an error page</source>
        <translation>данные слишком малы (%1 байт) — источник, возможно, вернул страницу с ошибкой</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>SHA-256 mismatch — expected %1, got %2</source>
        <translation>несовпадение SHA-256 — ожидалось %1, получено %2</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>could not write %1: %2</source>
        <translation>не удалось записать %1: %2</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Qt rejected the font file (corrupt or unsupported format)</source>
        <translation>Qt отклонил файл шрифта (повреждён или формат не поддерживается)</translation>
    </message>
</context>
<context>
    <name>NotepatraPlugins</name>
    <message>
        <location filename="../src/plugin_loader.cpp" line="+45"/>
        <source>Renders Vega-Lite charts (bar / line / scatter / area / composite) inline in the chat transcript. Powered by QtWebEngine + vega-embed — Linux &amp; Windows Full builds only (macOS Full is DuckDB-only, no inline Vega rendering).</source>
        <translation>Отображает графики Vega-Lite (столбцы / линии / точки / области / составные) прямо в ленте чата. Работает на QtWebEngine + vega-embed — только в сборках Full для Linux и Windows (macOS Full включает только DuckDB, без встроенной отрисовки Vega).</translation>
    </message>
</context>
<context>
    <name>NpTextField</name>
    <message>
        <location filename="../src/text_field.cpp" line="+165"/>
        <source>The result does not fit in this field.</source>
        <translation>Результат не помещается в это поле.</translation>
    </message>
</context>
<context>
    <name>NppStatusBar</name>
    <message>
        <location filename="../src/statusbar.cpp" line="+45"/>
        <source>length : %1   lines : %2   words : %3</source>
        <extracomment>Status bar: %1 = document length in characters, %2 = line count, %3 = word count.</extracomment>
        <translation>длина : %1   строк : %2   слов : %3</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>length : %1   lines : %2</source>
        <extracomment>Status bar: %1 = document length in characters, %2 = line count.</extracomment>
        <translation>длина : %1   строк : %2</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="-3129"/>
        <location filename="../src/statusbar.cpp" line="+10"/>
        <source>Windows (CR LF)</source>
        <translation>CR LF (Windows)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location filename="../src/statusbar.cpp" line="+1"/>
        <source>Unix (LF)</source>
        <translation>LF (Unix)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location filename="../src/statusbar.cpp" line="+1"/>
        <source>Macintosh (CR)</source>
        <translation>CR (Macintosh)</translation>
    </message>
    <message>
        <location filename="../src/statusbar.cpp" line="+1"/>
        <source>Plain Text</source>
        <translation>Обычный текст</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Normal text</source>
        <comment>status bar: language of a new tab</comment>
        <translation>Обычный текст</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+101"/>
        <source>Click to change language</source>
        <translation>Нажмите, чтобы сменить синтаксис</translation>
    </message>
    <message>
        <location line="-82"/>
        <source>Modified (unsaved) lines · saved-this-session lines</source>
        <translation>Изменённые (несохранённые) строки · строки, сохранённые за сеанс</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Phonetic typing is on. Click to change the language or turn it off</source>
        <translation>Фонетический ввод включён. Щёлкните, чтобы сменить язык или выключить его</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Click to change line endings</source>
        <translation>Нажмите, чтобы сменить концы строк</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Click to change encoding</source>
        <translation>Нажмите, чтобы сменить кодировку</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+124"/>
        <source>INS</source>
        <comment>status bar: insert mode</comment>
        <translation>INS</translation>
    </message>
    <message>
        <location line="-67"/>
        <source>Ln : %1   Col : %2   Pos : %3</source>
        <extracomment>Status bar: cursor line, column and character position.</extracomment>
        <translation>Стр : %1   Стлб : %2   Поз : %3</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>%1   |   Sel : %2 | %3</source>
        <extracomment>Status bar: %1 = cursor position text, %2 = selected characters, %3 = selected lines.</extracomment>
        <translation>%1   |   Выд : %2 | %3</translation>
    </message>
    <message>
        <location line="+35"/>
        <source>%1 modified  ·  %2 saved</source>
        <extracomment>Status bar: lines modified and not saved, lines saved this session.</extracomment>
        <translation>изменено: %1  ·  сохранено: %2</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>OVR</source>
        <comment>status bar: overwrite mode</comment>
        <translation>OVR</translation>
    </message>
</context>
<context>
    <name>OllamaClient</name>
    <message>
        <location filename="../src/ollama.cpp" line="+50"/>
        <source>Cloud-free build refused %1 — only localhost / private-network LLM endpoints are allowed in this flavor (notepatra-local-ai).</source>
        <translation>Сборка без облака отклонила %1 — в этом варианте разрешены только LLM-серверы на localhost или в частной сети (notepatra-local-ai).</translation>
    </message>
    <message>
        <location line="+163"/>
        <source>Authentication failed (HTTP %1) — your API key is invalid, expired, or lacks access to this model. Open the AI panel ⚙ and paste a valid key.</source>
        <translation>Ошибка аутентификации (HTTP %1) — ваш API-ключ недействителен, истёк или не даёт доступа к этой модели. Откройте ⚙ на панели ИИ и вставьте действующий ключ.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Payment required (HTTP 402) — your account is out of credits. Top up at your provider, or pick a free model.</source>
        <translation>Требуется оплата (HTTP 402) — на вашем счёте закончились кредиты. Пополните баланс у провайдера или выберите бесплатную модель.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Not found (HTTP 404) — check the model name and backend URL in the AI panel.</source>
        <translation>Не найдено (HTTP 404) — проверьте имя модели и URL бэкенда на панели ИИ.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Rate limited (HTTP 429) — too many requests; wait a moment and try again.</source>
        <translation>Превышен лимит запросов (HTTP 429) — слишком много запросов; подождите немного и повторите попытку.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Provider server error (HTTP %1) — the AI service failed; try again shortly.</source>
        <translation>Ошибка сервера провайдера (HTTP %1) — сбой ИИ-сервиса; повторите попытку чуть позже.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Request failed (HTTP %1).</source>
        <translation>Запрос не выполнен (HTTP %1).</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Request failed.</source>
        <translation>Запрос не выполнен.</translation>
    </message>
    <message>
        <location line="+95"/>
        <source>Failed to re-send OpenAI-compat request</source>
        <translation>Не удалось повторно отправить OpenAI-совместимый запрос</translation>
    </message>
    <message>
        <location line="+69"/>
        <source>The window is your Context limit of %1 tokens.</source>
        <translation>Окно задано вашим лимитом контекста: %1 ток.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The window is the app&apos;s default of %1 tokens for local models.</source>
        <translation>Окно задано значением приложения по умолчанию для локальных моделей: %1 ток.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The window is the model&apos;s own, %1 tokens.</source>
        <translation>Окно — собственное окно модели: %1 ток.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Raise the Context limit in AI Settings: the model is trained on %1 tokens.</source>
        <translation>Увеличьте лимит контекста в настройках ИИ: модель обучена на контексте длиной %1 ток.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Pick a model with a larger context window.</source>
        <translation>Выберите модель с большим контекстным окном.</translation>
    </message>
    <message>
        <location line="+91"/>
        <source>Switch to Chat mode (not Coding or Data), which sends no tool definitions.</source>
        <translation>Переключитесь в режим «Чат» (не «Код» и не «Данные»): он не отправляет определения инструментов.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Send less with your message: a shorter question, or a smaller selection or file.</source>
        <translation>Отправьте меньше вместе с сообщением: более короткий вопрос, меньшее выделение или файл поменьше.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Press Refresh next to the model list to start again from the plain estimate: it was multiplied by %1 after the server counted an earlier request higher.</source>
        <translation>Нажмите «Обновить» рядом со списком моделей, чтобы снова начать с исходной оценки: она была умножена на %1, после того как сервер насчитал для одного из прошлых обращений больше.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>This turn was stopped before its next request: the server counts this model&apos;s prompts higher than estimated, and now the system prompt, the tool definitions, your message and this turn&apos;s steps, shortened as far as they go, need about %1 tokens, more than the window leaves after room for the reply.</source>
        <translation>Этот ответ остановлен перед следующим обращением к серверу: сервер насчитывает для запросов этой модели больше токенов, чем по оценке, и теперь системному запросу, определениям инструментов, вашему сообщению и шагам этого ответа, даже сокращённым до предела, нужно около %1 ток. — больше, чем остаётся в окне за вычетом места под ответ модели.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>This turn was stopped before its next request: the server counts this model&apos;s prompts higher than estimated, and now the system prompt, your message and this turn&apos;s steps, shortened as far as they go, need about %1 tokens, more than the window leaves after room for the reply.</source>
        <translation>Этот ответ остановлен перед следующим обращением к серверу: сервер насчитывает для запросов этой модели больше токенов, чем по оценке, и теперь системному запросу, вашему сообщению и шагам этого ответа, даже сокращённым до предела, нужно около %1 ток. — больше, чем остаётся в окне за вычетом места под ответ модели.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>This request was not sent: the system prompt, the tool definitions and your message need about %1 tokens, more than the window leaves after room for the reply.</source>
        <translation>Это обращение к серверу не отправлено: системному запросу, определениям инструментов и вашему сообщению нужно около %1 ток. — больше, чем остаётся в окне за вычетом места под ответ модели.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>This request was not sent: the system prompt and your message need about %1 tokens, more than the window leaves after room for the reply.</source>
        <translation>Это обращение к серверу не отправлено: системному запросу и вашему сообщению нужно около %1 ток. — больше, чем остаётся в окне за вычетом места под ответ модели.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>To fix it, do one of these:</source>
        <translation>Чтобы это исправить, сделайте одно из следующего:</translation>
    </message>
    <message>
        <location line="+46"/>
        <location line="+214"/>
        <location line="+346"/>
        <source>Network manager unavailable</source>
        <translation>Сетевой менеджер недоступен</translation>
    </message>
    <message>
        <location line="-548"/>
        <location line="+322"/>
        <location line="+67"/>
        <location line="+107"/>
        <location line="+157"/>
        <location line="+34"/>
        <source>Invalid backend URL: %1</source>
        <translation>Недопустимый URL бэкенда: %1</translation>
    </message>
    <message>
        <location line="-683"/>
        <source>Cloud-free build refused %1 — pick a local backend (Ollama / llama.cpp).</source>
        <translation>Сборка без облака отклонила %1 — выберите локальный бэкенд (Ollama / llama.cpp).</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Failed to start network request</source>
        <translation>Не удалось запустить сетевой запрос</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Ollama not running. Start it: ollama serve</source>
        <translation>Ollama не запущена. Запустите её: ollama serve</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>llama-server not running on %1. Start it: llama-server -m &lt;model.gguf&gt; --port 8080</source>
        <translation>llama-server не запущен на %1. Запустите его: llama-server -m &lt;model.gguf&gt; --port 8080</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+1467"/>
        <source>No local-AI server reachable at %1</source>
        <translation>Локальный ИИ-сервер по адресу %1 недоступен</translation>
    </message>
    <message>
        <location line="-1456"/>
        <source>Backend returned malformed JSON: %1</source>
        <translation>Бэкенд вернул некорректный JSON: %1</translation>
    </message>
    <message>
        <location line="+281"/>
        <source>Failed to start chat request</source>
        <translation>Не удалось запустить запрос чата</translation>
    </message>
    <message>
        <location line="+67"/>
        <source>Failed to start generate request</source>
        <translation>Не удалось запустить запрос генерации</translation>
    </message>
    <message>
        <location line="+113"/>
        <source>Failed to start OpenAI-compat request</source>
        <translation>Не удалось запустить OpenAI-совместимый запрос</translation>
    </message>
    <message>
        <location line="+151"/>
        <source>Failed to start tool-result continuation</source>
        <translation>Не удалось запустить продолжение с результатом инструмента</translation>
    </message>
    <message>
        <location line="+38"/>
        <source>Failed to start OpenAI-compat continuation</source>
        <translation>Не удалось запустить OpenAI-совместимое продолжение</translation>
    </message>
    <message>
        <location line="+85"/>
        <source>The server sent a single line of more than %1 MB without ending it; the reply was stopped.</source>
        <translation>Сервер прислал одну строку длиннее %1 МБ, не завершив её; получение ответа остановлено.</translation>
    </message>
    <message>
        <location line="+449"/>
        <source>The server reported an error: %1</source>
        <translation>Сервер сообщил об ошибке: %1</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>The connection to the AI server was lost before its reply ended (%1), after the model asked for a tool. The turn ended; ask again to go on.</source>
        <translation>Соединение с ИИ-сервером прервалось до конца его ответа (%1), после того как модель запросила инструмент. Ответ прерван; спросите снова, чтобы продолжить.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>The AI server ended its reply without sending anything.</source>
        <translation>ИИ-сервер завершил ответ, ничего не прислав.</translation>
    </message>
    <message>
        <location line="+113"/>
        <source>The server&apos;s reply was not an Ollama stream (HTTP %1).</source>
        <extracomment>%1 = HTTP status code</extracomment>
        <translation>Ответ сервера не является потоком Ollama (HTTP %1).</translation>
    </message>
    <message>
        <location line="+102"/>
        <source>Connection failed</source>
        <translation>Ошибка соединения</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Ollama not running. Start it with: ollama serve</source>
        <translation>Ollama не запущена. Запустите её командой: ollama serve</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>llama-server not running. Start it: llama-server -m &lt;model.gguf&gt; --port 8080</source>
        <translation>llama-server не запущен. Запустите его: llama-server -m &lt;model.gguf&gt; --port 8080</translation>
    </message>
</context>
<context>
    <name>OllamaStatus</name>
    <message>
        <location filename="../src/ollamastatus.h" line="+33"/>
        <source>Checking Ollama...</source>
        <translation>Проверка Ollama...</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Model:</source>
        <translation>Модель:</translation>
    </message>
    <message numerus="yes">
        <location line="+36"/>
        <source>Ollama running (%n model(s))</source>
        <translation>
            <numerusform>Ollama работает (%n модель)</numerusform>
            <numerusform>Ollama работает (%n модели)</numerusform>
            <numerusform>Ollama работает (%n моделей)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Ollama not running</source>
        <translation>Ollama не запущена</translation>
    </message>
</context>
<context>
    <name>PasswordGen</name>
    <message>
        <location filename="../src/passwordgen_core.cpp" line="+199"/>
        <source>Quantum-safe</source>
        <translation>Квантово-стойкий</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Very weak</source>
        <translation>Очень слабый</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Weak</source>
        <translation>Слабый</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Fair</source>
        <translation>Средний</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Strong</source>
        <translation>Надёжный</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Excellent</source>
        <translation>Отличный</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Use at least %1 words.</source>
        <translation>Используйте не менее %1 слов.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Use at most %1 words.</source>
        <translation>Используйте не более %1 слов.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The built-in wordlist is unavailable.</source>
        <translation>Встроенный список слов недоступен.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Length must be at least %1.</source>
        <translation>Длина должна быть не меньше %1.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Length must be at most %1.</source>
        <translation>Длина должна быть не больше %1.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Pick at least one character set.</source>
        <translation>Выберите хотя бы один набор символов.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The selected character set has only one character.</source>
        <translation>В выбранном наборе только один символ.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Length must be at least %1 — one character for each of the %1 sets in use (your custom characters count as one).</source>
        <translation>Длина должна быть не меньше %1 — по одному символу из каждого из %1 используемых наборов (ваши дополнительные символы считаются одним набором).</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Length %1 is too short to reliably include one character from each of the %2 selected sets — raise the length or untick &quot;At least one from each set&quot;.</source>
        <translation>Длина %1 слишком мала, чтобы гарантированно включить по символу из каждого из %2 выбранных наборов — увеличьте длину или снимите флажок «Хотя бы один из каждого набора».</translation>
    </message>
</context>
<context>
    <name>PasswordGenPanel</name>
    <message>
        <location filename="../src/passwordgen.cpp" line="+190"/>
        <source>Press Generate.</source>
        <translation>Нажмите «Сгенерировать».</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>The generated value or values, one per line.

Read-only. Values never wrap: a wrapped password is ambiguous about whether the break is a character, so a long one scrolls sideways instead.</source>
        <translation>Сгенерированное значение или значения, по одному на строку.

Только чтение. Значения не переносятся: при переносе пароля неясно, является ли разрыв символом, поэтому длинный пароль прокручивается по горизонтали.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Copy</source>
        <translation>Копировать</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copy to the clipboard. It is cleared again after 30 seconds unless you copy something else first.</source>
        <translation>Копировать в буфер обмена. Через 30 секунд он снова очищается, если вы не скопируете что-то другое раньше.</translation>
    </message>
    <message>
        <source>How many bits of entropy these settings produce — the base-2 logarithm of the number of distinct values they can generate.

This is a count, not a score. It does not look at the password on screen and guess how complicated it seems; it measures the size of the space it was drawn from.

Bands: under 40 very weak · 40-59 weak · 60-79 fair · 80-111 strong · 112+ excellent.</source>
        <translation type="vanished">Сколько бит энтропии дают эти настройки — двоичный логарифм числа различных значений, которые они могут сгенерировать.

Это подсчёт, а не оценка. Он не смотрит на пароль на экране и не гадает, насколько сложным тот кажется; он измеряет размер пространства, из которого пароль выбран.

Диапазоны: меньше 40 — очень слабый · 40-59 — слабый · 60-79 — средний · 80-111 — надёжный · 112+ — отличный.</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>Generate this many independent passwords at once.</source>
        <translation>Сгенерировать столько независимых паролей за раз.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>How many:</source>
        <translation>Количество:</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Generate</source>
        <translation>Сгенерировать</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Generate a fresh value with the current settings.

Changing any setting also regenerates automatically, so what is on screen always matches the bits figure above.</source>
        <translation>Сгенерировать новое значение с текущими настройками.

Изменение любой настройки тоже запускает генерацию автоматически, поэтому значение на экране всегда соответствует указанному выше числу бит.</translation>
    </message>
    <message>
        <source>Insert into editor</source>
        <translation type="vanished">Вставить в редактор</translation>
    </message>
    <message>
        <source>Insert at the caret of the editor tab you were last in.

Once it is in an editor buffer it is no longer covered by this panel&apos;s guarantees — an unsaved buffer is written to the session file, and its contents reach the AI context.</source>
        <translation type="vanished">Вставить в позицию курсора во вкладке редактора, в которой вы были последней.

Попав в буфер редактора, значение больше не защищено гарантиями этой панели — несохранённый буфер записывается в файл сеанса, а его содержимое попадает в контекст ИИ.</translation>
    </message>
    <message>
        <source>Open in new tab</source>
        <translation type="vanished">Открыть в новой вкладке</translation>
    </message>
    <message>
        <source>Open the whole batch as a new untitled editor tab.

Once it is in an editor buffer it is no longer covered by this panel&apos;s guarantees — an unsaved buffer is written to the session file, and its contents reach the AI context.</source>
        <translation type="vanished">Открыть весь набор в новой вкладке редактора без имени.

Попав в буфер редактора, значение больше не защищено гарантиями этой панели — несохранённый буфер записывается в файл сеанса, а его содержимое попадает в контекст ИИ.</translation>
    </message>
    <message>
        <location line="-83"/>
        <source>How many bits of entropy these settings produce — the base-2 logarithm of the number of distinct values they can generate.

This is a count, not a score. It does not look at the password on screen and guess how complicated it seems; it measures the size of the space it was drawn from.

Bands: under 40 very weak · 40-59 weak · 60-79 fair · 80-111 strong · 112-255 excellent · 256+ quantum-safe.</source>
        <translation>Сколько бит энтропии дают эти настройки — двоичный логарифм числа различных значений, которые они могут сгенерировать.

Это подсчёт, а не оценка. Он не смотрит на пароль на экране и не гадает, насколько сложным тот кажется; он измеряет размер пространства, из которого пароль выбран.

Диапазоны: меньше 40 — очень слабый · 40-59 — слабый · 60-79 — средний · 80-111 — надёжный · 112-255 — отличный · 256+ — квантово-стойкий.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>A quantum computer doesn&apos;t make a random password easy to guess. The best known attack (Grover&apos;s search) halves its strength in bits: 256 bits keeps 128, as much as a 128-bit key has today.

It matters most for a password whose hash could be stolen and attacked offline. 256 bits or more is marked Quantum-safe.</source>
        <translation>Квантовый компьютер не делает случайный пароль лёгким для угадывания. Лучшая известная атака (алгоритм Гровера) вдвое снижает его стойкость в битах: из 256 бит остаётся 128 — столько же, сколько у 128-битного ключа сегодня.

Это важнее всего для пароля, хеш которого могут украсть и атаковать офлайн. 256 бит и больше отмечаются как «Квантово-стойкий».</translation>
    </message>
    <message>
        <location line="+71"/>
        <location line="+817"/>
        <source>Insert into a new tab</source>
        <translation>Вставить в новую вкладку</translation>
    </message>
    <message>
        <location line="-816"/>
        <source>Opens the value (the whole batch) as a new untitled editor tab. It never goes into a file you have open.

Once it is in an editor buffer it is no longer covered by this panel&apos;s guarantees — an unsaved buffer is written to the session file, and its contents reach the AI context.</source>
        <translation>Открывает значение (весь набор) в новой вкладке редактора без имени. Оно никогда не попадает в открытый у вас файл.

Попав в буфер редактора, значение больше не защищено гарантиями этой панели — несохранённый буфер записывается в файл сеанса, а его содержимое попадает в контекст ИИ.</translation>
    </message>
    <message>
        <location line="+71"/>
        <source>Password</source>
        <translation>Пароль</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Draw single characters from the sets you tick.
Highest entropy per character; hardest to type by hand.

Alt+1</source>
        <translation>Выбирать отдельные символы из отмеченных наборов.
Наибольшая энтропия на символ; труднее всего набирать вручную.

Alt+1</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+186"/>
        <location line="+489"/>
        <source>Passphrase</source>
        <translation>Парольная фраза</translation>
    </message>
    <message>
        <location line="-674"/>
        <source>Join whole words from a built-in word list.
Lower entropy per character but far easier to type, read aloud and remember.

Alt+2</source>
        <translation>Составить фразу из целых слов встроенного списка.
Меньше энтропии на символ, зато гораздо проще набирать, читать вслух и запоминать.

Alt+2</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+633"/>
        <source>SSH key</source>
        <translation>SSH-ключ</translation>
    </message>
    <message>
        <location line="-632"/>
        <source>Generate an OpenSSH key pair to put in authorized_keys.
Nothing reaches the disk until you choose Save.

Alt+3</source>
        <translation>Сгенерировать пару ключей OpenSSH для authorized_keys.
Ничего не записывается на диск, пока вы не выберете «Сохранить».

Alt+3</translation>
    </message>
    <message>
        <location line="+80"/>
        <source>Characters</source>
        <translation>Символы</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Settings for the random-characters mode: how long the password is, and which characters it may be built from.</source>
        <translation>Настройки режима случайных символов: длина пароля и символы, из которых он может состоять.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Length</source>
        <translation>Длина</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>How many characters to generate, from %1 to %2.

Length buys entropy faster than adding character sets does: one extra character is worth about 6.5 bits at the default alphabet.</source>
        <translation>Сколько символов сгенерировать, от %1 до %2.

Длина повышает энтропию быстрее, чем добавление наборов символов: один дополнительный символ даёт около 6,5 бит при алфавите по умолчанию.</translation>
    </message>
    <message>
        <location line="+21"/>
        <location line="+91"/>
        <source>Quantum-safe</source>
        <translation>Квантово-стойкий</translation>
    </message>
    <message>
        <location line="-89"/>
        <source>Sets the shortest length that reaches 256 bits with the character sets chosen: 128 bits are left even against a quantum computer.</source>
        <translation>Устанавливает наименьшую длину, при которой выбранные наборы символов дают 256 бит: даже против квантового компьютера остаётся 128 бит.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>a-z</source>
        <translation>a-z</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>A-Z</source>
        <translation>A-Z</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>0-9</source>
        <translation>0-9</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Symbols</source>
        <translation>Спецсимволы</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Include the 26 lowercase letters a-z.</source>
        <translation>Включить 26 строчных букв a-z.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Include the 26 uppercase letters A-Z.</source>
        <translation>Включить 26 прописных букв A-Z.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Include the 10 digits 0-9.</source>
        <translation>Включить 10 цифр 0-9.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>%1

Quotes, backslash, backtick and pipe are left out so a password survives being pasted into a shell command, a YAML file or a connection string.</source>
        <translation>%1

Кавычки, обратная косая черта, обратный апостроф и вертикальная черта исключены, чтобы пароль не ломался при вставке в команду оболочки, файл YAML или строку подключения.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Also:</source>
        <translation>Также:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Extra characters to draw from, beyond the sets above.</source>
        <translation>Дополнительные символы для выбора помимо наборов выше.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>extra characters</source>
        <translation>дополнительные символы</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Any additional characters to draw from. Whitespace, control and invisible formatting characters are ignored, as is anything outside the Basic Multilingual Plane.</source>
        <translation>Любые дополнительные символы для выбора. Пробельные, управляющие и невидимые символы форматирования игнорируются, как и всё, что находится за пределами Базовой многоязычной плоскости.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Exclude look-alikes (0 O 1 l I)</source>
        <translation>Исключить похожие (0 O 1 l I)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Leave out the five glyphs that get misread off a screen or a printout: zero, capital O, one, lowercase L and capital i.

Costs a little entropy — the alphabet shrinks — but worth it for anything you will read aloud or type from paper.</source>
        <translation>Исключить пять знаков, которые легко перепутать на экране или распечатке: ноль, заглавную O, единицу, строчную L и заглавную i.

Немного снижает энтропию — алфавит уменьшается, — но оправдано для всего, что вы будете читать вслух или набирать с бумаги.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>At least one from each set</source>
        <translation>Хотя бы один из каждого набора</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Guarantees every selected set appears. This narrows the set of possible passwords, so the entropy shown above drops slightly when it is on — that is correct, not a display bug.</source>
        <translation>Гарантирует, что каждый выбранный набор присутствует. Это сужает множество возможных паролей, поэтому при включении энтропия выше немного снижается — это правильно, а не ошибка отображения.</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Settings for the passphrase mode: how many words to join, and how to join them.</source>
        <translation>Настройки режима парольной фразы: сколько слов соединять и как.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Words</source>
        <translation>Слова</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>How many words to join, from %1 to %2.

Each word is worth exactly %3 bits, so the total is simply words × %3.</source>
        <translation>Сколько слов соединить, от %1 до %2.

Каждое слово даёт ровно %3 бит, поэтому итог — просто число слов × %3.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Sets the fewest words that reach 256 bits: 128 bits are left even against a quantum computer.</source>
        <translation>Устанавливает наименьшее число слов, дающее 256 бит: даже против квантового компьютера остаётся 128 бит.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Separator</source>
        <translation>Разделитель</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>What to put between the words.

The separator adds no entropy — it is fixed, not chosen at random — but it makes the phrase far easier to read and to type correctly.</source>
        <translation>Что ставить между словами.

Разделитель не добавляет энтропии — он фиксирован, а не выбирается случайно, — но фразу становится гораздо проще читать и набирать без ошибок.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>hyphen  -</source>
        <translation>дефис  -</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>period  .</source>
        <translation>точка  .</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>underscore  _</source>
        <translation>подчёркивание  _</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>space</source>
        <translation>пробел</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>none</source>
        <translation>нет</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Capitalise each word</source>
        <translation>Каждое слово с заглавной</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Upper-case the first letter of every word.

Adds no entropy — the change is applied to every word, so it is not a random choice — but some sites demand a capital letter.</source>
        <translation>Делать первую букву каждого слова заглавной.

Не добавляет энтропии — изменение применяется ко всем словам, так что это не случайный выбор, — но некоторые сайты требуют заглавную букву.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Append two digits</source>
        <translation>Добавить две цифры</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Add a random two-digit group on the end.

Worth log2(100) ≈ 6.6 bits, and satisfies the sites that insist on a digit.</source>
        <translation>Добавить в конец случайную группу из двух цифр.

Даёт log2(100) ≈ 6,6 бит и устраивает сайты, требующие цифру.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>%1 words in the built-in list — %2 bits per word. The list ships with Notepatra; no dictionary file is read at runtime.</source>
        <translation>Во встроенном списке %1 слов — %2 бит на слово. Список поставляется с Notepatra; файл словаря во время работы не читается.</translation>
    </message>
    <message>
        <location line="+35"/>
        <source>Even %1 words can&apos;t reach 256 bits with these settings.</source>
        <translation>Даже %1 слов не дают 256 бит с этими настройками.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>These character sets can&apos;t reach 256 bits within %1 characters. Add another set.</source>
        <translation>Эти наборы символов не дают 256 бит в пределах %1 символов. Добавьте ещё один набор.</translation>
    </message>
    <message>
        <location line="+50"/>
        <source>%1 bits · %2</source>
        <translation>%1 бит · %2</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>%1 bits against a quantum computer</source>
        <translation>%1 бит против квантового компьютера</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Drawing from %1 characters. This panel writes nothing to disk; a copied password is taken back off the clipboard after %2 seconds, though a clipboard-history tool may still keep its own copy.</source>
        <translation>Выбор из %1 символов. Эта панель ничего не записывает на диск; скопированный пароль удаляется из буфера обмена через %2 с, хотя программа истории буфера обмена может сохранить собственную копию.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>This panel writes nothing to disk; a copied passphrase is taken back off the clipboard after %1 seconds, though a clipboard-history tool may still keep its own copy.</source>
        <translation>Эта панель ничего не записывает на диск; скопированная парольная фраза удаляется из буфера обмена через %1 с, хотя программа истории буфера обмена может сохранить собственную копию.</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>Could not generate with these settings.</source>
        <translation>Не удалось сгенерировать с этими настройками.</translation>
    </message>
    <message>
        <location line="+176"/>
        <source>Copied — clipboard clears in %1 seconds.</source>
        <translation>Скопировано — буфер обмена очистится через %1 с.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Ed25519 — recommended</source>
        <translation>Ed25519 — рекомендуется</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>256-bit key, ~128-bit security</source>
        <translation>256-битный ключ, стойкость ~128 бит</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The default for new keys. Small (one short line in authorized_keys), fast to sign with, and constant-time by construction. Supported by OpenSSH 6.5 and newer, which is everything shipped since 2014.</source>
        <translation>Вариант по умолчанию для новых ключей. Компактный (одна короткая строка в authorized_keys), быстрый при подписи и с постоянным временем выполнения по своей конструкции. Поддерживается OpenSSH 6.5 и новее, то есть всем, что выпущено с 2014 года.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>ECDSA P-256</source>
        <translation>ECDSA, кривая P-256</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+11"/>
        <source>~128-bit security</source>
        <translation>стойкость ~128 бит</translation>
    </message>
    <message>
        <location line="-10"/>
        <source>Pick this only when a policy names a NIST curve — a FIPS-constrained environment, or a smartcard that offers nothing else. Ed25519 is the better key everywhere else.</source>
        <translation>Выбирайте его, только если политика требует кривую NIST — в среде с ограничениями FIPS или для смарт-карты, которая не поддерживает ничего другого. Во всех остальных случаях Ed25519 лучше.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>ECDSA P-384</source>
        <translation>ECDSA, кривая P-384</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>~192-bit security</source>
        <translation>стойкость ~192 бит</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The larger NIST curve, for the same FIPS-constrained case as P-256 when a policy asks for more than 128-bit strength.</source>
        <translation>Более крупная кривая NIST — для того же случая с ограничениями FIPS, что и P-256, когда политика требует стойкости выше 128 бит.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>RSA 3072</source>
        <translation>RSA, 3072 бит</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Use RSA only for an old server or a hardware token that cannot do Ed25519. 3072 bits is the size that matches Ed25519&apos;s strength. Generating it takes a moment.</source>
        <translation>Используйте RSA только для старого сервера или аппаратного токена, который не поддерживает Ed25519. 3072 бита соответствуют стойкости Ed25519. Генерация занимает некоторое время.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>RSA 4096</source>
        <translation>RSA, 4096 бит</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>~140-bit security</source>
        <translation>стойкость ~140 бит</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Larger RSA, for the same old-server case. The extra bits buy little over 3072 and cost noticeably more time to generate and to verify on every connection.</source>
        <translation>RSA большего размера — для того же случая со старым сервером. Дополнительные биты дают мало по сравнению с 3072, но заметно увеличивают время генерации и проверки при каждом подключении.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>RSA 2048 — legacy</source>
        <translation>RSA, 2048 бит — устаревший</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>~112-bit security</source>
        <translation>стойкость ~112 бит</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The smallest RSA size still worth issuing, and only for hardware that refuses anything bigger. At about 112-bit strength it is weaker than the 128 bits of the other choices; do not pick it for a key you will keep.</source>
        <translation>Наименьший размер RSA, который ещё имеет смысл выпускать, и только для оборудования, которое не принимает ничего большего. Его стойкость около 112 бит — слабее, чем 128 бит у остальных вариантов; не выбирайте его для ключа, который вы будете хранить.</translation>
    </message>
    <message>
        <location line="+140"/>
        <source>Opens the PUBLIC key as a new untitled editor tab, never into a file you have open. The private key is never handed to an editor buffer.</source>
        <translation>Открывает ОТКРЫТЫЙ ключ в новой вкладке редактора без имени, а не в открытом у вас файле. Закрытый ключ никогда не передаётся в буфер редактора.</translation>
    </message>
    <message>
        <source>The smallest RSA size still worth issuing, and only for hardware that refuses anything bigger. Below 112-bit strength; do not pick it for a key you will keep.</source>
        <translation type="vanished">Наименьший размер RSA, который ещё имеет смысл выпускать, и только для оборудования, которое не принимает ничего большего. Стойкость ниже 112 бит; не выбирайте его для ключа, который вы будете хранить.</translation>
    </message>
    <message>
        <location line="-104"/>
        <source>Settings for a new OpenSSH key pair: which algorithm, what comment to label it with, and whether the private key is encrypted with a passphrase.</source>
        <translation>Настройки новой пары ключей OpenSSH: алгоритм, комментарий-метка и шифруется ли закрытый ключ парольной фразой.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Which signature algorithm the key uses. Hover an entry in the list for when to pick it.

Ed25519 unless something forces your hand.</source>
        <translation>Алгоритм подписи ключа. Наведите указатель на пункт списка, чтобы узнать, когда его выбирать.

Ed25519, если обстоятельства не вынуждают иначе.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Key type</source>
        <translation>Тип ключа</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>optional — e.g. work-laptop</source>
        <translation>необязательно — например, work-laptop</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>A label stored in the public key, and in every authorized_keys file you paste it into.

ssh-keygen defaults this to user@host. This panel deliberately does not, so your username and machine name are not copied onto every server you use.</source>
        <translation>Метка, хранящаяся в открытом ключе и в каждом файле authorized_keys, куда вы его вставите.

ssh-keygen по умолчанию подставляет user@host. Эта панель намеренно так не делает, чтобы ваше имя пользователя и имя компьютера не копировались на каждый сервер, которым вы пользуетесь.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Comment</source>
        <translation>Комментарий</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Encrypts the private key on disk (aes256-ctr with bcrypt-pbkdf, the same as ssh-keygen).

Without one, anyone who can read the file can log in as you.</source>
        <translation>Шифрует закрытый ключ на диске (aes256-ctr с bcrypt-pbkdf, как в ssh-keygen).

Без парольной фразы любой, кто может прочитать файл, может войти под вашим именем.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Type the passphrase again. A key you cannot unlock is a key you have lost, so Generate stays off until these two match.</source>
        <translation>Введите парольную фразу ещё раз. Ключ, который нельзя разблокировать, — потерянный ключ, поэтому кнопка «Сгенерировать» недоступна, пока фразы не совпадут.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Confirm</source>
        <translation>Подтверждение</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Show</source>
        <translation>Показать</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reveal both passphrase fields so you can check what you typed.</source>
        <translation>Показать оба поля парольной фразы, чтобы проверить введённое.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Leave empty for an unencrypted key — fine for automation, not for a laptop.</source>
        <translation>Оставьте пустым для незашифрованного ключа — подходит для автоматизации, но не для ноутбука.</translation>
    </message>
    <message>
        <location line="+8"/>
        <location line="+201"/>
        <source>Generate key</source>
        <translation>Сгенерировать ключ</translation>
    </message>
    <message>
        <location line="-198"/>
        <source>Generate a fresh key pair with the settings above.

Unlike the password pages this never runs on its own: changing a setting clears the result instead, so a key you are still using cannot be replaced under you.</source>
        <translation>Сгенерировать новую пару ключей с настройками выше.

В отличие от страниц паролей, генерация никогда не запускается сама: изменение настройки очищает результат, чтобы используемый ключ не был незаметно заменён.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Public key</source>
        <translation>Открытый ключ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The authorized_keys line. This half is meant to be handed out — paste it into a server, a Git host or a colleague&apos;s message.</source>
        <translation>Строка для authorized_keys. Эту половину можно раздавать — вставьте её на сервер, в Git-хостинг или в сообщение коллеге.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Copy public key</source>
        <translation>Копировать открытый ключ</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copy the authorized_keys line. This one is not taken back off the clipboard — a public key is meant to be pasted.</source>
        <translation>Копировать строку для authorized_keys. Из буфера обмена она не удаляется — открытый ключ предназначен для вставки.</translation>
    </message>
    <message>
        <source>Insert the PUBLIC key at the caret of the editor tab you were last in. The private key is never handed to an editor buffer.</source>
        <translation type="vanished">Вставить ОТКРЫТЫЙ ключ в позицию курсора во вкладке редактора, в которой вы были последней. Закрытый ключ никогда не передаётся в буфер редактора.</translation>
    </message>
    <message>
        <source>Open the PUBLIC key as a new untitled editor tab. The private key is never handed to an editor buffer.</source>
        <translation type="vanished">Открыть ОТКРЫТЫЙ ключ в новой вкладке редактора без имени. Закрытый ключ никогда не передаётся в буфер редактора.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Fingerprint</source>
        <translation>Отпечаток</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The SHA256 fingerprint, in the same form ssh-keygen -l prints. Compare it against what the server shows to be sure you installed the key you meant to.</source>
        <translation>Отпечаток SHA256 в том же виде, что выводит ssh-keygen -l. Сравните его с тем, что показывает сервер, чтобы убедиться, что установлен нужный ключ.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Save private key…</source>
        <translation>Сохранить закрытый ключ…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Write the private key and its .pub companion to disk. Nothing has reached the disk before this.

An existing file is never overwritten — pick another name instead.</source>
        <translation>Записать закрытый ключ и парный файл .pub на диск. До этого момента на диск ничего не записывалось.

Существующий файл никогда не перезаписывается — выберите другое имя.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Show private key</source>
        <translation>Показать закрытый ключ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reveal the private key text. It stays hidden by default so it cannot end up in a screenshot or a screen share by accident.</source>
        <translation>Показать текст закрытого ключа. По умолчанию он скрыт, чтобы случайно не попасть на снимок экрана или в демонстрацию экрана.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Anyone who can read this can log in as you.</source>
        <translation>Любой, кто может это прочитать, может войти под вашим именем.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>The private key, in OpenSSH format. Treat it the way you would treat a password.</source>
        <translation>Закрытый ключ в формате OpenSSH. Обращайтесь с ним как с паролем.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy private key</source>
        <translation>Копировать закрытый ключ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy the private key. It is taken back off the clipboard after %1 seconds unless you copy something else first.</source>
        <translation>Копировать закрытый ключ. Через %1 с он удаляется из буфера обмена, если вы не скопируете что-то другое раньше.</translation>
    </message>
    <message>
        <location line="+51"/>
        <source>Public key copied.</source>
        <translation>Открытый ключ скопирован.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Private key copied — clipboard clears in %1 seconds.</source>
        <translation>Закрытый ключ скопирован — буфер обмена очистится через %1 с.</translation>
    </message>
    <message>
        <location line="+31"/>
        <location line="+36"/>
        <source>Generating…</source>
        <translation>Генерация…</translation>
    </message>
    <message>
        <location line="-24"/>
        <source>Generated in Rust from the OS random source (getrandom). Nothing is written to disk until you choose Save. An unencrypted private key is only as secret as the file it lives in.

%1: %2.</source>
        <translation>Сгенерировано в Rust из системного источника случайных чисел (getrandom). Ничего не записывается на диск, пока вы не выберете «Сохранить». Незашифрованный закрытый ключ защищён ровно настолько, насколько защищён файл, в котором он хранится.

%1: %2.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>The passphrase and its confirmation do not match — Generate stays off until they do.</source>
        <translation>Парольная фраза и подтверждение не совпадают — кнопка «Сгенерировать» недоступна, пока они не совпадут.</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Key generation failed.</source>
        <translation>Не удалось сгенерировать ключ.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Key ready. Nothing has been written to disk.</source>
        <translation>Ключ готов. На диск ничего не записано.</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+81"/>
        <source>Generate a key first.</source>
        <translation>Сначала сгенерируйте ключ.</translation>
    </message>
    <message>
        <location line="-75"/>
        <source>%1 already exists. Pick another name — a key file is never overwritten.</source>
        <translation>%1 уже существует. Выберите другое имя — файл ключа никогда не перезаписывается.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Could not create %1: %2</source>
        <translation>Не удалось создать %1: %2</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Could not restrict the permissions on %1, so nothing was written.</source>
        <translation>Не удалось ограничить права доступа к %1, поэтому ничего не записано.</translation>
    </message>
    <message>
        <location line="+7"/>
        <location line="+8"/>
        <source>Could not write %1: %2</source>
        <translation>Не удалось записать %1: %2</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Wrote %1 but could not create %2: %3</source>
        <translation>Записан %1, но не удалось создать %2: %3</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Wrote %1 but could not write %2: %3</source>
        <translation>Записан %1, но не удалось записать %2: %3</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Saved %1 and %2.</source>
        <translation>Сохранены %1 и %2.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Check the file&apos;s permissions — OpenSSH refuses a private key other users can read.</source>
        <translation>Проверьте права доступа к файлу — OpenSSH отказывается использовать закрытый ключ, доступный для чтения другим пользователям.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Save private key</source>
        <translation>Сохранить закрытый ключ</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>All Files (*)</source>
        <translation>Все файлы (*)</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Clipboard cleared.</source>
        <translation>Буфер обмена очищен.</translation>
    </message>
</context>
<context>
    <name>PreferencesDialog</name>
    <message>
        <location filename="../src/preferences.cpp" line="+79"/>
        <source>Preferences</source>
        <translation>Параметры</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Language</source>
        <translation>Язык</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Interface language:</source>
        <translation>Язык интерфейса:</translation>
    </message>
    <message>
        <location line="+36"/>
        <source>Numbers:</source>
        <extracomment>Preferences &gt; General &gt; Language: which digits numbers are shown with.</extracomment>
        <translation>Цифры:</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Devanagari (१२३)</source>
        <extracomment>Numbers option: Devanagari digits; keep the sample digits as they are.</extracomment>
        <translation>Деванагари (१२३)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>English (123)</source>
        <extracomment>Numbers option: the digits 0-9; keep the sample digits as they are.</extracomment>
        <translation>Арабские (123)</translation>
    </message>
    <message>
        <source>Takes effect the next time Notepatra starts.</source>
        <translation type="vanished">Вступит в силу при следующем запуске Notepatra.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Typing language:</source>
        <translation>Язык ввода:</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>%1 turns phonetic typing on and off.</source>
        <extracomment>Preferences &gt; General &gt; Language: %1 = the key that turns phonetic typing on and off.</extracomment>
        <translation>%1 включает и выключает фонетический ввод.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Turn on typing automatically in text</source>
        <extracomment>Preferences &gt; General &gt; Language: phonetic typing turns itself on where you write text.</extracomment>
        <translation>Автоматически включать фонетический ввод в тексте</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>On in plain text and Markdown, the Find boxes, the AI prompt and Noter; off in code files and in number, path and password fields. %1 still turns it on or off where you are.</source>
        <extracomment>Tooltip of &quot;Turn on typing automatically in text&quot;; %1 = the key that turns typing on and off.</extracomment>
        <translation>Включён в обычном тексте и Markdown, полях поиска, запросе к ИИ и Noter; выключен в файлах кода и в полях чисел, путей и паролей. %1 по-прежнему включает и выключает его там, где вы находитесь.</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Toolbar</source>
        <translation>Панель инструментов</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Hide toolbar</source>
        <translation>Скрыть панель инструментов</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Tab Bar</source>
        <translation>Панель вкладок</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Double-click to close tab</source>
        <translation>Закрывать вкладку двойным щелчком</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show close button on each tab</source>
        <translation>Показывать кнопку закрытия на каждой вкладке</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Startup</source>
        <translation>Запуск</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show Welcome tab on startup (when no session files to restore)</source>
        <translation>Показывать вкладку приветствия при запуске (если нет файлов сеанса для восстановления)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Accessibility</source>
        <translation>Специальные возможности</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Screen-reader support:</source>
        <translation>Поддержка программ чтения с экрана:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Automatic</source>
        <translation>Автоматически</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Always on</source>
        <translation>Всегда включена</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Automatic gives a screen reader the full text of each editor while the system reports one running, and keeps very large files fast otherwise. Choose Always on if your assistive technology is not detected; typing in very large files is then slower.</source>
        <translation>Автоматически даёт программе чтения с экрана полный текст каждого редактора, пока система сообщает, что такая программа запущена, а в остальное время сохраняет быстрой работу с очень большими файлами. Выберите Всегда включена, если ваша вспомогательная технология не определяется; набор в очень больших файлах тогда медленнее.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>General</source>
        <translation>Общие</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Font</source>
        <translation>Шрифт</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Family:</source>
        <translation>Семейство:</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Show all fonts</source>
        <translation>Показать все шрифты</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Size:</source>
        <translation>Размер:</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Anti-aliased (smooth) font rendering</source>
        <translation>Сглаживание шрифтов</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Caret</source>
        <translation>Курсор</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Width:</source>
        <translation>Ширина:</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Highlight current line</source>
        <translation>Подсвечивать текущую строку</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Word wrap</source>
        <translation>Перенос строк</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Auto-indent</source>
        <translation>Автоотступ</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Right-margin guide</source>
        <translation>Граница правого поля</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show vertical line at column</source>
        <translation>Показывать вертикальную линию у столбца</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Large files</source>
        <translation>Большие файлы</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Memory limit for opening a file:</source>
        <translation>Предел памяти для открытия файла:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source> GB</source>
        <extracomment>unit after the memory-limit number (gigabytes); keep the leading space</extracomment>
        <translation> ГБ</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Default is 2 GB. Notepatra can still open files larger than this — it just asks you to confirm first, because the load needs that much free RAM. Raise the limit if your machine has the memory to spare.</source>
        <translation>По умолчанию 2 ГБ. Notepatra может открывать и файлы большего размера — просто сначала попросит подтверждения, потому что для загрузки нужно столько же свободной памяти. Увеличьте предел, если на вашем компьютере достаточно памяти.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Editing</source>
        <translation>Правка</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Fold margin style</source>
        <translation>Стиль поля свёртки</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Boxed tree (default)</source>
        <extracomment>one of the fold-margin marker styles listed in this combo box</extracomment>
        <translation>Дерево в квадратах (по умолчанию)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Circle tree</source>
        <translation>Дерево в кружках</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Plain</source>
        <translation>Простой</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Boxed</source>
        <translation>Квадраты</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Circle</source>
        <translation>Кружки</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>None (no folding)</source>
        <translation>Нет (без свёртки)</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Display line numbers</source>
        <translation>Показывать номера строк</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Display bookmark margin</source>
        <translation>Показывать поле закладок</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Display indent guides</source>
        <translation>Показывать направляющие отступов</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Display document rulers (horizontal + vertical)</source>
        <translation>Показывать линейки документа (горизонтальную и вертикальную)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Show crosshair overlay (caret guide)</source>
        <translation>Показывать перекрестие (направляющие курсора)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Margins</source>
        <translation>Поля</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Tab settings</source>
        <translation>Табуляция</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Tab size (columns):</source>
        <translation>Размер табуляции (столбцов):</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Replace tabs with spaces</source>
        <translation>Заменять табуляцию пробелами</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Use tab character</source>
        <translation>Использовать символ табуляции</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Tab Settings</source>
        <translation>Табуляция</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Enable auto-completion</source>
        <translation>Включить автодополнение</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Trigger after N characters:</source>
        <extracomment>N stands for the number chosen in the spin box next to this label</extracomment>
        <translation>Запускать после N символов:</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Auto-Completion</source>
        <translation>Автодополнение</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Default line ending for new documents</source>
        <translation>Концы строк по умолчанию для новых документов</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Windows (CR LF)</source>
        <translation>CR LF (Windows)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Unix (LF)</source>
        <translation>LF (Unix)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Macintosh (CR — classic Mac OS)</source>
        <translation>CR (Macintosh — классическая Mac OS)</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>New Document</source>
        <translation>Новый документ</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>AI Backend</source>
        <translation>ИИ-бэкенд</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Ollama — ollama serve (default, auto-detect)</source>
        <translation>Ollama — ollama serve (по умолчанию, автоопределение)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>llama.cpp — llama-server --port 8080 (loads GGUF directly)</source>
        <translation>llama.cpp — llama-server --port 8080 (загружает GGUF напрямую)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Custom OpenAI-compatible endpoint — set Base URL + key below</source>
        <translation>Свой OpenAI-совместимый адрес — укажите базовый URL и ключ ниже</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Base URL:</source>
        <translation>Базовый URL:</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Leave empty to use the default for the chosen backend</source>
        <translation>Оставьте пустым, чтобы использовать адрес по умолчанию для выбранного бэкенда</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>API Key:</source>
        <translation>API-ключ:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Optional — only needed for OpenAI / OpenRouter / authed endpoints</source>
        <translation>Необязательно — нужен только для OpenAI / OpenRouter / адресов с аутентификацией</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Looking for OpenRouter, OpenAI, Azure, or Ollama Cloud? Add those in the AI panel — open it and use its Settings (gear) button to enter the API key. Cloud backends are configured there so your keys stay in one place.</source>
        <translation>Ищете OpenRouter, OpenAI, Azure или Ollama Cloud? Добавьте их на панели ИИ — откройте её и нажмите кнопку настроек (шестерёнка), чтобы ввести API-ключ. Облачные бэкенды настраиваются там, чтобы ваши ключи хранились в одном месте.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>AI</source>
        <translation>ИИ</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Invalid Base URL</source>
        <translation>Недопустимый базовый URL</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The Base URL does not look like a valid http(s) URL.

Example: https://api.openai.com/v1
Or leave empty to use the default for the chosen backend.</source>
        <translation>Базовый URL не похож на допустимый URL http(s).

Пример: https://api.openai.com/v1
Или оставьте поле пустым, чтобы использовать адрес по умолчанию для выбранного бэкенда.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Insecure Base URL</source>
        <translation>Небезопасный базовый URL</translation>
    </message>
    <message>
        <location line="-73"/>
        <source>The Base URL uses http:// to a public host. Your API key would be sent in plaintext and visible to anyone on the network path.

Use https:// or leave the Base URL empty.</source>
        <translation>Базовый URL использует http:// к публичному хосту. Ваш API-ключ будет передан открытым текстом и виден любому на сетевом пути.

Используйте https:// или оставьте базовый URL пустым.</translation>
    </message>
    <message>
        <location line="-446"/>
        <source>This Base URL uses plain http://: your API key and chat prompts would travel unencrypted, readable by anyone on the network between you and this host.</source>
        <extracomment>Before &quot;You are about to send your API key...&quot;, for a Base URL starting with http://.</extracomment>
        <translation>Этот базовый URL использует незашифрованный http://: ваш API-ключ и запросы чата будут передаваться без шифрования, и их сможет прочитать любой в сети между вами и этим хостом.</translation>
    </message>
    <message>
        <location line="+523"/>
        <source>Non-vendor Base URL</source>
        <translation>Базовый URL не от поставщика</translation>
    </message>
    <message>
        <location line="-530"/>
        <source>You are about to send your API key and chat prompts to a non-vendor host:

    %1

Only continue if you explicitly trust this host. A malicious &quot;faster mirror&quot; URL is a known way to harvest API keys.

Continue?</source>
        <translation>Вы собираетесь отправить API-ключ и запросы чата на хост, не принадлежащий поставщику:

    %1

Продолжайте, только если вы явно доверяете этому хосту. Вредоносный URL «быстрого зеркала» — известный способ похищения API-ключей.

Продолжить?</translation>
    </message>
</context>
<context>
    <name>PreviewPane</name>
    <message>
        <location filename="../src/preview_pane.cpp" line="+81"/>
        <source>Preview shows Markdown, HTML, Jupyter notebooks (.ipynb) and SQL notebooks (cells separated by -- %%).</source>
        <translation>Просмотр поддерживает Markdown, HTML, блокноты Jupyter (.ipynb) и SQL-блокноты (ячейки разделяются -- %%).</translation>
    </message>
    <message>
        <location line="+57"/>
        <location line="+239"/>
        <source>Preview</source>
        <translation>Просмотр</translation>
    </message>
    <message>
        <location line="-232"/>
        <source>Open in browser</source>
        <translation>Открыть в браузере</translation>
    </message>
    <message>
        <location line="+92"/>
        <source>Save the file to open it in a browser</source>
        <translation>Сохраните файл, чтобы открыть его в браузере</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Open the saved file in your default browser. It shows the last saved version; unsaved edits are not included.</source>
        <translation>Открыть сохранённый файл в браузере по умолчанию. Показывается последняя сохранённая версия; несохранённые правки не учитываются.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open the saved file in your default browser</source>
        <translation>Открыть сохранённый файл в браузере по умолчанию</translation>
    </message>
    <message>
        <location line="+127"/>
        <source>untitled</source>
        <translation>без имени</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Markdown preview — %1</source>
        <translation>Просмотр Markdown — %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>HTML preview — %1</source>
        <translation>Просмотр HTML — %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Notebook — %1</source>
        <translation>Блокнот — %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>SQL notebook — %1</source>
        <translation>SQL-блокнот — %1</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>This file is too large to preview.</source>
        <translation>Файл слишком большой для просмотра.</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Scripts are off and nothing is loaded from the network. Use Open in browser to run the page.</source>
        <translation>Скрипты отключены, и ничего не загружается из сети. Чтобы запустить страницу, используйте «Открыть в браузере».</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>This file is too large for the full preview, so basic rendering is shown. Use Open in browser for the real page.</source>
        <translation>Файл слишком большой для полного просмотра, поэтому показана упрощённая отрисовка. Настоящая страница — через «Открыть в браузере».</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Basic rendering: modern CSS and scripts are not shown. Use Open in browser for the real page.</source>
        <translation>Упрощённая отрисовка: современный CSS и скрипты не отображаются. Настоящая страница — через «Открыть в браузере».</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Cannot render this notebook: %1</source>
        <translation>Не удалось отобразить блокнот: %1</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>HTML preview (basic) — %1</source>
        <translation>Просмотр HTML (упрощённый) — %1</translation>
    </message>
</context>
<context>
    <name>ProjectSearch</name>
    <message>
        <source>🔍 Project Search</source>
        <translation type="vanished">🔍 Поиск по проекту</translation>
    </message>
    <message>
        <location filename="../src/projectsearch.cpp" line="+810"/>
        <source>Error: %1</source>
        <translation>Ошибка: %1</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>Project Search</source>
        <translation>Поиск по проекту</translation>
    </message>
    <message>
        <location line="+31"/>
        <source>Close Project Search</source>
        <translation>Закрыть поиск по проекту</translation>
    </message>
    <message>
        <location line="+16"/>
        <location line="+16"/>
        <source>Stream search across file names + contents. Double-click a match to jump to that line.</source>
        <translation>Потоковый поиск по именам и содержимому файлов. Дважды щёлкните совпадение, чтобы перейти к этой строке.</translation>
    </message>
    <message>
        <location line="-5"/>
        <source>Stream search across file names + contents. Double-click a match to jump to that line.  ·  Each row shows match=N% — 100% means your full phrase is on that line; lower % means some of your words are missing.</source>
        <translation>Потоковый поиск по именам и содержимому файлов. Дважды щёлкните совпадение, чтобы перейти к этой строке.  ·  В каждой строке указано совп.=N%: 100% означает, что вся фраза есть в этой строке; меньший % означает, что некоторых слов нет.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Search any text — words, phrases like &quot;import os&quot;, or regex patterns…</source>
        <translation>Ищите любой текст: слова, фразы вроде &quot;import os&quot; или регулярные выражения…</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Folder:</source>
        <translation>Папка:</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Browse…</source>
        <translation>Обзор…</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Search in folder</source>
        <translation>Искать в папке</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Files:</source>
        <translation>Файлы:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>*.py, *.js, *.cpp  (empty = all files)</source>
        <translation>*.py, *.js, *.cpp  (пусто = все файлы)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Match case</source>
        <translation>Учитывать регистр</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Tick to make the search case-sensitive (Apple ≠ apple).
Default OFF — most casual searches don&apos;t care about case.</source>
        <translation>Отметьте, чтобы поиск учитывал регистр (Apple ≠ apple).
По умолчанию ВЫКЛ.: при обычном поиске регистр обычно не важен.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Whole word</source>
        <translation>Слово целиком</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Match the query only when it appears as a whole word — surrounded
by non-word characters (or start/end of line).

Example: &apos;log&apos; will match &apos;log(x)&apos; but NOT &apos;logger&apos; or &apos;catalog&apos;.</source>
        <translation>Находить запрос, только когда он встречается как целое слово, окружённое
символами, не входящими в слова (или началом/концом строки).

Пример: &apos;log&apos; найдёт &apos;log(x)&apos;, но НЕ &apos;logger&apos; или &apos;catalog&apos;.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Regex</source>
        <translation>Рег. выражения</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Interpret the query as a regular expression (PCRE-style).

Examples:
   \bclass\s+\w+   — class keyword followed by identifier
   TODO|FIXME|XXX    — any of three markers
   ^\s*import\s     — import statement at line start

When Regex is on, Whole word and Match all words are ignored —
the regex pattern is used verbatim.</source>
        <translation>Интерпретировать запрос как регулярное выражение (в стиле PCRE).

Примеры:
   \bclass\s+\w+   — ключевое слово class и идентификатор
   TODO|FIXME|XXX    — любой из трёх маркеров
   ^\s*import\s     — оператор import в начале строки

Когда включены «Рег. выражения», параметры «Слово целиком» и «Все слова» игнорируются —
регулярное выражение используется как есть.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Match all words</source>
        <translation>Все слова</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Default OFF — your query is searched as an exact phrase.

Tick this to split your query on whitespace and match files that
contain EVERY word, in any order, on any line.

Example: with this on, &apos;Create abcd&apos; matches &apos;CREATE OR ALTER
PROCEDURE sp_abcd&apos;.

Files containing the literal phrase you typed surface at the TOP
of the results; files with the words scattered separately appear
lower.

Ignored when Regex is on.</source>
        <translation>По умолчанию ВЫКЛ.: запрос ищется как точная фраза.

Отметьте, чтобы разбить запрос по пробелам и найти файлы,
содержащие КАЖДОЕ слово, в любом порядке и в любой строке.

Пример: при включённом параметре &apos;Create abcd&apos; найдёт &apos;CREATE OR ALTER
PROCEDURE sp_abcd&apos;.

Файлы, содержащие введённую фразу дословно, показываются ВВЕРХУ
результатов; файлы, где слова встречаются по отдельности, —
ниже.

Игнорируется, когда включены «Рег. выражения».</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Also match file names</source>
        <translation>Также искать в именах файлов</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>A file appears in the results if EITHER its name OR its contents
match the query. Tick this when you&apos;re not sure whether to search
by filename or by file body.

Example: &apos;utils&apos; will find utils.py (name match) AND any file that
mentions the word &apos;utils&apos; inside (content match).</source>
        <translation>Файл попадает в результаты, если с запросом совпадает ЛИБО его имя, ЛИБО
содержимое. Отметьте, если не уверены, искать ли
по имени файла или по его содержимому.

Пример: &apos;utils&apos; найдёт utils.py (совпадение имени) И любой файл,
в котором встречается слово &apos;utils&apos; (совпадение содержимого).</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Include binary files</source>
        <translation>Включать двоичные файлы</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>By default binary files (images, archives, compiled objects,
PDFs) are skipped for speed — they contain bytes that aren&apos;t
human-readable text. Tick to force-search them too (slow on
large media folders).</source>
        <translation>По умолчанию двоичные файлы (изображения, архивы, скомпилированные объекты,
PDF) пропускаются для скорости: в них байты, которые не являются
читаемым текстом. Отметьте, чтобы искать и в них (медленно в
больших папках с медиафайлами).</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Search</source>
        <translation>Найти</translation>
    </message>
    <message>
        <location line="+12"/>
        <location line="+490"/>
        <source>Cancel</source>
        <translation>Отмена</translation>
    </message>
    <message>
        <location line="-483"/>
        <source>Clear history</source>
        <translation>Очистить историю</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Remove every stacked search session</source>
        <translation>Удалить все накопленные сеансы поиска</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Enter a query to start.</source>
        <translation>Введите запрос, чтобы начать.</translation>
    </message>
    <message>
        <location line="+89"/>
        <source>Copy location (path:line:col)</source>
        <translation>Копировать расположение (путь:строка:столбец)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy full path</source>
        <translation>Копировать полный путь</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copy match line text</source>
        <translation>Копировать текст строки с совпадением</translation>
    </message>
    <message>
        <location line="+147"/>
        <source>⚠ Enter something to search for.</source>
        <translation>⚠ Введите, что искать.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>⚠ Folder does not exist: %1</source>
        <translation>⚠ Папка не существует: %1</translation>
    </message>
    <message>
        <location line="+51"/>
        <source>&quot;%1&quot;  %2 — searching… · %3 · %4</source>
        <translation>«%1»  %2 — поиск… · %3 · %4</translation>
    </message>
    <message numerus="yes">
        <location line="+142"/>
        <source>&lt;b&gt;Found %1 across %n file(s).&lt;/b&gt;</source>
        <extracomment>%1 = &quot;N match(es)&quot;.</extracomment>
        <translation>
            <numerusform>&lt;b&gt;Найдено %1 в %n файле.&lt;/b&gt;</numerusform>
            <numerusform>&lt;b&gt;Найдено %1 в %n файлах.&lt;/b&gt;</numerusform>
            <numerusform>&lt;b&gt;Найдено %1 в %n файлах.&lt;/b&gt;</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+332"/>
        <source>No matches — scanned %n file(s), %1 lines in %2.</source>
        <translation>
            <numerusform>Совпадений нет — просканирован %n файл, строк: %1 за %2.</numerusform>
            <numerusform>Совпадений нет — просканировано %n файла, строк: %1 за %2.</numerusform>
            <numerusform>Совпадений нет — просканировано %n файлов, строк: %1 за %2.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+9"/>
        <source>⏸ Stopped at user request — showing %1 across %n file(s) · %2 lines scanned · %3. Search again to see more results.</source>
        <extracomment>%1 = &quot;N match(es)&quot;.</extracomment>
        <translation>
            <numerusform>⏸ Остановлено по запросу пользователя — показано %1 в %n файле · просканировано строк: %2 · %3. Выполните поиск снова, чтобы увидеть больше результатов.</numerusform>
            <numerusform>⏸ Остановлено по запросу пользователя — показано %1 в %n файлах · просканировано строк: %2 · %3. Выполните поиск снова, чтобы увидеть больше результатов.</numerusform>
            <numerusform>⏸ Остановлено по запросу пользователя — показано %1 в %n файлах · просканировано строк: %2 · %3. Выполните поиск снова, чтобы увидеть больше результатов.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+7"/>
        <source>✓ %1 across %n file(s) · scanned %2, %3 lines in %4.</source>
        <extracomment>%1 = &quot;N match(es)&quot;, %2 = &quot;N file(s)&quot; scanned.</extracomment>
        <translation>
            <numerusform>✓ %1 в %n файле · просканировано строк: %3 в %2 за %4.</numerusform>
            <numerusform>✓ %1 в %n файлах · просканировано строк: %3 в %2 за %4.</numerusform>
            <numerusform>✓ %1 в %n файлах · просканировано строк: %3 в %2 за %4.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+30"/>
        <source>No matches · scanned %n file(s) in %1.</source>
        <translation>
            <numerusform>Совпадений нет · просканирован %n файл за %1.</numerusform>
            <numerusform>Совпадений нет · просканировано %n файла за %1.</numerusform>
            <numerusform>Совпадений нет · просканировано %n файлов за %1.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>Stopped at your request · kept %1 across %n file(s) · %2.</source>
        <extracomment>%1 = &quot;N match(es)&quot;.</extracomment>
        <translation>
            <numerusform>Остановлено по вашему запросу · сохранено %1 в %n файле · %2.</numerusform>
            <numerusform>Остановлено по вашему запросу · сохранено %1 в %n файлах · %2.</numerusform>
            <numerusform>Остановлено по вашему запросу · сохранено %1 в %n файлах · %2.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>Found %1 across %n file(s) in %2.</source>
        <extracomment>%1 = &quot;N match(es)&quot;.</extracomment>
        <translation>
            <numerusform>Найдено %1 в %n файле за %2.</numerusform>
            <numerusform>Найдено %1 в %n файлах за %2.</numerusform>
            <numerusform>Найдено %1 в %n файлах за %2.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;Found %1 matches across %n file(s).&lt;/b&gt;</source>
        <translation type="vanished">
            <numerusform>&lt;b&gt;Найдено совпадений: %1 в %n файле.&lt;/b&gt;</numerusform>
            <numerusform>&lt;b&gt;Найдено совпадений: %1 в %n файлах.&lt;/b&gt;</numerusform>
            <numerusform>&lt;b&gt;Найдено совпадений: %1 в %n файлах.&lt;/b&gt;</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="-385"/>
        <source>Scanned %1 of %2 files (%3%). %n file(s) still to go.&lt;br&gt;&lt;br&gt;Continuing may use 500&amp;nbsp;MB+ of RAM and take longer. What do you want to do?</source>
        <translation>
            <numerusform>Просканировано файлов: %1 из %2 (%3%). Остался %n файл.&lt;br&gt;&lt;br&gt;Продолжение может занять 500&amp;nbsp;МБ+ оперативной памяти и больше времени. Что сделать?</numerusform>
            <numerusform>Просканировано файлов: %1 из %2 (%3%). Осталось %n файла.&lt;br&gt;&lt;br&gt;Продолжение может занять 500&amp;nbsp;МБ+ оперативной памяти и больше времени. Что сделать?</numerusform>
            <numerusform>Просканировано файлов: %1 из %2 (%3%). Осталось %n файлов.&lt;br&gt;&lt;br&gt;Продолжение может занять 500&amp;nbsp;МБ+ оперативной памяти и больше времени. Что сделать?</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>⏸ Stopped at user request — showing %1 matches across %n file(s) · %2 lines scanned · %3. Search again to see more results.</source>
        <translation type="vanished">
            <numerusform>⏸ Остановлено по запросу пользователя — показано совпадений: %1 в %n файле · просканировано строк: %2 · %3. Выполните поиск снова, чтобы увидеть больше результатов.</numerusform>
            <numerusform>⏸ Остановлено по запросу пользователя — показано совпадений: %1 в %n файлах · просканировано строк: %2 · %3. Выполните поиск снова, чтобы увидеть больше результатов.</numerusform>
            <numerusform>⏸ Остановлено по запросу пользователя — показано совпадений: %1 в %n файлах · просканировано строк: %2 · %3. Выполните поиск снова, чтобы увидеть больше результатов.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>✓ %1 matches across %n file(s) · scanned %2 files, %3 lines in %4.</source>
        <translation type="vanished">
            <numerusform>✓ Совпадений: %1 в %n файле · просканировано файлов: %2, строк: %3 за %4.</numerusform>
            <numerusform>✓ Совпадений: %1 в %n файлах · просканировано файлов: %2, строк: %3 за %4.</numerusform>
            <numerusform>✓ Совпадений: %1 в %n файлах · просканировано файлов: %2, строк: %3 за %4.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+439"/>
        <source>&quot;%1&quot;  %2 — %3 · %4 · %5</source>
        <extracomment>Search history row: %1 query, %2 option flags, %3 hit summary, %4 time, %5 folder</extracomment>
        <translation>«%1»  %2 — %3 · %4 · %5</translation>
    </message>
    <message>
        <source>🔎  &quot;%1&quot;  %2 — searching… · %3 · %4</source>
        <translation type="vanished">🔎  &quot;%1&quot;  %2 — поиск… · %3 · %4</translation>
    </message>
    <message>
        <location line="-551"/>
        <source>Walking folder tree — 0 files discovered (0%)…</source>
        <translation>Обход дерева папок — найдено файлов: 0 (0%)…</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>Cancelling… (stopping worker threads)</source>
        <translation>Отмена… (остановка рабочих потоков)</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>⚠ Found %1+ matches — scan is wide. Hit Cancel anytime or narrow your query.</source>
        <translation>⚠ Найдено совпадений: %1+ — охват поиска широк. Нажмите «Отмена» в любой момент или уточните запрос.</translation>
    </message>
    <message numerus="yes">
        <location line="+12"/>
        <source>%n match(es)</source>
        <translation>
            <numerusform>%n совпадение</numerusform>
            <numerusform>%n совпадения</numerusform>
            <numerusform>%n совпадений</numerusform>
        </translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Project Search — large result set</source>
        <translation>Поиск по проекту — много результатов</translation>
    </message>
    <message>
        <source>&lt;b&gt;Found %1 matches across %2 file(s).&lt;/b&gt;</source>
        <translation type="vanished">&lt;b&gt;Найдено совпадений: %1, файлов: %2.&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Scanned %1 of %2 files (%3%). %4 file(s) still to go.&lt;br&gt;&lt;br&gt;Continuing may use 500&amp;nbsp;MB+ of RAM and take longer. What do you want to do?</source>
        <translation type="vanished">Просканировано файлов: %1 из %2 (%3%). Осталось файлов: %4.&lt;br&gt;&lt;br&gt;Продолжение может занять 500&amp;nbsp;МБ+ оперативной памяти и больше времени. Что сделать?</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Continue (find more)</source>
        <translation>Продолжить (искать дальше)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Show me these</source>
        <translation>Показать найденное</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>▶ Continuing past %1 matches — full scan in progress.</source>
        <translation>▶ Продолжение после %1 совпадений — идёт полное сканирование.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>⏸ Stopping at your request — wrapping up worker threads… (%1 matches kept)</source>
        <translation>⏸ Остановка по вашему запросу — завершение рабочих потоков… (сохранено совпадений: %1)</translation>
    </message>
    <message>
        <location line="+46"/>
        <source>filename matches query</source>
        <translation>имя файла совпадает с запросом</translation>
    </message>
    <message>
        <location line="+66"/>
        <source>match=%1%</source>
        <extracomment>Relevance badge on a search result row; %1 = percentage, right-aligned</extracomment>
        <translation>совп.=%1%</translation>
    </message>
    <message>
        <location line="+93"/>
        <source>%1 ms</source>
        <translation>%1 мс</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>%1 s</source>
        <translation>%1 с</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>%1 min %2 s</source>
        <translation>%1 мин %2 с</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 h %2 min %3 s</source>
        <translation>%1 ч %2 мин %3 с</translation>
    </message>
    <message>
        <source>No matches — scanned %1 files, %2 lines in %3.</source>
        <translation type="vanished">Совпадений нет — просканировано файлов: %1, строк: %2 за %3.</translation>
    </message>
    <message>
        <source>⏸ Stopped at user request — showing %1 matches across %2 file(s) · %3 lines scanned · %4. Search again to see more results.</source>
        <translation type="vanished">⏸ Остановлено по запросу пользователя — показано совпадений: %1, файлов: %2 · просканировано строк: %3 · %4. Выполните поиск снова, чтобы увидеть больше результатов.</translation>
    </message>
    <message>
        <source>✓ %1 matches across %2 file(s) · scanned %3 files, %4 lines in %5.</source>
        <translation type="vanished">✓ Совпадений: %1, файлов: %2 · просканировано файлов: %3, строк: %4 за %5.</translation>
    </message>
    <message>
        <location line="+117"/>
        <source>Notepatra — Project Search</source>
        <translation>Notepatra — Поиск по проекту</translation>
    </message>
    <message>
        <source>No matches · scanned %1 files in %2.</source>
        <translation type="vanished">Совпадений нет · просканировано файлов: %1 за %2.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Notepatra — Project Search (partial)</source>
        <translation>Notepatra — Поиск по проекту (частично)</translation>
    </message>
    <message>
        <source>Stopped at your request · kept %1 matches across %2 files · %3.</source>
        <translation type="vanished">Остановлено по вашему запросу · сохранено совпадений: %1, файлов: %2 · %3.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Notepatra — Project Search done</source>
        <translation>Notepatra — Поиск по проекту завершён</translation>
    </message>
    <message>
        <source>Found %1 matches across %2 files in %3.</source>
        <translation type="vanished">Найдено совпадений: %1, файлов: %2, время: %3.</translation>
    </message>
    <message>
        <location line="+49"/>
        <source>no hits</source>
        <translation>нет совпадений</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 in %2</source>
        <comment>search hit summary: %1 = N hit(s), %2 = M file(s)</comment>
        <translation>%1 в %2</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n hit(s)</source>
        <translation>
            <numerusform>%n совпадение</numerusform>
            <numerusform>%n совпадения</numerusform>
            <numerusform>%n совпадений</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="-454"/>
        <location line="+455"/>
        <source>%n file(s)</source>
        <translation>
            <numerusform>%n файле</numerusform>
            <numerusform>%n файлах</numerusform>
            <numerusform>%n файлах</numerusform>
        </translation>
    </message>
    <message>
        <source>🔎  &quot;%1&quot;  %2 — %3 · %4 · %5</source>
        <extracomment>Search history row: %1 query, %2 option flags, %3 hit summary, %4 time, %5 folder</extracomment>
        <translation type="vanished">🔎  &quot;%1&quot;  %2 — %3 · %4 · %5</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Walking folder tree — %1 files discovered · %2 elapsed</source>
        <translation>Обход дерева папок — найдено файлов: %1 · прошло %2</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Searching — %1 / %2 files (%3%) · %4 lines · %5 matches · %6 elapsed</source>
        <translation>Поиск — файлов: %1 / %2 (%3%) · строк: %4 · совпадений: %5 · прошло %6</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>
· current: %1</source>
        <translation>
· текущий: %1</translation>
    </message>
</context>
<context>
    <name>ProjectSearchWorker</name>
    <message>
        <location line="-1812"/>
        <source>Invalid regex: %1</source>
        <translation>Недопустимое регулярное выражение: %1</translation>
    </message>
</context>
<context>
    <name>RestClient</name>
    <message>
        <location filename="../src/restclient.cpp" line="+103"/>
        <source>REST Client</source>
        <translation>REST-клиент</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Environment:</source>
        <translation>Окружение:</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+408"/>
        <source>No environment</source>
        <translation>Без окружения</translation>
    </message>
    <message>
        <location line="-407"/>
        <location line="+413"/>
        <source>Environments come from http-client.env.json, and http-client.private.env.json for secrets, next to the .http file.</source>
        <translation>Окружения берутся из http-client.env.json и, для секретов, из http-client.private.env.json рядом с файлом .http.</translation>
    </message>
    <message>
        <location line="-393"/>
        <source>https://api.example.com/users  or  {{baseUrl}}/users</source>
        <translation>https://api.example.com/users  или  {{baseUrl}}/users</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Send</source>
        <translation>Отправить</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Cancel</source>
        <translation>Отмена</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Stop the request that is running</source>
        <translation>Остановить выполняющийся запрос</translation>
    </message>
    <message>
        <location line="+14"/>
        <location line="+41"/>
        <source>Headers</source>
        <translation>Заголовки</translation>
    </message>
    <message>
        <location line="-37"/>
        <source>{
  &quot;name&quot;: &quot;Asha&quot;,
  &quot;role&quot;: &quot;admin&quot;
}

For POST/PUT/PATCH requests. {{variables}} work here too.</source>
        <translation>{
  &quot;name&quot;: &quot;Asha&quot;,
  &quot;role&quot;: &quot;admin&quot;
}

Для запросов POST/PUT/PATCH. {{variables}} здесь тоже работают.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+34"/>
        <source>Body</source>
        <translation>Тело</translation>
    </message>
    <message>
        <location line="-28"/>
        <location line="+1005"/>
        <source>Import cURL</source>
        <translation>Импорт cURL</translation>
    </message>
    <message>
        <location line="-1004"/>
        <source>Fill the request from a pasted curl command</source>
        <translation>Заполнить запрос из вставленной команды curl</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy as cURL</source>
        <translation>Копировать как cURL</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy this request as a curl command. {{variables}} stay unexpanded so tokens are not put on the clipboard.</source>
        <translation>Копировать этот запрос как команду curl. {{variables}} не раскрываются, чтобы токены не попали в буфер обмена.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Response will appear here.</source>
        <translation>Здесь появится ответ.</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Open in tab</source>
        <translation>Открыть во вкладке</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open the whole response body in a new editor tab</source>
        <translation>Открыть всё тело ответа в новой вкладке редактора</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save…</source>
        <translation>Сохранить…</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save the raw response bytes to a file</source>
        <translation>Сохранить исходные байты ответа в файл</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy</source>
        <translation>Копировать</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy the text shown below</source>
        <translation>Копировать текст, показанный ниже</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Set a method and URL, or press Send Request (%1) in a .http file. The response body shows here; JSON is pretty-printed.</source>
        <translation>Укажите метод и URL или нажмите «Отправить запрос» (%1) в файле .http. Здесь отображается тело ответа; JSON форматируется для удобства чтения.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Status line and response headers.</source>
        <translation>Строка состояния и заголовки ответа.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>History</source>
        <translation>История</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Double-click to load a request, then press Send. Secret header values are saved as &lt;redacted&gt;; fill them in before re-sending.</source>
        <translation>Дважды щёлкните, чтобы загрузить запрос, затем нажмите «Отправить». Секретные значения заголовков сохраняются как &lt;redacted&gt;; заполните их перед повторной отправкой.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Clear history</source>
        <translation>Очистить историю</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Time</source>
        <translation>Время</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Method</source>
        <translation>Метод</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>URL</source>
        <translation>URL</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Status</source>
        <translation>Состояние</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>ms</source>
        <translation>мс</translation>
    </message>
    <message>
        <location line="+263"/>
        <source>Environment file problem: %1</source>
        <translation>Ошибка файла окружения: %1</translation>
    </message>
    <message>
        <location line="+10"/>
        <location line="+21"/>
        <location line="+682"/>
        <source>A request is still running. Cancel it first.</source>
        <translation>Запрос ещё выполняется. Сначала отмените его.</translation>
    </message>
    <message>
        <location line="-698"/>
        <location line="+22"/>
        <source>Not sent</source>
        <translation>Не отправлено</translation>
    </message>
    <message>
        <location line="-22"/>
        <source>The selection has no request line (METHOD URL).</source>
        <translation>В выделенном фрагменте нет строки запроса (METHOD URL).</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>There is no request at line %1. Put the caret inside a request block (between ### lines).</source>
        <translation>В строке %1 нет запроса. Поместите курсор внутрь блока запроса (между строками ###).</translation>
    </message>
    <message numerus="yes">
        <location line="+207"/>
        <source>Not sent: undefined variable(s) %1</source>
        <extracomment>%1 = the variable name(s), comma-separated; the count picks the plural form</extracomment>
        <translation>
            <numerusform>Не отправлено: не определена переменная %1</numerusform>
            <numerusform>Не отправлено: не определены переменные %1</numerusform>
            <numerusform>Не отправлено: не определены переменные %1</numerusform>
        </translation>
    </message>
    <message>
        <location line="-40"/>
        <source>Enter a URL first.</source>
        <translation>Сначала введите URL.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Not sent: fill in the &lt;redacted&gt; values</source>
        <translation>Не отправлено: заполните значения &lt;redacted&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>History never stores secrets. Replace each &lt;redacted&gt; value in the URL, headers or body (or use a {{variable}}), or paste back a body history did not keep, and press Send again.</source>
        <translation>История никогда не хранит секреты. Замените каждое значение &lt;redacted&gt; в URL, заголовках или теле (или используйте {{variable}}) либо вставьте тело, которое история не сохранила, и снова нажмите «Отправить».</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Not sent: body from a file</source>
        <translation>Не отправлено: тело из файла</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>A body read from a file (%1) is not supported. Paste the body into the Body tab instead.</source>
        <translation>Тело, читаемое из файла (%1), не поддерживается. Вставьте тело на вкладку «Тело».</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Define variables with @name = value in the .http file, or in http-client.env.json / http-client.private.env.json next to it and pick that environment above.</source>
        <translation>Задайте переменные как @name = value в файле .http или в http-client.env.json / http-client.private.env.json рядом с ним и выберите это окружение выше.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>%1 refers back to itself. Define variables with @name = value in the .http file, or in http-client.env.json / http-client.private.env.json next to it and pick that environment above.</source>
        <translation>%1 ссылается сама на себя. Задайте переменные как @name = value в файле .http или в http-client.env.json / http-client.private.env.json рядом с ним и выберите это окружение выше.</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Not sent: unsupported URL</source>
        <translation>Не отправлено: неподдерживаемый URL</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Only http:// and https:// URLs can be sent.</source>
        <translation>Отправлять можно только URL http:// и https://.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Not sent: invalid URL</source>
        <translation>Не отправлено: недопустимый URL</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>Sending…</source>
        <translation>Отправка…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 %2
Sending…</source>
        <translation>%1 %2
Отправка…</translation>
    </message>
    <message>
        <location line="+44"/>
        <source>Timed out after %1 s</source>
        <translation>Время ожидания истекло через %1 с</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Stopped: response larger than %1</source>
        <translation>Остановлено: ответ больше %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Cancelled</source>
        <translation>Отменено</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>Redirect not followed. Location: %1</source>
        <translation>Перенаправление не выполнено. Location: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+47"/>
        <source>Error</source>
        <translation>Ошибка</translation>
    </message>
    <message>
        <location line="-42"/>
        <source>DNS lookup failed: check the URL or your network.</source>
        <translation>Ошибка DNS-запроса: проверьте URL или сетевое подключение.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Connection refused: nothing is listening on that port.</source>
        <translation>В соединении отказано: на этом порту ничего не прослушивается.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>TLS handshake failed: invalid, expired or self-signed certificate. Certificate errors are never ignored.</source>
        <translation>Ошибка TLS-рукопожатия: недействительный, просроченный или самоподписанный сертификат. Ошибки сертификатов никогда не игнорируются.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>TLS: %1</source>
        <extracomment>%1 lists the TLS errors Qt reported, separated by semicolons.</extracomment>
        <translation>Ошибки TLS: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>No response.</source>
        <translation>Нет ответа.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Binary response, %1 bytes%2. Use Save… to keep it.</source>
        <translation>Двоичный ответ, байт: %1%2. Используйте «Сохранить…», чтобы сохранить его.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Showing the first %1 of %2. Open in tab or Save… gets the whole response.</source>
        <translation>Показаны первые %1 из %2. «Открыть во вкладке» или «Сохранить…» дают весь ответ.</translation>
    </message>
    <message>
        <location line="+75"/>
        <source>Binary response: not shown as text. Use Save… to keep it.</source>
        <translation>Двоичный ответ: не отображается как текст. Используйте «Сохранить…», чтобы сохранить его.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The response has no body.</source>
        <translation>У ответа нет тела.</translation>
    </message>
    <message>
        <location line="+68"/>
        <source>All Files (*)</source>
        <translation>Все файлы (*)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>%1 files (*.%2);;All Files (*)</source>
        <translation>Файлы %1 (*.%2);;Все файлы (*)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save Response</source>
        <translation>Сохранить ответ</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Saved %1 bytes to %2</source>
        <translation>Сохранено байт: %1 в %2</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Could not save: %1</source>
        <translation>Не удалось сохранить: %1</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Import failed</source>
        <translation>Ошибка импорта</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Imported from cURL. Press Send to run it.</source>
        <translation>Импортировано из cURL. Нажмите «Отправить», чтобы выполнить.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Copied as cURL. {{variables}} are left unexpanded so tokens are not put on the clipboard.</source>
        <translation>Скопировано как cURL. {{variables}} не раскрываются, чтобы токены не попали в буфер обмена.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copied as cURL.</source>
        <translation>Скопировано как cURL.</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Paste a curl command (bash or Windows cmd). Files (-d @file) are never read, and -k does not turn certificate checks off.</source>
        <translation>Вставьте команду curl (bash или cmd Windows). Файлы (-d @file) никогда не читаются, а -k не отключает проверку сертификатов.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Import</source>
        <translation>Импорт</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>Loaded from history. Press Send to run it again.</source>
        <translation>Загружено из истории. Нажмите «Отправить», чтобы выполнить снова.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Values marked &lt;redacted&gt; were not saved; fill them in before sending.</source>
        <translation>Значения, помеченные &lt;redacted&gt;, не были сохранены; заполните их перед отправкой.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>History did not keep this body (too large, or not text); paste it in before sending.</source>
        <translation>История не сохранила это тело (слишком большое или не текст); вставьте его перед отправкой.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Ready</source>
        <translation>Готово</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Could not clear history: %1</source>
        <translation>Не удалось очистить историю: %1</translation>
    </message>
</context>
<context>
    <name>RustCore</name>
    <message>
        <location filename="../src/rustbridge.cpp" line="+346"/>
        <source>Line and column numbers refer to the text before the fix; Show Diff shows both sides.</source>
        <translation>Номера строк и столбцов относятся к тексту до исправления; «Показать различия» показывает обе стороны.</translation>
    </message>
</context>
<context>
    <name>SearchResultsPanel</name>
    <message>
        <location filename="../src/searchresults.cpp" line="+99"/>
        <source>  Search Results</source>
        <translation>  Результаты поиска</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Close Search Results</source>
        <translation>Закрыть результаты поиска</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Clear</source>
        <translation>Очистить</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Clear all stacked search sessions (and on-disk history)</source>
        <translation>Очистить все накопленные сеансы поиска (и историю на диске)</translation>
    </message>
    <message>
        <location line="+91"/>
        <source>&amp;Open</source>
        <translation>&amp;Открыть</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&amp;Copy</source>
        <translation>&amp;Копировать</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy &amp;Path</source>
        <translation>Копировать &amp;путь</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&amp;Expand all</source>
        <translation>&amp;Развернуть все</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Co&amp;llapse all</source>
        <translation>&amp;Свернуть все</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Select &amp;All</source>
        <translation>&amp;Выделить всё</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Clea&amp;r all sessions</source>
        <translation>Оч&amp;истить все сеансы</translation>
    </message>
    <message>
        <location line="+171"/>
        <source>Search &quot;%1&quot; — searching… · %2</source>
        <extracomment>Search results session row: %1 = search term, %2 = time of day.</extracomment>
        <translation>Поиск «%1» — идёт поиск… · %2</translation>
    </message>
    <message>
        <location line="+45"/>
        <source>Search &quot;%1&quot; — %2 · %3</source>
        <extracomment>Search results session row: %1 = search term, %2 = hit summary, %3 = time of day.</extracomment>
        <translation>Поиск «%1» — %2 · %3</translation>
    </message>
    <message>
        <source>Clear &amp;all sessions</source>
        <translation type="vanished">Оч&amp;истить все сеансы</translation>
    </message>
    <message>
        <source>🔎  Search &quot;%1&quot; — searching… · %2</source>
        <extracomment>Search results session row: %1 = search term, %2 = time of day.</extracomment>
        <translation type="vanished">🔎  Поиск &quot;%1&quot; — идёт поиск… · %2</translation>
    </message>
    <message>
        <location line="-6"/>
        <source>no hits</source>
        <translation>нет совпадений</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 in %2</source>
        <comment>search hit summary: %1 = N hit(s), %2 = M file(s)</comment>
        <translation>%1 в %2</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n hit(s)</source>
        <translation>
            <numerusform>%n совпадение</numerusform>
            <numerusform>%n совпадения</numerusform>
            <numerusform>%n совпадений</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n file(s)</source>
        <translation>
            <numerusform>%n файле</numerusform>
            <numerusform>%n файлах</numerusform>
            <numerusform>%n файлах</numerusform>
        </translation>
    </message>
    <message>
        <source>🔎  Search &quot;%1&quot; — %2 · %3</source>
        <extracomment>Search results session row: %1 = search term, %2 = hit summary, %3 = time of day.</extracomment>
        <translation type="vanished">🔎  Поиск &quot;%1&quot; — %2 · %3</translation>
    </message>
    <message numerus="yes">
        <location line="+24"/>
        <source>  %1 (%n hit(s))</source>
        <extracomment>Search results file row: %1 = file name, %n = number of hits.</extracomment>
        <translation>
            <numerusform>  %1 (%n совпадение)</numerusform>
            <numerusform>  %1 (%n совпадения)</numerusform>
            <numerusform>  %1 (%n совпадений)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+30"/>
        <source>  Line %1:	%2</source>
        <extracomment>Search results match row: %1 = line number, %2 = the line&apos;s text.</extracomment>
        <translation>  Строка %1:	%2</translation>
    </message>
</context>
<context>
    <name>Shortcuts</name>
    <message>
        <location filename="../src/shortcut_hints.h" line="+117"/>
        <source>%1 or %2</source>
        <extracomment>Two keyboard shortcuts that do the same thing, e.g. &quot;Ctrl+Q or Ctrl+Shift+A&quot;.</extracomment>
        <translation>%1 или %2</translation>
    </message>
</context>
<context>
    <name>SqlFmtPanel</name>
    <message>
        <location filename="../src/sqlfmtpanel.cpp" line="-314"/>
        <source>SQL Formatter</source>
        <translation>SQL-форматировщик</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Dialect:</source>
        <translation>Диалект:</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>UPPERCASE keywords</source>
        <translation>Ключевые слова ПРОПИСНЫМИ</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Indent:</source>
        <translation>Отступ:</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Format</source>
        <translation>Форматировать</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Claude-style expanded formatting — one column per line, JOINs aligned, WHERE predicates stacked, CASE/WHEN expanded.</source>
        <translation>Развёрнутое форматирование в стиле Claude — один столбец на строку, выровненные JOIN, предикаты WHERE друг под другом, раскрытые CASE/WHEN.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Compact</source>
        <translation>Компактно</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Compact / one-line-where-possible. Short queries stay on a single line; long ones break only at major clauses (SELECT / FROM / WHERE / GROUP BY).</source>
        <translation>Компактно / в одну строку, где возможно. Короткие запросы остаются в одной строке; длинные разбиваются только на основных предложениях (SELECT / FROM / WHERE / GROUP BY).</translation>
    </message>
    <message>
        <location line="+7"/>
        <location line="+445"/>
        <location line="+37"/>
        <source>AI Fix (Ollama)</source>
        <translation>ИИ-исправление (Ollama)</translation>
    </message>
    <message>
        <location line="-479"/>
        <source>Ask a local LLM to fix SQL syntax errors (preserves intent).</source>
        <translation>Попросить локальную LLM исправить синтаксические ошибки SQL (смысл сохраняется).</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Copy Output</source>
        <translation>Копировать результат</translation>
    </message>
    <message>
        <source>💡 Paste SQL into the panel below, choose dialect, click Format</source>
        <translation type="vanished">💡 Вставьте SQL в панель ниже, выберите диалект и нажмите «Форматировать»</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Paste SQL into the panel below, choose dialect, click Format</source>
        <translation>Вставьте SQL в панель ниже, выберите диалект и нажмите «Форматировать»</translation>
    </message>
    <message>
        <location line="+36"/>
        <source>Dialect: %1 — keyword set updated</source>
        <translation>Диалект: %1 — набор ключевых слов обновлён</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Nothing to copy — panel is empty</source>
        <translation>Нечего копировать — панель пуста</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>✓ Copied %1 chars to clipboard</source>
        <translation>✓ Скопировано символов в буфер обмена: %1</translation>
    </message>
    <message>
        <location line="+124"/>
        <location line="+42"/>
        <location line="+142"/>
        <source>Empty input — paste SQL into the panel below first</source>
        <translation>Пустой ввод — сначала вставьте SQL в панель ниже</translation>
    </message>
    <message>
        <location line="-179"/>
        <source>Formatting %1 chars (%2)...</source>
        <extracomment>%1 is a character count, %2 the SQL dialect name.</extracomment>
        <translation>Форматирование, символов: %1 (%2)...</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>✗ Format failed: %1</source>
        <translation>✗ Ошибка форматирования: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>✗ Format failed (unknown error)</source>
        <translation>✗ Ошибка форматирования (неизвестная ошибка)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✗ Formatter returned empty output</source>
        <translation>✗ Форматировщик вернул пустой результат</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>✓ Formatted — %1 chars, %2 lines</source>
        <translation>✓ Отформатировано — символов: %1, строк: %2</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Compacting %1 chars (%2)...</source>
        <extracomment>%1 is a character count, %2 the SQL dialect name.</extracomment>
        <translation>Сжатие, символов: %1 (%2)...</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>✗ Compact failed: %1</source>
        <translation>✗ Ошибка компактного форматирования: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>✗ Compact failed (unknown error)</source>
        <translation>✗ Ошибка компактного форматирования (неизвестная ошибка)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✗ Compact formatter returned empty output</source>
        <translation>✗ Компактный форматировщик вернул пустой результат</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>✓ Compact — %1 chars, %2 lines</source>
        <translation>✓ Компактно — символов: %1, строк: %2</translation>
    </message>
    <message>
        <location line="+122"/>
        <source>Ollama not running — start it: ollama serve</source>
        <translation>Ollama не запущена — запустите её: ollama serve</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>-- Ollama is not running.
-- Setup:
--   1. Install:  curl -fsSL https://ollama.com/install.sh | sh
--   2. Pull:     ollama pull qwen2.5-coder:7b
--   3. Start:    ollama serve
--   4. Click AI Fix again
</source>
        <extracomment>Shown as SQL comments in the output pane; keep the leading &quot;--&quot; on every line.</extracomment>
        <translation>-- Ollama не запущена.
-- Настройка:
--   1. Установка:  curl -fsSL https://ollama.com/install.sh | sh
--   2. Модель:     ollama pull qwen2.5-coder:7b
--   3. Запуск:     ollama serve
--   4. Снова нажмите «ИИ-исправление»
</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>No models installed — run: ollama pull qwen2.5-coder:7b</source>
        <translation>Модели не установлены — выполните: ollama pull qwen2.5-coder:7b</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Calling Ollama (%1)…</source>
        <translation>Обращение к Ollama (%1)…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>AI Fixing…</source>
        <translation>ИИ-исправление…</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>AI Fixing… (%1 chars)</source>
        <translation>ИИ-исправление… (символов: %1)</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>AI fix returned empty output — try a different model</source>
        <translation>ИИ-исправление вернуло пустой результат — попробуйте другую модель</translation>
    </message>
    <message numerus="yes">
        <location line="+25"/>
        <source>Fixed in %1 s with %2 char(s) changed</source>
        <extracomment>%1 is seconds, %2 a signed character delta such as +12 or -3.</extracomment>
        <translation>
            <numerusform>Исправлено за %1 с, изменён %2 символ</numerusform>
            <numerusform>Исправлено за %1 с, изменено %2 символа</numerusform>
            <numerusform>Исправлено за %1 с, изменено %2 символов</numerusform>
        </translation>
    </message>
    <message>
        <location line="+9"/>
        <source>AI fix failed: %1</source>
        <translation>Ошибка ИИ-исправления: %1</translation>
    </message>
</context>
<context>
    <name>SqlNotebookWidget</name>
    <message numerus="yes">
        <location filename="../src/sql_notebook.cpp" line="-537"/>
        <source>... (%n more lines)</source>
        <extracomment>Shown under a cut-off SQL cell preview; %n is the number of hidden lines.</extracomment>
        <translation>
            <numerusform>... (ещё %n строка)</numerusform>
            <numerusform>... (ещё %n строки)</numerusform>
            <numerusform>... (ещё %n строк)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+109"/>
        <source>Connection the cells run against</source>
        <translation>Подключение, к которому выполняются ячейки</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Allow writes</source>
        <translation>Разрешить запись</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Let cells run statements that change data. Always on for the temporary scratch databases.</source>
        <translation>Разрешить ячейкам выполнять инструкции, изменяющие данные. Для временных баз данных-черновиков всегда включено.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Run All</source>
        <translation>Выполнить все</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Stop</source>
        <translation>Остановить</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Tip: add -- %% lines to split this file into cells</source>
        <translation>Совет: добавьте строки -- %%, чтобы разбить этот файл на ячейки</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Without -- %% lines, %1 runs the statement under the cursor.</source>
        <translation>Без строк -- %% сочетание %1 выполняет инструкцию под курсором.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>No SQL cells yet. Split the file into cells with lines containing -- %%</source>
        <translation>Ячеек SQL пока нет. Разбейте файл на ячейки строками, содержащими -- %%</translation>
    </message>
    <message>
        <source>Timed out after %1 s.</source>
        <translation type="vanished">Время ожидания истекло через %1 с.</translation>
    </message>
    <message>
        <source>Timed out after %1 ms.</source>
        <translation type="vanished">Время ожидания истекло через %1 мс.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>%1 s</source>
        <translation>%1 с</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>%1 ms</source>
        <translation>%1 мс</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Timed out after %1 before the statement started; the cell did not run.</source>
        <translation>Время ожидания (%1) истекло до начала инструкции; ячейка не выполнена.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Waited %1 for %2; the cell did not run. Run it again when that has finished.</source>
        <translation>Прошло %1 в ожидании, пока освободится %2; ячейка не выполнена. Запустите её снова, когда это завершится.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Timed out after %1.</source>
        <translation>Время ожидания истекло через %1.</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>Scratch (SQLite, temporary)</source>
        <translation>Черновик (SQLite, временная)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Scratch (DuckDB, temporary)</source>
        <translation>Черновик (DuckDB, временная)</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>The selected connection no longer exists.</source>
        <translation>Выбранное подключение больше не существует.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Could not create a temporary folder for the scratch database.</source>
        <translation>Не удалось создать временную папку для базы данных-черновика.</translation>
    </message>
    <message>
        <location line="+119"/>
        <source>[%1] Notes</source>
        <translation>[%1] Заметки</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>[%1] SQL</source>
        <translation>[%1] SQL-код</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Run</source>
        <translation>Выполнить</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Run this cell (%1 in the editor; %2 runs and moves to the next cell)</source>
        <translation>Выполнить эту ячейку (%1 в редакторе; %2 выполняет и переходит к следующей ячейке)</translation>
    </message>
    <message>
        <location line="+57"/>
        <source>Running...</source>
        <translation>Выполнение...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Waiting for %1. The cell runs when that has finished.</source>
        <translation>Ожидание, пока освободится %1. Ячейка будет выполнена, когда это завершится.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>(stale: the cell changed since this run) %1</source>
        <translation>(устарело: ячейка изменилась после этого запуска) %1</translation>
    </message>
    <message>
        <location line="+70"/>
        <location line="+87"/>
        <source>Error: %1</source>
        <translation>Ошибка: %1</translation>
    </message>
    <message>
        <location line="-43"/>
        <source>The database may still finish the query in the background; its result is discarded.</source>
        <translation>База данных может всё же завершить запрос в фоновом режиме; его результат будет отброшен.</translation>
    </message>
    <message numerus="yes">
        <location line="+28"/>
        <source>%n row(s) in %1 ms (truncated: showing the first %2 rows)</source>
        <translation>
            <numerusform>%n строка за %1 мс (усечено: показано первых строк: %2)</numerusform>
            <numerusform>%n строки за %1 мс (усечено: показано первых строк: %2)</numerusform>
            <numerusform>%n строк за %1 мс (усечено: показано первых строк: %2)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n row(s) in %1 ms</source>
        <translation>
            <numerusform>%n строка за %1 мс</numerusform>
            <numerusform>%n строки за %1 мс</numerusform>
            <numerusform>%n строк за %1 мс</numerusform>
        </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Done in %1 ms</source>
        <translation>Готово за %1 мс</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+101"/>
        <source>Stopped.</source>
        <translation>Остановлено.</translation>
    </message>
    <message>
        <location line="-99"/>
        <source>Error: read-only connection. This statement changes data or is not a single statement; tick &quot;Allow writes&quot; to run it.</source>
        <translation>Ошибка: подключение только для чтения. Эта инструкция изменяет данные или не является одиночной инструкцией; отметьте «Разрешить запись», чтобы выполнить её.</translation>
    </message>
    <message>
        <location line="+72"/>
        <source>Statement at line %1: </source>
        <translation>Инструкция в строке %1: </translation>
    </message>
</context>
<context>
    <name>TabManager</name>
    <message>
        <location filename="../src/tabmanager.cpp" line="+147"/>
        <source>Close</source>
        <translation>Закрыть</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Close Multiple</source>
        <translation>Закрыть несколько</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close All BUT This</source>
        <translation>Закрыть все, кроме текущей</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close All to the Left</source>
        <translation>Закрыть все слева</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close All to the Right</source>
        <translation>Закрыть все справа</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close All</source>
        <translation>Закрыть все</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Save</source>
        <translation>Сохранить</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save As...</source>
        <translation>Сохранить как...</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Rename...</source>
        <translation>Переименовать...</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Copy Full Path</source>
        <translation>Копировать полный путь</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy Filename</source>
        <translation>Копировать имя файла</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy Directory Path</source>
        <translation>Копировать путь к папке</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Open Containing Folder</source>
        <translation>Открыть папку с файлом</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open Terminal Here</source>
        <translation>Открыть терминал здесь</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Read-Only</source>
        <translation>Только чтение</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Apply Color to Tab</source>
        <translation>Цвет вкладки</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Red</source>
        <translation>Красный</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Orange</source>
        <translation>Оранжевый</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Yellow</source>
        <translation>Жёлтый</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Green</source>
        <translation>Зелёный</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Blue</source>
        <translation>Синий</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Purple</source>
        <translation>Фиолетовый</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Pink</source>
        <translation>Розовый</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Custom Color...</source>
        <translation>Другой цвет...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Pick Tab Color</source>
        <translation>Выбор цвета вкладки</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Remove Color</source>
        <translation>Убрать цвет</translation>
    </message>
</context>
<context>
    <name>TerminalWidget</name>
    <message>
        <location filename="../src/terminal.cpp" line="+344"/>
        <source>Terminal</source>
        <translation>Терминал</translation>
    </message>
    <message>
        <location line="+465"/>
        <source>Type a command and press Enter…</source>
        <translation>Введите команду и нажмите Enter…</translation>
    </message>
    <message>
        <location line="-426"/>
        <source>Stop</source>
        <translation>Остановить</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Terminate the running command</source>
        <translation>Прервать выполняющуюся команду</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copy Output</source>
        <translation>Копировать вывод</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy everything this terminal has printed</source>
        <translation>Скопировать всё, что вывел этот терминал</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>&lt;br&gt;&lt;span style=&apos;color:#808080;&apos;&gt;[exit %1]&lt;/span&gt;&lt;br&gt;</source>
        <translation>&lt;br&gt;&lt;span style=&apos;color:#808080;&apos;&gt;[код выхода %1]&lt;/span&gt;&lt;br&gt;</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Terminal — %1</source>
        <translation>Терминал — %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;span style=&apos;color:#4EC9B0;&apos;&gt;Notepatra Terminal&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#4EC9B0;&apos;&gt;Терминал Notepatra&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;span style=&apos;color:#808080;&apos;&gt;Shell: &lt;b&gt;%1&lt;/b&gt; &amp;nbsp; · &amp;nbsp; %2&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#808080;&apos;&gt;Оболочка: &lt;b&gt;%1&lt;/b&gt; &amp;nbsp; · &amp;nbsp; %2&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&lt;span style=&apos;color:#808080;&apos;&gt;Type commands below. cd, clear, and any %1 syntax work.&lt;/span&gt;
</source>
        <extracomment>%1 = shell name (bash, zsh, pwsh...); &quot;cd&quot; and &quot;clear&quot; are commands, keep them</extracomment>
        <translation>&lt;span style=&apos;color:#808080;&apos;&gt;Вводите команды ниже. Работают cd, clear и любой синтаксис %1.&lt;/span&gt;
</translation>
    </message>
    <message>
        <location line="+125"/>
        <source>&lt;span style=&apos;color:#F44747;&apos;&gt;cd: %1: No such directory&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#F44747;&apos;&gt;cd: %1: нет такой папки&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>&lt;span style=&apos;color:#F2C14E;&apos;&gt;⚠ &lt;b&gt;%1&lt;/b&gt; is interactive — opening in a system console window.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#F2C14E;&apos;&gt;⚠ &lt;b&gt;%1&lt;/b&gt; — интерактивная программа, открывается в окне системной консоли.&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;span style=&apos;color:#F44747;&apos;&gt;Could not start cmd.exe.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#F44747;&apos;&gt;Не удалось запустить cmd.exe.&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&lt;span style=&apos;color:#F44747;&apos;&gt;`script` not found — install util-linux to run interactive CLIs inline.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#F44747;&apos;&gt;`script` не найден — установите util-linux, чтобы запускать интерактивные CLI-программы прямо здесь.&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>&lt;span style=&apos;color:#4EC9B0;&apos;&gt;▶ %1 running — type below to send input, press Stop to end it&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#4EC9B0;&apos;&gt;▶ %1 выполняется — вводите ниже, чтобы отправить ввод; нажмите «Остановить», чтобы завершить&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>&lt;span style=&apos;color:#F2C14E;&apos;&gt;⚠ &lt;b&gt;%1&lt;/b&gt; is a fullscreen TTY app — opening in your system terminal.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#F2C14E;&apos;&gt;⚠ &lt;b&gt;%1&lt;/b&gt; — полноэкранное TTY-приложение, открывается в системном терминале.&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;span style=&apos;color:#F44747;&apos;&gt;No terminal emulator found on PATH.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#F44747;&apos;&gt;Эмулятор терминала в PATH не найден.&lt;/span&gt;</translation>
    </message>
</context>
<context>
    <name>TypingComposer</name>
    <message>
        <location filename="../src/typing_composer.cpp" line="+269"/>
        <source>You are typing:</source>
        <extracomment>Typing popup header, followed by the Latin letters typed so far.</extracomment>
        <translation>Вы вводите:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Space: pick  ·  Up/Down: choose  ·  Esc: keep Latin</source>
        <extracomment>Typing popup footer: the keys that choose a candidate.</extracomment>
        <translation>Пробел: выбрать  ·  Вверх/Вниз: перебрать  ·  Esc: оставить латиницу</translation>
    </message>
</context>
<context>
    <name>Updater</name>
    <message>
        <location filename="../src/updater.cpp" line="+339"/>
        <source>Downloading — %1 / %2 MB</source>
        <translation>Загрузка — %1 / %2 МБ</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Downloading — %1 MB</source>
        <translation>Загрузка — %1 МБ</translation>
    </message>
    <message>
        <location line="+53"/>
        <source>Launch Installer</source>
        <translation>Запустить установщик</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not launch the installer:
%1

The file has been downloaded and verified. You can run it manually.</source>
        <translation>Не удалось запустить установщик:
%1

Файл скачан и проверен. Вы можете запустить его вручную.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Open DMG</source>
        <translation>Открыть DMG</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not open the disk image.
It has been downloaded to:
%1</source>
        <translation>Не удалось открыть образ диска.
Он скачан в:
%1</translation>
    </message>
    <message>
        <location line="+40"/>
        <source>Notepatra could not tell how this copy was installed, so it will not guess which installer to use.</source>
        <translation>Notepatra не удалось определить, как установлена эта копия, поэтому программа не будет угадывать, какой установщик использовать.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>This release has no %1 download, the kind of install this copy came from. Notepatra will not switch it to a different kind of install.</source>
        <translation>В этом выпуске нет загрузки %1 — того типа установки, из которого получена эта копия. Notepatra не будет переводить её на другой тип установки.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>No installer matching your platform was found in this release.</source>
        <translation>В этом выпуске не найден установщик для вашей платформы.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+21"/>
        <location line="+13"/>
        <source>Update</source>
        <translation>Обновление</translation>
    </message>
    <message>
        <location line="-33"/>
        <source>%1 Opening the release page so you can pick a download manually.

Your current installation is untouched.</source>
        <translation>%1 Открывается страница выпуска, чтобы вы могли выбрать загрузку вручную.

Текущая установка не затронута.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>This release does not publish a SHA256SUMS file, so we cannot verify the download. Opening the release page so you can download + verify manually.

Your current installation is untouched.</source>
        <translation>В этом выпуске нет файла SHA256SUMS, поэтому проверить загрузку невозможно. Открывается страница выпуска, чтобы вы могли скачать и проверить файл вручную.

Текущая установка не затронута.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Could not locate a writable Downloads folder. Aborting.

Your current installation is untouched.</source>
        <translation>Не удалось найти папку «Загрузки», доступную для записи. Операция прервана.

Текущая установка не затронута.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Downloading Notepatra %1</source>
        <translation>Загрузка Notepatra %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Starting download…</source>
        <translation>Начало загрузки…</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Cancel</source>
        <translation>Отмена</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Download Failed</source>
        <translation>Ошибка загрузки</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The download did not complete. Your current installation is untouched.

You can try again later.</source>
        <translation>Загрузка не завершилась. Текущая установка не затронута.

Вы можете повторить попытку позже.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Verifying checksum…</source>
        <translation>Проверка контрольной суммы…</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Checksum Unreachable</source>
        <translation>Контрольная сумма недоступна</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not download the SHA256SUMS file. Refusing to install an unverified download.

Your current installation is untouched.</source>
        <translation>Не удалось скачать файл SHA256SUMS. Установка непроверенной загрузки отклонена.

Текущая установка не затронута.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Checksum Missing</source>
        <translation>Контрольная сумма отсутствует</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The SHA256SUMS file does not list %1. Refusing to install an unverified download.

Your current installation is untouched.</source>
        <translation>В файле SHA256SUMS нет %1. Установка непроверенной загрузки отклонена.

Текущая установка не затронута.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Checksum Mismatch</source>
        <translation>Контрольная сумма не совпадает</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The download does not match the expected SHA-256. It may have been corrupted in transit.

Expected: %1
Actual:&amp;nbsp;&amp;nbsp; %2

The download has been deleted. Your current installation is untouched.</source>
        <translation>Загруженный файл не соответствует ожидаемому SHA-256. Возможно, он повреждён при передаче.

Ожидается: %1
Получено:&amp;nbsp;&amp;nbsp; %2

Загруженный файл удалён. Текущая установка не затронута.</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>Verifying signature…</source>
        <translation>Проверка подписи…</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Signature Verification Failed</source>
        <translation>Ошибка проверки подписи</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;b&gt;Cosign signature verification failed.&lt;/b&gt;&lt;br&gt;&lt;br&gt;The downloaded file (&lt;code&gt;%1&lt;/code&gt;) does not appear to be a legitimate signed build of Notepatra %2. Refusing to install.&lt;br&gt;&lt;br&gt;The download has been deleted. Your current installation is untouched.&lt;br&gt;&lt;br&gt;&lt;small&gt;cosign stderr: %3&lt;/small&gt;</source>
        <translation>&lt;b&gt;Ошибка проверки подписи Cosign.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Загруженный файл (&lt;code&gt;%1&lt;/code&gt;) не похож на подлинную подписанную сборку Notepatra %2. Установка отклонена.&lt;br&gt;&lt;br&gt;Загруженный файл удалён. Текущая установка не затронута.&lt;br&gt;&lt;br&gt;&lt;small&gt;stderr cosign: %3&lt;/small&gt;</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>Rename Failed</source>
        <translation>Ошибка переименования</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not finalize the download file. Your current installation is untouched.</source>
        <translation>Не удалось завершить файл загрузки. Текущая установка не затронута.</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>&lt;b&gt;Download verified.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1 has been saved to your Downloads folder:&lt;br&gt;&lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;We&apos;ll open the folder. Close Notepatra, then unpack the zip over the folder this copy runs from:&lt;br&gt;&lt;code&gt;%3&lt;/code&gt;&lt;br&gt;&lt;br&gt;Your current installation is untouched until you do.</source>
        <translation>&lt;b&gt;Загрузка проверена.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1 сохранена в папку «Загрузки»:&lt;br&gt;&lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;Мы откроем эту папку. Закройте Notepatra, затем распакуйте zip-архив поверх папки, из которой запущена эта копия:&lt;br&gt;&lt;code&gt;%3&lt;/code&gt;&lt;br&gt;&lt;br&gt;До этого текущая установка не затрагивается.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>&lt;b&gt;Download verified.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1 is ready to install.&lt;br&gt;&lt;br&gt;&lt;b&gt;This running copy of Notepatra will close now&lt;/b&gt; so the installer can replace it — otherwise Windows will refuse with &amp;ldquo;app already running.&amp;rdquo; Make sure you&apos;ve saved any open files before continuing.&lt;br&gt;&lt;br&gt;The installer launches immediately after; Windows will ask for permission — accept it to complete the install.</source>
        <translation>&lt;b&gt;Загрузка проверена.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1 готова к установке.&lt;br&gt;&lt;br&gt;&lt;b&gt;Эта запущенная копия Notepatra сейчас закроется&lt;/b&gt;, чтобы установщик мог её заменить, — иначе Windows откажет с сообщением «приложение уже запущено» Перед продолжением сохраните все открытые файлы.&lt;br&gt;&lt;br&gt;Сразу после этого запустится установщик; Windows запросит разрешение — подтвердите его, чтобы завершить установку.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>&lt;b&gt;Download verified.&lt;/b&gt;&lt;br&gt;&lt;br&gt;The Notepatra %1 disk image will open in Finder. Drag Notepatra.app into your Applications folder to replace the current version.&lt;br&gt;&lt;br&gt;Your current installation is untouched until you drop the new one in.</source>
        <translation>&lt;b&gt;Загрузка проверена.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Образ диска Notepatra %1 откроется в Finder. Перетащите Notepatra.app в папку «Программы», чтобы заменить текущую версию.&lt;br&gt;&lt;br&gt;Пока вы не перенесёте новую версию, текущая установка не затрагивается.</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>&lt;b&gt;Download verified.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1 has been saved to your Downloads folder:&lt;br&gt;&lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;We&apos;ll open the folder so you can move the new AppImage into place (e.g. replace your existing &lt;code&gt;~/.local/bin/notepatra&lt;/code&gt; or wherever you keep it). Don&apos;t forget &lt;code&gt;chmod +x&lt;/code&gt; if your file manager strips the executable bit. Your current installation is untouched.</source>
        <translation>&lt;b&gt;Загрузка проверена.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1 сохранена в папку «Загрузки»:&lt;br&gt;&lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;Мы откроем эту папку, чтобы вы могли переместить новый AppImage на место (например, заменить существующий &lt;code&gt;~/.local/bin/notepatra&lt;/code&gt; или где вы его храните). Не забудьте &lt;code&gt;chmod +x&lt;/code&gt;, если файловый менеджер снимает бит исполнения. Текущая установка не затронута.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>&lt;b&gt;Download verified.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1 has been saved to your Downloads folder:&lt;br&gt;&lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;We&apos;ll open the folder so you can extract the tarball and replace the existing &lt;code&gt;notepatra&lt;/code&gt; binary (typically &lt;code&gt;~/.local/bin/notepatra&lt;/code&gt; if you used the install script, or &lt;code&gt;/usr/local/bin/notepatra&lt;/code&gt; for a system-wide install). Example: &lt;code&gt;tar xzf %3 &amp;amp;&amp;amp; mv notepatra ~/.local/bin/&lt;/code&gt;. Your current installation is untouched.</source>
        <extracomment>%1 = version tag, %2 = downloaded file path, %3 = downloaded file name.</extracomment>
        <translation>&lt;b&gt;Загрузка проверена.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1 сохранена в папку «Загрузки»:&lt;br&gt;&lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;Мы откроем эту папку, чтобы вы могли распаковать архив tar и заменить существующий исполняемый файл &lt;code&gt;notepatra&lt;/code&gt; (обычно &lt;code&gt;~/.local/bin/notepatra&lt;/code&gt;, если вы использовали скрипт установки, или &lt;code&gt;/usr/local/bin/notepatra&lt;/code&gt; при общесистемной установке). Пример: &lt;code&gt;tar xzf %3 &amp;amp;&amp;amp; mv notepatra ~/.local/bin/&lt;/code&gt;. Текущая установка не затронута.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>&lt;b&gt;Download verified.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1 has been saved to your Downloads folder:&lt;br&gt;&lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;We&apos;ll open the folder so you can open the downloaded file and replace your current Notepatra installation with its contents. Your current installation is untouched.</source>
        <translation>&lt;b&gt;Загрузка проверена.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1 сохранена в папку «Загрузки»:&lt;br&gt;&lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;Мы откроем эту папку, чтобы вы могли открыть скачанный файл и заменить его содержимым текущую установку Notepatra. Текущая установка не затронута.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Ready to Install</source>
        <translation>Готово к установке</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Close Notepatra &amp;&amp; Install</source>
        <translation>Закрыть Notepatra &amp;&amp; установить</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Continue</source>
        <translation>Продолжить</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Keep file, do it later</source>
        <translation>Оставить файл, сделать позже</translation>
    </message>
</context>
<context>
    <name>VegaChartRenderer</name>
    <message>
        <location filename="../src/charts/vega_chart_renderer.cpp" line="+235"/>
        <source>WebEngine page failed to load</source>
        <translation>Не удалось загрузить страницу WebEngine</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Web view not initialised</source>
        <translation>Веб-представление не инициализировано</translation>
    </message>
    <message>
        <location line="+217"/>
        <source>Inline Vega-Lite charts aren&apos;t available in the macOS build</source>
        <translation>Встроенные графики Vega-Lite недоступны в сборке для macOS</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Inline Vega-Lite charts need the Full build (Linux / Windows)</source>
        <translation>Для встроенных графиков Vega-Lite нужна сборка Full (Linux / Windows)</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Inline Vega-Lite charts aren&apos;t available on macOS (no Apple-Silicon Qt5 WebEngine). Use the View JSON instead button, or a native ```chart block — those render on every platform.</source>
        <translation>Встроенные графики Vega-Lite недоступны в macOS (нет Qt5 WebEngine для Apple Silicon). Используйте кнопку «Показать JSON» или нативный блок ```chart — они отображаются на любой платформе.</translation>
    </message>
    <message>
        <source>Inline Vega-Lite charts aren&apos;t available on macOS (no Apple-Silicon Qt5 WebEngine). Use View JSON, or a native ```chart block — those render on every platform.</source>
        <translation type="vanished">Встроенные графики Vega-Lite недоступны в macOS (нет Qt5 WebEngine для Apple Silicon). Используйте «Показать JSON» или нативный блок ```chart — они отображаются на любой платформе.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Available in the Full build (Linux &amp; Windows) — swap your Lite binary for the Full download to render charts.</source>
        <translation>Доступно в сборке Full (Linux и Windows) — замените исполняемый файл Lite на загрузку Full, чтобы отображать графики.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Install charts pack</source>
        <translation>Установить пакет графиков</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>View JSON instead</source>
        <translation>Показать JSON</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>JSON shown below</source>
        <translation>JSON показан ниже</translation>
    </message>
</context>
<context>
    <name>VirtualKeyboard</name>
    <message>
        <location filename="../src/vkeyboard.cpp" line="+264"/>
        <source>Keys</source>
        <translation>Клавиши</translation>
    </message>
    <message>
        <location line="+63"/>
        <location line="+46"/>
        <source>Quick insert:</source>
        <translation>Быстрая вставка:</translation>
    </message>
    <message>
        <location line="+56"/>
        <source>Shift</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Shift</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>AltGr</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>AltGr</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Space</source>
        <translation>Пробел</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>← Backspace</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>← Backspace</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Enter</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Enter</translation>
    </message>
    <message>
        <location line="+46"/>
        <source>%1 (Shift: %2)</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>%1 (Shift: %2)</translation>
    </message>
    <message>
        <location line="+31"/>
        <location line="+10"/>
        <location line="+112"/>
        <location line="+899"/>
        <location line="+45"/>
        <location line="+43"/>
        <source>On-Screen Keyboard</source>
        <translation>Экранная клавиатура</translation>
    </message>
    <message>
        <location line="-1019"/>
        <source>Drag to move · resize from the corner</source>
        <translation>Перетащите, чтобы переместить · потяните за угол, чтобы изменить размер</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Transparent</source>
        <translation>Прозрачная</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Let the editor show through the floating keyboard</source>
        <translation>Сделать плавающую клавиатуру прозрачной, чтобы был виден редактор</translation>
    </message>
    <message>
        <location line="+7"/>
        <location line="+1"/>
        <source>Opacity</source>
        <translation>Непрозрачность</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Layout</source>
        <translation>Раскладка</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Click with the mouse</source>
        <translation>Щёлкать мышью</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Type on your keyboard</source>
        <translation>Печатать на своей клавиатуре</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Each key you press on your own keyboard types the key in the same place on this layout. Shortcuts with Ctrl, Alt or Cmd work as usual.</source>
        <translation>Каждая клавиша, нажатая на вашей клавиатуре, вводит клавишу в том же месте этой раскладки. Сочетания с Ctrl, Alt или Cmd работают как обычно.</translation>
    </message>
    <message>
        <location line="+15"/>
        <location line="+1"/>
        <source>Close the keyboard</source>
        <translation>Закрыть клавиатуру</translation>
    </message>
    <message>
        <location line="+247"/>
        <source>Float</source>
        <translation>Открепить</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Dock at bottom</source>
        <translation>Закрепить внизу</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Undock into a window you can move</source>
        <translation>Открепить в отдельное перемещаемое окно</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Dock the keyboard at the bottom of the window</source>
        <translation>Закрепить клавиатуру внизу окна</translation>
    </message>
    <message>
        <location line="+161"/>
        <source>Key pressed: %1</source>
        <translation>Нажата клавиша: %1</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Click a text field first</source>
        <translation>Сначала щёлкните текстовое поле</translation>
    </message>
    <message>
        <location line="+384"/>
        <source>On-Screen Keyboard (%1)</source>
        <extracomment>Tooltip of the keyboard button in the status bar and in dialogs; %1 = its shortcut.</extracomment>
        <translation>Экранная клавиатура (%1)</translation>
    </message>
</context>
<context>
    <name>WelcomeWidget</name>
    <message>
        <location filename="../src/welcome.cpp" line="+239"/>
        <source>Welcome to Notepatra</source>
        <translation>Добро пожаловать в Notepatra</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>A native C++/Rust code editor with local-first AI (cloud-optional). Built for the AI era — free forever, no telemetry, no mandatory API key*.</source>
        <translation>Нативный редактор кода на C++/Rust с локальным ИИ (облако — по желанию). Создан для эпохи ИИ — бесплатно навсегда, без телеметрии, без обязательного API-ключа*.</translation>
    </message>
    <message>
        <source>* You can opt into cloud LLMs (OpenAI / OpenRouter / etc.) via Settings → AI; those requests leave your machine if you do.</source>
        <translation type="vanished">* Вы можете подключить облачные LLM (OpenAI / OpenRouter и др.) в разделе «Настройки → ИИ»; в этом случае запросы покидают ваш компьютер.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>* You can opt into cloud LLMs (OpenAI / OpenRouter / etc.) in the AI panel; those requests leave your machine if you do.</source>
        <translation>* Вы можете подключить облачные LLM (OpenAI / OpenRouter и др.) в панели ИИ; в этом случае запросы покидают ваш компьютер.</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>  New file</source>
        <translation>  Новый файл</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>  Open file…</source>
        <translation>  Открыть файл…</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>  Open folder…</source>
        <translation>  Открыть папку…</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Recent files</source>
        <translation>Недавние файлы</translation>
    </message>
    <message>
        <location line="+107"/>
        <source>Everything built-in — no plugins to install</source>
        <translation>Всё встроено — не нужно устанавливать плагины</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Project Search (%1)</source>
        <translation>Поиск по проекту (%1)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Lightning-fast recursive search across file names AND contents. Any size, any language. Exact line:col coordinates — double-click a match to jump the caret to the exact character.</source>
        <translation>Молниеносный рекурсивный поиск по именам И содержимому файлов. Любой размер, любой язык. Точные координаты строка:столбец — дважды щёлкните совпадение, чтобы перевести курсор точно к нужному символу.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+117"/>
        <source>AI Assistant</source>
        <translation>ИИ-помощник</translation>
    </message>
    <message>
        <location line="-116"/>
        <source>Local-first AI — Ollama · llama.cpp (GGUF) · LM Studio · any OpenAI-compatible server. Cloud backends optional: OpenRouter, OpenAI, Azure, Ollama Cloud. Explain · Find Bugs · Refactor · Tests. Zero telemetry.</source>
        <translation>Локальный ИИ — Ollama · llama.cpp (GGUF) · LM Studio · любой OpenAI-совместимый сервер. Облачные бэкенды по желанию: OpenRouter, OpenAI, Azure, Ollama Cloud. Объяснение · Поиск ошибок · Рефакторинг · Тесты. Никакой телеметрии.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+115"/>
        <source>Terminal</source>
        <translation>Терминал</translation>
    </message>
    <message>
        <location line="-114"/>
        <source>Built-in shell tab. Run git, npm, make, cargo — without leaving the editor.</source>
        <translation>Встроенная вкладка оболочки. Запускайте git, npm, make, cargo, не выходя из редактора.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Compare</source>
        <translation>Сравнение</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Word-level diff with red/green intra-line highlighting. Pick any two tabs or any file on disk.</source>
        <translation>Сравнение на уровне слов с красной/зелёной подсветкой внутри строк. Выберите любые две вкладки или любой файл на диске.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>JSON Tools</source>
        <translation>JSON-инструменты</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Format · Minify · Fix + Format · AI Fix. Fixes trailing commas, unquoted keys, single quotes; says where anything else is wrong.</source>
        <translation>Форматирование · Сжатие · Исправление + форматирование · ИИ-исправление. Исправляет висячие запятые, ключи без кавычек, одинарные кавычки; для остальных ошибок указывает, где они.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>HTML Tools</source>
        <translation>HTML-инструменты</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Format with configurable indent, minify, check structure, AI Fix suggestions.</source>
        <translation>Форматирование с настраиваемым отступом, сжатие, проверка структуры, предложения ИИ-исправления.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>SQL Formatter</source>
        <translation>SQL-форматировщик</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>T-SQL · PL/SQL · MySQL · PostgreSQL · SQLite. UPPERCASE/lowercase keywords, custom indent.</source>
        <translation>T-SQL · PL/SQL · MySQL · PostgreSQL · SQLite. Ключевые слова в ВЕРХНЕМ/нижнем регистре, настраиваемый отступ.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Bracket Tools</source>
        <translation>Инструменты для скобок</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Checks for mismatched brackets / braces / parens. Auto-fix + AI Fix for anything the parser can&apos;t repair.</source>
        <translation>Находит непарные квадратные, фигурные и круглые скобки. Автоисправление + ИИ-исправление для всего, что не может исправить анализатор.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>REST Client</source>
        <translation>REST-клиент</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Built-in HTTP request tester. Pretty-prints JSON responses. Import curl commands.</source>
        <translation>Встроенный тестер HTTP-запросов. Форматирует JSON-ответы. Импорт команд curl.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Noter (%1)</source>
        <translation>Заметки Noter (%1)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Meeting notes. AI Extract pulls a summary + action items; reminders fire while Notepatra runs (Noter tab not required), all in a central Reminders list. Local-first, no bots.</source>
        <translation>Заметки к встречам. ИИ-извлечение получает сводку и список задач; напоминания срабатывают, пока запущен Notepatra (вкладка Noter не нужна), и собраны в общем списке «Напоминания». Всё локально, без ботов.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Password Generator</source>
        <translation>Генератор паролей</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Random passwords, word passphrases and SSH key pairs (Ed25519 / ECDSA / RSA) from the OS random source, with a real entropy readout. Fully offline · nothing written to disk unless you save a key · the clipboard clears itself after 30 seconds.</source>
        <translation>Случайные пароли, парольные фразы из слов и пары SSH-ключей (Ed25519 / ECDSA / RSA) из источника случайности ОС, с реальной оценкой энтропии. Полностью офлайн · ничего не записывается на диск, если вы не сохраните ключ · буфер обмена очищается через 30 секунд.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Preview Pane (%1)</source>
        <translation>Панель просмотра (%1)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Live Markdown and HTML preview beside the editor, a read-only Jupyter .ipynb viewer, and SQL notebook cells (split on &quot;-- %%&quot; lines) you run one at a time with %1.</source>
        <extracomment>%1 = a keyboard shortcut; &quot;-- %%&quot; is literal SQL notebook cell syntax, keep it.</extracomment>
        <translation>Просмотр Markdown и HTML в реальном времени рядом с редактором, просмотрщик Jupyter .ipynb только для чтения и ячейки SQL-блокнота (разделяемые строками &quot;-- %%&quot;), которые выполняются по одной сочетанием %1.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Data Analyst</source>
        <translation>Аналитик данных</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The Data mode of the AI dock: ask about your CSV files and saved database connections in plain words and get answers with charts inline. Add sources with Manage Connections…</source>
        <translation>Режим «Данные» в панели ИИ: спрашивайте о своих CSV-файлах и сохранённых подключениях к базам данных обычными словами и получайте ответы с графиками прямо в чате. Источники добавляются через «Управление подключениями…»</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Diagram</source>
        <translation>Диаграмма</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Write flow charts, ER diagrams and system designs as .npd text with a live canvas beside it. AI Generate, Mermaid import, PNG and PDF export. Tools › Diagram.</source>
        <translation>Создавайте блок-схемы, ER-диаграммы и архитектуру систем как текст .npd с живым холстом рядом. ИИ-генерация, импорт Mermaid, экспорт в PNG и PDF. Инструменты › Диаграмма.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The notepatra-mcp sidecar lets Claude Desktop and other MCP clients read and edit your open tabs, local only. Every write waits for your Approve in this window. Click for the setup guide.</source>
        <translation>Компаньон notepatra-mcp позволяет Claude Desktop и другим MCP-клиентам читать и редактировать открытые вкладки, только локально. Каждая операция записи ждёт, пока вы нажмёте «Одобрить» в этом окне. Нажмите, чтобы открыть инструкцию по настройке.</translation>
    </message>
    <message>
        <location line="+47"/>
        <source>Essential keyboard shortcuts</source>
        <translation>Основные сочетания клавиш</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>New file</source>
        <translation>Новый файл</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open file</source>
        <translation>Открыть файл</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save</source>
        <translation>Сохранить</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save As…</source>
        <translation>Сохранить как…</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save All</source>
        <translation>Сохранить все</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close tab</source>
        <translation>Закрыть вкладку</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find</source>
        <translation>Найти</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Replace</source>
        <translation>Заменить</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Go to line</source>
        <translation>Перейти к строке</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Duplicate line</source>
        <translation>Дублировать строку</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle comment</source>
        <translation>Переключить комментарий</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Jump to matching brace</source>
        <translation>Перейти к парной скобке</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find next / previous</source>
        <translation>Найти далее / ранее</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Fold all</source>
        <translation>Свернуть все</translation>
    </message>
    <message>
        <location line="+44"/>
        <source>Tip: run &lt;code&gt;ollama pull qwen2.5-coder:3b&lt;/code&gt; for a local AI Assistant. With Ollama, your code stays on your machine. Cloud backends (OpenAI, OpenRouter, Azure, Ollama Cloud) are available too — opt-in.</source>
        <translation>Совет: выполните &lt;code&gt;ollama pull qwen2.5-coder:3b&lt;/code&gt;, чтобы получить локальный ИИ-помощник. С Ollama ваш код остаётся на вашем компьютере. Доступны и облачные бэкенды (OpenAI, OpenRouter, Azure, Ollama Cloud) — по желанию.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Don&apos;t show this tab on startup</source>
        <translation>Не показывать эту вкладку при запуске</translation>
    </message>
</context>
<context>
    <name>main</name>
    <message>
        <location filename="../src/main.cpp" line="+592"/>
        <source>Another Notepatra is running but not responding — opened a temporary window; your saved session is untouched.</source>
        <translation>Другой экземпляр Notepatra запущен, но не отвечает — открыто временное окно; сохранённый сеанс не затронут.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Notepatra closed unexpectedly last time.</source>
        <translation>Прошлый сеанс Notepatra завершился аварийно.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Could not open: %1 (not found or not a file)</source>
        <extracomment>%1 is a comma-separated list of the file paths given on the command line</extracomment>
        <translation>Не удалось открыть: %1 (не найден или не является файлом)</translation>
    </message>
</context>
</TS>
