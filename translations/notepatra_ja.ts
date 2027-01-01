<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="ja" sourcelanguage="en">
<context>
    <name>AIPanel</name>
    <message>
        <location filename="../src/aipanel.cpp" line="+404"/>
        <source>&lt;div style=&apos;float:right;&apos;&gt;&lt;a href=&apos;copy-code://message/%1/block/%2&apos; style=&apos;color:#4EC9B0;font-size:10px;font-weight:600;text-decoration:none;padding:2px 8px;border-radius:8px;background:rgba(78,201,176,0.15);&apos;&gt;⧉ Copy code&lt;/a&gt;&lt;/div&gt;</source>
        <translation>&lt;div style=&apos;float:right;&apos;&gt;&lt;a href=&apos;copy-code://message/%1/block/%2&apos; style=&apos;color:#4EC9B0;font-size:10px;font-weight:600;text-decoration:none;padding:2px 8px;border-radius:8px;background:rgba(78,201,176,0.15);&apos;&gt;⧉ コードをコピー&lt;/a&gt;&lt;/div&gt;</translation>
    </message>
    <message>
        <location line="+330"/>
        <source>Expand the AI panel to take the full window. Click again to restore. (F11)</source>
        <translation>AIパネルをウィンドウ全体に広げます。もう一度クリックすると元に戻ります。(F11)</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Close the AI dock (session stays — press Reset to clear chat)</source>
        <translation>AIドックを閉じる (セッションは残ります — チャットを消去するには [リセット] を押してください)</translation>
    </message>
    <message>
        <location line="+70"/>
        <source>Local Ollama daemon · 11434</source>
        <translation>ローカルの Ollama デーモン · 11434</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Hosted Ollama models · gpt-oss:120b · qwen3-coder:480b · deepseek-v3.1:671b</source>
        <translation>ホスト型 Ollama モデル · gpt-oss:120b · qwen3-coder:480b · deepseek-v3.1:671b</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Self-hosted GGUF · llama-server on 8080</source>
        <translation>セルフホストの GGUF · ポート 8080 の llama-server</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>367 models routed across providers · paste OpenRouter key in Settings</source>
        <translation>367 個のモデルを複数のプロバイダー経由で利用 · OpenRouter キーを設定に貼り付け</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>OpenAI direct · GPT-4o / GPT-5 / o-series</source>
        <translation>OpenAI に直接接続 · GPT-4o / GPT-5 / o シリーズ</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Azure OpenAI · enterprise Azure resource + deployment</source>
        <translation>Azure OpenAI · エンタープライズ向け Azure リソース + デプロイ</translation>
    </message>
    <message>
        <location line="+129"/>
        <source>⚠ No %1 API key saved. Click &lt;b&gt;⚙ Settings&lt;/b&gt; next to the model dropdown to add one — both OpenRouter and OpenAI keys can be saved side by side.</source>
        <extracomment>%1 = AI provider name (OpenRouter, OpenAI, ...)</extracomment>
        <translation>⚠ %1 の APIキーが保存されていません。モデルのドロップダウンの横にある &lt;b&gt;⚙ 設定&lt;/b&gt; をクリックして追加してください。OpenRouter と OpenAI のキーは両方とも保存できます。</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>✓ %1 connected · key %2 · click &lt;b&gt;⚙&lt;/b&gt; to change or remove</source>
        <extracomment>%1 = AI provider name, %2 = masked API key</extracomment>
        <translation>✓ %1 に接続済み · キー %2 · 変更または削除するには &lt;b&gt;⚙&lt;/b&gt; をクリック</translation>
    </message>
    <message>
        <location line="+48"/>
        <source>type to search (e.g. claude · xai · gpt · gemini)</source>
        <translation>入力して検索 (例: claude · xai · gpt · gemini)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Refresh model list from the selected backend</source>
        <translation>選択したバックエンドからモデル一覧を再取得</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>⚙ Settings</source>
        <translation>⚙ 設定</translation>
    </message>
    <message>
        <source>AI Settings — manage OpenRouter / OpenAI keys</source>
        <translation type="vanished">AI 設定 — OpenRouter / OpenAI のキーを管理</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Reset</source>
        <translation>リセット</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Reset the AI Assistant session</source>
        <translation>AIアシスタントのセッションをリセット</translation>
    </message>
    <message>
        <location line="+57"/>
        <source>Chat</source>
        <comment>AI mode</comment>
        <translation>チャット</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>General chat assistant — explain code, brainstorm, ask anything. Default mode. No agentic file edits, no DB tools.</source>
        <translation>汎用チャットアシスタント — コードの説明、アイデア出し、何でも質問できます。既定のモードです。エージェントによるファイル編集やDBツールはありません。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Coding</source>
        <comment>AI mode</comment>
        <translation>コーディング</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Coding Agent — full agentic mode: read/write files, search workspace, apply diffs, run shell commands. Returns code, applies changes.</source>
        <translation>コーディングエージェント — 完全なエージェントモード: ファイルの読み書き、ワークスペースの検索、差分の適用、シェルコマンドの実行を行います。コードを返し、変更を適用します。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Data</source>
        <comment>AI mode</comment>
        <translation>データ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Data Analyst — query CSVs and saved DB connections, generate charts inline. Best with capable models (banner appears if a smaller model is loaded).</source>
        <translation>データ分析 — CSV と保存済みのDB接続にクエリを実行し、グラフをインラインで生成します。高性能なモデルで最もよく機能します (小さいモデルを読み込んでいるとバナーが表示されます)。</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Think</source>
        <comment>checkbox: show the model&apos;s reasoning</comment>
        <translation>思考</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+91"/>
        <source>Show the model&apos;s reasoning blocks (Qwen3, DeepSeek-R1). Off = faster, cleaner answers. On = see how the model thinks.</source>
        <translation>モデルの推論ブロックを表示します (Qwen3、DeepSeek-R1)。オフ = より速く簡潔な回答。オン = モデルの考え方を確認できます。</translation>
    </message>
    <message>
        <location line="-82"/>
        <location line="+12"/>
        <source>Auto-attach open file</source>
        <translation>開いているファイルを自動添付</translation>
    </message>
    <message>
        <location line="-1"/>
        <source>Auto-attaching open file</source>
        <translation>開いているファイルを自動添付中</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>ON — the AI can see your currently-open file (path, language, and content) and any other open editor tabs. Click to revoke.</source>
        <translation>オン — AI は現在開いているファイル (パス、言語、内容) と、ほかに開いているエディタータブを参照できます。クリックすると取り消します。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>OFF — your open file is not attached to your messages, and the AI is not told which file is open. With a workspace folder open and a model that supports tools, it can still read files in that folder with its read tools when it needs to. Click to attach the open file automatically.</source>
        <translation>オフ — 開いているファイルはメッセージに添付されず、どのファイルを開いているかも AI に伝えられません。ワークスペースフォルダーを開いていて、モデルがツールに対応している場合は、必要に応じて読み取りツールでそのフォルダー内のファイルを読むことができます。クリックすると開いているファイルを自動的に添付します。</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Open file is now attached to AI messages</source>
        <translation>開いているファイルが AI へのメッセージに添付されるようになりました</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open file is no longer attached to AI messages</source>
        <translation>開いているファイルは AI へのメッセージに添付されなくなりました</translation>
    </message>
    <message>
        <location line="+41"/>
        <location line="+8337"/>
        <source>Coding Mode · e.g. Refactor this function / Add types / Translate to TypeScript</source>
        <translation>コーディングモード · 例: この関数をリファクタリング / 型を追加 / TypeScript に変換</translation>
    </message>
    <message>
        <location line="-8336"/>
        <location line="+8337"/>
        <source>Data Mode · e.g. summarize this CSV / show top 10 customers / chart revenue by month</source>
        <translation>データモード · 例: この CSV を要約 / 上位 10 件の顧客を表示 / 月別の売上をグラフ化</translation>
    </message>
    <message>
        <location line="-8336"/>
        <location line="+8337"/>
        <source>Type a message and press Enter to send…</source>
        <translation>メッセージを入力し、Enter キーで送信…</translation>
    </message>
    <message>
        <source>Disabled while Coding Mode is on — Coding Mode forces code-only output, so reasoning blocks would interfere with the [Apply] button paste. Switch to Chat or Data to use thinking mode.</source>
        <translation type="vanished">コーディングモードがオンの間は無効です — コーディングモードはコードのみを出力させるため、推論ブロックがあると [適用] ボタンによる貼り付けの妨げになります。思考モードを使うにはチャットかデータに切り替えてください。</translation>
    </message>
    <message>
        <location line="-8054"/>
        <source>Manage Connections…</source>
        <translation>接続の管理…</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Add, edit, and test database connections for the query_sql tool. SQLite ships built-in; install Qt SQL plugins for Postgres/MySQL/SQL Server.</source>
        <translation>query_sql ツール用のデータベース接続を追加、編集、テストします。SQLite は組み込み済みです。Postgres/MySQL/SQL Server を使うには Qt SQL プラグインをインストールしてください。</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Browse Schemas…</source>
        <translation>スキーマを参照…</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Lazy-load tables/columns from any saved DB connection. Right-click a table to pin its schema for the next AI question.</source>
        <translation>保存済みの任意のDB接続からテーブルと列を遅延読み込みします。テーブルを右クリックすると、次の AI への質問用にそのスキーマを固定できます。</translation>
    </message>
    <message>
        <location line="+160"/>
        <location line="+128"/>
        <source>▸ Quick actions</source>
        <translation>▸ クイックアクション</translation>
    </message>
    <message>
        <location line="-119"/>
        <source>Show/hide the 8 one-click prompt buttons (Explain · Find Bugs · Refactor · …) and the Insert / Replace / Copy apply row.</source>
        <translation>ワンクリックのプロンプトボタン 8 個 (説明 · バグを探す · リファクタリング · …) と、挿入 / 置換 / コピーの適用行の表示/非表示を切り替えます。</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Explain</source>
        <translation>説明</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find Bugs</source>
        <translation>バグを探す</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Refactor</source>
        <translation>リファクタリング</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Write Tests</source>
        <translation>テストを作成</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Add Comments</source>
        <translation>コメントを追加</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Generate Docs</source>
        <translation>ドキュメントを生成</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Optimize</source>
        <translation>最適化</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Translate</source>
        <comment>quick action: translate code to another language</comment>
        <translation>翻訳</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Fix JSON</source>
        <translation>JSON を修正</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Fix HTML</source>
        <translation>HTML を修正</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Fix SQL</source>
        <translation>SQL を修正</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Strict minimal-change fix for the selection (or current file). Won&apos;t add fields, won&apos;t reformat, won&apos;t restructure.</source>
        <translation>選択範囲 (または現在のファイル) を最小限の変更で厳密に修正します。フィールドの追加、再整形、構造の変更は行いません。</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Tip: For larger or repeated fixes, open Tools → JSON Tools (or HTML / SQL) — dedicated panel with side-by-side diff, regex-first repair, AI fallback.</source>
        <translation>ヒント: 大きな修正や繰り返しの修正には、ツール → JSONツール (または HTML / SQL) を開いてください。左右に並べた差分表示、正規表現優先の修復、AI によるフォールバックを備えた専用パネルです。</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Insert at Cursor</source>
        <translation>カーソル位置に挿入</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Replace Selection</source>
        <translation>選択範囲を置換</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy</source>
        <translation>コピー</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>▾ Quick actions</source>
        <translation>▾ クイックアクション</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>Context:</source>
        <translation>コンテキスト:</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+1526"/>
        <source>none sent</source>
        <translation>送信なし</translation>
    </message>
    <message>
        <location line="-1501"/>
        <source>Attach image, PDF, DOCX, PPTX, code, or any text file as context</source>
        <translation>画像、PDF、DOCX、PPTX、コード、または任意のテキストファイルをコンテキストとして添付</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Attach file</source>
        <translation>ファイルを添付</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Speech to text</source>
        <translation>音声入力</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Ask anything about your code, or paste a snippet…</source>
        <translation>コードについて何でも質問するか、コード片を貼り付けてください…</translation>
    </message>
    <message>
        <location line="+138"/>
        <source>Send</source>
        <translation>送信</translation>
    </message>
    <message>
        <location line="+15"/>
        <location line="+8476"/>
        <source>Stop</source>
        <translation>停止</translation>
    </message>
    <message>
        <location line="-8410"/>
        <source>Ask</source>
        <comment>AI segment: read-only</comment>
        <translation>質問</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Ask — read-only. The AI can read workspace files on demand but never writes to disk. Picks how the CURRENT conversation behaves; the Chat / Coding / Data buttons above pick the AI INTENT.</source>
        <translation>質問 — 読み取り専用。AI は必要に応じてワークスペースのファイルを読めますが、ディスクには一切書き込みません。現在の会話の動作を選びます。上のチャット / コーディング / データのボタンは AI の目的を選びます。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Compose</source>
        <comment>AI segment: review edits</comment>
        <translation>コンポーズ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Compose — tools enabled but write_file / apply_diff are forced to dry_run. Proposed edits land in the Edit Plan list (inline below the chat) for you to review + Apply.</source>
        <translation>コンポーズ — ツールは有効ですが、write_file / apply_diff は強制的に dry_run になります。提案された編集は編集プランの一覧 (チャットの下にインライン表示) に入り、確認して適用できます。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Agent</source>
        <comment>AI segment: autonomous</comment>
        <translation>エージェント</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Agent — the model runs tools in a loop. Reads run on their own; each write shows an Approve card before it touches disk.</source>
        <translation>エージェント — モデルがツールをループで実行します。読み取りは自動で実行され、書き込みはディスクに触れる前に毎回承認カードが表示されます。</translation>
    </message>
    <message>
        <location line="+204"/>
        <location line="+2850"/>
        <source>AI request failed.</source>
        <translation>AI リクエストに失敗しました。</translation>
    </message>
    <message>
        <location line="-2816"/>
        <source>● Loaded: %1</source>
        <extracomment>%1 = model name currently loaded in llama-server</extracomment>
        <translation>● 読み込み済み: %1</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>— llama-server installed but not running · pick a GGUF below —</source>
        <translation>— llama-server はインストール済みですが実行されていません · 下から GGUF を選択 —</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>— llama.cpp not installed · pick one to download a GGUF —</source>
        <translation>— llama.cpp がインストールされていません · GGUF をダウンロードするには 1 つ選択 —</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Tiny code model — fast on CPU. ~1 GB. Great default.</source>
        <translation>小さなコードモデル — CPU でも高速。約 1 GB。既定に最適。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Best small-model coding choice. ~4.7 GB.</source>
        <translation>小型モデルでのコーディングに最適。約 4.7 GB。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Excellent code model — needs 16 GB+ RAM. ~8.4 GB.</source>
        <translation>優れたコードモデル — 16 GB 以上の RAM が必要。約 8.4 GB。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>General-purpose chat model from Alibaba.</source>
        <translation>Alibaba の汎用チャットモデル。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Small, fast Meta model. ~2 GB. Good for short chats.</source>
        <translation>小型で高速な Meta のモデル。約 2 GB。短いチャット向け。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Capable mid-size Meta model. ~4.9 GB.</source>
        <translation>高性能な中型の Meta のモデル。約 4.9 GB。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Microsoft&apos;s smart compact model. ~9 GB.</source>
        <translation>Microsoft の賢いコンパクトモデル。約 9 GB。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Google&apos;s smallest Gemma — great on weak hardware. ~1.6 GB.</source>
        <translation>Google の最小の Gemma — 非力なハードウェアでも快適。約 1.6 GB。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Google&apos;s mid-size Gemma. ~5.8 GB.</source>
        <translation>Google の中型の Gemma。約 5.8 GB。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Mistral&apos;s classic 7B chat model. ~4.4 GB.</source>
        <translation>Mistral の定番 7B チャットモデル。約 4.4 GB。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>MoE coding model — only 2.4B active params. ~10 GB.</source>
        <translation>MoE コーディングモデル — アクティブなパラメーターはわずか 2.4B。約 10 GB。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Compact code completion model. ~2 GB.</source>
        <translation>コンパクトなコード補完モデル。約 2 GB。</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>%1 · %2 · %3 GB / RAM
%4

GGUF URL: %5</source>
        <extracomment>%1 = model, %2 = parameter count, %3 = RAM range, %4 = description, %5 = download URL</extracomment>
        <translation>%1 · %2 · %3 GB / RAM
%4

GGUF のダウンロード URL: %5</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>llama.cpp · loaded %1 · plus %2 catalog options below</source>
        <translation>llama.cpp · %1 を読み込み済み · 下にカタログの選択肢がほかに %2 件</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>llama-server is installed but not running. Pick a GGUF below and run `llama-server -m &lt;file&gt;`, then click ↻.</source>
        <translation>llama-server はインストール済みですが実行されていません。下から GGUF を選んで `llama-server -m &lt;file&gt;` を実行し、↻ をクリックしてください。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>llama.cpp not installed. Install it (brew install llama.cpp · or build from github.com/ggml-org/llama.cpp), pick a GGUF below, and run `llama-server -m &lt;file&gt;`.</source>
        <translation>llama.cpp がインストールされていません。インストールし (brew install llama.cpp · または github.com/ggml-org/llama.cpp からビルド)、下から GGUF を選んで `llama-server -m &lt;file&gt;` を実行してください。</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>(loading OpenRouter catalog…)</source>
        <extracomment>AI panel model box while the OpenRouter model list loads.</extracomment>
        <translation>(OpenRouter カタログを読み込み中…)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>(loading OpenAI catalog…)</source>
        <translation>(OpenAI カタログを読み込み中…)</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>(no models installed)</source>
        <extracomment>AI panel model box: Ollama runs but has no models.</extracomment>
        <translation>(モデルがインストールされていません)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Ollama running but no models. Pull a small one: ollama pull qwen2.5-coder:3b</source>
        <translation>Ollama は実行中ですがモデルがありません。小さいモデルをダウンロードしてください: ollama pull qwen2.5-coder:3b</translation>
    </message>
    <message numerus="yes">
        <location line="+29"/>
        <source>Ollama: %n model(s) detected · using %1</source>
        <extracomment>%n = number of models, %1 = selected model</extracomment>
        <translation>
            <numerusform>Ollama: %n 個のモデルを検出 · %1 を使用中</numerusform>
        </translation>
    </message>
    <message>
        <location line="+72"/>
        <source>Showing cached %1 catalog (%2 models, %3 h old). Click ↻ to refresh from %4 API.</source>
        <extracomment>%1 = provider, %2 = model count, %3 = age in hours, %4 = API host</extracomment>
        <translation>キャッシュされた %1 のカタログを表示しています (%2 モデル、%3 時間前)。%4 API から更新するには ↻ をクリックしてください。</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>OpenRouter API unreachable — paste API key + click ↻, or type a custom model id (e.g. anthropic/claude-3.5-sonnet)</source>
        <translation>OpenRouter API に接続できません — APIキーを貼り付けて ↻ をクリックするか、カスタムモデル ID を入力してください (例: anthropic/claude-3.5-sonnet)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>OpenAI API unreachable — paste API key + click ↻, or type a custom model id (e.g. gpt-4o)</source>
        <translation>OpenAI API に接続できません — APIキーを貼り付けて ↻ をクリックするか、カスタムモデル ID を入力してください (例: gpt-4o)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>llama.cpp not running — pick a model below and run `llama-server -m &lt;file&gt;`</source>
        <translation>llama.cpp が実行されていません — 下からモデルを選んで `llama-server -m &lt;file&gt;` を実行してください</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>(Ollama offline)</source>
        <extracomment>AI panel model box: the Ollama server does not answer.</extracomment>
        <translation>(Ollama オフライン)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Run `ollama serve` (or start the Ollama app); then click ↻ to refresh</source>
        <translation>`ollama serve` を実行し (または Ollama アプリを起動し)、↻ をクリックして更新してください</translation>
    </message>
    <message>
        <location line="+159"/>
        <source>AI client not ready</source>
        <translation>AI クライアントの準備ができていません</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Detecting Ollama models...</source>
        <translation>Ollama モデルを検出しています...</translation>
    </message>
    <message>
        <location line="+122"/>
        <source>could not open file</source>
        <translation>ファイルを開けませんでした</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>image format not recognised by Qt</source>
        <translation>Qt が認識できない画像形式です</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>file is %1 KB — truncated to 100 KB</source>
        <translation>ファイルは %1 KB です — 100 KB に切り詰めました</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>pdftotext not installed (apt install poppler-utils)</source>
        <translation>pdftotext がインストールされていません (apt install poppler-utils)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>PDF text extraction returned empty (scanned PDF?)</source>
        <translation>PDF のテキスト抽出結果が空でした (スキャンされた PDF?)</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>unzip not installed (apt install unzip)</source>
        <translation>unzip がインストールされていません (apt install unzip)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>could not extract %1 from %2</source>
        <translation>%2 から %1 を抽出できませんでした</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>unsupported file kind: %1</source>
        <translation>サポートされていないファイルの種類: %1</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Attachment removed</source>
        <translation>添付ファイルを削除しました</translation>
    </message>
    <message>
        <location line="+80"/>
        <source>Speech-to-text is still transcribing the last recording</source>
        <translation>音声入力はまだ前回の録音を文字起こししています</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Stopping microphone capture…</source>
        <translation>マイクの録音を停止しています…</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>STT unavailable: arecord not installed on this system</source>
        <translation>音声入力は使用できません: このシステムには arecord がインストールされていません</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+57"/>
        <source>STT unavailable: install local whisper CLI first</source>
        <translation>音声入力は使用できません: 先にローカルの whisper CLI をインストールしてください</translation>
    </message>
    <message>
        <location line="-51"/>
        <source>STT unavailable: no writable temp directory</source>
        <translation>音声入力は使用できません: 書き込み可能な一時ディレクトリがありません</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>STT unavailable: could not start microphone recorder</source>
        <translation>音声入力は使用できません: マイクの録音を開始できませんでした</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Recording… click Stop to transcribe with local whisper</source>
        <translation>録音中… [停止] をクリックするとローカルの whisper で文字起こしします</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>STT recording failed or was too short</source>
        <translation>音声入力の録音に失敗したか、短すぎました</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Transcribing speech locally…</source>
        <translation>音声をローカルで文字起こししています…</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>STT unavailable: could not start whisper CLI</source>
        <translation>音声入力は使用できません: whisper CLI を起動できませんでした</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>STT transcription failed — whisper CLI did not return a transcript</source>
        <translation>音声入力の文字起こしに失敗しました — whisper CLI が文字起こし結果を返しませんでした</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>STT transcription returned empty text</source>
        <translation>音声入力の文字起こし結果が空でした</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>✓ Speech transcribed into the AI prompt box</source>
        <translation>✓ 音声を文字起こしして AI のプロンプト欄に入力しました</translation>
    </message>
    <message>
        <location line="+96"/>
        <source>AI reads files on demand  ▸</source>
        <translation>AI は必要に応じてファイルを読み取ります  ▸</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>In Coding mode the AI reads your workspace files as it needs them (read_file / search tools). Click to see what, if anything, is prepended to this message.</source>
        <translation>コーディングモードでは、AI は必要に応じてワークスペースのファイルを読み取ります (read_file / 検索ツール)。このメッセージの先頭に何が追加されるか (または何も追加されないか) を確認するにはクリックしてください。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>workspace only  ▸</source>
        <translation>ワークスペースのみ  ▸</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Only the workspace location is shared; no file contents are prepended to this message.</source>
        <translation>ワークスペースの場所だけが共有されます。このメッセージの先頭にファイルの内容は追加されません。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>No workspace is open, so no codebase context is attached to this message.</source>
        <translation>ワークスペースが開かれていないため、このメッセージにコードベースのコンテキストは添付されません。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>this file</source>
        <translation>このファイル</translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>%n tab(s)</source>
        <translation>
            <numerusform>%n 個のタブ</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n file(s)</source>
        <translation>
            <numerusform>%n 個のファイル</numerusform>
        </translation>
    </message>
    <message>
        <location line="+7"/>
        <source>workspace</source>
        <translation>ワークスペース</translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>%n redacted</source>
        <translation>
            <numerusform>%n 件を伏せ字化</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Click to see exactly what&apos;s sent to the model (and exclude parts).</source>
        <translation>モデルに送信される内容を正確に確認します (一部を除外することもできます)。</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Context sent to the model</source>
        <translation>モデルに送信されるコンテキスト</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Current file</source>
        <translation>現在のファイル</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Other open tabs</source>
        <translation>ほかに開いているタブ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Workspace file tree</source>
        <translation>ワークスペースのファイルツリー</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Include:</source>
        <translation>含める:</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>No fixed context block is prepended to this message. In Coding mode the AI reads your workspace files on demand via the read_file / search tools (the Include toggles below apply when a block IS prepended, e.g. for Explain / Refactor actions).</source>
        <translation>このメッセージの先頭に固定のコンテキストブロックは追加されません。コーディングモードでは、AI は read_file / 検索ツールで必要に応じてワークスペースのファイルを読み取ります (下の [含める] の切り替えは、説明やリファクタリングのアクションなどでブロックが追加される場合に適用されます)。</translation>
    </message>
    <message>
        <source>Nothing is prepended — the privacy gate is off, or this message doesn&apos;t trigger workspace context.</source>
        <translation type="vanished">何も追加されません — プライバシーゲートがオフか、このメッセージではワークスペースのコンテキストが使われません。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>~%1 KB · ~%2 tokens%3 prepended to your message.</source>
        <translation>約 %1 KB · 約 %2 トークン%3 がメッセージの先頭に追加されます。</translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source> · %n credential(s) redacted</source>
        <translation>
            <numerusform> · %n 件の認証情報を伏せ字化</numerusform>
        </translation>
    </message>
    <message>
        <location line="+5"/>
        <source>(no context attached)</source>
        <translation>(コンテキストの添付なし)</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Close</source>
        <translation>閉じる</translation>
    </message>
    <message>
        <location line="+277"/>
        <source>AI panel not ready — try again in a moment</source>
        <translation>AIパネルの準備ができていません — しばらくしてからもう一度お試しください</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>No Ollama model selected</source>
        <translation>Ollama モデルが選択されていません</translation>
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
        <translation>Ollama モデルが選択されていません。

1. Ollama をインストール: https://ollama.com
2. 起動: ollama serve
3. モデルをダウンロードします。CPU のみ / RAM 16 GB のノートPCでは、小さい
   モデルならスワップせず高速に動作します。次から 1 つ選んでください:

     ollama pull qwen2.5-coder:3b   (約 2 GB、コード向けに最適)
     ollama pull qwen2.5:3b         (約 2 GB、汎用)
     ollama pull gemma2:2b          (約 1.6 GB、最小)
     ollama pull gemma3:4b          (約 3 GB、新しい)
     ollama pull llama3.2:3b        (約 2 GB、Meta)

4. 上の更新ボタンをクリック</translation>
    </message>
    <message>
        <location line="+36"/>
        <source>Coding Mode needs an open folder so I can read/edit your files. Open one via File → Open Folder as Workspace... (or drag a folder onto the window), then ask again. If you just want to chat about code in general (no file ops), switch to Chat mode.</source>
        <translation>コーディングモードでファイルを読み書きするには、フォルダーを開いている必要があります。[ファイル] → [フォルダーをワークスペースとして開く...] で開く (またはフォルダーをウィンドウにドラッグする) と、もう一度質問できます。ファイル操作なしでコード全般についてチャットしたいだけなら、チャットモードに切り替えてください。</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Data Mode needs something to analyse. Open or attach a CSV / TSV file (paperclip button next to the input), or click Manage Connections… in the Data row above to add a database connection, then ask again.</source>
        <translation>データモードには分析対象が必要です。CSV / TSV ファイルを開くか添付する (入力欄の横のクリップボタン) か、上のデータ行にある [接続の管理…] をクリックしてデータベース接続を追加してから、もう一度質問してください。</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Select the code you want this action to work on, then try again. The AI can&apos;t see the rest of your file unless you switch to Coding mode and turn on Auto-attach open file.</source>
        <translation>このアクションの対象にするコードを選択してから、もう一度お試しください。コーディングモードに切り替えて [開いているファイルを自動添付] をオンにしない限り、AI はファイルの残りの部分を参照できません。</translation>
    </message>
    <message>
        <location line="+267"/>
        <source>Explain this code:</source>
        <extracomment>AI chat: the user&apos;s bubble for the Explain quick action; the code follows.</extracomment>
        <translation>次のコードを説明してください:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Find bugs in:</source>
        <extracomment>AI chat: the user&apos;s bubble for the Find Bugs quick action; the code follows.</extracomment>
        <translation>次のコードのバグを見つけてください:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Refactor:</source>
        <extracomment>AI chat: the user&apos;s bubble for the Refactor quick action; the code follows.</extracomment>
        <translation>次のコードをリファクタリングしてください:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Write unit tests for:</source>
        <extracomment>AI chat: the user&apos;s bubble for the Write Tests quick action; the code follows.</extracomment>
        <translation>次のコードの単体テストを書いてください:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Add comments to:</source>
        <extracomment>AI chat: the user&apos;s bubble for the Add Comments quick action; the code follows.</extracomment>
        <translation>次のコードにコメントを追加してください:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Generate docs for:</source>
        <extracomment>AI chat: the user&apos;s bubble for the Generate Docs quick action; the code follows.</extracomment>
        <translation>次のコードのドキュメントを生成してください:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Optimize:</source>
        <extracomment>AI chat: the user&apos;s bubble for the Optimize quick action; the code follows.</extracomment>
        <translation>次のコードを最適化してください:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Translate Python ↔ JavaScript:</source>
        <extracomment>AI chat: the user&apos;s bubble for the Translate quick action; the code follows.</extracomment>
        <translation>Python ↔ JavaScript に変換してください:</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Fix %1 (minimal change):</source>
        <extracomment>AI chat: the user&apos;s bubble for Fix JSON / HTML / SQL; %1 = JSON, HTML or SQL; the code follows.</extracomment>
        <translation>次の %1 を修正してください (変更は最小限に):</translation>
    </message>
    <message>
        <location line="+71"/>
        <source>✗ attachment error: %1</source>
        <translation>✗ 添付ファイルのエラー: %1</translation>
    </message>
    <message numerus="yes">
        <location line="+49"/>
        <source>⚠ Redacted %n credential(s) from outgoing prompt — rotate any real secrets</source>
        <translation>
            <numerusform>⚠ 送信するプロンプトから %n 件の認証情報を伏せ字化しました — 本物のシークレットはローテーションしてください</numerusform>
        </translation>
    </message>
    <message>
        <location line="+356"/>
        <source>AI Assistant session reset (active mode only)</source>
        <translation>AIアシスタントのセッションをリセットしました (現在のモードのみ)</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Stop recording and transcribe the captured speech locally</source>
        <translation>録音を停止し、取り込んだ音声をローカルで文字起こし</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Record speech and transcribe it locally with whisper CLI</source>
        <translation>音声を録音し、whisper CLI でローカルに文字起こし</translation>
    </message>
    <message>
        <location line="+79"/>
        <location line="+83"/>
        <source>⧉ copy</source>
        <translation>⧉ コピー</translation>
    </message>
    <message>
        <location line="-80"/>
        <source>Copy this message to the clipboard</source>
        <translation>このメッセージをクリップボードにコピー</translation>
    </message>
    <message>
        <location line="+61"/>
        <location line="+1251"/>
        <source>⏱ %1 tok · %2 tok/s · %3 s</source>
        <translation>⏱ %1 トークン · %2 トークン/秒 · %3 秒</translation>
    </message>
    <message>
        <location line="-1246"/>
        <location line="+1251"/>
        <source>⏱ %1 tok · %2 s</source>
        <translation>⏱ %1 トークン · %2 秒</translation>
    </message>
    <message>
        <location line="-1247"/>
        <source>⏱ %1 s</source>
        <translation>⏱ %1 秒</translation>
    </message>
    <message>
        <location line="+137"/>
        <source>⚠ Chart spec error: %1</source>
        <translation>⚠ グラフ仕様のエラー: %1</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>ERROR</source>
        <translation>エラー</translation>
    </message>
    <message>
        <location line="+57"/>
        <source>✓ Response copied to clipboard</source>
        <translation>✓ 回答をクリップボードにコピーしました</translation>
    </message>
    <message>
        <location line="-1362"/>
        <location line="+1583"/>
        <location line="+3253"/>
        <source>%1 %2 (%3 KB) — will be included as context. Click chip to remove.</source>
        <extracomment>%1 = file-type badge such as [pdf], %2 = file name, %3 = size in KB</extracomment>
        <translation>%1 %2 (%3 KB) — コンテキストとして含まれます。チップをクリックすると削除します。</translation>
    </message>
    <message>
        <location line="-7565"/>
        <source>(detecting…)</source>
        <extracomment>AI panel model box while the model list is being fetched.</extracomment>
        <translation>(検出中…)</translation>
    </message>
    <message>
        <location line="+53"/>
        <source>AI Settings: the context limit and the OpenRouter and OpenAI keys</source>
        <translation>AI 設定: コンテキスト上限、OpenRouter と OpenAI のキー</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>AI Settings: the context limit</source>
        <translation>AI 設定: コンテキスト上限</translation>
    </message>
    <message>
        <location line="+2483"/>
        <source>Not sent: you stopped it while it waited for the server; your question is back in the input.</source>
        <translation>送信されませんでした: サーバーを待っている間に停止しました。質問は入力欄に戻っています。</translation>
    </message>
    <message>
        <location line="+44"/>
        <location line="+83"/>
        <location line="+139"/>
        <source>Asking the server about this model…</source>
        <translation>このモデルについてサーバーに問い合わせています…</translation>
    </message>
    <message>
        <location line="-115"/>
        <source>%1 was not attached again: %2 is attached now.</source>
        <translation>%1 は再添付されませんでした: 現在は %2 が添付されています。</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>Not sent: the mode changed while your question waited; it is back in the input.</source>
        <translation>送信されませんでした: 質問の待機中にモードが変わりました。質問は入力欄に戻っています。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Not sent: another model was picked while your question waited; it is back in the input.</source>
        <translation>送信されませんでした: 質問の待機中に別のモデルが選択されました。質問は入力欄に戻っています。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Not sent: the backend changed while your question waited; it is back in the input.</source>
        <translation>送信されませんでした: 質問の待機中にバックエンドが変わりました。質問は入力欄に戻っています。</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+5811"/>
        <source>Not sent: the segment changed while your question waited; it is back in the input.</source>
        <translation>送信されませんでした: 質問の待機中に [質問] / [コンポーズ] / [エージェント] の選択が変わりました。質問は入力欄に戻っています。</translation>
    </message>
    <message>
        <location line="-5631"/>
        <source>The model changed while your question waited; nothing was sent. Your question is back in the input.</source>
        <translation>質問の待機中にモデルが変わったため、何も送信されませんでした。質問は入力欄に戻っています。</translation>
    </message>
    <message>
        <location line="+761"/>
        <source>AI Assistant session reset (active mode only).</source>
        <translation>AIアシスタントのセッションをリセットしました (現在のモードのみ)。</translation>
    </message>
    <message>
        <location line="+629"/>
        <source>✓ Attached (drop): %1 (%2)</source>
        <extracomment>%2 = attachment kind keyword (image, pdf, docx, pptx, xlsx, text)</extracomment>
        <translation>✓ 添付しました (ドロップ): %1 (%2)</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>No databases attached. Click &lt;b&gt;Manage Connections…&lt;/b&gt; to add one — the model only sees data sources listed here.</source>
        <translation>データベースが添付されていません。&lt;b&gt;接続の管理…&lt;/b&gt; をクリックして追加してください — モデルが参照できるのはここに表示されたデータソースだけです。</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>&lt;b&gt;%1&lt;/b&gt; (%2 tables)</source>
        <translation>&lt;b&gt;%1&lt;/b&gt; (%2 テーブル)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&lt;b&gt;%1&lt;/b&gt; (in use elsewhere in Notepatra just now)</source>
        <translation>&lt;b&gt;%1&lt;/b&gt; (現在 Notepatra の別の場所で使用中)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&lt;b&gt;%1&lt;/b&gt; &lt;span style=&apos;color:#c0392b&apos;&gt;(can&apos;t connect)&lt;/span&gt;</source>
        <translation>&lt;b&gt;%1&lt;/b&gt; &lt;span style=&apos;color:#c0392b&apos;&gt;(接続できません)&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✓ Attached: %1 — visible to the model via &lt;code&gt;query_sql&lt;/code&gt;.</source>
        <translation>✓ 添付しました: %1 — &lt;code&gt;query_sql&lt;/code&gt; を通じてモデルから参照できます。</translation>
    </message>
    <message>
        <location line="+69"/>
        <source>free</source>
        <comment>model price</comment>
        <translation>無料</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>$%1/$%2 per M</source>
        <extracomment>Price per million tokens: %1 = input, %2 = output</extracomment>
        <translation>100万トークンあたり $%1/$%2</translation>
    </message>
    <message>
        <location line="+46"/>
        <source>── %1  (%2 models) ──</source>
        <translation>── %1  (%2 モデル) ──</translation>
    </message>
    <message>
        <location line="+36"/>
        <source>%1

%2

Context: %3 tokens · Pricing: %4</source>
        <translation>%1

%2

コンテキスト: %3 トークン · 料金: %4</translation>
    </message>
    <message>
        <location line="+49"/>
        <source>%1 — %2 models from live API · grouped by provider · type a custom id to override</source>
        <translation>%1 — ライブ API から取得した %2 モデル · プロバイダー別 · カスタム ID を入力して上書き</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Data Analyst Mode</source>
        <translation>データ分析モード</translation>
    </message>
    <message>
        <location line="+9"/>
        <location line="+149"/>
        <source>Hide</source>
        <translation>非表示</translation>
    </message>
    <message>
        <location line="-146"/>
        <location line="+149"/>
        <source>Don&apos;t show this card again — you can re-enable it from Preferences</source>
        <translation>このカードを今後表示しない — 環境設定から再度有効にできます</translation>
    </message>
    <message>
        <location line="-122"/>
        <source>&lt;img src=&apos;:/icons/database.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;i&gt;no connections&lt;/i&gt;</source>
        <translation>&lt;img src=&apos;:/icons/database.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;i&gt;接続なし&lt;/i&gt;</translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>&lt;img src=&apos;:/icons/database.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;b&gt;%n conn(s)&lt;/b&gt;</source>
        <translation>
            <numerusform>&lt;img src=&apos;:/icons/database.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;b&gt;%n 件の接続&lt;/b&gt;</numerusform>
        </translation>
    </message>
    <message>
        <location line="+16"/>
        <location line="+5"/>
        <location line="+130"/>
        <location line="+5"/>
        <source>(no model)</source>
        <translation>(モデルなし)</translation>
    </message>
    <message>
        <location line="-128"/>
        <source>Manage…</source>
        <translation>管理…</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>&lt;i&gt;Model too small for multi-table SQL. Try &lt;code&gt;ollama pull qwen2.5-coder:14b&lt;/code&gt; or a cloud model (Claude Sonnet · GPT-5 · Gemini 2.5 Pro · DeepSeek-V3).&lt;/i&gt;</source>
        <translation>&lt;i&gt;複数テーブルの SQL にはモデルが小さすぎます。&lt;code&gt;ollama pull qwen2.5-coder:14b&lt;/code&gt; かクラウドモデル (Claude Sonnet · GPT-5 · Gemini 2.5 Pro · DeepSeek-V3) をお試しください。&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>&lt;i&gt;Tips: drop a CSV in editor · ask about saved DBs · charts render inline&lt;/i&gt;</source>
        <translation>&lt;i&gt;ヒント: エディターに CSV をドロップ · 保存済みのDBについて質問 · グラフはインラインで描画&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+49"/>
        <source>Coding Mode</source>
        <translation>コーディングモード</translation>
    </message>
    <message>
        <location line="+40"/>
        <source>&lt;img src=&apos;:/icons/bot.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  Model:  &lt;b&gt;%1&lt;/b&gt;  &lt;img src=&apos;:/icons/check.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;</source>
        <translation>&lt;img src=&apos;:/icons/bot.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  モデル:  &lt;b&gt;%1&lt;/b&gt;  &lt;img src=&apos;:/icons/check.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;img src=&apos;:/icons/bot.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  Model:  &lt;b&gt;%1&lt;/b&gt;  &lt;img src=&apos;:/icons/alert-triangle.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;</source>
        <translation>&lt;img src=&apos;:/icons/bot.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  モデル:  &lt;b&gt;%1&lt;/b&gt;  &lt;img src=&apos;:/icons/alert-triangle.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;</translation>
    </message>
    <message>
        <location line="+79"/>
        <source>&lt;img src=&apos;:/icons/git-branch.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;i&gt;(couldn&apos;t read git)&lt;/i&gt;</source>
        <translation>&lt;img src=&apos;:/icons/git-branch.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;i&gt;(git を読み取れませんでした)&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>%1 modified</source>
        <translation>%1 件の変更</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 ahead</source>
        <translation>%1 コミット先行</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 behind</source>
        <translation>%1 コミット遅れ</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>clean</source>
        <comment>git status: no changes</comment>
        <translation>変更なし</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;img src=&apos;:/icons/git-branch.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;i&gt;no workspace&lt;/i&gt;</source>
        <translation>&lt;img src=&apos;:/icons/git-branch.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;i&gt;ワークスペースなし&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&lt;img src=&apos;:/icons/git-branch.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;i&gt;not a repo&lt;/i&gt;</source>
        <translation>&lt;img src=&apos;:/icons/git-branch.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;i&gt;リポジトリではありません&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Initialize repo</source>
        <translation>リポジトリを初期化</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Initialize git repository?</source>
        <translation>Git リポジトリを初期化しますか?</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Run &lt;code&gt;git init&lt;/code&gt; in:&lt;br&gt;&lt;b&gt;%1&lt;/b&gt;&lt;br&gt;&lt;br&gt;This creates a &lt;code&gt;.git/&lt;/code&gt; folder so the AI can use git tools (log, diff, blame, status) on this workspace.</source>
        <translation>次の場所で &lt;code&gt;git init&lt;/code&gt; を実行します:&lt;br&gt;&lt;b&gt;%1&lt;/b&gt;&lt;br&gt;&lt;br&gt;これにより &lt;code&gt;.git/&lt;/code&gt; フォルダーが作成され、AI がこのワークスペースで git ツール (log、diff、blame、status) を使えるようになります。</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>git not installed (apt install git)</source>
        <translation>git がインストールされていません (apt install git)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✓ Initialized git repo in %1</source>
        <translation>✓ %1 で Git リポジトリを初期化しました</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>git init failed: %1</source>
        <translation>git init に失敗しました: %1</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>unknown error</source>
        <translation>不明なエラー</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>&lt;i&gt;For agentic git / file edits, use a tool-capable model: Claude Sonnet · GPT-4o / GPT-5 · Gemini 2.5 Pro · qwen2.5-coder.&lt;/i&gt;</source>
        <translation>&lt;i&gt;エージェントによる git / ファイル編集には、ツール対応のモデルを使ってください: Claude Sonnet · GPT-4o / GPT-5 · Gemini 2.5 Pro · qwen2.5-coder。&lt;/i&gt;</translation>
    </message>
    <message>
        <source>&lt;i&gt;Tips: &lt;b&gt;Ctrl+I&lt;/b&gt; in editor · &lt;b&gt;@path/to/file.py&lt;/b&gt; · &lt;b&gt;Composer&lt;/b&gt; tab for multi-file edits&lt;/i&gt;</source>
        <translation type="vanished">&lt;i&gt;ヒント: エディターで &lt;b&gt;Ctrl+I&lt;/b&gt; · &lt;b&gt;@path/to/file.py&lt;/b&gt; · 複数ファイルの編集には &lt;b&gt;Composer&lt;/b&gt; タブ&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>Assistant reply copied</source>
        <translation>アシスタントの回答をコピーしました</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Code block copied</source>
        <translation>コードブロックをコピーしました</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Could not copy that code block</source>
        <translation>そのコードブロックをコピーできませんでした</translation>
    </message>
    <message>
        <location line="+61"/>
        <source>⏱ generating…</source>
        <translation>⏱ 生成中…</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>⏱ generating… %1 s</source>
        <translation>⏱ 生成中… %1 秒</translation>
    </message>
    <message>
        <location line="+111"/>
        <source>Connection lost mid-response</source>
        <translation>回答の途中で接続が切れました</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The model stopped unexpectedly</source>
        <translation>モデルが予期せず停止しました</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Hit the model&apos;s output/context limit</source>
        <translation>モデルの出力/コンテキストの上限に達しました</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Blocked by the provider&apos;s content filter</source>
        <translation>プロバイダーのコンテンツフィルターによってブロックされました</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Response cut off</source>
        <translation>回答が途中で切れました</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Older tool results in this turn were replaced by a short note.</source>
        <translation>このターンの古いツール結果は短いメモに置き換えられました。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Earlier steps of this turn were reduced to one line each.</source>
        <translation>このターンの以前のステップはそれぞれ一行に短縮されました。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Large tool results were cut.</source>
        <translation>大きなツール結果は切り詰められました。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Some results of the last step did not fit and were left out.</source>
        <translation>直前のステップの結果の一部は収まらなかったため省略されました。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Long arguments of the last step&apos;s tool calls were left out.</source>
        <translation>直前のステップのツール呼び出しの長い引数は省略されました。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Earlier messages of this chat were left out.</source>
        <translation>このチャットの以前のメッセージは省略されました。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Context shortened to fit the model&apos;s context window.</source>
        <translation>モデルのコンテキストウィンドウに収まるようにコンテキストを短縮しました。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The turn grew too long to keep using tools, so the assistant was asked to answer with what it has.</source>
        <translation>ターンが長くなりすぎてツールを使い続けられないため、アシスタントには手元の情報で回答するよう指示しました。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The assistant may need to read something again.</source>
        <translation>アシスタントが内容をもう一度読み込む必要があるかもしれません。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Context truncated: a request filled the model&apos;s context window, so Ollama dropped its start and the model did not see all of it.</source>
        <translation>コンテキストが切り詰められました: リクエストでモデルのコンテキストウィンドウがいっぱいになったため、Ollama がその先頭を削除し、モデルは全体を参照できませんでした。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Start a new chat, or raise the Context limit in AI Settings if your machine has the memory.</source>
        <translation>新しいチャットを開始するか、マシンのメモリに余裕があれば AI 設定でコンテキスト上限を引き上げてください。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Start a new chat, or use a model with a larger context window.</source>
        <translation>新しいチャットを開始するか、コンテキストウィンドウの大きいモデルを使用してください。</translation>
    </message>
    <message>
        <location line="+55"/>
        <source>Response cut off — %1</source>
        <translation>回答が途中で切れました — %1</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+40"/>
        <source>Retry</source>
        <translation>再試行</translation>
    </message>
    <message>
        <location line="-6"/>
        <source>Your question is back in the input.</source>
        <extracomment>Under a request that was not sent because it does not fit the model&apos;s window; the question the user typed is back in the input box.</extracomment>
        <translation>質問は入力欄に戻っています。</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>A question is waiting to be sent; Retry works once it is sent, or after Stop.</source>
        <translation>送信待ちの質問があります。[再試行] は、質問の送信後、または [停止] の後に使用できます。</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Retry sends the same request to %1 on the server it went to; the backend or server has changed since. Send the question again instead.</source>
        <translation>[再試行] は、同じリクエストを送信先だったサーバーの %1 に送ります。その後バックエンドまたはサーバーが変わっています。代わりに質問をもう一度送信してください。</translation>
    </message>
    <message>
        <location line="+115"/>
        <source>Ask Notepatra</source>
        <translation>Notepatra に質問</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>General assistant — it can&apos;t read your files or write to disk. Switch to Coding mode to work on the workspace.</source>
        <translation>汎用アシスタント — ファイルを読むことも、ディスクに書き込むこともできません。ワークスペースで作業するにはコーディングモードに切り替えてください。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Try:</source>
        <translation>試してみる:</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Explain this error message and how to fix it</source>
        <translation>このエラーメッセージの意味と修正方法を説明して</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Write a regular expression that matches an email address</source>
        <translation>メールアドレスに一致する正規表現を書いて</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Summarize the text I&apos;m about to paste</source>
        <translation>これから貼り付けるテキストを要約して</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Click to put this prompt in the input</source>
        <translation>クリックするとこのプロンプトを入力欄に入れます</translation>
    </message>
    <message>
        <location line="+105"/>
        <source>(tool budget used up)</source>
        <translation>(ツールの利用枠を使い切りました)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>not run</source>
        <translation>未実行</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>(budget exhausted)</source>
        <translation>(利用枠の上限に到達)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>skipped</source>
        <translation>スキップ</translation>
    </message>
    <message>
        <location line="+22"/>
        <location line="+11"/>
        <source>(repeated call)</source>
        <translation>(繰り返しの呼び出し)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>✗ already returned this output</source>
        <translation>✗ この出力はすでに返されています</translation>
    </message>
    <message>
        <location line="+40"/>
        <source>(malformed args)</source>
        <translation>(引数の形式が不正)</translation>
    </message>
    <message>
        <location line="+60"/>
        <source>✗ denied (read-only mode)</source>
        <translation>✗ 拒否されました (読み取り専用モード)</translation>
    </message>
    <message>
        <location line="+465"/>
        <source>&lt;b&gt;%1&lt;/b&gt; &amp;nbsp; &lt;span style=&apos;color:%2;&apos;&gt;%3&lt;/span&gt; &amp;nbsp; &lt;span style=&apos;color:%4;&apos;&gt;modifies data&lt;/span&gt;</source>
        <extracomment>%1 = tool name, %3 = connection or CSV file; %2/%4 are colours</extracomment>
        <translation>&lt;b&gt;%1&lt;/b&gt; &amp;nbsp; &lt;span style=&apos;color:%2;&apos;&gt;%3&lt;/span&gt; &amp;nbsp; &lt;span style=&apos;color:%4;&apos;&gt;データを変更します&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+155"/>
        <source>&lt;span style=&apos;color:%1;&apos;&gt;✗ Query failed.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:%1;&apos;&gt;✗ クエリに失敗しました。&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;span style=&apos;color:%1;&apos;&gt;✗ Write failed.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:%1;&apos;&gt;✗ 書き込みに失敗しました。&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&lt;span style=&apos;color:%1;&apos;&gt;✓ Approved — query executed.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:%1;&apos;&gt;✓ 承認済み — クエリを実行しました。&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;span style=&apos;color:%1;&apos;&gt;✓ Approved — written to disk.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:%1;&apos;&gt;✓ 承認済み — ディスクに書き込みました。&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+35"/>
        <source>&lt;span style=&apos;color:%1;&apos;&gt;✗ Rejected — not run.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:%1;&apos;&gt;✗ 却下 — 実行していません。&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+81"/>
        <location line="+3086"/>
        <source>Cancelled.</source>
        <translation>キャンセルしました。</translation>
    </message>
    <message>
        <location line="-2967"/>
        <source>Waiting for %1…</source>
        <translation>%1 を待っています…</translation>
    </message>
    <message>
        <location line="+63"/>
        <source>A query waited for %1, and did not run.</source>
        <translation>クエリは %1 を待ちましたが、実行されませんでした。</translation>
    </message>
    <message>
        <location line="+191"/>
        <source>Stopping… waiting for the database to report what happened.</source>
        <translation>停止しています… データベースからの結果の報告を待っています。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Stop requested, but this database cannot cancel a statement that is already running. The outcome will be shown here when it ends.</source>
        <translation>停止を要求しましたが、このデータベースは実行中のステートメントをキャンセルできません。終了すると結果がここに表示されます。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Waiting for %1; it starts when that ends. Stop cancels it.</source>
        <translation>%1 を待っています。それが終わると開始します。[停止] でキャンセルできます。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Still applying after you moved on. The outcome will be shown here when it ends.</source>
        <translation>次に進んだ後も適用中です。終了すると結果がここに表示されます。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Applying…</source>
        <translation>適用しています…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Waiting for the change approved before it; it still runs after you moved on, and the outcome will be shown here.</source>
        <translation>先に承認された変更を待っています。次に進んだ後も実行され、結果はここに表示されます。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Waiting for the change approved before it…</source>
        <translation>先に承認された変更を待っています…</translation>
    </message>
    <message>
        <location line="+194"/>
        <source>not run: stopped before it started, nothing was changed</source>
        <translation>未実行: 開始前に停止されたため、何も変更されていません</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>not run: its connection was changed after you approved it; nothing was changed</source>
        <translation>未実行: 承認後に接続が変更されたため、何も変更されていません</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>not run: no connection had this name when you approved it; nothing was changed</source>
        <translation>未実行: 承認時にこの名前の接続がなかったため、何も変更されていません</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>still running when Notepatra closed; its outcome is not known</source>
        <translation>Notepatra の終了時にまだ実行中でした。結果は不明です</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>interrupted; the database rolled it back (it reports: %1)</source>
        <translation>中断されました。データベースはロールバックしました (報告内容: %1)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>failed; the database reports: %1</source>
        <translation>失敗しました。データベースの報告内容: %1</translation>
    </message>
    <message numerus="yes">
        <location line="+21"/>
        <source>applied, %n row(s) changed</source>
        <translation>
            <numerusform>適用済み、%n 行を変更</numerusform>
        </translation>
    </message>
    <message>
        <location line="+4"/>
        <source>applied</source>
        <translation>適用済み</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>%1 %2.</source>
        <extracomment>The outcome line on an approved data change&apos;s card. %1 = a check mark (it worked) or a cross (it did not); %2 = the outcome, such as &quot;Applied, 3 row(s) changed&quot; or &quot;Not run: …&quot;. End it with your language&apos;s own full stop.</extracomment>
        <translation>%1 %2。</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>An approved statement was not run: Notepatra was closing before it started (%1). Nothing was changed.</source>
        <translation>承認済みのステートメントは実行されませんでした: 開始前に Notepatra が終了処理中でした (%1)。何も変更されていません。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>An approved statement was still running when Notepatra closed (%1); its outcome is not known.</source>
        <translation>承認済みのステートメントが、Notepatra の終了時にまだ実行中でした (%1)。結果は不明です。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>An approved statement from an earlier step was not run: Stop came before it started (%1). Nothing was changed.</source>
        <translation>以前のステップの承認済みステートメントは実行されませんでした: 開始前に停止されました (%1)。何も変更されていません。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>An approved statement from an earlier step finished after you moved on: %1 : %2.</source>
        <translation>以前のステップの承認済みステートメントが、次に進んだ後に終了しました: %1 : %2。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>An approved change of a conversation in another mode has ended; its outcome is shown there.</source>
        <translation>別のモードの会話で承認された変更が終了しました。結果はその会話に表示されています。</translation>
    </message>
    <message>
        <location line="+204"/>
        <source>AI client unavailable — tool-call results dropped.</source>
        <translation>AI クライアントを使用できません — ツール呼び出しの結果は破棄されました。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>The turn ended: the backend or model changed while it ran.</source>
        <translation>ターンが終了しました: 実行中にバックエンドまたはモデルが変わりました。</translation>
    </message>
    <message>
        <location line="+46"/>
        <source>Attach file as context</source>
        <translation>ファイルをコンテキストとして添付</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>All files (*);;Images (*.png *.jpg *.jpeg *.webp *.gif *.bmp);;Documents (*.pdf *.docx *.pptx *.xlsx *.odt);;Text (*.txt *.md *.json *.yaml *.toml *.csv *.xml *.html *.css);;Code (*.py *.js *.ts *.cpp *.h *.c *.rs *.go *.java *.sql *.sh)</source>
        <extracomment>File-dialog filters: translate the names only, keep every (*.ext) pattern and ;; unchanged</extracomment>
        <translation>すべてのファイル (*);;画像 (*.png *.jpg *.jpeg *.webp *.gif *.bmp);;ドキュメント (*.pdf *.docx *.pptx *.xlsx *.odt);;テキスト (*.txt *.md *.json *.yaml *.toml *.csv *.xml *.html *.css);;コード (*.py *.js *.ts *.cpp *.h *.c *.rs *.go *.java *.sql *.sh)</translation>
    </message>
    <message>
        <location line="+48"/>
        <source>✓ Attached: %1 (%2)</source>
        <extracomment>%2 = attachment kind keyword (image, pdf, docx, pptx, xlsx, text)</extracomment>
        <translation>✓ 添付しました: %1 (%2)</translation>
    </message>
    <message>
        <location line="+61"/>
        <source>  AI  ·  CODING  ·  AGENT</source>
        <translation>  AI  ·  コーディング  ·  エージェント</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Agent mode — the AI writes files directly to disk.</source>
        <translation>エージェントモード — AI がファイルをディスクに直接書き込みます。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>  AI  ·  CODING  ·  COMPOSE</source>
        <translation>  AI  ·  コーディング  ·  コンポーズ</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Compose mode — edits are proposed for your review before any write.</source>
        <translation>コンポーズモード — 編集は書き込みの前に提案として表示され、確認できます。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>  AI  ·  CODING  ·  ASK</source>
        <translation>  AI  ·  コーディング  ·  質問</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Ask mode — read-only. Reads files on demand; no file edits.</source>
        <translation>質問モード — 読み取り専用。必要に応じてファイルを読み取ります。ファイルは編集しません。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>  AI  ·  DATA</source>
        <translation>  AI  ·  データ</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Data analyst — queries your CSV files / database connections.</source>
        <translation>データ分析 — CSV ファイルやデータベース接続にクエリを実行します。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Chat — plain conversation; no file tools.</source>
        <translation>チャット — 通常の会話。ファイルツールはありません。</translation>
    </message>
    <message>
        <location line="+362"/>
        <source>OpenRouter  ·  recommended for variety</source>
        <translation>OpenRouter  ·  多様なモデルにおすすめ</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>367+ models — Claude, GPT, Gemini, DeepSeek, Llama, Qwen — one key</source>
        <translation>367 以上のモデル — Claude、GPT、Gemini、DeepSeek、Llama、Qwen — キーは 1 つだけ</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Direct OpenAI access — GPT-4o, GPT-5, o-series reasoning</source>
        <translation>OpenAI に直接アクセス — GPT-4o、GPT-5、o シリーズの推論モデル</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Ollama Cloud  ·  hosted big models</source>
        <translation>Ollama Cloud  ·  ホスト型の大規模モデル</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>your Ollama Cloud key</source>
        <translation>Ollama Cloud のキー</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>gpt-oss:120b · qwen3-coder:480b · deepseek-v3.1:671b — subscription based</source>
        <translation>gpt-oss:120b · qwen3-coder:480b · deepseek-v3.1:671b — サブスクリプション制</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Azure OpenAI  ·  enterprise</source>
        <translation>Azure OpenAI  ·  エンタープライズ</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>your Azure OpenAI key</source>
        <translation>Azure OpenAI のキー</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Resource + deployment routing · uses api-key header (not Bearer)</source>
        <translation>リソース + デプロイによるルーティング · api-key ヘッダーを使用 (Bearer ではありません)</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Get a key at &lt;a href=&quot;%1&quot; style=&quot;color:#0B5BAF; text-decoration:none;&quot;&gt;&lt;b&gt;%1&lt;/b&gt;&lt;/a&gt;, paste it below, then click &lt;b&gt;Test&lt;/b&gt; or &lt;b&gt;Save&lt;/b&gt;.</source>
        <translation>&lt;a href=&quot;%1&quot; style=&quot;color:#0B5BAF; text-decoration:none;&quot;&gt;&lt;b&gt;%1&lt;/b&gt;&lt;/a&gt; でキーを取得して下に貼り付け、&lt;b&gt;テスト&lt;/b&gt; または &lt;b&gt;保存&lt;/b&gt; をクリックしてください。</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>&lt;i style=&quot;color:#777;&quot;&gt;Already ran &lt;code style=&quot;background:#EFEDE3; padding:1px 4px; border-radius:2px;&quot;&gt;ollama signin&lt;/code&gt;? Pick the &lt;b&gt;Ollama&lt;/b&gt; backend instead — your local daemon proxies &lt;code&gt;:cloud&lt;/code&gt; models automatically. This section is for using Ollama Cloud without the local CLI.&lt;/i&gt;</source>
        <translation>&lt;i style=&quot;color:#777;&quot;&gt;すでに &lt;code style=&quot;background:#EFEDE3; padding:1px 4px; border-radius:2px;&quot;&gt;ollama signin&lt;/code&gt; を実行済みですか? その場合は &lt;b&gt;Ollama&lt;/b&gt; バックエンドを選んでください — ローカルのデーモンが &lt;code&gt;:cloud&lt;/code&gt; モデルを自動的に中継します。このセクションは、ローカルの CLI なしで Ollama Cloud を使うためのものです。&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Resource name:</source>
        <translation>リソース名:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>e.g. my-org-gpt</source>
        <translation>例: my-org-gpt</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Deployment:</source>
        <translation>デプロイ:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>e.g. gpt-4o-prod</source>
        <translation>例: gpt-4o-prod</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>API version:</source>
        <translation>API バージョン:</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Paste your %1 key here</source>
        <translation>%1 のキーをここに貼り付け</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Test</source>
        <comment>verb: test the API key</comment>
        <translation>テスト</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Send a /v1/models probe with this key without saving it</source>
        <translation>保存せずに、このキーで /v1/models への確認リクエストを送信</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Save</source>
        <translation>保存</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Validate, then save locally</source>
        <translation>検証してからローカルに保存</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Forget</source>
        <translation>キーを削除</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remove this key from your local config</source>
        <translation>このキーをローカルの設定から削除</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>&lt;i style=&quot;color:#888;&quot;&gt;No key saved yet.&lt;/i&gt;</source>
        <translation>&lt;i style=&quot;color:#888;&quot;&gt;キーはまだ保存されていません。&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;i style=&quot;color:#666;&quot;&gt;Saved key: &lt;code&gt;%1&lt;/code&gt;&lt;/i&gt;</source>
        <translation>&lt;i style=&quot;color:#666;&quot;&gt;保存済みのキー: &lt;code&gt;%1&lt;/code&gt;&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+58"/>
        <source>&lt;i&gt;(no key saved)&lt;/i&gt;</source>
        <translation>&lt;i&gt;(キーは保存されていません)&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>&lt;i&gt;Validating against the provider…&lt;/i&gt;</source>
        <translation>&lt;i&gt;プロバイダーで検証しています…&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>✗ Resource name required</source>
        <translation>✗ リソース名は必須です</translation>
    </message>
    <message>
        <location line="+47"/>
        <source>✓ Valid &amp;amp; saved · %1 models reachable</source>
        <translation>✓ 有効、保存しました · %1 モデルに接続可能</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✓ Test passed · %1 models reachable · click Save to persist</source>
        <translation>✓ テストに合格しました · %1 モデルに接続可能 · 保存するには [保存] をクリック</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Invalid key (HTTP 401)</source>
        <translation>無効なキー (HTTP 401)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Forbidden (HTTP 403)</source>
        <translation>アクセス拒否 (HTTP 403)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Rate limited (HTTP 429)</source>
        <translation>レート制限 (HTTP 429)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✗ %1 — key not saved</source>
        <translation>✗ %1 — キーは保存されていません</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>AI Settings — Cloud Providers</source>
        <translation>AI 設定 — クラウドプロバイダー</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>&lt;b&gt;Configure cloud AI providers.&lt;/b&gt;&lt;br&gt;Both keys can be saved at once — Notepatra picks the right one based on which backend you select in the panel. Keys are stored locally only (in &lt;code&gt;~/.config/notepatra/notepatra.conf&lt;/code&gt;) and never synced or transmitted except as the &lt;code&gt;Authorization: Bearer&lt;/code&gt; header on requests to the provider you chose.</source>
        <translation>&lt;b&gt;クラウド AI プロバイダーを設定します。&lt;/b&gt;&lt;br&gt;両方のキーを同時に保存できます — パネルで選んだバックエンドに応じて、Notepatra が適切なキーを使います。キーはローカル (&lt;code&gt;~/.config/notepatra/notepatra.conf&lt;/code&gt;) にのみ保存され、選んだプロバイダーへのリクエストの &lt;code&gt;Authorization: Bearer&lt;/code&gt; ヘッダーとして送られる以外に、同期も送信もされません。</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>AI Settings</source>
        <translation>AI 設定</translation>
    </message>
    <message>
        <location line="+87"/>
        <source>Context limit (tokens):</source>
        <translation>コンテキスト上限 (トークン):</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Default (%1)</source>
        <translation>既定 (%1)</translation>
    </message>
    <message>
        <location line="+765"/>
        <source>Its output will be sent to the AI service at %1.</source>
        <extracomment>%1 = host name of the AI service, such as openrouter.ai</extracomment>
        <translation>その出力は %1 の AI サービスに送信されます。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Its output will be sent to Ollama&apos;s cloud service, where the model %1 runs.</source>
        <extracomment>%1 = model name</extracomment>
        <translation>その出力は、モデル %1 が動作する Ollama のクラウドサービスに送信されます。</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>✗ not available in this mode</source>
        <translation>✗ このモードでは使用できません</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✗ already declined</source>
        <translation>✗ すでに拒否済み</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>✗ already ran; nothing changed since</source>
        <translation>✗ 実行済み。その後何も変更されていません</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>✗ command limit for this turn</source>
        <translation>✗ このターンのコマンド数の上限に達しました</translation>
    </message>
    <message numerus="yes">
        <location line="+95"/>
        <source>%n min</source>
        <extracomment>Time limit of a project command, shown after &quot;time limit&quot;</extracomment>
        <translation>
            <numerusform>%n 分</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+0"/>
        <source>%n s</source>
        <translation>
            <numerusform>%n 秒</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>in %1 · time limit %2</source>
        <extracomment>Heading of a project-command card, after its title. %1 = folder name (the project&apos;s name for its top folder); %2 = time limit, such as &quot;2 min&quot;</extracomment>
        <translation>%1 内 · 制限時間 %2</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Run a command</source>
        <extracomment>Title of the card where the user approves a command the AI agent wants to run</extracomment>
        <translation>コマンドの実行</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The agent wants to run this command in your project. Check it, edit it if needed, then choose Run or Don&apos;t run.</source>
        <translation>エージェントがプロジェクトでこのコマンドを実行しようとしています。内容を確認し、必要なら編集してから、[実行] または [実行しない] を選んでください。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Ran without asking: you allowed this exact command again in this conversation.</source>
        <translation>確認なしで実行しました: この会話では、このコマンドをそのまま再実行することが許可されています。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>You edited the command before it ran.</source>
        <translation>実行前にコマンドを編集しました。</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Runs with %1 in %2. It gets no keyboard input.</source>
        <extracomment>%1 = shell name (bash, zsh, pwsh, cmd...); %2 = full folder path</extracomment>
        <translation>%2 で %1 を使って実行します。キーボード入力は受け取りません。</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Allow this exact command again in this conversation</source>
        <translation>この会話では、このコマンドをそのまま再実行することを許可</translation>
    </message>
    <message>
        <location line="+28"/>
        <location line="+236"/>
        <source>[earlier output is not shown here; Open full output has all of it]</source>
        <translation>[以前の出力はここには表示されません。すべての出力は「出力全体を開く」で確認できます]</translation>
    </message>
    <message>
        <location line="-222"/>
        <source>Run</source>
        <translation>実行</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Don&apos;t run</source>
        <translation>実行しない</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Open full output</source>
        <translation>出力全体を開く</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>Look closely before running it: this command %1.</source>
        <extracomment>%1 = what the command may do, such as &quot;deletes files outside the project folder&quot; (several are separated by semicolons)</extracomment>
        <translation>実行する前によく確認してください。このコマンドは次のことを行います: %1。</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Type a command to run.</source>
        <translation>実行するコマンドを入力してください。</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Stopping… (ending it and everything it started)</source>
        <translation>停止しています… (コマンドとそれが起動したものをすべて終了します)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Running… Stop ends it and everything it started.</source>
        <translation>実行中… [停止] を押すと、コマンドとそれが起動したものをすべて終了します。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>✗ Not run: you chose Don&apos;t run.</source>
        <translation>✗ 実行されませんでした: [実行しない] が選ばれました。</translation>
    </message>
    <message>
        <location line="+132"/>
        <source>✗ Could not start %1: %2</source>
        <extracomment>%1 = shell name, %2 = the system&apos;s reason</extracomment>
        <translation>✗ %1 を起動できませんでした: %2</translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>✗ Timed out after %n s; it was stopped with everything it started.</source>
        <translation>
            <numerusform>✗ %n 秒でタイムアウトしました。コマンドとそれが起動したものをすべて停止しました。</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Stopped after %1 s: the AI panel was closed.</source>
        <translation>%1 秒後に停止しました: AI パネルが閉じられました。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Stopped after %1 s.</source>
        <translation>%1 秒後に停止しました。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>✗ Ended abnormally after %1 s.</source>
        <translation>✗ %1 秒後に異常終了しました。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>✓ Finished in %1 s (exit code 0).</source>
        <translation>✓ %1 秒で完了しました (終了コード 0)。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>✗ Exit code %1 after %2 s.</source>
        <translation>✗ %2 秒後に終了コード %1 で終了しました。</translation>
    </message>
    <message>
        <location line="+88"/>
        <source>The saved output could not be opened: %1</source>
        <translation>保存された出力を開けませんでした: %1</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Command output</source>
        <translation>コマンドの出力</translation>
    </message>
    <message>
        <source>Local Ollama models only. Default: %1 tokens (%2 for the first message of a plain Chat, which Ollama answers as a single prompt), or the model&apos;s own smaller trained window; a larger Modelfile num_ctx is used too. Set a value to let the assistant use the model&apos;s window up to this limit. A larger window lets the model see more and uses more memory. A Modelfile num_ctx smaller than the default does not lower it: set a smaller limit here for that. Cloud and other servers use the window they report.</source>
        <translation type="vanished">ローカルの Ollama モデルのみ。既定: %1 トークン (通常のチャットの最初のメッセージでは %2。Ollama がこれを単一のプロンプトとして応答するため)。モデル自体の学習済みウィンドウの方が小さい場合はそのサイズ。Modelfile の num_ctx の方が大きい場合はそれも使用されます。値を設定すると、アシスタントはこの上限までモデルのウィンドウを使用できます。ウィンドウが大きいほどモデルが参照できる量が増え、メモリ使用量も増えます。既定値より小さい Modelfile の num_ctx では既定値は下がりません。下げるには、ここで小さい上限を設定してください。クラウドやその他のサーバーでは、サーバーが報告するウィンドウを使用します。</translation>
    </message>
    <message>
        <location line="-1292"/>
        <source>Compose · proposed edits land in the Edit Plan for review</source>
        <translation>コンポーズ · 提案された編集は確認のため編集プランに入ります</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Agent · autonomous loop · edits hit disk on the fly</source>
        <translation>エージェント · 自律ループ · 編集はその場でディスクに反映</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>(empty path)</source>
        <translation>(空のパス)</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>%1 (refused: non-absolute path, %2)</source>
        <translation>%1 (拒否: 絶対パスではありません、%2)</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>%1 (refused: protected path)</source>
        <translation>%1 (拒否: 保護されたパス)</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>%1 (not written: the current file could not be read)</source>
        <translation>%1 (未書き込み: 現在のファイルを読み取れませんでした)</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>%1 (not written: the new text has characters %2 cannot encode; the file was not changed)</source>
        <extracomment>%1 = file path, %2 = encoding name</extracomment>
        <translation>%1 (未書き込み: 新しいテキストに %2 でエンコードできない文字が含まれています。ファイルは変更されていません)</translation>
    </message>
    <message>
        <source>Composer Apply: %1 wrote, %2 failed:</source>
        <translation type="vanished">Composer の適用: %1 件書き込み、%2 件失敗:</translation>
    </message>
    <message>
        <location line="+203"/>
        <source>%1 (delete failed)</source>
        <translation>%1 (削除に失敗しました)</translation>
    </message>
    <message>
        <location line="+59"/>
        <source>Undo apply: %1 reverted, %2 failed:</source>
        <translation>適用の取り消し: %1 件を元に戻し、%2 件失敗:</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>Please select a model to start chatting. Pick one from the dropdown above — Ollama runs locally on your machine, or click ⚙ to add an API key for OpenRouter / OpenAI / Azure / Ollama Cloud.</source>
        <translation>チャットを始めるにはモデルを選択してください。上のドロップダウンから選びます — Ollama はお使いのマシン上でローカルに動作します。OpenRouter / OpenAI / Azure / Ollama Cloud の APIキーを追加するには ⚙ をクリックしてください。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Please select a model to start chatting. Pick one from the dropdown above — Ollama runs locally on your machine.</source>
        <translation>チャットを始めるにはモデルを選択してください。上のドロップダウンから選びます — Ollama はお使いのマシン上でローカルに動作します。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Ollama is offline. Open a terminal and run `ollama serve`, then click ↻ Refresh above. Alternatively, switch the backend dropdown to llama.cpp / OpenRouter / OpenAI / Azure to use a different runner.</source>
        <translation>Ollama がオフラインです。ターミナルを開いて `ollama serve` を実行し、上の ↻ 更新 をクリックしてください。または、バックエンドのドロップダウンを llama.cpp / OpenRouter / OpenAI / Azure に切り替えて、別のランナーを使うこともできます。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Ollama is running but has no models installed yet. Run `ollama pull qwen2.5-coder:7b` for code work (~5 GB), or `ollama pull llama3.2:3b` for a lightweight chat model (~2 GB). Then click ↻ Refresh above.</source>
        <translation>Ollama は実行中ですが、モデルがまだインストールされていません。コード作業には `ollama pull qwen2.5-coder:7b` (約 5 GB)、軽量なチャットモデルには `ollama pull llama3.2:3b` (約 2 GB) を実行してください。その後、上の ↻ 更新 をクリックしてください。</translation>
    </message>
    <message>
        <source>This backend needs an API key. Click ⚙ Settings (top of the AI dock) to paste your key for OpenRouter / OpenAI / Azure / Ollama Cloud, save, and pick a model from the dropdown.</source>
        <translation type="vanished">このバックエンドには APIキーが必要です。⚙ 設定 (AIドックの上部) をクリックして OpenRouter / OpenAI / Azure / Ollama Cloud のキーを貼り付けて保存し、ドロップダウンからモデルを選んでください。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Detecting available models… If this hangs, click ↻ Refresh or switch the backend dropdown.</source>
        <translation>利用可能なモデルを検出しています… 進まない場合は、↻ 更新 をクリックするか、バックエンドのドロップダウンを切り替えてください。</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Pick a model first — see the dropdown above</source>
        <translation>先にモデルを選んでください — 上のドロップダウンを参照</translation>
    </message>
    <message>
        <location line="+65"/>
        <source>⚠ Chart error: %1</source>
        <translation>⚠ グラフのエラー: %1</translation>
    </message>
    <message>
        <location line="+60"/>
        <source>On Windows: download &lt;code&gt;notepatra-windows-x64-full.zip&lt;/code&gt; (or the &lt;code&gt;notepatra-full-*.msi&lt;/code&gt;) from the Releases page below and run it in place of your current install.</source>
        <translation>Windows の場合: 下のリリースページから &lt;code&gt;notepatra-windows-x64-full.zip&lt;/code&gt; (または &lt;code&gt;notepatra-full-*.msi&lt;/code&gt;) をダウンロードし、現在のインストールの代わりに実行してください。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;b&gt;Inline Vega-Lite charts aren&apos;t available on macOS.&lt;/b&gt; Homebrew&apos;s &lt;code&gt;qt@5&lt;/code&gt; no longer ships QtWebEngine and there is no Apple-Silicon Qt5 WebEngine, so the macOS Full build is DuckDB-only. You can still copy this chart&apos;s spec with &lt;b&gt;View JSON instead&lt;/b&gt;, and the model&apos;s fenced &lt;code&gt;```chart&lt;/code&gt; blocks already render inline natively (QtCharts) on macOS.</source>
        <translation>&lt;b&gt;インラインの Vega-Lite グラフは macOS では使用できません。&lt;/b&gt; Homebrew の &lt;code&gt;qt@5&lt;/code&gt; には QtWebEngine が含まれなくなり、Apple Silicon 向けの Qt5 WebEngine もないため、macOS の Full ビルドは DuckDB のみに対応しています。&lt;b&gt;代わりに JSON を表示&lt;/b&gt; でこのグラフの仕様をコピーすることはでき、モデルが返す &lt;code&gt;```chart&lt;/code&gt; のフェンスブロックは macOS でもネイティブ (QtCharts) でインライン描画されます。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>On Linux: download the file named &lt;code&gt;notepatra-linux-x64-full&lt;/code&gt; (or &lt;code&gt;-linux-arm64-full&lt;/code&gt; for ARM), make it executable, and replace your existing &lt;code&gt;notepatra&lt;/code&gt; binary (typically &lt;code&gt;~/.local/bin/notepatra&lt;/code&gt; or &lt;code&gt;/usr/local/bin/notepatra&lt;/code&gt;).</source>
        <translation>Linux の場合: &lt;code&gt;notepatra-linux-x64-full&lt;/code&gt; (ARM の場合は &lt;code&gt;-linux-arm64-full&lt;/code&gt;) という名前のファイルをダウンロードして実行可能にし、既存の &lt;code&gt;notepatra&lt;/code&gt; バイナリ (通常は &lt;code&gt;~/.local/bin/notepatra&lt;/code&gt; または &lt;code&gt;/usr/local/bin/notepatra&lt;/code&gt;) と置き換えてください。</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Install Charts Pack</source>
        <translation>グラフパックをインストール</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&lt;p&gt;&lt;b&gt;Inline Vega-Lite charts ship in the &quot;full&quot; build flavor (Linux and Windows).&lt;/b&gt;&lt;/p&gt;&lt;p&gt;Notepatra ships two binaries per release:&lt;/p&gt;&lt;ul&gt;&lt;li&gt;&lt;b&gt;Lite&lt;/b&gt; — what you&apos;re running now. The native &lt;code&gt;chart&lt;/code&gt; renderer (QtCharts) works everywhere; inline Vega-Lite (&lt;code&gt;generate_chart&lt;/code&gt;) charts do not.&lt;/li&gt;&lt;li&gt;&lt;b&gt;Full&lt;/b&gt; — bundles the DuckDB engine on every platform, plus QtWebEngine for inline Vega-Lite charts on &lt;b&gt;Linux and Windows&lt;/b&gt; (macOS Full is DuckDB-only).&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;%1&lt;/p&gt;&lt;p&gt;Your settings, chat history, and connections are preserved when you swap binaries — they live in your config folder, not the binary itself.&lt;/p&gt;</source>
        <extracomment>%1 = platform-specific install instruction</extracomment>
        <translation>&lt;p&gt;&lt;b&gt;インラインの Vega-Lite グラフは &quot;full&quot; ビルド (Linux と Windows) に含まれています。&lt;/b&gt;&lt;/p&gt;&lt;p&gt;Notepatra はリリースごとに 2 種類のバイナリを提供しています:&lt;/p&gt;&lt;ul&gt;&lt;li&gt;&lt;b&gt;Lite&lt;/b&gt; — 現在実行中のものです。ネイティブの &lt;code&gt;chart&lt;/code&gt; レンダラー (QtCharts) はどこでも動作しますが、インラインの Vega-Lite (&lt;code&gt;generate_chart&lt;/code&gt;) グラフは動作しません。&lt;/li&gt;&lt;li&gt;&lt;b&gt;Full&lt;/b&gt; — すべてのプラットフォームで DuckDB エンジンを同梱し、さらに &lt;b&gt;Linux と Windows&lt;/b&gt; ではインライン Vega-Lite グラフ用の QtWebEngine も同梱しています (macOS の Full は DuckDB のみ)。&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;%1&lt;/p&gt;&lt;p&gt;設定、チャット履歴、接続はバイナリを入れ替えても保持されます — これらはバイナリ自体ではなく設定フォルダーに保存されています。&lt;/p&gt;</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Open Releases Page</source>
        <translation>リリースページを開く</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Cancel</source>
        <translation>キャンセル</translation>
    </message>
    <message>
        <location line="-2913"/>
        <source>This query changes data. Review the SQL before it runs.</source>
        <translation>このクエリはデータを変更します。実行前に SQL を確認してください。</translation>
    </message>
    <message>
        <location line="-6045"/>
        <source>Disabled while Coding Mode is on — Coding Mode forces code-only output, so reasoning blocks would interfere with Insert at Cursor / Replace Selection. Switch to Chat or Data to use thinking mode.</source>
        <translation>コーディングモードがオンの間は無効です — コーディングモードはコードのみを出力させるため、推論ブロックがあると [カーソル位置に挿入] / [選択範囲を置換] の妨げになります。思考モードを使うにはチャットかデータに切り替えてください。</translation>
    </message>
    <message>
        <location line="+2240"/>
        <source>Nothing is prepended — Auto-attach open file is off, or this message doesn&apos;t trigger workspace context.</source>
        <translation>何も追加されません — [開いているファイルを自動添付] がオフか、このメッセージではワークスペースのコンテキストが使われません。</translation>
    </message>
    <message>
        <location line="+2468"/>
        <source>&lt;i&gt;Tips: &lt;b&gt;Ctrl+I&lt;/b&gt; in editor · &lt;b&gt;@path/to/file.py&lt;/b&gt; · &lt;b&gt;Compose&lt;/b&gt; (Coding mode) for multi-file edits&lt;/i&gt;</source>
        <translation>&lt;i&gt;ヒント: エディターで &lt;b&gt;Ctrl+I&lt;/b&gt; · &lt;b&gt;@path/to/file.py&lt;/b&gt; · 複数ファイルの編集には &lt;b&gt;コンポーズ&lt;/b&gt; (コーディングモード)&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+1338"/>
        <source>Agent wants to write this file. Review before it hits disk.</source>
        <translation>エージェントがこのファイルへの書き込みを求めています。ディスクに書き込まれる前に確認してください。</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>✓ Run query</source>
        <translation>✓ クエリを実行</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>✓ Approve</source>
        <translation>✓ 承認</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Approve all writes this turn</source>
        <translation>このターンの書き込みをすべて承認</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reject</source>
        <translation>却下</translation>
    </message>
    <message>
        <location line="+2164"/>
        <source>Local Ollama models only. Default: %1 tokens, or the model&apos;s own smaller trained window; a larger Modelfile num_ctx is used too. Set a value to let the assistant use the model&apos;s window up to this limit. A larger window lets the model see more and uses more memory. A Modelfile num_ctx smaller than the default does not lower it: set a smaller limit here for that. Cloud and other servers use the window they report.</source>
        <translation>ローカルの Ollama モデルのみ。既定: %1 トークン。モデル自体の学習済みウィンドウの方が小さい場合はそのサイズ。Modelfile の num_ctx の方が大きい場合はそれも使用されます。値を設定すると、アシスタントはこの上限までモデルのウィンドウを使用できます。ウィンドウが大きいほどモデルが参照できる量が増え、メモリ使用量も増えます。既定値より小さい Modelfile の num_ctx では既定値は下がりません。下げるには、ここで小さい上限を設定してください。クラウドやその他のサーバーでは、サーバーが報告するウィンドウを使用します。</translation>
    </message>
    <message>
        <location line="+252"/>
        <source>Compose Apply: %1 wrote, %2 failed:</source>
        <translation>コンポーズの適用: %1 件書き込み、%2 件失敗:</translation>
    </message>
    <message>
        <location line="+105"/>
        <source>Undo apply — files changed since apply</source>
        <translation>適用の取り消し — 適用後に変更されたファイル</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>These files changed since you applied them. Reverting will discard those changes:%1</source>
        <translation>次のファイルは適用後に変更されています。元に戻すとそれらの変更は破棄されます:%1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Revert them anyway, or skip them and revert only the unchanged files?</source>
        <translation>それでも元に戻しますか? それとも変更されたファイルをスキップして、変更のないファイルだけを元に戻しますか?</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Revert anyway</source>
        <translation>それでも元に戻す</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Skip changed files</source>
        <translation>変更されたファイルをスキップ</translation>
    </message>
</context>
<context>
    <name>AgentCommand</name>
    <message>
        <location filename="../src/agent_command.cpp" line="+450"/>
        <source>asks for administrator (root) rights</source>
        <translation>管理者 (root) 権限を要求する</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>deletes files outside the project folder</source>
        <translation>プロジェクトフォルダー外のファイルを削除する</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>deletes everything in the project folder</source>
        <translation>プロジェクトフォルダー内のすべてを削除する</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>deletes a path built from a variable, which may expand to something unexpected</source>
        <translation>変数から組み立てたパスを削除する (予期しないパスに展開される可能性があります)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>runs a script downloaded from the internet</source>
        <translation>インターネットからダウンロードしたスクリプトを実行する</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>force-pushes or deletes branches on a remote repository</source>
        <translation>リモートリポジトリに強制プッシュする、またはそのブランチを削除する</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>throws away uncommitted changes or git history</source>
        <translation>コミットされていない変更または git の履歴を破棄する</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>can erase or reformat a disk</source>
        <translation>ディスクを消去またはフォーマットする可能性がある</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>shuts down or restarts the computer</source>
        <translation>コンピューターをシャットダウンまたは再起動する</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>changes file permissions broadly or outside the project folder</source>
        <translation>ファイルのアクセス権を広範囲に、またはプロジェクトフォルダー外で変更する</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>ends other programs running on this computer</source>
        <translation>このコンピューターで実行中の他のプログラムを終了する</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>starts processes without limit and can freeze the computer</source>
        <translation>プロセスを際限なく起動し、コンピューターを固まらせる可能性がある</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>writes files outside the project folder</source>
        <translation>プロジェクトフォルダー外にファイルを書き込む</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>reads or uses a credentials file</source>
        <translation>認証情報ファイルを読み取る、または使用する</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>publishes to a public registry or release page</source>
        <translation>公開レジストリまたはリリースページに公開する</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>reaches the network (downloads or uploads)</source>
        <translation>ネットワークにアクセスする (ダウンロードまたはアップロード)</translation>
    </message>
    <message numerus="yes">
        <location line="+1032"/>
        <source>[%n characters of output were not shown here; Open full output has everything]</source>
        <translation>
            <numerusform>[出力のうち %n 文字はここに表示されていません。すべての出力は「出力全体を開く」で確認できます]</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>AiLogDialog</name>
    <message>
        <location filename="../src/ai_log_dialog.cpp" line="+53"/>
        <source>AI Interaction Log</source>
        <translation>AI対話ログ</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Backend:</source>
        <translation>バックエンド:</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+12"/>
        <source>(all)</source>
        <translation>(すべて)</translation>
    </message>
    <message>
        <location line="-2"/>
        <source>Mode:</source>
        <translation>モード:</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Model:</source>
        <translation>モデル:</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>substring match — empty = all</source>
        <translation>部分一致 — 空欄 = すべて</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Refresh</source>
        <translation>更新</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Export JSON…</source>
        <translation>JSON をエクスポート…</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Prune now</source>
        <translation>今すぐ整理</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Log AI interactions (7-day rotation)</source>
        <translation>AI とのやり取りを記録 (7 日間でローテーション)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>When ON, every request/response sent to any cloud or local LLM is recorded into ~/.config/notepatra/ai-logs/interactions.db. Rows older than 7 days are auto-pruned. Total DB size capped at 50 MB. Credentials are scrubbed before write.</source>
        <translation>オンにすると、クラウドまたはローカルの LLM に送信されたすべてのリクエスト/レスポンスが ~/.config/notepatra/ai-logs/interactions.db に記録されます。7 日より古い行は自動的に削除されます。DB の合計サイズの上限は 50 MB です。認証情報は書き込み前に除去されます。</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>When</source>
        <translation>日時</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Backend</source>
        <translation>バックエンド</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Model</source>
        <translation>モデル</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Mode</source>
        <translation>モード</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Role</source>
        <translation>ロール</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Preview</source>
        <translation>プレビュー</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Tokens/Time</source>
        <translation>トークン/時間</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Select a row to view the full content.</source>
        <translation>行を選択すると内容全体が表示されます。</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Close</source>
        <translation>閉じる</translation>
    </message>
    <message>
        <location line="+53"/>
        <source>%1 tok</source>
        <translation>%1 トークン</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>%1 ms</source>
        <translation>%1 ミリ秒</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>When        : </source>
        <extracomment>Field labels in the detail pane, padded so the colons line up.</extracomment>
        <translation>日時          : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Session     : </source>
        <translation>セッション    : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Backend     : </source>
        <translation>バックエンド  : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Model       : </source>
        <translation>モデル        : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Mode        : </source>
        <translation>モード        : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Role        : </source>
        <translation>ロール        : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Prompt tok  : </source>
        <translation>入力トークン  : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Eval tok    : </source>
        <translation>出力トークン  : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Elapsed ms  : </source>
        <translation>経過 ms       : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Tool        : </source>
        <translation>ツール        : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Tool args   :
</source>
        <translation>ツール引数    :
</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Tool result :
</source>
        <translation>ツール結果    :
</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Content     :
</source>
        <translation>内容          :
</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Error       :
</source>
        <translation>エラー        :
</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Export AI interaction log</source>
        <translation>AI対話ログをエクスポート</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>JSON files (*.json);;All files (*)</source>
        <translation>JSON ファイル (*.json);;すべてのファイル (*)</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Export failed</source>
        <translation>エクスポートに失敗しました</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not open %1 for writing</source>
        <translation>%1 を書き込み用に開けませんでした</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Export complete</source>
        <translation>エクスポートが完了しました</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Wrote %1 events to %2</source>
        <translation>%1 件のイベントを %2 に書き込みました</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Pruned</source>
        <translation>整理しました</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Rows older than 7 days dropped. DB size now %1 KB.</source>
        <translation>7 日より古い行を削除しました。現在の DB サイズは %1 KB です。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Logging disabled</source>
        <translation>ログ記録を無効にしました</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>AI interaction recording is now OFF. Existing rows are preserved but no new events will be written until you re-enable it with this toggle.</source>
        <translation>AI とのやり取りの記録はオフになりました。既存の行は保持されますが、この切り替えで再度有効にするまで、新しいイベントは書き込まれません。</translation>
    </message>
    <message>
        <source>AI interaction recording is now OFF. Existing rows are preserved but no new events will be written until you re-enable from this toggle or Settings → Privacy.</source>
        <translation type="vanished">AI とのやり取りの記録はオフになりました。既存の行は保持されますが、この切り替えか [設定] → [プライバシー] で再度有効にするまで、新しいイベントは書き込まれません。</translation>
    </message>
</context>
<context>
    <name>ChartModalDialog</name>
    <message>
        <location filename="../src/chart_modal.cpp" line="+32"/>
        <source>Chart Viewer</source>
        <translation>グラフビューアー</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Could not render chart: %1</source>
        <translation>グラフを描画できませんでした: %1</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>unknown error</source>
        <translation>不明なエラー</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>Copy image</source>
        <translation>画像をコピー</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Export…</source>
        <translation>エクスポート…</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>PNG · 1x (screen size)</source>
        <translation>PNG · 1x (画面サイズ)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>PNG · 2x (high-DPI)</source>
        <translation>PNG · 2x (高 DPI)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>PNG · 4x (poster)</source>
        <translation>PNG · 4x (ポスター)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>SVG · vector — interactive in browser</source>
        <translation>SVG · ベクター — ブラウザーで操作可能</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>HTML · fully interactive (hover/zoom)</source>
        <translation>HTML · 完全にインタラクティブ (ホバー/ズーム)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Spec JSON — paste into vega-editor</source>
        <translation>仕様の JSON — vega-editor に貼り付け</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>SVG · Full build only (Linux/Windows)</source>
        <translation>SVG · Full ビルドのみ (Linux/Windows)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>HTML · Full build only (Linux/Windows)</source>
        <translation>HTML · Full ビルドのみ (Linux/Windows)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Close</source>
        <translation>閉じる</translation>
    </message>
    <message>
        <location line="+39"/>
        <location line="+59"/>
        <location line="+38"/>
        <location line="+29"/>
        <location line="+23"/>
        <location line="+14"/>
        <source>Save failed</source>
        <translation>保存に失敗しました</translation>
    </message>
    <message>
        <location line="-162"/>
        <location line="+59"/>
        <location line="+38"/>
        <location line="+29"/>
        <location line="+23"/>
        <location line="+14"/>
        <source>Could not write %1</source>
        <translation>%1 に書き込めませんでした</translation>
    </message>
    <message>
        <location line="-160"/>
        <location line="+59"/>
        <location line="+90"/>
        <location line="+15"/>
        <source>Saved → %1</source>
        <translation>保存しました → %1</translation>
    </message>
    <message>
        <location line="-150"/>
        <source>Copy failed — chart not ready.</source>
        <translation>コピーに失敗しました — グラフの準備ができていません。</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+13"/>
        <source>Image copied to clipboard</source>
        <translation>画像をクリップボードにコピーしました</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Save chart as PNG</source>
        <translation>グラフを PNG として保存</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>PNG Image (*.png)</source>
        <translation>PNG 画像 (*.png)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Rendering %1× PNG…</source>
        <translation>%1× PNG を描画しています…</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+38"/>
        <source>Export failed</source>
        <translation>エクスポートに失敗しました</translation>
    </message>
    <message>
        <location line="-37"/>
        <location line="+38"/>
        <source>Vega-Lite chart did not finish rendering.</source>
        <translation>Vega-Lite グラフの描画が完了しませんでした。</translation>
    </message>
    <message>
        <location line="-14"/>
        <location line="+26"/>
        <source>SVG export</source>
        <translation>SVG エクスポート</translation>
    </message>
    <message>
        <location line="-25"/>
        <source>SVG export requires the Charts Pack (Vega-Lite renderer).</source>
        <translation>SVG エクスポートにはグラフパック (Vega-Lite レンダラー) が必要です。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Save chart as SVG</source>
        <translation>グラフを SVG として保存</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>SVG Image (*.svg)</source>
        <translation>SVG 画像 (*.svg)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Rendering SVG…</source>
        <translation>SVG を描画しています…</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Saved → %1 (open in a browser to interact)</source>
        <translation>保存しました → %1 (ブラウザーで開くと操作できます)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>SVG export requires the Charts Pack.</source>
        <translation>SVG エクスポートにはグラフパックが必要です。</translation>
    </message>
    <message>
        <location line="+8"/>
        <location line="+20"/>
        <source>HTML export</source>
        <translation>HTML エクスポート</translation>
    </message>
    <message>
        <location line="-19"/>
        <location line="+20"/>
        <source>Interactive HTML export requires the Charts Pack.</source>
        <translation>インタラクティブな HTML エクスポートにはグラフパックが必要です。</translation>
    </message>
    <message>
        <location line="-16"/>
        <source>Save chart as interactive HTML</source>
        <translation>グラフをインタラクティブな HTML として保存</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>HTML Document (*.html)</source>
        <translation>HTML ドキュメント (*.html)</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Saved → %1 (full hover/zoom in a browser)</source>
        <translation>保存しました → %1 (ブラウザーでホバー/ズームが可能)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Save chart spec as JSON</source>
        <translation>グラフ仕様を JSON として保存</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>JSON spec (*.json)</source>
        <translation>JSON 仕様 (*.json)</translation>
    </message>
</context>
<context>
    <name>ChartRender</name>
    <message>
        <location filename="../src/chartrender.cpp" line="+260"/>
        <source>line/scatter spec needs &apos;x&apos; and &apos;y&apos; column names.</source>
        <translation>折れ線/散布図の仕様には &apos;x&apos; と &apos;y&apos; の列名が必要です。</translation>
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
        <translation>data 配列が空です。</translation>
    </message>
    <message>
        <location line="-497"/>
        <source>bar spec needs &apos;x&apos; and &apos;y&apos; column names.</source>
        <translation>棒グラフの仕様には &apos;x&apos; と &apos;y&apos; の列名が必要です。</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>no usable rows for bar chart.</source>
        <translation>棒グラフに使える行がありません。</translation>
    </message>
    <message>
        <location line="+108"/>
        <source>pie spec needs &apos;label&apos; + &apos;value&apos; (or &apos;x&apos; + &apos;y&apos;) column names.</source>
        <translation>円グラフの仕様には &apos;label&apos; + &apos;value&apos; (または &apos;x&apos; + &apos;y&apos;) の列名が必要です。</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>no usable rows for pie chart.</source>
        <translation>円グラフに使える行がありません。</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>area spec needs &apos;x&apos; and &apos;y&apos; column names.</source>
        <translation>面グラフの仕様には &apos;x&apos; と &apos;y&apos; の列名が必要です。</translation>
    </message>
    <message>
        <location line="+75"/>
        <source>horizontal-bar spec needs &apos;x&apos; (category) and &apos;y&apos; (value) column names.</source>
        <translation>横棒グラフの仕様には &apos;x&apos; (カテゴリ) と &apos;y&apos; (値) の列名が必要です。</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>no usable rows for horizontal-bar chart.</source>
        <translation>横棒グラフに使える行がありません。</translation>
    </message>
    <message>
        <location line="+62"/>
        <source>multi-bar spec needs &apos;x&apos; (category) column name.</source>
        <translation>複数系列棒グラフの仕様には &apos;x&apos; (カテゴリ) の列名が必要です。</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>multi-bar spec needs &apos;y&apos; = array of value column names.</source>
        <translation>複数系列棒グラフの仕様には &apos;y&apos; = 値の列名の配列が必要です。</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>value</source>
        <extracomment>Value-axis title when a chart plots several value columns.</extracomment>
        <translation>値</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>histogram spec needs &apos;x&apos; (numeric column) name.</source>
        <translation>ヒストグラムの仕様には &apos;x&apos; (数値列) の名前が必要です。</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>no numeric values in column &apos;%1&apos;.</source>
        <translation>列 &apos;%1&apos; に数値がありません。</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>freq(%1)</source>
        <extracomment>Histogram bar-set name; %1 is the column name.</extracomment>
        <translation>度数(%1)</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Distribution of %1</source>
        <extracomment>Default histogram title; %1 is the column name.</extracomment>
        <translation>%1 の分布</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>frequency</source>
        <translation>度数</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>boxplot spec needs &apos;x&apos; (category) and &apos;y&apos; (numeric) column names.</source>
        <translation>箱ひげ図の仕様には &apos;x&apos; (カテゴリ) と &apos;y&apos; (数値) の列名が必要です。</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>no usable rows for boxplot.</source>
        <translation>箱ひげ図に使える行がありません。</translation>
    </message>
    <message>
        <location line="+169"/>
        <source>&lt;br&gt;%1% of %2 total</source>
        <extracomment>Bar hover; %1 is a percentage, %2 the category total.</extracomment>
        <translation>&lt;br&gt;合計 %2 のうち %1%</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>&lt;b&gt;%1&lt;/b&gt;&lt;br&gt;min %2 · Q1 %3&lt;br&gt;med %4&lt;br&gt;Q3 %5 · max %6</source>
        <extracomment>Box-plot hover: minimum, first quartile, median, third quartile, maximum.</extracomment>
        <translation>&lt;b&gt;%1&lt;/b&gt;&lt;br&gt;最小 %2 · Q1 %3&lt;br&gt;中央値 %4&lt;br&gt;Q3 %5 · 最大 %6</translation>
    </message>
    <message>
        <location line="+111"/>
        <source>View larger · export PNG/SVG/HTML/Spec</source>
        <translation>拡大表示 · PNG/SVG/HTML/仕様をエクスポート</translation>
    </message>
    <message>
        <location line="+81"/>
        <source>%1 charts need the WebEngine-backed Vega renderer, which isn&apos;t available on macOS. Use a bar / line / scatter ```chart block instead.</source>
        <extracomment>%1 is a chart type keyword such as heatmap (not translated).</extracomment>
        <translation>%1 グラフには WebEngine ベースの Vega レンダラーが必要ですが、macOS では使用できません。代わりに棒 / 折れ線 / 散布図の ```chart ブロックを使ってください。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 charts need the Full build (Linux/Windows) for the WebEngine-backed Vega renderer; the native ```chart types render in any build.</source>
        <extracomment>%1 is a chart type keyword such as heatmap (not translated).</extracomment>
        <translation>%1 グラフには WebEngine ベースの Vega レンダラーを含む Full ビルド (Linux/Windows) が必要です。ネイティブの ```chart の種類はどのビルドでも描画できます。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Unsupported chart type: %1</source>
        <translation>サポートされていないグラフの種類: %1</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>View larger · save as PNG · copy</source>
        <translation>拡大表示 · PNG として保存 · コピー</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>Chart spec JSON parse error: %1</source>
        <translation>グラフ仕様の JSON 解析エラー: %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Chart spec must be a JSON object.</source>
        <translation>グラフ仕様は JSON オブジェクトである必要があります。</translation>
    </message>
</context>
<context>
    <name>CompareDialog</name>
    <message>
        <location filename="../src/compare.cpp" line="+1555"/>
        <source>Compare — %1 ↔ %2</source>
        <translation>比較 — %1 ↔ %2</translation>
    </message>
</context>
<context>
    <name>CompareWidget</name>
    <message>
        <location line="-872"/>
        <source>Lock Editing</source>
        <translation>編集をロック</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Editing is unlocked. Lock to freeze the panes and recompare.</source>
        <translation>編集のロックが解除されています。ロックするとペインが固定され、再比較します。</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+34"/>
        <source>Unlock Editing</source>
        <translation>編集のロックを解除</translation>
    </message>
    <message>
        <location line="-33"/>
        <source>Locked by default. Unlock to edit the compare panes directly.</source>
        <translation>既定ではロックされています。ロックを解除すると比較ペインを直接編集できます。</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>&lt; Prev</source>
        <translation>&lt; 前へ</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Next &gt;</source>
        <translation>次へ &gt;</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Recompare</source>
        <translation>再比較</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Close</source>
        <translation>閉じる</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Close the compare view</source>
        <translation>比較ビューを閉じる</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Ignore spaces</source>
        <translation>空白を無視</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Ignore case</source>
        <translation>大文字と小文字を無視</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Ignore empty lines</source>
        <translation>空行を無視</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Diff only</source>
        <translation>差分のみ</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>ON (default): show only Added / Deleted / Changed rows. Untick to see the full files with matching lines included. Original line numbers are preserved in the gutter either way.</source>
        <translation>オン (既定): 追加 / 削除 / 変更された行だけを表示します。オフにすると、一致する行も含めたファイル全体を表示します。どちらの場合も元の行番号はガターに表示されます。</translation>
    </message>
    <message>
        <location line="+86"/>
        <source>Left file</source>
        <translation>左のファイル</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Right file</source>
        <translation>右のファイル</translation>
    </message>
    <message>
        <location line="+182"/>
        <source>These files differ too much to compare line by line quickly; the changes shown may not be the smallest set.</source>
        <translation>これらのファイルは違いが大きすぎるため、行ごとにすばやく比較できません。表示されている変更は最小の組み合わせではない可能性があります。</translation>
    </message>
    <message>
        <location line="+266"/>
        <source>✓ Files are identical — %1 lines</source>
        <translation>✓ ファイルは同一です — %1 行</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>+%1 added   -%2 removed   %3 diffs   %4 lines</source>
        <translation>+%1 追加   -%2 削除   %3 差分   %4 行</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Notepatra — Compare</source>
        <translation>Notepatra — 比較</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The two files are identical.

No differences found.</source>
        <translation>2 つのファイルは同一です。

差分は見つかりませんでした。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Close comparison</source>
        <translation>比較を閉じる</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Keep open</source>
        <translation>開いたままにする</translation>
    </message>
    <message>
        <location line="+47"/>
        <location line="+13"/>
        <source>Diff %1/%2</source>
        <translation>差分 %1/%2</translation>
    </message>
    <message>
        <location line="+146"/>
        <source>Hunk %1/%2  ·  rows %3–%4</source>
        <translation>ハンク %1/%2  ·  %3–%4 行</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Jump →</source>
        <translation>移動 →</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Scroll the diff to this hunk</source>
        <translation>差分をこのハンクまでスクロール</translation>
    </message>
</context>
<context>
    <name>CurlConvert</name>
    <message>
        <location filename="../src/curl_convert.cpp" line="+152"/>
        <source>Unterminated &apos; quote.</source>
        <translation>&apos; の引用符が閉じられていません。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Unterminated $&apos; quote.</source>
        <translation>$&apos; の引用符が閉じられていません。</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Unterminated &quot; quote.</source>
        <translation>&quot; の引用符が閉じられていません。</translation>
    </message>
    <message>
        <location line="+113"/>
        <source>Not a curl command (it must start with curl).</source>
        <translation>curl コマンドではありません (curl で始まる必要があります)。</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Ignored -H &apos;%1&apos; (curl uses it to remove a header).</source>
        <translation>-H &apos;%1&apos; を無視しました (curl ではヘッダーの削除に使われます)。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Ignored malformed header: %1</source>
        <translation>不正な形式のヘッダーを無視しました: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Body from file %1 was not read; paste the body into the Body tab.</source>
        <translation>ファイル %1 のボディは読み込まれていません。ボディを [ボディ] タブに貼り付けてください。</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>--data-urlencode %1 reads a file; it was not read.</source>
        <translation>--data-urlencode %1 はファイルを読み込みますが、読み込みは行われませんでした。</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>--json %1 reads a file; it was not read.</source>
        <translation>--json %1 はファイルを読み込みますが、読み込みは行われませんでした。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>-u without a password: the Authorization header uses an empty password.</source>
        <translation>パスワードなしの -u: Authorization ヘッダーには空のパスワードが使われます。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Cookie file %1 was not read.</source>
        <translation>Cookie ファイル %1 は読み込まれていません。</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>-k ignored: TLS certificate checks stay on.</source>
        <translation>-k を無視しました: TLS 証明書の検証は有効のままです。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>-L noted: the REST client shows redirects instead of following them.</source>
        <translation>-L を確認しました: RESTクライアントはリダイレクトに従わず、リダイレクトを表示します。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>-F (multipart form) is not supported; that part was skipped.</source>
        <translation>-F (マルチパートフォーム) はサポートされていません。その部分はスキップしました。</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Ignored extra URL: %1</source>
        <translation>余分な URL を無視しました: %1</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Option %1 needs a value.</source>
        <translation>オプション %1 には値が必要です。</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Option -%1 needs a value.</source>
        <translation>オプション -%1 には値が必要です。</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>No URL found in the curl command.</source>
        <translation>curl コマンドに URL が見つかりません。</translation>
    </message>
</context>
<context>
    <name>DbConnectionsDialog</name>
    <message>
        <location filename="../src/dbconnections.cpp" line="+2717"/>
        <source>Database Connections</source>
        <translation>データベース接続</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>+ New</source>
        <translation>+ 新規</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Delete</source>
        <translation>削除</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>(custom — pick a driver below)</source>
        <translation>(カスタム — 下でドライバーを選択)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>SQL Server (localhost, ODBC)</source>
        <translation>SQL Server (ローカルホスト、ODBC)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>SQL Server (Notepatra local Docker, port 14330)</source>
        <translation>SQL Server (Notepatra のローカル Docker、ポート 14330)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>SQL Server Express (named instance, ODBC)</source>
        <translation>SQL Server Express (名前付きインスタンス、ODBC)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Azure SQL Database (ODBC)</source>
        <translation>Azure SQL Database (ODBC 経由)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>PostgreSQL (localhost)</source>
        <translation>PostgreSQL (ローカルホスト)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>MySQL / MariaDB (localhost)</source>
        <translation>MySQL / MariaDB (ローカルホスト)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>SQLite (file on disk)</source>
        <translation>SQLite (ディスク上のファイル)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>DuckDB (file or :memory:)</source>
        <translation>DuckDB (ファイルまたは :memory:)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>default</source>
        <translation>既定</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Browse...</source>
        <translation>参照...</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Preset:</source>
        <translation>プリセット:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Name:</source>
        <translation>名前:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Driver:</source>
        <translation>ドライバー:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Host:</source>
        <translation>ホスト:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Port:</source>
        <translation>ポート:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Database:</source>
        <translation>データベース:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Username:</source>
        <translation>ユーザー名:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Password:</source>
        <translation>パスワード:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Options:</source>
        <translation>オプション:</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Save Changes</source>
        <translation>変更を保存</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Test</source>
        <translation>テスト</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Drivers not installed on this system: %1.</source>
        <translation>このシステムにインストールされていないドライバー: %1。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>All drivers available.</source>
        <translation>すべてのドライバーが利用可能です。</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>All sources (*.duckdb *.db *.csv *.parquet *.json);;DuckDB files (*.duckdb *.db);;CSV (*.csv);;Parquet (*.parquet);;JSON (*.json *.ndjson);;All files (*)</source>
        <translation>すべてのソース (*.duckdb *.db *.csv *.parquet *.json);;DuckDB ファイル (*.duckdb *.db);;CSV (*.csv);;Parquet (*.parquet);;JSON (*.json *.ndjson);;すべてのファイル (*)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>SQLite databases (*.db *.sqlite *.sqlite3);;All files (*)</source>
        <translation>SQLite データベース (*.db *.sqlite *.sqlite3);;すべてのファイル (*)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Select database file</source>
        <translation>データベースファイルを選択</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>(unnamed)</source>
        <translation>(名前なし)</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>New connection %1</source>
        <extracomment>Default name of a newly added database connection; %1 is its number.</extracomment>
        <translation>新しい接続 %1</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Delete connection?</source>
        <translation>接続を削除しますか?</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Delete &apos;%1&apos;? This cannot be undone.</source>
        <translation>&apos;%1&apos; を削除しますか? この操作は元に戻せません。</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Saved changes (not yet written to disk — click OK to commit).</source>
        <translation>変更を保存しました (まだディスクには書き込まれていません — 確定するには OK をクリックしてください)。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>✓ Connected successfully.</source>
        <translation>✓ 接続に成功しました。</translation>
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
            <numerusform>保存済みのデータベース接続 &lt;b&gt;%n 件すべて&lt;/b&gt; を削除しようとしています。保存済み接続のファイルは消去されます。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+4"/>
        <source>You are about to remove &lt;b&gt;%n&lt;/b&gt; saved database connection(s) (was %1, now %2). The change writes immediately to disk.</source>
        <extracomment>%n = connections removed, %1 = count before, %2 = count after</extracomment>
        <translation>
            <numerusform>保存済みのデータベース接続を &lt;b&gt;%n&lt;/b&gt; 件削除しようとしています (変更前 %1 件、変更後 %2 件)。この変更はすぐにディスクに書き込まれます。</numerusform>
        </translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Confirm deletion</source>
        <translation>削除の確認</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&lt;b&gt;This cannot be undone.&lt;/b&gt; Continue?</source>
        <translation>&lt;b&gt;この操作は元に戻せません。&lt;/b&gt; 続行しますか?</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Save failed</source>
        <translation>保存に失敗しました</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not write %1</source>
        <translation>%1 に書き込めませんでした</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>/path/to/your.db</source>
        <translation>例: /path/to/your.db</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Optional: QSQLITE_OPEN_URI=1, QSQLITE_BUSY_TIMEOUT=5000, etc.</source>
        <translation>省略可能: QSQLITE_OPEN_URI=1、QSQLITE_BUSY_TIMEOUT=5000 など</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>:memory:    or    /path/to/file.duckdb    or    /path/to/file.csv    or    /path/to/file.parquet    or    s3://bucket/key</source>
        <translation>:memory:    または    /path/to/file.duckdb    または    /path/to/file.csv    または    /path/to/file.parquet    または    s3://bucket/key</translation>
    </message>
    <message>
        <source>:memory:    or    /path/to.duckdb    or    /path/to.csv    or    /path/to.parquet    or    s3://bucket/key</source>
        <translation type="vanished">:memory:    または    /path/to.duckdb    または    /path/to.csv    または    /path/to.parquet    または    s3://bucket/key</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>S3 only: region;access_key_id;secret;session_token  (leave empty for non-S3)</source>
        <translation>S3 のみ: region;access_key_id;secret;session_token  (S3 以外は空欄のまま)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>e.g. master, NotepatraTest, tempdb</source>
        <translation>例: master、NotepatraTest、tempdb</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>127.0.0.1   (or SERVER\INSTANCE for named instances)</source>
        <translation>127.0.0.1   (名前付きインスタンスの場合は SERVER\INSTANCE)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>sa   (leave empty for Windows Auth)</source>
        <translation>sa   (Windows 認証の場合は空欄のまま)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>DRIVER={ODBC Driver 18 for SQL Server};Encrypt=no   (add Trusted_Connection=yes for Windows Auth)</source>
        <translation>DRIVER={ODBC Driver 18 for SQL Server};Encrypt=no   (Windows 認証の場合は Trusted_Connection=yes を追加)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>e.g. postgres, myapp_dev</source>
        <translation>例: postgres、myapp_dev</translation>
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
        <translation>例: postgres</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Optional: sslmode=disable;connect_timeout=10  (use sslmode=require for production / managed PG)</source>
        <translation>省略可能: sslmode=disable;connect_timeout=10  (本番環境やマネージド PG では sslmode=require を使用)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>e.g. mysql, myapp_dev</source>
        <translation>例: mysql、myapp_dev</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>root</source>
        <translation>例: root</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Optional: SSL_CA=/path/to/ca.pem;MYSQL_OPT_CONNECT_TIMEOUT=10</source>
        <translation>省略可能: SSL_CA=/path/to/ca.pem;MYSQL_OPT_CONNECT_TIMEOUT=10</translation>
    </message>
    <message>
        <location line="+57"/>
        <source>paste from MSSQL_SA_PASSWORD in docker/sql-server-local.yml</source>
        <translation>docker/sql-server-local.yml の MSSQL_SA_PASSWORD から貼り付け</translation>
    </message>
    <message>
        <location line="+77"/>
        <source>&lt;b&gt;SQL Server / ODBC driver is missing.&lt;/b&gt;&lt;br&gt;&lt;b&gt;Linux (Debian/Ubuntu):&lt;/b&gt; install Qt&apos;s ODBC plugin &lt;i&gt;and&lt;/i&gt; Microsoft&apos;s ODBC driver:&lt;br&gt;&lt;code&gt;sudo apt-get install libqt5sql5-odbc unixodbc-dev&lt;/code&gt;&lt;br&gt;&lt;code&gt;curl https://packages.microsoft.com/keys/microsoft.asc | sudo gpg --dearmor -o /usr/share/keyrings/microsoft-prod.gpg&lt;/code&gt;&lt;br&gt;&lt;code&gt;sudo ACCEPT_EULA=Y apt-get install msodbcsql18&lt;/code&gt;&lt;br&gt;&lt;b&gt;macOS:&lt;/b&gt; &lt;code&gt;brew tap microsoft/mssql-release &amp;amp;&amp;amp; HOMEBREW_ACCEPT_EULA=Y brew install msodbcsql18 unixodbc&lt;/code&gt;&lt;br&gt;&lt;b&gt;Windows:&lt;/b&gt; already bundled with Qt — restart Notepatra.</source>
        <translation>&lt;b&gt;SQL Server / ODBC ドライバーがありません。&lt;/b&gt;&lt;br&gt;&lt;b&gt;Linux (Debian/Ubuntu):&lt;/b&gt; Qt の ODBC プラグイン&lt;i&gt;と&lt;/i&gt; Microsoft の ODBC ドライバーをインストールしてください:&lt;br&gt;&lt;code&gt;sudo apt-get install libqt5sql5-odbc unixodbc-dev&lt;/code&gt;&lt;br&gt;&lt;code&gt;curl https://packages.microsoft.com/keys/microsoft.asc | sudo gpg --dearmor -o /usr/share/keyrings/microsoft-prod.gpg&lt;/code&gt;&lt;br&gt;&lt;code&gt;sudo ACCEPT_EULA=Y apt-get install msodbcsql18&lt;/code&gt;&lt;br&gt;&lt;b&gt;macOS:&lt;/b&gt; &lt;code&gt;brew tap microsoft/mssql-release &amp;amp;&amp;amp; HOMEBREW_ACCEPT_EULA=Y brew install msodbcsql18 unixodbc&lt;/code&gt;&lt;br&gt;&lt;b&gt;Windows:&lt;/b&gt; Qt に同梱済みです — Notepatra を再起動してください。</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>&lt;b&gt;PostgreSQL driver is missing.&lt;/b&gt;&lt;br&gt;&lt;b&gt;Linux:&lt;/b&gt; &lt;code&gt;sudo apt-get install libqt5sql5-psql&lt;/code&gt;&lt;br&gt;&lt;b&gt;macOS:&lt;/b&gt; already bundled with &lt;code&gt;brew install qt@5&lt;/code&gt;&lt;br&gt;&lt;b&gt;Windows:&lt;/b&gt; already bundled with Qt — restart Notepatra.</source>
        <translation>&lt;b&gt;PostgreSQL ドライバーがありません。&lt;/b&gt;&lt;br&gt;&lt;b&gt;Linux:&lt;/b&gt; &lt;code&gt;sudo apt-get install libqt5sql5-psql&lt;/code&gt;&lt;br&gt;&lt;b&gt;macOS:&lt;/b&gt; &lt;code&gt;brew install qt@5&lt;/code&gt; に同梱済み&lt;br&gt;&lt;b&gt;Windows:&lt;/b&gt; Qt に同梱済みです — Notepatra を再起動してください。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&lt;b&gt;MySQL driver is missing.&lt;/b&gt;&lt;br&gt;&lt;b&gt;Linux:&lt;/b&gt; &lt;code&gt;sudo apt-get install libqt5sql5-mysql&lt;/code&gt;&lt;br&gt;&lt;b&gt;macOS:&lt;/b&gt; already bundled with &lt;code&gt;brew install qt@5&lt;/code&gt;&lt;br&gt;&lt;b&gt;Windows:&lt;/b&gt; already bundled with Qt — restart Notepatra.</source>
        <translation>&lt;b&gt;MySQL ドライバーがありません。&lt;/b&gt;&lt;br&gt;&lt;b&gt;Linux:&lt;/b&gt; &lt;code&gt;sudo apt-get install libqt5sql5-mysql&lt;/code&gt;&lt;br&gt;&lt;b&gt;macOS:&lt;/b&gt; &lt;code&gt;brew install qt@5&lt;/code&gt; に同梱済み&lt;br&gt;&lt;b&gt;Windows:&lt;/b&gt; Qt に同梱済みです — Notepatra を再起動してください。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&lt;b&gt;DuckDB isn&apos;t in this Lite build.&lt;/b&gt; Download the &lt;b&gt;Full&lt;/b&gt; release — Linux, macOS and Windows Full all bundle the DuckDB v1.1.3 engine next to the binary. (Developers can also build the Full flavor from source with &lt;code&gt;-DNOTEPATRA_FULL=ON&lt;/code&gt;.)</source>
        <translation>&lt;b&gt;この Lite ビルドには DuckDB が含まれていません。&lt;/b&gt; &lt;b&gt;Full&lt;/b&gt; リリースをダウンロードしてください — Linux、macOS、Windows の Full にはいずれも DuckDB v1.1.3 エンジンがバイナリと一緒に同梱されています。(開発者は &lt;code&gt;-DNOTEPATRA_FULL=ON&lt;/code&gt; を指定してソースから Full をビルドすることもできます。)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;b&gt;%1 plugin is not available on this system.&lt;/b&gt;</source>
        <translation>&lt;b&gt;このシステムでは %1 プラグインを使用できません。&lt;/b&gt;</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>&lt;b&gt;Tip:&lt;/b&gt; for a local SQL Server, run &lt;code&gt;bash scripts/sql-server-local-setup.sh&lt;/code&gt; to spin up a Docker container + seed a sample DB. Named instances (&lt;code&gt;SERVER\SQLEXPRESS&lt;/code&gt;) use the SQL Browser service — leave Port at &lt;i&gt;default&lt;/i&gt;. Windows Auth: clear Username + add &lt;code&gt;Trusted_Connection=yes&lt;/code&gt; in Options.</source>
        <translation>&lt;b&gt;ヒント:&lt;/b&gt; ローカルの SQL Server を使う場合は、&lt;code&gt;bash scripts/sql-server-local-setup.sh&lt;/code&gt; を実行すると Docker コンテナーが起動し、サンプル DB が投入されます。名前付きインスタンス (&lt;code&gt;SERVER\SQLEXPRESS&lt;/code&gt;) は SQL Browser サービスを使うため、ポートは &lt;i&gt;既定&lt;/i&gt; のままにしてください。Windows 認証: ユーザー名を空にし、オプションに &lt;code&gt;Trusted_Connection=yes&lt;/code&gt; を追加します。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>&lt;b&gt;Tip:&lt;/b&gt; for managed Postgres (RDS, Cloud SQL, Neon), add &lt;code&gt;sslmode=require&lt;/code&gt; in Options. For Unix-socket connections, leave Host empty and put the socket dir in Options as &lt;code&gt;host=/var/run/postgresql&lt;/code&gt;.</source>
        <translation>&lt;b&gt;ヒント:&lt;/b&gt; マネージド Postgres (RDS、Cloud SQL、Neon) の場合は、オプションに &lt;code&gt;sslmode=require&lt;/code&gt; を追加してください。Unix ソケット接続の場合は、ホストを空にし、ソケットのディレクトリをオプションに &lt;code&gt;host=/var/run/postgresql&lt;/code&gt; として指定します。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&lt;b&gt;Tip:&lt;/b&gt; for TLS-required servers (RDS, PlanetScale), add &lt;code&gt;SSL_CA=/path/to/ca.pem&lt;/code&gt; in Options. For Unix sockets, set Host to an empty string and add &lt;code&gt;UNIX_SOCKET=/var/run/mysqld/mysqld.sock&lt;/code&gt; in Options.</source>
        <translation>&lt;b&gt;ヒント:&lt;/b&gt; TLS が必須のサーバー (RDS、PlanetScale) の場合は、オプションに &lt;code&gt;SSL_CA=/path/to/ca.pem&lt;/code&gt; を追加してください。Unix ソケットの場合は、ホストを空文字列にし、オプションに &lt;code&gt;UNIX_SOCKET=/var/run/mysqld/mysqld.sock&lt;/code&gt; を追加します。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&lt;b&gt;Tip:&lt;/b&gt; SQLite is file-based — no host / port / credentials. Use &lt;b&gt;Browse…&lt;/b&gt; to pick the .db file. The file is created if it doesn&apos;t exist on first connect.</source>
        <translation>&lt;b&gt;ヒント:&lt;/b&gt; SQLite はファイルベースです — ホスト / ポート / 認証情報は不要です。&lt;b&gt;参照…&lt;/b&gt; で .db ファイルを選んでください。ファイルが存在しない場合は、初回接続時に作成されます。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;b&gt;Tip:&lt;/b&gt; the Database field accepts &lt;code&gt;:memory:&lt;/code&gt;, a .duckdb file, or a path to CSV / Parquet / JSON / S3 — DuckDB reads them all directly. For S3 sources, fill Options with &lt;code&gt;region;access_key_id;secret;session_token&lt;/code&gt;.</source>
        <translation>&lt;b&gt;ヒント:&lt;/b&gt; [データベース] 欄には &lt;code&gt;:memory:&lt;/code&gt;、.duckdb ファイル、または CSV / Parquet / JSON / S3 へのパスを指定できます — DuckDB はいずれも直接読み込みます。S3 ソースの場合は、オプションに &lt;code&gt;region;access_key_id;secret;session_token&lt;/code&gt; を指定してください。</translation>
    </message>
</context>
<context>
    <name>DbTreeDialog</name>
    <message>
        <location filename="../src/dbtree.cpp" line="+282"/>
        <source>Database Browser</source>
        <translation>データベースブラウザー</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Browse your saved database connections. Click a connection to load its tables (lazy — only fetched on click). Right-click a table for schema export, sampling, or quick queries.</source>
        <translation>保存済みのデータベース接続を参照します。接続をクリックするとテーブルを読み込みます (遅延読み込み — クリックしたときだけ取得します)。テーブルを右クリックすると、スキーマのエクスポート、サンプリング、クイッククエリを利用できます。</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Connection:</source>
        <translation>接続:</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>(no connections saved)</source>
        <translation>(保存済みの接続なし)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>↻ Refresh</source>
        <translation>↻ 更新</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Re-introspect the selected connection</source>
        <translation>選択した接続を再取得</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Filter:</source>
        <translation>フィルター:</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>type to filter tables / columns</source>
        <translation>入力してテーブル / 列を絞り込み</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Object</source>
        <translation>オブジェクト</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Type</source>
        <translation>種類</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Detail</source>
        <translation>詳細</translation>
    </message>
    <message>
        <source>No DB connections saved. Add one in Tools → Database Connections.</source>
        <translation type="vanished">保存済みのDB接続がありません。[ツール] → [データベース接続] で追加してください。</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>Click a connection to load its schema.</source>
        <translation>接続をクリックするとスキーマを読み込みます。</translation>
    </message>
    <message>
        <location line="+12"/>
        <location line="+36"/>
        <source>(click to load)</source>
        <translation>(クリックして読み込み)</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>✗ Connection &apos;%1&apos; not found</source>
        <translation>✗ 接続 &apos;%1&apos; が見つかりません</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Loading schema for %1 …</source>
        <translation>%1 のスキーマを読み込んでいます …</translation>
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
        <translation>(既定)</translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n tables</source>
        <translation>
            <numerusform>%n 個のテーブル</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>%n cols</source>
        <translation>
            <numerusform>%n 列</numerusform>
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
        <translation>保存済みのDB接続がありません。AI パネルの [データ] 行にある [接続の管理…] で追加してください。</translation>
    </message>
    <message>
        <location line="+92"/>
        <source>(no tables)</source>
        <translation>(テーブルなし)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 connected — 0 tables</source>
        <translation>%1 に接続 — 0 テーブル</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>%1 connected — %2 tables across %3 schemas</source>
        <translation>%1 に接続 — %3 スキーマに %2 テーブル</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Send schema to AI</source>
        <translation>スキーマを AI に送信</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sample 10 rows (clipboard)</source>
        <translation>10 行をサンプリング (クリップボード)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy SELECT * (clipboard)</source>
        <translation>SELECT * をコピー (クリップボード)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✓ Schema for %1 pinned for next AI prompt</source>
        <translation>✓ %1 のスキーマを次の AI プロンプト用に固定しました</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>✓ SELECT … LIMIT 10 copied to clipboard</source>
        <translation>✓ SELECT … LIMIT 10 をクリップボードにコピーしました</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>✓ SELECT * copied to clipboard</source>
        <translation>✓ SELECT * をクリップボードにコピーしました</translation>
    </message>
</context>
<context>
    <name>DiagramAiDialog</name>
    <message>
        <location filename="../src/diagram/diagram_ai_dialog.cpp" line="+66"/>
        <source>Generate diagram with AI</source>
        <translation>AI でダイアグラムを生成</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Model:</source>
        <translation>モデル:</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Describe the diagram you want:</source>
        <translation>作成したいダイアグラムを説明してください:</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>e.g. A user-login flow: enter credentials, validate, go to the dashboard on success or show an error and retry. Users are stored in a database.</source>
        <translation>例: ユーザーのログインフロー: 認証情報を入力して検証し、成功したらダッシュボードへ移動、失敗したらエラーを表示して再試行する。ユーザーはデータベースに保存されている。</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+47"/>
        <source>Generate</source>
        <translation>生成</translation>
    </message>
    <message>
        <location line="-40"/>
        <source>Review — edit freely before inserting:</source>
        <translation>確認 — 挿入する前に自由に編集できます:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Generated .npd appears here for review.</source>
        <translation>生成された .npd は確認用にここに表示されます。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Insert</source>
        <translation>挿入</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Generating…</source>
        <translation>生成中…</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Type a description first.</source>
        <translation>先に説明を入力してください。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Generating with the local model…</source>
        <translation>ローカルモデルで生成しています…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Generating with %1…</source>
        <translation>%1 で生成しています…</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Review the .npd above, then Insert (or Generate again).</source>
        <translation>上の .npd を確認してから [挿入] を押してください (または再度 [生成])。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Generation failed: %1</source>
        <translation>生成に失敗しました: %1</translation>
    </message>
</context>
<context>
    <name>DiagramEditor</name>
    <message>
        <location filename="../src/diagram/diagram_editor.cpp" line="+49"/>
        <source>New</source>
        <comment>menu button: new diagram from a template</comment>
        <translation>新規</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Start a new diagram from a template</source>
        <translation>テンプレートから新しいダイアグラムを作成</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Flow chart</source>
        <translation>フローチャート</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>ER diagram</source>
        <translation>ER図</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>System design</source>
        <translation>システム設計</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Open</source>
        <comment>verb: open a diagram file</comment>
        <translation>開く</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Open a .npd diagram file</source>
        <translation>.npd ダイアグラムファイルを開く</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Save</source>
        <translation>保存</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Save the .npd source</source>
        <translation>.npd ソースを保存</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>AI Generate</source>
        <translation>AI 生成</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Describe a diagram in words; review the generated .npd before inserting</source>
        <translation>ダイアグラムを言葉で説明し、生成された .npd を確認してから挿入します</translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+222"/>
        <source>Import Mermaid</source>
        <translation>Mermaid をインポート</translation>
    </message>
    <message>
        <location line="-220"/>
        <source>Paste a Mermaid flowchart and convert it to .npd</source>
        <translation>Mermaid のフローチャートを貼り付けて .npd に変換</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Export</source>
        <translation>エクスポート</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Export the rendered diagram</source>
        <translation>描画されたダイアグラムをエクスポート</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Fit</source>
        <comment>button: fit the diagram to the view</comment>
        <translation>全体表示</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Fit the diagram to the view</source>
        <translation>ダイアグラムをビューに合わせる</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Help</source>
        <translation>ヘルプ</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>How to create a diagram + .npd syntax (shapes, icons, arrows)</source>
        <translation>ダイアグラムの作成方法と .npd の構文 (図形、アイコン、矢印)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>New diagram</source>
        <translation>新しいダイアグラム</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Write .npd here — or pick New ▾ for a template.

node a (Start)
node b [Process]
a -&gt; b : go</source>
        <extracomment>The lines after the blank line are .npd source code: keep them unchanged.</extracomment>
        <translation>ここに .npd を書くか、[新規 ▾] からテンプレートを選んでください。

node a (Start)
node b [Process]
a -&gt; b : go</translation>
    </message>
    <message>
        <location line="+73"/>
        <source>%1 · %2 · parsed clean</source>
        <extracomment>%1 = &quot;N node(s)&quot;, %2 = &quot;N edge(s)&quot;</extracomment>
        <translation>%1 · %2 · 解析エラーなし</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n node(s)</source>
        <translation>
            <numerusform>%n ノード</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n edge(s)</source>
        <translation>
            <numerusform>%n エッジ</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+4"/>
        <source>%1 · (%n node(s))</source>
        <extracomment>%1 is a .npd parse error (English; it is shared with the AI and MCP tools).</extracomment>
        <translation>
            <numerusform>%1 · (%n ノード)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+17"/>
        <location line="+4"/>
        <source>Open diagram</source>
        <translation>ダイアグラムを開く</translation>
    </message>
    <message>
        <location line="-4"/>
        <source>Notepatra diagram (*.npd);;All files (*)</source>
        <translation>Notepatra ダイアグラム (*.npd);;すべてのファイル (*)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Could not read:
%1</source>
        <translation>読み込めませんでした:
%1</translation>
    </message>
    <message>
        <location line="+12"/>
        <location line="+18"/>
        <source>Save diagram</source>
        <translation>ダイアグラムを保存</translation>
    </message>
    <message>
        <location line="-17"/>
        <source>Notepatra diagram (*.npd)</source>
        <translation>Notepatra ダイアグラム (*.npd)</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Could not write:
%1</source>
        <translation>書き込めませんでした:
%1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Could not write:
%1

%2</source>
        <translation>書き込めませんでした:
%1

%2</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Export diagram</source>
        <translation>ダイアグラムをエクスポート</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 (*.%2);;All files (*)</source>
        <extracomment>File-dialog filter; %1 is a format name such as PNG, %2 its extension.</extracomment>
        <translation>%1 (*.%2);;すべてのファイル (*)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Exported %1</source>
        <translation>%1 をエクスポートしました</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Paste a Mermaid flowchart, then Import:</source>
        <translation>Mermaid のフローチャートを貼り付けて [インポート] を押してください:</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Import</source>
        <translation>インポート</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Nothing to import.</source>
        <translation>インポートするものがありません。</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Diagrams — how to create one</source>
        <translation>ダイアグラム — 作成方法</translation>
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
&lt;h2&gt;ダイアグラムを作成する 3 つの方法&lt;/h2&gt;
&lt;ol&gt;
&lt;li&gt;&lt;b&gt;AI 生成&lt;/b&gt; — クリックして、作りたいものを普通の言葉で説明し
    (「検証付きのログインフロー、ユーザーはデータベースに保存」)、生成された
    ダイアグラムを確認してから挿入します。&lt;i&gt;構文を覚える必要はありません。&lt;/i&gt;&lt;/li&gt;
&lt;li&gt;&lt;b&gt;新規&lt;/b&gt; — フロー、ER、システムのテンプレートから始めて調整します。&lt;/li&gt;
&lt;li&gt;左のペインに &lt;b&gt;.npd を書く&lt;/b&gt; — 入力に合わせて右のキャンバスが更新されます。
    (Mermaid のフローチャートがすでにある場合は &lt;b&gt;Mermaid をインポート&lt;/b&gt;。)&lt;/li&gt;
&lt;/ol&gt;

&lt;h3&gt;図形 — ノードの輪郭&lt;/h3&gt;
&lt;pre&gt;node a (Start)          角丸   — 開始 / 終了
node b [Process]        四角形 — 既定
node c {Valid?}         ひし形 — 判断
node d ([Users])        円柱 — データベース&lt;/pre&gt;

&lt;h3&gt;アイコン — リッチなグリフ&lt;/h3&gt;
&lt;pre&gt;icon db :database &quot;Users DB&quot;&lt;/pre&gt;
&lt;p&gt;アイコン名: &lt;code&gt;database, server, user, patient, hospital, document,
cloud, gear, table, process, decision, chart&lt;/code&gt;。&lt;/p&gt;

&lt;h3&gt;矢印 &amp;amp; 接続&lt;/h3&gt;
&lt;pre&gt;a -&amp;gt; b                  a から b への矢印
a -&amp;gt; b : yes            ラベル付きの矢印 (コロンの前にスペース)
a &amp;lt;-&amp;gt; b : sync          双方向 (ラベルは省略可能)
a -.-&amp;gt; b                破線 — 非同期 / 任意 / ベストエフォート
a &amp;lt;.-&amp;gt; b                双方向の破線
a -&amp;gt; b -&amp;gt; c : ok        連結 — a から b、次に b から c。ラベルは最後の区間に付きます&lt;/pre&gt;
&lt;p&gt;色は接続の行ではなく &lt;b&gt;node&lt;/b&gt; の行に指定します (下記参照)。&lt;/p&gt;

&lt;h3&gt;図形をすっきり保つ — 詳細はホバーで&lt;/h3&gt;
&lt;pre&gt;node dash [Dashboard] :: &quot;Loads the saved session and open tabs&quot;&lt;/pre&gt;
&lt;p&gt;短いテキストは図形内に表示され、ノードにカーソルを合わせると全文が表示されます。&lt;/p&gt;

&lt;h3&gt;記号ごとに色を付ける (省略可能)&lt;/h3&gt;
&lt;pre&gt;node start (Start) green
node proc  [Process] #1565c0
node check {Valid?} orange
node err   [Error] red&lt;/pre&gt;
&lt;p&gt;&lt;b&gt;図形の後ろ&lt;/b&gt;に色を追加します — &lt;code&gt;#hex&lt;/code&gt; 値 (&lt;code&gt;#1565c0&lt;/code&gt;)
または一般的な色名 (green、blue、orange、red、teal、purple…)。&lt;b&gt;明るい&lt;/b&gt;パレット
(paper、slate) ではノードが&lt;b&gt;淡く色付け&lt;/b&gt;されます: 色の薄い塗り、濃い色の
枠線、通常の暗い文字です。&lt;b&gt;暗い&lt;/b&gt;パレットではノードが単色で塗りつぶされ、
文字のコントラストは自動調整されます。どちらでも読みやすさは保たれます。色のないノードは
ダイアグラムの&lt;b&gt;パレット&lt;/b&gt;に従うため、すべて色なしにするとすっきりしたモノクロの外観になります。&lt;/p&gt;
&lt;p&gt;色は&lt;b&gt;すべての種類のノードとすべてのダイアグラム&lt;/b&gt;で使えます — 四角形、角丸、判断、
データベースの円柱 (&lt;code&gt;node t ([Table]) green&lt;/code&gt;)、アイコン
(&lt;code&gt;icon db :database &quot;DB&quot; #1565c0&lt;/code&gt;) を、フロー、ER、&lt;em&gt;および&lt;/em&gt;システムのダイアグラムで同様に使えます。
色は図形の後ろ、&lt;code&gt;::&lt;/code&gt; のホバーより前に置きます。&lt;/p&gt;

&lt;h3&gt;グループ化、注釈、説明&lt;/h3&gt;
&lt;pre&gt;group &quot;Edge tier&quot; : cdn api      それらのノードの背後にラベル付きの枠を描画
note api &quot;Rate-limited to 100 rps&quot;   ノードの横に固定される小さなカード
legend dashed &quot;async&quot;            凡例の行 — 破線の見本
legend #cc785c &quot;hot path&quot;        凡例の行 — 色の見本&lt;/pre&gt;
&lt;p&gt;&lt;code&gt;group&lt;/code&gt; 内のすべての ID は実在するノードである必要があり、ノードは
&lt;b&gt;1 つ&lt;/b&gt;のグループにしか属せません。凡例のボックスは、少なくとも 1 行の
&lt;code&gt;legend&lt;/code&gt; 行を書いた場合にのみ表示されます。&lt;/p&gt;

&lt;h3&gt;タイトル、方向、パレット、キャプション&lt;/h3&gt;
&lt;pre&gt;diagram flow            flow | er | system
title &quot;User Login&quot;
direction LR            TB (上から下、既定) | LR (左から右)
palette auto            auto | paper | slate | clay | ocean | forest | mono | default
textbox &quot;A caption shown under the diagram.&quot;&lt;/pre&gt;
&lt;p&gt;&lt;b&gt;auto&lt;/b&gt; (palette 行を書かない場合の既定) はアプリのテーマに従います:
ライトテーマでは明るい &lt;b&gt;paper&lt;/b&gt; パレット、ダークテーマでは暗い &lt;b&gt;default&lt;/b&gt;
パレットになります。&lt;b&gt;paper&lt;/b&gt; と &lt;b&gt;slate&lt;/b&gt; は明るく、それ以外は暗いパレットです。&lt;/p&gt;

&lt;h3&gt;キャンバス &amp;amp; エクスポート&lt;/h3&gt;
&lt;p&gt;ドラッグでパン、スクロールでズーム、ダブルクリックで全体表示します。描画されたダイアグラムは
&lt;b&gt;エクスポート&lt;/b&gt; ボタンで書き出せます — どのビルドでも &lt;b&gt;PNG、JPEG、PDF&lt;/b&gt;、さらに
Qt に Svg モジュール / WebP 画像プラグインがある場合は &lt;b&gt;SVG、HTML、WebP&lt;/b&gt; にも対応します。
メニューには、このビルドで実際に書き出せる形式だけが表示されます。&lt;/p&gt;

&lt;h3&gt;完全な例&lt;/h3&gt;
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
        <translation>ダイアグラムのプレビュー — 左に .npd を入力してください</translation>
    </message>
</context>
<context>
    <name>DuckDb</name>
    <message>
        <location filename="../src/ai_tools.cpp" line="+2032"/>
        <source>an approved change from the AI assistant</source>
        <translation>AIアシスタントからの承認済みの変更</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>a query from the AI assistant</source>
        <translation>AIアシスタントからのクエリ</translation>
    </message>
    <message>
        <location filename="../src/dbconnections.cpp" line="-894"/>
        <source>a table listing</source>
        <translation>テーブル一覧の取得</translation>
    </message>
    <message>
        <location filename="../src/dbtree.cpp" line="-343"/>
        <source>the database tree</source>
        <translation>データベースツリー</translation>
    </message>
    <message>
        <location filename="../src/duckdb_client.cpp" line="+97"/>
        <source>DuckDB, which %1 is using to run statements with writes allowed</source>
        <translation>%1 が書き込みを許可したステートメントの実行に使用している DuckDB</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>DuckDB, which %1 is using</source>
        <translation>%1 が使用中の DuckDB</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>DuckDB, which %1 is waiting to use for statements with writes allowed</source>
        <translation>%1 が書き込みを許可したステートメントのために使用を待っている DuckDB</translation>
    </message>
    <message>
        <location line="+26"/>
        <location line="+144"/>
        <location line="+149"/>
        <source>another query</source>
        <translation>別のクエリ</translation>
    </message>
    <message>
        <location line="-158"/>
        <source>the database file, which %1 is using</source>
        <translation>%1 が使用中のデータベースファイル</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>the database file, which %1 is waiting to write to</source>
        <translation>%1 が書き込みを待っているデータベースファイル</translation>
    </message>
    <message>
        <location filename="../src/mcp_host_control.cpp" line="+755"/>
        <location line="+81"/>
        <location line="+36"/>
        <location line="+36"/>
        <location line="+224"/>
        <source>a query from an MCP client</source>
        <translation>MCP クライアントからのクエリ</translation>
    </message>
    <message>
        <location line="-1"/>
        <source>a change approved for an MCP client</source>
        <translation>MCP クライアント向けに承認された変更</translation>
    </message>
    <message>
        <location filename="../src/sql_notebook.cpp" line="+587"/>
        <source>the SQL notebook</source>
        <translation>SQL ノートブック</translation>
    </message>
</context>
<context>
    <name>EditPlanList</name>
    <message>
        <location filename="../src/edit_plan.cpp" line="+375"/>
        <source>Apply All</source>
        <translation>すべて適用</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Write every file in the plan to disk</source>
        <translation>プラン内のすべてのファイルをディスクに書き込む</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Apply Selected</source>
        <translation>選択項目を適用</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Write only checked files</source>
        <translation>チェックしたファイルだけを書き込む</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Reject All</source>
        <translation>すべて却下</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Discard the plan without writing any files</source>
        <translation>ファイルを書き込まずにプランを破棄</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>↶ Undo apply</source>
        <translation>↶ 適用を取り消す</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Restore the files from the last Apply to their previous content</source>
        <translation>最後に適用したファイルを以前の内容に戻す</translation>
    </message>
</context>
<context>
    <name>EditPlanRow</name>
    <message>
        <location line="-190"/>
        <source>Include in Apply Selected</source>
        <translation>[選択項目を適用] に含める</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>✓ applied</source>
        <translation>✓ 適用済み</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Diff</source>
        <translation>差分</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show before/after preview</source>
        <translation>変更前/変更後のプレビューを表示</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Remove this edit from the plan</source>
        <translation>この編集をプランから削除</translation>
    </message>
</context>
<context>
    <name>Editor</name>
    <message>
        <location filename="../src/editor.cpp" line="+338"/>
        <source>%1 px, %2 px</source>
        <extracomment>Crosshair readout: %1 = x, %2 = y position in pixels</extracomment>
        <translation>%1 px、%2 px</translation>
    </message>
    <message numerus="yes">
        <location line="+530"/>
        <source>%1 cannot store %n character(s) in this document, starting on line %2: %3. Saving in %1 would replace them with &apos;?&apos;. Keep the file in UTF-8 instead (Encoding &gt; Convert to &gt; UTF-8).</source>
        <extracomment>%1 = encoding name, %2 = line number, %3 = the characters with their code points.</extracomment>
        <translation>
            <numerusform>%1 では、このドキュメントの %n 個の文字 (%2 行目から) を保存できません: %3。%1 で保存すると、これらの文字は &apos;?&apos; に置き換えられます。代わりにファイルを UTF-8 のままにしてください ([エンコード] &gt; [変換] &gt; [UTF-8])。</numerusform>
        </translation>
    </message>
    <message>
        <location line="+888"/>
        <source>Select a hex code such as 1F525, or one character.</source>
        <translation>1F525 などの 16 進コード、または 1 文字を選択してください。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Type a hex code such as 1F525 before the caret first.</source>
        <translation>まず、カーソルの直前に 1F525 などの 16 進コードを入力してください。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 is a surrogate code point, not a character.</source>
        <translation>%1 はサロゲートコードポイントで、文字ではありません。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 is a noncharacter and cannot be inserted.</source>
        <translation>%1 は非文字のため挿入できません。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>U+0000 (NUL) cannot be inserted.</source>
        <translation>U+0000 (NUL) は挿入できません。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 is a control character and is not inserted this way.</source>
        <translation>%1 は制御文字のため、この方法では挿入されません。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Unicode ends at U+10FFFF.</source>
        <translation>Unicode は U+10FFFF までです。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 is not an assigned character.</source>
        <translation>%1 には文字が割り当てられていません。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>The document is read-only.</source>
        <translation>ドキュメントは読み取り専用です。</translation>
    </message>
    <message>
        <location line="+533"/>
        <source>&quot;%1&quot; was not opened: %2 GB exceeds your %3 GB memory limit. Raise it in Preferences → Editing → Large files, then open the file again.</source>
        <translation>「%1」を開きませんでした: %2 GB はメモリ上限の %3 GB を超えています。[環境設定] → [編集] → [大きなファイル] で上限を引き上げてから、もう一度ファイルを開いてください。</translation>
    </message>
    <message>
        <location line="+8"/>
        <location line="+22"/>
        <source>Large file</source>
        <translation>大きなファイル</translation>
    </message>
    <message>
        <location line="-21"/>
        <source>&quot;%1&quot; is %2 GB, larger than your %3 GB memory limit.

Notepatra can open it, but loading needs roughly that much free RAM and may be slow or fail on a low-memory system. You can raise the limit in Preferences → Editing → Large files.

Open it anyway?</source>
        <translation>「%1」は %2 GB で、メモリ上限の %3 GB を超えています。

Notepatra で開くことはできますが、読み込みにはほぼ同じ量の空き RAM が必要で、メモリの少ないシステムでは遅くなったり失敗したりする可能性があります。上限は [環境設定] → [編集] → [大きなファイル] で引き上げられます。

それでも開きますか?</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>&quot;%1&quot;: %2</source>
        <translation>「%1」: %2</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Error</source>
        <translation>エラー</translation>
    </message>
    <message>
        <location line="+669"/>
        <source>Unknown encoding</source>
        <translation>不明なエンコード</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not find a codec for %1. Falling back to UTF-8.</source>
        <translation>%1 のコーデックが見つかりませんでした。UTF-8 を使用します。</translation>
    </message>
    <message>
        <location line="+198"/>
        <source>Pixel rulers</source>
        <translation>ピクセルルーラー</translation>
    </message>
    <message>
        <location line="+614"/>
        <source>&amp;Undo</source>
        <translation>元に戻す(&amp;U)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&amp;Redo</source>
        <translation>やり直し(&amp;R)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Cu&amp;t</source>
        <translation>切り取り(&amp;T)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&amp;Copy</source>
        <translation>コピー(&amp;C)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&amp;Paste</source>
        <translation>貼り付け(&amp;P)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Emoji &amp;&amp; &amp;Symbols...</source>
        <translation>絵文字 &amp;&amp; 記号(&amp;S)...</translation>
    </message>
    <message>
        <source>&amp;Emoji &amp;&amp; Symbols...</source>
        <translation type="vanished">絵文字 &amp;&amp; 記号(&amp;S)...</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Select &amp;All</source>
        <translation>すべて選択(&amp;A)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Toggle &amp;Line Comment  (no syntax for %1)</source>
        <translation>行コメントの切り替え(&amp;L)  (%1 には該当する構文がありません)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle &amp;Line Comment  (%1)</source>
        <translation>行コメントの切り替え(&amp;L)  (%1)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Toggle &amp;Block Comment  (no syntax for %1)</source>
        <translation>ブロックコメントの切り替え(&amp;B)  (%1 には該当する構文がありません)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle &amp;Block Comment  (%1 %2)</source>
        <translation>ブロックコメントの切り替え(&amp;B)  (%1 %2)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Comm&amp;ent Line</source>
        <translation>行をコメント化(&amp;E)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>U&amp;ncomment Line</source>
        <translation>行のコメントを解除(&amp;N)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Uncomment Bl&amp;ock</source>
        <translation>ブロックのコメントを解除(&amp;O)</translation>
    </message>
    <message>
        <source>&amp;Comment Line</source>
        <translation type="vanished">行をコメント化(&amp;K)</translation>
    </message>
    <message>
        <source>&amp;Uncomment Line</source>
        <translation type="vanished">行のコメントを解除(&amp;N)</translation>
    </message>
    <message>
        <location line="-4"/>
        <source>Co&amp;mment Block</source>
        <translation>ブロックをコメント化(&amp;M)</translation>
    </message>
    <message>
        <source>Un&amp;comment Block</source>
        <translation type="vanished">ブロックのコメントを解除(&amp;E)</translation>
    </message>
    <message>
        <location line="-1574"/>
        <source>Opening &quot;%1&quot; takes about %2 of memory, and %3 is free right now. The system may slow down or close other programs.

Open it anyway?</source>
        <translation>「%1」を開くには約 %2 のメモリが必要ですが、現在の空きは %3 です。システムが遅くなったり、ほかのプログラムが終了されたりすることがあります。

それでも開きますか?</translation>
    </message>
    <message>
        <location line="+505"/>
        <source>Format JSON</source>
        <translation>JSON を整形</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Pretty-print the JSON into short, editable lines. The file changes only when you save.</source>
        <translation>JSON を短い編集可能な行に整形します。ファイルは保存したときにだけ変更されます。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Edit anyway</source>
        <translation>それでも編集</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show the long lines whole and allow editing. The editor may stop responding for a long time.</source>
        <translation>長い行を切らずに表示し、編集できるようにします。エディターが長時間応答しなくなることがあります。</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Formatting the JSON...</source>
        <translation>JSON を整形しています...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The JSON was not formatted: %1</source>
        <translation>JSON は整形されませんでした: %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>This file has a %1 line. Editing it would be very slow, so it is shown read-only, cut into short lines.</source>
        <translation>このファイルには %1 の行があります。編集すると非常に遅くなるため、読み取り専用で短い行に区切って表示しています。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The cuts are only on screen: saving and copying keep the file&apos;s own text. Search does not find text that runs across a cut.</source>
        <translation>区切りは画面上だけのものです。保存やコピーではファイル本来のテキストが使われます。区切りをまたぐテキストは検索で見つかりません。</translation>
    </message>
</context>
<context>
    <name>EmojiPicker</name>
    <message>
        <location filename="../src/emoji_picker.cpp" line="+320"/>
        <source>Recent</source>
        <translation>最近使用</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Smileys</source>
        <translation>スマイリー</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>People</source>
        <translation>人々</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Animals &amp; Nature</source>
        <translation>動物と自然</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Food &amp; Drink</source>
        <translation>食べ物と飲み物</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Travel &amp; Places</source>
        <translation>旅行と場所</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Activities</source>
        <translation>アクティビティ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Objects</source>
        <translation>物</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Symbols</source>
        <translation>記号</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Flags</source>
        <translation>旗</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+20"/>
        <source>Characters</source>
        <translation>文字</translation>
    </message>
    <message>
        <location line="-15"/>
        <source>Punctuation</source>
        <translation>句読点</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Spaces and joiners</source>
        <translation>スペースと結合子</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Arrows</source>
        <translation>矢印</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Math</source>
        <translation>数学</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Currency</source>
        <translation>通貨</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Devanagari</source>
        <translation>デーヴァナーガリー</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Box drawing</source>
        <translation>罫線</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Shapes and marks</source>
        <translation>図形とマーク</translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+1"/>
        <source>Search emoji and symbols</source>
        <translation>絵文字と記号を検索</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Categories</source>
        <translation>カテゴリ</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>No skin tone</source>
        <translation>肌の色なし</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Light skin tone</source>
        <translation>薄い肌色</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Medium-light skin tone</source>
        <translation>やや薄い肌色</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Medium skin tone</source>
        <translation>中間の肌色</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Medium-dark skin tone</source>
        <translation>やや濃い肌色</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Dark skin tone</source>
        <translation>濃い肌色</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Enter or click: insert. Shift+Enter or Shift+click: insert and stay open. Ctrl+PgDn / Ctrl+PgUp: next or previous category.</source>
        <translation>Enter またはクリック: 挿入。Shift+Enter または Shift+click: 挿入して開いたままにする。Ctrl+PgDn / Ctrl+PgUp: 次または前のカテゴリ。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Install a colour emoji font to see these in colour.</source>
        <translation>カラーで表示するには、カラー絵文字フォントをインストールしてください。</translation>
    </message>
    <message>
        <location line="+178"/>
        <source>No matches</source>
        <translation>一致する項目はありません</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Nothing inserted yet</source>
        <translation>まだ何も挿入していません</translation>
    </message>
    <message>
        <location line="+31"/>
        <source>The editor this was opened for is closed.</source>
        <translation>挿入先のエディターは閉じられています。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>The document is read-only.</source>
        <translation>ドキュメントは読み取り専用です。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>This field is read-only.</source>
        <translation>このフィールドは読み取り専用です。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>This does not fit in the field.</source>
        <translation>フィールドに収まりません。</translation>
    </message>
</context>
<context>
    <name>FileExplorer</name>
    <message>
        <location filename="../src/fileexplorer.cpp" line="+197"/>
        <source>Hide &quot;%1&quot;</source>
        <translation>「%1」を非表示</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Show hidden (%1)</source>
        <translation>非表示にした項目を表示 (%1)</translation>
    </message>
</context>
<context>
    <name>FindReplaceDialog</name>
    <message>
        <location filename="../src/findreplace.cpp" line="+271"/>
        <source>Find / Replace</source>
        <translation>検索 / 置換</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>Find</source>
        <translation>検索</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Replace</source>
        <translation>置換</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find in Files</source>
        <translation>ファイル内検索</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Mark</source>
        <translation>マーク</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Go to</source>
        <translation>移動</translation>
    </message>
    <message>
        <location line="+33"/>
        <location line="+108"/>
        <location line="+98"/>
        <location line="+68"/>
        <source>Find what:</source>
        <translation>検索する文字列:</translation>
    </message>
    <message>
        <location line="-260"/>
        <location line="+113"/>
        <source>Match &amp;case</source>
        <translation>大文字と小文字を区別する(&amp;C)</translation>
    </message>
    <message>
        <location line="-112"/>
        <location line="+113"/>
        <source>Match &amp;whole word only</source>
        <translation>単語単位で探す(&amp;W)</translation>
    </message>
    <message>
        <location line="-112"/>
        <location line="+113"/>
        <source>Wra&amp;p around</source>
        <translation>折り返して検索する(&amp;P)</translation>
    </message>
    <message>
        <location line="-105"/>
        <location line="+113"/>
        <source>Search Mode</source>
        <translation>検索モード</translation>
    </message>
    <message>
        <source>&amp;Normal</source>
        <translation type="vanished">標準(&amp;M)</translation>
    </message>
    <message>
        <location line="-109"/>
        <source>E&amp;xtended (\n, \r, \t, \0, \x...)</source>
        <translation>拡張(&amp;X) (\n, \r, \t, \0, \x...)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Regular &amp;expression</source>
        <translation>正規表現(&amp;E)</translation>
    </message>
    <message>
        <source>. matches &amp;newline</source>
        <translation type="vanished">. を改行にも一致させる(&amp;I)</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Direction</source>
        <translation>方向</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&amp;Up</source>
        <translation>上へ(&amp;U)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Down</source>
        <translation>下へ(&amp;D)</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>In se&amp;lection</source>
        <translation>選択範囲内(&amp;L)</translation>
    </message>
    <message>
        <location line="+14"/>
        <location line="+88"/>
        <source>Find &amp;Next</source>
        <translation>次を検索(&amp;N)</translation>
    </message>
    <message>
        <location line="-87"/>
        <source>Find Pre&amp;vious</source>
        <translation>前を検索(&amp;V)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Coun&amp;t</source>
        <translation>カウント(&amp;T)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find All in Current</source>
        <translation>現在のドキュメントですべて検索</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find All in All &amp;Opened</source>
        <translation>開いているすべてのドキュメントですべて検索(&amp;O)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+87"/>
        <location line="+92"/>
        <location line="+47"/>
        <location line="+47"/>
        <source>Close</source>
        <translation>閉じる</translation>
    </message>
    <message>
        <location line="-230"/>
        <source>Replace with:</source>
        <translation>置換後の文字列:</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Normal</source>
        <translation>標準</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Extended</source>
        <translation>拡張</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+94"/>
        <location line="+48"/>
        <source>Regex</source>
        <translation>正規表現</translation>
    </message>
    <message>
        <location line="-136"/>
        <source>In selection</source>
        <translation>選択範囲内</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>&amp;Replace</source>
        <translation>置換(&amp;R)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Replace &amp;All</source>
        <translation>すべて置換(&amp;A)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Replace All in All &amp;Opened</source>
        <translation>開いているすべてのドキュメントですべて置換(&amp;O)</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>Directory:</source>
        <translation>ディレクトリ:</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Filters:</source>
        <translation>フィルター:</translation>
    </message>
    <message>
        <location line="+10"/>
        <location line="+48"/>
        <source>Match case</source>
        <translation>大文字と小文字を区別</translation>
    </message>
    <message>
        <location line="-47"/>
        <location line="+48"/>
        <source>Whole word</source>
        <translation>単語単位</translation>
    </message>
    <message>
        <location line="-46"/>
        <source>In all sub-folders</source>
        <translation>すべてのサブフォルダー</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Hidden folders</source>
        <translation>隠しフォルダー</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Find All</source>
        <translation>すべて検索</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Select Directory</source>
        <translation>ディレクトリを選択</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Purge for each search</source>
        <translation>検索のたびに消去</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Mark All</source>
        <translation>すべてマーク</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Clear All Marks</source>
        <translation>すべてのマークを消去</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>All marks cleared</source>
        <translation>すべてのマークを消去しました</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Line</source>
        <translation>行</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Offset</source>
        <translation>オフセット</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Enter line number or byte offset...</source>
        <translation>行番号またはバイトオフセットを入力...</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Go</source>
        <translation>移動</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Enter a whole number of 1 or more</source>
        <translation>1 以上の整数を入力してください</translation>
    </message>
    <message>
        <location line="+62"/>
        <location line="+194"/>
        <source>No editor tab active</source>
        <translation>アクティブなエディタータブがありません</translation>
    </message>
    <message>
        <location line="-189"/>
        <source>Type something to find</source>
        <translation>検索する文字列を入力してください</translation>
    </message>
    <message>
        <location line="+31"/>
        <source>Found: &quot;%1&quot;</source>
        <translation>見つかりました: 「%1」</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Reached end of document — &quot;%1&quot; not found further</source>
        <translation>ドキュメントの末尾に達しました — これ以降に「%1」は見つかりません</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reached start of document — &quot;%1&quot; not found further</source>
        <translation>ドキュメントの先頭に達しました — これより前に「%1」は見つかりません</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Reached end of document — press Find Next again to wrap to top</source>
        <translation>ドキュメントの末尾に達しました — もう一度 [次を検索] を押すと先頭に戻ります</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reached start of document — press Find Previous again to wrap to bottom</source>
        <translation>ドキュメントの先頭に達しました — もう一度 [前を検索] を押すと末尾に戻ります</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Search wrapped — resumed from top: &quot;%1&quot;</source>
        <translation>折り返して先頭から検索を再開しました: 「%1」</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Search wrapped — resumed from bottom: &quot;%1&quot;</source>
        <translation>折り返して末尾から検索を再開しました: 「%1」</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Not found anywhere: &quot;%1&quot;</source>
        <translation>どこにも見つかりません: 「%1」</translation>
    </message>
    <message numerus="yes">
        <location line="+456"/>
        <source>Marked first %1 of %n occurrence(s) — capped for performance on large files</source>
        <translation>
            <numerusform>%n 件中、最初の %1 件をマークしました — 大きなファイルでのパフォーマンスのため上限を設けています</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+4"/>
        <source>Marked %n occurrence(s)</source>
        <translation>
            <numerusform>%n 件をマークしました</numerusform>
        </translation>
    </message>
    <message>
        <source>Count: %1 match(es) for &quot;%2&quot;</source>
        <translation type="vanished">カウント: 「%2」の一致は %1 件</translation>
    </message>
    <message>
        <location line="-418"/>
        <source>Untitled</source>
        <translation>無題</translation>
    </message>
    <message numerus="yes">
        <location line="+21"/>
        <source>Find All in Current Document: %n hit(s)</source>
        <translation>
            <numerusform>現在のドキュメントですべて検索: %n 件ヒット</numerusform>
        </translation>
    </message>
    <message>
        <location line="+46"/>
        <source>Find All in All Opened: %1 in %2</source>
        <comment>%1 = N hit(s), %2 = M file(s)</comment>
        <translation>開いているすべてのドキュメントですべて検索: %2で %1</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <location line="+290"/>
        <source>%n hit(s)</source>
        <translation>
            <numerusform>%n 件ヒット</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="-289"/>
        <location line="+195"/>
        <location line="+95"/>
        <source>%n file(s)</source>
        <translation>
            <numerusform>%n 個のファイル</numerusform>
        </translation>
    </message>
    <message>
        <location line="-97"/>
        <source>Replace All in Opened: %1 across %2</source>
        <comment>%1 = N occurrence(s), %2 = M file(s)</comment>
        <translation>開いているドキュメントですべて置換: %2で %1</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n occurrence(s)</source>
        <translation>
            <numerusform>%n 件</numerusform>
        </translation>
    </message>
    <message>
        <location line="+94"/>
        <source>Find in Files: %1 in %2</source>
        <comment>%1 = N hit(s), %2 = M file(s)</comment>
        <translation>ファイル内検索: %2で %1</translation>
    </message>
    <message>
        <location line="-205"/>
        <location line="+31"/>
        <source>Replaced 1 occurrence — next match selected</source>
        <translation>1 件置換しました — 次の一致箇所を選択しました</translation>
    </message>
    <message>
        <location line="-704"/>
        <source>No&amp;rmal</source>
        <translation>標準(&amp;R)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>. matches newl&amp;ine</source>
        <translation>. を改行にも一致させる(&amp;I)</translation>
    </message>
    <message numerus="yes">
        <location line="+489"/>
        <source>Count: %n match(es) for &quot;%1&quot;</source>
        <translation>
            <numerusform>カウント: 「%1」の一致は %n 件</numerusform>
        </translation>
    </message>
    <message>
        <location line="+161"/>
        <source>This match depends on the text around it and cannot be replaced on its own; use Replace All</source>
        <translation>この一致は前後のテキストに依存するため、単独では置換できません。[すべて置換] を使ってください</translation>
    </message>
    <message>
        <location line="+18"/>
        <location line="+31"/>
        <source>Replaced 1 occurrence — no further matches</source>
        <translation>1 件置換しました — これ以上一致する箇所はありません</translation>
    </message>
    <message>
        <location line="-29"/>
        <location line="+31"/>
        <source>Next match selected — press Replace again to replace it</source>
        <translation>次の一致箇所を選択しました — もう一度 [置換] を押すと置換します</translation>
    </message>
    <message>
        <location line="-29"/>
        <location line="+31"/>
        <source>Not found: &quot;%1&quot;</source>
        <translation>見つかりません: 「%1」</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Replace All: 0 occurrences replaced</source>
        <translation>すべて置換: 0 件置換しました</translation>
    </message>
    <message numerus="yes">
        <location line="+10"/>
        <source>Replace All: %n occurrence(s) replaced</source>
        <translation>
            <numerusform>すべて置換: %n 件置換しました</numerusform>
        </translation>
    </message>
    <message>
        <location line="+131"/>
        <source>Find in Files: 0 hits for &quot;%1&quot;</source>
        <translation>ファイル内検索: 「%1」は 0 件ヒット</translation>
    </message>
    <message>
        <source>Marked first %1 of %2 occurrence(s) — capped for performance on large files</source>
        <translation type="vanished">%2 件中、最初の %1 件をマークしました — 大きなファイルでのパフォーマンスのため上限を設けています</translation>
    </message>
    <message>
        <source>Marked %1 occurrence(s)</source>
        <translation type="vanished">%1 件をマークしました</translation>
    </message>
</context>
<context>
    <name>FontPackDialog</name>
    <message>
        <location filename="../src/fontpack_dialog.cpp" line="+23"/>
        <source>Code · Monospace</source>
        <translation>コード · 等幅</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>UI · Sans-serif</source>
        <translation>UI · サンセリフ</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Serif · Prose</source>
        <translation>セリフ · 本文</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Display · Distinctive</source>
        <translation>ディスプレイ · 個性的</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Regular</source>
        <translation>標準</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Bold</source>
        <translation>太字</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Italic</source>
        <translation>斜体</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Manage Fonts</source>
        <translation>フォントの管理</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;b&gt;Notepatra Font Pack&lt;/b&gt; — install premium open-source fonts on demand. Files are downloaded to &lt;code&gt;%1&lt;/code&gt; and registered with Qt immediately (no restart needed). All fonts are SIL OFL 1.1, Apache 2.0, or MIT — redistributable and royalty-free.</source>
        <translation>&lt;b&gt;Notepatra フォントパック&lt;/b&gt; — 高品質なオープンソースフォントを必要に応じてインストールします。ファイルは &lt;code&gt;%1&lt;/code&gt; にダウンロードされ、すぐに Qt に登録されます (再起動は不要です)。すべてのフォントは SIL OFL 1.1、Apache 2.0、または MIT ライセンスで、再配布可能かつロイヤリティフリーです。</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Font</source>
        <translation>フォント</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Variant</source>
        <translation>バリエーション</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Size</source>
        <translation>サイズ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>License</source>
        <translation>ライセンス</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Origin</source>
        <translation>提供元</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Status</source>
        <translation>状態</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Select all</source>
        <translation>すべて選択</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Select none</source>
        <translation>選択を解除</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Remove selected</source>
        <translation>選択項目を削除</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Install selected</source>
        <translation>選択項目をインストール</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Close</source>
        <translation>閉じる</translation>
    </message>
    <message>
        <location line="+58"/>
        <source>Installed</source>
        <translation>インストール済み</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Not installed</source>
        <translation>未インストール</translation>
    </message>
    <message>
        <location line="+44"/>
        <location line="+26"/>
        <source>No fonts selected</source>
        <translation>フォントが選択されていません</translation>
    </message>
    <message>
        <location line="-25"/>
        <source>Tick the fonts you want to install, then click Install.</source>
        <translation>インストールするフォントにチェックを付けてから、[インストール] をクリックしてください。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Selected fonts are already installed.</source>
        <translation>選択したフォントはすでにインストールされています。</translation>
    </message>
    <message numerus="yes">
        <location line="+10"/>
        <source>Downloading %n font(s)…</source>
        <translation>
            <numerusform>%n 個のフォントをダウンロードしています…</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+19"/>
        <source>Removed %n font(s). Currently-rendered text keeps the previous family until you restart Notepatra.</source>
        <translation>
            <numerusform>%n 個のフォントを削除しました。現在表示中のテキストは、Notepatra を再起動するまで以前のフォントのままです。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+33"/>
        <source>Done — installed %n font(s).</source>
        <translation>
            <numerusform>完了 — %n 個のフォントをインストールしました。</numerusform>
        </translation>
    </message>
    <message>
        <source>Downloading %1 font(s)…</source>
        <translation type="vanished">%1 個のフォントをダウンロードしています…</translation>
    </message>
    <message>
        <location line="-44"/>
        <source>Tick the fonts you want to remove, then click Remove.</source>
        <translation>削除するフォントにチェックを付けてから、[削除] をクリックしてください。</translation>
    </message>
    <message>
        <source>Removed %1 font(s). Currently-rendered text keeps the previous family until you restart Notepatra.</source>
        <translation type="vanished">%1 個のフォントを削除しました。現在表示中のテキストは、Notepatra を再起動するまで以前のフォントのままです。</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Downloading %1 %2 — %3 / %4</source>
        <translation>%1 %2 をダウンロードしています — %3 / %4</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Failed: %1 %2 — %3</source>
        <translation>失敗: %1 %2 — %3</translation>
    </message>
    <message>
        <source>Done — installed %1 font(s).</source>
        <translation type="vanished">完了 — %1 個のフォントをインストールしました。</translation>
    </message>
</context>
<context>
    <name>FormatterPanel</name>
    <message>
        <location filename="../src/fmtpanel.cpp" line="+149"/>
        <source>Show Diff</source>
        <translation>差分を表示</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Open a side-by-side compare of the last action&apos;s input vs output</source>
        <translation>最後のアクションの入力と出力を左右に並べて比較</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>No transformation recorded yet — click Format / Fix / AI Fix first</source>
        <translation>変換の記録がまだありません — 先に [整形] / [修正] / [AI修正] をクリックしてください</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Diff: %1</source>
        <translation>差分: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copy Output</source>
        <translation>出力をコピー</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Nothing to copy — panel is empty</source>
        <translation>コピーするものがありません — パネルが空です</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copied %1 chars to clipboard</source>
        <translation>%1 文字をクリップボードにコピーしました</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Paste content into the panel below, then click a button above</source>
        <translation>下のパネルに内容を貼り付けてから、上のボタンをクリックしてください</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>Session log</source>
        <translation>セッションログ</translation>
    </message>
    <message>
        <location line="+126"/>
        <source>Loaded %1 chars, %2 lines — click a button to transform</source>
        <translation>%1 文字、%2 行を読み込みました — ボタンをクリックして変換してください</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Empty input — paste content into the panel below first</source>
        <translation>入力が空です — 先に下のパネルに内容を貼り付けてください</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Running %1 on %2 chars...</source>
        <extracomment>%1 is the action (button) name, %2 a character count.</extracomment>
        <translation>%2 文字に %1 を実行しています...</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Failed: %1 — %2</source>
        <translation>失敗: %1 — %2</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Failed: %1 (unknown error)</source>
        <translation>失敗: %1 (不明なエラー)</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Not changed: %1 — %2</source>
        <translation>変更なし: %1 — %2</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>not changed: %1</source>
        <translation>変更なし: %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Failed: %1 returned empty output</source>
        <translation>失敗: %1 が空の出力を返しました</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Done: %1 — %2</source>
        <translation>完了: %1 — %2</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Done: %1 — %2 chars, %3 lines (%4). Click Show Diff to see changes.</source>
        <extracomment>%1 action name, %2 chars, %3 lines, %4 a short list of changes.</extracomment>
        <translation>完了: %1 — %2 文字、%3 行 (%4)。変更を確認するには [差分を表示] をクリックしてください。</translation>
    </message>
    <message numerus="yes">
        <location line="+32"/>
        <source>%n comma(s)</source>
        <extracomment>Change summary; a + or − sign is put directly before it.</extracomment>
        <translation>
            <numerusform>%n 個のカンマ</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>%n brace(s)</source>
        <extracomment>Change summary; a + or − sign is put directly before it.</extracomment>
        <translation>
            <numerusform>%n 個の波かっこ</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>%n bracket(s)</source>
        <extracomment>Change summary; a + or − sign is put directly before it.</extracomment>
        <translation>
            <numerusform>%n 個の角かっこ</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n quote(s)</source>
        <extracomment>Change summary; a + or − sign is put directly before it.</extracomment>
        <translation>
            <numerusform>%n 個の引用符</numerusform>
        </translation>
    </message>
    <message>
        <location line="+4"/>
        <source>−%1 single→double</source>
        <extracomment>%1 is a count of single quotes turned into double quotes.</extracomment>
        <translation>−%1 一重→二重引用符</translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>+%n single quote(s)</source>
        <translation>
            <numerusform>+%n 個の一重引用符</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>%n colon(s)</source>
        <extracomment>Change summary; a + or − sign is put directly before it.</extracomment>
        <translation>
            <numerusform>%n 個のコロン</numerusform>
        </translation>
    </message>
    <message>
        <location line="+6"/>
        <source>%1%2 lines</source>
        <extracomment>%1 is + or −, %2 a count of lines.</extracomment>
        <translation>%1%2 行</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>no structural changes</source>
        <translation>構造の変更なし</translation>
    </message>
    <message>
        <location line="+82"/>
        <source>[%1] %2: %3 → %4 chars (%5)</source>
        <extracomment>Session-log entry: [time] action: before → after chars (delta).</extracomment>
        <translation>[%1] %2: %3 → %4 文字 (%5)</translation>
    </message>
</context>
<context>
    <name>FormatterTools</name>
    <message>
        <location filename="../src/formatter_tools.cpp" line="+60"/>
        <source>no mis-nested or stray tags found; re-indented with 2 spaces (whitespace only)</source>
        <translation>入れ子の誤りや余分なタグは見つかりませんでした。スペース 2 個で再インデントしました (空白のみ)</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Format (2 spaces)</source>
        <translation>整形 (スペース 2 個)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Format (4 spaces)</source>
        <translation>整形 (スペース 4 個)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+16"/>
        <source>Minify</source>
        <translation>圧縮</translation>
    </message>
    <message>
        <location line="-15"/>
        <source>Check + Format</source>
        <translation>チェック + 整形</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Format</source>
        <translation>整形</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Fix + Format</source>
        <translation>修正 + 整形</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Check</source>
        <translation>チェック</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Auto-Fix</source>
        <translation>自動修正</translation>
    </message>
</context>
<context>
    <name>FunctionList</name>
    <message>
        <location filename="../src/functionlist.cpp" line="+15"/>
        <source>  Function List</source>
        <translation>  関数リスト</translation>
    </message>
    <message>
        <location line="+60"/>
        <source>Classes</source>
        <translation>クラス</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Functions</source>
        <translation>関数</translation>
    </message>
</context>
<context>
    <name>GitConfirmDialog</name>
    <message>
        <location filename="../src/gittool_dialogs.cpp" line="+718"/>
        <source>Cancel</source>
        <translation>キャンセル</translation>
    </message>
    <message>
        <location line="-15"/>
        <source>delete</source>
        <translation>削除</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Type %1 to go ahead:</source>
        <translation>続行するには %1 と入力してください:</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Type %1 to go ahead</source>
        <translation>続行するには %1 と入力してください</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>This cannot be taken back with one click, so it asks for a word first.</source>
        <translation>この操作はワンクリックでは元に戻せないため、先に確認の言葉を入力する必要があります。</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Type %1 above first.</source>
        <translation>先に上の欄に %1 と入力してください。</translation>
    </message>
</context>
<context>
    <name>GitConnectDialog</name>
    <message>
        <location line="+670"/>
        <source>Clone a repository</source>
        <translation>リポジトリをクローン</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Connect to a server</source>
        <translation>サーバーに接続</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Copies a repository from a server, or from another folder, onto this computer with its whole history. Paste the address from the host&apos;s Code or Clone button.</source>
        <translation>サーバーまたは別のフォルダーから、リポジトリを履歴ごとこのコンピューターにコピーします。ホストの [Code] または [Clone] ボタンで表示されるアドレスを貼り付けてください。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>A remote is the copy of this repository on a server (GitHub, GitLab, your company&apos;s server). Paste the address from the host&apos;s Code or Clone button.</source>
        <translation>リモートとは、サーバー (GitHub、GitLab、社内のサーバーなど) 上にあるこのリポジトリのコピーです。ホストの [Code] または [Clone] ボタンで表示されるアドレスを貼り付けてください。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>A short name for this server. &quot;origin&quot; is the usual name for the main one.</source>
        <translation>このサーバーの短い名前です。メインのサーバーには通常「origin」を使います。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Name:</source>
        <translation>名前:</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Repository address</source>
        <translation>リポジトリのアドレス</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Address:</source>
        <translation>アドレス:</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Sign in with:</source>
        <translation>サインイン方法:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>HTTPS (user name + token)</source>
        <translation>HTTPS (ユーザー名 + トークン)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Works everywhere. Git asks for your password or access token the first time.</source>
        <translation>どこでも使えます。初回に Git がパスワードまたはアクセストークンを尋ねます。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>SSH (key)</source>
        <translation>SSH (キー)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Uses a key on this computer; no password to type once the key is added to your account.</source>
        <translation>このコンピューター上のキーを使います。キーをアカウントに追加すれば、パスワードを入力する必要はありません。</translation>
    </message>
    <message>
        <location line="+15"/>
        <location line="+299"/>
        <source>optional</source>
        <translation>省略可</translation>
    </message>
    <message>
        <location line="-298"/>
        <source>Your account user name, or leave blank when using a personal access token (GitLab uses oauth2, GitHub uses x-access-token).</source>
        <translation>アカウントのユーザー名。個人用アクセストークンを使う場合は空欄でも可（GitLab は oauth2、GitHub は x-access-token）。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>User name:</source>
        <translation>ユーザー名:</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Access token</source>
        <translation>アクセストークン</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>optional (access token)</source>
        <translation>任意（アクセストークン）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Personal access token for private GitLab, GitHub or other HTTPS repositories. Never written to the remote URL or git config.</source>
        <translation>プライベートな GitLab、GitHub などの HTTPS リポジトリ用アクセストークン。リモート URL や git 設定には一切書き込まれません。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Show</source>
        <translation>表示</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show the access token as you type it.</source>
        <translation>入力中のアクセストークンを表示します。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Access token:</source>
        <translation>アクセストークン:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remember me on this computer</source>
        <translation>このコンピューターで情報を記憶する</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Saves your sign-in to your system&apos;s git credential manager after it succeeds. Notepatra never stores tokens on disk itself.</source>
        <translation>サインイン成功後にシステムの git 資格情報マネージャーへ保存します。Notepatra 自身がトークンをディスクに保存することはありません。</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Paste a personal access token above for private repositories, or leave it blank and Notepatra will ask when needed. Tokens are kept in memory only unless Remember me is ticked.</source>
        <translation>プライベートリポジトリには上にアクセストークンを貼り付けるか、空欄のままにしておくと必要時に Notepatra が尋ねます。「記憶する」にチェックしない限りメモリ内のみに保持されます。</translation>
    </message>
    <message>
        <source>Turns on your system&apos;s git credential manager, which keeps the password or token after the first use. Notepatra never stores it.</source>
        <translation type="vanished">システムの git 資格情報マネージャーをオンにします。初回の使用後は、資格情報マネージャーがパスワードまたはトークンを保持します。Notepatra が保存することはありません。</translation>
    </message>
    <message>
        <source>Most hosts want an access token instead of your password. Git asks for it the first time you fetch or push; Notepatra never sees or stores it.</source>
        <translation type="vanished">ほとんどのホストでは、パスワードの代わりにアクセストークンが必要です。初めてフェッチまたはプッシュするときに Git が尋ねます。Notepatra がそれを見たり保存したりすることはありません。</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Create a key with Key Gen</source>
        <translation>パスワード生成ツールでキーを作成</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Opens Notepatra&apos;s Key Gen on its SSH key page.</source>
        <translation>Notepatra のパスワード生成ツールを SSH キーのページで開きます。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy public key</source>
        <translation>公開鍵をコピー</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copies the public half of the key, to paste into your host&apos;s settings.</source>
        <translation>キーの公開部分をコピーします。ホストの設定に貼り付けてください。</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Public key copied. Paste it into your host&apos;s SSH key settings.</source>
        <translation>公開鍵をコピーしました。ホストの SSH キー設定に貼り付けてください。</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Save in:</source>
        <translation>保存先:</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Browse...</source>
        <translation>参照...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Choose the folder to clone into.</source>
        <translation>クローン先のフォルダーを選択します。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Clone into</source>
        <translation>クローン先</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Test connection</source>
        <translation>接続をテスト</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Checks that the address works and that you can sign in, without changing anything.</source>
        <translation>何も変更せずに、アドレスが有効でサインインできるかを確認します。</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+189"/>
        <source>Cancel</source>
        <translation>キャンセル</translation>
    </message>
    <message>
        <location line="-187"/>
        <location line="+189"/>
        <source>Close without changing anything.</source>
        <translation>何も変更せずに閉じます。</translation>
    </message>
    <message>
        <location line="-188"/>
        <source>Clone</source>
        <translation>クローン</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Connect</source>
        <translation>接続</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copies the repository and opens the folder.</source>
        <translation>リポジトリをコピーしてフォルダーを開きます。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Adds the server as a remote of this repository.</source>
        <translation>サーバーをこのリポジトリのリモートとして追加します。</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Paste the repository&apos;s address first.</source>
        <translation>先にリポジトリのアドレスを貼り付けてください。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Give the remote a name, for example origin.</source>
        <translation>リモートに名前を付けてください (例: origin)。</translation>
    </message>
    <message>
        <location line="+117"/>
        <source>Paste an https:// or git@ address.</source>
        <translation>https:// または git@ で始まるアドレスを貼り付けてください。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>A repository in a folder on this computer: no sign-in needed.</source>
        <translation>このコンピューター上のフォルダーにあるリポジトリです。サインインは不要です。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Host: %1 · Protocol: %2</source>
        <translation>ホスト: %1 · プロトコル: %2</translation>
    </message>
    <message>
        <source>No SSH key found in %1. Create one with Key Gen, then add its public half to your account.</source>
        <translation type="vanished">%1 に SSH キーが見つかりません。パスワード生成ツールで作成してから、その公開部分をアカウントに追加してください。</translation>
    </message>
    <message>
        <source>Key in use: %1</source>
        <translation type="vanished">使用中のキー: %1</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Open %1&apos;s Add SSH key page</source>
        <translation>%1 の SSH キー追加ページを開く</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Open %1&apos;s Access Tokens page</source>
        <translation>%1 のアクセストークンページを開く</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>optional (%1)</source>
        <translation>任意（%1）</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Stop</source>
        <translation>停止</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Stop the check or the download now.</source>
        <translation>確認またはダウンロードを今すぐ停止します。</translation>
    </message>
</context>
<context>
    <name>GitDialogs</name>
    <message>
        <source>Cancel</source>
        <translation type="obsolete">キャンセル</translation>
    </message>
    <message>
        <location line="-1138"/>
        <source>Close this without changing anything.</source>
        <translation>何も変更せずに閉じます。</translation>
    </message>
</context>
<context>
    <name>GitEngine</name>
    <message>
        <location filename="../src/git_engine.cpp" line="+155"/>
        <source>The address has a password in it, and Notepatra keeps no copy of passwords, so this can&apos;t be undone here. Change the address in the server settings if you need to.</source>
        <translation>アドレスにパスワードが含まれており、Notepatra はパスワードの控えを保持しないため、ここでは元に戻せません。必要に応じて、サーバーの設定でアドレスを変更してください。</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Another git program is working in this repository right now (it holds a lock file). Wait for it to finish, then try again. If no git program is running, the lock was left behind by a crash: delete %1, then try again.</source>
        <translation>別の git プログラムが現在このリポジトリで作業中です (ロックファイルを保持しています)。完了するまで待ってから、もう一度お試しください。git プログラムが何も実行されていない場合、ロックはクラッシュによって残されたものです。%1 を削除してから、もう一度お試しください。</translation>
    </message>
    <message>
        <location line="+44"/>
        <source>the .lock file git names</source>
        <translation>git が示す .lock ファイル</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>ssh won&apos;t use the key %1: other people on this computer can read the file. Choose the key under SSH key and press Make it private (or run chmod 600 on it), then try again.</source>
        <translation>ssh はキー %1 を使用しません: このコンピューターのほかのユーザーがファイルを読み取れるためです。[SSH キー] でそのキーを選んで [非公開にする] を押して (または chmod 600 を実行して) から、もう一度お試しください。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>The passphrase for your SSH key wasn&apos;t given, so the server couldn&apos;t sign you in. Try again and type the key&apos;s passphrase.</source>
        <translation>SSH キーのパスフレーズが入力されなかったため、サーバーにサインインできませんでした。もう一度実行して、キーのパスフレーズを入力してください。</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>The server&apos;s SSH key isn&apos;t trusted on this computer yet. Connect once from the terminal (ssh -T) to accept it, then try again.</source>
        <translation>サーバーの SSH キーは、このコンピューターではまだ信頼されていません。ターミナルから一度接続して (ssh -T) キーを受け入れてから、もう一度お試しください。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The server didn&apos;t accept your SSH key. Add the key&apos;s public half to your account on the server (Copy public key), or choose the key that is there, then try again.</source>
        <translation>サーバーが SSH キーを受け入れませんでした。キーの公開部分をサーバー上のアカウントに追加する ([公開鍵をコピー]) か、サーバーに登録済みのキーを選んでから、もう一度お試しください。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The server needs you to sign in. Set up an SSH key, or turn on &quot;Remember me&quot; so git&apos;s credential manager can ask you once, then try again.</source>
        <translation>サーバーへのサインインが必要です。SSH キーを設定するか、git の資格情報マネージャーが一度だけ尋ねられるよう「このコンピューターで情報を記憶する」をオンにしてから、もう一度お試しください。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Couldn&apos;t reach the server. Check the address and your connection, then try again.</source>
        <translation>サーバーに接続できませんでした。アドレスとネットワーク接続を確認してから、もう一度お試しください。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Git couldn&apos;t find that repository, branch or file. Check the name or address.</source>
        <translation>Git がそのリポジトリ、ブランチ、またはファイルを見つけられませんでした。名前またはアドレスを確認してください。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Some files have conflicts. Pick a side for each file (or edit it), mark it resolved, then Continue. Or Abort to go back.</source>
        <translation>一部のファイルに競合があります。ファイルごとにどちらの内容を採用するかを選び (または編集し)、解決済みにしてから [続行] を押してください。[中止] を押すと元の状態に戻ります。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Some files still have conflicts. Resolve or discard them first, then try again.</source>
        <translation>まだ競合が残っているファイルがあります。先に解決または破棄してから、もう一度お試しください。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Your unsaved changes to some files would be overwritten. Commit (Save version), stash or discard them first.</source>
        <translation>一部のファイルの未保存の変更が上書きされてしまいます。先にコミット (バージョンを保存)、スタッシュ、または破棄してください。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>The server has newer commits than you. Pull (Get latest) first, then push again.</source>
        <translation>サーバーには手元より新しいコミットがあります。先にプル (最新を取得) してから、もう一度プッシュしてください。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The server branch changed since Notepatra last looked, so nothing was changed there. Fetch, check what changed, then decide again.</source>
        <translation>Notepatra が前回確認してからサーバーのブランチが変更されたため、サーバー側では何も変更しませんでした。フェッチして変更内容を確認してから、改めて判断してください。</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Git isn&apos;t installed or isn&apos;t on the PATH. Install git, then restart Notepatra.</source>
        <translation>Git がインストールされていないか、PATH にありません。git をインストールしてから、Notepatra を再起動してください。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>%1 was cancelled.</source>
        <translation>%1 はキャンセルされました。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 took too long and was stopped.</source>
        <translation>%1 に時間がかかりすぎたため、停止しました。</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>%1 failed: %2</source>
        <translation>%1 に失敗しました: %2</translation>
    </message>
    <message>
        <location line="+3"/>
        <location filename="../src/git_engine_undo.cpp" line="+281"/>
        <source>Git said: %1</source>
        <translation>Git のメッセージ: %1</translation>
    </message>
    <message>
        <location line="+149"/>
        <source>git could not be started</source>
        <translation>git を起動できませんでした</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>(stopped: took too long)</source>
        <translation>(停止: 時間がかかりすぎました)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>(cancelled)</source>
        <translation>(キャンセル済み)</translation>
    </message>
    <message>
        <location line="+228"/>
        <source>it stopped with status %1</source>
        <translation>状態 %1 で終了しました</translation>
    </message>
    <message>
        <location line="+94"/>
        <source>Patches are being applied (git am) in this repository. Finish with git am --continue, or stop with git am --abort, then try again.</source>
        <translation>このリポジトリではパッチの適用中です (git am)。git am --continue で完了するか、git am --abort で中止してから、もう一度お試しください。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>A merge is in progress. Finish it (Continue) or abort it first, then try again.</source>
        <translation>マージの途中です。先に完了 ([続行]) または中止してから、もう一度お試しください。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>A rebase or history rewrite is in progress. Finish it (Continue) or abort it first, then try again.</source>
        <translation>リベースまたは履歴の書き換えの途中です。先に完了 ([続行]) または中止してから、もう一度お試しください。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>A cherry-pick is in progress. Finish it (Continue) or abort it first, then try again.</source>
        <translation>チェリーピックの途中です。先に完了 ([続行]) または中止してから、もう一度お試しください。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>A revert is in progress. Finish it (Continue) or abort it first, then try again.</source>
        <translation>リバートの途中です。先に完了 ([続行]) または中止してから、もう一度お試しください。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>A bisect is in progress (git bisect). End it with git bisect reset first, then try again.</source>
        <translation>二分探索 (git bisect) の途中です。先に git bisect reset で終了してから、もう一度お試しください。</translation>
    </message>
    <message>
        <location line="+185"/>
        <source>the saved versions are no longer in the repository (a clean-up such as git gc removed them), so nothing was changed</source>
        <translation>保存されていたバージョンがリポジトリにもうないため (git gc などのクリーンアップで削除されました)、何も変更しませんでした</translation>
    </message>
    <message>
        <location line="+515"/>
        <source>%1 is a folder now (it was a file). Move it out of the way first; nothing was changed.</source>
        <translation>%1 は現在フォルダーです (以前はファイルでした)。先に別の場所へ移動してください。何も変更していません。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>%1 is a file now (it was a folder). Move it out of the way first; nothing was changed.</source>
        <translation>%1 は現在ファイルです (以前はフォルダーでした)。先に別の場所へ移動してください。何も変更していません。</translation>
    </message>
    <message>
        <location line="+246"/>
        <source>both deleted</source>
        <translation>両方で削除</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>added by us</source>
        <translation>こちらで追加</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>deleted by them</source>
        <translation>相手側で削除</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>added by them</source>
        <translation>相手側で追加</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>deleted by us</source>
        <translation>こちらで削除</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>both added</source>
        <translation>両方で追加</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>both modified</source>
        <translation>両方で変更</translation>
    </message>
    <message>
        <location line="+169"/>
        <source>The folder doesn&apos;t exist.</source>
        <translation>フォルダーが存在しません。</translation>
    </message>
    <message>
        <location line="+7"/>
        <location filename="../src/mcp_bridge_git.cpp" line="+553"/>
        <source>Git isn&apos;t installed or isn&apos;t on the PATH.</source>
        <translation>Git がインストールされていないか、PATH にありません。</translation>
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
        <translation>このフォルダーは git リポジトリではありません。</translation>
    </message>
    <message>
        <source>The %1 it started is still in progress: Continue or Abort it.</source>
        <translation type="vanished">それが開始した %1 はまだ進行中です。[続行] または [中止] を選んでください。</translation>
    </message>
    <message>
        <location line="-2778"/>
        <source>git&apos;s lock file %1 is still there. If no git program is running, delete it, then go on.</source>
        <translation>git のロックファイル %1 がまだ残っています。git プログラムが何も実行されていない場合は、それを削除してから続けてください。</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Notepatra stopped while this was running (it was closed or crashed).</source>
        <translation>この処理の実行中に Notepatra が停止しました (終了されたかクラッシュしました)。</translation>
    </message>
    <message>
        <location line="+160"/>
        <source>Once it is done, Undo again finishes the job.</source>
        <translation>それが完了したら、もう一度 [元に戻す] を実行すると処理が完了します。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Your post-checkout hook reported a problem afterwards (what was done stands): %1</source>
        <translation>その後、post-checkout フックが問題を報告しました (実行済みの内容はそのままです): %1</translation>
    </message>
    <message>
        <location line="+43"/>
        <source>Nothing changed, so there is nothing to undo.</source>
        <translation>何も変更されていないため、元に戻すものはありません。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The action failed, so there is nothing to undo.</source>
        <translation>操作が失敗したため、元に戻すものはありません。</translation>
    </message>
    <message>
        <location line="+74"/>
        <location filename="../src/git_engine_undo.cpp" line="+14"/>
        <source>That activity entry no longer exists.</source>
        <translation>そのアクティビティ項目はもう存在しません。</translation>
    </message>
    <message>
        <location line="+2"/>
        <location filename="../src/git_engine_undo.cpp" line="+2"/>
        <source>This was already undone.</source>
        <translation>これはすでに元に戻されています。</translation>
    </message>
    <message>
        <location line="+252"/>
        <source>Test the connection</source>
        <translation>接続をテスト</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Enter a server address.</source>
        <translation>サーバーのアドレスを入力してください。</translation>
    </message>
    <message numerus="yes">
        <location line="+20"/>
        <source>The server didn&apos;t answer within %n second(s). Check the address and your network, then try again.</source>
        <translation>
            <numerusform>サーバーから %n 秒以内に応答がありませんでした。アドレスとネットワークを確認してから、もう一度お試しください。</numerusform>
        </translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Connection test</source>
        <translation>接続テスト</translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>Connected. The server has %n branch(es).</source>
        <translation>
            <numerusform>接続しました。サーバーには %n 個のブランチがあります。</numerusform>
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
        <translation>不明なコミット %1 です。</translation>
    </message>
    <message>
        <location line="-1433"/>
        <source>Choose a file inside the repository.</source>
        <translation>リポジトリ内のファイルを選んでください。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>%1 doesn&apos;t exist in your files.</source>
        <translation>%1 は手元のファイルに存在しません。</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+22"/>
        <source>%1 is too big to show here.</source>
        <translation>%1 は大きすぎてここには表示できません。</translation>
    </message>
    <message>
        <location line="-11"/>
        <source>Unknown revision %1.</source>
        <translation>不明なリビジョン %1 です。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>%1 isn&apos;t in that version.</source>
        <translation>%1 はそのバージョンにはありません。</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Switch to %1 (checkout)</source>
        <translation>%1 に切り替え (checkout)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>There is no branch, tag or commit named &quot;%1&quot;.</source>
        <translation>「%1」という名前のブランチ、タグ、コミットはありません。</translation>
    </message>
    <message>
        <location line="+43"/>
        <source>Switching to %1</source>
        <translation>%1 に切り替えています</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>You&apos;re now on branch %1. Your files show that branch&apos;s version.</source>
        <translation>現在ブランチ %1 にいます。ファイルはそのブランチのバージョンになっています。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>You&apos;re now looking at %1 directly (no branch). Create a branch here if you want to keep new commits.</source>
        <translation>現在 %1 を直接表示しています (ブランチなし)。新しいコミットを残したい場合は、ここでブランチを作成してください。</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Switch back to %1.</source>
        <translation>%1 に切り替えて戻します。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Create branch %1</source>
        <translation>ブランチ %1 を作成</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&quot;%1&quot; can&apos;t be a branch name. Use letters, numbers, - and /, without spaces.</source>
        <translation>「%1」はブランチ名に使えません。英字、数字、- と / を使い、スペースは入れないでください。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>A branch named %1 already exists.</source>
        <translation>%1 という名前のブランチはすでに存在します。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Unknown starting point.</source>
        <translation>不明な開始点です。</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Creating branch %1</source>
        <translation>ブランチ %1 を作成しています</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Made a new branch %1 and switched to it. New commits go there.</source>
        <translation>新しいブランチ %1 を作成して切り替えました。新しいコミットはこのブランチに追加されます。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Made a new branch %1 at %2.</source>
        <translation>%2 に新しいブランチ %1 を作成しました。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Delete branch %1 again.</source>
        <translation>ブランチ %1 を再び削除します。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Rename branch %1 to %2</source>
        <translation>ブランチ %1 の名前を %2 に変更</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&quot;%1&quot; can&apos;t be a branch name.</source>
        <translation>「%1」はブランチ名に使えません。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Renaming branch %1</source>
        <translation>ブランチ %1 の名前を変更しています</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Branch %1 is now called %2.</source>
        <translation>ブランチ %1 の名前は %2 になりました。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Rename %1 back to %2.</source>
        <translation>%1 の名前を %2 に戻します。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Delete branch %1</source>
        <translation>ブランチ %1 を削除</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+108"/>
        <source>There is no local branch named %1.</source>
        <translation>%1 という名前のローカルブランチはありません。</translation>
    </message>
    <message>
        <location line="-96"/>
        <source>Branch %1 has commits that no other branch has. Delete it anyway? (Undo can bring it back.)</source>
        <translation>ブランチ %1 には、他のどのブランチにもないコミットがあります。それでも削除しますか? ([元に戻す] で復元できます。)</translation>
    </message>
    <message>
        <location line="+5"/>
        <location filename="../src/git_engine_undo.cpp" line="-839"/>
        <source>Deleting branch %1</source>
        <translation>ブランチ %1 を削除しています</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Deleted branch %1 (it was at %2). Its commits are kept for Undo.</source>
        <translation>ブランチ %1 を削除しました (%2 を指していました)。[元に戻す] のため、そのコミットは保持されています。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Bring branch %1 back at %2.</source>
        <translation>ブランチ %1 を %2 の位置に復元します。</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Track %1 as %2</source>
        <translation>%1 を %2 として追跡</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>There is no server branch %1. Fetch first.</source>
        <translation>サーバーのブランチ %1 はありません。先にフェッチしてください。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Can&apos;t use %1 as the local branch name (it is taken or invalid).</source>
        <translation>%1 はローカルブランチ名に使えません (使用済みか無効です)。</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Tracking %1</source>
        <translation>%1 を追跡しています</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Made local branch %1 that follows %2 on the server.</source>
        <translation>サーバーの %2 を追跡するローカルブランチ %1 を作成しました。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Delete local branch %1 again.</source>
        <translation>ローカルブランチ %1 を再び削除します。</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Link %1 to %2</source>
        <translation>%1 を %2 にリンク</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Linking %1</source>
        <translation>%1 をリンクしています</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 no longer follows a server branch.</source>
        <translation>%1 はサーバーのブランチを追跡しなくなりました。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>%1 now follows %2: Pull and Push use it.</source>
        <translation>%1 は %2 を追跡するようになりました。プルとプッシュではこれが使われます。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Put back %1&apos;s previous link.</source>
        <translation>%1 の以前のリンクに戻します。</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>Stage %1</source>
        <translation>%1 をステージ</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>Stage %n file(s)</source>
        <translation>
            <numerusform>%n 個のファイルをステージ</numerusform>
        </translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+63"/>
        <location line="+83"/>
        <location line="+857"/>
        <source>No files were chosen.</source>
        <translation>ファイルが選択されていません。</translation>
    </message>
    <message>
        <location line="-990"/>
        <location line="+28"/>
        <source>Staging</source>
        <translation>ステージしています</translation>
    </message>
    <message numerus="yes">
        <location line="-24"/>
        <source>Marked %n file(s) to go into the next commit.</source>
        <translation>
            <numerusform>%n 個のファイルを次のコミットに含めるよう指定しました。</numerusform>
        </translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+28"/>
        <source>Unstage them again.</source>
        <translation>再びステージを解除します。</translation>
    </message>
    <message>
        <location line="-21"/>
        <source>Stage all changes</source>
        <translation>すべての変更をステージ</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>There are no changes to stage.</source>
        <translation>ステージする変更はありません。</translation>
    </message>
    <message numerus="yes">
        <location line="+11"/>
        <source>Marked all changes (%n file(s)) to go into the next commit.</source>
        <translation>
            <numerusform>すべての変更 (%n 個のファイル) を次のコミットに含めるよう指定しました。</numerusform>
        </translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Unstage %1</source>
        <translation>%1 のステージを解除</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>Unstage %n file(s)</source>
        <translation>
            <numerusform>%n 個のファイルのステージを解除</numerusform>
        </translation>
    </message>
    <message>
        <location line="+26"/>
        <location line="+40"/>
        <source>Unstaging</source>
        <translation>ステージを解除しています</translation>
    </message>
    <message numerus="yes">
        <location line="-37"/>
        <source>Took %n file(s) out of the next commit. The files keep your changes.</source>
        <translation>
            <numerusform>%n 個のファイルを次のコミットから外しました。ファイルの変更はそのまま残ります。</numerusform>
        </translation>
    </message>
    <message>
        <location line="+7"/>
        <location line="+38"/>
        <source>Stage them again.</source>
        <translation>再びステージします。</translation>
    </message>
    <message>
        <location line="-31"/>
        <source>Unstage everything</source>
        <translation>すべてのステージを解除</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Nothing is staged.</source>
        <translation>ステージされているものはありません。</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Nothing is staged now. The files keep your changes.</source>
        <translation>ステージされているものはなくなりました。ファイルの変更はそのまま残ります。</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Discard changes to %1</source>
        <translation>%1 の変更を破棄</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>Discard changes to %n file(s)</source>
        <translation>
            <numerusform>%n 個のファイルの変更を破棄</numerusform>
        </translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Those files have no changes to discard.</source>
        <translation>それらのファイルには破棄する変更がありません。</translation>
    </message>
    <message>
        <location line="+9"/>
        <location line="+111"/>
        <source>Couldn&apos;t save a safety copy first, so nothing was discarded: %1</source>
        <translation>先に安全コピーを保存できなかったため、何も破棄しませんでした: %1</translation>
    </message>
    <message>
        <location line="-86"/>
        <source>Bring the discarded changes back from the safety copy.</source>
        <translation>破棄した変更を安全コピーから復元します。</translation>
    </message>
    <message>
        <location line="+10"/>
        <location line="+121"/>
        <source>Part of it was done before git stopped; Undo brings it all back from the safety copy.</source>
        <translation>git が停止する前に一部が実行されました。[元に戻す] で安全コピーからすべて復元できます。</translation>
    </message>
    <message>
        <location line="-109"/>
        <location line="+103"/>
        <source>Discarding</source>
        <translation>破棄しています</translation>
    </message>
    <message>
        <location line="-76"/>
        <source>Deleting new files</source>
        <translation>新しいファイルを削除しています</translation>
    </message>
    <message numerus="yes">
        <location line="+5"/>
        <source>Threw away the changes to %n file(s); they match the last commit again. A safety copy is kept, so Undo brings the changes back.</source>
        <translation>
            <numerusform>%n 個のファイルの変更を破棄しました。ファイルは最後のコミットと同じ状態に戻りました。安全コピーが保持されているので、[元に戻す] で変更を復元できます。</numerusform>
        </translation>
    </message>
    <message>
        <location line="+4"/>
        <source>There were no changes to keep a copy of.</source>
        <translation>コピーを保存すべき変更はありませんでした。</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Discard all changes</source>
        <translation>すべての変更を破棄</translation>
    </message>
    <message>
        <source>Finish or abort the %1 in progress first.</source>
        <translation type="vanished">先に進行中の %1 を完了または中止してください。</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>There are no changes to discard.</source>
        <translation>破棄する変更はありません。</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Bring every discarded change back from the safety copy.</source>
        <translation>破棄したすべての変更を安全コピーから復元します。</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>Threw away every change, new files too. A safety copy is kept, so Undo brings it all back.</source>
        <translation>新しいファイルも含め、すべての変更を破棄しました。安全コピーが保持されているので、[元に戻す] ですべて復元できます。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Threw away every change to tracked files. A safety copy is kept, so Undo brings it all back.</source>
        <translation>追跡対象ファイルへのすべての変更を破棄しました。安全コピーが保持されているので、[元に戻す] ですべて復元できます。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Reset to %1 (%2)</source>
        <translation>%1 にリセット (%2)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Unknown reset mode %1.</source>
        <translation>不明なリセットモード %1 です。</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Couldn&apos;t save a safety copy first, so nothing was reset: %1</source>
        <translation>先に安全コピーを保存できなかったため、何もリセットしませんでした: %1</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Reset</source>
        <translation>リセット</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Moved the branch back to %1. Undo moves it forward again.</source>
        <translation>ブランチを %1 まで戻しました。[元に戻す] で再び進めることができます。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Move the branch back to %1.</source>
        <translation>ブランチを %1 まで戻します。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Amend the last commit</source>
        <translation>直前のコミットを修正</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Commit (Save version)</source>
        <translation>コミット (バージョンを保存)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Write a short note saying what changed.</source>
        <translation>変更内容を短いメモに書いてください。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>There is no commit to amend yet.</source>
        <translation>修正できるコミットはまだありません。</translation>
    </message>
    <message>
        <location line="+9"/>
        <location line="+86"/>
        <source>Couldn&apos;t write the commit message: %1</source>
        <translation>コミットメッセージを書き込めませんでした: %1</translation>
    </message>
    <message>
        <location line="-71"/>
        <source>Nothing is staged. Stage the files to save first.</source>
        <translation>ステージされているものはありません。先に保存するファイルをステージしてください。</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+78"/>
        <source>Git needs your name and email before the first commit. Set them in the Identity step.</source>
        <translation>最初のコミットの前に、Git には名前とメールアドレスが必要です。[ガイド] の名前とメールアドレスの手順で設定してください。</translation>
    </message>
    <message>
        <location line="-74"/>
        <source>Commit</source>
        <translation>コミット</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Replaced the last commit with %1 (new note and staged files).</source>
        <translation>直前のコミットを %1 に置き換えました (新しいメモとステージ済みのファイル)。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Saved a version %1 on %2 with your note. It is only on this computer until you Push.</source>
        <translation>メモを付けてバージョン %1 を %2 に保存しました。プッシュするまでは、このコンピューターにだけ存在します。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>(no branch)</source>
        <translation>(ブランチなし)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Put the commit back as it was before the amend; the amended changes stay staged.</source>
        <translation>コミットを修正前の状態に戻します。修正で加えた変更はステージされたままです。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Take the commit back; its changes stay staged, nothing is lost.</source>
        <translation>コミットを取り消します。変更はステージされたままで、何も失われません。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Restore version %1</source>
        <translation>バージョン %1 を復元</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Unknown version %1.</source>
        <translation>不明なバージョン %1 です。</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Some files still have conflicts. Resolve them (or discard them) first, then restore.</source>
        <translation>まだ競合が残っているファイルがあります。先に解決 (または破棄) してから復元してください。</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Saving a version</source>
        <translation>バージョンを保存しています</translation>
    </message>
    <message>
        <location line="+41"/>
        <location filename="../src/git_engine_undo.cpp" line="+514"/>
        <location filename="../src/sqlfmtpanel.cpp" line="+304"/>
        <location line="+41"/>
        <source>Nothing was changed.</source>
        <translation>何も変更されませんでした。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Not everything could be put back yet. Undo puts your files, staging and branch back as they were.</source>
        <translation>まだすべてを元に戻せていません。[元に戻す] を押すと、ファイル、ステージ、ブランチが元の状態に戻ります。</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Put your files, staging and branch back as they were before the restore.</source>
        <translation>ファイル、ステージ、ブランチを復元前の状態に戻します。</translation>
    </message>
    <message>
        <location line="+11"/>
        <location filename="../src/git_engine_undo.cpp" line="-451"/>
        <location line="+81"/>
        <location line="+847"/>
        <source>Couldn&apos;t save a safety copy first, so nothing changed: %1</source>
        <translation>先に安全コピーを保存できなかったため、何も変更しませんでした: %1</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Saving your current files</source>
        <translation>現在のファイルを保存しています</translation>
    </message>
    <message>
        <source>Saved before restoring %1</source>
        <translation type="vanished">%1 の復元前に保存</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Restoring</source>
        <translation>復元しています</translation>
    </message>
    <message>
        <source>Restored the version %1</source>
        <translation type="vanished">バージョン %1 を復元しました</translation>
    </message>
    <message>
        <location line="-3518"/>
        <source>ssh won&apos;t use your SSH key: other people on this computer can read the key file. Choose the key under SSH key and press Make it private (or run chmod 600 on it), then try again.</source>
        <translation>ssh は SSH キーを使用しません: このコンピューターのほかのユーザーがキーファイルを読み取れるためです。[SSH キー] でそのキーを選んで [非公開にする] を押して (または chmod 600 を実行して) から、もう一度お試しください。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Sign-in was cancelled. Try again and enter your user name and access token.</source>
        <translation>サインインがキャンセルされました。もう一度試してユーザー名とアクセストークンを入力してください。</translation>
    </message>
    <message>
        <location line="+94"/>
        <source>The server&apos;s SSH key is not the one this computer trusted before. That can mean someone is between you and the server. Don&apos;t go on: ask whoever runs the server whether its key changed.</source>
        <translation>サーバーの SSH キーが、このコンピューターが以前に信頼したキーと異なります。あなたとサーバーの間に誰かが入り込んでいる可能性があります。続行しないでください。サーバーの管理者に、キーが変更されたかどうかを確認してください。</translation>
    </message>
    <message>
        <location line="+3433"/>
        <source>Your files are back as they were in %1, saved as a new version. The versions in between are kept.</source>
        <translation>ファイルを %1 の状態に戻し、新しいバージョンとして保存しました。その間のバージョンも残っています。</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Go back to your files as they were before the restore.</source>
        <translation>ファイルを復元前の状態に戻します。</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Stash changes (put aside)</source>
        <translation>変更をスタッシュ (一時退避)</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>There are no changes to stash.</source>
        <translation>スタッシュする変更はありません。</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+12"/>
        <source>Stash</source>
        <translation>スタッシュ</translation>
    </message>
    <message>
        <location line="-5"/>
        <source>Put your changes aside; your files match the last commit now. Pop the stash to bring them back.</source>
        <translation>変更を一時退避しました。ファイルは最後のコミットと同じ状態になっています。スタッシュをポップすると変更が戻ります。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Your changes were put in a stash before git stopped. Undo brings them back.</source>
        <translation>git が停止する前に、変更はスタッシュに保存されました。[元に戻す] で変更が戻ります。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Bring the stashed changes back (pop).</source>
        <translation>スタッシュした変更を戻します (ポップ)。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Pop stash %1 (bring back)</source>
        <translation>スタッシュ %1 をポップ (取り戻す)</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+54"/>
        <location filename="../src/git_engine_extra.cpp" line="-139"/>
        <source>There is no stash %1.</source>
        <translation>スタッシュ %1 はありません。</translation>
    </message>
    <message>
        <location line="-37"/>
        <source>Pop stash</source>
        <translation>スタッシュをポップ</translation>
    </message>
    <message>
        <location line="+2"/>
        <location filename="../src/git_engine_extra.cpp" line="+25"/>
        <source>The stash conflicts with your files. It is still kept. Fix the conflicts or Undo to go back.</source>
        <translation>スタッシュがファイルと競合しています。スタッシュは保持されたままです。競合を解決するか、[元に戻す] で元の状態に戻してください。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Put your files back as before the pop.</source>
        <translation>ファイルをポップ前の状態に戻します。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Brought the stashed changes back into your files and removed the stash.</source>
        <translation>スタッシュした変更をファイルに戻し、スタッシュを削除しました。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Put the changes back into the stash.</source>
        <translation>変更をスタッシュに戻します。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Delete stash %1</source>
        <translation>スタッシュ %1 を削除</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Delete stash</source>
        <translation>スタッシュを削除</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Deleted the stash &quot;%1&quot;. A copy is kept for Undo.</source>
        <translation>スタッシュ「%1」を削除しました。[元に戻す] のためにコピーが保持されています。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Put the stash back.</source>
        <translation>スタッシュを復元します。</translation>
    </message>
    <message numerus="yes">
        <location line="+39"/>
        <source>%n file(s) have conflicts. Pick a side for each (or edit it), mark it resolved, then Continue. Or Abort, or Undo.</source>
        <translation>
            <numerusform>%n 個のファイルに競合があります。ファイルごとにどちらの内容を採用するかを選び (または編集し)、解決済みにしてから [続行] を押してください。または [中止] か [元に戻す] を選びます。</numerusform>
        </translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Abort and go back to how things were before.</source>
        <translation>中止して以前の状態に戻ります。</translation>
    </message>
    <message>
        <location line="+9"/>
        <location filename="../src/git_engine_extra.cpp" line="+68"/>
        <source>Already up to date; nothing changed.</source>
        <translation>すでに最新です。何も変更されていません。</translation>
    </message>
    <message>
        <location line="+9"/>
        <location filename="../src/git_engine_extra.cpp" line="+13"/>
        <source>Move %1 back to %2 (your uncommitted work is kept).</source>
        <translation>%1 を %2 に戻します (コミットしていない作業は保持されます)。</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Merge %1 into the current branch</source>
        <translation>%1 を現在のブランチにマージ</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Unknown branch or commit %1.</source>
        <translation>不明なブランチまたはコミット %1 です。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Merge</source>
        <translation>マージ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Brought the changes from %1 into this branch.</source>
        <translation>%1 の変更をこのブランチに取り込みました。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Revert %1 (undo it with a new commit)</source>
        <translation>%1 をリバート (新しいコミットで打ち消す)</translation>
    </message>
    <message>
        <location line="+12"/>
        <location filename="../src/git_engine_undo.cpp" line="-487"/>
        <source>Revert</source>
        <translation>リバート</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Made a new commit that undoes %1. History is kept, so this is safe even after a push.</source>
        <translation>%1 を打ち消す新しいコミットを作成しました。履歴は残るため、プッシュ後でも安全です。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Copy commit %1 here (cherry-pick)</source>
        <translation>コミット %1 をここにコピー (チェリーピック)</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Cherry-pick</source>
        <translation>チェリーピック</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copied the changes of %1 onto this branch as a new commit.</source>
        <translation>%1 の変更を新しいコミットとしてこのブランチにコピーしました。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Resolve %1 (keep %2)</source>
        <translation>%1 を解決 (%2 を採用)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Choose ours or theirs.</source>
        <translation>こちら側か相手側かを選んでください。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>%1 has no conflict.</source>
        <translation>%1 に競合はありません。</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Couldn&apos;t save a safety copy of %1 first, so nothing changed: %2</source>
        <translation>先に %1 の安全コピーを保存できなかったため、何も変更しませんでした: %2</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Resolving %1</source>
        <translation>%1 を解決しています</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Kept your version of %1 and marked it resolved.</source>
        <translation>%1 のこちら側のバージョンを採用し、解決済みにしました。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Took the incoming version of %1 and marked it resolved.</source>
        <translation>%1 の取り込み側のバージョンを採用し、解決済みにしました。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Put the conflict back in %1, with the file as it was.</source>
        <translation>%1 の競合を、ファイルの内容ごと元の状態に戻します。</translation>
    </message>
    <message numerus="yes">
        <location line="+7"/>
        <source>Mark %n file(s) resolved</source>
        <translation>
            <numerusform>%n 個のファイルを解決済みにする</numerusform>
        </translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Marking resolved</source>
        <translation>解決済みにしています</translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>Marked %n file(s) as resolved with their current content.</source>
        <translation>
            <numerusform>%n 個のファイルを現在の内容で解決済みにしました。</numerusform>
        </translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Mark them as conflicted again; their content stays as it is.</source>
        <translation>再び競合状態に戻します。内容はそのままです。</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Create tag %1</source>
        <translation>タグ %1 を作成</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&quot;%1&quot; can&apos;t be a tag name.</source>
        <translation>「%1」はタグ名に使えません。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Tag %1 already exists.</source>
        <translation>タグ %1 はすでに存在します。</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Creating tag %1</source>
        <translation>タグ %1 を作成しています</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Labelled %1 as %2.</source>
        <translation>%1 に %2 というタグを付けました。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Delete tag %1 again.</source>
        <translation>タグ %1 を再び削除します。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Delete tag %1</source>
        <translation>タグ %1 を削除</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>There is no tag %1.</source>
        <translation>タグ %1 はありません。</translation>
    </message>
    <message>
        <location line="+6"/>
        <location filename="../src/git_engine_undo.cpp" line="-185"/>
        <source>Deleting tag %1</source>
        <translation>タグ %1 を削除しています</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Deleted tag %1 on this computer.</source>
        <translation>このコンピューター上のタグ %1 を削除しました。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Bring tag %1 back.</source>
        <translation>タグ %1 を復元します。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Push tag %1 to %2</source>
        <translation>タグ %1 を %2 にプッシュ</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Unknown remote or tag.</source>
        <translation>不明なリモートまたはタグです。</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Pushing tag %1</source>
        <translation>タグ %1 をプッシュしています</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Uploaded tag %1 to %2.</source>
        <translation>タグ %1 を %2 にアップロードしました。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Delete tag %1 from %2.</source>
        <translation>%2 からタグ %1 を削除します。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Delete the tag from the server</source>
        <translation>サーバーからタグを削除</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Others may already have downloaded it.</source>
        <translation>他の人がすでにダウンロードしている可能性があります。</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Add server %1</source>
        <translation>サーバー %1 を追加</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Use a simple name (like origin) and the repository&apos;s address.</source>
        <translation>簡単な名前 (origin など) とリポジトリのアドレスを使ってください。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Adding server %1</source>
        <translation>サーバー %1 を追加しています</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>A server named %1 already exists.</source>
        <translation>%1 という名前のサーバーはすでに存在します。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>This repository now knows the server %1 as &quot;%2&quot;. Fetch or Push to use it.</source>
        <translation>このリポジトリはサーバー %1 を「%2」として登録しました。使うにはフェッチまたはプッシュしてください。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Remove server %1 again.</source>
        <translation>サーバー %1 を再び削除します。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Remove server %1</source>
        <translation>サーバー %1 を削除</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Unknown server %1.</source>
        <translation>不明なサーバー %1 です。</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>There is no server named %1.</source>
        <translation>%1 という名前のサーバーはありません。</translation>
    </message>
    <message>
        <location line="+51"/>
        <location filename="../src/git_engine_undo.cpp" line="+29"/>
        <source>Removing server %1</source>
        <translation>サーバー %1 を削除しています</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>This repository no longer knows the server %1. Nothing on the server changed.</source>
        <translation>このリポジトリからサーバー %1 の登録を削除しました。サーバー上では何も変更されていません。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Add server %1 back as it was.</source>
        <translation>サーバー %1 を元どおりに追加し直します。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Rename server %1 to %2</source>
        <translation>サーバー %1 の名前を %2 に変更</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Use a simple name like origin.</source>
        <translation>origin のような簡単な名前を使ってください。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Renaming server %1</source>
        <translation>サーバー %1 の名前を変更しています</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Server %1 is now called %2.</source>
        <translation>サーバー %1 の名前は %2 になりました。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Rename server %1 back to %2.</source>
        <translation>サーバー %1 の名前を %2 に戻します。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Change the address of %1</source>
        <translation>%1 のアドレスを変更</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Enter the repository&apos;s address.</source>
        <translation>リポジトリのアドレスを入力してください。</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Changing the address of %1</source>
        <translation>%1 のアドレスを変更しています</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>%1 now points to %2.</source>
        <translation>%1 は %2 を指すようになりました。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Point %1 back to %2.</source>
        <translation>%1 の参照先を %2 に戻します。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Fetch (Check the server for news)</source>
        <translation>フェッチ (サーバーの新着を確認)</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Fetch</source>
        <translation>フェッチ</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Downloaded what&apos;s new on the servers. Your files and branches didn&apos;t change; Pull to bring changes in.</source>
        <translation>サーバー上の新しい内容をダウンロードしました。ファイルとブランチは変更されていません。変更を取り込むにはプルしてください。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Fetch only downloads; nothing of yours changed.</source>
        <translation>フェッチはダウンロードするだけです。手元のものは何も変更されていません。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Pull (Get latest)</source>
        <translation>プル (最新を取得)</translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+174"/>
        <location filename="../src/git_engine_extra.cpp" line="-57"/>
        <source>Unknown server or branch.</source>
        <translation>不明なサーバーまたはブランチです。</translation>
    </message>
    <message>
        <location line="-169"/>
        <location line="+47"/>
        <location filename="../src/git_engine_extra.cpp" line="+6"/>
        <source>You&apos;re not on a branch. Switch to a branch first.</source>
        <translation>ブランチ上にいません。先にブランチに切り替えてください。</translation>
    </message>
    <message>
        <location line="-31"/>
        <location filename="../src/git_engine_extra.cpp" line="+19"/>
        <source>This branch isn&apos;t linked to a server branch yet. Push it with &quot;link to server&quot; first, or choose the server and branch to pull.</source>
        <translation>このブランチはまだサーバーのブランチにリンクされていません。先に「サーバーにリンク」してプッシュするか、プルするサーバーとブランチを選んでください。</translation>
    </message>
    <message>
        <location line="+4"/>
        <location filename="../src/git_engine_extra.cpp" line="+14"/>
        <source>Pull</source>
        <translation>プル</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Got the latest changes from the server and merged them into your branch.</source>
        <translation>サーバーから最新の変更を取得し、ブランチにマージしました。</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Push (Upload)</source>
        <translation>プッシュ (アップロード)</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>There is no local branch %1 (make a commit first).</source>
        <translation>ローカルブランチ %1 はありません (先にコミットしてください)。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Add a server first (Connect a host), then push.</source>
        <translation>先にサーバーを追加してから ([ホストに接続])、プッシュしてください。</translation>
    </message>
    <message>
        <location line="+39"/>
        <location filename="../src/git_engine_undo.cpp" line="+178"/>
        <source>Push</source>
        <translation>プッシュ</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The server already had everything; nothing was uploaded.</source>
        <translation>サーバーにはすでにすべてがありました。何もアップロードされていません。</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Uploaded branch %1 to %2 as a new branch there.</source>
        <translation>ブランチ %1 を %2 に新しいブランチとしてアップロードしました。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Uploaded your new commits on %1 to %2 (%3 to %4).</source>
        <translation>%1 の新しいコミットを %2 にアップロードしました (%3 → %4)。</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>A push can&apos;t be taken back silently. Choose Revert and push (safe), or move the server back.</source>
        <translation>プッシュはこっそり取り消すことはできません。[リバートしてプッシュ (安全)] を選ぶか、サーバーを元に戻してください。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Revert and push (safe)</source>
        <translation>リバートしてプッシュ (安全)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Makes new commits that undo the uploaded ones and uploads them. History is kept, so nobody&apos;s copy breaks.</source>
        <translation>アップロード済みのコミットを打ち消す新しいコミットを作成してアップロードします。履歴は残るため、誰のコピーも壊れません。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Delete the branch from the server</source>
        <translation>サーバーからブランチを削除</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Move the server back</source>
        <translation>サーバーを元に戻す</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Deletes %1 on %2. Anyone who already downloaded it keeps a copy.</source>
        <translation>%2 の %1 を削除します。すでにダウンロードした人の手元にはコピーが残ります。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Moves %1 on %2 back to %3 with --force-with-lease. Anyone who already downloaded the new commits will have problems; use only if nobody else uses this branch.</source>
        <translation>--force-with-lease を使って、%2 の %1 を %3 まで戻します。新しいコミットをすでにダウンロードした人には問題が起きます。このブランチを他の誰も使っていない場合にのみ使ってください。</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Delete %1 from server %2</source>
        <translation>サーバー %2 から %1 を削除</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Deleting %1 from the server</source>
        <translation>サーバーから %1 を削除しています</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Deleted branch %1 on %2.</source>
        <translation>%2 のブランチ %1 を削除しました。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Notepatra had no copy of that branch (fetch first next time), so it can&apos;t be put back.</source>
        <translation>Notepatra にはそのブランチのコピーがなかったため (次回は先にフェッチしてください)、元に戻せません。</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Upload branch %1 to %2 again at %3.</source>
        <translation>ブランチ %1 を %3 の位置で %2 に再アップロードします。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Clone %1</source>
        <translation>%1 をクローン</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Choose a repository address and an empty or new folder.</source>
        <translation>リポジトリのアドレスと、空のフォルダーまたは新しいフォルダーを選んでください。</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Clone</source>
        <translation>クローン</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Downloaded the repository into %1.</source>
        <translation>リポジトリを %1 にダウンロードしました。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>To undo a clone, delete the folder %1.</source>
        <translation>クローンを元に戻すには、フォルダー %1 を削除してください。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Turn on versions for this folder (git init)</source>
        <translation>このフォルダーでバージョン管理をオンにする (git init)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Choose an existing folder.</source>
        <translation>既存のフォルダーを選んでください。</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Versions are already on for this folder.</source>
        <translation>このフォルダーではすでにバージョン管理がオンになっています。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Turning on versions</source>
        <translation>バージョン管理をオンにしています</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>This folder now keeps versions. Nothing is saved yet: save a version to start the timeline.</source>
        <translation>このフォルダーでバージョンを保存できるようになりました。まだ何も保存されていません。バージョンを保存すると履歴が始まります。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>To turn versions off again, delete the hidden .git folder in %1.</source>
        <translation>バージョン管理を再びオフにするには、%1 にある隠しフォルダー .git を削除してください。</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Set your name and email</source>
        <translation>名前とメールアドレスを設定</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Enter your name and an email address.</source>
        <translation>名前とメールアドレスを入力してください。</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Setting your identity</source>
        <translation>名前とメールアドレスを設定しています</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Your commits will be signed as %1 &lt;%2&gt;.</source>
        <translation>コミットには %1 &lt;%2&gt; と記録されます。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Put back the previous name and email.</source>
        <translation>以前の名前とメールアドレスに戻します。</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>Remember me (sign-in)</source>
        <translation>情報を記憶する (サインイン)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Setting up sign-in</source>
        <translation>サインインを設定しています</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Git will remember your sign-in in memory for an hour. No keychain helper was found on this computer; nothing is written to disk.</source>
        <translation>Git はサインイン情報を 1 時間メモリに記憶します。このコンピューターにはキーチェーンのヘルパーが見つからなかったため、ディスクには何も書き込みません。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Git will remember your sign-in in this computer&apos;s keychain (%1). Notepatra never stores passwords or tokens itself.</source>
        <translation>Git はこのコンピューターのキーチェーン (%1) にサインイン情報を記憶します。Notepatra 自体がパスワードやトークンを保存することはありません。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Put back the previous sign-in setting.</source>
        <translation>以前のサインイン設定に戻します。</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Save sign-in in keychain</source>
        <translation>キーチェーンにサインインを保存</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Couldn&apos;t save your sign-in to this computer&apos;s keychain. Your token is still remembered in memory until you quit Notepatra.</source>
        <translation>このコンピューターのキーチェーンにサインインを保存できませんでした。Notepatra を終了するまでメモリ内に記憶されます。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Git saved your sign-in for %1 in this computer&apos;s keychain. Notepatra never stores passwords or tokens itself.</source>
        <translation>Git が %1 のサインインをこのコンピューターのキーチェーンに保存しました。Notepatra 自身がパスワードやトークンを保存することはありません。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Let ssh choose the SSH key</source>
        <translation>SSH キーの選択を ssh に任せる</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Use the SSH key %1</source>
        <translation>SSH キー %1 を使用</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>%1 isn&apos;t an SSH private key.</source>
        <translation>%1 は SSH 秘密鍵ではありません。</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>Choosing the SSH key</source>
        <translation>SSH キーを選択しています</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>ssh chooses the key again for this repository: ssh-agent, ~/.ssh/config, then the usual key files.</source>
        <translation>このリポジトリでは再び ssh がキーを選びます: ssh-agent、~/.ssh/config、次に通常のキーファイルの順です。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>This repository signs in to servers with the SSH key %1, in Notepatra and in your terminal. If the key has a passphrase, Notepatra asks for it when it connects.</source>
        <translation>このリポジトリは、Notepatra でもターミナルでも、SSH キー %1 でサーバーにサインインします。キーにパスフレーズがある場合は、接続時に Notepatra が尋ねます。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Put back the previous SSH key setting.</source>
        <translation>以前の SSH キー設定に戻します。</translation>
    </message>
    <message>
        <location filename="../src/git_engine_extra.cpp" line="-94"/>
        <source>Apply stash %1 (keep it)</source>
        <translation>スタッシュ %1 を適用 (残しておく)</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Put your files back as before the apply (the stash stays in the list).</source>
        <translation>ファイルを適用前の状態に戻します (スタッシュは一覧に残ります)。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Apply stash</source>
        <translation>スタッシュを適用</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Brought the stashed changes back into your files. The stash is still in the list.</source>
        <translation>スタッシュした変更をファイルに戻しました。スタッシュは一覧に残っています。</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Pull (Get latest, fast-forward only)</source>
        <translation>プル (最新を取得、早送りのみ)</translation>
    </message>
    <message>
        <location line="+38"/>
        <source>Your branch and the server&apos;s branch have both moved on, so a fast-forward isn&apos;t possible. Nothing changed. Pull with a merge to combine them.</source>
        <translation>手元のブランチとサーバーのブランチの両方が先に進んでいるため、早送りできません。何も変更されていません。両者を統合するには、マージ付きでプルしてください。</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Moved %1 forward to the server&apos;s latest commit.</source>
        <translation>%1 をサーバーの最新コミットまで進めました。</translation>
    </message>
    <message>
        <location line="+27"/>
        <location filename="../src/git_engine_undo.cpp" line="+295"/>
        <source>Switch to a branch first.</source>
        <translation>先にブランチに切り替えてください。</translation>
    </message>
    <message>
        <location line="+5"/>
        <location filename="../src/git_engine_undo.cpp" line="+9"/>
        <source>Select the commits to change.</source>
        <translation>変更するコミットを選択してください。</translation>
    </message>
    <message>
        <location line="+34"/>
        <location filename="../src/git_engine_undo.cpp" line="+23"/>
        <source>Select a continuous run of commits that ends with the newest one.</source>
        <translation>最新のコミットで終わる、連続したコミットを選択してください。</translation>
    </message>
    <message>
        <location line="+14"/>
        <location filename="../src/git_engine_undo.cpp" line="+14"/>
        <source>These commits include a merge. Rewriting merges isn&apos;t supported; pick newer commits.</source>
        <translation>これらのコミットにはマージが含まれています。マージの書き換えには対応していないため、より新しいコミットを選んでください。</translation>
    </message>
    <message>
        <location line="+28"/>
        <location filename="../src/git_engine_undo.cpp" line="+62"/>
        <source>A squashed commit needs a kept commit before it to join.</source>
        <translation>スカッシュするコミットの前には、統合先となる残すコミットが必要です。</translation>
    </message>
    <message>
        <location line="+9"/>
        <location filename="../src/git_engine_undo.cpp" line="+12"/>
        <source>Write the new message for %1.</source>
        <translation>%1 の新しいメッセージを書いてください。</translation>
    </message>
    <message>
        <location line="+8"/>
        <location filename="../src/git_engine_undo.cpp" line="+10"/>
        <source>The very first commit can&apos;t be split.</source>
        <translation>最初のコミットは分割できません。</translation>
    </message>
    <message>
        <location line="+20"/>
        <location filename="../src/git_engine_undo.cpp" line="+20"/>
        <source>At least one commit must stay.</source>
        <translation>少なくとも 1 つのコミットを残す必要があります。</translation>
    </message>
    <message numerus="yes">
        <location line="+21"/>
        <source>%n commit(s) after the rewrite.</source>
        <translation>
            <numerusform>書き換え後のコミット数: %n。</numerusform>
        </translation>
    </message>
    <message>
        <location filename="../src/git_engine_undo.cpp" line="-1447"/>
        <source>The previous branch had no commits yet, so Notepatra can&apos;t switch back to it.</source>
        <translation>以前のブランチにはまだコミットがなかったため、Notepatra はそのブランチに切り替えて戻ることができません。</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Switching back</source>
        <translation>切り替えて戻しています</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Already back at %1.</source>
        <translation>すでに %1 に戻っています。</translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+250"/>
        <source>Switch back to %1 first, then Undo.</source>
        <translation>先に %1 に切り替えて戻してから、[元に戻す] を実行してください。</translation>
    </message>
    <message>
        <location line="-245"/>
        <source>The branch has moved since (newer commits). Undo the newer actions first.</source>
        <translation>その後ブランチが進んでいます (新しいコミットがあります)。先に新しい操作を元に戻してください。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>These commits are already on the server, so they can&apos;t be taken back quietly. Use Revert instead.</source>
        <translation>これらのコミットはすでにサーバーにあるため、こっそり取り消すことはできません。代わりにリバートを使ってください。</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Moving back</source>
        <translation>戻しています</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Moved back, but couldn&apos;t put your staged changes back: %1</source>
        <translation>戻しましたが、ステージ済みの変更を元に戻せませんでした: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Moved %1 back to %2. Uncommitted work was kept.</source>
        <translation>%1 を %2 まで戻しました。コミットしていない作業は保持されています。</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Restoring settings</source>
        <translation>設定を復元しています</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Put the previous settings back.</source>
        <translation>以前の設定に戻します。</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Putting the staged changes back</source>
        <translation>ステージ済みの変更を元に戻しています</translation>
    </message>
    <message>
        <location line="+45"/>
        <source>History is back, but some of your changes couldn&apos;t be put back from the safety copy (%1): %2</source>
        <translation>履歴は元に戻りましたが、一部の変更を安全コピー (%1) から復元できませんでした: %2</translation>
    </message>
    <message numerus="yes">
        <location line="+14"/>
        <source>%n file(s) have conflicts. Fix them, mark them resolved, then Continue. Or Abort / Undo to go back.</source>
        <translation>
            <numerusform>%n 個のファイルに競合があります。修正して解決済みにしてから [続行] を押してください。元に戻るには [中止] または [元に戻す] を押します。</numerusform>
        </translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Stopped at %1 so you can split it: its changes are now unstaged. Stage and commit them in parts, then Continue.</source>
        <translation>分割できるよう %1 で停止しました。その変更は現在ステージされていません。何回かに分けてステージしてコミットしてから、[続行] を押してください。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>The rewrite is paused. Continue when ready, or Abort.</source>
        <translation>書き換えは一時停止中です。準備ができたら [続行] を、または [中止] を押してください。</translation>
    </message>
    <message>
        <location line="+36"/>
        <source>Choose how to undo this: %1.</source>
        <translation>元に戻す方法を選んでください: %1。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>%1: %2 Confirm to go ahead.</source>
        <translation>%1: %2 続行するには確認してください。</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>An undo can&apos;t be undone from here; do the action again if you need it.</source>
        <translation>元に戻した操作は、ここからさらに元に戻すことはできません。必要であれば、もう一度その操作を行ってください。</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>The branch has moved since this commit. Undo the newer actions first.</source>
        <translation>このコミット以降にブランチが進んでいます。先に新しい操作を元に戻してください。</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>This commit is already on the server, so it can&apos;t be taken back quietly. Use Revert to undo it with a new commit.</source>
        <translation>このコミットはすでにサーバーにあるため、こっそり取り消すことはできません。リバートを使って、新しいコミットで打ち消してください。</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Undo commit</source>
        <translation>コミットを元に戻す</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Took the commit back. Its changes are staged, so nothing is lost.</source>
        <translation>コミットを取り消しました。変更はステージされているので、何も失われていません。</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Putting the staging back</source>
        <translation>ステージを元に戻しています</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+43"/>
        <source>Your files, staging and branch are back as they were before the restore.</source>
        <translation>ファイル、ステージ、ブランチは復元前の状態に戻りました。</translation>
    </message>
    <message>
        <location line="-36"/>
        <source>Another %1 is in progress now, not the one this entry started. Finish or abort it first.</source>
        <translation>現在、この項目が開始したものとは別の %1 が進行中です。先にそれを完了または中止してください。</translation>
    </message>
    <message>
        <location line="+9"/>
        <location line="+921"/>
        <location line="+17"/>
        <source>Abort</source>
        <translation>中止</translation>
    </message>
    <message>
        <location line="-915"/>
        <source>Going back before the saved version</source>
        <translation>保存したバージョンより前に戻しています</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Another rebase is in progress now, not this rewrite. Finish or abort it first.</source>
        <translation>現在、この書き換えとは別のリベースが進行中です。先にそれを完了または中止してください。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Abort the rewrite</source>
        <translation>書き換えを中止</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Stopped the rewrite; history is as before.</source>
        <translation>書き換えを中止しました。履歴は以前のままです。</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>History is back as it was before the rewrite (%1).</source>
        <translation>履歴は書き換え前の状態に戻りました (%1)。</translation>
    </message>
    <message>
        <location line="+12"/>
        <location line="+44"/>
        <source>Switched back, but couldn&apos;t restore your changes: %1</source>
        <translation>切り替えて戻しましたが、変更を復元できませんでした: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Switched back.</source>
        <translation>切り替えて戻しました。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Branch %1 has new commits since; delete it yourself if you mean to.</source>
        <translation>ブランチ %1 にはその後新しいコミットがあります。削除したい場合はご自身で削除してください。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Branch %1 is already gone.</source>
        <translation>ブランチ %1 はすでにありません。</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Deleted branch %1 again.</source>
        <translation>ブランチ %1 を再び削除しました。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Renaming back</source>
        <translation>名前を元に戻しています</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Branch is called %1 again.</source>
        <translation>ブランチの名前は再び %1 になりました。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>A branch named %1 exists again, so it wasn&apos;t replaced.</source>
        <translation>%1 という名前のブランチが再び存在するため、置き換えませんでした。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Branch %1 is back at %2.</source>
        <translation>ブランチ %1 は %2 に戻りました。</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Couldn&apos;t restore the staging area: %1</source>
        <translation>ステージングエリアを復元できませんでした: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The staging area is back as it was.</source>
        <translation>ステージングエリアは元の状態に戻りました。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>The branch has moved since. Switch back to the commit you were on (%1) first.</source>
        <translation>その後ブランチが進んでいます。先に元のコミット (%1) に切り替えて戻してください。</translation>
    </message>
    <message>
        <location line="+23"/>
        <location line="+158"/>
        <source>Couldn&apos;t restore the files: %1</source>
        <translation>ファイルを復元できませんでした: %1</translation>
    </message>
    <message>
        <location line="-155"/>
        <source>Brought the discarded changes back.</source>
        <translation>破棄した変更を復元しました。</translation>
    </message>
    <message>
        <location line="+14"/>
        <location line="+120"/>
        <source>The branch has moved since. Undo the newer actions first.</source>
        <translation>その後ブランチが進んでいます。先に新しい操作を元に戻してください。</translation>
    </message>
    <message>
        <location line="-96"/>
        <source>Undo reset</source>
        <translation>リセットを元に戻す</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Moved back, but couldn&apos;t restore your changes: %1</source>
        <translation>戻しましたが、変更を復元できませんでした: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The branch is back at %1.</source>
        <translation>ブランチは %1 に戻りました。</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>That stash is gone, so there is nothing to bring back.</source>
        <translation>そのスタッシュはもうないため、復元するものはありません。</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Bringing the stash back</source>
        <translation>スタッシュを復元しています</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Your files were left as they were; the stash is still there.</source>
        <translation>ファイルはそのままです。スタッシュも残っています。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Your files could not be put back (%1); the safety copy has them.</source>
        <translation>ファイルを元に戻せませんでした (%1)。安全コピーに残っています。</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Your stashed changes are back in your files, but not staged: what was staged no longer fits. A copy of the stash is kept (%1).</source>
        <translation>スタッシュした変更はファイルに戻りましたが、ステージはされていません。以前ステージされていた内容が合わなくなったためです。スタッシュのコピーは保持されています (%1)。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Your stashed changes are back in your files.</source>
        <translation>スタッシュした変更はファイルに戻りました。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The stash had been removed from the list outside Notepatra; it was brought back from the copy Notepatra keeps.</source>
        <translation>スタッシュは Notepatra の外部で一覧から削除されていましたが、Notepatra が保持しているコピーから復元しました。</translation>
    </message>
    <message>
        <location line="+15"/>
        <location line="+27"/>
        <source>Putting the stash back</source>
        <translation>スタッシュを元に戻しています</translation>
    </message>
    <message>
        <location line="-6"/>
        <source>The changes are back in the stash and your files are as before.</source>
        <translation>変更はスタッシュに戻り、ファイルは以前の状態になりました。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>The stash is back (at the top of the list).</source>
        <translation>スタッシュが戻りました (一覧の先頭)。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The merge (or rebase, cherry-pick, revert) is finished, so the conflict can&apos;t come back.</source>
        <translation>マージ (またはリベース、チェリーピック、リバート) は完了しているため、競合を元に戻すことはできません。</translation>
    </message>
    <message>
        <location line="+49"/>
        <source>Putting the conflict back</source>
        <translation>競合を元に戻しています</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Marked as conflicted again; the files are as you left them.</source>
        <translation>再び競合状態にしました。ファイルはそのままです。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The conflict is back, with the file as it was before.</source>
        <translation>競合が戻り、ファイルも以前の状態に戻りました。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Tag %1 has changed since; it was left alone.</source>
        <translation>タグ %1 はその後変更されているため、そのままにしました。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Deleted tag %1 again.</source>
        <translation>タグ %1 を再び削除しました。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>A tag named %1 exists again, so it wasn&apos;t replaced.</source>
        <translation>%1 という名前のタグが再び存在するため、置き換えませんでした。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Tag %1 is back.</source>
        <translation>タグ %1 が戻りました。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Deleting the tag from the server</source>
        <translation>サーバーからタグを削除しています</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Deleted tag %1 from %2.</source>
        <translation>%2 からタグ %1 を削除しました。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Server %1 is removed again.</source>
        <translation>サーバー %1 を再び削除しました。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>A server named %1 exists again, so it was left alone.</source>
        <translation>%1 という名前のサーバーが再び存在するため、そのままにしました。</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Adding server %1 back</source>
        <translation>サーバー %1 を追加し直しています</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Server %1 is back with its settings.</source>
        <translation>サーバー %1 が設定ごと戻りました。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Renaming the server back</source>
        <translation>サーバーの名前を元に戻しています</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Server is called %1 again.</source>
        <translation>サーバーの名前は再び %1 になりました。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Restoring the address</source>
        <translation>アドレスを元に戻しています</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>%1 points to %2 again.</source>
        <translation>%1 は再び %2 を指しています。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Uploading the branch again</source>
        <translation>ブランチを再アップロードしています</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Branch %1 is back on %2.</source>
        <translation>ブランチ %1 が %2 に戻りました。</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Moving the server back</source>
        <translation>サーバーを元に戻しています</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Deleted %1 from %2.</source>
        <translation>%2 から %1 を削除しました。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>%1 on %2 is back at %3. Your local branch still has the commits; Reset it too if you want them gone here.</source>
        <translation>%2 の %1 は %3 に戻りました。ローカルブランチにはまだそのコミットがあります。手元からも消したい場合は、ローカルブランチもリセットしてください。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Switch to %1 first, then Undo.</source>
        <translation>先に %1 に切り替えてから、[元に戻す] を実行してください。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>The upload contains a merge, which can&apos;t be reverted in one step. Revert the merge commit from History instead.</source>
        <translation>アップロードした内容にはマージが含まれており、一度にリバートすることはできません。代わりに [履歴] からマージコミットをリバートしてください。</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>You have unsaved changes in files the upload changed (%1). Commit (Save version), stash or discard them first, then Undo.</source>
        <translation>アップロードで変更されたファイルに未保存の変更があります (%1)。先にコミット (バージョンを保存)、スタッシュ、または破棄してから、[元に戻す] を実行してください。</translation>
    </message>
    <message>
        <location line="+35"/>
        <source>The revert commits are made locally; push again when ready.</source>
        <translation>リバートのコミットはローカルに作成されました。準備ができたら再度プッシュしてください。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Made commits that undo the upload and pushed them. History is kept.</source>
        <translation>アップロードを打ち消すコミットを作成してプッシュしました。履歴は残っています。</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>%1 has moved again since; undo the newer actions first.</source>
        <translation>その後 %1 は再び進んでいます。先に新しい操作を元に戻してください。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>%1 has commits that are already on the server. Use Revert instead.</source>
        <translation>%1 には、すでにサーバーにあるコミットが含まれています。代わりにリバートを使ってください。</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Restoring %1</source>
        <translation>%1 を復元しています</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Branches and tags are back as they were before the command.</source>
        <translation>ブランチとタグはコマンド実行前の状態に戻りました。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Unknown undo kind %1.</source>
        <translation>不明な元に戻す操作の種類 %1 です。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Undo: %1</source>
        <translation>元に戻す: %1</translation>
    </message>
    <message numerus="yes">
        <location line="+48"/>
        <source>%n file(s) you had deleted are back and were kept, as they have changed since or couldn&apos;t be removed: %1</source>
        <translation>
            <numerusform>削除した %n 個のファイルが戻り、そのまま残されています。その後変更されたか、削除できなかったためです: %1</numerusform>
        </translation>
    </message>
    <message>
        <location line="+18"/>
        <location line="+65"/>
        <source>Continue</source>
        <translation>続行</translation>
    </message>
    <message>
        <location line="-60"/>
        <location line="+129"/>
        <source>Nothing is in progress.</source>
        <translation>進行中の操作はありません。</translation>
    </message>
    <message numerus="yes">
        <location line="-102"/>
        <source>%n file(s) still have conflicts. Resolve them first.</source>
        <translation>
            <numerusform>%n 個のファイルにまだ競合があります。先に解決してください。</numerusform>
        </translation>
    </message>
    <message>
        <location line="+51"/>
        <source>Abort and go back to how things were.</source>
        <translation>中止して元の状態に戻ります。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Finished. %1 is at %2.</source>
        <translation>完了しました。%1 は %2 にあります。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>This was started outside Notepatra, so the starting point isn&apos;t known.</source>
        <translation>これは Notepatra の外部で開始されたため、開始点がわかりません。</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Go back to %1, before it all started.</source>
        <translation>すべてが始まる前の %1 に戻ります。</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>Stopped and went back to how things were before.</source>
        <translation>停止して以前の状態に戻りました。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>An abort can&apos;t be undone, but a safety copy of your files was saved (%1).</source>
        <translation>中止は元に戻せませんが、ファイルの安全コピーが保存されています (%1)。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>nothing to save</source>
        <translation>保存するものはありません</translation>
    </message>
    <message numerus="yes">
        <location line="+10"/>
        <source>Rewrite history (%n commit(s))</source>
        <translation>
            <numerusform>履歴を書き換え (%n 個のコミット)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+58"/>
        <source>%n of these commits are already on the server. Rewriting them changes history that others may have. Use Revert instead, or confirm to rewrite (you&apos;ll need to push with force-with-lease afterwards).</source>
        <translation>
            <numerusform>これらのコミットのうち %n 個はすでにサーバーにあります。書き換えると、他の人が持っている可能性のある履歴が変わります。代わりにリバートを使うか、確認して書き換えてください (後で force-with-lease でプッシュする必要があります)。</numerusform>
        </translation>
    </message>
    <message>
        <location line="+88"/>
        <location line="+15"/>
        <source>Couldn&apos;t prepare the rewrite: %1</source>
        <translation>書き換えを準備できませんでした: %1</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>Put history back as it was before the rewrite (%1).</source>
        <translation>履歴を書き換え前の状態に戻します (%1)。</translation>
    </message>
    <message>
        <location line="+15"/>
        <location line="+33"/>
        <location line="+21"/>
        <source>Rewrite</source>
        <translation>書き換え</translation>
    </message>
    <message>
        <location line="-52"/>
        <location line="+56"/>
        <source>The rewrite didn&apos;t start; nothing changed.</source>
        <translation>書き換えは開始されませんでした。何も変更されていません。</translation>
    </message>
    <message>
        <location line="-42"/>
        <source>Your uncommitted changes are safe in the newest stash entry; apply it to get them back.</source>
        <translation>コミットしていない変更は、最新のスタッシュ項目に安全に保存されています。適用すると取り戻せます。</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>The rewrite couldn&apos;t go through, so everything is back as it was.</source>
        <translation>書き換えを完了できなかったため、すべて元の状態に戻しました。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The rewrite was taken back; nothing changed.</source>
        <translation>書き換えは取り消されました。何も変更されていません。</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Rewrote the history of %1. These commits were on the server, so push with force-with-lease to update it. Undo restores the old history.</source>
        <translation>%1 の履歴を書き換えました。これらのコミットはサーバーにあったため、force-with-lease でプッシュしてサーバーを更新してください。[元に戻す] で以前の履歴を復元できます。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Rewrote the history of %1. Undo restores the old history.</source>
        <translation>%1 の履歴を書き換えました。[元に戻す] で以前の履歴を復元できます。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Rewrote history, but your uncommitted changes conflicted when put back. They are safe in the stash.</source>
        <translation>履歴を書き換えましたが、コミットしていない変更を戻す際に競合が発生しました。変更はスタッシュに安全に保存されています。</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Switched from %1 to %2.</source>
        <translation>%1 から %2 に切り替えました。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Created tag %1.</source>
        <translation>タグ %1 を作成しました。</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Created branch %1.</source>
        <translation>ブランチ %1 を作成しました。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Deleted tag %1.</source>
        <translation>タグ %1 を削除しました。</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Deleted branch %1.</source>
        <translation>ブランチ %1 を削除しました。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Moved %1 from %2 to %3.</source>
        <translation>%1 を %2 から %3 に移動しました。</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Ran in terminal: %1</source>
        <translation>ターミナルで実行: %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Interrupted: %1</source>
        <translation>中断: %1</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Notepatra couldn&apos;t see the repository before and after.</source>
        <translation>Notepatra は実行前後のリポジトリの状態を確認できませんでした。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>This command didn&apos;t move any branch or tag, so there is nothing Notepatra can undo for it. File changes are in Changes.</source>
        <translation>このコマンドはブランチもタグも移動しなかったため、Notepatra が元に戻せるものはありません。ファイルの変更は [変更] に表示されます。</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Put branches and tags back as they were before the command.</source>
        <translation>ブランチとタグをコマンド実行前の状態に戻します。</translation>
    </message>
</context>
<context>
    <name>GitHistoryModel</name>
    <message>
        <location filename="../src/git_history_model.cpp" line="+290"/>
        <source>Message</source>
        <translation>メッセージ</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Author</source>
        <translation>作成者</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Date</source>
        <translation>日付</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Commit</source>
        <translation>コミット</translation>
    </message>
</context>
<context>
    <name>GitHost</name>
    <message>
        <location filename="../src/git_host.cpp" line="+111"/>
        <source>This computer</source>
        <translation>このコンピューター</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Git server</source>
        <translation>Git サーバー</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>a folder on this computer</source>
        <translation>このコンピューター上のフォルダー</translation>
    </message>
</context>
<context>
    <name>GitHttpAuthDialog</name>
    <message>
        <location filename="../src/gittool_dialogs.cpp" line="+577"/>
        <source>Sign in to %1</source>
        <translation>%1 にサインイン</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Git server</source>
        <translation>Git サーバー</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Enter your user name and personal access token (or password) for %1.</source>
        <translation>%1 のユーザー名と個人用アクセストークン（またはパスワード）を入力してください。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Enter your user name and personal access token (or password) for %1 (%2).</source>
        <translation>%1（%2）のユーザー名と個人用アクセストークン（またはパスワード）を入力してください。</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>User name</source>
        <translation>ユーザー名</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>optional (%1)</source>
        <translation>任意（%1）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>User name:</source>
        <translation>ユーザー名:</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Access token or password</source>
        <translation>アクセストークンまたはパスワード</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Personal access token or password</source>
        <translation>個人用アクセストークンまたはパスワード</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show</source>
        <translation>表示</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show the token as you type it.</source>
        <translation>入力中のトークンを表示します。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Access token:</source>
        <translation>アクセストークン:</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Open %1&apos;s Access Tokens page</source>
        <translation>%1 のアクセストークンページを開く</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Remember it until I quit Notepatra (kept in memory only, never saved)</source>
        <translation>Notepatra を終了するまで記憶する（メモリのみ、保存されません）</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Fetch, Pull and Push won&apos;t ask again until you quit. Quitting forgets it.</source>
        <translation>終了するまで Fetch・Pull・Push で再度尋ねません。終了すると忘れます。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Save in this computer&apos;s keychain (git credential manager)</source>
        <translation>このコンピューターのキーチェーンに保存する（git 資格情報マネージャー）</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Hands the token to your system&apos;s git credential manager after sign-in succeeds. Notepatra never writes tokens to disk itself.</source>
        <translation>サインイン成功後にトークンをシステムの git 資格情報マネージャーに渡します。Notepatra 自身がディスクに書き込むことはありません。</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Cancel</source>
        <translation>キャンセル</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Don&apos;t sign in: this connection fails.</source>
        <translation>サインインしない：この接続は失敗します。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sign in</source>
        <translation>サインイン</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Hand this user name and token to git for this connection.</source>
        <translation>この接続のためにユーザー名とトークンを git に渡します。</translation>
    </message>
    <message>
        <location line="+33"/>
        <source>Paste your personal access token (or type your password).</source>
        <translation>個人用アクセストークンを貼り付けるか、パスワードを入力してください。</translation>
    </message>
</context>
<context>
    <name>GitMergeDialog</name>
    <message>
        <location line="+474"/>
        <source>Couldn&apos;t see what %1 brings in: %2</source>
        <translation>%1 で取り込まれる内容を確認できませんでした: %2</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Nothing to bring in: %1 already has everything in %2.</source>
        <translation>取り込むものはありません。%1 には %2 の内容がすべて含まれています。</translation>
    </message>
    <message numerus="yes">
        <location line="+9"/>
        <source>This brings in more than %n commit(s), the newest first:</source>
        <translation>
            <numerusform>%n 個を超えるコミットを取り込みます（新しい順）:</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>This brings in %n commit(s):</source>
        <translation>
            <numerusform>%n 個のコミットを取り込みます:</numerusform>
        </translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Merge a branch</source>
        <translation>ブランチをマージ</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Bring changes into &lt;b&gt;%1&lt;/b&gt; from:</source>
        <translation>&lt;b&gt;%1&lt;/b&gt; に取り込む変更の取得元:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Branch to merge</source>
        <translation>マージするブランチ</translation>
    </message>
    <message>
        <location line="+15"/>
        <location line="+5"/>
        <source>Looking at what %1 brings in...</source>
        <translation>%1 で取り込まれる内容を確認しています...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Git joins the two lines of work. If both changed the same lines you choose which to keep, and Undo puts things back.</source>
        <translation>Git は 2 つの作業の流れを統合します。両方で同じ行が変更されている場合はどちらを残すかを選べます。[元に戻す] で元の状態に戻せます。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Cancel</source>
        <translation>キャンセル</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Merge</source>
        <translation>マージ</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Bring the chosen branch&apos;s commits into yours. Undo in Activity takes the merge back.</source>
        <translation>選んだブランチのコミットを現在のブランチに取り込みます。[アクティビティ] の [元に戻す] でマージを取り消せます。</translation>
    </message>
</context>
<context>
    <name>GitOfficeDiff</name>
    <message numerus="yes">
        <location filename="../src/git_office_diff.cpp" line="+40"/>
        <source>[%n more character(s) not shown]</source>
        <translation>
            <numerusform>[ほか %n 文字は表示されていません]</numerusform>
        </translation>
    </message>
    <message>
        <location line="+84"/>
        <source>Cell</source>
        <translation>セル</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Before</source>
        <translation>変更前</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>After</source>
        <translation>変更後</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Change</source>
        <translation>変更</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>edited</source>
        <translation>編集</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>added</source>
        <translation>追加</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>removed</source>
        <translation>削除</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>new sheet</source>
        <translation>新しいシート</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>sheet removed</source>
        <translation>シートを削除</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>no cell changed</source>
        <translation>変更されたセルなし</translation>
    </message>
    <message numerus="yes">
        <location line="+0"/>
        <source>%n cell(s) changed</source>
        <translation>
            <numerusform>%n 個のセルが変更</numerusform>
        </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>tab moved, %1</source>
        <translation>タブを移動、%1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>renamed, %1</source>
        <translation>名前を変更、%1</translation>
    </message>
    <message numerus="yes">
        <location line="+24"/>
        <source>%n more changed cell(s) in this sheet are not shown.</source>
        <translation>
            <numerusform>このシートでは、ほかに変更された %n 個のセルは表示されていません。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+8"/>
        <source>%n cell(s) changed in this version.</source>
        <translation>
            <numerusform>このバージョンでは %n 個のセルが変更されました。</numerusform>
        </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No cell changed; the sheet tabs were reordered.</source>
        <translation>変更されたセルはありません。シートのタブの順序が変更されました。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No cell changed.</source>
        <translation>変更されたセルはありません。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Compares cell values and formulas. Formatting, comments, charts, merged cells and whether a sheet is hidden are not compared; dates show as the number stored in the file.</source>
        <translation>セルの値と数式を比較します。書式、コメント、グラフ、結合セル、シートの表示/非表示は比較しません。日付はファイルに保存されている数値として表示されます。</translation>
    </message>
    <message numerus="yes">
        <location line="+14"/>
        <source>%n more sheet(s) are not shown.</source>
        <translation>
            <numerusform>ほかに %n 個のシートは表示されていません。</numerusform>
        </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Showing %1 of %2 changed cells.</source>
        <translation>変更された %2 個のセルのうち %1 個を表示しています。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>heading %1</source>
        <translation>見出し %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>list item</source>
        <translation>リスト項目</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>table row</source>
        <translation>表の行</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>body text</source>
        <translation>本文</translation>
    </message>
    <message>
        <location line="+71"/>
        <source>(was %1)</source>
        <translation>(変更前: %1)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>No paragraph changed.</source>
        <translation>変更された段落はありません。</translation>
    </message>
    <message numerus="yes">
        <location line="+0"/>
        <source>%n paragraph(s) changed.</source>
        <translation>
            <numerusform>%n 個の段落が変更されました。</numerusform>
        </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Compares the body text: paragraphs, headings, lists, tables and text boxes. Headers, footers, footnotes, endnotes, comments and formatting are not compared.</source>
        <translation>本文 (段落、見出し、リスト、表、テキストボックス) を比較します。ヘッダー、フッター、脚注、文末脚注、コメント、書式は比較しません。</translation>
    </message>
    <message numerus="yes">
        <location line="+47"/>
        <source>... %n unchanged paragraph(s) ...</source>
        <translation>
            <numerusform>... 変更のない段落 %n 個 ...</numerusform>
        </translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Showing %1 of %2 changed paragraphs.</source>
        <translation>変更された %2 個の段落のうち %1 個を表示しています。</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>One version is a spreadsheet and the other a text document, so they can&apos;t be compared.</source>
        <translation>一方のバージョンはスプレッドシート、もう一方は文書のため、比較できません。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The file is empty.</source>
        <translation>ファイルは空です。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The file is protected with a password, so its contents can&apos;t be compared.</source>
        <translation>ファイルはパスワードで保護されているため、内容を比較できません。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>This is an old-style .xls or .doc file. Only .xlsx, .ods, .docx and .odt can be compared.</source>
        <translation>これは古い形式の .xls または .doc ファイルです。比較できるのは .xlsx、.ods、.docx、.odt のみです。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The file isn&apos;t a Word, Excel or OpenDocument file.</source>
        <translation>このファイルは Word、Excel、OpenDocument のいずれのファイルでもありません。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>This kind of Office file can&apos;t be compared yet.</source>
        <translation>この種類の Office ファイルはまだ比較できません。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The file is too large to compare here.</source>
        <translation>ファイルが大きすぎるため、ここでは比較できません。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The file is damaged or not a valid Office file.</source>
        <translation>ファイルが破損しているか、有効な Office ファイルではありません。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The file couldn&apos;t be compared.</source>
        <translation>ファイルを比較できませんでした。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Old version: %1</source>
        <translation>古いバージョン: %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>New version: %1</source>
        <translation>新しいバージョン: %1</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>New binary file, %1 bytes.</source>
        <translation>新しいバイナリファイル、%1 バイト。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Binary file deleted (it had %1 bytes).</source>
        <translation>バイナリファイルが削除されました (%1 バイトでした)。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Binary file changed: %1 bytes before, %2 bytes now.</source>
        <translation>バイナリファイルが変更されました: 変更前 %1 バイト、現在 %2 バイト。</translation>
    </message>
</context>
<context>
    <name>GitPassphraseDialog</name>
    <message>
        <location filename="../src/gittool_dialogs.cpp" line="-805"/>
        <source>Unlock SSH key</source>
        <translation>SSH キーのロックを解除</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Your SSH key is locked with a passphrase. Type it so git can sign in to the server.</source>
        <translation>SSH キーはパスフレーズでロックされています。git がサーバーにサインインできるよう、パスフレーズを入力してください。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Your SSH key is locked with a passphrase. Type it so git can sign in to the server (%1).</source>
        <translation>SSH キーはパスフレーズでロックされています。git がサーバーにサインインできるよう、パスフレーズを入力してください (%1)。</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Passphrase:</source>
        <translation>パスフレーズ:</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Passphrase</source>
        <translation>パスフレーズ</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Show</source>
        <translation>表示</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show the passphrase as you type it.</source>
        <translation>入力中のパスフレーズを表示します。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Remember it until I quit Notepatra (kept in memory only, never saved)</source>
        <translation>Notepatra を終了するまで記憶する (メモリ内にのみ保持し、保存しません)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Fetch, Pull and Push won&apos;t ask again until you quit. Quitting forgets it.</source>
        <translation>終了するまで、フェッチ、プル、プッシュで再び尋ねることはありません。終了すると忘れます。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>This key&apos;s older file format can&apos;t be checked here: if the passphrase is wrong, ssh asks again.</source>
        <translation>このキーは古いファイル形式のため、ここでは確認できません: パスフレーズが間違っている場合は、ssh が再度尋ねます。</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Cancel</source>
        <translation>キャンセル</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Don&apos;t unlock the key: this connection fails.</source>
        <translation>キーのロックを解除しません: この接続は失敗します。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Unlock</source>
        <translation>ロック解除</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Check the passphrase and hand it to ssh for this connection.</source>
        <translation>パスフレーズを確認し、この接続のために ssh に渡します。</translation>
    </message>
    <message>
        <location line="+35"/>
        <source>Type the key&apos;s passphrase.</source>
        <translation>キーのパスフレーズを入力してください。</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>That passphrase doesn&apos;t unlock this key. Check it (Caps Lock?) and try again.</source>
        <translation>このパスフレーズではキーのロックを解除できません。確認して (Caps Lock がオンになっていませんか?)、もう一度お試しください。</translation>
    </message>
</context>
<context>
    <name>GitResetDialog</name>
    <message>
        <location line="+1148"/>
        <source>Reset to %1</source>
        <translation>%1 にリセット</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Move &lt;b&gt;%1&lt;/b&gt; back to commit %2. Commits after it leave the branch (Undo brings them back).</source>
        <translation>&lt;b&gt;%1&lt;/b&gt; をコミット %2 まで戻します。それ以降のコミットはブランチから外れます ([元に戻す] で復元できます)。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Soft: keep the changes, ready to commit again</source>
        <translation>ソフト: 変更を残し、再コミットできる状態にする</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Mixed: keep the changes as unsaved edits</source>
        <translation>ミックス: 変更を未保存の編集として残す</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Hard: throw the changes away</source>
        <translation>ハード: 変更を破棄する</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Hard reset also throws away every change you have not committed. Those can&apos;t be brought back.</source>
        <translation>ハードリセットでは、コミットしていない変更もすべて破棄されます。それらは復元できません。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Cancel</source>
        <translation>キャンセル</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reset</source>
        <translation>リセット</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Move your branch to this commit as chosen above. A copy of your files is kept, so Undo in Activity brings them back.</source>
        <translation>上で選んだ方法で、ブランチをこのコミットに移動します。ファイルのコピーが保存されるので、[アクティビティ] の [元に戻す] で復元できます。</translation>
    </message>
</context>
<context>
    <name>GitRewriteDialog</name>
    <message>
        <location line="-457"/>
        <location line="+52"/>
        <source>Reword</source>
        <translation>メッセージ変更</translation>
    </message>
    <message>
        <location line="-50"/>
        <location line="+51"/>
        <source>Squash</source>
        <translation>スカッシュ</translation>
    </message>
    <message>
        <location line="-49"/>
        <location line="+51"/>
        <source>Drop</source>
        <translation>削除</translation>
    </message>
    <message>
        <location line="-49"/>
        <location line="+50"/>
        <source>Split</source>
        <translation>分割</translation>
    </message>
    <message>
        <location line="-46"/>
        <location line="+41"/>
        <source>Keep</source>
        <translation>そのまま</translation>
    </message>
    <message>
        <location line="-33"/>
        <location line="+131"/>
        <location line="+274"/>
        <source>Rewrite history</source>
        <translation>履歴を書き換え</translation>
    </message>
    <message>
        <location line="-395"/>
        <source>Change the most recent commits on this branch. Nothing happens until you press Rewrite history, and the whole rewrite can be undone from the activity log.</source>
        <translation>このブランチの最近のコミットを変更します。[履歴を書き換え] を押すまでは何も起こりません。書き換え全体はアクティビティログから元に戻せます。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Commits (newest first)</source>
        <translation>コミット (新しい順)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Action</source>
        <translation>操作</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Commit</source>
        <translation>コミット</translation>
    </message>
    <message>
        <location line="+0"/>
        <location line="+274"/>
        <source>Message</source>
        <translation>メッセージ</translation>
    </message>
    <message>
        <location line="-272"/>
        <source>Commits to rewrite</source>
        <translation>書き換えるコミット</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Keep the commit as it is.</source>
        <translation>コミットをそのまま残します。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Change the commit&apos;s message.</source>
        <translation>コミットのメッセージを変更します。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Join the commit into the older one below it.</source>
        <translation>このコミットを、下にある古いコミットに統合します。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remove the commit and its changes.</source>
        <translation>コミットとその変更を削除します。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Stop at this commit with its changes unsaved, so you can save them as several commits, then press Continue.</source>
        <translation>このコミットで停止し、変更を未保存の状態にします。複数のコミットに分けて保存してから [続行] を押してください。</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Move up (newer)</source>
        <translation>上へ移動 (新しい側)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Move up</source>
        <translation>上へ移動</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Move down (older)</source>
        <translation>下へ移動 (古い側)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Move down</source>
        <translation>下へ移動</translation>
    </message>
    <message>
        <location line="+19"/>
        <location line="+6"/>
        <source>New message</source>
        <translation>新しいメッセージ</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Preview: the new history</source>
        <translation>プレビュー: 新しい履歴</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Preview of the new history</source>
        <translation>新しい履歴のプレビュー</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Rewrite anyway. I will force-push, and everyone else must fetch again.</source>
        <translation>それでも書き換えます。強制プッシュを行い、他の全員が再度フェッチする必要があることを理解しています。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Revert instead (safe)</source>
        <translation>代わりにリバート (安全)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Adds new commits that undo the dropped ones; nothing on the server is rewritten.</source>
        <translation>削除するコミットを打ち消す新しいコミットを追加します。サーバー上のものは何も書き換えられません。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Cancel</source>
        <translation>キャンセル</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Rewrite the commits as shown above. Undo in Activity puts the old history back.</source>
        <translation>上に表示されたとおりにコミットを書き換えます。[アクティビティ] の [元に戻す] で以前の履歴に戻せます。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>These commits are on a server. Tick the box to rewrite anyway, or use Revert.</source>
        <translation>これらのコミットはサーバーにあります。それでも書き換える場合はチェックボックスをオンにするか、リバートを使ってください。</translation>
    </message>
    <message>
        <location line="+45"/>
        <source>The oldest commit here has nothing older to join. Select one more commit below it in History first.</source>
        <translation>ここで最も古いコミットには、統合先となるさらに古いコミットがありません。先に [履歴] でその下のコミットをもう 1 つ選択してください。</translation>
    </message>
    <message>
        <location line="+112"/>
        <source>Message of the joined commit</source>
        <translation>統合したコミットのメッセージ</translation>
    </message>
    <message>
        <location line="+57"/>
        <source>%1  (split into several commits)</source>
        <translation>%1  (複数のコミットに分割)</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>... older history stays as it is</source>
        <translation>... それより古い履歴はそのまま</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Some of these commits are already on a server. Rewriting them means a force push, and anyone who has them must fetch again.</source>
        <translation>これらのコミットの一部はすでにサーバーにあります。書き換えると強制プッシュが必要になり、それらを持っている人は全員再度フェッチする必要があります。</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Rewriting...</source>
        <translation>書き換えています...</translation>
    </message>
</context>
<context>
    <name>GitSsh</name>
    <message>
        <location filename="../src/git_ssh.cpp" line="+737"/>
        <source>There is no server key to trust.</source>
        <translation>信頼するサーバーのキーがありません。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Couldn&apos;t create the folder %1.</source>
        <translation>フォルダー %1 を作成できませんでした。</translation>
    </message>
    <message>
        <location line="+17"/>
        <location line="+3"/>
        <source>Couldn&apos;t write %1: %2</source>
        <translation>%1 に書き込めませんでした: %2</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>That isn&apos;t an SSH address.</source>
        <translation>SSH のアドレスではありません。</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>ssh-keyscan wasn&apos;t found, so the server&apos;s key couldn&apos;t be read.</source>
        <translation>ssh-keyscan が見つからなかったため、サーバーのキーを読み取れませんでした。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>The server didn&apos;t answer with an SSH key. Check the address and your connection.</source>
        <translation>サーバーが SSH キーを返しませんでした。アドレスと接続を確認してください。</translation>
    </message>
</context>
<context>
    <name>GitSshKeyDialog</name>
    <message>
        <location filename="../src/gittool_dialogs.cpp" line="-953"/>
        <source>SSH key for this repository</source>
        <translation>このリポジトリの SSH キー</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Fetch, Pull and Push over SSH sign in with this key, here and in your terminal (git&apos;s core.sshCommand). You can undo the change in History.</source>
        <translation>SSH 経由のフェッチ、プル、プッシュは、ここでもターミナルでも、このキーでサインインします (git の core.sshCommand)。この変更は [履歴] で元に戻せます。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Cancel</source>
        <translation>キャンセル</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close without changing anything.</source>
        <translation>何も変更せずに閉じます。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Use this key</source>
        <translation>このキーを使用</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Save the choice in this repository&apos;s git settings.</source>
        <translation>選択内容をこのリポジトリの git 設定に保存します。</translation>
    </message>
</context>
<context>
    <name>GitSshKeyPicker</name>
    <message>
        <location line="-493"/>
        <source>SSH key:</source>
        <translation>SSH キー:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>SSH key</source>
        <translation>SSH キー</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The private key git signs in with. The list shows every key in %1; Browse picks one from anywhere else.</source>
        <translation>git がサインインに使う秘密鍵です。一覧には %1 にあるすべてのキーが表示されます。ほかの場所のキーは [参照] で選べます。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Browse...</source>
        <translation>参照...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Choose a private key file from anywhere on this computer.</source>
        <translation>このコンピューター上の任意の場所から秘密鍵ファイルを選びます。</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Make it private</source>
        <translation>非公開にする</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Lets only you read the key file (chmod 600). ssh refuses a key that other people on this computer can read.</source>
        <translation>キーファイルを自分だけが読み取れるようにします (chmod 600)。ssh は、このコンピューターのほかのユーザーが読み取れるキーを拒否します。</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>This folder doesn&apos;t keep file permissions (a USB stick or a shared drive?). Copy the key into %1 or another folder of yours, then choose it there.</source>
        <translation>このフォルダーはファイルのアクセス許可を保持しません (USB メモリや共有ドライブではありませんか?)。キーを %1 または自分の別のフォルダーにコピーしてから、そこで選んでください。</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Let ssh choose (ssh-agent, ~/.ssh/config, the usual key files)</source>
        <translation>ssh に任せる (ssh-agent、~/.ssh/config、通常のキーファイル)</translation>
    </message>
    <message>
        <location line="+8"/>
        <location line="+12"/>
        <source>passphrase</source>
        <translation>パスフレーズ</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Choose your SSH private key</source>
        <translation>SSH 秘密鍵を選択</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>%1 is the public half. Choose the private key file next to it (the same name without .pub).</source>
        <translation>%1 は公開部分です。その隣にある秘密鍵ファイル (.pub を除いた同じ名前) を選んでください。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>%1 isn&apos;t an SSH private key.</source>
        <translation>%1 は SSH 秘密鍵ではありません。</translation>
    </message>
    <message>
        <location line="+43"/>
        <source>No usual key file (id_ed25519, id_rsa...) in %1. Choose your key above, or create one with Key Gen.</source>
        <translation>%1 に通常のキーファイル (id_ed25519、id_rsa...) がありません。上でキーを選ぶか、パスワード生成ツールで作成してください。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>ssh tries the keys in ssh-agent, then %1.</source>
        <translation>ssh は ssh-agent のキーを試してから、%1 を試します。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Locked with a passphrase: Notepatra asks for it when it connects.</source>
        <translation>パスフレーズでロックされています: 接続時に Notepatra が尋ねます。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No passphrase.</source>
        <translation>パスフレーズなし。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Other people on this computer can read this key file, so ssh won&apos;t use it. Make it private first.</source>
        <translation>このコンピューターのほかのユーザーがこのキーファイルを読み取れるため、ssh はこのキーを使用しません。先に [非公開にする] を押してください。</translation>
    </message>
</context>
<context>
    <name>GitTagDialog</name>
    <message>
        <location line="+1339"/>
        <source>Tag %1</source>
        <translation>%1 にタグを付ける</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Name:</source>
        <translation>名前:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>optional note</source>
        <translation>メモ (省略可)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Note:</source>
        <translation>メモ:</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>A tag is a name for this exact version, such as a release number. Push the tag to share it.</source>
        <translation>タグは、リリース番号のように、このバージョンそのものに付ける名前です。共有するにはタグをプッシュしてください。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Cancel</source>
        <translation>キャンセル</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Create tag</source>
        <translation>タグを作成</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Name this commit. Push the tag to share it.</source>
        <translation>このコミットに名前を付けます。共有するにはタグをプッシュしてください。</translation>
    </message>
</context>
<context>
    <name>GitTextDialog</name>
    <message>
        <location line="-1565"/>
        <source>Cancel</source>
        <translation>キャンセル</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>OK</source>
        <translation>OK</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Use what you typed above.</source>
        <translation>上に入力した内容を使います。</translation>
    </message>
</context>
<context>
    <name>GitToolWidget</name>
    <message>
        <location filename="../src/gittool.cpp" line="+343"/>
        <source>just now</source>
        <translation>たった今</translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n minute(s) ago</source>
        <translation>
            <numerusform>%n 分前</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n hour(s) ago</source>
        <translation>
            <numerusform>%n 時間前</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n day(s) ago</source>
        <translation>
            <numerusform>%n 日前</numerusform>
        </translation>
    </message>
    <message>
        <location line="+7"/>
        <source>terminal</source>
        <translation>ターミナル</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>MCP</source>
        <translation>MCP</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>button</source>
        <translation>ボタン</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Conflict</source>
        <translation>競合</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>New</source>
        <translation>新規</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Added</source>
        <translation>追加</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Deleted</source>
        <translation>削除</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Renamed</source>
        <translation>名前変更</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copied</source>
        <translation>コピー</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Type changed</source>
        <translation>種類変更</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Changed</source>
        <translation>変更</translation>
    </message>
    <message>
        <location line="+105"/>
        <source>%1 by %2 · %3</source>
        <translation>%1 · 作成者 %2 · %3</translation>
    </message>
    <message>
        <location line="+61"/>
        <source>Cancel</source>
        <translation>キャンセル</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Stop the git command that is running now.</source>
        <translation>現在実行中の git コマンドを停止します。</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Hide this message</source>
        <translation>このメッセージを非表示</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Hide message</source>
        <translation>メッセージを非表示</translation>
    </message>
    <message>
        <location line="+94"/>
        <source>Open another folder or repository</source>
        <translation>別のフォルダーまたはリポジトリを開く</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open another folder</source>
        <translation>別のフォルダーを開く</translation>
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
        <translation>現在のブランチです。↑ はまだアップロードしていないコミット、↓ はサーバーにあってまだ手元にないコミットです。</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+3779"/>
        <source>Fetch</source>
        <translation>フェッチ</translation>
    </message>
    <message>
        <location line="-3778"/>
        <source>Check the server for new commits without changing your files (git fetch).</source>
        <translation>ファイルを変更せずに、サーバーに新しいコミットがあるか確認します (git fetch)。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Pull (Get latest)</source>
        <translation>プル (最新を取得)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+2072"/>
        <source>Download the server&apos;s new commits and merge them into this branch (git pull).</source>
        <translation>サーバーの新しいコミットをダウンロードし、このブランチにマージします (git pull)。</translation>
    </message>
    <message>
        <location line="-2069"/>
        <location line="+205"/>
        <location line="+1855"/>
        <source>Push (Upload)</source>
        <translation>プッシュ (アップロード)</translation>
    </message>
    <message>
        <location line="-2059"/>
        <location line="+2062"/>
        <source>Upload your saved versions (commits) to the server (git push).</source>
        <translation>保存したバージョン (コミット) をサーバーにアップロードします (git push)。</translation>
    </message>
    <message>
        <location line="-2060"/>
        <source>Merge...</source>
        <translation>マージ...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Bring another branch&apos;s changes into this one (git merge).</source>
        <translation>別のブランチの変更をこのブランチに取り込みます (git merge)。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Clone...</source>
        <translation>クローン...</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+1172"/>
        <source>Copy a repository from a server onto this computer (git clone).</source>
        <translation>サーバーからこのコンピューターにリポジトリをコピーします (git clone)。</translation>
    </message>
    <message>
        <location line="-1167"/>
        <source>Simple</source>
        <translation>シンプル</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Simple: save versions and bring old ones back.</source>
        <translation>シンプル: バージョンを保存し、古いバージョンを復元します。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Full</source>
        <translation>フル</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Full: branches, history, remotes, tags and more.</source>
        <translation>フル: ブランチ、履歴、リモート、タグなど。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Guide</source>
        <translation>ガイド</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Step by step: your name, a host, the first commit and the first push.</source>
        <translation>順を追って設定: 名前、ホスト、最初のコミット、最初のプッシュ。</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+280"/>
        <source>Terminal</source>
        <translation>ターミナル</translation>
    </message>
    <message>
        <location line="-279"/>
        <source>Show or hide your own terminal, open in this repository.</source>
        <translation>このリポジトリで開いた自分用のターミナルを表示/非表示にします。</translation>
    </message>
    <message>
        <location line="+10"/>
        <location line="+616"/>
        <source>More</source>
        <translation>その他</translation>
    </message>
    <message>
        <location line="-615"/>
        <location line="+616"/>
        <source>The buttons that do not fit in this window</source>
        <translation>このウィンドウに収まらないボタン</translation>
    </message>
    <message>
        <location line="-610"/>
        <source>Read the repository again</source>
        <translation>リポジトリを再読み込み</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Refresh</source>
        <translation>更新</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Open a folder</source>
        <translation>フォルダーを開く</translation>
    </message>
    <message>
        <location line="+45"/>
        <source>Tell git who you are</source>
        <translation>git に名前を登録</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Your name and email go on every commit you make.</source>
        <translation>名前とメールアドレスは、作成するすべてのコミットに記録されます。</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+1"/>
        <source>Your name</source>
        <translation>名前</translation>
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
        <translation>メールアドレス</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save</source>
        <translation>保存</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Saves your name and email for all your repositories (git config --global).</source>
        <translation>名前とメールアドレスをすべてのリポジトリ用に保存します (git config --global)。</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Connect a host</source>
        <translation>ホストに接続</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Make an empty repository on your host, then paste its address.</source>
        <translation>ホストに空のリポジトリを作成してから、そのアドレスを貼り付けてください。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Host</source>
        <translation>ホスト</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Create repository</source>
        <translation>リポジトリを作成</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Opens the host&apos;s &quot;new repository&quot; page in your browser.</source>
        <translation>ホストの「新しいリポジトリ」ページをブラウザーで開きます。</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+263"/>
        <source>Connect...</source>
        <translation>接続...</translation>
    </message>
    <message>
        <location line="-263"/>
        <source>Paste the new repository&apos;s address.</source>
        <translation>新しいリポジトリのアドレスを貼り付けてください。</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Save your first version</source>
        <translation>最初のバージョンを保存</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Tick the files, write what you did, press Commit.</source>
        <translation>ファイルにチェックを付け、行った内容を書いて、[コミット] を押してください。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Go to changes</source>
        <translation>変更に移動</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Shows the files you changed.</source>
        <translation>変更したファイルを表示します。</translation>
    </message>
    <message>
        <location line="+7"/>
        <location line="+291"/>
        <location line="+2396"/>
        <location line="+77"/>
        <source>Turn on versions for this folder first.</source>
        <translation>先にこのフォルダーでバージョン管理をオンにしてください。</translation>
    </message>
    <message>
        <location line="-2756"/>
        <source>Upload it (push)</source>
        <translation>アップロード (プッシュ)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sends your commits to the host so they&apos;re safe and shareable.</source>
        <translation>コミットをホストに送信し、安全に保管して共有できるようにします。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Upload your commits to the server (git push).</source>
        <translation>コミットをサーバーにアップロードします (git push)。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Words you will see: a commit is a saved version · push uploads your versions · pull downloads other people&apos;s · a branch is a separate line of work you can merge back. Hover any button to see what it does.</source>
        <translation>よく出てくる用語: コミットは保存したバージョン · プッシュはバージョンをアップロードすること · プルは他の人のバージョンをダウンロードすること · ブランチは後でマージして戻せる別の作業の流れです。ボタンにマウスを合わせると、その機能が表示されます。</translation>
    </message>
    <message>
        <location line="+21"/>
        <location line="+28"/>
        <location line="+3"/>
        <location line="+2058"/>
        <location line="+4"/>
        <source>Abort</source>
        <translation>中止</translation>
    </message>
    <message>
        <location line="-2093"/>
        <source>Stop and put everything back as it was before.</source>
        <translation>停止して、すべてを以前の状態に戻します。</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+2082"/>
        <location line="+4"/>
        <location line="+4"/>
        <source>Continue</source>
        <translation>続行</translation>
    </message>
    <message>
        <location line="-2090"/>
        <source>Finish once every conflict is resolved.</source>
        <translation>すべての競合を解決したら完了します。</translation>
    </message>
    <message numerus="yes">
        <location line="+10"/>
        <source>%n file(s) still have conflicts. Keep mine, keep theirs, or edit the file and press Mark resolved.</source>
        <translation>
            <numerusform>%n 個のファイルにまだ競合があります。[こちら側を採用] か [相手側を採用] を選ぶか、ファイルを編集して [解決済みにする] を押してください。</numerusform>
        </translation>
    </message>
    <message>
        <source>Stop and put the files back as they were before it started?</source>
        <translation type="vanished">停止して、ファイルを開始前の状態に戻しますか?</translation>
    </message>
    <message>
        <location line="+274"/>
        <source>Branches, remotes, tags and stashes</source>
        <translation>ブランチ、リモート、タグ、スタッシュ</translation>
    </message>
    <message>
        <location line="+39"/>
        <location line="+1"/>
        <source>New branch name</source>
        <translation>新しいブランチ名</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Create</source>
        <translation>作成</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Make a new branch from where you are now and switch to it.</source>
        <translation>現在の位置から新しいブランチを作成し、そのブランチに切り替えます。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>+ Add remote</source>
        <translation>+ リモートを追加</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Connect this repository to a server (GitHub, GitLab, ...).</source>
        <translation>このリポジトリをサーバー (GitHub、GitLab など) に接続します。</translation>
    </message>
    <message>
        <location line="+9"/>
        <location line="+1"/>
        <source>Stash note</source>
        <translation>スタッシュのメモ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Stash</source>
        <translation>スタッシュ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Put your uncommitted changes aside so the files are clean; Pop brings them back (git stash).</source>
        <translation>コミットしていない変更を一時退避して、ファイルをきれいな状態にします。[ポップ] で戻せます (git stash)。</translation>
    </message>
    <message>
        <location line="-288"/>
        <location line="+326"/>
        <location line="+40"/>
        <source>History</source>
        <translation>履歴</translation>
    </message>
    <message>
        <location line="-29"/>
        <location line="+3314"/>
        <source>Reword...</source>
        <translation>メッセージ変更...</translation>
    </message>
    <message>
        <location line="-3314"/>
        <source>Change the message of the selected commits.</source>
        <translation>選択したコミットのメッセージを変更します。</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+3313"/>
        <source>Squash...</source>
        <translation>スカッシュ...</translation>
    </message>
    <message>
        <location line="-3313"/>
        <source>Join the selected commits into one.</source>
        <translation>選択したコミットを 1 つにまとめます。</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+3312"/>
        <source>Drop...</source>
        <translation>削除...</translation>
    </message>
    <message>
        <location line="-3312"/>
        <source>Remove the selected commits from this branch.</source>
        <translation>選択したコミットをこのブランチから削除します。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Reorder or split...</source>
        <translation>並べ替え/分割...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Move commits up or down, or split one into several. Shows the new history before anything changes.</source>
        <translation>コミットを上下に移動したり、1 つを複数に分割したりします。変更前に新しい履歴を確認できます。</translation>
    </message>
    <message>
        <location line="-341"/>
        <location line="+453"/>
        <location line="+1493"/>
        <source>Changes</source>
        <translation>変更</translation>
    </message>
    <message>
        <location line="-1490"/>
        <source>Tick all</source>
        <translation>すべてチェック</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Include every changed file in the next commit (git add -A).</source>
        <translation>変更されたすべてのファイルを次のコミットに含めます (git add -A)。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Untick all</source>
        <translation>すべてのチェックを外す</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Include nothing yet (git reset).</source>
        <translation>まだ何も含めません (git reset)。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Discard all...</source>
        <translation>すべて破棄...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Throw away every uncommitted change. Notepatra keeps a copy first, so Undo brings them back.</source>
        <translation>コミットしていない変更をすべて破棄します。Notepatra が事前にコピーを保存するので、[元に戻す] で復元できます。</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Discard all changes</source>
        <translation>すべての変更を破棄</translation>
    </message>
    <message>
        <source>Throw away every change you have not committed, new files included? Notepatra keeps a copy first, so Undo in the activity log brings them back.</source>
        <translation type="vanished">新しいファイルも含め、コミットしていない変更をすべて破棄しますか? Notepatra が事前にコピーを保存するので、アクティビティログの [元に戻す] で復元できます。</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+3192"/>
        <source>Discard</source>
        <translation>破棄</translation>
    </message>
    <message>
        <location line="-3181"/>
        <source>Changed files</source>
        <translation>変更されたファイル</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+132"/>
        <location line="+205"/>
        <source>File</source>
        <translation>ファイル</translation>
    </message>
    <message>
        <location line="-337"/>
        <source>Status</source>
        <translation>状態</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Ticked files go into the next commit. Click a file to see what changed.</source>
        <translation>チェックを付けたファイルが次のコミットに含まれます。ファイルをクリックすると変更内容を確認できます。</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>Describe what you changed</source>
        <translation>変更内容を説明してください</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Commit message</source>
        <translation>コミットメッセージ</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Commit &amp;&amp; Push</source>
        <translation>コミット &amp;&amp; プッシュ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save a version and upload it to the server in one go.</source>
        <translation>バージョンを保存し、そのままサーバーにアップロードします。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Save the ticked files as a new version with your message (git commit). Nothing ticked: every change goes in. %1 in the message does the same.</source>
        <translation>チェックを付けたファイルを、メッセージ付きの新しいバージョンとして保存します (git commit)。何もチェックしていない場合は、すべての変更が含まれます。メッセージ欄で %1 を押しても同じ操作になります。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Commit (Save version)</source>
        <translation>コミット (バージョンを保存)</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Commit</source>
        <translation>コミット</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Select a commit in History to see who changed what.</source>
        <translation>[履歴] でコミットを選択すると、誰が何を変更したかを確認できます。</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Files in this commit</source>
        <translation>このコミットのファイル</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Click a file to compare it with the version before.</source>
        <translation>ファイルをクリックすると、1 つ前のバージョンと比較できます。</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Checkout</source>
        <translation>チェックアウト</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Look at the files exactly as they were in this commit.</source>
        <translation>このコミット時点のファイルをそのまま表示します。</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+2976"/>
        <source>Revert</source>
        <translation>リバート</translation>
    </message>
    <message>
        <location line="-2975"/>
        <source>Add a new commit that undoes this one. Safe for commits already on a server.</source>
        <translation>このコミットを打ち消す新しいコミットを追加します。すでにサーバーにあるコミットにも安全に使えます。</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+2978"/>
        <source>Cherry-pick</source>
        <translation>チェリーピック</translation>
    </message>
    <message>
        <location line="-2978"/>
        <source>Copy this commit&apos;s changes onto your branch.</source>
        <translation>このコミットの変更を自分のブランチにコピーします。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Tag...</source>
        <translation>タグ...</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Give this commit a name, such as v1.0.</source>
        <translation>このコミットに v1.0 のような名前を付けます。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Reset here...</source>
        <translation>ここにリセット...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Move your branch back to this commit (soft, mixed or hard).</source>
        <translation>ブランチをこのコミットまで戻します (ソフト、ミックス、ハード)。</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Check out %1</source>
        <translation>%1 をチェックアウト</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Your files will show this old version, outside any branch. Switch back to a branch to keep working, or create a branch here.</source>
        <translation>ファイルはどのブランチにも属さないこの古いバージョンになります。作業を続けるにはブランチに切り替えて戻すか、ここでブランチを作成してください。</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+2739"/>
        <location line="+138"/>
        <source>Check out</source>
        <translation>チェックアウト</translation>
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
        <translation>いつでもバージョンを保存できます。任意の 2 つを比較したり、古いバージョンを復元したりできます。Word と Excel のファイルは、中身の変更内容が表示されます。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>What did you change? (optional)</source>
        <translation>何を変更しましたか? (省略可)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Version note</source>
        <translation>バージョンのメモ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save a version</source>
        <translation>バージョンを保存</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Saves every file in this folder as a new version.</source>
        <translation>このフォルダー内のすべてのファイルを新しいバージョンとして保存します。</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Saved versions</source>
        <translation>保存したバージョン</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>See changes</source>
        <translation>変更を表示</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Show what changed in this version.</source>
        <translation>このバージョンでの変更内容を表示します。</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+2196"/>
        <source>Restore this version</source>
        <translation>このバージョンを復元</translation>
    </message>
    <message>
        <location line="-2195"/>
        <source>Bring every file back to this version. Your current state is saved as a version first, so nothing is lost.</source>
        <translation>すべてのファイルをこのバージョンに戻します。現在の状態は先にバージョンとして保存されるので、何も失われません。</translation>
    </message>
    <message>
        <location line="+29"/>
        <location line="+5"/>
        <source>Files in this version</source>
        <translation>このバージョンのファイル</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Change</source>
        <translation>変更</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Click a file to see what changed.</source>
        <translation>ファイルをクリックすると変更内容を確認できます。</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Keep versions of your work</source>
        <translation>作業のバージョンを残す</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Turn on versions for this folder</source>
        <translation>このフォルダーでバージョン管理をオンにする</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Starts keeping versions of this folder (git init). Nothing is uploaded anywhere.</source>
        <translation>このフォルダーのバージョン管理を開始します (git init)。どこにも何もアップロードされません。</translation>
    </message>
    <message>
        <location line="-732"/>
        <location line="+735"/>
        <source>Clone a repository...</source>
        <translation>リポジトリをクローン...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open another folder...</source>
        <translation>別のフォルダーを開く...</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Pick a different folder.</source>
        <translation>別のフォルダーを選びます。</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Back</source>
        <translation>戻る</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Back to the list</source>
        <translation>一覧に戻る</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>What changed</source>
        <translation>変更内容</translation>
    </message>
    <message>
        <location line="+23"/>
        <location line="+40"/>
        <source>Git activity</source>
        <translation>Git アクティビティ</translation>
    </message>
    <message>
        <location line="-39"/>
        <location line="+2"/>
        <source>what the buttons ran, and what it did</source>
        <translation>ボタンが実行した内容とその結果</translation>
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
        <translation>元に戻す</translation>
    </message>
    <message>
        <location line="-4207"/>
        <source>What you can do with this row (the same menu as a right-click)</source>
        <translation>この行でできること（右クリックと同じメニュー）</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Row menu</source>
        <translation>行メニュー</translation>
    </message>
    <message>
        <location line="+453"/>
        <source>Put things back as they were before this. You type the word undo to confirm.</source>
        <translation>この操作の前の状態に戻します。確認のために「元に戻す」と入力します。</translation>
    </message>
    <message>
        <location line="+377"/>
        <source>Stop and put the files back as they were before it started? The merge or rebase can&apos;t be picked up again afterwards.</source>
        <translation>中止して、開始前の状態にファイルを戻しますか? マージまたはリベースは後から再開できません。</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Every version saved, newest first, with its branches. Select one to see what it changed.</source>
        <translation>保存したすべてのバージョンを、新しい順にブランチと一緒に表示します。1 つ選ぶと、その変更内容を確認できます。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The files you changed since the last version: tick them, say what you did, Commit.</source>
        <translation>前回のバージョンから変更したファイルです。チェックを付け、行った内容を書いて、[コミット] を押します。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Branches</source>
        <translation>ブランチ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Branches, servers, tags and stashes. Right-click one for what you can do with it.</source>
        <translation>ブランチ、サーバー、タグ、スタッシュです。右クリックすると、それぞれでできる操作が表示されます。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Connect</source>
        <translation>接続</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Where this repository syncs: the server&apos;s address, your SSH key, cloning.</source>
        <translation>このリポジトリの同期先: サーバーのアドレス、SSH キー、クローン。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Your own terminal, open in this repository.</source>
        <translation>このリポジトリで開いた自分用のターミナルです。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Activity</source>
        <translation>アクティビティ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>What every button ran and what it did, with Undo for each.</source>
        <translation>各ボタンが実行した内容とその結果です。それぞれ [元に戻す] で取り消せます。</translation>
    </message>
    <message>
        <location line="+11"/>
        <location line="+69"/>
        <source>Focus</source>
        <translation>集中モード</translation>
    </message>
    <message>
        <source>Give this task the whole tab: the bar above and the guide go (Ctrl+Alt+F; Esc brings them back).</source>
        <translation type="vanished">この作業にタブ全体を使います。上のバーとガイドが隠れます (Ctrl+Alt+F。Esc キーで再び表示されます)。</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Leave focus</source>
        <translation>集中モード終了</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>Where this repository syncs</source>
        <translation>このリポジトリの同期先</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Add a server, or change one, and test that you can sign in.</source>
        <translation>サーバーを追加または変更し、サインインできるかテストします。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Choose the SSH key this repository signs in with: any key file, in any folder.</source>
        <translation>このリポジトリがサインインに使う SSH キーを選びます。どのフォルダーにあるキーファイルでも使えます。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copy a repository from a server to a folder you choose.</source>
        <translation>サーバーから、選んだフォルダーにリポジトリをコピーします。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>More for each server (change its address, rename, remove, open it in the browser) is in Branches: right-click the server.</source>
        <translation>サーバーごとのその他の操作 (アドレスの変更、名前の変更、削除、ブラウザーで開く) は [ブランチ] にあります。サーバーを右クリックしてください。</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Not connected to a server yet. Connect... adds one, so you can upload (push) and get the latest (pull).</source>
        <translation>まだサーバーに接続していません。[接続...] でサーバーを追加すると、アップロード (プッシュ) や最新の取得 (プル) ができるようになります。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>%1 to get, %2 to upload</source>
        <translation>取得: %1、アップロード: %2</translation>
    </message>
    <message>
        <location line="+307"/>
        <source>Throw away every change you have not committed, new files included? Notepatra keeps a copy for at least 14 days, so Undo in Activity brings them back.</source>
        <translation>新しいファイルも含め、コミットしていない変更をすべて破棄しますか? Notepatra が少なくとも 14 日間コピーを保存するので、[アクティビティ] の [元に戻す] で復元できます。</translation>
    </message>
    <message>
        <location line="+464"/>
        <source>Put things back as they were before the selected action.</source>
        <translation>選択した操作の前の状態に戻します。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Show the activity log and the terminal</source>
        <translation>アクティビティログとターミナルを表示</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Time</source>
        <translation>時刻</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>What</source>
        <translation>内容</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>From</source>
        <translation>実行元</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Result</source>
        <translation>結果</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Commands and output</source>
        <translation>コマンドと出力</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Select an action to see the exact commands, their output, and what it did.</source>
        <translation>操作を選択すると、実行されたコマンド、その出力、操作の結果を確認できます。</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Your terminal</source>
        <translation>自分のターミナル</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+2"/>
        <source>type any command; the panels above follow along</source>
        <translation>任意のコマンドを入力できます。上のパネルも追従して更新されます</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>opening...</source>
        <translation>開いています...</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Git is not installed on this computer. Install it from git-scm.com, then open this tab again.</source>
        <translation>このコンピューターには Git がインストールされていません。git-scm.com からインストールしてから、このタブをもう一度開いてください。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open a file from a project, or choose a folder.</source>
        <translation>プロジェクトのファイルを開くか、フォルダーを選んでください。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 is your home folder. Choose a project folder inside it to keep versions of.</source>
        <translation>%1 はホームフォルダーです。バージョン管理するプロジェクトフォルダーをその中から選んでください。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 doesn&apos;t keep versions yet. Turn them on to save versions of your files and bring old ones back; nothing is uploaded unless you connect a server.</source>
        <translation>%1 ではまだバージョン管理を行っていません。オンにすると、ファイルのバージョンを保存したり古いバージョンを復元したりできます。サーバーに接続しない限り、何もアップロードされません。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>no versions yet</source>
        <translation>まだバージョンがありません</translation>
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
            <numerusform>%n 個のコミットを読み込みました (スクロールするとさらに読み込みます)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n commit(s)</source>
        <translation>
            <numerusform>%n 個のコミット</numerusform>
        </translation>
    </message>
    <message>
        <location line="+202"/>
        <source>Make the window taller to see this step&apos;s buttons.</source>
        <translation>この手順のボタンを表示するには、ウィンドウの高さを広げてください。</translation>
    </message>
    <message>
        <location line="+328"/>
        <source>Git couldn&apos;t read this repository. Was the folder moved or deleted?</source>
        <translation>Git がこのリポジトリを読み取れませんでした。フォルダーが移動または削除されていませんか?</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Git couldn&apos;t read this repository: %1</source>
        <translation>Git がこのリポジトリを読み取れませんでした: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>No versions saved yet. Press Save a version to keep the first one.</source>
        <translation>まだバージョンが保存されていません。[バージョンを保存] を押して最初のバージョンを残してください。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Nothing changed since the last version.</source>
        <translation>前回のバージョンから何も変更されていません。</translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n file(s) changed since the last version.</source>
        <translation>
            <numerusform>前回のバージョンから %n 個のファイルが変更されています。</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Versions of %1</source>
        <translation>%1 のバージョン</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>no branch (%1)</source>
        <translation>ブランチなし (%1)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>(not on a server yet)</source>
        <translation>(まだサーバーにありません)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Publish branch</source>
        <translation>ブランチを公開</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Upload this branch to the server for the first time (git push -u).</source>
        <translation>このブランチを初めてサーバーにアップロードします (git push -u)。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>This branch isn&apos;t connected to a server branch yet. Publish it first.</source>
        <translation>このブランチはまだサーバーのブランチに接続されていません。先に公開してください。</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>Local branches</source>
        <translation>ローカルブランチ</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>local only</source>
        <translation>ローカルのみ</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 is only on this computer. Right-click &gt; Publish to upload it.</source>
        <translation>%1 はこのコンピューターにのみあります。アップロードするには、右クリック &gt; [公開] を選んでください。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>%1 follows %2. Click to switch to it.</source>
        <translation>%1 は %2 を追跡しています。クリックすると切り替えます。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>You&apos;re on %1.</source>
        <translation>現在 %1 にいます。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Remotes</source>
        <translation>リモート</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>%1 on the server. Double-click to work on it here.</source>
        <translation>サーバー上の %1 です。ダブルクリックすると、ここで作業できます。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>No server yet</source>
        <translation>サーバーはまだありません</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Tags</source>
        <translation>タグ</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Stashes</source>
        <translation>スタッシュ</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Right-click it, or press Enter, to Pop (bring back) or Drop (throw away).</source>
        <translation>右クリックするか Enter キーを押すと、[ポップ] (取り戻す) または [削除] (破棄する) を選べます。</translation>
    </message>
    <message>
        <location line="+59"/>
        <location line="+239"/>
        <source>Renamed from %1</source>
        <translation>%1 から名前を変更</translation>
    </message>
    <message>
        <location line="-231"/>
        <source>Changes: couldn&apos;t be read</source>
        <translation>変更: 読み取れませんでした</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Changes: none, everything is saved</source>
        <translation>変更: なし。すべて保存済みです</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+2"/>
        <source>Changes (%1)</source>
        <translation>変更 (%1)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>this version (no branch is checked out)</source>
        <translation>このバージョン (チェックアウトされているブランチはありません)</translation>
    </message>
    <message numerus="yes">
        <location line="+5"/>
        <source>Commit will save %n changed file(s) as a new version on %1.</source>
        <translation>
            <numerusform>[コミット] で、変更した %n 個のファイルを %1 に新しいバージョンとして保存します。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>Commit will save %n ticked file(s) as a new version on %1; the other changes stay as they are.</source>
        <translation>
            <numerusform>[コミット] で、チェックを付けた %n 個のファイルを %1 に新しいバージョンとして保存します。その他の変更はそのまま残ります。</numerusform>
        </translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Commit and Push also uploads it to %1. Nothing is lost: Undo takes a commit back.</source>
        <translation>[コミット &amp; プッシュ] では、さらに %1 にアップロードします。何も失われません: [元に戻す] でコミットを取り消せます。</translation>
    </message>
    <message>
        <location line="+44"/>
        <source>Merging into %1</source>
        <translation>%1 にマージしています</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Merging %1 into %2</source>
        <translation>%1 を %2 にマージしています</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Continue merge</source>
        <translation>マージを続行</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Abort merge</source>
        <translation>マージを中止</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>History rewrite paused, so you can split a commit: save the pieces as commits, then Continue</source>
        <translation>コミットを分割できるよう、履歴の書き換えを一時停止しています。分割した部分をコミットとして保存してから [続行] を押してください</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Rewriting history</source>
        <translation>履歴を書き換えています</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Abort rewrite</source>
        <translation>書き換えを中止</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copying a commit (cherry-pick)</source>
        <translation>コミットをコピーしています (チェリーピック)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Reverting a commit</source>
        <translation>コミットをリバートしています</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>&lt;b&gt;%1&lt;/b&gt; — resolve the conflicts, then continue</source>
        <translation>&lt;b&gt;%1&lt;/b&gt; — 競合を解決してから続行してください</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Keep mine</source>
        <translation>こちら側を採用</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Use your version of %1.</source>
        <translation>%1 のこちら側のバージョンを使います。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Keep theirs</source>
        <translation>相手側を採用</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Use the incoming version of %1.</source>
        <translation>%1 の取り込み側のバージョンを使います。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Open in editor</source>
        <translation>エディターで開く</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Choose line by line in the editor, then press Mark resolved.</source>
        <translation>エディターで行ごとに選んでから、[解決済みにする] を押してください。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Mark resolved</source>
        <translation>解決済みにする</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>You fixed %1 by hand: use it as it is now.</source>
        <translation>%1 を手動で修正した場合: 現在の内容をそのまま使います。</translation>
    </message>
    <message>
        <location line="+31"/>
        <source>%1 still has conflict markers (&lt;&lt;&lt;&lt;&lt;&lt;&lt; or &gt;&gt;&gt;&gt;&gt;&gt;&gt;). Choose a side, or edit them out first.</source>
        <translation>%1 にはまだ競合マーカー (&lt;&lt;&lt;&lt;&lt;&lt;&lt; または &gt;&gt;&gt;&gt;&gt;&gt;&gt;) が残っています。どちらかの側を選ぶか、先にマーカーを編集して削除してください。</translation>
    </message>
    <message numerus="yes">
        <location line="+15"/>
        <source>and %n more file(s)</source>
        <translation>
            <numerusform>ほか %n 個のファイル</numerusform>
        </translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Finish.</source>
        <translation>完了します。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Resolve every file first.</source>
        <translation>先にすべてのファイルを解決してください。</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Step %1 done</source>
        <translation>手順 %1 完了</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Step %1 to do</source>
        <translation>手順 %1 未完了</translation>
    </message>
    <message>
        <location line="+88"/>
        <source>%1 &lt;%2&gt;
%3 · %4</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>%1 &lt;%2&gt;
%3 · %4</translation>
    </message>
    <message numerus="yes">
        <location line="+23"/>
        <source>%n file(s) in this version</source>
        <translation>
            <numerusform>このバージョンのファイル %n 個</numerusform>
        </translation>
    </message>
    <message>
        <location line="+14"/>
        <source>%1 in %2</source>
        <translation>%2 の %1</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>(nothing)</source>
        <translation>(なし)</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>%1: your changes</source>
        <translation>%1: 自分の変更</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Last commit</source>
        <translation>最後のコミット</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Working copy</source>
        <translation>作業コピー</translation>
    </message>
    <message>
        <location line="+60"/>
        <source>Comparing...</source>
        <translation>比較しています...</translation>
    </message>
    <message>
        <location line="+72"/>
        <source>Are you sure?</source>
        <translation>よろしいですか?</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Go ahead</source>
        <translation>実行する</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>Reading the server&apos;s key...</source>
        <translation>サーバーのキーを読み取っています...</translation>
    </message>
    <message>
        <location line="+33"/>
        <source>Done.</source>
        <translation>完了しました。</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>%1: done.</source>
        <translation>%1: 完了しました。</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>That didn&apos;t work.</source>
        <translation>うまくいきませんでした。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Use Add remote &gt; Test connection to check the address and sign-in.</source>
        <translation>[リモートを追加] &gt; [接続をテスト] で、アドレスとサインインを確認してください。</translation>
    </message>
    <message>
        <location line="+89"/>
        <source>Connect a server first: Add remote, then Push.</source>
        <translation>先にサーバーに接続してください: [リモートを追加] してから [プッシュ] します。</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>There is no other branch to merge yet.</source>
        <translation>マージできる他のブランチはまだありません。</translation>
    </message>
    <message>
        <location line="+80"/>
        <location line="+117"/>
        <source>Checking %1...</source>
        <translation>%1 を確認しています...</translation>
    </message>
    <message>
        <location line="-100"/>
        <location line="+115"/>
        <source>Connected. The repository is there and you can read it.</source>
        <translation>接続しました。リポジトリが存在し、読み取ることができます。</translation>
    </message>
    <message>
        <source>The server wants you to sign in. For HTTPS, git asks for your token the first time; for SSH, add your public key to your account.</source>
        <translation type="vanished">サーバーへのサインインが必要です。HTTPS の場合は初回に git がトークンを尋ねます。SSH の場合は、公開鍵をアカウントに追加してください。</translation>
    </message>
    <message>
        <location line="-110"/>
        <source>Nothing found at that address. Check it, and that the repository exists and you have access.</source>
        <translation>そのアドレスには何も見つかりませんでした。アドレスを確認し、リポジトリが存在してアクセス権があることを確かめてください。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Couldn&apos;t reach the server. Check your internet connection and the address.</source>
        <translation>サーバーに接続できませんでした。インターネット接続とアドレスを確認してください。</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Adding %1...</source>
        <translation>%1 を追加しています...</translation>
    </message>
    <message>
        <location line="+103"/>
        <source>Choose a folder that doesn&apos;t exist yet; the copy goes there.</source>
        <translation>まだ存在しないフォルダーを選んでください。そこにコピーが作成されます。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Cloning...</source>
        <translation>クローンしています...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Clone</source>
        <translation>クローン</translation>
    </message>
    <message>
        <location line="+46"/>
        <source>Turning on versions</source>
        <translation>バージョン管理をオンにしています</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Write a short message saying what you changed.</source>
        <translation>変更内容を短いメッセージで書いてください。</translation>
    </message>
    <message>
        <location line="+48"/>
        <source>Version of %1</source>
        <translation>%1 のバージョン</translation>
    </message>
    <message>
        <location line="+43"/>
        <source>Bring every file back to the version from %1? Your current files are saved as a version first, so you can come back to them.</source>
        <translation>すべてのファイルを %1 のバージョンに戻しますか? 現在のファイルは先にバージョンとして保存されるので、後で戻ることができます。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Restore</source>
        <translation>復元</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Select one or more commits in History first.</source>
        <translation>先に [履歴] でコミットを 1 つ以上選択してください。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Switch to a branch first; history is rewritten on a branch.</source>
        <translation>先にブランチに切り替えてください。履歴の書き換えはブランチ上で行います。</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Only commits of the current branch, counted from the newest, can be rewritten. Pick commits on %1.</source>
        <translation>書き換えられるのは、現在のブランチの最新のものから連続したコミットだけです。%1 上のコミットを選んでください。</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>The range includes a merge commit (%1); merges can&apos;t be rewritten here.</source>
        <translation>範囲にマージコミット (%1) が含まれています。ここではマージを書き換えられません。</translation>
    </message>
    <message>
        <location line="+126"/>
        <source>done</source>
        <translation>完了</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>failed</source>
        <translation>失敗</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>paused</source>
        <translation>一時停止</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>undone</source>
        <translation>取り消し済み</translation>
    </message>
    <message>
        <location line="+23"/>
        <location line="+59"/>
        <location line="+3"/>
        <source>Already undone.</source>
        <translation>すでに元に戻されています。</translation>
    </message>
    <message>
        <location line="-60"/>
        <location line="+62"/>
        <source>Nothing to undo.</source>
        <translation>元に戻すものはありません。</translation>
    </message>
    <message>
        <location line="-56"/>
        <location line="+64"/>
        <source>What this did: %1</source>
        <translation>実行内容: %1</translation>
    </message>
    <message>
        <location line="-57"/>
        <source>exit 0</source>
        <translation>終了 0</translation>
    </message>
    <message>
        <location line="+0"/>
        <location line="+63"/>
        <source>exit %1</source>
        <translation>終了 %1</translation>
    </message>
    <message>
        <location line="-26"/>
        <source>Select an action in the list to undo it.</source>
        <translation>元に戻すには、一覧で操作を選択してください。</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>from the %1</source>
        <translation>%1 から</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Problem: %1</source>
        <translation>問題: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>ok</source>
        <translation>OK</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>That action is already undone.</source>
        <translation>その操作はすでに元に戻されています。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>That action is no longer in the log.</source>
        <translation>その操作はもうログにありません。</translation>
    </message>
    <message>
        <location line="+12"/>
        <location line="+13"/>
        <source>Undo anyway</source>
        <translation>それでも元に戻す</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Undo: %1</source>
        <translation>元に戻す: %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>This puts things back as they were before: %1</source>
        <translation>次の操作の前の状態に戻します: %1</translation>
    </message>
    <message>
        <location line="+55"/>
        <source>Switch to %1</source>
        <translation>%1 に切り替え</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>%1

Switch anyway? Notepatra keeps a copy of your edits first, so Undo brings them back.</source>
        <translation>%1

それでも切り替えますか? Notepatra が事前に編集内容のコピーを保存するので、[元に戻す] で復元できます。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Switch anyway</source>
        <translation>それでも切り替える</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Publish to %1</source>
        <translation>%1 に公開</translation>
    </message>
    <message>
        <location line="+8"/>
        <location line="+103"/>
        <source>Merge into %1</source>
        <translation>%1 にマージ</translation>
    </message>
    <message>
        <location line="-101"/>
        <location line="+68"/>
        <source>Rename...</source>
        <translation>名前の変更...</translation>
    </message>
    <message>
        <location line="-67"/>
        <source>Rename branch</source>
        <translation>ブランチ名の変更</translation>
    </message>
    <message>
        <location line="+0"/>
        <location line="+68"/>
        <source>New name for %1:</source>
        <translation>%1 の新しい名前:</translation>
    </message>
    <message>
        <location line="-57"/>
        <source>Delete...</source>
        <translation>削除...</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+8"/>
        <source>Delete branch</source>
        <translation>ブランチを削除</translation>
    </message>
    <message>
        <location line="-7"/>
        <source>Delete the branch %1 on this computer? Undo brings it back.</source>
        <translation>このコンピューター上のブランチ %1 を削除しますか? [元に戻す] で復元できます。</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+128"/>
        <source>Delete</source>
        <translation>削除</translation>
    </message>
    <message>
        <location line="-122"/>
        <source>Delete anyway</source>
        <translation>それでも削除</translation>
    </message>
    <message>
        <location line="+10"/>
        <location line="+72"/>
        <source>Push %1 here</source>
        <translation>%1 をここにプッシュ</translation>
    </message>
    <message>
        <location line="-64"/>
        <source>Copy address</source>
        <translation>アドレスをコピー</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Open on %1</source>
        <translation>%1 で開く</translation>
    </message>
    <message>
        <location line="+95"/>
        <source>Delete tag...</source>
        <translation>タグを削除...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Delete the tag %1 on this computer? Undo brings it back.</source>
        <translation>このコンピューター上のタグ %1 を削除しますか? [元に戻す] で復元できます。</translation>
    </message>
    <message>
        <location line="+100"/>
        <source>Throw away your changes to %1? Notepatra keeps a copy for at least 14 days, so Undo in Activity brings them back.</source>
        <translation>%1 への変更を破棄しますか? Notepatra が少なくとも 14 日間コピーを保存するので、[アクティビティ] の [元に戻す] で復元できます。</translation>
    </message>
    <message>
        <location line="-3536"/>
        <location line="+3348"/>
        <source>SSH key...</source>
        <translation>SSH キー...</translation>
    </message>
    <message>
        <location line="-3465"/>
        <source>Give this task the whole tab: the bar above and the guide go (%1; Esc brings them back).</source>
        <extracomment>%1 is the Focus shortcut, e.g. Ctrl+Alt+F.</extracomment>
        <translation>この作業にタブ全体を使います。上のバーとガイドが隠れます (%1。Esc キーで再び表示されます)。</translation>
    </message>
    <message>
        <location line="+2683"/>
        <source>The server wants you to sign in. Paste an access token above and try again, or switch to SSH and add your public key.</source>
        <translation>サーバーがサインインを求めています。上にアクセストークンを貼り付けて再試行するか、SSH に切り替えて公開鍵を追加してください。</translation>
    </message>
    <message>
        <location line="+784"/>
        <source>Change address...</source>
        <translation>アドレスを変更...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Change address</source>
        <translation>アドレスを変更</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>New address for %1:</source>
        <translation>%1 の新しいアドレス:</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Rename remote</source>
        <translation>リモート名の変更</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Remove...</source>
        <translation>削除...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remove remote</source>
        <translation>リモートを削除</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Forget the server %1? Nothing on the server is deleted.</source>
        <translation>サーバー %1 の登録を解除しますか? サーバー上のものは何も削除されません。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remove</source>
        <translation>削除</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Work on it here (track)</source>
        <translation>ここで作業する (追跡)</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Delete on server...</source>
        <translation>サーバー上で削除...</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+4"/>
        <source>Delete on server</source>
        <translation>サーバー上で削除</translation>
    </message>
    <message>
        <location line="-3"/>
        <source>Delete the branch %1 from the server %2? Other people lose it too. Undo can put it back.</source>
        <translation>サーバー %2 からブランチ %1 を削除しますか? 他の人も使えなくなります。[元に戻す] で復元できます。</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Push tag to %1</source>
        <translation>タグを %1 にプッシュ</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Delete tag</source>
        <translation>タグを削除</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Pop (bring back)</source>
        <translation>ポップ (取り戻す)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Apply (keep it in the list)</source>
        <translation>適用 (一覧に残す)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Drop (throw away)...</source>
        <translation>削除 (破棄)...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Drop stash</source>
        <translation>スタッシュを削除</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Throw away these put-aside changes? Undo brings them back.</source>
        <translation>一時退避したこれらの変更を破棄しますか? [元に戻す] で復元できます。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Drop</source>
        <translation>削除</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Create branch here...</source>
        <translation>ここにブランチを作成...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>New branch</source>
        <translation>新しいブランチ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Name of the new branch at %1:</source>
        <translation>%1 に作成する新しいブランチの名前:</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>Copy commit id</source>
        <translation>コミット ID をコピー</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Show changes</source>
        <translation>変更を表示</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open file</source>
        <translation>ファイルを開く</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Discard changes...</source>
        <translation>変更を破棄...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Discard changes</source>
        <translation>変更を破棄</translation>
    </message>
    <message>
        <source>Throw away your changes to %1? Notepatra keeps a copy first, so Undo brings them back.</source>
        <translation type="vanished">%1 への変更を破棄しますか? Notepatra が事前にコピーを保存するので、[元に戻す] で復元できます。</translation>
    </message>
</context>
<context>
    <name>GitTrustHostDialog</name>
    <message>
        <location filename="../src/gittool_dialogs.cpp" line="-102"/>
        <source>Trust this server?</source>
        <translation>このサーバーを信頼しますか?</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>This computer hasn&apos;t connected to &lt;b&gt;%1&lt;/b&gt; before, and its key couldn&apos;t be read.</source>
        <translation>このコンピューターは &lt;b&gt;%1&lt;/b&gt; にまだ接続したことがなく、そのキーを読み取れませんでした。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>This computer hasn&apos;t connected to &lt;b&gt;%1&lt;/b&gt; before. ssh only signs in to a server you have said you trust. The server identifies itself with:</source>
        <translation>このコンピューターは &lt;b&gt;%1&lt;/b&gt; にまだ接続したことがありません。ssh は、信頼すると指定したサーバーにのみサインインします。このサーバーは次のキーで身元を示しています:</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>The server key&apos;s fingerprint. Select it to copy.</source>
        <translation>サーバーのキーのフィンガープリントです。選択するとコピーできます。</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>You can also accept it from a terminal: ssh -T git@%1</source>
        <translation>ターミナルから受け入れることもできます: ssh -T git@%1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>This is NOT the key %1 publishes. Something between you and the server may be answering in its place. Don&apos;t go on from this network.</source>
        <translation>これは %1 が公開しているキーではありません。あなたとサーバーの間にある何かが、サーバーの代わりに応答している可能性があります。このネットワークからは続行しないでください。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>This matches the key %1 publishes.</source>
        <translation>これは %1 が公開しているキーと一致します。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Compare it with the fingerprint the server&apos;s owner publishes (hosts list theirs in their SSH help) before you trust it.</source>
        <translation>信頼する前に、サーバーの所有者が公開しているフィンガープリントと照合してください (ホストは SSH のヘルプに自分のフィンガープリントを掲載しています)。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Trusting it adds the server to this computer&apos;s list of known servers (known_hosts). Then your key&apos;s passphrase is asked for, if it has one.</source>
        <translation>信頼すると、このサーバーがこのコンピューターの既知のサーバー一覧 (known_hosts) に追加されます。その後、キーにパスフレーズがある場合は入力を求められます。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Cancel</source>
        <translation>キャンセル</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Don&apos;t connect. Nothing is changed.</source>
        <translation>接続しません。何も変更されません。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Trust and continue</source>
        <translation>信頼して続行</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Remember this server and go on with what you started.</source>
        <translation>このサーバーを記憶し、開始した操作を続行します。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>There is no key that can be trusted.</source>
        <translation>信頼できるキーがありません。</translation>
    </message>
</context>
<context>
    <name>GitUndoDialog</name>
    <message>
        <location line="+1612"/>
        <source>Undo: %1</source>
        <translation>元に戻す: %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>This puts things back as they were before:</source>
        <translation>次の操作の前の状態に戻します:</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>How should this be undone?</source>
        <translation>どのように元に戻しますか?</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>This rewrites the branch on the server. Anyone who already fetched it will have commits the server no longer has.</source>
        <translation>サーバー上のブランチが書き換えられます。すでにフェッチした人の手元には、サーバーにはもうないコミットが残ります。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>I understand, move the server back</source>
        <translation>理解しました。サーバーを元に戻します</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>undo</source>
        <translation>元に戻す</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Type %1 to go ahead:</source>
        <translation>続行するには %1 と入力してください:</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Type %1 to go ahead</source>
        <translation>続行するには %1 と入力してください</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Undo changes your files or branches, so it asks for a word first.</source>
        <translation>[元に戻す] はファイルやブランチを変更するため、先に確認の言葉を入力する必要があります。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Cancel</source>
        <translation>キャンセル</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Undo</source>
        <translation>元に戻す</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Put things back as described above. Type the word first.</source>
        <translation>上に説明したとおりに元に戻します。先に確認の言葉を入力してください。</translation>
    </message>
    <message>
        <location line="+59"/>
        <source>Put things back as described above.</source>
        <translation>上に説明したとおりに元に戻します。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Type %1 above first.</source>
        <translation>先に上の欄に %1 と入力してください。</translation>
    </message>
</context>
<context>
    <name>GutterHunkPopup</name>
    <message>
        <location filename="../src/gutter_hunk_popup.cpp" line="+78"/>
        <source>Hunk · lines %1–%2</source>
        <translation>ハンク · %1–%2 行</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Deletion at line %1</source>
        <translation>%1 行目の削除</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Hunk · line %1</source>
        <translation>ハンク · %1 行目</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Stage Hunk</source>
        <translation>ハンクをステージ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Revert Hunk</source>
        <translation>ハンクを元に戻す</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy Diff</source>
        <translation>差分をコピー</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>git apply --cached for this hunk only</source>
        <translation>このハンクだけに git apply --cached を実行</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>git apply --reverse — discard this hunk in the working copy</source>
        <translation>git apply --reverse — 作業コピーでこのハンクを破棄</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy unified-diff text to clipboard</source>
        <translation>unified diff 形式のテキストをクリップボードにコピー</translation>
    </message>
    <message>
        <location line="+62"/>
        <source>Stage failed (%1): %2</source>
        <translation>ステージに失敗しました (%1): %2</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Revert failed (%1): %2</source>
        <translation>元に戻せませんでした (%1): %2</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Cannot synthesize patch (%1).</source>
        <translation>パッチを生成できません (%1)。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Copied!</source>
        <translation>コピーしました!</translation>
    </message>
</context>
<context>
    <name>HexEditorDialog</name>
    <message>
        <location filename="../src/hexeditor.cpp" line="+20"/>
        <source>Hex Editor — %1</source>
        <translation>16進エディター — %1</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Close</source>
        <translation>閉じる</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Error: Cannot open file</source>
        <translation>エラー: ファイルを開けません</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>File: %1 | Size: %2 bytes | Showing: %3 bytes</source>
        <translation>ファイル: %1 | サイズ: %2 バイト | 表示: %3 バイト</translation>
    </message>
    <message>
        <location line="+46"/>
        <source>&lt;br&gt;&lt;span style=&apos;color:#DCDCAA;&apos;&gt;[Showing first %1 of %2 bytes]&lt;/span&gt;</source>
        <translation>&lt;br&gt;&lt;span style=&apos;color:#DCDCAA;&apos;&gt;[%2 バイト中、最初の %1 バイトを表示]&lt;/span&gt;</translation>
    </message>
</context>
<context>
    <name>HttpEditorSupport</name>
    <message>
        <location filename="../src/http_editor_support.cpp" line="+98"/>
        <source>Send Request</source>
        <translation>リクエストを送信</translation>
    </message>
</context>
<context>
    <name>HttpFile</name>
    <message>
        <location filename="../src/http_file.cpp" line="+370"/>
        <source>%1 at offset %2</source>
        <translation>%1 (オフセット %2)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>top level is not an object</source>
        <translation>最上位がオブジェクトではありません</translation>
    </message>
</context>
<context>
    <name>InlineEditDialog</name>
    <message>
        <location filename="../src/inlineedit.cpp" line="+51"/>
        <source>Inline Edit</source>
        <translation>インライン編集</translation>
    </message>
    <message numerus="yes">
        <location line="+20"/>
        <source>%1 · %n line(s)</source>
        <extracomment>%1 = language name, %n = number of selected lines</extracomment>
        <translation>
            <numerusform>%1 · %n 行</numerusform>
        </translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Tell me what you want… (e.g. &quot;convert to async/await&quot;, &quot;add error handling&quot;, &quot;rewrite as one expression&quot;)</source>
        <translation>何をしたいか入力してください… (例: 「async/await に変換」「エラー処理を追加」「1 つの式に書き換え」)</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+36"/>
        <location line="+52"/>
        <source>Cancel</source>
        <translation>キャンセル</translation>
    </message>
    <message>
        <location line="-87"/>
        <source>Send</source>
        <translation>送信</translation>
    </message>
    <message>
        <location line="+23"/>
        <location line="+148"/>
        <source>Generating…</source>
        <translation>生成中…</translation>
    </message>
    <message>
        <location line="-89"/>
        <source>&lt;span style=&apos;color:%1&apos;&gt;red&lt;/span&gt; = removed · &lt;span style=&apos;color:%2&apos;&gt;green&lt;/span&gt; = added</source>
        <translation>&lt;span style=&apos;color:%1&apos;&gt;赤&lt;/span&gt; = 削除 · &lt;span style=&apos;color:%2&apos;&gt;緑&lt;/span&gt; = 追加</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Apply</source>
        <translation>適用</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Close</source>
        <translation>閉じる</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Retry</source>
        <translation>再試行</translation>
    </message>
    <message>
        <location line="+92"/>
        <source>AI returned an empty response. Try a different instruction or model.</source>
        <translation>AI から空の応答が返されました。別の指示かモデルをお試しください。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>AI request failed: %1</source>
        <translation>AI リクエストに失敗しました: %1</translation>
    </message>
</context>
<context>
    <name>InstallKind</name>
    <message>
        <location filename="../src/install_kind.cpp" line="+99"/>
        <source>MSI installer</source>
        <translation>MSI インストーラー</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>per-user setup</source>
        <translation>ユーザーごとのセットアップ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>portable zip</source>
        <translation>ポータブル zip</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>unknown</source>
        <comment>install kind</comment>
        <translation>不明</translation>
    </message>
</context>
<context>
    <name>MainWindow</name>
    <message>
        <location filename="../src/mainwindow.cpp" line="+1014"/>
        <source>&lt;h1&gt;Notepatra Help Guide&lt;/h1&gt;
&lt;p&gt;Open this guide from the top &lt;b&gt;?&lt;/b&gt; menu whenever you need to understand what a built-in tool does or where a feature lives. The icon row exposes the major workflows quickly; the menus expose the rest of the editor.&lt;/p&gt;

</source>
        <translation>&lt;h1&gt;Notepatra ヘルプガイド&lt;/h1&gt;
&lt;p&gt;組み込みツールの働きや機能の場所を知りたいときは、いつでも上部の &lt;b&gt;?&lt;/b&gt; メニューからこのガイドを開いてください。アイコン列からは主なワークフローにすばやくアクセスでき、メニューからはエディターのその他の機能を利用できます。&lt;/p&gt;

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
        <translation>&lt;h2&gt;はじめに&lt;/h2&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;ファイルの作成と表示:&lt;/b&gt; &lt;code&gt;Ctrl+N&lt;/code&gt;、&lt;code&gt;Ctrl+O&lt;/code&gt;、ドラッグ アンド ドロップ、または [ファイル] メニューを使います。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;作業の保存と復元:&lt;/b&gt; セッションの復元とクラッシュからの復旧が組み込まれています。変更されたファイルは復旧用ストレージに自動保存されます。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;ワークスペースのナビゲーション:&lt;/b&gt; フォルダーをワークスペースとして開き、&lt;code&gt;Ctrl+Shift+E&lt;/code&gt; でサイドバーからファイルを参照します。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;ステータスバー:&lt;/b&gt; 下部のバーには、行、列、言語、エンコード、改行コード、行数、長さ、単語数が表示されます。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;機能の場所:&lt;/b&gt; 主な組み込みツールはアイコン列に、組み込みツールとフォーマッターパネルは &lt;b&gt;ツール&lt;/b&gt; メニューに、小さな補助機能は &lt;b&gt;ユーティリティ&lt;/b&gt; メニューに、インストールしたプラグインは &lt;b&gt;プラグイン&lt;/b&gt; メニューにあります。macOS では、ユーティリティとプラグインは [ツール] メニューの末尾にあります。&lt;/li&gt;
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
        <translation>&lt;h2&gt;基本的な編集&lt;/h2&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;構文の強調表示:&lt;/b&gt; [言語] メニューを使うか、ファイルの拡張子から自動検出されます。Notepatra は Python、JavaScript、C/C++、Java、SQL、JSON、HTML、CSS、Bash、YAML、Markdown、Lua など、幅広いレキサーに対応しています。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;コード編集ツール:&lt;/b&gt; 元に戻す/やり直し、複数タブでの編集、かっこの対応付け、ブックマーク、行の複製、行の移動、コメントの切り替え、空白の整理、改行コードの変換、大文字/小文字の変換が組み込まれています。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;検索:&lt;/b&gt; 検索、置換、正規表現検索、ファイル内検索、指定行へ移動、ブックマーク間の移動、結果パネルでの移動が統合されています。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;表示の制御:&lt;/b&gt; 折り返し、折りたたみ/展開、空白文字と改行コードの表示、インデントガイド、ズーム、全画面表示は [表示] メニューから利用できます。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;テーマとフォント:&lt;/b&gt; &lt;b&gt;設定 &amp;gt; テーマ&lt;/b&gt; でライト、ダーク、Monokai を切り替えられます。既定のエディターフォントは、アプリ全体で落ち着いた目に優しい表示になるよう調整されています。&lt;/li&gt;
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
        <translation type="vanished">&lt;h2&gt;組み込みツール列&lt;/h2&gt;
&lt;h3&gt;AIアシスタント&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;タブで開き、ローカルの Ollama モデルで動作します。&lt;/li&gt;
&lt;li&gt;コードの説明、バグ探し、リファクタリング、テストの生成、コメントの追加、翻訳、最適化、ドキュメントの下書きに使えます。&lt;/li&gt;
&lt;li&gt;クリップボタンで、テキストファイル、画像、PDF、Office ドキュメントを追加のプロンプトコンテキストとして添付できます。&lt;/li&gt;
&lt;li&gt;マイクボタンは、ローカルでの録音と &lt;code&gt;whisper&lt;/code&gt; CLI が利用できる場合に音声入力に対応します。&lt;/li&gt;
&lt;li&gt;&lt;code&gt;リセット&lt;/code&gt; ボタンは、表示中のチャットとアシスタントのセッション状態を消去します。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;AI対話ログ:&lt;/b&gt; ローカルかクラウドかを問わず、Noter の抽出も含めて、あらゆる AI バックエンドへのリクエストとレスポンスはすべて 7 日間記録され、&lt;b&gt;機能 &amp;gt; AI対話ログ…&lt;/b&gt; で閲覧できます。認証情報を除去した監査用の表です。既定でオンになっており、&lt;b&gt;設定 &amp;gt; AI&lt;/b&gt; でオフにできます。&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;ターミナル&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;組み込みのターミナルタブを開きます。通常は現在のファイルのディレクトリが起点になります。&lt;/li&gt;
&lt;li&gt;ビルドコマンド、git、パッケージマネージャー、ちょっとしたシェル作業に便利です。&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;比較&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;[比較] から、ファイルやタブを左右に並べて比較できます。&lt;/li&gt;
&lt;li&gt;ナビゲーションボタンで差分の間を移動し、&lt;code&gt;再比較&lt;/code&gt; で変更後の差分を再計算します。&lt;/li&gt;
&lt;li&gt;変更された行と文字単位の編集は別々に強調表示されるため、変更された行と変更された文字の両方を見つけられます。&lt;/li&gt;
&lt;li&gt;ロックの切り替えでペインのロックを解除すると比較モードで直接修正でき、その後 &lt;code&gt;再比較&lt;/code&gt; を押します。&lt;/li&gt;
&lt;li&gt;概要バーで、ファイルのペア全体のどこに差分があるかをひと目で把握できます。&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;JSON / HTML / SQL / かっこ&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;JSONツール:&lt;/b&gt; 整形、圧縮、不正な JSON の修正、変更前後の出力の比較、必要に応じてローカル AI による修正。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;HTMLツール:&lt;/b&gt; 専用のツールパネルで HTML 系のコンテンツを整形・整理します。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;SQLフォーマッター:&lt;/b&gt; SQL を大文字/小文字で整形し、変更前後の比較にも対応します。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;かっこツール:&lt;/b&gt; コード整理のための、かっこの対応付けと構造編集の補助機能です。&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;REST と Git&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;RESTクライアント:&lt;/b&gt; &lt;code&gt;.http&lt;/code&gt; / &lt;code&gt;.rest&lt;/code&gt; ファイルで &lt;code&gt;%9&lt;/code&gt; (ツール &amp;gt; リクエストを送信) を押すと、カーソル位置のリクエストを送信します。&lt;code&gt;{{variables}}&lt;/code&gt;、&lt;code&gt;http-client.env.json&lt;/code&gt; の環境、cURL のインポート / cURL としてコピー、リクエスト履歴に対応しています。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Gitガター:&lt;/b&gt; 変更されたファイルでは、エディターの余白に変更行のマーカーが直接表示されます。&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Noter&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;code&gt;Ctrl+Alt+N&lt;/code&gt; (またはアイコン列、または &lt;b&gt;機能 &amp;gt; Noter — Meeting Thinkpad&lt;/b&gt;) で Noter を切り替えます: タブを開き、タブにフォーカスがある状態でもう一度押すと閉じます。Noter は 2 ペインの会議用ワークスペースです (左にノート一覧、右にエディター)。完全にローカルで動作し、ノートは &lt;code&gt;~/Documents/Notepatra/Noter/&lt;/code&gt; に保存されます。アカウントもボットもありません。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;+ Noter&lt;/b&gt; (または &lt;code&gt;Ctrl+Alt+M&lt;/code&gt;) でノートを作成します。上部の小さなツールバーで &lt;b&gt;Action Items&lt;/b&gt; / &lt;b&gt;What I plan&lt;/b&gt; / &lt;b&gt;To-dos&lt;/b&gt; のセクション見出しとチェックボックス付きの箇条書きを挿入できます。チェックボックスをクリックすると完了になり、その行に取り消し線が引かれます。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;抽出&lt;/b&gt; (フッターのボタンまたは &lt;code&gt;Ctrl+Alt+E&lt;/code&gt;) は、設定した AI バックエンドでノートを処理し、短い&lt;b&gt;要約&lt;/b&gt;と&lt;b&gt;アクション項目、決定事項、質問、リスク&lt;/b&gt;を返します。時刻に言及したアクション (「明日 10 時にビルドを出荷」) は、その日時があらかじめ入力された状態で返されます。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;リマインダー:&lt;/b&gt; ノートを右クリックしてリマインダーを設定するか、抽出結果からアクション項目を直接スケジュールします (それぞれにカレンダーと時刻の選択があります)。すべてのリマインダーはサイドバー中央の &lt;b&gt;リマインダー&lt;/b&gt; セクションに、&lt;i&gt;期限切れ / 今日 / 今週 / 後で&lt;/i&gt; に分けて表示されます — クリックでノートを開き、鉛筆で時刻を変更し、✕ で削除します。Notepatra が起動していれば、期限の時刻にデスクトップ通知が表示されます — Noter タブを開いている必要はありません。Notepatra を閉じている間に期限が来たリマインダーは、次回の起動時に 1 つの通知にまとめて届きます。抽出を再実行すると、スケジュール済みの項目にはフラグが付くため、重複しません。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Noter のショートカット&lt;/b&gt; (Noter タブにフォーカスがあるときに有効): &lt;code&gt;Ctrl+Alt+M&lt;/code&gt; 新しいノート、&lt;code&gt;Ctrl+Alt+J&lt;/code&gt; ノートの検索ボックスへ移動 (ノート間のクイック切り替え)、&lt;code&gt;Ctrl+Alt+E&lt;/code&gt; 抽出、&lt;code&gt;Ctrl+Alt+T&lt;/code&gt; サイドバーのリマインダーセクションへ移動、&lt;code&gt;Ctrl+Alt+B&lt;/code&gt; サイドバーの表示/非表示、&lt;code&gt;Ctrl+Alt+P&lt;/code&gt; 現在のノートを別ウィンドウに切り離す、&lt;code&gt;F4&lt;/code&gt; 現在の行のチェックボックスを切り替え。&lt;code&gt;Ctrl+Alt+N&lt;/code&gt; はどこからでも Noter タブ自体を切り替えます。&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;パスワード生成ツール&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;アイコン列 (&lt;b&gt;AI&lt;/b&gt; の隣) または &lt;b&gt;ツール &amp;gt; パスワード生成ツール — パスワード / パスフレーズ / SSHキー&lt;/b&gt; で切り替えます: タブにフォーカスがある状態でもう一度押すと閉じます。完全にオフラインで動作し、単語リストのダウンロードも、ネットワーク通信も、バックエンドもありません。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;3 つのページ&lt;/b&gt;があり、左のレールから &lt;code&gt;Alt+1&lt;/code&gt;、&lt;code&gt;Alt+2&lt;/code&gt;、&lt;code&gt;Alt+3&lt;/code&gt; で選びます。&lt;i&gt;パスワード&lt;/i&gt; は a-z、A-Z、0-9 と、シェルで安全な記号セット (コマンドライン、YAML ファイル、接続文字列に貼り付けても壊れないよう、引用符、バックスラッシュ、バッククォート、パイプは除外) から 1 文字ずつ選びます。独自の文字を追加したり、紛らわしい文字 &lt;code&gt;0 O 1 l I&lt;/code&gt; を除外したり、各セットから少なくとも 1 文字を必須にしたりできます。&lt;i&gt;パスフレーズ&lt;/i&gt; は 2,048 語の組み込みリストから単語をつなげるため、1 語あたりちょうど 11 ビットになります。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;SSHキー。&lt;/b&gt; OpenSSH の鍵ペアを生成します — Ed25519 (推奨)、ECDSA P-256 / P-384、RSA 3072 / 4096、または RSA 2048 (レガシー)。省略可能なパスフレーズを指定すると、&lt;code&gt;ssh-keygen&lt;/code&gt; と同じ方法で秘密鍵を暗号化します。コメントは意図的に&lt;b&gt;空&lt;/b&gt;にしています: &lt;code&gt;ssh-keygen&lt;/code&gt; はそこに &lt;code&gt;user@host&lt;/code&gt; を入れるため、鍵を貼り付けたすべての &lt;code&gt;authorized_keys&lt;/code&gt; にユーザー名とマシン名がコピーされてしまいます。公開鍵の行とその SHA256 フィンガープリントはすぐに表示されます。秘密鍵は &lt;b&gt;秘密鍵を表示&lt;/b&gt; にチェックを付けるまで非表示のままです。&lt;b&gt;秘密鍵を保存…&lt;/b&gt; は書き込む前にファイルを &lt;code&gt;0600&lt;/code&gt; に設定し、上書きを拒否し、隣に &lt;code&gt;.pub&lt;/code&gt; を書き出します。生成は UI スレッドの外で行われるため、RSA-4096 に数秒かかってもウィンドウは固まりません。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;ビット数は実際の値です。&lt;/b&gt; 結果がどれだけ複雑に見えるかの推測ではなく、現在の設定で生成できる異なる値の数の、2 を底とする対数です。&lt;b&gt;各セットから少なくとも 1 文字&lt;/b&gt; にチェックを付けると数値がわずかに下がりますが、それは正しい動作です。この保証によって、いずれかのセットを含まないパスワードがすべて除外されるからです。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;何も保存されません。&lt;/b&gt; このタブはエディターではないため、表示内容が &lt;code&gt;session.json&lt;/code&gt; に書き込まれたり、AI バックエンドに送信されたり、接続中の MCP クライアントから読み取られたりすることはありません。&lt;b&gt;秘密鍵を保存…&lt;/b&gt; を選ばない限り、何もディスクに書き込まれません。&lt;b&gt;コピー&lt;/b&gt; は値をシステムのクリップボードに入れ、30 秒後に消去します (その間に別のものをコピーした場合を除く) — この消去は秘密鍵に対して働き、公開鍵には働きません。ファイルに入れたい場合は &lt;b&gt;エディターに挿入&lt;/b&gt; または &lt;b&gt;新しいタブで開く&lt;/b&gt; を使ってください。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;乱数&lt;/b&gt; は、パスワード、パスフレーズ、鍵のいずれも、Rust コアを通じてオペレーティングシステムの乱数源から取得します。&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;プレビューペイン&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;表示 &amp;gt; プレビューペイン&lt;/b&gt; (&lt;code&gt;%7&lt;/code&gt;、またはアイコン列の &lt;b&gt;プレビュー&lt;/b&gt;) で、現在のタブを描画するペインをエディターの横に開きます。タブを切り替えるとそれに追従します。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Markdown&lt;/b&gt; と &lt;b&gt;HTML&lt;/b&gt; のタブは、入力に合わせてライブで描画されます。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;HTML の描画:&lt;/b&gt; Lite 版とすべての macOS ビルドは基本的な描画 (古い HTML と CSS の一部のみ、スクリプトなし) を使います。その場合、ヘッダーに &lt;b&gt;HTML プレビュー (基本)&lt;/b&gt; と表示されます。Linux と Windows の Full 版は、スクリプトを無効にし、ネットワークから何も読み込まないブラウザーエンジンを使い、約 1.5 MB を超えるファイルでは基本的な描画に切り替えます。ヘッダーの下の行に、どちらで表示しているかが示されます。&lt;/li&gt;
&lt;li&gt;ペインのヘッダーにある &lt;b&gt;ブラウザーで開く&lt;/b&gt; (HTML タブのみ) は、保存済みのファイルを既定のブラウザーで開き、実際のページを表示します。表示されるのは最後に保存したバージョンなので、先に保存してください。無題のタブは、開く前に保存する必要があります。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Jupyter ノートブック&lt;/b&gt; (&lt;code&gt;.ipynb&lt;/code&gt;) は読み取り専用で表示されます: Markdown とコードのセル、およびその保存済みの出力。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;SQL ノートブック:&lt;/b&gt; &lt;code&gt;-- %%&lt;/code&gt; 行で区切られた SQL ファイルはセルの一覧になります。保存済みの接続を選び、セルの &lt;b&gt;実行&lt;/b&gt;、&lt;b&gt;すべて実行&lt;/b&gt;、またはエディターで &lt;code&gt;%8&lt;/code&gt; を押してカーソル位置のセルを実行します。セルは 1 つずつ実行されます。&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;データ分析&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;AIドックのモードの 1 つです: ドックを開き (&lt;code&gt;%3&lt;/code&gt;)、&lt;b&gt;データ&lt;/b&gt; を選びます。データについて普通の言葉で質問すると、アシスタントが CSV ファイルと保存済みのデータベース接続にクエリを実行し、チャット内にグラフをインラインで描画します。&lt;/li&gt;
&lt;li&gt;データモードには保存済みの接続が少なくとも 1 つ必要です。データ行の &lt;b&gt;接続の管理…&lt;/b&gt; で追加してください: SQLite、PostgreSQL、MySQL、SQL Server、および Full 版では DuckDB。&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;ダイアグラム&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;ツール &amp;gt; ダイアグラム — フロー / ER / システム (.npd)&lt;/b&gt; (またはアイコン列の &lt;b&gt;ダイアグラム&lt;/b&gt;) でダイアグラムタブを切り替えます: 片側に &lt;code&gt;.npd&lt;/code&gt; テキスト、もう片側にライブキャンバスが表示されます。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;新規&lt;/b&gt; はフローチャート、ER図、システム設計のテンプレートから始めます。&lt;b&gt;AI 生成&lt;/b&gt; は説明を &lt;code&gt;.npd&lt;/code&gt; に変換し、挿入前に確認できます。&lt;b&gt;Mermaid をインポート&lt;/b&gt; は貼り付けた Mermaid のフローチャートを変換します。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;エクスポート&lt;/b&gt; は PNG、JPEG、PDF に加え、ビルドに Qt SVG が含まれる場合は SVG と HTML を書き出します。&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;MCP サイドカー (notepatra-mcp)&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;code&gt;notepatra-mcp&lt;/code&gt; は独立した省略可能なプログラムで、Claude Desktop、Claude Code などの MCP クライアントが、開いているタブの参照、検索、Noter のノートの読み取り、そして承認を得たうえでの編集と保存を行えるようにします。&lt;/li&gt;
&lt;li&gt;&lt;code&gt;cargo install notepatra-mcp&lt;/code&gt; またはリリースページからインストールし、実行中のエディターと通信できるよう &lt;code&gt;--socket&lt;/code&gt; フラグを付けてクライアントに登録してください。&lt;/li&gt;
&lt;li&gt;ローカル専用です: クライアントが stdio 経由で起動し、ユーザーごとのローカルソケット (Windows では名前付きパイプ) を通じて Notepatra に接続します。&lt;/li&gt;
&lt;li&gt;書き込みのたびに Notepatra 内に &lt;b&gt;承認 / 拒否&lt;/b&gt; カードが表示され、応答しなければ自動的に拒否されます。認証情報ファイル (SSHキー、&lt;code&gt;.env&lt;/code&gt;、&lt;code&gt;*.pem&lt;/code&gt; など) はこれを通じて読み取ることはできません。&lt;/li&gt;
&lt;li&gt;クライアントごとの設定例: &lt;a href=&quot;https://notepatra.org/mcp.html&quot;&gt;notepatra.org/mcp.html&lt;/a&gt;&lt;/li&gt;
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
        <translation type="vanished">&lt;h2&gt;ツール、ユーティリティ、パネル&lt;/h2&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Markdown ツール:&lt;/b&gt; 選択範囲をリスト、表、見出し、リンク、コードブロックに変換します。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;16進ビューアー:&lt;/b&gt; 保存済みのファイルを16進表示で開きます。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;ハッシュツール:&lt;/b&gt; MD5、SHA-1、SHA-256、SHA-512 は &lt;b&gt;ツール&lt;/b&gt; メニューで利用できます。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Base64 ツール:&lt;/b&gt; 選択したテキストを &lt;b&gt;ツール&lt;/b&gt; メニューから直接エンコード/デコードします。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;計測ツール:&lt;/b&gt; &lt;b&gt;ツール &amp;gt; 計測&lt;/b&gt; で、ドキュメントのルーラーと十字線によるピクセル計測を、必要なときにオン/オフできます。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;エンコードツール:&lt;/b&gt; UTF-8、BOM、UTF-16、従来のエンコード、改行コードの変換がメニューバーに組み込まれています。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;マクロ:&lt;/b&gt; &lt;b&gt;マクロ&lt;/b&gt; メニューからエディターの操作を記録・再生します。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;プラグイン:&lt;/b&gt; 組み込みのフォーマッターパネルは [ツール] メニューにあり、[プラグイン] メニューにはインストールした互換プラグインが表示されます。&lt;/li&gt;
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
        <translation>&lt;h2&gt;言語とレキサーの動作&lt;/h2&gt;
&lt;ul&gt;
&lt;li&gt;言語は可能な限りファイルの拡張子から検出されますが、&lt;b&gt;言語&lt;/b&gt; メニューからいつでも変更できます。&lt;/li&gt;
&lt;li&gt;一般的でない拡張子のファイルでも、一度手動で言語を設定すれば、すぐに正しいレキサー、折りたたみ、キーワードの強調表示で作業できます。&lt;/li&gt;
&lt;li&gt;同じ言語とテーマのスタイルが、Linux、Windows、macOS、Linux ARM の各ビルドで一貫するよう設計されています。&lt;/li&gt;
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
        <translation>&lt;h2&gt;便利なショートカット&lt;/h2&gt;
&lt;ul&gt;
&lt;li&gt;&lt;code&gt;Ctrl+N&lt;/code&gt; 新規ファイル、&lt;code&gt;Ctrl+O&lt;/code&gt; 開く、&lt;code&gt;Ctrl+S&lt;/code&gt; 保存、&lt;code&gt;Ctrl+W&lt;/code&gt; タブを閉じる&lt;/li&gt;
&lt;li&gt;&lt;code&gt;Ctrl+F&lt;/code&gt; 検索、&lt;code&gt;%4&lt;/code&gt; 置換、&lt;code&gt;Ctrl+Shift+F&lt;/code&gt; ファイル内検索、&lt;code&gt;Ctrl+G&lt;/code&gt; 指定行へ移動&lt;/li&gt;
&lt;li&gt;&lt;code&gt;%3&lt;/code&gt; AIアシスタント、&lt;code&gt;%5&lt;/code&gt; ターミナル、&lt;code&gt;Ctrl+Shift+R&lt;/code&gt; RESTクライアント、&lt;code&gt;%9&lt;/code&gt; リクエストを送信 (.http)、&lt;code&gt;Ctrl+Shift+E&lt;/code&gt; ワークスペース&lt;/li&gt;
&lt;li&gt;&lt;code&gt;Ctrl+Alt+N&lt;/code&gt; Noter の切り替え、&lt;code&gt;Ctrl+Alt+M&lt;/code&gt; Noter で新しいノート (Noter のショートカットの全一覧は上の Noter セクションを参照)&lt;/li&gt;
&lt;li&gt;&lt;code&gt;%6&lt;/code&gt; 全画面表示、&lt;code&gt;Ctrl+=&lt;/code&gt; / &lt;code&gt;Ctrl+-&lt;/code&gt; ズーム、&lt;code&gt;Ctrl+0&lt;/code&gt; ズームをリセット&lt;/li&gt;
&lt;/ul&gt;

</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>&lt;h2&gt;Practical Tip&lt;/h2&gt;
&lt;p&gt;If you are unsure where a feature lives, first check the &lt;b&gt;Help&lt;/b&gt; menu for this guide and the shortcut list. Then use the icon row for the main workflows and the &lt;b&gt;Tools&lt;/b&gt; and &lt;b&gt;Utilities&lt;/b&gt; menus for the deeper editing and utility commands.&lt;/p&gt;
</source>
        <translation>&lt;h2&gt;実用的なヒント&lt;/h2&gt;
&lt;p&gt;機能の場所がわからない場合は、まず &lt;b&gt;ヘルプ&lt;/b&gt; メニューでこのガイドとショートカット一覧を確認してください。次に、主なワークフローにはアイコン列を、より高度な編集やユーティリティのコマンドには &lt;b&gt;ツール&lt;/b&gt; メニューと &lt;b&gt;ユーティリティ&lt;/b&gt; メニューを使ってください。&lt;/p&gt;
</translation>
    </message>
    <message>
        <location line="+265"/>
        <source>Toggle File Explorer · visible inside the AI dock when on (Ctrl+Shift+E)</source>
        <translation>ファイルエクスプローラーの切り替え · オンの場合は AIドック内に表示 (Ctrl+Shift+E)</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>FILES</source>
        <translation>ファイル</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Click to toggle file explorer</source>
        <translation>クリックしてファイルエクスプローラーを切り替え</translation>
    </message>
    <message>
        <location line="+95"/>
        <source>Coding Mode — open something to work on</source>
        <translation>コーディングモード — 作業対象を開いてください</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&lt;b&gt;Coding Mode&lt;/b&gt; works best with a folder or file open so the AI can read, edit, and run git operations against real workspace files.</source>
        <translation>&lt;b&gt;コーディングモード&lt;/b&gt; は、フォルダーやファイルを開いた状態で最も効果を発揮します。AI が実際のワークスペースのファイルを読み取り、編集し、git 操作を実行できるからです。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Pick one — you can always change later:</source>
        <translation>いずれかを選んでください — 後からいつでも変更できます:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open Folder…</source>
        <translation>フォルダーを開く…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Open File…</source>
        <translation>ファイルを開く…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Skip — continue without a workspace</source>
        <translation>スキップ — ワークスペースなしで続行</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Open Folder as Workspace</source>
        <translation>フォルダーをワークスペースとして開く</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Open File(s)</source>
        <translation>ファイルを開く</translation>
    </message>
    <message>
        <location line="+2243"/>
        <location line="+27"/>
        <source>Save failed</source>
        <translation>保存に失敗しました</translation>
    </message>
    <message>
        <location filename="../src/save_report.h" line="+44"/>
        <source>Could not write to:

%1</source>
        <translation>次の場所に書き込めませんでした:

%1</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="-1955"/>
        <source>Restoring session...</source>
        <translation>セッションを復元しています...</translation>
    </message>
    <message>
        <location line="+1639"/>
        <source>Could not open: %1 (not found or not a file)</source>
        <translation>開けませんでした: %1 (見つからないか、ファイルではありません)</translation>
    </message>
    <message>
        <source>Could not write to:

%1

The file may be read-only, locked by another application, or you may lack write permission.</source>
        <translation type="vanished">次の場所に書き込めませんでした:

%1

ファイルが読み取り専用か、別のアプリケーションにロックされているか、書き込み権限がない可能性があります。</translation>
    </message>
    <message>
        <location line="+374"/>
        <source>Save As</source>
        <translation>名前を付けて保存</translation>
    </message>
    <message>
        <source>Could not write to:

%1

The path may be invalid, the target drive read-only, or you may lack write permission.</source>
        <translation type="vanished">次の場所に書き込めませんでした:

%1

パスが無効か、書き込み先のドライブが読み取り専用か、書き込み権限がない可能性があります。</translation>
    </message>
    <message>
        <location line="+70"/>
        <location line="+55"/>
        <source>Save</source>
        <translation>保存</translation>
    </message>
    <message>
        <location line="-54"/>
        <location line="+55"/>
        <source>Save changes to %1?</source>
        <translation>%1 への変更を保存しますか?</translation>
    </message>
    <message>
        <source>Could not write to:

%1

Close cancelled — your edits are still in the tab.</source>
        <translation type="vanished">次の場所に書き込めませんでした:

%1

閉じる操作をキャンセルしました — 編集内容はタブに残っています。</translation>
    </message>
    <message>
        <location line="-39"/>
        <source>Save File</source>
        <translation>ファイルを保存</translation>
    </message>
    <message>
        <source>Could not write to:

%1

Close cancelled.</source>
        <translation type="vanished">次の場所に書き込めませんでした:

%1

閉じる操作をキャンセルしました。</translation>
    </message>
    <message>
        <location line="+202"/>
        <location line="+16"/>
        <location line="+5"/>
        <source>Rename</source>
        <translation>名前の変更</translation>
    </message>
    <message>
        <location line="-20"/>
        <source>New filename:</source>
        <translation>新しいファイル名:</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>&quot;%1&quot; is not a valid file name. A name cannot contain a path separator.</source>
        <translation>「%1」は有効なファイル名ではありません。名前にパス区切り文字を含めることはできません。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>A file named &quot;%1&quot; already exists in this folder.

Nothing was renamed.</source>
        <translation>「%1」という名前のファイルがこのフォルダーにすでに存在します。

名前は変更されていません。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Rename failed</source>
        <translation>名前の変更に失敗しました</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not rename &quot;%1&quot; to &quot;%2&quot;.

%3</source>
        <translation>「%1」の名前を「%2」に変更できませんでした。

%3</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>&amp;File</source>
        <translation>ファイル(&amp;F)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;New</source>
        <translation>新規(&amp;N)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Open...</source>
        <translation>開く(&amp;O)...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Open</source>
        <translation>開く</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>All Files (*)</source>
        <comment>file dialog filter: translate the words only; keep (*) and add no other ASCII parentheses</comment>
        <translation>すべてのファイル (*)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open Folder as Workspace...</source>
        <translation>フォルダーをワークスペースとして開く...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open Folder</source>
        <translation>フォルダーを開く</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Reload from Disk</source>
        <translation>ディスクから再読み込み</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&amp;Save</source>
        <translation>保存(&amp;S)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save &amp;As...</source>
        <translation>名前を付けて保存(&amp;A)...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save a Copy As...</source>
        <translation>コピーを保存...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Save a Copy As</source>
        <translation>コピーを保存</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Save All</source>
        <translation>すべて保存</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Rename...</source>
        <translation>名前の変更...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&amp;Close</source>
        <translation>閉じる(&amp;C)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close All</source>
        <translation>すべて閉じる</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close All BUT This</source>
        <translation>このタブ以外をすべて閉じる</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Close All to the Left</source>
        <translation>左側のタブをすべて閉じる</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Close All to the Right</source>
        <translation>右側のタブをすべて閉じる</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&amp;Print...</source>
        <translation>印刷(&amp;P)...</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Recent &amp;Files</source>
        <translation>最近使ったファイル(&amp;F)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>E&amp;xit</source>
        <translation>終了(&amp;X)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&amp;Edit</source>
        <translation>編集(&amp;E)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Undo</source>
        <translation>元に戻す(&amp;U)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Redo</source>
        <translation>やり直し(&amp;R)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Cu&amp;t</source>
        <translation>切り取り(&amp;T)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Copy</source>
        <translation>コピー(&amp;C)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Paste</source>
        <translation>貼り付け(&amp;P)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Delete</source>
        <translation>削除(&amp;D)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Select &amp;All</source>
        <translation>すべて選択(&amp;A)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy to Clipboard</source>
        <translation>クリップボードにコピー</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy Full Path</source>
        <translation>フルパスをコピー</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy Filename</source>
        <translation>ファイル名をコピー</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy Directory</source>
        <translation>ディレクトリのパスをコピー</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Convert Case to</source>
        <translation>大文字/小文字の変換</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;UPPERCASE</source>
        <translation>大文字(&amp;U)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&amp;lowercase</source>
        <translation>小文字(&amp;L)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&amp;Proper Case</source>
        <translation>単語の先頭を大文字(&amp;P)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&amp;Sentence case</source>
        <translation>文の先頭を大文字(&amp;S)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&amp;iNVERT cASE</source>
        <translation>大文字と小文字を反転(&amp;I)</translation>
    </message>
    <message>
        <source>Line Opera&amp;tions</source>
        <translation type="vanished">行の操作(&amp;L)</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>&amp;Duplicate Current Line</source>
        <translation>現在の行を複製(&amp;D)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>D&amp;elete Current Line</source>
        <translation>現在の行を削除(&amp;E)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Move Line &amp;Up</source>
        <translation>行を上へ移動(&amp;U)</translation>
    </message>
    <message>
        <source>Move Line &amp;Down</source>
        <translation type="vanished">行を下へ移動(&amp;N)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Sort Lexicographically &amp;Ascending</source>
        <translation>辞書順で昇順に並べ替え(&amp;A)</translation>
    </message>
    <message>
        <source>Sort Lexicographically &amp;Descending</source>
        <translation type="vanished">辞書順で降順に並べ替え(&amp;S)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Sort as &amp;Integers Ascending</source>
        <translation>整数として昇順に並べ替え(&amp;I)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Sort as Integers Descending</source>
        <translation>整数として降順に並べ替え</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Sort by &amp;Length Ascending</source>
        <translation>長さで昇順に並べ替え(&amp;L)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Sort by Length Descending</source>
        <translation>長さで降順に並べ替え</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&amp;Remove Duplicate Lines</source>
        <translation>重複行を削除(&amp;R)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Remove Consecutive Duplicate Lines</source>
        <translation>連続する重複行を削除</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Remove Empty Lines</source>
        <translation>空行を削除</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Remove Blank Lines</source>
        <translation>空行を削除 (空白文字だけの行も含む)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>&amp;Join Lines</source>
        <translation>行を結合(&amp;J)</translation>
    </message>
    <message>
        <source>&amp;Reverse Line Order</source>
        <translation type="vanished">行の順序を反転(&amp;O)</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Comment/Uncomment</source>
        <translation>コメント/コメント解除</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle &amp;Line Comment</source>
        <translation>行コメントの切り替え(&amp;L)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Toggle &amp;Block Comment</source>
        <translation>ブロックコメントの切り替え(&amp;B)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>&amp;Comment Line</source>
        <translation>行をコメント化(&amp;C)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&amp;Uncomment Line</source>
        <translation>行のコメントを解除(&amp;U)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Co&amp;mment Block</source>
        <translation>ブロックをコメント化(&amp;M)</translation>
    </message>
    <message>
        <source>Un&amp;comment Block</source>
        <translation type="vanished">ブロックのコメントを解除(&amp;E)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Blank Operations</source>
        <translation>空白の操作</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Trim &amp;Trailing Space</source>
        <translation>行末の空白を削除(&amp;T)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Trim &amp;Leading Space</source>
        <translation>行頭の空白を削除(&amp;L)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Trim &amp;Both</source>
        <translation>行頭と行末の空白を削除(&amp;B)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>TAB to &amp;Space</source>
        <translation>タブをスペースに変換(&amp;S)</translation>
    </message>
    <message>
        <source>Space to TA&amp;B</source>
        <translation type="vanished">スペースをタブに変換(&amp;A)</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>EOL Conversion</source>
        <translation>改行コードの変換</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Insert</source>
        <translation>挿入</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Date &amp;Time (short)  — 2026-04-20 13:45</source>
        <translation>日時 (短い形式)(&amp;T)  — 2026-04-20 13:45</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&amp;Date (yyyy-MM-dd)</source>
        <translation>日付 (yyyy-MM-dd)(&amp;D)</translation>
    </message>
    <message>
        <source>Date (long)  — April 20, 2026</source>
        <translation type="vanished">日付 (長い形式)  — 2026年4月20日</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>T&amp;ime (HH:mm:ss)</source>
        <translation>時刻 (HH:mm:ss)(&amp;I)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>ISO 8601 timestamp</source>
        <translation>ISO 8601 タイムスタンプ</translation>
    </message>
    <message>
        <location line="+77"/>
        <source>&amp;Search</source>
        <translation>検索(&amp;S)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Find...</source>
        <translation>検索(&amp;F)...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find in Files...</source>
        <translation>ファイル内検索...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find &amp;Next</source>
        <translation>次を検索(&amp;N)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Find &amp;Previous</source>
        <translation>前を検索(&amp;P)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&amp;Replace...</source>
        <translation>置換(&amp;R)...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Mark...</source>
        <translation>マーク(&amp;M)...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&amp;Go to Line...</source>
        <translation>指定行へ移動(&amp;G)...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Go to Matching &amp;Brace</source>
        <translation>対応するかっこへ移動(&amp;B)</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Bookmarks</source>
        <translation>ブックマーク</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle Bookmark</source>
        <translation>ブックマークの切り替え</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Next Bookmark</source>
        <translation>次のブックマーク</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Previous Bookmark</source>
        <translation>前のブックマーク</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Clear All Bookmarks</source>
        <translation>すべてのブックマークを解除</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&amp;View</source>
        <translation>表示(&amp;V)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Always on Top</source>
        <translation>常に手前に表示</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Toggle Full-Screen Mode</source>
        <translation>全画面表示の切り替え</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Preview Pane</source>
        <translation>プレビューペイン</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>Run SQL Cell</source>
        <translation>SQL セルを実行</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Run SQL Cell and Advance</source>
        <translation>SQL セルを実行して次へ</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>Show Symbol</source>
        <translation>記号を表示</translation>
    </message>
    <message>
        <location line="+38"/>
        <source>Show Space and Tab</source>
        <translation>スペースとタブを表示</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show End of Line</source>
        <translation>改行を表示</translation>
    </message>
    <message>
        <source>Show Non-Printing Characters</source>
        <translation type="vanished">印字されない文字を表示</translation>
    </message>
    <message>
        <source>Reveal invisible Unicode characters such as ZWSP, NBSP and bidirectional controls</source>
        <translation type="vanished">ZWSP、NBSP、双方向制御文字などの不可視の Unicode 文字を表示します</translation>
    </message>
    <message>
        <source>Show Control Characters &amp;&amp; Unicode EOL</source>
        <translation type="vanished">制御文字 &amp;&amp; Unicode の改行を表示</translation>
    </message>
    <message>
        <source>Reveal C0/C1 control characters and NEL, LS and PS</source>
        <translation type="vanished">C0/C1 制御文字と NEL、LS、PS を表示します</translation>
    </message>
    <message>
        <source>Show Every Other Invisible Character</source>
        <translation type="vanished">その他すべての不可視文字を表示</translation>
    </message>
    <message>
        <source>Everything Notepad++&apos;s tables miss: variation selectors, tag characters, Hangul fillers and the rest of Unicode&apos;s format category</source>
        <translation type="vanished">Notepad++ の表に含まれないすべての文字: 異体字セレクター、タグ文字、ハングルのフィラー、その他の Unicode の書式文字カテゴリ</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Show All Characters</source>
        <translation>すべての文字を表示</translation>
    </message>
    <message>
        <source>Non-Printing Character Display</source>
        <translation type="vanished">印字されない文字の表示方法</translation>
    </message>
    <message>
        <source>Abbreviation</source>
        <translation type="vanished">略称</translation>
    </message>
    <message>
        <location line="+38"/>
        <source>Draw U+200B as &quot;ZWSP&quot;</source>
        <translation>U+200B を「ZWSP」として表示</translation>
    </message>
    <message>
        <source>Codepoint</source>
        <translation type="vanished">コードポイント</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Draw U+200B as &quot;U+200B&quot;</source>
        <translation>U+200B を「U+200B」として表示</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Show Indent Guide</source>
        <translation>インデントガイドを表示</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Show Wrap Symbol</source>
        <translation>折り返し記号を表示</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Zoom</source>
        <translation>ズーム</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Zoom In</source>
        <translation>拡大</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Zoom Out</source>
        <translation>縮小</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Restore Default Zoom</source>
        <translation>既定のズームに戻す</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Word Wrap</source>
        <translation>折り返し</translation>
    </message>
    <message>
        <location line="+26"/>
        <location line="+1"/>
        <source>Fold All</source>
        <translation>すべて折りたたむ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Unfold All</source>
        <translation>すべて展開</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Summary...</source>
        <translation>概要...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Summary</source>
        <translation>概要</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Path: %1
Lines: %2
Length: %3
Language: %4
Encoding: %5
EOL: %6</source>
        <translation>パス: %1
行数: %2
長さ: %3
言語: %4
エンコード: %5
改行コード: %6</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>(unsaved)</source>
        <translation>(未保存)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Folder as Workspace</source>
        <translation>フォルダーをワークスペースとして表示</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Folder as Workspace requires Coding mode in the AI dock.</source>
        <translation>[フォルダーをワークスペースとして表示] を使うには、AIドックでコーディングモードにする必要があります。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Function List</source>
        <translation>関数リスト</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>&amp;Tools</source>
        <translation>ツール(&amp;T)</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>AI</source>
        <translation>AI</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Dock AI Assistant on Right</source>
        <translation>AIアシスタントを右側にドッキング</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Toggle the AI Assistant as a right-side panel — 3-column layout with file tree on left, editor in middle.</source>
        <translation>AIアシスタントを右側のパネルとして切り替えます — 左にファイルツリー、中央にエディターの 3 列レイアウトになります。</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>AI Assistant</source>
        <translation>AIアシスタント</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Toggle the AI Assistant dock (right side). Persistent chat that sees all your open files + workspace. Configure backends in Settings → Preferences → AI.</source>
        <translation>AIアシスタントのドック (右側) を切り替えます。開いているすべてのファイルとワークスペースを参照できる常設のチャットです。バックエンドは [設定] → [環境設定] → [AI] で設定します。</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>AI Interaction Log…</source>
        <translation>AI対話ログ…</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Audit every request/response sent to cloud or local LLMs in the last 7 days. SQLite-backed, credential-scrubbed, opt-out-able.</source>
        <translation>過去 7 日間にクラウドまたはローカルの LLM に送信されたすべてのリクエスト/レスポンスを監査します。SQLite に保存され、認証情報は除去され、オプトアウトできます。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Search</source>
        <translation>検索</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Recursively search file names AND file contents across a folder tree, streamed to a clickable tree.</source>
        <translation>フォルダーツリー全体でファイル名とファイルの内容の両方を再帰的に検索し、結果をクリック可能なツリーに順次表示します。</translation>
    </message>
    <message>
        <location line="-3"/>
        <location line="+45"/>
        <source>Project Search</source>
        <translation>プロジェクト検索</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Workflow</source>
        <translation>ワークフロー</translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+12"/>
        <source>Terminal</source>
        <translation>ターミナル</translation>
    </message>
    <message>
        <location line="-9"/>
        <source>Opens a terminal in a new tab.</source>
        <translation>新しいタブでターミナルを開きます。</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Markdown Converter</source>
        <translation>Markdown 変換</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Selection → Markdown Table</source>
        <translation>選択範囲 → Markdown の表</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Selection → Markdown List</source>
        <translation>選択範囲 → Markdown のリスト</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Selection → Markdown Code Block</source>
        <translation>選択範囲 → Markdown のコードブロック</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Selection → Bold</source>
        <translation>選択範囲 → 太字</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Selection → Italic</source>
        <translation>選択範囲 → 斜体</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Selection → Link</source>
        <translation>選択範囲 → リンク</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Selection → Heading</source>
        <translation>選択範囲 → 見出し</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>HTML → Markdown (strip tags)</source>
        <translation>HTML → Markdown (タグを除去)</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>REST Client (.http)</source>
        <translation>RESTクライアント (.http)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Opens REST client in a new tab. Select HTTP request first.</source>
        <translation>新しいタブで RESTクライアントを開きます。先に HTTP リクエストを選択してください。</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>REST Client</source>
        <translation>RESTクライアント</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Send Request</source>
        <translation>リクエストを送信</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Send the request under the caret in a .http or .rest file to the REST Client.</source>
        <translation>.http または .rest ファイルでカーソル位置のリクエストを RESTクライアントに送信します。</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>Noter — Meeting Thinkpad (toggle)</source>
        <translation>Noter — Meeting Thinkpad (切り替え)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Toggle Noter — meeting notes with AI Extract (summary + action items) and reminders that fire while Notepatra is running. New note: Ctrl+Alt+M.</source>
        <translation>Noter を切り替えます — AI 抽出 (要約 + アクション項目) と、Notepatra の実行中に通知されるリマインダーを備えた会議メモです。新しいノート: Ctrl+Alt+M。</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Diagram — Flow / ER / System (.npd)</source>
        <translation>ダイアグラム — フロー / ER / システム (.npd)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Author flow charts, ER diagrams and system designs in .npd text with a live canvas preview, AI generation, and PNG/SVG/PDF/HTML export.</source>
        <translation>.npd テキストでフローチャート、ER図、システム設計を作成します。ライブのキャンバスプレビュー、AI による生成、PNG/SVG/PDF/HTML へのエクスポートに対応しています。</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>Password Generator — Passwords / Passphrases / SSH keys</source>
        <translation>パスワード生成ツール — パスワード / パスフレーズ / SSHキー</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Generate random passwords, word passphrases or SSH key pairs (Ed25519, ECDSA, RSA) from the OS random source, with a live entropy readout. Nothing is written to disk until you save a key, and the clipboard self-clears.</source>
        <translation>OS の乱数源から、ランダムなパスワード、単語のパスフレーズ、SSH 鍵ペア (Ed25519、ECDSA、RSA) を生成し、エントロピーをリアルタイムで表示します。鍵を保存するまで何もディスクに書き込まれず、クリップボードは自動的に消去されます。</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>Hex Editor — View Binary</source>
        <translation>16進エディター — バイナリを表示</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Hex Editor</source>
        <translation>16進エディター</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Save the file first to view in hex mode.</source>
        <translation>16進モードで表示するには、先にファイルを保存してください。</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>How AI Assistant Works...</source>
        <translation>AIアシスタントのしくみ...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>AI Assistant — How It Works</source>
        <translation>AIアシスタント — しくみ</translation>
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
        <translation type="vanished">AIアシスタント (Ollama 連携)

前提条件:
  1. Ollama をインストール:  curl -fsSL https://ollama.com/install.sh | sh
  2. モデルをダウンロード:  ollama pull qwen3.5:9b
  3. サーバーを起動:      ollama serve

使い方:
  1. エディターでコードを選択
  2. AIパネルを開く:  Ctrl+Shift+A
  3. アクションをクリック:
       説明         — コードの動作を説明
       バグを探す   — 問題を見つけて修正を提案
       リファクタリング — コードをすっきり書き直す
       テストを作成 — 単体テストを生成
       コメントを追加 — コードに注釈を付ける
       ドキュメントを生成 — docstring/JSDoc を追加
       最適化       — パフォーマンスを改善
       翻訳         — 別の言語に変換
  4. または任意のプロンプトを入力
  5. [カーソル位置に挿入] または [選択範囲を置換] をクリック

モデル: qwen3.5:9b (既定)、llama3.2:3b、codellama:7b、
        deepseek-coder:6.7b、mistral:7b、phi3:mini

処理はすべてローカルで行われます。データがマシンの外に出ることはありません。</translation>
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
        <translation>&lt;h2&gt;組み込みツール列&lt;/h2&gt;
&lt;h3&gt;AIアシスタント&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;右側のパネルとして開き、ローカルモデル (Ollama、llama.cpp) または AI パネルで追加したクラウドバックエンドで動作します。&lt;/li&gt;
&lt;li&gt;コードの説明、バグ探し、リファクタリング、テストの生成、コメントの追加、翻訳、最適化、ドキュメントの下書きに使えます。&lt;/li&gt;
&lt;li&gt;クリップボタンで、テキストファイル、画像、PDF、Office ドキュメントを追加のプロンプトコンテキストとして添付できます。&lt;/li&gt;
&lt;li&gt;マイクボタンは、ローカルでの録音と &lt;code&gt;whisper&lt;/code&gt; CLI が利用できる場合に音声入力に対応します。&lt;/li&gt;
&lt;li&gt;&lt;code&gt;リセット&lt;/code&gt; ボタンは、表示中のチャットとアシスタントのセッション状態を消去します。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;AI対話ログ:&lt;/b&gt; ローカルかクラウドかを問わず、Noter の抽出も含めて、あらゆる AI バックエンドへのリクエストとレスポンスはすべて 7 日間記録され、&lt;b&gt;ツール &amp;gt; AI対話ログ…&lt;/b&gt; で閲覧できます。認証情報を除去した監査用の表です。既定でオンになっており、そのウィンドウの &lt;b&gt;AI とのやり取りを記録&lt;/b&gt; でオフにできます。&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;ターミナル&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;組み込みのターミナルタブを開きます。通常は現在のファイルのディレクトリが起点になります。&lt;/li&gt;
&lt;li&gt;ビルドコマンド、git、パッケージマネージャー、ちょっとしたシェル作業に便利です。&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;比較&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;[比較] から、ファイルやタブを左右に並べて比較できます。&lt;/li&gt;
&lt;li&gt;ナビゲーションボタンで差分の間を移動し、&lt;code&gt;再比較&lt;/code&gt; で変更後の差分を再計算します。&lt;/li&gt;
&lt;li&gt;変更された行と文字単位の編集は別々に強調表示されるため、変更された行と変更された文字の両方を見つけられます。&lt;/li&gt;
&lt;li&gt;ロックの切り替えでペインのロックを解除すると比較モードで直接修正でき、その後 &lt;code&gt;再比較&lt;/code&gt; を押します。&lt;/li&gt;
&lt;li&gt;概要バーで、ファイルのペア全体のどこに差分があるかをひと目で把握できます。&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;JSON / HTML / SQL / かっこ&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;JSONツール:&lt;/b&gt; 整形、圧縮、不正な JSON の修正、変更前後の出力の比較、必要に応じてローカル AI による修正。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;HTMLツール:&lt;/b&gt; 専用のツールパネルで HTML 系のコンテンツを整形・整理します。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;SQLフォーマッター:&lt;/b&gt; SQL を大文字/小文字で整形し、変更前後の比較にも対応します。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;かっこツール:&lt;/b&gt; コード整理のための、かっこの対応付けと構造編集の補助機能です。&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;REST と Git&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;RESTクライアント:&lt;/b&gt; &lt;code&gt;.http&lt;/code&gt; / &lt;code&gt;.rest&lt;/code&gt; ファイルで &lt;code&gt;%9&lt;/code&gt; (ツール &amp;gt; リクエストを送信) を押すと、カーソル位置のリクエストを送信します。&lt;code&gt;{{variables}}&lt;/code&gt;、&lt;code&gt;http-client.env.json&lt;/code&gt; の環境、cURL のインポート / cURL としてコピー、リクエスト履歴に対応しています。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Gitガター:&lt;/b&gt; 変更されたファイルでは、エディターの余白に変更行のマーカーが直接表示されます。&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Noter&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;code&gt;Ctrl+Alt+N&lt;/code&gt; (またはアイコン列、または &lt;b&gt;ツール &amp;gt; Noter — Meeting Thinkpad&lt;/b&gt;) で Noter を切り替えます: タブを開き、タブにフォーカスがある状態でもう一度押すと閉じます。Noter は 2 ペインの会議用ワークスペースです (左にノート一覧、右にエディター)。完全にローカルで動作し、ノートは &lt;code&gt;~/Documents/Notepatra/Noter/&lt;/code&gt; に保存されます。アカウントもボットもありません。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;+ Noter&lt;/b&gt; (または &lt;code&gt;Ctrl+Alt+M&lt;/code&gt;) でノートを作成します。上部の小さなツールバーで &lt;b&gt;Action Items&lt;/b&gt; / &lt;b&gt;What I plan&lt;/b&gt; / &lt;b&gt;To-dos&lt;/b&gt; のセクション見出しとチェックボックス付きの箇条書きを挿入できます。チェックボックスをクリックすると完了になり、その行に取り消し線が引かれます。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;抽出&lt;/b&gt; (フッターのボタンまたは &lt;code&gt;Ctrl+Alt+E&lt;/code&gt;) は、設定した AI バックエンドでノートを処理し、短い&lt;b&gt;要約&lt;/b&gt;と&lt;b&gt;アクション項目、決定事項、質問、リスク&lt;/b&gt;を返します。時刻に言及したアクション (「明日 10 時にビルドを出荷」) は、その日時があらかじめ入力された状態で返されます。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;リマインダー:&lt;/b&gt; ノートを右クリックしてリマインダーを設定するか、抽出結果からアクション項目を直接スケジュールします (それぞれにカレンダーと時刻の選択があります)。すべてのリマインダーはサイドバー中央の &lt;b&gt;リマインダー&lt;/b&gt; セクションに、&lt;i&gt;期限切れ / 今日 / 今週 / 後で&lt;/i&gt; に分けて表示されます — クリックでノートを開き、鉛筆で時刻を変更し、✕ で削除します。Notepatra が起動していれば、期限の時刻にデスクトップ通知が表示されます — Noter タブを開いている必要はありません。Notepatra を閉じている間に期限が来たリマインダーは、次回の起動時に 1 つの通知にまとめて届きます。抽出を再実行すると、スケジュール済みの項目にはフラグが付くため、重複しません。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Noter のショートカット&lt;/b&gt; (Noter タブにフォーカスがあるときに有効): &lt;code&gt;Ctrl+Alt+M&lt;/code&gt; 新しいノート、&lt;code&gt;Ctrl+Alt+J&lt;/code&gt; ノートの検索ボックスへ移動 (ノート間のクイック切り替え)、&lt;code&gt;Ctrl+Alt+E&lt;/code&gt; 抽出、&lt;code&gt;Ctrl+Alt+T&lt;/code&gt; サイドバーのリマインダーセクションへ移動、&lt;code&gt;Ctrl+Alt+B&lt;/code&gt; サイドバーの表示/非表示、&lt;code&gt;Ctrl+Alt+P&lt;/code&gt; 現在のノートを別ウィンドウに切り離す、&lt;code&gt;F4&lt;/code&gt; 現在の行のチェックボックスを切り替え。&lt;code&gt;Ctrl+Alt+N&lt;/code&gt; はどこからでも Noter タブ自体を切り替えます。&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;パスワード生成ツール&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;アイコン列 (&lt;b&gt;AI&lt;/b&gt; の隣) または &lt;b&gt;ツール &amp;gt; パスワード生成ツール — パスワード / パスフレーズ / SSHキー&lt;/b&gt; で切り替えます: タブにフォーカスがある状態でもう一度押すと閉じます。完全にオフラインで動作し、単語リストのダウンロードも、ネットワーク通信も、バックエンドもありません。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;3 つのページ&lt;/b&gt;があり、左のレールから &lt;code&gt;Alt+1&lt;/code&gt;、&lt;code&gt;Alt+2&lt;/code&gt;、&lt;code&gt;Alt+3&lt;/code&gt; で選びます。&lt;i&gt;パスワード&lt;/i&gt; は a-z、A-Z、0-9 と、シェルで安全な記号セット (コマンドライン、YAML ファイル、接続文字列に貼り付けても壊れないよう、引用符、バックスラッシュ、バッククォート、パイプは除外) から 1 文字ずつ選びます。独自の文字を追加したり、紛らわしい文字 &lt;code&gt;0 O 1 l I&lt;/code&gt; を除外したり、各セットから少なくとも 1 文字を必須にしたりできます。&lt;i&gt;パスフレーズ&lt;/i&gt; は 2,048 語の組み込みリストから単語をつなげるため、1 語あたりちょうど 11 ビットになります。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;SSHキー。&lt;/b&gt; OpenSSH の鍵ペアを生成します — Ed25519 (推奨)、ECDSA P-256 / P-384、RSA 3072 / 4096、または RSA 2048 (レガシー)。省略可能なパスフレーズを指定すると、&lt;code&gt;ssh-keygen&lt;/code&gt; と同じ方法で秘密鍵を暗号化します。コメントは意図的に&lt;b&gt;空&lt;/b&gt;にしています: &lt;code&gt;ssh-keygen&lt;/code&gt; はそこに &lt;code&gt;user@host&lt;/code&gt; を入れるため、鍵を貼り付けたすべての &lt;code&gt;authorized_keys&lt;/code&gt; にユーザー名とマシン名がコピーされてしまいます。公開鍵の行とその SHA256 フィンガープリントはすぐに表示されます。秘密鍵は &lt;b&gt;秘密鍵を表示&lt;/b&gt; にチェックを付けるまで非表示のままです。&lt;b&gt;秘密鍵を保存…&lt;/b&gt; は書き込む前にファイルを &lt;code&gt;0600&lt;/code&gt; に設定し、上書きを拒否し、隣に &lt;code&gt;.pub&lt;/code&gt; を書き出します。生成は UI スレッドの外で行われるため、RSA-4096 に数秒かかってもウィンドウは固まりません。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;ビット数は実際の値です。&lt;/b&gt; 結果がどれだけ複雑に見えるかの推測ではなく、現在の設定で生成できる異なる値の数の、2 を底とする対数です。&lt;b&gt;各セットから少なくとも 1 文字&lt;/b&gt; にチェックを付けると数値がわずかに下がりますが、それは正しい動作です。この保証によって、いずれかのセットを含まないパスワードがすべて除外されるからです。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;何も保存されません。&lt;/b&gt; このタブはエディターではないため、表示内容が &lt;code&gt;session.json&lt;/code&gt; に書き込まれたり、AI バックエンドに送信されたり、接続中の MCP クライアントから読み取られたりすることはありません。&lt;b&gt;秘密鍵を保存…&lt;/b&gt; を選ばない限り、何もディスクに書き込まれません。&lt;b&gt;コピー&lt;/b&gt; は値をシステムのクリップボードに入れ、30 秒後に消去します (その間に別のものをコピーした場合を除く) — この消去は秘密鍵に対して働き、公開鍵には働きません。ファイルに入れたい場合は &lt;b&gt;エディターに挿入&lt;/b&gt; または &lt;b&gt;新しいタブで開く&lt;/b&gt; を使ってください。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;乱数&lt;/b&gt; は、パスワード、パスフレーズ、鍵のいずれも、Rust コアを通じてオペレーティングシステムの乱数源から取得します。&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;プレビューペイン&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;表示 &amp;gt; プレビューペイン&lt;/b&gt; (&lt;code&gt;%7&lt;/code&gt;、またはアイコン列の &lt;b&gt;プレビュー&lt;/b&gt;) で、現在のタブを描画するペインをエディターの横に開きます。タブを切り替えるとそれに追従します。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Markdown&lt;/b&gt; と &lt;b&gt;HTML&lt;/b&gt; のタブは、入力に合わせてライブで描画されます。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;HTML の描画:&lt;/b&gt; Lite 版とすべての macOS ビルドは基本的な描画 (古い HTML と CSS の一部のみ、スクリプトなし) を使います。その場合、ヘッダーに &lt;b&gt;HTML プレビュー (基本)&lt;/b&gt; と表示されます。Linux と Windows の Full 版は、スクリプトを無効にし、ネットワークから何も読み込まないブラウザーエンジンを使い、約 1.5 MB を超えるファイルでは基本的な描画に切り替えます。ヘッダーの下の行に、どちらで表示しているかが示されます。&lt;/li&gt;
&lt;li&gt;ペインのヘッダーにある &lt;b&gt;ブラウザーで開く&lt;/b&gt; (HTML タブのみ) は、保存済みのファイルを既定のブラウザーで開き、実際のページを表示します。表示されるのは最後に保存したバージョンなので、先に保存してください。無題のタブは、開く前に保存する必要があります。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Jupyter ノートブック&lt;/b&gt; (&lt;code&gt;.ipynb&lt;/code&gt;) は読み取り専用で表示されます: Markdown とコードのセル、およびその保存済みの出力。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;SQL ノートブック:&lt;/b&gt; &lt;code&gt;-- %%&lt;/code&gt; 行で区切られた SQL ファイルはセルの一覧になります。保存済みの接続を選び、セルの &lt;b&gt;実行&lt;/b&gt;、&lt;b&gt;すべて実行&lt;/b&gt;、またはエディターで &lt;code&gt;%8&lt;/code&gt; を押してカーソル位置のセルを実行します。セルは 1 つずつ実行されます。&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;データ分析&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;AIドックのモードの 1 つです: ドックを開き (&lt;code&gt;%3&lt;/code&gt;)、&lt;b&gt;データ&lt;/b&gt; を選びます。データについて普通の言葉で質問すると、アシスタントが CSV ファイルと保存済みのデータベース接続にクエリを実行し、チャット内にグラフをインラインで描画します。&lt;/li&gt;
&lt;li&gt;データモードには保存済みの接続が少なくとも 1 つ必要です。データ行の &lt;b&gt;接続の管理…&lt;/b&gt; で追加してください: SQLite、PostgreSQL、MySQL、SQL Server、および Full 版では DuckDB。&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;ダイアグラム&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;ツール &amp;gt; ダイアグラム — フロー / ER / システム (.npd)&lt;/b&gt; (またはアイコン列の &lt;b&gt;ダイアグラム&lt;/b&gt;) でダイアグラムタブを切り替えます: 片側に &lt;code&gt;.npd&lt;/code&gt; テキスト、もう片側にライブキャンバスが表示されます。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;新規&lt;/b&gt; はフローチャート、ER図、システム設計のテンプレートから始めます。&lt;b&gt;AI 生成&lt;/b&gt; は説明を &lt;code&gt;.npd&lt;/code&gt; に変換し、挿入前に確認できます。&lt;b&gt;Mermaid をインポート&lt;/b&gt; は貼り付けた Mermaid のフローチャートを変換します。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;エクスポート&lt;/b&gt; は PNG、JPEG、PDF に加え、ビルドに Qt SVG が含まれる場合は SVG と HTML を書き出します。&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;MCP サイドカー (notepatra-mcp)&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;code&gt;notepatra-mcp&lt;/code&gt; は独立した省略可能なプログラムで、Claude Desktop、Claude Code などの MCP クライアントが、開いているタブの参照、検索、Noter のノートの読み取り、そして承認を得たうえでの編集と保存を行えるようにします。&lt;/li&gt;
&lt;li&gt;&lt;code&gt;cargo install notepatra-mcp&lt;/code&gt; またはリリースページからインストールし、実行中のエディターと通信できるよう &lt;code&gt;--socket&lt;/code&gt; フラグを付けてクライアントに登録してください。&lt;/li&gt;
&lt;li&gt;ローカル専用です: クライアントが stdio 経由で起動し、ユーザーごとのローカルソケット (Windows では名前付きパイプ) を通じて Notepatra に接続します。&lt;/li&gt;
&lt;li&gt;書き込みのたびに Notepatra 内に &lt;b&gt;承認 / 拒否&lt;/b&gt; カードが表示され、応答しなければ自動的に拒否されます。認証情報ファイル (SSHキー、&lt;code&gt;.env&lt;/code&gt;、&lt;code&gt;*.pem&lt;/code&gt; など) はこれを通じて読み取ることはできません。&lt;/li&gt;
&lt;li&gt;クライアントごとの設定例: &lt;a href=&quot;https://notepatra.org/mcp.html&quot;&gt;notepatra.org/mcp.html&lt;/a&gt;&lt;/li&gt;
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
&lt;li&gt;&lt;b&gt;Tahni&lt;/b&gt; は組み込みの git クライアントです。アイコン列の &lt;b&gt;Tahni&lt;/b&gt; ボタン、&lt;b&gt;ツール &amp;gt; Tahni&lt;/b&gt;、または &lt;code&gt;%1&lt;/code&gt; で、現在のファイルのフォルダーを対象に開きます。バージョンの保存、ブランチの切り替えとマージ、履歴の閲覧、プッシュとプルができ、すべての操作を &lt;b&gt;元に戻す&lt;/b&gt; で取り消せます。&lt;/li&gt;
&lt;li&gt;Tahni は &lt;code&gt;git&lt;/code&gt; を実行するため、git がインストールされている必要があります。&lt;b&gt;Git アクティビティ&lt;/b&gt; には各ボタンが実行した git コマンドが一覧表示されます。&lt;b&gt;自分のターミナル&lt;/b&gt; では任意の git コマンドを実行でき、パネルもそれに追従します。&lt;/li&gt;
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
        <translation>&lt;h2&gt;ツール、ユーティリティ、パネル&lt;/h2&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Markdown ツール:&lt;/b&gt; 選択範囲をリスト、表、見出し、リンク、コードブロックに変換します。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;16進ビューアー:&lt;/b&gt; 保存済みのファイルを16進表示で開きます。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;ハッシュツール:&lt;/b&gt; MD5、SHA-1、SHA-256、SHA-512 は &lt;b&gt;ユーティリティ&lt;/b&gt; メニューで利用できます。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Base64 ツール:&lt;/b&gt; 選択したテキストを &lt;b&gt;ユーティリティ&lt;/b&gt; メニューから直接エンコード/デコードします。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;計測ツール:&lt;/b&gt; &lt;b&gt;ユーティリティ &amp;gt; 計測&lt;/b&gt; で、ドキュメントのルーラーと十字線によるピクセル計測を、必要なときにオン/オフできます。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;エンコードツール:&lt;/b&gt; UTF-8、BOM、UTF-16、従来のエンコード、改行コードの変換がメニューバーに組み込まれています。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;マクロ:&lt;/b&gt; &lt;b&gt;マクロ&lt;/b&gt; メニューからエディターの操作を記録・再生します。&lt;/li&gt;
&lt;li&gt;&lt;b&gt;プラグイン:&lt;/b&gt; 組み込みのフォーマッターパネルは [ツール] メニューにあり、[プラグイン] メニューにはインストールした互換プラグインが表示されます。&lt;/li&gt;
&lt;/ul&gt;

</translation>
    </message>
    <message>
        <location line="+2697"/>
        <source>Save as UTF-8</source>
        <translation>UTF-8 で保存</translation>
    </message>
    <message>
        <location line="+44"/>
        <source>The file may be read-only, locked by another application, or you may lack write permission.</source>
        <translation>ファイルが読み取り専用か、別のアプリケーションにロックされているか、書き込み権限がない可能性があります。</translation>
    </message>
    <message>
        <location line="+80"/>
        <source>The path may be invalid, the target drive read-only, or you may lack write permission.</source>
        <translation>パスが無効か、書き込み先のドライブが読み取り専用か、書き込み権限がない可能性があります。</translation>
    </message>
    <message>
        <location line="+36"/>
        <source>Close cancelled — your edits are still in the tab.</source>
        <translation>閉じる操作をキャンセルしました — 編集内容はタブに残っています。</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Close cancelled.</source>
        <translation>閉じる操作をキャンセルしました。</translation>
    </message>
    <message>
        <location line="+159"/>
        <source>Could not save the current changes first.</source>
        <translation>先に現在の変更を保存できませんでした。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not save the current changes first: %1</source>
        <translation>先に現在の変更を保存できませんでした: %1</translation>
    </message>
    <message>
        <location line="+40"/>
        <source>Nothing was renamed.</source>
        <translation>名前は変更されていません。</translation>
    </message>
    <message>
        <location line="+103"/>
        <source>The other files are still saved.</source>
        <translation>ほかのファイルは保存されます。</translation>
    </message>
    <message>
        <location line="+84"/>
        <source>Normali&amp;ze Unicode (NFC)</source>
        <translation>Unicode を正規化 (NFC)(&amp;Z)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Unicode in the selection normalized to NFC</source>
        <translation>選択範囲の Unicode を NFC に正規化しました</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Unicode in the document normalized to NFC</source>
        <translation>ドキュメントの Unicode を NFC に正規化しました</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The selection is already in NFC</source>
        <translation>選択範囲はすでに NFC です</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The document is already in NFC</source>
        <translation>ドキュメントはすでに NFC です</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&amp;Line Operations</source>
        <translation>行の操作(&amp;L)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Move Line Do&amp;wn</source>
        <translation>行を下へ移動(&amp;W)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Sort Lexicographically Desce&amp;nding</source>
        <translation>辞書順で降順に並べ替え(&amp;N)</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Delete lines that have no characters at all. Lines with only spaces or tabs stay.</source>
        <translation>文字がまったくない行を削除します。スペースやタブだけの行は残ります。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Delete empty lines and lines that have only whitespace (spaces, tabs).</source>
        <translation>空行と、空白文字 (スペース、タブ) だけの行を削除します。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Re&amp;verse Line Order</source>
        <translation>行の順序を反転(&amp;V)</translation>
    </message>
    <message>
        <location line="+31"/>
        <source>Uncomment Bl&amp;ock</source>
        <translation>ブロックのコメントを解除(&amp;O)</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Space to T&amp;AB</source>
        <translation>スペースをタブに変換(&amp;A)</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Date (long)  — %1</source>
        <extracomment>%1 = an example long date (20 April 2026) as it will be inserted.</extracomment>
        <translation>日付 (長い形式)  — %1</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>&amp;Emoji &amp;&amp; Symbols...</source>
        <translation>絵文字 &amp;&amp; 記号(&amp;E)...</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+13"/>
        <source>This field is read-only.</source>
        <translation>このフィールドは読み取り専用です。</translation>
    </message>
    <message>
        <location line="-5"/>
        <source>Toggle &amp;Unicode Code / Character</source>
        <extracomment>Shortcut Alt+X: no top-level menu (File, Edit, ...) may use X as its Alt letter.</extracomment>
        <translation>Unicode コード / 文字の切り替え(&amp;U)</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Hex code before the caret (1F525 or U+1F525) to its character, or the character before the caret to its code</source>
        <translation>カーソルの前の 16 進コード (1F525 または U+1F525) を文字に、またはカーソルの前の文字をコードに変換します</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Phonetic T&amp;yping</source>
        <translation>音訳入力(&amp;Y)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&amp;Phonetic Typing</source>
        <translation>音訳入力(&amp;P)</translation>
    </message>
    <message>
        <location line="+226"/>
        <source>Show Control Characters and Line Breaks</source>
        <translation>制御文字と改行を表示</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Control characters such as ESC and BEL, and the line breaks that are not CR or LF: vertical tab, form feed, next line, line and paragraph separator</source>
        <translation>ESC や BEL などの制御文字と、CR や LF 以外の改行 (垂直タブ、改ページ、次行、行区切り、段落区切り)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show Format Characters and Special Spaces</source>
        <translation>書式文字と特殊なスペースを表示</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Zero-width and bidirectional formatting characters, the byte order mark, tag characters, and every space other than the plain one</source>
        <translation>ゼロ幅文字と双方向の書式制御文字、バイトオーダーマーク、タグ文字、および通常のスペース以外のすべてのスペース</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show Default-Ignorable Characters</source>
        <translation>既定で無視可能な文字を表示</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Characters Unicode lets a font draw as nothing: variation selectors, Hangul fillers, joiners and the format characters among them</source>
        <translation>Unicode でフォントが何も描画しなくてよいとされている文字: 異体字セレクター、ハングルのフィラー、結合子、およびそれらに含まれる書式文字</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Symbol Labels</source>
        <translation>記号のラベル</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Short Name</source>
        <translation>略称</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Code Point</source>
        <translation>コードポイント</translation>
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
        <translation>組み込みの git クライアント Tahni を開きます: バージョンの保存、ブランチ、履歴、プッシュとプル。すべての操作を元に戻せます。</translation>
    </message>
    <message>
        <location line="+225"/>
        <source>On-Screen Keyboard</source>
        <translation>スクリーンキーボード</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>A keyboard for every supported language that types into the editor: click its keys, or type on yours through its layout.</source>
        <translation>サポートされているすべての言語に対応し、エディターに入力するキーボードです。キーをクリックするか、手元のキーボードでこの配列に従って入力します。</translation>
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
        <translation>AIアシスタント (Ollama 連携)

前提条件:
  1. Ollama をインストール:  curl -fsSL https://ollama.com/install.sh | sh
  2. モデルをダウンロード:  ollama pull qwen2.5-coder:3b
  3. サーバーを起動:      ollama serve

使い方:
  1. エディターでコードを選択
  2. AIパネルを開く:  Ctrl+Shift+A
  3. アクションをクリック:
       説明         — コードの動作を説明
       バグを探す   — 問題を見つけて修正を提案
       リファクタリング — コードをすっきり書き直す
       テストを作成 — 単体テストを生成
       コメントを追加 — コードに注釈を付ける
       ドキュメントを生成 — docstring/JSDoc を追加
       最適化       — パフォーマンスを改善
       翻訳         — 別の言語に変換
  4. または任意のプロンプトを入力
  5. [カーソル位置に挿入] または [選択範囲を置換] をクリック

モデル: qwen2.5-coder:3b (既定)、llama3.2:3b、codellama:7b、
        deepseek-coder:6.7b、mistral:7b、phi3:mini

Ollama を使う場合、処理はすべてローカルで行われます。データがマシンの外に出ることはありません。</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>How REST Client Works...</source>
        <translation>RESTクライアントのしくみ...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>REST Client — How It Works</source>
        <translation>RESTクライアント — しくみ</translation>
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
        <translation>RESTクライアント (.http ファイル)

エディターで HTTP リクエストを書きます:

  GET https://api.github.com/users/octocat
  Authorization: Bearer YOUR_TOKEN

  ###

  POST https://api.example.com/data
  Content-Type: application/json

  {&quot;name&quot;: &quot;test&quot;, &quot;value&quot;: 42}

使い方:
  1. ファイルを .http または .rest として保存
  2. リクエスト内にカーソルを置いて %1 を押す
     (または緑のマーカーをクリック、または右クリック &gt; リクエストを送信)
  3. RESTクライアントのタブにステータス、ボディ、ヘッダーが表示されます

変数: @name = value の行、任意の場所の {{name}}、および
ファイルの隣にある http-client.env.json の環境。
### で 1 つのファイル内の複数のリクエストを区切ります</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>F&amp;ormat</source>
        <translation>形式(&amp;O)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>E&amp;ncoding</source>
        <translation>エンコード(&amp;N)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Reinterpret bytes as</source>
        <translation>バイトを次として再解釈</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Discard unsaved changes?</source>
        <translation>未保存の変更を破棄しますか?</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reinterpreting bytes as %1 will reload the file from disk and discard your unsaved edits.

Continue?</source>
        <translation>バイトを %1 として再解釈すると、ファイルがディスクから再読み込みされ、未保存の編集内容は破棄されます。

続行しますか?</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Encoding error</source>
        <translation>エンコードのエラー</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not reload the file as %1. The codec may not be available.</source>
        <translation>ファイルを %1 として再読み込みできませんでした。コーデックが利用できない可能性があります。</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Convert to</source>
        <translation>変換</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Cannot convert</source>
        <translation>変換できません</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Convert to UTF-8 (legacy shortcut)</source>
        <translation>UTF-8 に変換 (従来のショートカット)</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>&amp;Language</source>
        <translation>言語(&amp;L)</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>SQL Dialects</source>
        <translation>SQL の方言</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>More Languages</source>
        <translation>その他の言語</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Settin&amp;gs</source>
        <translation>設定(&amp;G)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Preferences...</source>
        <translation>環境設定(&amp;P)...</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Manage &amp;Fonts...</source>
        <translation>フォントの管理(&amp;F)...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Download premium open-source fonts (JetBrains Mono, Fira Code, Cascadia Code, IBM Plex, Inter, Source Serif, …) to use as the editor or UI font.</source>
        <translation>エディターや UI のフォントとして使える高品質なオープンソースフォント (JetBrains Mono、Fira Code、Cascadia Code、IBM Plex、Inter、Source Serif など) をダウンロードします。</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>&amp;Theme</source>
        <translation>テーマ(&amp;T)</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>System (follow OS)</source>
        <translation>システム (OS に従う)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Light</source>
        <comment>theme</comment>
        <translation>ライト</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Dark</source>
        <comment>theme</comment>
        <translation>ダーク</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Tab Settings</source>
        <translation>タブの設定</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Use Spaces</source>
        <translation>スペースを使用</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Use Tabs</source>
        <translation>タブを使用</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Tab Width: %1</source>
        <translation>タブの幅: %1</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Util&amp;ities</source>
        <translation>ユーティリティ(&amp;I)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Measurement</source>
        <translation>計測</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Document Rulers</source>
        <translation>ドキュメントのルーラー</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Crosshair Pixel Measure</source>
        <translation>十字線によるピクセル計測</translation>
    </message>
    <message>
        <location line="+11"/>
        <location line="+7"/>
        <source>Hash</source>
        <translation>ハッシュ</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Base64 Encode</source>
        <translation>Base64 エンコード</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Base64 Decode</source>
        <translation>Base64 デコード</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>URL Encode</source>
        <translation>URL エンコード</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>URL Decode</source>
        <translation>URL デコード</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Format SQL</source>
        <translation>SQL を整形</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Format SQL (lowercase)</source>
        <translation>SQL を整形 (小文字)</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Compare with File...</source>
        <translation>ファイルと比較...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Select file to compare</source>
        <translation>比較するファイルを選択</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Current</source>
        <comment>compare pane: the current tab</comment>
        <translation>現在のタブ</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Compare Two Open Tabs...</source>
        <translation>開いている 2 つのタブを比較...</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+2782"/>
        <source>Compare</source>
        <translation>比較</translation>
    </message>
    <message>
        <location line="-2782"/>
        <source>Need at least 2 open tabs to compare.</source>
        <translation>比較するには、少なくとも 2 つのタブを開いている必要があります。</translation>
    </message>
    <message>
        <location line="+35"/>
        <source>Formatters</source>
        <translation>フォーマッター</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>SQL Formatter (inbuilt)</source>
        <translation>SQLフォーマッター (組み込み)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>SQL Formatter</source>
        <translation>SQLフォーマッター</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Compare (inbuilt)</source>
        <translation>比較 (組み込み)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Compare two files or tabs side by side, with every difference marked.</source>
        <translation>2 つのファイルやタブを左右に並べて比較し、違いをすべて示します。</translation>
    </message>
    <message>
        <source>Working copy</source>
        <translation type="vanished">作業コピー</translation>
    </message>
    <message>
        <source>Resolve conflicts — %1</source>
        <translation type="vanished">競合の解決 — %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>JSON Tools (inbuilt)</source>
        <translation>JSONツール (組み込み)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+252"/>
        <source>JSON Tools</source>
        <translation>JSONツール</translation>
    </message>
    <message>
        <location line="-237"/>
        <location line="+261"/>
        <location line="+218"/>
        <source>Show thinking (slower, may break format)</source>
        <translation>思考を表示 (遅くなり、書式が崩れる場合があります)</translation>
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
        <translation>AI修正 (Ollama)</translation>
    </message>
    <message>
        <location line="-626"/>
        <location line="+254"/>
        <location line="+218"/>
        <source>Before</source>
        <translation>変更前</translation>
    </message>
    <message>
        <location line="-472"/>
        <location line="+254"/>
        <location line="+218"/>
        <source>After</source>
        <translation>変更後</translation>
    </message>
    <message>
        <location line="-446"/>
        <source>Empty input — paste JSON into the panel below first</source>
        <translation>入力が空です — 先に下のパネルに JSON を貼り付けてください</translation>
    </message>
    <message>
        <location line="+12"/>
        <location line="+242"/>
        <location line="+218"/>
        <source>Ollama not running — start it: ollama serve</source>
        <translation>Ollama が実行されていません — 起動してください: ollama serve</translation>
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
        <translation>Ollama が実行されていません。

セットアップ:
  1. インストール:  curl -fsSL https://ollama.com/install.sh | sh
  2. ダウンロード:  ollama pull qwen2.5:7b
  3. 起動:          ollama serve
  4. もう一度 [AI修正] をクリック</translation>
    </message>
    <message>
        <location line="-444"/>
        <location line="+240"/>
        <location line="+218"/>
        <source>No models installed — run: ollama pull qwen2.5:7b</source>
        <translation>モデルがインストールされていません — 次を実行してください: ollama pull qwen2.5:7b</translation>
    </message>
    <message>
        <location line="-451"/>
        <source>Asking %1 to fix the JSON (with reasoning)...</source>
        <translation>%1 に JSON の修正を依頼しています (推論あり)...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Asking %1 to fix the JSON...</source>
        <translation>%1 に JSON の修正を依頼しています...</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+240"/>
        <location line="+218"/>
        <source>Asking %1...
</source>
        <translation>%1 に依頼しています...
</translation>
    </message>
    <message>
        <location line="-396"/>
        <location line="+233"/>
        <location line="+220"/>
        <source>AI Fixing...</source>
        <translation>AI で修正しています...</translation>
    </message>
    <message>
        <location line="-413"/>
        <location line="+224"/>
        <location line="+218"/>
        <source>(model returned empty response after stripping)

Raw response:
%1</source>
        <translation>(除去処理の後、モデルの応答が空になりました)

生の応答:
%1</translation>
    </message>
    <message>
        <location line="-441"/>
        <location line="+224"/>
        <location line="+218"/>
        <source>Failed: AI Fix returned an empty reply — try a different model or enable Show thinking</source>
        <translation>失敗: AI修正が空の応答を返しました — 別のモデルを試すか、[思考を表示] を有効にしてください</translation>
    </message>
    <message>
        <location line="-436"/>
        <source>Failed: AI Fix — the model&apos;s reply is not valid JSON: %1 (the reply is shown below)</source>
        <translation>失敗: AI修正 — モデルの応答が有効な JSON ではありません: %1 (応答を下に表示しています)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>reply is not valid JSON: %1</source>
        <translation>応答が有効な JSON ではありません: %1</translation>
    </message>
    <message>
        <location line="+11"/>
        <location line="+213"/>
        <location line="+214"/>
        <source>Done: AI Fix — %1 chars, %2 lines (%3). Click Show Diff to see changes.</source>
        <translation>完了: AI修正 — %1 文字、%2 行 (%3)。変更を確認するには [差分を表示] をクリックしてください。</translation>
    </message>
    <message>
        <location line="-410"/>
        <location line="+216"/>
        <location line="+205"/>
        <source>Failed: AI Fix — %1</source>
        <translation>失敗: AI修正 — %1</translation>
    </message>
    <message>
        <location line="-420"/>
        <location line="+216"/>
        <location line="+205"/>
        <source>Error: %1

Is Ollama running? Try: ollama serve</source>
        <translation>エラー: %1

Ollama は実行されていますか? 次をお試しください: ollama serve</translation>
    </message>
    <message>
        <location line="-408"/>
        <source>HTML Tools (inbuilt)</source>
        <translation>HTMLツール (組み込み)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+208"/>
        <source>HTML Tools</source>
        <translation>HTMLツール</translation>
    </message>
    <message>
        <location line="-157"/>
        <source>Empty input — paste HTML into the panel below first</source>
        <translation>入力が空です — 先に下のパネルに HTML を貼り付けてください</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Asking %1 to fix the HTML (with reasoning)...</source>
        <translation>%1 に HTML の修正を依頼しています (推論あり)...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Asking %1 to fix the HTML...</source>
        <translation>%1 に HTML の修正を依頼しています...</translation>
    </message>
    <message>
        <location line="+106"/>
        <source>Not formatted: AI Fix — the formatter could not follow the model&apos;s HTML: %1 (the reply is shown below as is)</source>
        <translation>整形されていません: AI修正 — フォーマッターがモデルの HTML を処理できませんでした: %1 (応答をそのまま下に表示しています)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>reply not formatted: %1</source>
        <translation>応答は整形されていません: %1</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Bracket Tools (inbuilt)</source>
        <translation>かっこツール (組み込み)</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+192"/>
        <source>Bracket Tools</source>
        <translation>かっこツール</translation>
    </message>
    <message>
        <location line="-144"/>
        <source>Empty input — paste code into the panel below first</source>
        <translation>入力が空です — 先に下のパネルにコードを貼り付けてください</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Asking %1 to fix brackets (with reasoning)...</source>
        <translation>%1 にかっこの修正を依頼しています (推論あり)...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Asking %1 to fix brackets...</source>
        <translation>%1 にかっこの修正を依頼しています...</translation>
    </message>
    <message>
        <location line="+125"/>
        <source>Pl&amp;ugins</source>
        <translation>プラグイン(&amp;U)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>(no user plugins installed)</source>
        <translation>(ユーザープラグインはインストールされていません)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Run: %1 v%2</source>
        <translation>実行: %1 v%2</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Open Plugins Folder</source>
        <translation>プラグインフォルダーを開く</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>How to Write a Plugin...</source>
        <translation>プラグインの作成方法...</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Write a Plugin</source>
        <translation>プラグインの作成</translation>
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
        <translation>Notepatra プラグイン API

myplugin.cpp を作成します:

  extern &quot;C&quot; {
    const char* notepatra_plugin_name() { return &quot;Name&quot;; }
    char* notepatra_plugin_run(const char* text, int len) {
      // transform text, return malloc&apos;d result
    }
  }

コンパイル:  %1
配置先:      %2/
Notepatra を再起動してください。</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>&amp;Macro</source>
        <translation>マクロ(&amp;M)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Start &amp;Recording</source>
        <translation>記録を開始(&amp;R)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Macro recording started...</source>
        <translation>マクロの記録を開始しました...</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>S&amp;top Recording</source>
        <translation>記録を停止(&amp;T)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Macro recording stopped.</source>
        <translation>マクロの記録を停止しました。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&amp;Playback</source>
        <translation>再生(&amp;P)</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+13"/>
        <source>No macro recorded.</source>
        <translation>記録されたマクロがありません。</translation>
    </message>
    <message>
        <location line="-7"/>
        <source>Macro played.</source>
        <translation>マクロを再生しました。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Run &amp;Multiple Times...</source>
        <translation>複数回実行(&amp;M)...</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Run Macro Multiple Times</source>
        <translation>マクロを複数回実行</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Number of times to run:</source>
        <translation>実行する回数:</translation>
    </message>
    <message numerus="yes">
        <location line="+5"/>
        <source>Macro played %n time(s).</source>
        <translation>
            <numerusform>マクロを %n 回再生しました。</numerusform>
        </translation>
    </message>
    <message>
        <location line="+232"/>
        <source>

GIT
  %1Tahni (versions, branches, Undo)</source>
        <translation>

GIT
  %1Tahni (バージョン、ブランチ、元に戻す)</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>&lt;h2 style=&apos;margin:0 0 6px 0;&apos;&gt;%1 v%2&lt;/h2&gt;&lt;p style=&apos;color:#888; margin:0 0 14px 0;&apos;&gt;The first editor built for the AI era.&lt;/p&gt;&lt;p&gt;A blazing-fast native code editor for Linux, macOS, and Windows.&lt;br&gt;Native C++ + Rust. No Electron.&lt;br&gt;%3 file extensions · %4 language lexers. Plugin system. 2 GB files.&lt;br&gt;6 AI backends — Ollama / llama.cpp / OpenRouter / Ollama Cloud / OpenAI / Azure OpenAI. Zero telemetry.&lt;/p&gt;&lt;p&gt;Website: &lt;a href=&apos;https://notepatra.org&apos;&gt;notepatra.org&lt;/a&gt;&lt;br&gt;Source: &lt;a href=&apos;https://github.com/singhpratech/notepatra&apos;&gt;github.com/singhpratech/notepatra&lt;/a&gt;&lt;/p&gt;&lt;p style=&apos;color:#888; font-size:11px; margin-top:14px;&apos;&gt;Envisioned by &lt;a href=&apos;https://theaivibe.org/about&apos;&gt;Prateek Singh&lt;/a&gt;. Built with Claude.&lt;/p&gt;</source>
        <extracomment>%1 = product name, %2 = version number, %3 = file extension count, %4 = lexer count.</extracomment>
        <translation>&lt;h2 style=&apos;margin:0 0 6px 0;&apos;&gt;%1 v%2&lt;/h2&gt;&lt;p style=&apos;color:#888; margin:0 0 14px 0;&apos;&gt;AI 時代のために作られた初めてのエディター。&lt;/p&gt;&lt;p&gt;Linux、macOS、Windows 向けの非常に高速なネイティブコードエディター。&lt;br&gt;ネイティブ C++ + Rust。Electron は不使用。&lt;br&gt;%3 種類のファイル拡張子 · %4 種類の言語レキサー。プラグインシステム。2 GB のファイルに対応。&lt;br&gt;6 つの AI バックエンド — Ollama / llama.cpp / OpenRouter / Ollama Cloud / OpenAI / Azure OpenAI。テレメトリは一切なし。&lt;/p&gt;&lt;p&gt;Web サイト: &lt;a href=&apos;https://notepatra.org&apos;&gt;notepatra.org&lt;/a&gt;&lt;br&gt;ソース: &lt;a href=&apos;https://github.com/singhpratech/notepatra&apos;&gt;github.com/singhpratech/notepatra&lt;/a&gt;&lt;/p&gt;&lt;p style=&apos;color:#888; font-size:11px; margin-top:14px;&apos;&gt;構想: &lt;a href=&apos;https://theaivibe.org/about&apos;&gt;Prateek Singh&lt;/a&gt;。Claude を使って開発。&lt;/p&gt;</translation>
    </message>
    <message>
        <location line="+2434"/>
        <source>Typing: %1</source>
        <extracomment>Status bar while phonetic typing is on; %1 = the language in its own script.</extracomment>
        <translation>音訳入力: %1</translation>
    </message>
    <message>
        <source>Macro played %1 time(s).</source>
        <translation type="vanished">マクロを %1 回再生しました。</translation>
    </message>
    <message>
        <location line="-2698"/>
        <source>&amp;Save Current Macro...</source>
        <translation>現在のマクロを保存(&amp;S)...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>No macro to save.</source>
        <translation>保存するマクロがありません。</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+10"/>
        <source>Save Macro</source>
        <translation>マクロの保存</translation>
    </message>
    <message>
        <location line="-10"/>
        <location line="+17"/>
        <source>Macro Files (*.macro);;All Files (*)</source>
        <comment>file dialog filters: translate the words only; keep the (*.macro) and (*) patterns, the ;; separator, and add no other ASCII parentheses</comment>
        <translation>マクロファイル (*.macro);;すべてのファイル (*)</translation>
    </message>
    <message>
        <location line="-9"/>
        <source>Macro saved to %1</source>
        <translation>マクロを %1 に保存しました</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Could not write to %1</source>
        <translation>%1 に書き込めませんでした</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&amp;Load Macro...</source>
        <translation>マクロを読み込む(&amp;L)...</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+4"/>
        <location line="+12"/>
        <source>Load Macro</source>
        <translation>マクロの読み込み</translation>
    </message>
    <message>
        <location line="-12"/>
        <source>Could not read %1</source>
        <translation>%1 を読み込めませんでした</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Macro loaded from %1</source>
        <translation>%1 からマクロを読み込みました</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Invalid macro file.</source>
        <translation>無効なマクロファイルです。</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>&amp;Run</source>
        <translation>実行(&amp;R)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Run...</source>
        <translation>実行...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Run</source>
        <translation>実行</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Command:</source>
        <translation>コマンド:</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Open Containing Folder</source>
        <translation>このファイルのフォルダーを開く</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Open in Terminal</source>
        <translation>ターミナルで開く</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>&amp;Window</source>
        <translation>ウィンドウ(&amp;W)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Windows...</source>
        <translation>ウィンドウ一覧...</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Windows</source>
        <comment>dialog title: list of open tabs</comment>
        <translation>ウィンドウ一覧</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>&amp;Help</source>
        <translation>ヘルプ(&amp;H)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Feature and Tool Guide...</source>
        <translation>機能とツールのガイド...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Notepatra Help Guide</source>
        <translation>Notepatra ヘルプガイド</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Open the built-in help guide to Notepatra&apos;s features and tools</source>
        <translation>Notepatra の機能とツールについての組み込みヘルプガイドを開きます</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Documentation</source>
        <translation>ドキュメント</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Open the online documentation at notepatra.org/docs.html</source>
        <translation>notepatra.org/docs.html のオンラインドキュメントを開きます</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Show Welcome Tab</source>
        <translation>[ようこそ] タブを表示</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Open the Welcome tab (or switch to it if it is already open)</source>
        <translation>[ようこそ] タブを開きます (すでに開いている場合は切り替えます)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>How the AI Assistant works…</source>
        <translation>AIアシスタントのしくみ…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>How the AI Assistant works</source>
        <translation>AIアシスタントのしくみ</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&lt;h3&gt;Notepatra AI is local-first&lt;/h3&gt;&lt;p&gt;By default, your code &lt;b&gt;never leaves your machine&lt;/b&gt;. No mandatory API key, no telemetry. The default backend is local (Ollama / llama.cpp).&lt;/p&gt;&lt;p style=&apos;color:#888; font-size:11px;&apos;&gt;You can &lt;em&gt;opt in&lt;/em&gt; to cloud LLMs (OpenAI, OpenRouter, Anthropic-via-proxy, Gemini-via-OpenRouter, etc.) via the OpenAI-compatible backend — those requests leave your machine if you choose them.&lt;/p&gt;&lt;p&gt;Pick a backend in &lt;b&gt;Settings → Preferences → AI&lt;/b&gt;:&lt;/p&gt;&lt;ul&gt;&lt;li&gt;&lt;b&gt;Ollama&lt;/b&gt; (easiest) — install from &lt;a href=&apos;https://ollama.com&apos;&gt;ollama.com&lt;/a&gt;, run &lt;code&gt;ollama serve&lt;/code&gt;, pull a small model: &lt;code&gt;ollama pull qwen2.5-coder:3b&lt;/code&gt;.&lt;/li&gt;&lt;li&gt;&lt;b&gt;llama.cpp&lt;/b&gt; (most control) — grab any &lt;code&gt;.gguf&lt;/code&gt; from &lt;a href=&apos;https://huggingface.co&apos;&gt;huggingface.co&lt;/a&gt; and run &lt;code&gt;llama-server -m model.gguf --port 8080&lt;/code&gt;.&lt;/li&gt;&lt;li&gt;&lt;b&gt;OpenAI-compat&lt;/b&gt; — works with LM Studio, Jan, vLLM, KoboldCpp, llamafile, text-generation-webui, OpenRouter, or OpenAI itself. Paste the base URL (and API key if needed).&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;Once a backend is reachable, the AI panel model dropdown auto-populates and you can click &lt;b&gt;Explain / Find Bugs / Refactor / Write Tests&lt;/b&gt; or type a custom prompt.&lt;/p&gt;&lt;p&gt;For CPU-only / 16 GB laptops, Notepatra auto-picks the smallest installed model: qwen2.5-coder:3b → qwen2.5:3b → gemma2:2b → gemma3:4b → llama3.2:3b.&lt;/p&gt;&lt;p&gt;Shortcut: &lt;b&gt;%1&lt;/b&gt;&lt;/p&gt;&lt;p&gt;Full docs: &lt;a href=&apos;https://notepatra.org/docs.html#ai-overview&apos;&gt;notepatra.org/docs.html#ai-overview&lt;/a&gt;&lt;/p&gt;</source>
        <translation>&lt;h3&gt;Notepatra の AI はローカル優先です&lt;/h3&gt;&lt;p&gt;既定では、コードが&lt;b&gt;マシンの外に出ることはありません&lt;/b&gt;。必須の APIキーもテレメトリもありません。既定のバックエンドはローカル (Ollama / llama.cpp) です。&lt;/p&gt;&lt;p style=&apos;color:#888; font-size:11px;&apos;&gt;OpenAI 互換バックエンドを使って、クラウドの LLM (OpenAI、OpenRouter、プロキシ経由の Anthropic、OpenRouter 経由の Gemini など) を&lt;em&gt;オプトイン&lt;/em&gt;で利用することもできます — それらを選んだ場合、リクエストはマシンの外に送信されます。&lt;/p&gt;&lt;p&gt;&lt;b&gt;[設定] → [環境設定] → [AI]&lt;/b&gt; でバックエンドを選びます:&lt;/p&gt;&lt;ul&gt;&lt;li&gt;&lt;b&gt;Ollama&lt;/b&gt; (最も簡単) — &lt;a href=&apos;https://ollama.com&apos;&gt;ollama.com&lt;/a&gt; からインストールし、&lt;code&gt;ollama serve&lt;/code&gt; を実行して、小さいモデルをダウンロードします: &lt;code&gt;ollama pull qwen2.5-coder:3b&lt;/code&gt;。&lt;/li&gt;&lt;li&gt;&lt;b&gt;llama.cpp&lt;/b&gt; (最も細かく制御可能) — &lt;a href=&apos;https://huggingface.co&apos;&gt;huggingface.co&lt;/a&gt; から任意の &lt;code&gt;.gguf&lt;/code&gt; を入手し、&lt;code&gt;llama-server -m model.gguf --port 8080&lt;/code&gt; を実行します。&lt;/li&gt;&lt;li&gt;&lt;b&gt;OpenAI 互換&lt;/b&gt; — LM Studio、Jan、vLLM、KoboldCpp、llamafile、text-generation-webui、OpenRouter、または OpenAI 自体で動作します。ベースURL (必要に応じて APIキーも) を貼り付けてください。&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;バックエンドに接続できるようになると、AIパネルのモデルのドロップダウンに自動的に項目が入り、&lt;b&gt;説明 / バグを探す / リファクタリング / テストを作成&lt;/b&gt; をクリックするか、任意のプロンプトを入力できます。&lt;/p&gt;&lt;p&gt;CPU のみ / 16 GB のノートPCでは、Notepatra がインストール済みの最も小さいモデルを自動的に選びます: qwen2.5-coder:3b → qwen2.5:3b → gemma2:2b → gemma3:4b → llama3.2:3b。&lt;/p&gt;&lt;p&gt;ショートカット: &lt;b&gt;%1&lt;/b&gt;&lt;/p&gt;&lt;p&gt;完全なドキュメント: &lt;a href=&apos;https://notepatra.org/docs.html#ai-overview&apos;&gt;notepatra.org/docs.html#ai-overview&lt;/a&gt;&lt;/p&gt;</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>Explains Notepatra&apos;s three AI backends: Ollama, llama.cpp, OpenAI-compat.</source>
        <translation>Notepatra の 3 つの AI バックエンド (Ollama、llama.cpp、OpenAI 互換) について説明します。</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+4"/>
        <source>Keyboard Shortcuts</source>
        <translation>キーボードショートカット</translation>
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
        <translation>ファイル
  Ctrl+N          新規
  Ctrl+O          開く
  Ctrl+S          保存
  Ctrl+Shift+S    名前を付けて保存
  Ctrl+W          閉じる
  Ctrl+P          印刷

編集
  Ctrl+Z          元に戻す
  Ctrl+Y          やり直し
  Ctrl+D          行を複製
  Ctrl+Shift+K    行を削除
  Ctrl+Shift+Up   行を上へ移動
  Ctrl+Shift+Down 行を下へ移動
  Ctrl+/          コメントの切り替え
  Ctrl+Shift+U    大文字
  Ctrl+U          小文字

検索
  Ctrl+F          検索
  %1置換
  Ctrl+Shift+F    ファイル内検索
  F3              次を検索
  Shift+F3        前を検索
  Ctrl+G          指定行へ移動
  Ctrl+B          対応するかっこへ移動
  Ctrl+F2         ブックマークの切り替え
  F2              次のブックマーク

表示
  %2全画面表示
  Ctrl+=          拡大
  Ctrl+-          縮小
  Ctrl+0          ズームをリセット
  Alt+0           すべて折りたたむ
  Alt+Shift+0     すべて展開

パネル
  %3ターミナル
  %4AIアシスタント
  Ctrl+Shift+R    RESTクライアント
  %5リクエストを送信 (.http)
  Ctrl+Shift+E    ファイルエクスプローラー
  Ctrl+Shift+M    マクロを記録 ([マクロ] メニュー)

タブ
  Ctrl+Tab        次のタブ
  Ctrl+Shift+Tab  前のタブ
  中クリック      タブを閉じる
  ダブルクリック  新しいタブ (空いている領域で)</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>

TYPING
  %1Phonetic Typing on/off</source>
        <translation>

入力
  %1音訳入力のオン/オフ</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>
  %1On-Screen Keyboard</source>
        <translation>
  %1スクリーンキーボード</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>

INSERT
  %1Emoji &amp; Symbols
  %2Hex code &lt;-&gt; character (as in Word)</source>
        <translation>

挿入
  %1絵文字と記号
  %2コード (16 進) &lt;-&gt; 文字 (Word と同様)</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Check for Updates...</source>
        <translation>更新を確認...</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Notepatra on GitHub</source>
        <translation>GitHub の Notepatra</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Latest Release...</source>
        <translation>最新リリース...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Report an Issue...</source>
        <translation>問題を報告...</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>About Notepatra</source>
        <translation>Notepatra について</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>About %1</source>
        <translation>%1 について</translation>
    </message>
    <message>
        <source>&lt;h2 style=&apos;margin:0 0 6px 0;&apos;&gt;%1 v%2&lt;/h2&gt;&lt;p style=&apos;color:#888; margin:0 0 14px 0;&apos;&gt;The first editor built for the AI era.&lt;/p&gt;&lt;p&gt;A blazing-fast native code editor for Linux, macOS, and Windows.&lt;br&gt;Native C++ + Rust. No Electron.&lt;br&gt;238 file extensions · 82 language lexers. Plugin system. 2 GB files.&lt;br&gt;6 AI backends — Ollama / llama.cpp / OpenRouter / Ollama Cloud / OpenAI / Azure OpenAI. Zero telemetry.&lt;/p&gt;&lt;p&gt;🌐 Website: &lt;a href=&apos;https://notepatra.org&apos;&gt;notepatra.org&lt;/a&gt;&lt;br&gt;💻 Source: &lt;a href=&apos;https://github.com/singhpratech/notepatra&apos;&gt;github.com/singhpratech/notepatra&lt;/a&gt;&lt;/p&gt;&lt;p style=&apos;color:#888; font-size:11px; margin-top:14px;&apos;&gt;Envisioned by &lt;a href=&apos;https://theaivibe.org/about&apos;&gt;Prateek Singh&lt;/a&gt;. Built with Claude.&lt;/p&gt;</source>
        <extracomment>%1 = product name, %2 = version number.</extracomment>
        <translation type="vanished">&lt;h2 style=&apos;margin:0 0 6px 0;&apos;&gt;%1 v%2&lt;/h2&gt;&lt;p style=&apos;color:#888; margin:0 0 14px 0;&apos;&gt;AI 時代のために作られた初めてのエディター。&lt;/p&gt;&lt;p&gt;Linux、macOS、Windows 向けの非常に高速なネイティブコードエディター。&lt;br&gt;ネイティブ C++ + Rust。Electron は不使用。&lt;br&gt;238 種類のファイル拡張子 · 82 種類の言語レキサー。プラグインシステム。2 GB のファイルに対応。&lt;br&gt;6 つの AI バックエンド — Ollama / llama.cpp / OpenRouter / Ollama Cloud / OpenAI / Azure OpenAI。テレメトリは一切なし。&lt;/p&gt;&lt;p&gt;🌐 Web サイト: &lt;a href=&apos;https://notepatra.org&apos;&gt;notepatra.org&lt;/a&gt;&lt;br&gt;💻 ソース: &lt;a href=&apos;https://github.com/singhpratech/notepatra&apos;&gt;github.com/singhpratech/notepatra&lt;/a&gt;&lt;/p&gt;&lt;p style=&apos;color:#888; font-size:11px; margin-top:14px;&apos;&gt;構想: &lt;a href=&apos;https://theaivibe.org/about&apos;&gt;Prateek Singh&lt;/a&gt;。Claude を使って開発。&lt;/p&gt;</translation>
    </message>
    <message>
        <location line="+87"/>
        <source>Noter reminder</source>
        <translation>Noter のリマインダー</translation>
    </message>
    <message numerus="yes">
        <location line="+9"/>
        <source>Noter — %n reminder(s) fired while you were away</source>
        <translation>
            <numerusform>Noter — 不在中に %n 件のリマインダーが通知されました</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>
…and %1 more</source>
        <translation>
…ほか %1 件</translation>
    </message>
    <message>
        <location line="+70"/>
        <source>Diagram</source>
        <translation>ダイアグラム</translation>
    </message>
    <message>
        <source>No editor tab to insert into — open a file first.</source>
        <translation type="vanished">挿入先のエディタータブがありません — 先にファイルを開いてください。</translation>
    </message>
    <message>
        <source>Inserted into &quot;%1&quot;. It is an editor buffer now — it will be written to the session file if you leave it open.</source>
        <translation type="vanished">「%1」に挿入しました。これはエディターのバッファーになったため、開いたままにするとセッションファイルに書き込まれます。</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Opened as an editor tab. This is no longer covered by the generator&apos;s guarantees — an unsaved buffer is written to the session file and its contents reach the AI context.</source>
        <translation>エディタータブとして開きました。これは生成ツールの保証の対象外になります — 未保存のバッファーはセッションファイルに書き込まれ、その内容は AI のコンテキストにも含まれます。</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Password Generator</source>
        <translation>パスワード生成ツール</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Built-in Tools</source>
        <translation>組み込みツール</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Search</source>
        <comment>toolbar button</comment>
        <translation>検索</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Recursively search file names + contents (Ctrl+Shift+G)</source>
        <translation>ファイル名と内容を再帰的に検索 (Ctrl+Shift+G)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Toggle AI Assistant dock (%1) — ON / OFF</source>
        <translation>AIアシスタントのドックを切り替え (%1) — オン / オフ</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Password</source>
        <comment>toolbar button</comment>
        <translation>パスワード</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle Password Generator — passwords, passphrases and SSH keys, offline — ON / OFF</source>
        <translation>パスワード生成ツールを切り替え — パスワード、パスフレーズ、SSHキーをオフラインで生成 — オン / オフ</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Terminal</source>
        <comment>toolbar button</comment>
        <translation>ターミナル</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open the built-in terminal</source>
        <translation>組み込みのターミナルを開く</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open Tahni, the git client: branches, history, commit, push and pull</source>
        <translation>git クライアント Tahni を開く: ブランチ、履歴、コミット、プッシュ、プル</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Compare</source>
        <comment>toolbar button</comment>
        <translation>比較</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open Compare</source>
        <translation>比較を開く</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open JSON Tools</source>
        <translation>JSONツールを開く</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open HTML Tools</source>
        <translation>HTMLツールを開く</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open SQL Formatter</source>
        <translation>SQLフォーマッターを開く</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Brackets</source>
        <comment>toolbar button</comment>
        <translation>かっこ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open Bracket Tools</source>
        <translation>かっこツールを開く</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open REST Client</source>
        <translation>RESTクライアントを開く</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Toggle Noter — meeting thinkpad (Ctrl+Alt+N) — ON / OFF</source>
        <translation>Noter を切り替え — 会議メモ (Ctrl+Alt+N) — オン / オフ</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Diagram</source>
        <comment>toolbar button</comment>
        <translation>ダイアグラム</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle Diagram — flow / ER / system (.npd) — ON / OFF</source>
        <translation>ダイアグラムを切り替え — フロー / ER / システム (.npd) — オン / オフ</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Preview</source>
        <comment>toolbar button</comment>
        <translation>プレビュー</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle Preview — Markdown / HTML / .ipynb / SQL cells (%1) — ON / OFF</source>
        <translation>プレビューを切り替え — Markdown / HTML / .ipynb / SQL セル (%1) — オン / オフ</translation>
    </message>
    <message>
        <location line="+38"/>
        <source>Open a file first</source>
        <translation>先にファイルを開いてください</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Select code first, then press Ctrl+I</source>
        <translation>先にコードを選択してから Ctrl+I を押してください</translation>
    </message>
    <message>
        <location line="+101"/>
        <source>Unsaved edits from the last session were not replayed: %1.</source>
        <translation>前回のセッションの未保存の編集は再適用されませんでした: %1。</translation>
    </message>
    <message>
        <location line="+265"/>
        <source>Another Notepatra window is restoring your saved session — this window opened separately and won&apos;t auto-save the session.</source>
        <translation>別の Notepatra ウィンドウが保存済みのセッションを復元しています — このウィンドウは別に開かれたため、セッションを自動保存しません。</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>The previous Notepatra session didn&apos;t finish restoring — likely a file in your tab list hung on open.
Your tab list is preserved at:
%1
To retry, remove the problematic entry from that file, then rename it back to session.json.</source>
        <translation>前回の Notepatra セッションの復元が完了しませんでした — タブ一覧のいずれかのファイルを開く途中で応答が止まった可能性があります。
タブ一覧は次の場所に保存されています:
%1
再試行するには、そのファイルから問題のある項目を削除し、名前を session.json に戻してください。</translation>
    </message>
    <message>
        <location line="+88"/>
        <source>The latest edits of tab &quot;%1&quot; were not replayed: %2.</source>
        <translation>タブ「%1」の最新の編集は再適用されませんでした: %2。</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>Session tab dropped — file could not be read: %1</source>
        <translation>セッションのタブを除外しました — ファイルを読み取れませんでした: %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+86"/>
        <source>Session tab dropped — file no longer exists: %1</source>
        <translation>セッションのタブを除外しました — ファイルがもう存在しません: %1</translation>
    </message>
    <message>
        <location line="+145"/>
        <source>…and %1 more</source>
        <translation>…ほか %1 件</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Notepatra — startup notices</source>
        <translation>Notepatra — 起動時のお知らせ</translation>
    </message>
    <message>
        <location line="+202"/>
        <source>File Deleted</source>
        <translation>ファイルが削除されました</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The Git action took &quot;%1&quot; out of the folder.

Keep this file in editor?</source>
        <translation>Git の操作により「%1」がフォルダーから削除されました。

このファイルをエディターに残しますか?</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The file &quot;%1&quot; has been deleted by another program.

Keep this file in editor?</source>
        <translation>ファイル「%1」は別のプログラムによって削除されました。

このファイルをエディターに残しますか?</translation>
    </message>
    <message>
        <location line="+49"/>
        <source>File Changed</source>
        <translation>ファイルが変更されました</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The Git action changed &quot;%1&quot;, and its tab has changes you have not saved.

Do you want to reload it?

  Yes = Reload from disk (lose your changes)
  No = Keep your version</source>
        <translation>Git の操作により「%1」が変更されましたが、そのタブには保存していない変更があります。

再読み込みしますか?

  はい = ディスクから再読み込み (変更内容は失われます)
  いいえ = 現在の内容を保持</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>The file &quot;%1&quot; has been modified by another program.

Do you want to reload it?

  Yes = Reload from disk (lose your changes)
  No = Keep your version</source>
        <translation>ファイル「%1」は別のプログラムによって変更されました。

再読み込みしますか?

  はい = ディスクから再読み込み (変更内容は失われます)
  いいえ = 現在の内容を保持</translation>
    </message>
    <message>
        <location line="+167"/>
        <source>Clear Recent Files</source>
        <translation>最近使ったファイルの一覧をクリア</translation>
    </message>
    <message>
        <location line="+76"/>
        <location line="+435"/>
        <source>Open file(s)</source>
        <translation>ファイルを開く</translation>
    </message>
    <message>
        <location line="-431"/>
        <location line="+435"/>
        <source>Open folder</source>
        <translation>フォルダーを開く</translation>
    </message>
    <message>
        <location line="-424"/>
        <location line="+435"/>
        <source>Workspace: %1</source>
        <translation>ワークスペース: %1</translation>
    </message>
    <message>
        <location line="-432"/>
        <location line="+435"/>
        <source>Workspace set to %1 — enable Coding mode in the AI dock (%2) to browse it.</source>
        <translation>ワークスペースを %1 に設定しました — 参照するには AIドック (%2) でコーディングモードを有効にしてください。</translation>
    </message>
    <message>
        <location line="-364"/>
        <source>Tab %1: %2</source>
        <extracomment>Compare picker entry: %1 = tab number, %2 = tab or file name.</extracomment>
        <translation>タブ %1: %2</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Tab %1: %2 ● untitled</source>
        <translation>タブ %1: %2 ● 無題</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Tab %1: %2 ● unsaved</source>
        <translation>タブ %1: %2 ● 未保存</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Open at least 1 file first.</source>
        <translation>先に少なくとも 1 つのファイルを開いてください。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Browse file from disk...</source>
        <translation>ディスクからファイルを参照...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>%1 — Select LEFT file</source>
        <translation>%1 — 左側のファイルを選択</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Left side:</source>
        <translation>左側:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>%1 — Select RIGHT file</source>
        <translation>%1 — 右側のファイルを選択</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Right side:</source>
        <translation>右側:</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Select LEFT file</source>
        <translation>左側のファイルを選択</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Select RIGHT file</source>
        <translation>右側のファイルを選択</translation>
    </message>
    <message>
        <location line="+286"/>
        <source>Welcome</source>
        <translation>ようこそ</translation>
    </message>
    <message>
        <location line="+132"/>
        <location line="+50"/>
        <location line="+28"/>
        <location line="+15"/>
        <location line="+18"/>
        <source>Check for Updates</source>
        <translation>更新を確認</translation>
    </message>
    <message>
        <location line="-107"/>
        <source>&lt;b&gt;Secure connection unavailable on this system.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra can&apos;t reach GitHub over HTTPS because the OpenSSL runtime isn&apos;t present. Open the release page in your browser to download the latest version manually.</source>
        <translation>&lt;b&gt;このシステムでは安全な接続を利用できません。&lt;/b&gt;&lt;br&gt;&lt;br&gt;OpenSSL ランタイムがないため、Notepatra は HTTPS で GitHub に接続できません。ブラウザーでリリースページを開き、最新バージョンを手動でダウンロードしてください。</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+54"/>
        <source>Open Releases Page</source>
        <translation>リリースページを開く</translation>
    </message>
    <message>
        <location line="-53"/>
        <location line="+54"/>
        <source>Close</source>
        <translation>閉じる</translation>
    </message>
    <message>
        <location line="-9"/>
        <source>&lt;b&gt;Could not reach GitHub.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Reason: &lt;code&gt;%1&lt;/code&gt;&lt;br&gt;&lt;br&gt;%2</source>
        <extracomment>%1 = the network error, %2 = a one-sentence hint.</extracomment>
        <translation>&lt;b&gt;GitHub に接続できませんでした。&lt;/b&gt;&lt;br&gt;&lt;br&gt;理由: &lt;code&gt;%1&lt;/code&gt;&lt;br&gt;&lt;br&gt;%2</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>This looks like a TLS/SSL problem — the OpenSSL runtime may be missing. Open the Releases page in your browser to download manually.</source>
        <translation>TLS/SSL の問題のようです — OpenSSL ランタイムがない可能性があります。ブラウザーでリリースページを開き、手動でダウンロードしてください。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Check your internet connection and try again.</source>
        <translation>インターネット接続を確認して、もう一度お試しください。</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>GitHub returned an unexpected response. Try again later.</source>
        <translation>GitHub から予期しない応答が返されました。しばらくしてからもう一度お試しください。</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>GitHub returned a response with no release tag.</source>
        <translation>GitHub から返された応答にリリースタグがありません。</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>You&apos;re on the latest version.

Notepatra v%1</source>
        <translation>最新バージョンを使用しています。

Notepatra v%1</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>&lt;b&gt;A new version of Notepatra is available.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Installed: &lt;code&gt;v%1&lt;/code&gt;&lt;br&gt;Latest:&amp;nbsp;&amp;nbsp;&amp;nbsp;&amp;nbsp; &lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;Click &lt;b&gt;Download&lt;/b&gt; to open the release page in your browser.</source>
        <translation>&lt;b&gt;Notepatra の新しいバージョンが利用可能です。&lt;/b&gt;&lt;br&gt;&lt;br&gt;インストール済み: &lt;code&gt;v%1&lt;/code&gt;&lt;br&gt;最新:&amp;nbsp;&amp;nbsp;&amp;nbsp;&amp;nbsp; &lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;&lt;b&gt;ダウンロード&lt;/b&gt; をクリックすると、ブラウザーでリリースページが開きます。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Update Available</source>
        <translation>更新プログラムがあります</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Download</source>
        <translation>ダウンロード</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Release Notes</source>
        <translation>リリースノート</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Later</source>
        <translation>後で</translation>
    </message>
    <message>
        <location line="-4182"/>
        <source>Word wrap stays off for files over %1 MB: wrapping them would make the editor freeze.</source>
        <translation>%1 MB を超えるファイルでは折り返しはオフのままです。折り返すとエディターが固まるためです。</translation>
    </message>
    <message>
        <location line="+2713"/>
        <source>The unsaved text of tab &quot;%1&quot; could not be restored: its recovery file is missing.</source>
        <translation>タブ「%1」の未保存のテキストを復元できませんでした。復元用ファイルが見つかりません。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow_gittool.cpp" line="-37"/>
        <source>Resolve conflicts - %1</source>
        <translation>競合の解決 - %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>All conflicts resolved. Save the file, then press Mark resolved in Tahni.</source>
        <translation>すべての競合を解決しました。ファイルを保存してから、Tahni で [解決済みにする] を押してください。</translation>
    </message>
</context>
<context>
    <name>McpBridge</name>
    <message>
        <location filename="../src/mcp_bridge.cpp" line="+560"/>
        <source>The text is %1 characters long; the preview leaves out %2 characters in the middle.</source>
        <translation>テキストは %1 文字あります。プレビューでは中央の %2 文字を省略しています。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>
[... %1 characters not shown ...]
</source>
        <translation>
[... %1 文字は表示されていません ...]
</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The text is %1 lines (%2 characters) long; the preview leaves out %3 lines in the middle.</source>
        <translation>テキストは %1 行 (%2 文字) あります。プレビューでは中央の %3 行を省略しています。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>
[... %1 lines not shown ...]
</source>
        <translation>
[... %1 行は表示されていません ...]
</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>... and %1 more</source>
        <translation>... ほか %1 件</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>[code points: %1]</source>
        <extracomment>Approval card: %1 lists the branch name&apos;s characters as U+XXXX code points.</extracomment>
        <translation>[コードポイント: %1]</translation>
    </message>
    <message>
        <location line="+1757"/>
        <source>insert %1 chars into &apos;%2&apos; at line %3, col %4</source>
        <translation>&apos;%2&apos; の %3 行目 %4 列目に %1 文字を挿入</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>insert %1 chars into &apos;%2&apos; at the cursor</source>
        <translation>&apos;%2&apos; のカーソル位置に %1 文字を挿入</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>(empty text)</source>
        <translation>(空のテキスト)</translation>
    </message>
    <message>
        <location line="+48"/>
        <source>replace the selection in &apos;%1&apos; with %2 chars</source>
        <translation>&apos;%1&apos; の選択範囲を %2 文字で置換</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>(delete the selection)</source>
        <translation>(選択範囲を削除)</translation>
    </message>
    <message>
        <location line="+97"/>
        <source>replace every &apos;%1&apos; with &apos;%2&apos; in &apos;%3&apos;</source>
        <translation>&apos;%3&apos; 内のすべての &apos;%1&apos; を &apos;%2&apos; に置換</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>replace the first &apos;%1&apos; with &apos;%2&apos; in &apos;%3&apos;</source>
        <translation>&apos;%3&apos; 内の最初の &apos;%1&apos; を &apos;%2&apos; に置換</translation>
    </message>
    <message>
        <location line="+7"/>
        <location line="+1890"/>
        <source>Find:
</source>
        <extracomment>Card preview heading; the text to find follows on the next line.</extracomment>
        <translation>検索:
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

置換後:
</translation>
    </message>
    <message>
        <location line="-1889"/>
        <source>(nothing: the match is deleted)</source>
        <translation>(なし: 一致箇所は削除されます)</translation>
    </message>
    <message>
        <location line="+106"/>
        <source>OVERWRITE — save &apos;%1&apos; to %2</source>
        <translation>上書き — &apos;%1&apos; を %2 に保存</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>save &apos;%1&apos; to %2</source>
        <translation>&apos;%1&apos; を %2 に保存</translation>
    </message>
    <message>
        <location line="+329"/>
        <source>create note &apos;%1&apos; (%2 chars)</source>
        <translation>ノート &apos;%1&apos; を作成 (%2 文字)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>(empty body)</source>
        <translation>(空の本文)</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>append %1 chars to &apos;%2&apos;</source>
        <translation>&apos;%2&apos; に %1 文字を追記</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>set reminder on &apos;%1&apos; for %2</source>
        <translation>&apos;%1&apos; に %2 のリマインダーを設定</translation>
    </message>
    <message>
        <location line="+82"/>
        <location line="+377"/>
        <location line="+101"/>
        <location line="+1626"/>
        <source>OVERWRITE existing file: %1</source>
        <translation>既存のファイルを上書き: %1</translation>
    </message>
    <message>
        <location line="-2101"/>
        <source>export &apos;%1&apos; as %2 to %3</source>
        <translation>&apos;%1&apos; を %2 として %3 にエクスポート</translation>
    </message>
    <message>
        <location line="+131"/>
        <source>REPLACE the diagram source of &apos;%1&apos; with %2 chars (the canvas re-renders)</source>
        <translation>&apos;%1&apos; のダイアグラムのソースを %2 文字で置き換え (キャンバスは再描画されます)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>(empty source)</source>
        <translation>(空のソース)</translation>
    </message>
    <message>
        <location line="+240"/>
        <source>export query results from &apos;%1&apos; to %2</source>
        <translation>&apos;%1&apos; のクエリ結果を %2 にエクスポート</translation>
    </message>
    <message>
        <location line="+100"/>
        <source>export a chart as %1 to %2</source>
        <translation>グラフを %1 として %2 にエクスポート</translation>
    </message>
    <message>
        <location line="+194"/>
        <source>close_tab: close &apos;%1&apos; and DISCARD its unsaved changes (they will be lost)</source>
        <translation>close_tab: &apos;%1&apos; を閉じ、未保存の変更を破棄 (変更は失われます)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>close_tab: close &apos;%1&apos;. This kind of tab cannot report whether it holds unsaved work; anything typed or running in it is lost</source>
        <translation>close_tab: &apos;%1&apos; を閉じる。この種類のタブは未保存の作業があるかどうかを報告できません。入力した内容や実行中の処理は失われます</translation>
    </message>
    <message>
        <source>save_all: save %1 modified file(s) to disk</source>
        <translation type="vanished">save_all: 変更された %1 個のファイルをディスクに保存</translation>
    </message>
    <message>
        <source>save_all: save %1 modified file(s) to disk (%2 untitled tab(s) skipped)</source>
        <translation type="vanished">save_all: 変更された %1 個のファイルをディスクに保存 (無題のタブ %2 個はスキップ)</translation>
    </message>
    <message>
        <source>%1 in &apos;%2&apos;: %1 the last %3 edit(s)</source>
        <extracomment>%1 is the verb name undo or redo (kept in English), %2 the tab, %3 a count.</extracomment>
        <translation type="vanished">&apos;%2&apos; で %1: 直近 %3 件の編集を %1</translation>
    </message>
    <message>
        <location line="+125"/>
        <source>transform_lines in &apos;%1&apos;: %2 on the selection</source>
        <extracomment>%2 is a line operation name (kept in English).</extracomment>
        <translation>&apos;%1&apos; で transform_lines: 選択範囲に %2</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>transform_lines in &apos;%1&apos;: %2 on the whole document</source>
        <translation>&apos;%1&apos; で transform_lines: ドキュメント全体に %2</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>convert_case in &apos;%1&apos;: %2 case on the selection</source>
        <extracomment>%2 is a case mode name: upper, lower, proper, sentence or invert (kept in English).</extracomment>
        <translation>&apos;%1&apos; で convert_case: 選択範囲に %2 case</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>convert_case in &apos;%1&apos;: %2 case on the whole document</source>
        <translation>&apos;%1&apos; で convert_case: ドキュメント全体に %2 case</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>comment_lines in &apos;%1&apos;: %2 %3 comments on lines %4-%5</source>
        <extracomment>%2 is toggle, comment or uncomment; %3 is line or block (both kept in English).</extracomment>
        <translation>&apos;%1&apos; で comment_lines: %4-%5 行に %2 %3 コメント</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>line_edit in &apos;%1&apos;: %2 line %3</source>
        <extracomment>%2 is duplicate, delete, move_up or move_down (kept in English).</extracomment>
        <translation>&apos;%1&apos; で line_edit: %3 行目を %2</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>set_eol in &apos;%1&apos;: line endings to %2, converting every existing line ending</source>
        <extracomment>%2 is CRLF, LF or CR.</extracomment>
        <translation>&apos;%1&apos; で set_eol: 改行コードを %2 にし、既存の改行コードをすべて変換</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>set_eol in &apos;%1&apos;: line endings to %2, for new lines only</source>
        <translation>&apos;%1&apos; で set_eol: 改行コードを %2 に (新しい行のみ)</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>set_encoding in &apos;%1&apos;: save as %2 from now on (the text is unchanged; the tab becomes modified)</source>
        <translation>&apos;%1&apos; で set_encoding: 今後は %2 で保存 (テキストは変更されず、タブは変更済みになります)</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>set_encoding in &apos;%1&apos;: RELOAD from disk decoded as %2 (UNSAVED CHANGES WILL BE LOST)</source>
        <translation>&apos;%1&apos; で set_encoding: %2 としてデコードしてディスクから再読み込み (未保存の変更は失われます)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>set_encoding in &apos;%1&apos;: RELOAD from disk decoded as %2</source>
        <translation>&apos;%1&apos; で set_encoding: %2 としてデコードしてディスクから再読み込み</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>reload_tab: reload &apos;%1&apos; from disk (UNSAVED CHANGES WILL BE LOST)</source>
        <translation>reload_tab: &apos;%1&apos; をディスクから再読み込み (未保存の変更は失われます)</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>rename_file: rename %1 to &apos;%2&apos; in the same folder (its unsaved changes are saved first)</source>
        <translation>rename_file: 同じフォルダー内で %1 の名前を &apos;%2&apos; に変更 (未保存の変更は先に保存されます)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>rename_file: rename %1 to &apos;%2&apos; in the same folder</source>
        <translation>rename_file: 同じフォルダー内で %1 の名前を &apos;%2&apos; に変更</translation>
    </message>
    <message>
        <location line="+321"/>
        <source>regex</source>
        <extracomment>Search-mode flag on an approval card, listed with commas before &quot;match&quot;.</extracomment>
        <translation>正規表現</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>literal</source>
        <translation>リテラル</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>case-sensitive</source>
        <translation>大文字と小文字を区別</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>case-insensitive</source>
        <translation>大文字と小文字を区別しない</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>whole word</source>
        <translation>単語単位</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>replace every %1 match of &apos;%2&apos; with &apos;%3&apos;</source>
        <extracomment>%1 is a comma-separated list of search flags (regex, case-sensitive, ...).</extracomment>
        <translation>&apos;%2&apos; に一致する箇所 (%1) をすべて &apos;%3&apos; に置換</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>replace the first %1 match of &apos;%2&apos; with &apos;%3&apos;</source>
        <translation>&apos;%2&apos; に一致する最初の箇所 (%1) を &apos;%3&apos; に置換</translation>
    </message>
    <message>
        <source>apply_edit in %1 open tab(s): %2 (%3 match(es) in total)</source>
        <translation type="vanished">開いている %1 個のタブで apply_edit: %2 (合計 %3 件の一致)</translation>
    </message>
    <message>
        <source>apply_edit in &apos;%1&apos;: %2 (%3 match(es))</source>
        <translation type="vanished">&apos;%1&apos; で apply_edit: %2 (%3 件の一致)</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>(nothing: each match is deleted)</source>
        <translation>(なし: 各一致箇所は削除されます)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>

Matches per tab:
</source>
        <translation>

タブごとの一致数:
</translation>
    </message>
    <message>
        <location line="+203"/>
        <source>AI tool (MCP) requests: %1</source>
        <extracomment>Approval card heading; %1 describes the requested change.</extracomment>
        <translation>AI ツール (MCP) からの要求: %1</translation>
    </message>
    <message>
        <location line="+50"/>
        <source>Approve</source>
        <translation>承認</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Deny</source>
        <translation>拒否</translation>
    </message>
    <message>
        <location line="+49"/>
        <source>Auto-deny in %1:%2</source>
        <translation>%1:%2 後に自動拒否</translation>
    </message>
    <message>
        <source>git add in %1: stage %2 file(s)</source>
        <translation type="vanished">%1 で git add: %2 個のファイルをステージ</translation>
    </message>
    <message>
        <source>git reset in %1: unstage %2 file(s) (the working copy is kept)</source>
        <translation type="vanished">%1 で git reset: %2 個のファイルのステージを解除 (作業コピーは保持されます)</translation>
    </message>
    <message>
        <source>git checkout -- in %1: discard the uncommitted changes in %2 file(s)</source>
        <translation type="vanished">%1 で git checkout --: %2 個のファイルの未コミットの変更を破棄</translation>
    </message>
    <message>
        <source>Data loss: the working-tree changes in these files are thrown away and cannot be recovered. Each file goes back to its staged (or last committed) content; staged changes are kept and untracked files are never touched.</source>
        <translation type="vanished">データ損失: これらのファイルの作業ツリーの変更は破棄され、復元できません。各ファイルはステージ済み (または最後にコミットされた) 内容に戻ります。ステージ済みの変更は保持され、追跡されていないファイルには一切触れません。</translation>
    </message>
    <message>
        <location filename="../src/mcp_bridge_git.cpp" line="+381"/>
        <source>Staged files on the credential deny-list: %1</source>
        <translation>認証情報の拒否リストに含まれるステージ済みのファイル: %1</translation>
    </message>
    <message>
        <source>git commit on branch &apos;%1&apos; in %2: %3 staged file(s); hooks run</source>
        <translation type="vanished">%2 のブランチ &apos;%1&apos; で git commit: ステージ済みのファイル %3 個。フックが実行されます</translation>
    </message>
    <message numerus="yes">
        <location line="-77"/>
        <source>discard the uncommitted changes (staged and unstaged) in %n file(s) in %1</source>
        <translation>
            <numerusform>%1 内の %n 個のファイルで、コミットされていない変更 (ステージ済み・未ステージの両方) を破棄</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>and delete %n untracked file(s)</source>
        <translation>
            <numerusform>さらに追跡されていない %n 個のファイルを削除</numerusform>
        </translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Deleted:</source>
        <translation>削除対象:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Data loss risk: the uncommitted changes in these files are thrown away (staged ones too). A safety copy is kept, so Undo in Tahni (or git_undo) can bring them back.</source>
        <translation>データ損失のおそれ: これらのファイルのコミットされていない変更は破棄されます (ステージ済みのものも含む)。安全コピーが保持されるので、Tahni の [元に戻す] (または git_undo) で復元できます。</translation>
    </message>
    <message numerus="yes">
        <location line="+70"/>
        <source>git commit --amend on branch &apos;%1&apos; in %2: replace the last commit (%n staged file(s) added); hooks run</source>
        <translation>
            <numerusform>%2 のブランチ &apos;%1&apos; で git commit --amend: 直前のコミットを置き換えます (ステージ済みの %n 個のファイルを追加)。フックが実行されます</numerusform>
        </translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Message:
%1

Staged files:
%2</source>
        <translation>メッセージ:
%1

ステージ済みのファイル:
%2</translation>
    </message>
    <message>
        <location line="+65"/>
        <source>create branch &apos;%1&apos; at the current commit of &apos;%2&apos; in %3 and switch to it</source>
        <translation>%3 で &apos;%2&apos; の現在のコミットにブランチ &apos;%1&apos; を作成し、切り替え</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>create branch &apos;%1&apos; at the current commit of &apos;%2&apos; in %3</source>
        <translation>%3 で &apos;%2&apos; の現在のコミットにブランチ &apos;%1&apos; を作成</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>create branch &apos;%1&apos; at &apos;%2&apos; in %3 and switch to it</source>
        <translation>%3 で &apos;%2&apos; にブランチ &apos;%1&apos; を作成して切り替え</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>create branch &apos;%1&apos; at &apos;%2&apos; in %3</source>
        <translation>%3 で &apos;%2&apos; にブランチ &apos;%1&apos; を作成</translation>
    </message>
    <message>
        <location line="+66"/>
        <source>switch branch in %1: &apos;%2&apos; -&gt; &apos;%3&apos; (git refuses if it would overwrite local changes; open files reload from disk)</source>
        <translation>%1 でブランチを切り替え: &apos;%2&apos; -&gt; &apos;%3&apos; (ローカルの変更を上書きする場合、git は拒否します。開いているファイルはディスクから再読み込みされます)</translation>
    </message>
    <message numerus="yes">
        <location line="+79"/>
        <source>git stash push in %1: set aside the changes in %n tracked file(s) (untracked files stay)</source>
        <translation>
            <numerusform>%1 で git stash push: 追跡対象の %n 個のファイルの変更を一時退避 (追跡されていないファイルはそのまま)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+33"/>
        <source>git stash drop in %1: delete stash@{%2} (&apos;%3&apos;)</source>
        <translation>%1 で git stash drop: stash@{%2} (&apos;%3&apos;) を削除</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>A copy is kept, so Undo in Tahni (or git_undo) can bring the stash back.</source>
        <translation>コピーが保持されるので、Tahni の [元に戻す] (または git_undo) でスタッシュを復元できます。</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>git stash %1 in %2: re-apply stash@{%3} (&apos;%4&apos;) and drop it if it applies cleanly</source>
        <extracomment>%1 is the git stash action, pop or apply (kept in English).</extracomment>
        <translation>%2 で git stash %1: stash@{%3} (&apos;%4&apos;) を再適用し、問題なく適用できたら削除</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>git stash %1 in %2: re-apply stash@{%3} (&apos;%4&apos;) and keep it</source>
        <translation>%2 で git stash %1: stash@{%3} (&apos;%4&apos;) を再適用して残す</translation>
    </message>
    <message numerus="yes">
        <location line="+39"/>
        <source>git fetch --all --prune in %1: download what is new from %n remote(s) (network; your files and branches do not change)</source>
        <translation>
            <numerusform>%1 で git fetch --all --prune: %n 個のリモートから新しい内容をダウンロード (ネットワーク使用。ファイルとブランチは変更されません)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+372"/>
        <source>undo in %1: %2</source>
        <translation>%1 で元に戻す: %2</translation>
    </message>
    <message numerus="yes">
        <location line="+390"/>
        <source>rewrite history of &apos;%1&apos; in %2: the newest %n commit(s) become %3</source>
        <translation>
            <numerusform>%2 の &apos;%1&apos; の履歴を書き換え: 最新の %n 個のコミットが %3 になります</numerusform>
        </translation>
    </message>
    <message>
        <source>Commit ids change. A backup is kept, so Undo in the Git tool (or git_undo) puts the history back.</source>
        <translation type="vanished">コミット ID が変わります。バックアップが保持されるので、Git ツールの [元に戻す] (または git_undo) で履歴を元に戻せます。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Commit ids change. A backup is kept, so Undo in Tahni (or git_undo) puts the history back.</source>
        <translation>コミット ID が変わります。バックアップが保持されるので、Tahni の [元に戻す] (または git_undo) で履歴を元に戻せます。</translation>
    </message>
    <message numerus="yes">
        <location line="+4"/>
        <source>%n of these commits are already on the server.</source>
        <translation>
            <numerusform>これらのコミットのうち %n 個はすでにサーバーにあります。</numerusform>
        </translation>
    </message>
    <message>
        <location line="+36"/>
        <source>git merge --no-ff &apos;%1&apos; into &apos;%2&apos; in %3 (always makes a merge commit; stops on conflicts)</source>
        <translation>%3 で git merge --no-ff: &apos;%1&apos; を &apos;%2&apos; にマージ (常にマージコミットを作成。競合があると停止)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>git merge &apos;%1&apos; into &apos;%2&apos; in %3 (stops on conflicts)</source>
        <translation>%3 で git merge: &apos;%1&apos; を &apos;%2&apos; にマージ (競合があると停止)</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>git revert %1 in %2: add a new commit on &apos;%3&apos; that undoes it (stops on conflicts)</source>
        <translation>%2 で git revert %1: &apos;%3&apos; にそれを打ち消す新しいコミットを追加 (競合があると停止)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>git cherry-pick %1 in %2: copy it onto &apos;%3&apos; as a new commit (stops on conflicts)</source>
        <translation>%2 で git cherry-pick %1: 新しいコミットとして &apos;%3&apos; にコピー (競合があると停止)</translation>
    </message>
    <message numerus="yes">
        <location line="+70"/>
        <source>mark %n file(s) as resolved in %1 (git add)</source>
        <translation>
            <numerusform>%1 で %n 個のファイルを解決済みにする (git add)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+16"/>
        <source>resolve %n conflicted file(s) in %1 by keeping our side (the current branch)</source>
        <translation>
            <numerusform>%1 で競合している %n 個のファイルを、こちら側 (現在のブランチ) を採用して解決</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>resolve %n conflicted file(s) in %1 by keeping their side (the incoming change)</source>
        <translation>
            <numerusform>%1 で競合している %n 個のファイルを、相手側 (取り込まれる変更) を採用して解決</numerusform>
        </translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The other side&apos;s changes in these files are dropped. Undo in Tahni (or git_undo) brings them back.</source>
        <translation>これらのファイルでは、もう一方の側の変更が破棄されます。Tahni の [元に戻す] (または git_undo) で復元できます。</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>continue the %1 in progress in %2</source>
        <translation>%2 で進行中の %1 を続行</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>abort the %1 in progress in %2 and go back to how things were before it started</source>
        <translation>%2 で進行中の %1 を中止し、開始前の状態に戻す</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Changes made while resolving are thrown away. A safety copy of your files is kept.</source>
        <translation>解決中に行った変更は破棄されます。ファイルの安全コピーは保持されます。</translation>
    </message>
    <message>
        <location line="+53"/>
        <source>create tag &apos;%1&apos; at %2 in %3</source>
        <translation>%3 で %2 にタグ &apos;%1&apos; を作成</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>create annotated tag &apos;%1&apos; at %2 in %3</source>
        <translation>%3 で %2 に注釈付きタグ &apos;%1&apos; を作成</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>delete tag &apos;%1&apos; in %2 (only here, not on the server)</source>
        <translation>%2 でタグ &apos;%1&apos; を削除 (ここだけで、サーバー上では削除しない)</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>git push %1 tag &apos;%2&apos; from %3 (network)</source>
        <translation>%3 から git push %1 でタグ &apos;%2&apos; をプッシュ (ネットワーク使用)</translation>
    </message>
    <message>
        <location line="+91"/>
        <source>check that %1 answers (git ls-remote; network; nothing changes)</source>
        <translation>%1 が応答するか確認 (git ls-remote。ネットワーク使用。何も変更しない)</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>git remote add &apos;%1&apos; %2 in %3</source>
        <translation>%3 で git remote add &apos;%1&apos; %2</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>point remote &apos;%1&apos; at %2 in %3</source>
        <translation>%3 でリモート &apos;%1&apos; の参照先を %2 にする</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>rename remote &apos;%1&apos; to &apos;%2&apos; in %3</source>
        <translation>%3 でリモート &apos;%1&apos; の名前を &apos;%2&apos; に変更</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>remove remote &apos;%1&apos; from %2</source>
        <translation>%2 からリモート &apos;%1&apos; を削除</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Its remote-tracking branches go too. Undo in Tahni (or git_undo) adds it back.</source>
        <translation>そのリモート追跡ブランチも削除されます。Tahni の [元に戻す] (または git_undo) で追加し直せます。</translation>
    </message>
    <message>
        <location line="+82"/>
        <source>create local branch &apos;%1&apos; tracking &apos;%2&apos; in %3 and switch to it</source>
        <translation>%3 で &apos;%2&apos; を追跡するローカルブランチ &apos;%1&apos; を作成して切り替え</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>create local branch &apos;%1&apos; tracking &apos;%2&apos; in %3</source>
        <translation>%3 で &apos;%2&apos; を追跡するローカルブランチ &apos;%1&apos; を作成</translation>
    </message>
    <message>
        <location line="+40"/>
        <source>git push -u %1 %2 in %3: publish &apos;%2&apos; and link it (network; never forced)</source>
        <translation>%3 で git push -u %1 %2: &apos;%2&apos; を公開してリンク (ネットワーク使用。強制はしない)</translation>
    </message>
    <message>
        <location line="+53"/>
        <source>delete branch &apos;%1&apos; on the server &apos;%2&apos; (from %3; network)</source>
        <translation>サーバー &apos;%2&apos; のブランチ &apos;%1&apos; を削除 (%3 から。ネットワーク使用)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Notepatra has no copy of this branch, so it cannot be restored afterwards.</source>
        <translation>Notepatra にはこのブランチのコピーがないため、後で復元することはできません。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>It goes for everyone using the server. Undo in Tahni (or git_undo) can upload it again.</source>
        <translation>サーバーを使用しているすべての人にとって削除されます。Tahni の [元に戻す] (または git_undo) で再アップロードできます。</translation>
    </message>
    <message>
        <location line="+65"/>
        <source>rename branch &apos;%1&apos; to &apos;%2&apos; in %3</source>
        <translation>%3 でブランチ &apos;%1&apos; の名前を &apos;%2&apos; に変更</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>delete branch &apos;%1&apos; in %2, even if it has commits no other branch has (it was at %3)</source>
        <translation>%2 でブランチ &apos;%1&apos; を削除 (他のブランチにないコミットがあっても削除。%3 を指していました)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>delete branch &apos;%1&apos; in %2 (it was at %3)</source>
        <translation>%2 でブランチ &apos;%1&apos; を削除 (%3 を指していました)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Its last commit is kept, so Undo in Tahni (or git_undo) can bring the branch back.</source>
        <translation>最後のコミットは保持されるので、Tahni の [元に戻す] (または git_undo) でブランチを復元できます。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>link branch &apos;%1&apos; to &apos;%2&apos; in %3 (pull and push use it)</source>
        <translation>%3 でブランチ &apos;%1&apos; を &apos;%2&apos; にリンク (プルとプッシュで使用)</translation>
    </message>
    <message>
        <location line="+94"/>
        <source>git reset --%1 in %2: move &apos;%3&apos; to %4</source>
        <translation>%2 で git reset --%1: &apos;%3&apos; を %4 に移動</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Commits that leave the branch:</source>
        <translation>ブランチから外れるコミット:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Uncommitted changes thrown away:</source>
        <translation>破棄される未コミットの変更:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Data loss risk: uncommitted changes in tracked files are thrown away. A safety copy is kept, so Undo in Tahni (or git_undo) can bring them back.</source>
        <translation>データ損失のおそれ: 追跡対象ファイルのコミットされていない変更は破棄されます。安全コピーが保持されるので、Tahni の [元に戻す] (または git_undo) で復元できます。</translation>
    </message>
    <message>
        <location line="+45"/>
        <source>set your git name and email for every repository (global) to %1 &lt;%2&gt;</source>
        <translation>すべてのリポジトリ用 (グローバル) の git の名前とメールアドレスを %1 &lt;%2&gt; に設定</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>set your git name and email for %3 to %1 &lt;%2&gt;</source>
        <translation>%3 用の git の名前とメールアドレスを %1 &lt;%2&gt; に設定</translation>
    </message>
    <message>
        <location line="+94"/>
        <source>git clone %1 into %2 (network)</source>
        <translation>git clone: %1 を %2 にクローン (ネットワーク使用)</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>git init in %1: start keeping versions of this folder</source>
        <translation>%1 で git init: このフォルダーのバージョン管理を開始</translation>
    </message>
    <message>
        <source>git stash push -u in %1: set aside the changes in %2 file(s), untracked ones included</source>
        <translation type="vanished">%1 で git stash push -u: %2 個のファイルの変更を退避 (追跡されていないファイルを含む)</translation>
    </message>
    <message>
        <source>git stash push -u in %1: set aside the changes in %2 file(s), untracked ones included (&apos;%3&apos;)</source>
        <extracomment>%3 is the stash message the client supplied.</extracomment>
        <translation type="vanished">%1 で git stash push -u: %2 個のファイルの変更を退避 (追跡されていないファイルを含む) (&apos;%3&apos;)</translation>
    </message>
    <message>
        <location line="-1846"/>
        <source>git stash %1 in %2: re-apply the latest stash (stash@{0}) and drop it if it applies cleanly</source>
        <extracomment>%1 is the git stash action, pop or apply (kept in English).</extracomment>
        <translation>%2 で git stash %1: 最新のスタッシュ (stash@{0}) を再適用し、問題なく適用できた場合は削除</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>git stash %1 in %2: re-apply the latest stash (stash@{0}) and keep it</source>
        <translation>%2 で git stash %1: 最新のスタッシュ (stash@{0}) を再適用し、保持</translation>
    </message>
    <message>
        <location line="-37"/>
        <location line="+1160"/>
        <source>Message:
</source>
        <translation>メッセージ:
</translation>
    </message>
    <message>
        <source>git fetch from remote &apos;%1&apos; in %2 (network)</source>
        <translation type="vanished">%2 でリモート &apos;%1&apos; から git fetch (ネットワーク)</translation>
    </message>
    <message>
        <location line="-1005"/>
        <source>git pull --ff-only: fast-forward &apos;%1&apos; to &apos;%2&apos; in %3 (network; refused if the branches diverged)</source>
        <translation>git pull --ff-only: %3 で &apos;%1&apos; を &apos;%2&apos; に早送り (ネットワーク。ブランチが分岐している場合は拒否)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>git pull: merge &apos;%2&apos; into &apos;%1&apos; in %3 (network; may create a merge commit or stop on conflicts)</source>
        <translation>git pull: %3 で &apos;%2&apos; を &apos;%1&apos; にマージ (ネットワーク使用。マージコミットが作成されるか、競合があると停止する場合があります)</translation>
    </message>
    <message>
        <location line="+89"/>
        <source>git push -u: send &apos;%1&apos; to &apos;%2&apos; in %3 and link them (network; never forced)</source>
        <translation>git push -u: %3 で &apos;%1&apos; を &apos;%2&apos; に送信してリンク (ネットワーク使用。強制はしない)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>git push: send &apos;%1&apos; to &apos;%2&apos; in %3 (network; never forced)</source>
        <translation>git push: %3 で &apos;%1&apos; を &apos;%2&apos; に送信 (ネットワーク。強制プッシュは行いません)</translation>
    </message>
    <message>
        <location filename="../src/mcp_bridge.cpp" line="+243"/>
        <source>stage hunk %1 of %2 (%3) into the git index</source>
        <translation>%2 のハンク %1 (%3) を git インデックスにステージ</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>revert hunk %1 of %2 (%3) in the working copy</source>
        <translation>作業コピーで %2 のハンク %1 (%3) を元に戻す</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Data loss: the lines this hunk added or changed are removed from the file and cannot be recovered.</source>
        <translation>データ損失: このハンクで追加または変更された行はファイルから削除され、復元できません。</translation>
    </message>
    <message>
        <location line="+60"/>
        <source>resolve conflict %1 in %2 (lines %3-%4) taking both sides (ours, then theirs), then save the file</source>
        <translation>%2 の競合 %1 (%3-%4 行) を両側 (ours、次に theirs) を採用して解決し、ファイルを保存</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>resolve conflict %1 in %2 (lines %3-%4) taking %5, then save the file</source>
        <extracomment>%5 is ours or theirs (kept in English).</extracomment>
        <translation>%2 の競合 %1 (%3-%4 行) を %5 を採用して解決し、ファイルを保存</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>(the region becomes empty)</source>
        <translation>(この領域は空になります)</translation>
    </message>
    <message>
        <location line="+74"/>
        <source>unknown</source>
        <extracomment>Shown on an approval card when a reminder&apos;s due time is unknown.</extracomment>
        <translation>不明</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>delete the reminder on note &apos;%1&apos; (due %2)</source>
        <translation>ノート &apos;%1&apos; のリマインダーを削除 (期限 %2)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>dismiss the reminder on note &apos;%1&apos; (due %2); it will not fire again</source>
        <translation>ノート &apos;%1&apos; のリマインダーを解除 (期限 %2)。今後は通知されません</translation>
    </message>
    <message>
        <source>snooze the reminder on note &apos;%1&apos; for %2 minute(s), until %3</source>
        <translation type="vanished">ノート &apos;%1&apos; のリマインダーを %2 分間 (%3 まで) スヌーズ</translation>
    </message>
    <message numerus="yes">
        <location line="-1244"/>
        <source>save_all: save %n modified file(s) to disk</source>
        <translation>
            <numerusform>save_all: 変更された %n 個のファイルをディスクに保存</numerusform>
        </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>save_all: save %1 to disk (%2 skipped)</source>
        <extracomment>%1 = &quot;N modified file(s)&quot;, %2 = &quot;N untitled tab(s)&quot;.</extracomment>
        <translation>save_all: %1 をディスクに保存 (%2 はスキップ)</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n modified file(s)</source>
        <translation>
            <numerusform>変更されたファイル %n 個</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n untitled tab(s)</source>
        <translation>
            <numerusform>無題のタブ %n 個</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+47"/>
        <source>%1 in &apos;%2&apos;: %1 the last %n edit(s)</source>
        <extracomment>%1 is the verb name undo or redo (kept in English), %2 the tab, %n the number of edits.</extracomment>
        <translation>
            <numerusform>&apos;%2&apos; で %1: 直近 %n 件の編集を %1</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>apply_edit in %1 open tab(s): %2 (%n match(es) in total)</source>
        <extracomment>%1 = number of open tabs, %2 = the edit; %n = matches in total.</extracomment>
        <translation type="vanished">
            <numerusform>開いている %1 個のタブで apply_edit: %2 (合計 %n 件の一致)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+467"/>
        <source>apply_edit in %1: %2 (%n match(es) in total)</source>
        <extracomment>%1 = &quot;N open tab(s)&quot;, %2 = the edit; %n = matches in total.</extracomment>
        <translation>
            <numerusform>%1で apply_edit: %2 (合計 %n 件の一致)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n open tab(s)</source>
        <translation>
            <numerusform>開いている %n 個のタブ</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+4"/>
        <source>apply_edit in &apos;%1&apos;: %2 (%n match(es))</source>
        <translation>
            <numerusform>&apos;%1&apos; で apply_edit: %2 (%n 件の一致)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location filename="../src/mcp_bridge_git.cpp" line="-676"/>
        <source>git add in %1: stage %n file(s)</source>
        <translation>
            <numerusform>%1 で git add: %n 個のファイルをステージ</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+34"/>
        <source>git reset in %1: unstage %n file(s) (the working copy is kept)</source>
        <translation>
            <numerusform>%1 で git reset: %n 個のファイルのステージを解除 (作業コピーは保持されます)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>git checkout -- in %1: discard the uncommitted changes in %n file(s)</source>
        <translation type="vanished">
            <numerusform>%1 で git checkout --: %n 個のファイルの未コミットの変更を破棄</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+163"/>
        <source>git commit on branch &apos;%1&apos; in %2: %n staged file(s); hooks run</source>
        <translation>
            <numerusform>%2 のブランチ &apos;%1&apos; で git commit: ステージ済みのファイル %n 個。フックが実行されます</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+149"/>
        <source>switch branch in %1: &apos;%2&apos; -&gt; &apos;%3&apos;, throwing away the uncommitted changes in %n file(s) (open files reload from disk)</source>
        <translation>
            <numerusform>%1 でブランチを切り替え: &apos;%2&apos; -&gt; &apos;%3&apos;。%n 個のファイルのコミットされていない変更は破棄されます (開いているファイルはディスクから再読み込みされます)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Data loss risk: uncommitted changes are thrown away. A safety copy is kept, so Undo in Tahni (or git_undo) can bring them back.</source>
        <translation>データ損失のおそれ: コミットされていない変更は破棄されます。安全コピーが保持されるので、Tahni の [元に戻す] (または git_undo) で復元できます。</translation>
    </message>
    <message numerus="yes">
        <location line="+57"/>
        <source>git stash push -u in %1: set aside the changes in %n file(s), untracked ones included</source>
        <translation>
            <numerusform>%1 で git stash push -u: %n 個のファイルの変更を退避 (追跡されていないファイルを含む)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+5"/>
        <source>git stash push -u in %1: set aside the changes in %n file(s), untracked ones included (&apos;%2&apos;)</source>
        <translation>
            <numerusform>%1 で git stash push -u: %n 個のファイルの変更を退避 (追跡されていないファイルを含む) (&apos;%2&apos;)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location filename="../src/mcp_bridge.cpp" line="+725"/>
        <source>snooze the reminder on note &apos;%1&apos; for %n minute(s), until %2</source>
        <translation>
            <numerusform>ノート &apos;%1&apos; のリマインダーを %n 分間 (%2 まで) スヌーズ</numerusform>
        </translation>
    </message>
    <message>
        <location line="+47"/>
        <source>rename note &apos;%1&apos; to &apos;%2&apos; (the file is renamed to match)</source>
        <translation>ノート &apos;%1&apos; の名前を &apos;%2&apos; に変更 (ファイル名もそれに合わせて変更されます)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>move note &apos;%1&apos; to the Noter Trash (restore_note brings it back)</source>
        <translation>ノート &apos;%1&apos; を Noter のゴミ箱に移動 (restore_note で元に戻せます)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>restore note &apos;%1&apos; from the Noter Trash to the Inbox</source>
        <translation>ノート &apos;%1&apos; を Noter のゴミ箱から受信箱に復元</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>This cannot be undone: the note and its backup copies are deleted from disk.</source>
        <translation>この操作は元に戻せません: ノートとそのバックアップコピーはディスクから削除されます。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>permanently delete note &apos;%1&apos; from the Noter Trash</source>
        <translation>ノート &apos;%1&apos; を Noter のゴミ箱から完全に削除</translation>
    </message>
    <message>
        <location line="+53"/>
        <source>export note &apos;%1&apos; as %2 to %3 (images go to a .assets folder next to it)</source>
        <translation>ノート &apos;%1&apos; を %2 として %3 にエクスポート (画像は隣の .assets フォルダーに保存されます)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>export note &apos;%1&apos; as %2 to %3</source>
        <translation>ノート &apos;%1&apos; を %2 として %3 にエクスポート</translation>
    </message>
    <message>
        <location line="+243"/>
        <source>change preference %1: %2 -&gt; %3 (applied to every open editor and saved)</source>
        <extracomment>%1 is a preference key (kept in English); %2 and %3 the old and new values.</extracomment>
        <translation>設定 %1 を変更: %2 -&gt; %3 (開いているすべてのエディターに適用され、保存されます)</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>set the workspace folder to %1 (was: %2). Read tools such as search_project and the git tools then see the files under it.</source>
        <translation>ワークスペースフォルダーを %1 に設定 (変更前: %2)。search_project などの読み取りツールや git ツールは、その配下のファイルを参照するようになります。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>none</source>
        <comment>no previous workspace folder</comment>
        <translation>なし</translation>
    </message>
    <message>
        <location line="+48"/>
        <source>driver %1, database %2</source>
        <extracomment>Approval card: a saved database connection. %1 is a Qt SQL driver name.</extracomment>
        <translation>ドライバー %1、データベース %2</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>driver %1, database %2, host %3</source>
        <extracomment>Approval card: a saved database connection. %3 is host or host:port.</extracomment>
        <translation>ドライバー %1、データベース %2、ホスト %3</translation>
    </message>
    <message>
        <location line="+93"/>
        <source>This changes data in the database. Notepatra cannot undo it.</source>
        <translation>これはデータベースのデータを変更します。Notepatra では元に戻せません。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>run SQL on connection &apos;%1&apos; (%2): 1 statement</source>
        <translation>接続 &apos;%1&apos; (%2) で SQL を実行: 1 ステートメント</translation>
    </message>
    <message>
        <location line="+48"/>
        <source>delete the saved database connection &apos;%1&apos; (%2). The database itself is not touched.</source>
        <translation>保存済みのデータベース接続 &apos;%1&apos; (%2) を削除。データベース自体には触れません。</translation>
    </message>
    <message>
        <location line="+110"/>
        <source>The saved password and connection options are cleared because the server or account changes; the user re-enters them in Manage Connections.</source>
        <translation>サーバーまたはアカウントが変わるため、保存済みのパスワードと接続オプションは消去されます。ユーザーは [接続の管理] で再入力します。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>add the database connection &apos;%1&apos; (no password is stored; the user enters it in Manage Connections)</source>
        <translation>データベース接続 &apos;%1&apos; を追加 (パスワードは保存されません。ユーザーが [接続の管理] で入力します)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>update the database connection &apos;%1&apos;</source>
        <translation>データベース接続 &apos;%1&apos; を更新</translation>
    </message>
    <message>
        <location line="+10"/>
        <location line="+4"/>
        <source>loopback: this machine</source>
        <translation>ループバック: このマシン</translation>
    </message>
    <message>
        <location line="-1"/>
        <source>resolved by DNS when sent</source>
        <translation>送信時に DNS で解決</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>link-local network address</source>
        <translation>リンクローカル ネットワーク アドレス</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>private network address</source>
        <translation>プライベート ネットワーク アドレス</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>public address</source>
        <translation>パブリック アドレス</translation>
    </message>
    <message>
        <location line="+150"/>
        <source>send HTTP %1 to %2://%3%4%5</source>
        <extracomment>%1 is the HTTP method; %2://%3%4%5 together form the URL (scheme, host, :port, path).</extracomment>
        <translation>HTTP %1 を %2://%3%4%5 に送信</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Host: %1 (%2)</source>
        <extracomment>%2 says what kind of address the host is (loopback, private network, ...).</extracomment>
        <translation>ホスト: %1 (%2)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Query string: %1 characters (not shown)</source>
        <translation>クエリ文字列: %1 文字 (非表示)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Headers: %1</source>
        <translation>ヘッダー: %1</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>none</source>
        <comment>no HTTP headers</comment>
        <translation>なし</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Body: %1 bytes</source>
        <translation>ボディ: %1 バイト</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Variables from: the .http file only (no environment)</source>
        <translation>変数の取得元: .http ファイルのみ (環境なし)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Variables from: environment &apos;%1&apos; and the .http file</source>
        <translation>変数の取得元: 環境 &apos;%1&apos; と .http ファイル</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Exactly this request is sent: variables were resolved for this card and are not resolved again. Redirects are not followed; 30 s timeout. The REST Client tab shows the response; its own request fields are left as they are.</source>
        <translation>このリクエストがそのまま送信されます: 変数はこのカード用に解決済みで、再度解決されることはありません。リダイレクトには従わず、タイムアウトは 30 秒です。レスポンスは RESTクライアントのタブに表示されます。タブ自体のリクエスト欄はそのままです。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>History keeps the request as written ({{variables}} unexpanded) with secrets as &lt;redacted&gt;: secret headers (Authorization, Cookie, any *key* header), URL user-info and token-like query values, and secret-named fields of a JSON or form body; any other body is kept only if it is under 4 KB of text.</source>
        <translation>履歴には、記述どおりのリクエスト ({{variables}} は未展開) が、シークレットを &lt;redacted&gt; にした状態で保存されます: シークレットのヘッダー (Authorization、Cookie、*key* を含むヘッダー)、URL のユーザー情報とトークンのようなクエリ値、JSON またはフォームのボディ内のシークレット名のフィールド。それ以外のボディは、4 KB 未満のテキストの場合のみ保存されます。</translation>
    </message>
    <message>
        <location line="+36"/>
        <source>clear the recent files list (%1 entries; the files themselves are not touched)</source>
        <translation>最近使ったファイルの一覧をクリア (%1 件。ファイル自体には触れません)</translation>
    </message>
</context>
<context>
    <name>MergeHelperWidget</name>
    <message>
        <location filename="../src/merge_helper_widget.cpp" line="+122"/>
        <source>ours</source>
        <comment>git merge: our side of a conflict</comment>
        <translation>ours (自分側)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>theirs</source>
        <comment>git merge: their side of a conflict</comment>
        <translation>theirs (相手側)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Conflict %1/%2 — %3 ↔ %4 (line %5)</source>
        <translation>競合 %1/%2 — %3 ↔ %4 (%5 行目)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Take ours</source>
        <translation>自分側を採用</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Take theirs</source>
        <translation>相手側を採用</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Take both</source>
        <translation>両方を採用</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Jump →</source>
        <translation>移動 →</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>▼ Conflict %1/%2  —  ours: %3   theirs: %4</source>
        <translation>▼ 競合 %1/%2  —  自分側: %3   相手側: %4</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>incoming</source>
        <translation>取り込み側</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Merge helper — no editor attached.</source>
        <translation>マージヘルパー — エディターが関連付けられていません。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>(unsaved buffer)</source>
        <translation>(未保存のバッファー)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✓ %1 — no remaining conflicts</source>
        <translation>✓ %1 — 残っている競合はありません</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Resolve conflicts in %1 — %2 remaining</source>
        <translation>%1 の競合を解決 — 残り %2 件</translation>
    </message>
</context>
<context>
    <name>MermaidImport</name>
    <message>
        <location filename="../src/diagram/mermaid_import.cpp" line="+168"/>
        <source>Supported: Mermaid flowcharts, i.e. text that starts with &quot;flowchart&quot; or &quot;graph&quot; (TD, TB, BT, LR or RL).</source>
        <translation>対応形式: Mermaid のフローチャート、つまり &quot;flowchart&quot; または &quot;graph&quot; (TD、TB、BT、LR、RL) で始まるテキストです。</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>there is no Mermaid text to import</source>
        <translation>インポートする Mermaid テキストがありません</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Mermaid &quot;%1&quot; diagrams cannot be imported. %2</source>
        <extracomment>%1 = a Mermaid diagram type (sequenceDiagram, ...), %2 = the &quot;Supported: ...&quot; sentence.</extracomment>
        <translation>Mermaid の &quot;%1&quot; ダイアグラムはインポートできません。%2</translation>
    </message>
    <message>
        <location line="+148"/>
        <source>the Mermaid flowchart has no nodes or edges to import</source>
        <translation>Mermaid フローチャートにインポートするノードやエッジがありません</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>found no Mermaid flowchart nodes or edges to import. %1</source>
        <extracomment>%1 = the &quot;Supported: ...&quot; sentence.</extracomment>
        <translation>インポートできる Mermaid フローチャートのノードやエッジが見つかりませんでした。%1</translation>
    </message>
</context>
<context>
    <name>NotebookRender</name>
    <message>
        <location filename="../src/notebook_render.cpp" line="+185"/>
        <source>invalid notebook JSON: %1</source>
        <translation>無効なノートブック JSON: %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>invalid notebook JSON: top level is not an object</source>
        <translation>無効なノートブック JSON: 最上位がオブジェクトではありません</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>unsupported nbformat %1 (only nbformat 4 is supported)</source>
        <translation>サポートされていない nbformat %1 (nbformat 4 のみサポート)</translation>
    </message>
    <message>
        <location line="+83"/>
        <source>(empty notebook)</source>
        <translation>(空のノートブック)</translation>
    </message>
</context>
<context>
    <name>NotepatraFontPack::Installer</name>
    <message>
        <location filename="../src/fontpack.cpp" line="+229"/>
        <source>blocked by cloud-free policy — copy the font file into %1 manually</source>
        <translation>クラウド不使用ポリシーによりブロックされました — フォントファイルを手動で %1 にコピーしてください</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>cancelled</source>
        <translation>キャンセルされました</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>payload too small (%1 bytes) — upstream may have returned an error page</source>
        <translation>ペイロードが小さすぎます (%1 バイト) — 配布元がエラーページを返した可能性があります</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>SHA-256 mismatch — expected %1, got %2</source>
        <translation>SHA-256 が一致しません — 期待値 %1、実際の値 %2</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>could not write %1: %2</source>
        <translation>%1 に書き込めませんでした: %2</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Qt rejected the font file (corrupt or unsupported format)</source>
        <translation>Qt がフォントファイルを拒否しました (破損しているか、サポートされていない形式です)</translation>
    </message>
</context>
<context>
    <name>NotepatraPlugins</name>
    <message>
        <location filename="../src/plugin_loader.cpp" line="+45"/>
        <source>Renders Vega-Lite charts (bar / line / scatter / area / composite) inline in the chat transcript. Powered by QtWebEngine + vega-embed — Linux &amp; Windows Full builds only (macOS Full is DuckDB-only, no inline Vega rendering).</source>
        <translation>Vega-Lite グラフ (棒 / 折れ線 / 散布図 / 面 / 複合) をチャットの履歴内にインラインで描画します。QtWebEngine + vega-embed を使用 — Linux と Windows の Full ビルドのみ (macOS の Full は DuckDB のみで、インラインの Vega 描画はありません)。</translation>
    </message>
</context>
<context>
    <name>NpTextField</name>
    <message>
        <location filename="../src/text_field.cpp" line="+165"/>
        <source>The result does not fit in this field.</source>
        <translation>結果がこのフィールドに収まりません。</translation>
    </message>
</context>
<context>
    <name>NppStatusBar</name>
    <message>
        <location filename="../src/statusbar.cpp" line="+45"/>
        <source>length : %1   lines : %2   words : %3</source>
        <extracomment>Status bar: %1 = document length in characters, %2 = line count, %3 = word count.</extracomment>
        <translation>長さ : %1   行数 : %2   単語数 : %3</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>length : %1   lines : %2</source>
        <extracomment>Status bar: %1 = document length in characters, %2 = line count.</extracomment>
        <translation>長さ : %1   行数 : %2</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="-3129"/>
        <location filename="../src/statusbar.cpp" line="+10"/>
        <source>Windows (CR LF)</source>
        <translation>Windows 形式 (CR LF)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location filename="../src/statusbar.cpp" line="+1"/>
        <source>Unix (LF)</source>
        <translation>Unix 形式 (LF)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location filename="../src/statusbar.cpp" line="+1"/>
        <source>Macintosh (CR)</source>
        <translation>Macintosh 形式 (CR)</translation>
    </message>
    <message>
        <location filename="../src/statusbar.cpp" line="+1"/>
        <source>Plain Text</source>
        <translation>プレーンテキスト</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Normal text</source>
        <comment>status bar: language of a new tab</comment>
        <translation>標準テキスト</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+101"/>
        <source>Click to change language</source>
        <translation>クリックして言語を変更</translation>
    </message>
    <message>
        <location line="-82"/>
        <source>Modified (unsaved) lines · saved-this-session lines</source>
        <translation>変更済み (未保存) の行 · このセッションで保存済みの行</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Phonetic typing is on. Click to change the language or turn it off</source>
        <translation>音訳入力がオンです。クリックすると言語を変更したりオフにしたりできます</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Click to change line endings</source>
        <translation>クリックして改行コードを変更</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Click to change encoding</source>
        <translation>クリックしてエンコードを変更</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+124"/>
        <source>INS</source>
        <comment>status bar: insert mode</comment>
        <translation>挿入</translation>
    </message>
    <message>
        <location line="-67"/>
        <source>Ln : %1   Col : %2   Pos : %3</source>
        <extracomment>Status bar: cursor line, column and character position.</extracomment>
        <translation>行 : %1   列 : %2   位置 : %3</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>%1   |   Sel : %2 | %3</source>
        <extracomment>Status bar: %1 = cursor position text, %2 = selected characters, %3 = selected lines.</extracomment>
        <translation>%1   |   選択 : %2 | %3</translation>
    </message>
    <message>
        <location line="+35"/>
        <source>%1 modified  ·  %2 saved</source>
        <extracomment>Status bar: lines modified and not saved, lines saved this session.</extracomment>
        <translation>%1 行変更  ·  %2 行保存済み</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>OVR</source>
        <comment>status bar: overwrite mode</comment>
        <translation>上書き</translation>
    </message>
</context>
<context>
    <name>OllamaClient</name>
    <message>
        <location filename="../src/ollama.cpp" line="+50"/>
        <source>Cloud-free build refused %1 — only localhost / private-network LLM endpoints are allowed in this flavor (notepatra-local-ai).</source>
        <translation>クラウド不使用ビルドのため %1 を拒否しました — このビルド (notepatra-local-ai) では、localhost / プライベートネットワークの LLM エンドポイントのみ使用できます。</translation>
    </message>
    <message>
        <location line="+163"/>
        <source>Authentication failed (HTTP %1) — your API key is invalid, expired, or lacks access to this model. Open the AI panel ⚙ and paste a valid key.</source>
        <translation>認証に失敗しました (HTTP %1) — APIキーが無効か、期限切れか、このモデルへのアクセス権がありません。AIパネルの ⚙ を開いて有効なキーを貼り付けてください。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Payment required (HTTP 402) — your account is out of credits. Top up at your provider, or pick a free model.</source>
        <translation>支払いが必要です (HTTP 402) — アカウントのクレジットが不足しています。プロバイダーでチャージするか、無料のモデルを選んでください。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Not found (HTTP 404) — check the model name and backend URL in the AI panel.</source>
        <translation>見つかりません (HTTP 404) — AIパネルでモデル名とバックエンドの URL を確認してください。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Rate limited (HTTP 429) — too many requests; wait a moment and try again.</source>
        <translation>レート制限 (HTTP 429) — リクエストが多すぎます。しばらく待ってからもう一度お試しください。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Provider server error (HTTP %1) — the AI service failed; try again shortly.</source>
        <translation>プロバイダーのサーバーエラー (HTTP %1) — AI サービスで障害が発生しました。しばらくしてからもう一度お試しください。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Request failed (HTTP %1).</source>
        <translation>リクエストに失敗しました (HTTP %1)。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Request failed.</source>
        <translation>リクエストに失敗しました。</translation>
    </message>
    <message>
        <location line="+95"/>
        <source>Failed to re-send OpenAI-compat request</source>
        <translation>OpenAI 互換リクエストを再送信できませんでした</translation>
    </message>
    <message>
        <location line="+69"/>
        <source>The window is your Context limit of %1 tokens.</source>
        <translation>ウィンドウは、設定したコンテキスト上限の %1 トークンです。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The window is the app&apos;s default of %1 tokens for local models.</source>
        <translation>ウィンドウは、ローカルモデル用のアプリ既定値の %1 トークンです。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The window is the model&apos;s own, %1 tokens.</source>
        <translation>ウィンドウは、モデル自体の %1 トークンです。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Raise the Context limit in AI Settings: the model is trained on %1 tokens.</source>
        <translation>AI 設定でコンテキスト上限を引き上げてください: このモデルは %1 トークンで学習されています。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Pick a model with a larger context window.</source>
        <translation>コンテキストウィンドウの大きいモデルを選択してください。</translation>
    </message>
    <message>
        <location line="+91"/>
        <source>Switch to Chat mode (not Coding or Data), which sends no tool definitions.</source>
        <translation>チャットモード (コーディングやデータではなく) に切り替えてください。チャットモードではツール定義を送信しません。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Send less with your message: a shorter question, or a smaller selection or file.</source>
        <translation>メッセージと一緒に送る量を減らしてください: 質問を短くするか、選択範囲やファイルを小さくします。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Press Refresh next to the model list to start again from the plain estimate: it was multiplied by %1 after the server counted an earlier request higher.</source>
        <translation>モデル一覧の横にある更新ボタンを押すと、通常の見積もりからやり直せます: サーバーが以前のリクエストを見積もりより多くカウントしたため、見積もりが %1 倍になっています。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>This turn was stopped before its next request: the server counts this model&apos;s prompts higher than estimated, and now the system prompt, the tool definitions, your message and this turn&apos;s steps, shortened as far as they go, need about %1 tokens, more than the window leaves after room for the reply.</source>
        <translation>このターンは次のリクエストの前に停止されました: サーバーはこのモデルのプロンプトを見積もりより多くカウントします。現在、システムプロンプト、ツール定義、メッセージ、このターンのステップは、できる限り短縮しても約 %1 トークン必要で、応答用の領域を確保した後のウィンドウの残りを超えています。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>This turn was stopped before its next request: the server counts this model&apos;s prompts higher than estimated, and now the system prompt, your message and this turn&apos;s steps, shortened as far as they go, need about %1 tokens, more than the window leaves after room for the reply.</source>
        <translation>このターンは次のリクエストの前に停止されました: サーバーはこのモデルのプロンプトを見積もりより多くカウントします。現在、システムプロンプト、メッセージ、このターンのステップは、できる限り短縮しても約 %1 トークン必要で、応答用の領域を確保した後のウィンドウの残りを超えています。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>This request was not sent: the system prompt, the tool definitions and your message need about %1 tokens, more than the window leaves after room for the reply.</source>
        <translation>このリクエストは送信されませんでした: システムプロンプト、ツール定義、メッセージに約 %1 トークン必要で、応答用の領域を確保した後のウィンドウの残りを超えています。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>This request was not sent: the system prompt and your message need about %1 tokens, more than the window leaves after room for the reply.</source>
        <translation>このリクエストは送信されませんでした: システムプロンプトとメッセージに約 %1 トークン必要で、応答用の領域を確保した後のウィンドウの残りを超えています。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>To fix it, do one of these:</source>
        <translation>解決するには、次のいずれかを行ってください:</translation>
    </message>
    <message>
        <location line="+46"/>
        <location line="+214"/>
        <location line="+346"/>
        <source>Network manager unavailable</source>
        <translation>ネットワークマネージャーを使用できません</translation>
    </message>
    <message>
        <location line="-548"/>
        <location line="+322"/>
        <location line="+67"/>
        <location line="+107"/>
        <location line="+157"/>
        <location line="+34"/>
        <source>Invalid backend URL: %1</source>
        <translation>無効なバックエンド URL: %1</translation>
    </message>
    <message>
        <location line="-683"/>
        <source>Cloud-free build refused %1 — pick a local backend (Ollama / llama.cpp).</source>
        <translation>クラウド不使用ビルドのため %1 を拒否しました — ローカルのバックエンド (Ollama / llama.cpp) を選んでください。</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Failed to start network request</source>
        <translation>ネットワークリクエストを開始できませんでした</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Ollama not running. Start it: ollama serve</source>
        <translation>Ollama が実行されていません。起動してください: ollama serve</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>llama-server not running on %1. Start it: llama-server -m &lt;model.gguf&gt; --port 8080</source>
        <translation>%1 で llama-server が実行されていません。起動してください: llama-server -m &lt;model.gguf&gt; --port 8080</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+1467"/>
        <source>No local-AI server reachable at %1</source>
        <translation>%1 で到達可能なローカル AI サーバーがありません</translation>
    </message>
    <message>
        <location line="-1456"/>
        <source>Backend returned malformed JSON: %1</source>
        <translation>バックエンドが不正な形式の JSON を返しました: %1</translation>
    </message>
    <message>
        <location line="+281"/>
        <source>Failed to start chat request</source>
        <translation>チャットリクエストを開始できませんでした</translation>
    </message>
    <message>
        <location line="+67"/>
        <source>Failed to start generate request</source>
        <translation>生成リクエストを開始できませんでした</translation>
    </message>
    <message>
        <location line="+113"/>
        <source>Failed to start OpenAI-compat request</source>
        <translation>OpenAI 互換リクエストを開始できませんでした</translation>
    </message>
    <message>
        <location line="+151"/>
        <source>Failed to start tool-result continuation</source>
        <translation>ツール結果の続行を開始できませんでした</translation>
    </message>
    <message>
        <location line="+38"/>
        <source>Failed to start OpenAI-compat continuation</source>
        <translation>OpenAI 互換の続行を開始できませんでした</translation>
    </message>
    <message>
        <location line="+85"/>
        <source>The server sent a single line of more than %1 MB without ending it; the reply was stopped.</source>
        <translation>サーバーが %1 MB を超える 1 行を終端なしで送信したため、応答を停止しました。</translation>
    </message>
    <message>
        <location line="+449"/>
        <source>The server reported an error: %1</source>
        <translation>サーバーがエラーを報告しました: %1</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>The connection to the AI server was lost before its reply ended (%1), after the model asked for a tool. The turn ended; ask again to go on.</source>
        <translation>モデルがツールを要求した後、応答が終わる前に AI サーバーとの接続が切れました (%1)。ターンは終了しました。続けるにはもう一度質問してください。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>The AI server ended its reply without sending anything.</source>
        <translation>AI サーバーが何も送信せずに応答を終了しました。</translation>
    </message>
    <message>
        <location line="+113"/>
        <source>The server&apos;s reply was not an Ollama stream (HTTP %1).</source>
        <extracomment>%1 = HTTP status code</extracomment>
        <translation>サーバーの応答は Ollama のストリームではありませんでした (HTTP %1)。</translation>
    </message>
    <message>
        <location line="+102"/>
        <source>Connection failed</source>
        <translation>接続に失敗しました</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Ollama not running. Start it with: ollama serve</source>
        <translation>Ollama が実行されていません。次のコマンドで起動してください: ollama serve</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>llama-server not running. Start it: llama-server -m &lt;model.gguf&gt; --port 8080</source>
        <translation>llama-server が実行されていません。起動してください: llama-server -m &lt;model.gguf&gt; --port 8080</translation>
    </message>
</context>
<context>
    <name>OllamaStatus</name>
    <message>
        <location filename="../src/ollamastatus.h" line="+33"/>
        <source>Checking Ollama...</source>
        <translation>Ollama を確認しています...</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Model:</source>
        <translation>モデル:</translation>
    </message>
    <message numerus="yes">
        <location line="+36"/>
        <source>Ollama running (%n model(s))</source>
        <translation>
            <numerusform>Ollama 実行中 (%n 個のモデル)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Ollama not running</source>
        <translation>Ollama が実行されていません</translation>
    </message>
</context>
<context>
    <name>PasswordGen</name>
    <message>
        <location filename="../src/passwordgen_core.cpp" line="+199"/>
        <source>Quantum-safe</source>
        <translation>耐量子</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Very weak</source>
        <translation>非常に弱い</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Weak</source>
        <translation>弱い</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Fair</source>
        <translation>普通</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Strong</source>
        <translation>強い</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Excellent</source>
        <translation>非常に強い</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Use at least %1 words.</source>
        <translation>%1 語以上を使用してください。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Use at most %1 words.</source>
        <translation>%1 語以下にしてください。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The built-in wordlist is unavailable.</source>
        <translation>組み込みの単語リストを使用できません。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Length must be at least %1.</source>
        <translation>長さは %1 以上にしてください。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Length must be at most %1.</source>
        <translation>長さは %1 以下にしてください。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Pick at least one character set.</source>
        <translation>文字セットを少なくとも 1 つ選んでください。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The selected character set has only one character.</source>
        <translation>選択した文字セットには 1 文字しかありません。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Length must be at least %1 — one character for each of the %1 sets in use (your custom characters count as one).</source>
        <translation>長さは %1 以上にしてください — 使用中の %1 個のセットそれぞれから 1 文字ずつ必要です (カスタム文字は 1 つのセットとして数えます)。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Length %1 is too short to reliably include one character from each of the %2 selected sets — raise the length or untick &quot;At least one from each set&quot;.</source>
        <translation>長さ %1 では、選択した %2 個のセットそれぞれから確実に 1 文字ずつ含めるには短すぎます — 長さを増やすか、[各セットから少なくとも 1 文字] のチェックを外してください。</translation>
    </message>
</context>
<context>
    <name>PasswordGenPanel</name>
    <message>
        <location filename="../src/passwordgen.cpp" line="+190"/>
        <source>Press Generate.</source>
        <translation>[生成] を押してください。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>The generated value or values, one per line.

Read-only. Values never wrap: a wrapped password is ambiguous about whether the break is a character, so a long one scrolls sideways instead.</source>
        <translation>生成された値 (1 行に 1 つ)。

読み取り専用です。値は折り返されません: パスワードが折り返されると、改行が文字なのかどうか判別できなくなるため、長い値は横にスクロールします。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Copy</source>
        <translation>コピー</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copy to the clipboard. It is cleared again after 30 seconds unless you copy something else first.</source>
        <translation>クリップボードにコピーします。先に別のものをコピーしない限り、30 秒後に再び消去されます。</translation>
    </message>
    <message>
        <source>How many bits of entropy these settings produce — the base-2 logarithm of the number of distinct values they can generate.

This is a count, not a score. It does not look at the password on screen and guess how complicated it seems; it measures the size of the space it was drawn from.

Bands: under 40 very weak · 40-59 weak · 60-79 fair · 80-111 strong · 112+ excellent.</source>
        <translation type="vanished">この設定で得られるエントロピーのビット数 — 生成できる異なる値の数の、2 を底とする対数です。

これは数であり、評価点ではありません。画面上のパスワードを見て複雑さを推測するのではなく、値を選び出した空間の大きさを測ります。

目安: 40 未満 非常に弱い · 40-59 弱い · 60-79 普通 · 80-111 強い · 112 以上 非常に強い。</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>Generate this many independent passwords at once.</source>
        <translation>独立したパスワードをこの数だけ一度に生成します。</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>How many:</source>
        <translation>生成数:</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Generate</source>
        <translation>生成</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Generate a fresh value with the current settings.

Changing any setting also regenerates automatically, so what is on screen always matches the bits figure above.</source>
        <translation>現在の設定で新しい値を生成します。

設定を変更したときも自動的に再生成されるため、画面上の値は常に上のビット数と一致します。</translation>
    </message>
    <message>
        <source>Insert into editor</source>
        <translation type="vanished">エディターに挿入</translation>
    </message>
    <message>
        <source>Insert at the caret of the editor tab you were last in.

Once it is in an editor buffer it is no longer covered by this panel&apos;s guarantees — an unsaved buffer is written to the session file, and its contents reach the AI context.</source>
        <translation type="vanished">最後に使っていたエディタータブのカーソル位置に挿入します。

エディターのバッファーに入ると、このパネルの保証の対象外になります — 未保存のバッファーはセッションファイルに書き込まれ、その内容は AI のコンテキストにも含まれます。</translation>
    </message>
    <message>
        <source>Open in new tab</source>
        <translation type="vanished">新しいタブで開く</translation>
    </message>
    <message>
        <source>Open the whole batch as a new untitled editor tab.

Once it is in an editor buffer it is no longer covered by this panel&apos;s guarantees — an unsaved buffer is written to the session file, and its contents reach the AI context.</source>
        <translation type="vanished">生成した一式を新しい無題のエディタータブとして開きます。

エディターのバッファーに入ると、このパネルの保証の対象外になります — 未保存のバッファーはセッションファイルに書き込まれ、その内容は AI のコンテキストにも含まれます。</translation>
    </message>
    <message>
        <location line="-83"/>
        <source>How many bits of entropy these settings produce — the base-2 logarithm of the number of distinct values they can generate.

This is a count, not a score. It does not look at the password on screen and guess how complicated it seems; it measures the size of the space it was drawn from.

Bands: under 40 very weak · 40-59 weak · 60-79 fair · 80-111 strong · 112-255 excellent · 256+ quantum-safe.</source>
        <translation>この設定で得られるエントロピーのビット数 — 生成できる異なる値の数の、2 を底とする対数です。

これは数であり、評価点ではありません。画面上のパスワードを見て複雑さを推測するのではなく、値を選び出した空間の大きさを測ります。

目安: 40 未満 非常に弱い · 40-59 弱い · 60-79 普通 · 80-111 強い · 112-255 非常に強い · 256 以上 耐量子。</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>A quantum computer doesn&apos;t make a random password easy to guess. The best known attack (Grover&apos;s search) halves its strength in bits: 256 bits keeps 128, as much as a 128-bit key has today.

It matters most for a password whose hash could be stolen and attacked offline. 256 bits or more is marked Quantum-safe.</source>
        <translation>量子コンピューターがあっても、ランダムなパスワードが推測しやすくなるわけではありません。既知の最善の攻撃 (Grover の探索アルゴリズム) は強度のビット数を半分にします: 256 ビットなら 128 ビットが残り、これは現在の 128 ビット鍵と同じ強さです。

特に重要なのは、ハッシュが盗まれてオフラインで攻撃される可能性があるパスワードです。256 ビット以上は「耐量子」と表示されます。</translation>
    </message>
    <message>
        <location line="+71"/>
        <location line="+817"/>
        <source>Insert into a new tab</source>
        <translation>新しいタブに挿入</translation>
    </message>
    <message>
        <location line="-816"/>
        <source>Opens the value (the whole batch) as a new untitled editor tab. It never goes into a file you have open.

Once it is in an editor buffer it is no longer covered by this panel&apos;s guarantees — an unsaved buffer is written to the session file, and its contents reach the AI context.</source>
        <translation>値 (生成した一式) を新しい無題のエディタータブとして開きます。開いているファイルに入ることはありません。

エディターのバッファーに入ると、このパネルの保証の対象外になります — 未保存のバッファーはセッションファイルに書き込まれ、その内容は AI のコンテキストにも含まれます。</translation>
    </message>
    <message>
        <location line="+71"/>
        <source>Password</source>
        <translation>パスワード</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Draw single characters from the sets you tick.
Highest entropy per character; hardest to type by hand.

Alt+1</source>
        <translation>チェックしたセットから 1 文字ずつ選びます。
1 文字あたりのエントロピーが最も高い反面、手入力は最も困難です。

Alt+1</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+186"/>
        <location line="+489"/>
        <source>Passphrase</source>
        <translation>パスフレーズ</translation>
    </message>
    <message>
        <location line="-674"/>
        <source>Join whole words from a built-in word list.
Lower entropy per character but far easier to type, read aloud and remember.

Alt+2</source>
        <translation>組み込みの単語リストから単語をつなげます。
1 文字あたりのエントロピーは低いものの、入力、読み上げ、記憶がはるかに簡単です。

Alt+2</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+633"/>
        <source>SSH key</source>
        <translation>SSHキー</translation>
    </message>
    <message>
        <location line="-632"/>
        <source>Generate an OpenSSH key pair to put in authorized_keys.
Nothing reaches the disk until you choose Save.

Alt+3</source>
        <translation>authorized_keys に登録する OpenSSH の鍵ペアを生成します。
[保存] を選ぶまで、何もディスクに書き込まれません。

Alt+3</translation>
    </message>
    <message>
        <location line="+80"/>
        <source>Characters</source>
        <translation>文字</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Settings for the random-characters mode: how long the password is, and which characters it may be built from.</source>
        <translation>ランダムな文字モードの設定: パスワードの長さと、使用できる文字。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Length</source>
        <translation>長さ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>How many characters to generate, from %1 to %2.

Length buys entropy faster than adding character sets does: one extra character is worth about 6.5 bits at the default alphabet.</source>
        <translation>生成する文字数 (%1 ～ %2)。

文字セットを増やすより、長さを増やすほうが速くエントロピーが増えます: 既定の文字セットでは 1 文字増えるごとに約 6.5 ビット増えます。</translation>
    </message>
    <message>
        <location line="+21"/>
        <location line="+91"/>
        <source>Quantum-safe</source>
        <translation>耐量子</translation>
    </message>
    <message>
        <location line="-89"/>
        <source>Sets the shortest length that reaches 256 bits with the character sets chosen: 128 bits are left even against a quantum computer.</source>
        <translation>選択した文字セットで 256 ビットに達する最短の長さに設定します: 量子コンピューターに対しても 128 ビットが残ります。</translation>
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
        <translation>記号</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Include the 26 lowercase letters a-z.</source>
        <translation>小文字 a-z の 26 文字を含めます。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Include the 26 uppercase letters A-Z.</source>
        <translation>大文字 A-Z の 26 文字を含めます。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Include the 10 digits 0-9.</source>
        <translation>数字 0-9 の 10 文字を含めます。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>%1

Quotes, backslash, backtick and pipe are left out so a password survives being pasted into a shell command, a YAML file or a connection string.</source>
        <translation>%1

シェルコマンド、YAML ファイル、接続文字列に貼り付けてもパスワードが壊れないよう、引用符、バックスラッシュ、バッククォート、パイプは除外しています。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Also:</source>
        <translation>追加:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Extra characters to draw from, beyond the sets above.</source>
        <translation>上のセット以外に使用する追加の文字。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>extra characters</source>
        <translation>追加の文字</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Any additional characters to draw from. Whitespace, control and invisible formatting characters are ignored, as is anything outside the Basic Multilingual Plane.</source>
        <translation>使用する追加の文字。空白、制御文字、不可視の書式文字は無視されます。基本多言語面 (BMP) 外の文字も同様です。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Exclude look-alikes (0 O 1 l I)</source>
        <translation>紛らわしい文字を除外 (0 O 1 l I)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Leave out the five glyphs that get misread off a screen or a printout: zero, capital O, one, lowercase L and capital i.

Costs a little entropy — the alphabet shrinks — but worth it for anything you will read aloud or type from paper.</source>
        <translation>画面や印刷物で読み間違えやすい 5 つの文字 (ゼロ、大文字の O、1、小文字の L、大文字の i) を除外します。

文字セットが小さくなるのでエントロピーは少し下がりますが、読み上げたり紙から入力したりする値には有効です。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>At least one from each set</source>
        <translation>各セットから少なくとも 1 文字</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Guarantees every selected set appears. This narrows the set of possible passwords, so the entropy shown above drops slightly when it is on — that is correct, not a display bug.</source>
        <translation>選択したすべてのセットの文字が必ず含まれるようにします。生成し得るパスワードの範囲が狭まるため、オンにすると上に表示されるエントロピーがわずかに下がります — これは正しい動作で、表示の不具合ではありません。</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Settings for the passphrase mode: how many words to join, and how to join them.</source>
        <translation>パスフレーズモードの設定: つなげる単語の数と、つなぎ方。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Words</source>
        <translation>単語数</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>How many words to join, from %1 to %2.

Each word is worth exactly %3 bits, so the total is simply words × %3.</source>
        <translation>つなげる単語の数 (%1 ～ %2)。

1 語あたりちょうど %3 ビットなので、合計は単純に 単語数 × %3 です。</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Sets the fewest words that reach 256 bits: 128 bits are left even against a quantum computer.</source>
        <translation>256 ビットに達する最少の単語数に設定します: 量子コンピューターに対しても 128 ビットが残ります。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Separator</source>
        <translation>区切り文字</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>What to put between the words.

The separator adds no entropy — it is fixed, not chosen at random — but it makes the phrase far easier to read and to type correctly.</source>
        <translation>単語の間に入れる文字。

区切り文字は固定でランダムに選ばれないため、エントロピーは増えません — ただし、フレーズがずっと読みやすく、正確に入力しやすくなります。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>hyphen  -</source>
        <translation>ハイフン  -</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>period  .</source>
        <translation>ピリオド  .</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>underscore  _</source>
        <translation>アンダースコア  _</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>space</source>
        <translation>スペース</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>none</source>
        <translation>なし</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Capitalise each word</source>
        <translation>各単語の先頭を大文字にする</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Upper-case the first letter of every word.

Adds no entropy — the change is applied to every word, so it is not a random choice — but some sites demand a capital letter.</source>
        <translation>すべての単語の最初の文字を大文字にします。

すべての単語に適用されるためランダムな選択ではなく、エントロピーは増えません — ただし、大文字を必須とするサイトもあります。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Append two digits</source>
        <translation>2 桁の数字を追加</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Add a random two-digit group on the end.

Worth log2(100) ≈ 6.6 bits, and satisfies the sites that insist on a digit.</source>
        <translation>末尾にランダムな 2 桁の数字を追加します。

log2(100) ≈ 6.6 ビットに相当し、数字を必須とするサイトの要件も満たせます。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>%1 words in the built-in list — %2 bits per word. The list ships with Notepatra; no dictionary file is read at runtime.</source>
        <translation>組み込みリストの単語数は %1 語 — 1 語あたり %2 ビット。リストは Notepatra に同梱されており、実行時に辞書ファイルを読み込むことはありません。</translation>
    </message>
    <message>
        <location line="+35"/>
        <source>Even %1 words can&apos;t reach 256 bits with these settings.</source>
        <translation>この設定では、%1 語でも 256 ビットに達しません。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>These character sets can&apos;t reach 256 bits within %1 characters. Add another set.</source>
        <translation>この文字セットでは、%1 文字以内で 256 ビットに達しません。別のセットを追加してください。</translation>
    </message>
    <message>
        <location line="+50"/>
        <source>%1 bits · %2</source>
        <translation>%1 ビット · %2</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>%1 bits against a quantum computer</source>
        <translation>量子コンピューターに対しては %1 ビット</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Drawing from %1 characters. This panel writes nothing to disk; a copied password is taken back off the clipboard after %2 seconds, though a clipboard-history tool may still keep its own copy.</source>
        <translation>%1 文字から選んでいます。このパネルはディスクに何も書き込みません。コピーしたパスワードは %2 秒後にクリップボードから消去されますが、クリップボード履歴ツールが独自にコピーを保持する場合があります。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>This panel writes nothing to disk; a copied passphrase is taken back off the clipboard after %1 seconds, though a clipboard-history tool may still keep its own copy.</source>
        <translation>このパネルはディスクに何も書き込みません。コピーしたパスフレーズは %1 秒後にクリップボードから消去されますが、クリップボード履歴ツールが独自にコピーを保持する場合があります。</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>Could not generate with these settings.</source>
        <translation>この設定では生成できませんでした。</translation>
    </message>
    <message>
        <location line="+176"/>
        <source>Copied — clipboard clears in %1 seconds.</source>
        <translation>コピーしました — クリップボードは %1 秒後に消去されます。</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Ed25519 — recommended</source>
        <translation>Ed25519 — 推奨</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>256-bit key, ~128-bit security</source>
        <translation>256 ビットの鍵、約 128 ビットの安全性</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The default for new keys. Small (one short line in authorized_keys), fast to sign with, and constant-time by construction. Supported by OpenSSH 6.5 and newer, which is everything shipped since 2014.</source>
        <translation>新しい鍵の既定です。小さく (authorized_keys では短い 1 行)、署名が高速で、構造上定数時間で動作します。OpenSSH 6.5 以降、つまり 2014 年以降に出荷されたすべてのバージョンでサポートされています。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>ECDSA P-256</source>
        <translation>ECDSA P-256 曲線</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+11"/>
        <source>~128-bit security</source>
        <translation>約 128 ビットの安全性</translation>
    </message>
    <message>
        <location line="-10"/>
        <source>Pick this only when a policy names a NIST curve — a FIPS-constrained environment, or a smartcard that offers nothing else. Ed25519 is the better key everywhere else.</source>
        <translation>ポリシーで NIST 曲線が指定されている場合 (FIPS の制約がある環境や、ほかに選択肢のないスマートカード) にのみ選んでください。それ以外では Ed25519 のほうが優れた鍵です。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>ECDSA P-384</source>
        <translation>ECDSA P-384 曲線</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>~192-bit security</source>
        <translation>約 192 ビットの安全性</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The larger NIST curve, for the same FIPS-constrained case as P-256 when a policy asks for more than 128-bit strength.</source>
        <translation>より大きな NIST 曲線です。P-256 と同じく FIPS の制約がある場合で、ポリシーが 128 ビットを超える強度を求めるときに使います。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>RSA 3072</source>
        <translation>RSA 3072 ビット</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Use RSA only for an old server or a hardware token that cannot do Ed25519. 3072 bits is the size that matches Ed25519&apos;s strength. Generating it takes a moment.</source>
        <translation>RSA は、Ed25519 を扱えない古いサーバーやハードウェアトークンの場合にのみ使ってください。3072 ビットは Ed25519 の強度に相当するサイズです。生成には少し時間がかかります。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>RSA 4096</source>
        <translation>RSA 4096 ビット</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>~140-bit security</source>
        <translation>約 140 ビットの安全性</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Larger RSA, for the same old-server case. The extra bits buy little over 3072 and cost noticeably more time to generate and to verify on every connection.</source>
        <translation>同じく古いサーバー向けの、より大きな RSA です。3072 と比べて追加のビットによる利点は小さく、生成にも接続ごとの検証にも目に見えて時間がかかります。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>RSA 2048 — legacy</source>
        <translation>RSA 2048 ビット — レガシー</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>~112-bit security</source>
        <translation>約 112 ビットの安全性</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The smallest RSA size still worth issuing, and only for hardware that refuses anything bigger. At about 112-bit strength it is weaker than the 128 bits of the other choices; do not pick it for a key you will keep.</source>
        <translation>今でも発行する価値のある最小の RSA サイズで、それより大きい鍵を受け付けないハードウェアの場合にのみ使います。強度は約 112 ビットで、ほかの選択肢の 128 ビットより弱いため、長く使う鍵には選ばないでください。</translation>
    </message>
    <message>
        <location line="+140"/>
        <source>Opens the PUBLIC key as a new untitled editor tab, never into a file you have open. The private key is never handed to an editor buffer.</source>
        <translation>公開鍵を新しい無題のエディタータブとして開きます。開いているファイルに入ることはありません。秘密鍵がエディターのバッファーに渡されることはありません。</translation>
    </message>
    <message>
        <source>The smallest RSA size still worth issuing, and only for hardware that refuses anything bigger. Below 112-bit strength; do not pick it for a key you will keep.</source>
        <translation type="vanished">今でも発行する価値のある最小の RSA サイズで、それより大きい鍵を受け付けないハードウェアの場合にのみ使います。強度は 112 ビット未満です。長く使う鍵には選ばないでください。</translation>
    </message>
    <message>
        <location line="-104"/>
        <source>Settings for a new OpenSSH key pair: which algorithm, what comment to label it with, and whether the private key is encrypted with a passphrase.</source>
        <translation>新しい OpenSSH 鍵ペアの設定: アルゴリズム、付けるコメント、秘密鍵をパスフレーズで暗号化するかどうか。</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Which signature algorithm the key uses. Hover an entry in the list for when to pick it.

Ed25519 unless something forces your hand.</source>
        <translation>鍵が使用する署名アルゴリズム。一覧の項目にカーソルを合わせると、どのような場合に選ぶべきかが表示されます。

特に理由がない限り Ed25519 を選んでください。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Key type</source>
        <translation>鍵の種類</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>optional — e.g. work-laptop</source>
        <translation>省略可能 — 例: work-laptop</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>A label stored in the public key, and in every authorized_keys file you paste it into.

ssh-keygen defaults this to user@host. This panel deliberately does not, so your username and machine name are not copied onto every server you use.</source>
        <translation>公開鍵と、それを貼り付けたすべての authorized_keys ファイルに保存されるラベルです。

ssh-keygen では既定で user@host になりますが、このパネルでは意図的にそうしていません。ユーザー名とマシン名が、使用するすべてのサーバーにコピーされないようにするためです。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Comment</source>
        <translation>コメント</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Encrypts the private key on disk (aes256-ctr with bcrypt-pbkdf, the same as ssh-keygen).

Without one, anyone who can read the file can log in as you.</source>
        <translation>ディスク上の秘密鍵を暗号化します (ssh-keygen と同じ aes256-ctr と bcrypt-pbkdf)。

パスフレーズがないと、ファイルを読める人は誰でもあなたとしてログインできます。</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Type the passphrase again. A key you cannot unlock is a key you have lost, so Generate stays off until these two match.</source>
        <translation>パスフレーズをもう一度入力してください。ロックを解除できない鍵は失った鍵と同じなので、2 つが一致するまで [生成] は無効のままです。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Confirm</source>
        <translation>確認</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Show</source>
        <translation>表示</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reveal both passphrase fields so you can check what you typed.</source>
        <translation>入力内容を確認できるよう、両方のパスフレーズ欄を表示します。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Leave empty for an unencrypted key — fine for automation, not for a laptop.</source>
        <translation>暗号化しない鍵にするには空欄のままにします — 自動化には問題ありませんが、ノートPCには向きません。</translation>
    </message>
    <message>
        <location line="+8"/>
        <location line="+201"/>
        <source>Generate key</source>
        <translation>鍵を生成</translation>
    </message>
    <message>
        <location line="-198"/>
        <source>Generate a fresh key pair with the settings above.

Unlike the password pages this never runs on its own: changing a setting clears the result instead, so a key you are still using cannot be replaced under you.</source>
        <translation>上の設定で新しい鍵ペアを生成します。

パスワードのページとは異なり、これが自動で実行されることはありません: 設定を変更すると結果が消去されるため、使用中の鍵が知らないうちに置き換わることはありません。</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Public key</source>
        <translation>公開鍵</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The authorized_keys line. This half is meant to be handed out — paste it into a server, a Git host or a colleague&apos;s message.</source>
        <translation>authorized_keys の行です。こちらは配布するためのもので、サーバー、Git ホスト、同僚へのメッセージに貼り付けます。</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Copy public key</source>
        <translation>公開鍵をコピー</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copy the authorized_keys line. This one is not taken back off the clipboard — a public key is meant to be pasted.</source>
        <translation>authorized_keys の行をコピーします。公開鍵は貼り付けるためのものなので、クリップボードから消去されることはありません。</translation>
    </message>
    <message>
        <source>Insert the PUBLIC key at the caret of the editor tab you were last in. The private key is never handed to an editor buffer.</source>
        <translation type="vanished">最後に使っていたエディタータブのカーソル位置に公開鍵を挿入します。秘密鍵がエディターのバッファーに渡されることはありません。</translation>
    </message>
    <message>
        <source>Open the PUBLIC key as a new untitled editor tab. The private key is never handed to an editor buffer.</source>
        <translation type="vanished">公開鍵を新しい無題のエディタータブとして開きます。秘密鍵がエディターのバッファーに渡されることはありません。</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Fingerprint</source>
        <translation>フィンガープリント</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The SHA256 fingerprint, in the same form ssh-keygen -l prints. Compare it against what the server shows to be sure you installed the key you meant to.</source>
        <translation>SHA256 フィンガープリントです (ssh-keygen -l が出力するのと同じ形式)。サーバーに表示される値と比較して、意図した鍵がインストールされたことを確認してください。</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Save private key…</source>
        <translation>秘密鍵を保存…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Write the private key and its .pub companion to disk. Nothing has reached the disk before this.

An existing file is never overwritten — pick another name instead.</source>
        <translation>秘密鍵とその .pub ファイルをディスクに書き込みます。これより前にディスクに書き込まれたものはありません。

既存のファイルが上書きされることはありません — 別の名前を選んでください。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Show private key</source>
        <translation>秘密鍵を表示</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reveal the private key text. It stays hidden by default so it cannot end up in a screenshot or a screen share by accident.</source>
        <translation>秘密鍵のテキストを表示します。スクリーンショットや画面共有に誤って写り込まないよう、既定では非表示になっています。</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Anyone who can read this can log in as you.</source>
        <translation>これを読める人は誰でもあなたとしてログインできます。</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>The private key, in OpenSSH format. Treat it the way you would treat a password.</source>
        <translation>OpenSSH 形式の秘密鍵です。パスワードと同じように扱ってください。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy private key</source>
        <translation>秘密鍵をコピー</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy the private key. It is taken back off the clipboard after %1 seconds unless you copy something else first.</source>
        <translation>秘密鍵をコピーします。先に別のものをコピーしない限り、%1 秒後にクリップボードから消去されます。</translation>
    </message>
    <message>
        <location line="+51"/>
        <source>Public key copied.</source>
        <translation>公開鍵をコピーしました。</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Private key copied — clipboard clears in %1 seconds.</source>
        <translation>秘密鍵をコピーしました — クリップボードは %1 秒後に消去されます。</translation>
    </message>
    <message>
        <location line="+31"/>
        <location line="+36"/>
        <source>Generating…</source>
        <translation>生成中…</translation>
    </message>
    <message>
        <location line="-24"/>
        <source>Generated in Rust from the OS random source (getrandom). Nothing is written to disk until you choose Save. An unencrypted private key is only as secret as the file it lives in.

%1: %2.</source>
        <translation>OS の乱数源 (getrandom) を使って Rust で生成しました。[保存] を選ぶまで、何もディスクに書き込まれません。暗号化されていない秘密鍵の安全性は、それを保存するファイルの安全性と同じです。

%1: %2。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>The passphrase and its confirmation do not match — Generate stays off until they do.</source>
        <translation>パスフレーズと確認用の入力が一致しません — 一致するまで [生成] は無効のままです。</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Key generation failed.</source>
        <translation>鍵の生成に失敗しました。</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Key ready. Nothing has been written to disk.</source>
        <translation>鍵の準備ができました。まだ何もディスクに書き込まれていません。</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+81"/>
        <source>Generate a key first.</source>
        <translation>先に鍵を生成してください。</translation>
    </message>
    <message>
        <location line="-75"/>
        <source>%1 already exists. Pick another name — a key file is never overwritten.</source>
        <translation>%1 はすでに存在します。別の名前を選んでください — 鍵ファイルが上書きされることはありません。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Could not create %1: %2</source>
        <translation>%1 を作成できませんでした: %2</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Could not restrict the permissions on %1, so nothing was written.</source>
        <translation>%1 のアクセス許可を制限できなかったため、何も書き込みませんでした。</translation>
    </message>
    <message>
        <location line="+7"/>
        <location line="+8"/>
        <source>Could not write %1: %2</source>
        <translation>%1 に書き込めませんでした: %2</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Wrote %1 but could not create %2: %3</source>
        <translation>%1 は書き込みましたが、%2 を作成できませんでした: %3</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Wrote %1 but could not write %2: %3</source>
        <translation>%1 は書き込みましたが、%2 に書き込めませんでした: %3</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Saved %1 and %2.</source>
        <translation>%1 と %2 を保存しました。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Check the file&apos;s permissions — OpenSSH refuses a private key other users can read.</source>
        <translation>ファイルのアクセス許可を確認してください — OpenSSH は、ほかのユーザーが読み取れる秘密鍵を拒否します。</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Save private key</source>
        <translation>秘密鍵の保存</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>All Files (*)</source>
        <translation>すべてのファイル (*)</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Clipboard cleared.</source>
        <translation>クリップボードを消去しました。</translation>
    </message>
</context>
<context>
    <name>PreferencesDialog</name>
    <message>
        <location filename="../src/preferences.cpp" line="+79"/>
        <source>Preferences</source>
        <translation>環境設定</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Language</source>
        <translation>言語</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Interface language:</source>
        <translation>インターフェイス言語:</translation>
    </message>
    <message>
        <location line="+36"/>
        <source>Numbers:</source>
        <extracomment>Preferences &gt; General &gt; Language: which digits numbers are shown with.</extracomment>
        <translation>数字:</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Devanagari (१२३)</source>
        <extracomment>Numbers option: Devanagari digits; keep the sample digits as they are.</extracomment>
        <translation>デーヴァナーガリー (१२३)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>English (123)</source>
        <extracomment>Numbers option: the digits 0-9; keep the sample digits as they are.</extracomment>
        <translation>英語 (123)</translation>
    </message>
    <message>
        <source>Takes effect the next time Notepatra starts.</source>
        <translation type="vanished">Notepatra の次回起動時に反映されます。</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Typing language:</source>
        <translation>音訳入力の言語:</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>%1 turns phonetic typing on and off.</source>
        <extracomment>Preferences &gt; General &gt; Language: %1 = the key that turns phonetic typing on and off.</extracomment>
        <translation>%1 で音訳入力のオン/オフを切り替えます。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Turn on typing automatically in text</source>
        <extracomment>Preferences &gt; General &gt; Language: phonetic typing turns itself on where you write text.</extracomment>
        <translation>テキストでは音訳入力を自動でオンにする</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>On in plain text and Markdown, the Find boxes, the AI prompt and Noter; off in code files and in number, path and password fields. %1 still turns it on or off where you are.</source>
        <extracomment>Tooltip of &quot;Turn on typing automatically in text&quot;; %1 = the key that turns typing on and off.</extracomment>
        <translation>プレーンテキストと Markdown、検索ボックス、AI プロンプト、Noter ではオン、コードファイルと数値・パス・パスワードの欄ではオフになります。%1 で今いる場所のオン/オフを切り替えられます。</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Toolbar</source>
        <translation>ツールバー</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Hide toolbar</source>
        <translation>ツールバーを非表示</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Tab Bar</source>
        <translation>タブバー</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Double-click to close tab</source>
        <translation>ダブルクリックでタブを閉じる</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show close button on each tab</source>
        <translation>各タブに閉じるボタンを表示</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Startup</source>
        <translation>起動</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show Welcome tab on startup (when no session files to restore)</source>
        <translation>起動時に [ようこそ] タブを表示 (復元するセッションファイルがない場合)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Accessibility</source>
        <translation>アクセシビリティ</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Screen-reader support:</source>
        <translation>スクリーンリーダー対応:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Automatic</source>
        <translation>自動</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Always on</source>
        <translation>常にオン</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Automatic gives a screen reader the full text of each editor while the system reports one running, and keeps very large files fast otherwise. Choose Always on if your assistive technology is not detected; typing in very large files is then slower.</source>
        <translation>自動では、システムがスクリーンリーダーの実行を報告している間は各エディターの全文をスクリーンリーダーに渡し、それ以外のときは非常に大きなファイルでも高速に保ちます。支援技術が検出されない場合は常にオンを選んでください。その場合、非常に大きなファイルでの入力は遅くなります。</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>General</source>
        <translation>全般</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Font</source>
        <translation>フォント</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Family:</source>
        <translation>ファミリー:</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Show all fonts</source>
        <translation>すべてのフォントを表示</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Size:</source>
        <translation>サイズ:</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Anti-aliased (smooth) font rendering</source>
        <translation>アンチエイリアス (スムーズ) フォント描画</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Caret</source>
        <translation>カーソル</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Width:</source>
        <translation>幅:</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Highlight current line</source>
        <translation>現在の行を強調表示</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Word wrap</source>
        <translation>折り返し</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Auto-indent</source>
        <translation>自動インデント</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Right-margin guide</source>
        <translation>右端のガイド</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show vertical line at column</source>
        <translation>縦線を表示する列</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Large files</source>
        <translation>大きなファイル</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Memory limit for opening a file:</source>
        <translation>ファイルを開くときのメモリ上限:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source> GB</source>
        <extracomment>unit after the memory-limit number (gigabytes); keep the leading space</extracomment>
        <translation> GB</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Default is 2 GB. Notepatra can still open files larger than this — it just asks you to confirm first, because the load needs that much free RAM. Raise the limit if your machine has the memory to spare.</source>
        <translation>既定は 2 GB です。Notepatra はこれより大きいファイルも開けますが、読み込みにそれだけの空き RAM が必要なため、先に確認を求めます。マシンのメモリに余裕がある場合は上限を引き上げてください。</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Editing</source>
        <translation>編集</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Fold margin style</source>
        <translation>折りたたみ余白のスタイル</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Boxed tree (default)</source>
        <extracomment>one of the fold-margin marker styles listed in this combo box</extracomment>
        <translation>四角のツリー (既定)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Circle tree</source>
        <translation>丸のツリー</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Plain</source>
        <translation>シンプル</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Boxed</source>
        <translation>四角</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Circle</source>
        <translation>丸</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>None (no folding)</source>
        <translation>なし (折りたたみなし)</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Display line numbers</source>
        <translation>行番号を表示</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Display bookmark margin</source>
        <translation>ブックマーク余白を表示</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Display indent guides</source>
        <translation>インデントガイドを表示</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Display document rulers (horizontal + vertical)</source>
        <translation>ドキュメントのルーラーを表示 (水平 + 垂直)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Show crosshair overlay (caret guide)</source>
        <translation>十字線のオーバーレイを表示 (カーソルガイド)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Margins</source>
        <translation>余白</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Tab settings</source>
        <translation>タブの設定</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Tab size (columns):</source>
        <translation>タブのサイズ (列数):</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Replace tabs with spaces</source>
        <translation>タブをスペースに置き換える</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Use tab character</source>
        <translation>タブ文字を使用</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Tab Settings</source>
        <translation>タブの設定</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Enable auto-completion</source>
        <translation>自動補完を有効にする</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Trigger after N characters:</source>
        <extracomment>N stands for the number chosen in the spin box next to this label</extracomment>
        <translation>N 文字入力後に表示:</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Auto-Completion</source>
        <translation>自動補完</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Default line ending for new documents</source>
        <translation>新しいドキュメントの既定の改行コード</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Windows (CR LF)</source>
        <translation>Windows 形式 (CR LF)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Unix (LF)</source>
        <translation>Unix 形式 (LF)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Macintosh (CR — classic Mac OS)</source>
        <translation>Macintosh 形式 (CR — 旧 Mac OS)</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>New Document</source>
        <translation>新しいドキュメント</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>AI Backend</source>
        <translation>AI バックエンド</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Ollama — ollama serve (default, auto-detect)</source>
        <translation>Ollama — ollama serve (既定、自動検出)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>llama.cpp — llama-server --port 8080 (loads GGUF directly)</source>
        <translation>llama.cpp — llama-server --port 8080 (GGUF を直接読み込み)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Custom OpenAI-compatible endpoint — set Base URL + key below</source>
        <translation>カスタムの OpenAI 互換エンドポイント — 下でベースURL とキーを設定</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Base URL:</source>
        <translation>ベースURL:</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Leave empty to use the default for the chosen backend</source>
        <translation>空欄にすると、選択したバックエンドの既定値を使用します</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>API Key:</source>
        <translation>APIキー:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Optional — only needed for OpenAI / OpenRouter / authed endpoints</source>
        <translation>省略可能 — OpenAI / OpenRouter / 認証が必要なエンドポイントでのみ必要</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Looking for OpenRouter, OpenAI, Azure, or Ollama Cloud? Add those in the AI panel — open it and use its Settings (gear) button to enter the API key. Cloud backends are configured there so your keys stay in one place.</source>
        <translation>OpenRouter、OpenAI、Azure、Ollama Cloud をお探しですか? それらは AIパネルで追加します — パネルを開き、設定 (歯車) ボタンから APIキーを入力してください。キーを 1 か所で管理できるよう、クラウドのバックエンドはそこで設定します。</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>AI</source>
        <translation>AI</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Invalid Base URL</source>
        <translation>無効なベースURL</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The Base URL does not look like a valid http(s) URL.

Example: https://api.openai.com/v1
Or leave empty to use the default for the chosen backend.</source>
        <translation>ベースURL が有効な http(s) URL ではないようです。

例: https://api.openai.com/v1
または空欄にすると、選択したバックエンドの既定値を使用します。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Insecure Base URL</source>
        <translation>安全でないベースURL</translation>
    </message>
    <message>
        <location line="-73"/>
        <source>The Base URL uses http:// to a public host. Your API key would be sent in plaintext and visible to anyone on the network path.

Use https:// or leave the Base URL empty.</source>
        <translation>ベースURL は公開ホストへの http:// を使用しています。APIキーが平文で送信され、ネットワーク経路上の誰にでも見えてしまいます。

https:// を使用するか、ベースURL を空欄にしてください。</translation>
    </message>
    <message>
        <location line="-446"/>
        <source>This Base URL uses plain http://: your API key and chat prompts would travel unencrypted, readable by anyone on the network between you and this host.</source>
        <extracomment>Before &quot;You are about to send your API key...&quot;, for a Base URL starting with http://.</extracomment>
        <translation>このベースURL は暗号化されない http:// を使用しています。APIキーとチャットのプロンプトは暗号化されずに送信され、このホストとの間のネットワーク上の誰にでも読み取られます。</translation>
    </message>
    <message>
        <location line="+523"/>
        <source>Non-vendor Base URL</source>
        <translation>ベンダー以外のベースURL</translation>
    </message>
    <message>
        <location line="-530"/>
        <source>You are about to send your API key and chat prompts to a non-vendor host:

    %1

Only continue if you explicitly trust this host. A malicious &quot;faster mirror&quot; URL is a known way to harvest API keys.

Continue?</source>
        <translation>APIキーとチャットのプロンプトを、ベンダー以外のホストに送信しようとしています:

    %1

このホストを明確に信頼できる場合にのみ続行してください。悪意のある「高速ミラー」の URL は、APIキーを盗む手口として知られています。

続行しますか?</translation>
    </message>
</context>
<context>
    <name>PreviewPane</name>
    <message>
        <location filename="../src/preview_pane.cpp" line="+81"/>
        <source>Preview shows Markdown, HTML, Jupyter notebooks (.ipynb) and SQL notebooks (cells separated by -- %%).</source>
        <translation>プレビューでは、Markdown、HTML、Jupyter ノートブック (.ipynb)、SQL ノートブック (-- %% で区切られたセル) を表示できます。</translation>
    </message>
    <message>
        <location line="+57"/>
        <location line="+239"/>
        <source>Preview</source>
        <translation>プレビュー</translation>
    </message>
    <message>
        <location line="-232"/>
        <source>Open in browser</source>
        <translation>ブラウザーで開く</translation>
    </message>
    <message>
        <location line="+92"/>
        <source>Save the file to open it in a browser</source>
        <translation>ブラウザーで開くにはファイルを保存してください</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Open the saved file in your default browser. It shows the last saved version; unsaved edits are not included.</source>
        <translation>保存済みのファイルを既定のブラウザーで開きます。最後に保存したバージョンが表示され、未保存の編集内容は含まれません。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open the saved file in your default browser</source>
        <translation>保存済みのファイルを既定のブラウザーで開く</translation>
    </message>
    <message>
        <location line="+127"/>
        <source>untitled</source>
        <translation>無題</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Markdown preview — %1</source>
        <translation>Markdown プレビュー — %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>HTML preview — %1</source>
        <translation>HTML プレビュー — %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Notebook — %1</source>
        <translation>ノートブック — %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>SQL notebook — %1</source>
        <translation>SQL ノートブック — %1</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>This file is too large to preview.</source>
        <translation>このファイルは大きすぎてプレビューできません。</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Scripts are off and nothing is loaded from the network. Use Open in browser to run the page.</source>
        <translation>スクリプトは無効で、ネットワークからは何も読み込まれません。ページを実行するには [ブラウザーで開く] を使ってください。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>This file is too large for the full preview, so basic rendering is shown. Use Open in browser for the real page.</source>
        <translation>このファイルは完全なプレビューには大きすぎるため、基本的な描画で表示しています。実際のページを見るには [ブラウザーで開く] を使ってください。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Basic rendering: modern CSS and scripts are not shown. Use Open in browser for the real page.</source>
        <translation>基本的な描画: 最新の CSS とスクリプトは表示されません。実際のページを見るには [ブラウザーで開く] を使ってください。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Cannot render this notebook: %1</source>
        <translation>このノートブックを描画できません: %1</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>HTML preview (basic) — %1</source>
        <translation>HTML プレビュー (基本) — %1</translation>
    </message>
</context>
<context>
    <name>ProjectSearch</name>
    <message>
        <source>🔍 Project Search</source>
        <translation type="vanished">🔍 プロジェクト検索</translation>
    </message>
    <message>
        <location filename="../src/projectsearch.cpp" line="+810"/>
        <source>Error: %1</source>
        <translation>エラー: %1</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>Project Search</source>
        <translation>プロジェクト検索</translation>
    </message>
    <message>
        <location line="+31"/>
        <source>Close Project Search</source>
        <translation>プロジェクト検索を閉じる</translation>
    </message>
    <message>
        <location line="+16"/>
        <location line="+16"/>
        <source>Stream search across file names + contents. Double-click a match to jump to that line.</source>
        <translation>ファイル名と内容を順次検索します。一致箇所をダブルクリックすると、その行へ移動します。</translation>
    </message>
    <message>
        <location line="-5"/>
        <source>Stream search across file names + contents. Double-click a match to jump to that line.  ·  Each row shows match=N% — 100% means your full phrase is on that line; lower % means some of your words are missing.</source>
        <translation>ファイル名と内容を順次検索します。一致箇所をダブルクリックすると、その行へ移動します。  ·  各行には 一致=N% が表示されます — 100% は語句全体がその行にあることを示し、% が低いほど一部の単語が含まれていません。</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Search any text — words, phrases like &quot;import os&quot;, or regex patterns…</source>
        <translation>任意のテキストを検索 — 単語、&quot;import os&quot; のような語句、または正規表現パターン…</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Folder:</source>
        <translation>フォルダー:</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Browse…</source>
        <translation>参照…</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Search in folder</source>
        <translation>検索するフォルダー</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Files:</source>
        <translation>ファイル:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>*.py, *.js, *.cpp  (empty = all files)</source>
        <translation>*.py, *.js, *.cpp  (空欄 = すべてのファイル)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Match case</source>
        <translation>大文字と小文字を区別</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Tick to make the search case-sensitive (Apple ≠ apple).
Default OFF — most casual searches don&apos;t care about case.</source>
        <translation>オンにすると大文字と小文字を区別して検索します (Apple ≠ apple)。
既定はオフです — 普段の検索では大文字と小文字を気にしないことがほとんどです。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Whole word</source>
        <translation>単語単位</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Match the query only when it appears as a whole word — surrounded
by non-word characters (or start/end of line).

Example: &apos;log&apos; will match &apos;log(x)&apos; but NOT &apos;logger&apos; or &apos;catalog&apos;.</source>
        <translation>検索語が単語全体として現れる場合にのみ一致させます — 前後が
単語以外の文字 (または行頭/行末) である場合です。

例: &apos;log&apos; は &apos;log(x)&apos; に一致しますが、&apos;logger&apos; や &apos;catalog&apos; には一致しません。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Regex</source>
        <translation>正規表現</translation>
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
        <translation>検索語を正規表現 (PCRE 形式) として解釈します。

例:
   \bclass\s+\w+   — class キーワードの後に識別子
   TODO|FIXME|XXX    — 3 つのマーカーのいずれか
   ^\s*import\s     — 行頭の import 文

正規表現がオンの場合、[単語単位] と [すべての単語に一致] は無視されます —
正規表現パターンがそのまま使われます。</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Match all words</source>
        <translation>すべての単語に一致</translation>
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
        <translation>既定はオフです — 検索語は完全な語句として検索されます。

オンにすると検索語を空白で分割し、すべての単語を
順序や行を問わず含むファイルに一致させます。

例: オンにすると、&apos;Create abcd&apos; は &apos;CREATE OR ALTER
PROCEDURE sp_abcd&apos; に一致します。

入力した語句をそのまま含むファイルは結果の上位に
表示され、単語がばらばらに含まれるファイルは
下位に表示されます。

正規表現がオンの場合は無視されます。</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Also match file names</source>
        <translation>ファイル名にも一致させる</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>A file appears in the results if EITHER its name OR its contents
match the query. Tick this when you&apos;re not sure whether to search
by filename or by file body.

Example: &apos;utils&apos; will find utils.py (name match) AND any file that
mentions the word &apos;utils&apos; inside (content match).</source>
        <translation>ファイル名またはファイルの内容のどちらかが検索語に一致すれば、
そのファイルが結果に表示されます。ファイル名で探すべきか
内容で探すべきかわからない場合にオンにしてください。

例: &apos;utils&apos; は utils.py (名前の一致) と、内容に &apos;utils&apos; という
単語を含むすべてのファイル (内容の一致) の両方を見つけます。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Include binary files</source>
        <translation>バイナリファイルを含める</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>By default binary files (images, archives, compiled objects,
PDFs) are skipped for speed — they contain bytes that aren&apos;t
human-readable text. Tick to force-search them too (slow on
large media folders).</source>
        <translation>既定では、速度を優先してバイナリファイル (画像、アーカイブ、コンパイル済みオブジェクト、
PDF) はスキップされます — 人が読めるテキストではないバイトを
含むためです。オンにすると、それらも強制的に検索します (大きな
メディアフォルダーでは時間がかかります)。</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Search</source>
        <translation>検索</translation>
    </message>
    <message>
        <location line="+12"/>
        <location line="+490"/>
        <source>Cancel</source>
        <translation>キャンセル</translation>
    </message>
    <message>
        <location line="-483"/>
        <source>Clear history</source>
        <translation>履歴をクリア</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Remove every stacked search session</source>
        <translation>積み重なったすべての検索セッションを削除</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Enter a query to start.</source>
        <translation>検索語を入力して開始してください。</translation>
    </message>
    <message>
        <location line="+89"/>
        <source>Copy location (path:line:col)</source>
        <translation>場所をコピー (path:line:col)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy full path</source>
        <translation>フルパスをコピー</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copy match line text</source>
        <translation>一致した行のテキストをコピー</translation>
    </message>
    <message>
        <location line="+147"/>
        <source>⚠ Enter something to search for.</source>
        <translation>⚠ 検索する文字列を入力してください。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>⚠ Folder does not exist: %1</source>
        <translation>⚠ フォルダーが存在しません: %1</translation>
    </message>
    <message>
        <location line="+51"/>
        <source>&quot;%1&quot;  %2 — searching… · %3 · %4</source>
        <translation>&quot;%1&quot;  %2 — 検索中… · %3 · %4</translation>
    </message>
    <message numerus="yes">
        <location line="+142"/>
        <source>&lt;b&gt;Found %1 across %n file(s).&lt;/b&gt;</source>
        <extracomment>%1 = &quot;N match(es)&quot;.</extracomment>
        <translation>
            <numerusform>&lt;b&gt;%n 個のファイルで %1が見つかりました。&lt;/b&gt;</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+332"/>
        <source>No matches — scanned %n file(s), %1 lines in %2.</source>
        <translation>
            <numerusform>一致なし — %n 個のファイル、%1 行を %2 で検索しました。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+9"/>
        <source>⏸ Stopped at user request — showing %1 across %n file(s) · %2 lines scanned · %3. Search again to see more results.</source>
        <extracomment>%1 = &quot;N match(es)&quot;.</extracomment>
        <translation>
            <numerusform>⏸ ユーザーの要求により停止しました — %n 個のファイルで %1を表示中 · %2 行を検索 · %3。さらに結果を見るには再度検索してください。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+7"/>
        <source>✓ %1 across %n file(s) · scanned %2, %3 lines in %4.</source>
        <extracomment>%1 = &quot;N match(es)&quot;, %2 = &quot;N file(s)&quot; scanned.</extracomment>
        <translation>
            <numerusform>✓ %n 個のファイルで %1 · %2、%3 行を %4 で検索しました。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+30"/>
        <source>No matches · scanned %n file(s) in %1.</source>
        <translation>
            <numerusform>一致なし · %n 個のファイルを %1 で検索しました。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>Stopped at your request · kept %1 across %n file(s) · %2.</source>
        <extracomment>%1 = &quot;N match(es)&quot;.</extracomment>
        <translation>
            <numerusform>要求に応じて停止しました · %n 個のファイルで %1を保持 · %2。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>Found %1 across %n file(s) in %2.</source>
        <extracomment>%1 = &quot;N match(es)&quot;.</extracomment>
        <translation>
            <numerusform>%n 個のファイルで %1が %2 で見つかりました。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;Found %1 matches across %n file(s).&lt;/b&gt;</source>
        <translation type="vanished">
            <numerusform>&lt;b&gt;%n 個のファイルで %1 件の一致が見つかりました。&lt;/b&gt;</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="-385"/>
        <source>Scanned %1 of %2 files (%3%). %n file(s) still to go.&lt;br&gt;&lt;br&gt;Continuing may use 500&amp;nbsp;MB+ of RAM and take longer. What do you want to do?</source>
        <translation>
            <numerusform>%2 個中 %1 個のファイルを検索しました (%3%)。残り %n 個のファイルがあります。&lt;br&gt;&lt;br&gt;続行すると 500&amp;nbsp;MB 以上の RAM を使用し、時間がかかる場合があります。どうしますか?</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>⏸ Stopped at user request — showing %1 matches across %n file(s) · %2 lines scanned · %3. Search again to see more results.</source>
        <translation type="vanished">
            <numerusform>⏸ ユーザーの要求により停止しました — %n 個のファイルで %1 件の一致を表示中 · %2 行を検索 · %3。さらに結果を見るには再度検索してください。</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>✓ %1 matches across %n file(s) · scanned %2 files, %3 lines in %4.</source>
        <translation type="vanished">
            <numerusform>✓ %n 個のファイルで %1 件の一致 · %2 個のファイル、%3 行を %4 で検索しました。</numerusform>
        </translation>
    </message>
    <message>
        <location line="+439"/>
        <source>&quot;%1&quot;  %2 — %3 · %4 · %5</source>
        <extracomment>Search history row: %1 query, %2 option flags, %3 hit summary, %4 time, %5 folder</extracomment>
        <translation>&quot;%1&quot;  %2 — %3 · %4 · %5</translation>
    </message>
    <message>
        <source>🔎  &quot;%1&quot;  %2 — searching… · %3 · %4</source>
        <translation type="vanished">🔎  &quot;%1&quot;  %2 — 検索中… · %3 · %4</translation>
    </message>
    <message>
        <location line="-551"/>
        <source>Walking folder tree — 0 files discovered (0%)…</source>
        <translation>フォルダーツリーを走査中 — 0 個のファイルを検出 (0%)…</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>Cancelling… (stopping worker threads)</source>
        <translation>キャンセルしています… (ワーカースレッドを停止中)</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>⚠ Found %1+ matches — scan is wide. Hit Cancel anytime or narrow your query.</source>
        <translation>⚠ %1 件以上の一致が見つかりました — 検索範囲が広すぎます。いつでも [キャンセル] を押すか、検索語を絞り込んでください。</translation>
    </message>
    <message numerus="yes">
        <location line="+12"/>
        <source>%n match(es)</source>
        <translation>
            <numerusform>%n 件の一致</numerusform>
        </translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Project Search — large result set</source>
        <translation>プロジェクト検索 — 大量の結果</translation>
    </message>
    <message>
        <source>&lt;b&gt;Found %1 matches across %2 file(s).&lt;/b&gt;</source>
        <translation type="vanished">&lt;b&gt;%2 個のファイルで %1 件の一致が見つかりました。&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Scanned %1 of %2 files (%3%). %4 file(s) still to go.&lt;br&gt;&lt;br&gt;Continuing may use 500&amp;nbsp;MB+ of RAM and take longer. What do you want to do?</source>
        <translation type="vanished">%2 個中 %1 個のファイルを検索しました (%3%)。残り %4 個のファイルがあります。&lt;br&gt;&lt;br&gt;続行すると 500&amp;nbsp;MB 以上の RAM を使用し、時間がかかる場合があります。どうしますか?</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Continue (find more)</source>
        <translation>続行 (さらに検索)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Show me these</source>
        <translation>ここまでの結果を表示</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>▶ Continuing past %1 matches — full scan in progress.</source>
        <translation>▶ %1 件の一致を超えて続行しています — 全体を検索中です。</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>⏸ Stopping at your request — wrapping up worker threads… (%1 matches kept)</source>
        <translation>⏸ 要求に応じて停止しています — ワーカースレッドを終了中… (%1 件の一致を保持)</translation>
    </message>
    <message>
        <location line="+46"/>
        <source>filename matches query</source>
        <translation>ファイル名が検索語に一致</translation>
    </message>
    <message>
        <location line="+66"/>
        <source>match=%1%</source>
        <extracomment>Relevance badge on a search result row; %1 = percentage, right-aligned</extracomment>
        <translation>一致=%1%</translation>
    </message>
    <message>
        <location line="+93"/>
        <source>%1 ms</source>
        <translation>%1 ミリ秒</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>%1 s</source>
        <translation>%1 秒</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>%1 min %2 s</source>
        <translation>%1 分 %2 秒</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 h %2 min %3 s</source>
        <translation>%1 時間 %2 分 %3 秒</translation>
    </message>
    <message>
        <source>No matches — scanned %1 files, %2 lines in %3.</source>
        <translation type="vanished">一致なし — %1 個のファイル、%2 行を %3 で検索しました。</translation>
    </message>
    <message>
        <source>⏸ Stopped at user request — showing %1 matches across %2 file(s) · %3 lines scanned · %4. Search again to see more results.</source>
        <translation type="vanished">⏸ ユーザーの要求により停止しました — %2 個のファイルで %1 件の一致を表示中 · %3 行を検索 · %4。さらに結果を見るには再度検索してください。</translation>
    </message>
    <message>
        <source>✓ %1 matches across %2 file(s) · scanned %3 files, %4 lines in %5.</source>
        <translation type="vanished">✓ %2 個のファイルで %1 件の一致 · %3 個のファイル、%4 行を %5 で検索しました。</translation>
    </message>
    <message>
        <location line="+117"/>
        <source>Notepatra — Project Search</source>
        <translation>Notepatra — プロジェクト検索</translation>
    </message>
    <message>
        <source>No matches · scanned %1 files in %2.</source>
        <translation type="vanished">一致なし · %1 個のファイルを %2 で検索しました。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Notepatra — Project Search (partial)</source>
        <translation>Notepatra — プロジェクト検索 (一部)</translation>
    </message>
    <message>
        <source>Stopped at your request · kept %1 matches across %2 files · %3.</source>
        <translation type="vanished">要求に応じて停止しました · %2 個のファイルで %1 件の一致を保持 · %3。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Notepatra — Project Search done</source>
        <translation>Notepatra — プロジェクト検索が完了しました</translation>
    </message>
    <message>
        <source>Found %1 matches across %2 files in %3.</source>
        <translation type="vanished">%2 個のファイルで %1 件の一致が %3 で見つかりました。</translation>
    </message>
    <message>
        <location line="+49"/>
        <source>no hits</source>
        <translation>ヒットなし</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 in %2</source>
        <comment>search hit summary: %1 = N hit(s), %2 = M file(s)</comment>
        <translation>%2で %1</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n hit(s)</source>
        <translation>
            <numerusform>%n 件ヒット</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="-454"/>
        <location line="+455"/>
        <source>%n file(s)</source>
        <translation>
            <numerusform>%n 個のファイル</numerusform>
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
        <translation>フォルダーツリーを走査中 — %1 個のファイルを検出 · 経過 %2</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Searching — %1 / %2 files (%3%) · %4 lines · %5 matches · %6 elapsed</source>
        <translation>検索中 — %1 / %2 個のファイル (%3%) · %4 行 · %5 件の一致 · 経過 %6</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>
· current: %1</source>
        <translation>
· 現在: %1</translation>
    </message>
</context>
<context>
    <name>ProjectSearchWorker</name>
    <message>
        <location line="-1812"/>
        <source>Invalid regex: %1</source>
        <translation>無効な正規表現: %1</translation>
    </message>
</context>
<context>
    <name>RestClient</name>
    <message>
        <location filename="../src/restclient.cpp" line="+103"/>
        <source>REST Client</source>
        <translation>RESTクライアント</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Environment:</source>
        <translation>環境:</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+408"/>
        <source>No environment</source>
        <translation>環境なし</translation>
    </message>
    <message>
        <location line="-407"/>
        <location line="+413"/>
        <source>Environments come from http-client.env.json, and http-client.private.env.json for secrets, next to the .http file.</source>
        <translation>環境は、.http ファイルの隣にある http-client.env.json と、シークレット用の http-client.private.env.json から読み込まれます。</translation>
    </message>
    <message>
        <location line="-393"/>
        <source>https://api.example.com/users  or  {{baseUrl}}/users</source>
        <translation>https://api.example.com/users  または  {{baseUrl}}/users</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Send</source>
        <translation>送信</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Cancel</source>
        <translation>キャンセル</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Stop the request that is running</source>
        <translation>実行中のリクエストを停止</translation>
    </message>
    <message>
        <location line="+14"/>
        <location line="+41"/>
        <source>Headers</source>
        <translation>ヘッダー</translation>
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

POST/PUT/PATCH リクエスト用です。ここでも {{variables}} を使えます。</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+34"/>
        <source>Body</source>
        <translation>ボディ</translation>
    </message>
    <message>
        <location line="-28"/>
        <location line="+1005"/>
        <source>Import cURL</source>
        <translation>cURL をインポート</translation>
    </message>
    <message>
        <location line="-1004"/>
        <source>Fill the request from a pasted curl command</source>
        <translation>貼り付けた curl コマンドからリクエストを入力</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy as cURL</source>
        <translation>cURL としてコピー</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy this request as a curl command. {{variables}} stay unexpanded so tokens are not put on the clipboard.</source>
        <translation>このリクエストを curl コマンドとしてコピーします。トークンがクリップボードに入らないよう、{{variables}} は展開されません。</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Response will appear here.</source>
        <translation>ここにレスポンスが表示されます。</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Open in tab</source>
        <translation>タブで開く</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open the whole response body in a new editor tab</source>
        <translation>レスポンスのボディ全体を新しいエディタータブで開く</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save…</source>
        <translation>保存…</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save the raw response bytes to a file</source>
        <translation>レスポンスの生のバイトをファイルに保存</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy</source>
        <translation>コピー</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy the text shown below</source>
        <translation>下に表示されているテキストをコピー</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Set a method and URL, or press Send Request (%1) in a .http file. The response body shows here; JSON is pretty-printed.</source>
        <translation>メソッドと URL を設定するか、.http ファイルで [リクエストを送信] (%1) を押してください。レスポンスのボディはここに表示され、JSON は整形されます。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Status line and response headers.</source>
        <translation>ステータス行とレスポンスヘッダー。</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>History</source>
        <translation>履歴</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Double-click to load a request, then press Send. Secret header values are saved as &lt;redacted&gt;; fill them in before re-sending.</source>
        <translation>ダブルクリックでリクエストを読み込み、[送信] を押します。シークレットのヘッダー値は &lt;redacted&gt; として保存されるため、再送信する前に入力してください。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Clear history</source>
        <translation>履歴をクリア</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Time</source>
        <translation>時刻</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Method</source>
        <translation>メソッド</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>URL</source>
        <translation>URL</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Status</source>
        <translation>ステータス</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>ms</source>
        <translation>ms</translation>
    </message>
    <message>
        <location line="+263"/>
        <source>Environment file problem: %1</source>
        <translation>環境ファイルの問題: %1</translation>
    </message>
    <message>
        <location line="+10"/>
        <location line="+21"/>
        <location line="+682"/>
        <source>A request is still running. Cancel it first.</source>
        <translation>リクエストがまだ実行中です。先にキャンセルしてください。</translation>
    </message>
    <message>
        <location line="-698"/>
        <location line="+22"/>
        <source>Not sent</source>
        <translation>未送信</translation>
    </message>
    <message>
        <location line="-22"/>
        <source>The selection has no request line (METHOD URL).</source>
        <translation>選択範囲にリクエスト行 (METHOD URL) がありません。</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>There is no request at line %1. Put the caret inside a request block (between ### lines).</source>
        <translation>%1 行目にリクエストがありません。リクエストブロック内 (### 行の間) にカーソルを置いてください。</translation>
    </message>
    <message numerus="yes">
        <location line="+207"/>
        <source>Not sent: undefined variable(s) %1</source>
        <extracomment>%1 = the variable name(s), comma-separated; the count picks the plural form</extracomment>
        <translation>
            <numerusform>未送信: 未定義の変数 %1</numerusform>
        </translation>
    </message>
    <message>
        <location line="-40"/>
        <source>Enter a URL first.</source>
        <translation>先に URL を入力してください。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Not sent: fill in the &lt;redacted&gt; values</source>
        <translation>未送信: &lt;redacted&gt; の値を入力してください</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>History never stores secrets. Replace each &lt;redacted&gt; value in the URL, headers or body (or use a {{variable}}), or paste back a body history did not keep, and press Send again.</source>
        <translation>履歴にシークレットが保存されることはありません。URL、ヘッダー、ボディ内の各 &lt;redacted&gt; の値を置き換える (または {{variable}} を使う) か、履歴に保存されなかったボディを貼り付け直してから、もう一度 [送信] を押してください。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Not sent: body from a file</source>
        <translation>未送信: ファイルからのボディ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>A body read from a file (%1) is not supported. Paste the body into the Body tab instead.</source>
        <translation>ファイル (%1) から読み込むボディはサポートされていません。代わりにボディを [ボディ] タブに貼り付けてください。</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Define variables with @name = value in the .http file, or in http-client.env.json / http-client.private.env.json next to it and pick that environment above.</source>
        <translation>変数は .http ファイル内で @name = value として定義するか、隣にある http-client.env.json / http-client.private.env.json で定義し、上でその環境を選んでください。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>%1 refers back to itself. Define variables with @name = value in the .http file, or in http-client.env.json / http-client.private.env.json next to it and pick that environment above.</source>
        <translation>%1 は自分自身を参照しています。変数は .http ファイル内で @name = value として定義するか、隣にある http-client.env.json / http-client.private.env.json で定義し、上でその環境を選んでください。</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Not sent: unsupported URL</source>
        <translation>未送信: サポートされていない URL</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Only http:// and https:// URLs can be sent.</source>
        <translation>送信できるのは http:// と https:// の URL だけです。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Not sent: invalid URL</source>
        <translation>未送信: 無効な URL</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>Sending…</source>
        <translation>送信中…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 %2
Sending…</source>
        <translation>%1 %2
送信中…</translation>
    </message>
    <message>
        <location line="+44"/>
        <source>Timed out after %1 s</source>
        <translation>%1 秒後にタイムアウトしました</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Stopped: response larger than %1</source>
        <translation>停止: レスポンスが %1 を超えています</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Cancelled</source>
        <translation>キャンセルしました</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>Redirect not followed. Location: %1</source>
        <translation>リダイレクトには従いませんでした。Location: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+47"/>
        <source>Error</source>
        <translation>エラー</translation>
    </message>
    <message>
        <location line="-42"/>
        <source>DNS lookup failed: check the URL or your network.</source>
        <translation>DNS の名前解決に失敗しました: URL またはネットワークを確認してください。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Connection refused: nothing is listening on that port.</source>
        <translation>接続が拒否されました: そのポートで待ち受けているものがありません。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>TLS handshake failed: invalid, expired or self-signed certificate. Certificate errors are never ignored.</source>
        <translation>TLS ハンドシェイクに失敗しました: 証明書が無効、期限切れ、または自己署名です。証明書のエラーが無視されることはありません。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>TLS: %1</source>
        <extracomment>%1 lists the TLS errors Qt reported, separated by semicolons.</extracomment>
        <translation>TLS エラー: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>No response.</source>
        <translation>レスポンスがありません。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Binary response, %1 bytes%2. Use Save… to keep it.</source>
        <translation>バイナリのレスポンス、%1 バイト%2。保持するには [保存…] を使ってください。</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Showing the first %1 of %2. Open in tab or Save… gets the whole response.</source>
        <translation>%2 のうち最初の %1 を表示しています。レスポンス全体を取得するには [タブで開く] または [保存…] を使ってください。</translation>
    </message>
    <message>
        <location line="+75"/>
        <source>Binary response: not shown as text. Use Save… to keep it.</source>
        <translation>バイナリのレスポンス: テキストとしては表示されません。保持するには [保存…] を使ってください。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The response has no body.</source>
        <translation>レスポンスにボディがありません。</translation>
    </message>
    <message>
        <location line="+68"/>
        <source>All Files (*)</source>
        <translation>すべてのファイル (*)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>%1 files (*.%2);;All Files (*)</source>
        <translation>%1 ファイル (*.%2);;すべてのファイル (*)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save Response</source>
        <translation>レスポンスを保存</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Saved %1 bytes to %2</source>
        <translation>%1 バイトを %2 に保存しました</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Could not save: %1</source>
        <translation>保存できませんでした: %1</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Import failed</source>
        <translation>インポートに失敗しました</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Imported from cURL. Press Send to run it.</source>
        <translation>cURL からインポートしました。実行するには [送信] を押してください。</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Copied as cURL. {{variables}} are left unexpanded so tokens are not put on the clipboard.</source>
        <translation>cURL としてコピーしました。トークンがクリップボードに入らないよう、{{variables}} は展開されていません。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copied as cURL.</source>
        <translation>cURL としてコピーしました。</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Paste a curl command (bash or Windows cmd). Files (-d @file) are never read, and -k does not turn certificate checks off.</source>
        <translation>curl コマンド (bash または Windows の cmd) を貼り付けてください。ファイル (-d @file) が読み込まれることはなく、-k を指定しても証明書の検証は無効になりません。</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Import</source>
        <translation>インポート</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>Loaded from history. Press Send to run it again.</source>
        <translation>履歴から読み込みました。再度実行するには [送信] を押してください。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Values marked &lt;redacted&gt; were not saved; fill them in before sending.</source>
        <translation>&lt;redacted&gt; と表示された値は保存されていません。送信する前に入力してください。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>History did not keep this body (too large, or not text); paste it in before sending.</source>
        <translation>このボディは履歴に保存されていません (大きすぎるか、テキストではありません)。送信する前に貼り付けてください。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Ready</source>
        <translation>準備完了</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Could not clear history: %1</source>
        <translation>履歴をクリアできませんでした: %1</translation>
    </message>
</context>
<context>
    <name>RustCore</name>
    <message>
        <location filename="../src/rustbridge.cpp" line="+346"/>
        <source>Line and column numbers refer to the text before the fix; Show Diff shows both sides.</source>
        <translation>行番号と列番号は修正前のテキストを基準にしています。[差分を表示] で両方を確認できます。</translation>
    </message>
</context>
<context>
    <name>SearchResultsPanel</name>
    <message>
        <location filename="../src/searchresults.cpp" line="+99"/>
        <source>  Search Results</source>
        <translation>  検索結果</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Close Search Results</source>
        <translation>検索結果を閉じる</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Clear</source>
        <translation>クリア</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Clear all stacked search sessions (and on-disk history)</source>
        <translation>積み重なったすべての検索セッション (とディスク上の履歴) をクリア</translation>
    </message>
    <message>
        <location line="+91"/>
        <source>&amp;Open</source>
        <translation>開く(&amp;O)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&amp;Copy</source>
        <translation>コピー(&amp;C)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy &amp;Path</source>
        <translation>パスをコピー(&amp;P)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&amp;Expand all</source>
        <translation>すべて展開(&amp;E)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Co&amp;llapse all</source>
        <translation>すべて折りたたむ(&amp;L)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Select &amp;All</source>
        <translation>すべて選択(&amp;A)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Clea&amp;r all sessions</source>
        <translation>すべてのセッションをクリア(&amp;R)</translation>
    </message>
    <message>
        <location line="+171"/>
        <source>Search &quot;%1&quot; — searching… · %2</source>
        <extracomment>Search results session row: %1 = search term, %2 = time of day.</extracomment>
        <translation>「%1」を検索 — 検索中… · %2</translation>
    </message>
    <message>
        <location line="+45"/>
        <source>Search &quot;%1&quot; — %2 · %3</source>
        <extracomment>Search results session row: %1 = search term, %2 = hit summary, %3 = time of day.</extracomment>
        <translation>「%1」を検索 — %2 · %3</translation>
    </message>
    <message>
        <source>Clear &amp;all sessions</source>
        <translation type="vanished">すべてのセッションをクリア(&amp;S)</translation>
    </message>
    <message>
        <source>🔎  Search &quot;%1&quot; — searching… · %2</source>
        <extracomment>Search results session row: %1 = search term, %2 = time of day.</extracomment>
        <translation type="vanished">🔎  「%1」を検索 — 検索中… · %2</translation>
    </message>
    <message>
        <location line="-6"/>
        <source>no hits</source>
        <translation>ヒットなし</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 in %2</source>
        <comment>search hit summary: %1 = N hit(s), %2 = M file(s)</comment>
        <translation>%2で %1</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n hit(s)</source>
        <translation>
            <numerusform>%n 件ヒット</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n file(s)</source>
        <translation>
            <numerusform>%n 個のファイル</numerusform>
        </translation>
    </message>
    <message>
        <source>🔎  Search &quot;%1&quot; — %2 · %3</source>
        <extracomment>Search results session row: %1 = search term, %2 = hit summary, %3 = time of day.</extracomment>
        <translation type="vanished">🔎  「%1」を検索 — %2 · %3</translation>
    </message>
    <message numerus="yes">
        <location line="+24"/>
        <source>  %1 (%n hit(s))</source>
        <extracomment>Search results file row: %1 = file name, %n = number of hits.</extracomment>
        <translation>
            <numerusform>  %1 (%n 件ヒット)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+30"/>
        <source>  Line %1:	%2</source>
        <extracomment>Search results match row: %1 = line number, %2 = the line&apos;s text.</extracomment>
        <translation>  %1 行目:	%2</translation>
    </message>
</context>
<context>
    <name>Shortcuts</name>
    <message>
        <location filename="../src/shortcut_hints.h" line="+117"/>
        <source>%1 or %2</source>
        <extracomment>Two keyboard shortcuts that do the same thing, e.g. &quot;Ctrl+Q or Ctrl+Shift+A&quot;.</extracomment>
        <translation>%1 または %2</translation>
    </message>
</context>
<context>
    <name>SqlFmtPanel</name>
    <message>
        <location filename="../src/sqlfmtpanel.cpp" line="-314"/>
        <source>SQL Formatter</source>
        <translation>SQLフォーマッター</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Dialect:</source>
        <translation>方言:</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>UPPERCASE keywords</source>
        <translation>キーワードを大文字にする</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Indent:</source>
        <translation>インデント:</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Format</source>
        <translation>整形</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Claude-style expanded formatting — one column per line, JOINs aligned, WHERE predicates stacked, CASE/WHEN expanded.</source>
        <translation>Claude 風の展開形式 — 1 行に 1 列、JOIN を揃え、WHERE の条件を縦に並べ、CASE/WHEN を展開します。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Compact</source>
        <translation>コンパクト</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Compact / one-line-where-possible. Short queries stay on a single line; long ones break only at major clauses (SELECT / FROM / WHERE / GROUP BY).</source>
        <translation>コンパクト / 可能な限り 1 行。短いクエリは 1 行のまま、長いクエリは主要な句 (SELECT / FROM / WHERE / GROUP BY) でのみ改行します。</translation>
    </message>
    <message>
        <location line="+7"/>
        <location line="+445"/>
        <location line="+37"/>
        <source>AI Fix (Ollama)</source>
        <translation>AI修正 (Ollama)</translation>
    </message>
    <message>
        <location line="-479"/>
        <source>Ask a local LLM to fix SQL syntax errors (preserves intent).</source>
        <translation>ローカルの LLM に SQL の構文エラーの修正を依頼します (意図は保持されます)。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Copy Output</source>
        <translation>出力をコピー</translation>
    </message>
    <message>
        <source>💡 Paste SQL into the panel below, choose dialect, click Format</source>
        <translation type="vanished">💡 下のパネルに SQL を貼り付け、方言を選んで [整形] をクリックしてください</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Paste SQL into the panel below, choose dialect, click Format</source>
        <translation>下のパネルに SQL を貼り付け、方言を選んで [整形] をクリックしてください</translation>
    </message>
    <message>
        <location line="+36"/>
        <source>Dialect: %1 — keyword set updated</source>
        <translation>方言: %1 — キーワードセットを更新しました</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Nothing to copy — panel is empty</source>
        <translation>コピーするものがありません — パネルが空です</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>✓ Copied %1 chars to clipboard</source>
        <translation>✓ %1 文字をクリップボードにコピーしました</translation>
    </message>
    <message>
        <location line="+124"/>
        <location line="+42"/>
        <location line="+142"/>
        <source>Empty input — paste SQL into the panel below first</source>
        <translation>入力が空です — 先に下のパネルに SQL を貼り付けてください</translation>
    </message>
    <message>
        <location line="-179"/>
        <source>Formatting %1 chars (%2)...</source>
        <extracomment>%1 is a character count, %2 the SQL dialect name.</extracomment>
        <translation>%1 文字を整形しています (%2)...</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>✗ Format failed: %1</source>
        <translation>✗ 整形に失敗しました: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>✗ Format failed (unknown error)</source>
        <translation>✗ 整形に失敗しました (不明なエラー)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✗ Formatter returned empty output</source>
        <translation>✗ フォーマッターが空の出力を返しました</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>✓ Formatted — %1 chars, %2 lines</source>
        <translation>✓ 整形しました — %1 文字、%2 行</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Compacting %1 chars (%2)...</source>
        <extracomment>%1 is a character count, %2 the SQL dialect name.</extracomment>
        <translation>%1 文字をコンパクトにしています (%2)...</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>✗ Compact failed: %1</source>
        <translation>✗ コンパクト化に失敗しました: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>✗ Compact failed (unknown error)</source>
        <translation>✗ コンパクト化に失敗しました (不明なエラー)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✗ Compact formatter returned empty output</source>
        <translation>✗ コンパクト化のフォーマッターが空の出力を返しました</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>✓ Compact — %1 chars, %2 lines</source>
        <translation>✓ コンパクト化しました — %1 文字、%2 行</translation>
    </message>
    <message>
        <location line="+122"/>
        <source>Ollama not running — start it: ollama serve</source>
        <translation>Ollama が実行されていません — 起動してください: ollama serve</translation>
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
        <translation>-- Ollama が実行されていません。
-- セットアップ:
--   1. インストール:  curl -fsSL https://ollama.com/install.sh | sh
--   2. ダウンロード:  ollama pull qwen2.5-coder:7b
--   3. 起動:          ollama serve
--   4. もう一度 [AI修正] をクリック
</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>No models installed — run: ollama pull qwen2.5-coder:7b</source>
        <translation>モデルがインストールされていません — 次を実行してください: ollama pull qwen2.5-coder:7b</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Calling Ollama (%1)…</source>
        <translation>Ollama (%1) を呼び出しています…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>AI Fixing…</source>
        <translation>AI で修正しています…</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>AI Fixing… (%1 chars)</source>
        <translation>AI で修正しています… (%1 文字)</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>AI fix returned empty output — try a different model</source>
        <translation>AI修正が空の出力を返しました — 別のモデルをお試しください</translation>
    </message>
    <message numerus="yes">
        <location line="+25"/>
        <source>Fixed in %1 s with %2 char(s) changed</source>
        <extracomment>%1 is seconds, %2 a signed character delta such as +12 or -3.</extracomment>
        <translation>
            <numerusform>%1 秒で修正しました (変更 %2 文字)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+9"/>
        <source>AI fix failed: %1</source>
        <translation>AI修正に失敗しました: %1</translation>
    </message>
</context>
<context>
    <name>SqlNotebookWidget</name>
    <message numerus="yes">
        <location filename="../src/sql_notebook.cpp" line="-537"/>
        <source>... (%n more lines)</source>
        <extracomment>Shown under a cut-off SQL cell preview; %n is the number of hidden lines.</extracomment>
        <translation>
            <numerusform>... (ほか %n 行)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+109"/>
        <source>Connection the cells run against</source>
        <translation>セルの実行先の接続</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Allow writes</source>
        <translation>書き込みを許可</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Let cells run statements that change data. Always on for the temporary scratch databases.</source>
        <translation>データを変更するステートメントをセルで実行できるようにします。一時的なスクラッチデータベースでは常にオンです。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Run All</source>
        <translation>すべて実行</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Stop</source>
        <translation>停止</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Tip: add -- %% lines to split this file into cells</source>
        <translation>ヒント: -- %% 行を追加すると、このファイルをセルに分割できます</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Without -- %% lines, %1 runs the statement under the cursor.</source>
        <translation>-- %% 行がない場合、%1 はカーソル位置のステートメントを実行します。</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>No SQL cells yet. Split the file into cells with lines containing -- %%</source>
        <translation>SQL セルはまだありません。-- %% を含む行でファイルをセルに分割してください</translation>
    </message>
    <message>
        <source>Timed out after %1 s.</source>
        <translation type="vanished">%1 秒後にタイムアウトしました。</translation>
    </message>
    <message>
        <source>Timed out after %1 ms.</source>
        <translation type="vanished">%1 ミリ秒後にタイムアウトしました。</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>%1 s</source>
        <translation>%1 秒</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>%1 ms</source>
        <translation>%1 ミリ秒</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Timed out after %1 before the statement started; the cell did not run.</source>
        <translation>ステートメントの開始前に %1 でタイムアウトしました。セルは実行されませんでした。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Waited %1 for %2; the cell did not run. Run it again when that has finished.</source>
        <translation>%2 を %1 待ちましたが、セルは実行されませんでした。それが終わってからもう一度実行してください。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Timed out after %1.</source>
        <translation>%1 でタイムアウトしました。</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>Scratch (SQLite, temporary)</source>
        <translation>スクラッチ (SQLite、一時)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Scratch (DuckDB, temporary)</source>
        <translation>スクラッチ (DuckDB、一時)</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>The selected connection no longer exists.</source>
        <translation>選択した接続はもう存在しません。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Could not create a temporary folder for the scratch database.</source>
        <translation>スクラッチデータベース用の一時フォルダーを作成できませんでした。</translation>
    </message>
    <message>
        <location line="+119"/>
        <source>[%1] Notes</source>
        <translation>[%1] メモ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>[%1] SQL</source>
        <translation>[%1] SQL セル</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Run</source>
        <translation>実行</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Run this cell (%1 in the editor; %2 runs and moves to the next cell)</source>
        <translation>このセルを実行 (エディターでは %1。%2 で実行して次のセルへ移動)</translation>
    </message>
    <message>
        <location line="+57"/>
        <source>Running...</source>
        <translation>実行中...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Waiting for %1. The cell runs when that has finished.</source>
        <translation>%1 を待っています。それが終わるとセルが実行されます。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>(stale: the cell changed since this run) %1</source>
        <translation>(古い結果: この実行後にセルが変更されています) %1</translation>
    </message>
    <message>
        <location line="+70"/>
        <location line="+87"/>
        <source>Error: %1</source>
        <translation>エラー: %1</translation>
    </message>
    <message>
        <location line="-43"/>
        <source>The database may still finish the query in the background; its result is discarded.</source>
        <translation>データベースはバックグラウンドでクエリを完了する可能性がありますが、その結果は破棄されます。</translation>
    </message>
    <message numerus="yes">
        <location line="+28"/>
        <source>%n row(s) in %1 ms (truncated: showing the first %2 rows)</source>
        <translation>
            <numerusform>%n 行 (%1 ミリ秒) (切り詰め: 最初の %2 行を表示)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n row(s) in %1 ms</source>
        <translation>
            <numerusform>%n 行 (%1 ミリ秒)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Done in %1 ms</source>
        <translation>%1 ミリ秒で完了</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+101"/>
        <source>Stopped.</source>
        <translation>停止しました。</translation>
    </message>
    <message>
        <location line="-99"/>
        <source>Error: read-only connection. This statement changes data or is not a single statement; tick &quot;Allow writes&quot; to run it.</source>
        <translation>エラー: 読み取り専用の接続です。このステートメントはデータを変更するか、単一のステートメントではありません。実行するには [書き込みを許可] にチェックを付けてください。</translation>
    </message>
    <message>
        <location line="+72"/>
        <source>Statement at line %1: </source>
        <translation>%1 行目のステートメント: </translation>
    </message>
</context>
<context>
    <name>TabManager</name>
    <message>
        <location filename="../src/tabmanager.cpp" line="+147"/>
        <source>Close</source>
        <translation>閉じる</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Close Multiple</source>
        <translation>複数のタブを閉じる</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close All BUT This</source>
        <translation>このタブ以外をすべて閉じる</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close All to the Left</source>
        <translation>左側のタブをすべて閉じる</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close All to the Right</source>
        <translation>右側のタブをすべて閉じる</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close All</source>
        <translation>すべて閉じる</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Save</source>
        <translation>保存</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save As...</source>
        <translation>名前を付けて保存...</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Rename...</source>
        <translation>名前の変更...</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Copy Full Path</source>
        <translation>フルパスをコピー</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy Filename</source>
        <translation>ファイル名をコピー</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy Directory Path</source>
        <translation>ディレクトリのパスをコピー</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Open Containing Folder</source>
        <translation>このファイルのフォルダーを開く</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open Terminal Here</source>
        <translation>ここでターミナルを開く</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Read-Only</source>
        <translation>読み取り専用</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Apply Color to Tab</source>
        <translation>タブに色を付ける</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Red</source>
        <translation>赤</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Orange</source>
        <translation>オレンジ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Yellow</source>
        <translation>黄</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Green</source>
        <translation>緑</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Blue</source>
        <translation>青</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Purple</source>
        <translation>紫</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Pink</source>
        <translation>ピンク</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Custom Color...</source>
        <translation>カスタムの色...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Pick Tab Color</source>
        <translation>タブの色を選択</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Remove Color</source>
        <translation>色を削除</translation>
    </message>
</context>
<context>
    <name>TerminalWidget</name>
    <message>
        <location filename="../src/terminal.cpp" line="+344"/>
        <source>Terminal</source>
        <translation>ターミナル</translation>
    </message>
    <message>
        <location line="+465"/>
        <source>Type a command and press Enter…</source>
        <translation>コマンドを入力して Enter キーを押してください…</translation>
    </message>
    <message>
        <location line="-426"/>
        <source>Stop</source>
        <translation>停止</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Terminate the running command</source>
        <translation>実行中のコマンドを終了</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copy Output</source>
        <translation>出力をコピー</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy everything this terminal has printed</source>
        <translation>このターミナルに出力されたすべての内容をコピー</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>&lt;br&gt;&lt;span style=&apos;color:#808080;&apos;&gt;[exit %1]&lt;/span&gt;&lt;br&gt;</source>
        <translation>&lt;br&gt;&lt;span style=&apos;color:#808080;&apos;&gt;[終了コード %1]&lt;/span&gt;&lt;br&gt;</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Terminal — %1</source>
        <translation>ターミナル — %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;span style=&apos;color:#4EC9B0;&apos;&gt;Notepatra Terminal&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#4EC9B0;&apos;&gt;Notepatra ターミナル&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;span style=&apos;color:#808080;&apos;&gt;Shell: &lt;b&gt;%1&lt;/b&gt; &amp;nbsp; · &amp;nbsp; %2&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#808080;&apos;&gt;シェル: &lt;b&gt;%1&lt;/b&gt; &amp;nbsp; · &amp;nbsp; %2&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&lt;span style=&apos;color:#808080;&apos;&gt;Type commands below. cd, clear, and any %1 syntax work.&lt;/span&gt;
</source>
        <extracomment>%1 = shell name (bash, zsh, pwsh...); &quot;cd&quot; and &quot;clear&quot; are commands, keep them</extracomment>
        <translation>&lt;span style=&apos;color:#808080;&apos;&gt;下にコマンドを入力してください。cd、clear、および %1 の任意の構文が使えます。&lt;/span&gt;
</translation>
    </message>
    <message>
        <location line="+125"/>
        <source>&lt;span style=&apos;color:#F44747;&apos;&gt;cd: %1: No such directory&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#F44747;&apos;&gt;cd: %1: そのようなディレクトリはありません&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>&lt;span style=&apos;color:#F2C14E;&apos;&gt;⚠ &lt;b&gt;%1&lt;/b&gt; is interactive — opening in a system console window.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#F2C14E;&apos;&gt;⚠ &lt;b&gt;%1&lt;/b&gt; は対話型です — システムのコンソールウィンドウで開きます。&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;span style=&apos;color:#F44747;&apos;&gt;Could not start cmd.exe.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#F44747;&apos;&gt;cmd.exe を起動できませんでした。&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&lt;span style=&apos;color:#F44747;&apos;&gt;`script` not found — install util-linux to run interactive CLIs inline.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#F44747;&apos;&gt;`script` が見つかりません — 対話型の CLI をインラインで実行するには util-linux をインストールしてください。&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>&lt;span style=&apos;color:#4EC9B0;&apos;&gt;▶ %1 running — type below to send input, press Stop to end it&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#4EC9B0;&apos;&gt;▶ %1 を実行中 — 下に入力すると入力として送信されます。終了するには [停止] を押してください&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>&lt;span style=&apos;color:#F2C14E;&apos;&gt;⚠ &lt;b&gt;%1&lt;/b&gt; is a fullscreen TTY app — opening in your system terminal.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#F2C14E;&apos;&gt;⚠ &lt;b&gt;%1&lt;/b&gt; は全画面の TTY アプリです — システムのターミナルで開きます。&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;span style=&apos;color:#F44747;&apos;&gt;No terminal emulator found on PATH.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#F44747;&apos;&gt;PATH にターミナルエミュレーターが見つかりません。&lt;/span&gt;</translation>
    </message>
</context>
<context>
    <name>TypingComposer</name>
    <message>
        <location filename="../src/typing_composer.cpp" line="+269"/>
        <source>You are typing:</source>
        <extracomment>Typing popup header, followed by the Latin letters typed so far.</extracomment>
        <translation>入力中:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Space: pick  ·  Up/Down: choose  ·  Esc: keep Latin</source>
        <extracomment>Typing popup footer: the keys that choose a candidate.</extracomment>
        <translation>Space: 確定  ·  上下キー: 選択  ·  Esc: ラテン文字のまま</translation>
    </message>
</context>
<context>
    <name>Updater</name>
    <message>
        <location filename="../src/updater.cpp" line="+339"/>
        <source>Downloading — %1 / %2 MB</source>
        <translation>ダウンロード中 — %1 / %2 MB</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Downloading — %1 MB</source>
        <translation>ダウンロード中 — %1 MB</translation>
    </message>
    <message>
        <location line="+53"/>
        <source>Launch Installer</source>
        <translation>インストーラーを起動</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not launch the installer:
%1

The file has been downloaded and verified. You can run it manually.</source>
        <translation>インストーラーを起動できませんでした:
%1

ファイルはダウンロードされ、検証済みです。手動で実行できます。</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Open DMG</source>
        <translation>DMG を開く</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not open the disk image.
It has been downloaded to:
%1</source>
        <translation>ディスクイメージを開けませんでした。
ダウンロード先:
%1</translation>
    </message>
    <message>
        <location line="+40"/>
        <source>Notepatra could not tell how this copy was installed, so it will not guess which installer to use.</source>
        <translation>Notepatra はこのコピーのインストール方法を判別できなかったため、どのインストーラーを使うかを推測しません。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>This release has no %1 download, the kind of install this copy came from. Notepatra will not switch it to a different kind of install.</source>
        <translation>このリリースには、このコピーのインストール方法である %1 のダウンロードがありません。Notepatra は別のインストール方法に切り替えることはしません。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>No installer matching your platform was found in this release.</source>
        <translation>このリリースには、お使いのプラットフォームに対応するインストーラーが見つかりませんでした。</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+21"/>
        <location line="+13"/>
        <source>Update</source>
        <translation>更新</translation>
    </message>
    <message>
        <location line="-33"/>
        <source>%1 Opening the release page so you can pick a download manually.

Your current installation is untouched.</source>
        <translation>%1 手動でダウンロードを選べるよう、リリースページを開きます。

現在のインストールは変更されていません。</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>This release does not publish a SHA256SUMS file, so we cannot verify the download. Opening the release page so you can download + verify manually.

Your current installation is untouched.</source>
        <translation>このリリースには SHA256SUMS ファイルが公開されていないため、ダウンロードを検証できません。手動でダウンロードして検証できるよう、リリースページを開きます。

現在のインストールは変更されていません。</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Could not locate a writable Downloads folder. Aborting.

Your current installation is untouched.</source>
        <translation>書き込み可能なダウンロードフォルダーが見つかりませんでした。中止します。

現在のインストールは変更されていません。</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Downloading Notepatra %1</source>
        <translation>Notepatra %1 をダウンロードしています</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Starting download…</source>
        <translation>ダウンロードを開始しています…</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Cancel</source>
        <translation>キャンセル</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Download Failed</source>
        <translation>ダウンロードに失敗しました</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The download did not complete. Your current installation is untouched.

You can try again later.</source>
        <translation>ダウンロードが完了しませんでした。現在のインストールは変更されていません。

しばらくしてからもう一度お試しください。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Verifying checksum…</source>
        <translation>チェックサムを検証しています…</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Checksum Unreachable</source>
        <translation>チェックサムを取得できません</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not download the SHA256SUMS file. Refusing to install an unverified download.

Your current installation is untouched.</source>
        <translation>SHA256SUMS ファイルをダウンロードできませんでした。検証されていないダウンロードはインストールしません。

現在のインストールは変更されていません。</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Checksum Missing</source>
        <translation>チェックサムがありません</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The SHA256SUMS file does not list %1. Refusing to install an unverified download.

Your current installation is untouched.</source>
        <translation>SHA256SUMS ファイルに %1 が記載されていません。検証されていないダウンロードはインストールしません。

現在のインストールは変更されていません。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Checksum Mismatch</source>
        <translation>チェックサムが一致しません</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The download does not match the expected SHA-256. It may have been corrupted in transit.

Expected: %1
Actual:&amp;nbsp;&amp;nbsp; %2

The download has been deleted. Your current installation is untouched.</source>
        <translation>ダウンロードしたファイルが期待される SHA-256 と一致しません。転送中に破損した可能性があります。

期待値: %1
実際の値:&amp;nbsp;&amp;nbsp; %2

ダウンロードしたファイルは削除されました。現在のインストールは変更されていません。</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>Verifying signature…</source>
        <translation>署名を検証しています…</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Signature Verification Failed</source>
        <translation>署名の検証に失敗しました</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;b&gt;Cosign signature verification failed.&lt;/b&gt;&lt;br&gt;&lt;br&gt;The downloaded file (&lt;code&gt;%1&lt;/code&gt;) does not appear to be a legitimate signed build of Notepatra %2. Refusing to install.&lt;br&gt;&lt;br&gt;The download has been deleted. Your current installation is untouched.&lt;br&gt;&lt;br&gt;&lt;small&gt;cosign stderr: %3&lt;/small&gt;</source>
        <translation>&lt;b&gt;Cosign 署名の検証に失敗しました。&lt;/b&gt;&lt;br&gt;&lt;br&gt;ダウンロードしたファイル (&lt;code&gt;%1&lt;/code&gt;) は、Notepatra %2 の正規の署名付きビルドではないようです。インストールを中止します。&lt;br&gt;&lt;br&gt;ダウンロードしたファイルは削除されました。現在のインストールは変更されていません。&lt;br&gt;&lt;br&gt;&lt;small&gt;cosign の stderr: %3&lt;/small&gt;</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>Rename Failed</source>
        <translation>名前の変更に失敗しました</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not finalize the download file. Your current installation is untouched.</source>
        <translation>ダウンロードしたファイルを確定できませんでした。現在のインストールは変更されていません。</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>&lt;b&gt;Download verified.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1 has been saved to your Downloads folder:&lt;br&gt;&lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;We&apos;ll open the folder. Close Notepatra, then unpack the zip over the folder this copy runs from:&lt;br&gt;&lt;code&gt;%3&lt;/code&gt;&lt;br&gt;&lt;br&gt;Your current installation is untouched until you do.</source>
        <translation>&lt;b&gt;ダウンロードを検証しました。&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1 をダウンロードフォルダーに保存しました:&lt;br&gt;&lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;フォルダーを開きます。Notepatra を閉じてから、このコピーを実行しているフォルダーに zip を展開して上書きしてください:&lt;br&gt;&lt;code&gt;%3&lt;/code&gt;&lt;br&gt;&lt;br&gt;そうするまで、現在のインストールは変更されません。</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>&lt;b&gt;Download verified.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1 is ready to install.&lt;br&gt;&lt;br&gt;&lt;b&gt;This running copy of Notepatra will close now&lt;/b&gt; so the installer can replace it — otherwise Windows will refuse with &amp;ldquo;app already running.&amp;rdquo; Make sure you&apos;ve saved any open files before continuing.&lt;br&gt;&lt;br&gt;The installer launches immediately after; Windows will ask for permission — accept it to complete the install.</source>
        <translation>&lt;b&gt;ダウンロードを検証しました。&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1 をインストールする準備ができました。&lt;br&gt;&lt;br&gt;&lt;b&gt;インストーラーがこのコピーを置き換えられるよう、実行中のこの Notepatra は今すぐ終了します&lt;/b&gt; — そうしないと、Windows が「アプリは既に実行中です」として拒否します。続行する前に、開いているファイルを保存してください。&lt;br&gt;&lt;br&gt;その直後にインストーラーが起動します。Windows がアクセス許可を求めるので、許可してインストールを完了してください。</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>&lt;b&gt;Download verified.&lt;/b&gt;&lt;br&gt;&lt;br&gt;The Notepatra %1 disk image will open in Finder. Drag Notepatra.app into your Applications folder to replace the current version.&lt;br&gt;&lt;br&gt;Your current installation is untouched until you drop the new one in.</source>
        <translation>&lt;b&gt;ダウンロードを検証しました。&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1 のディスクイメージが Finder で開きます。Notepatra.app をアプリケーションフォルダーにドラッグして、現在のバージョンと置き換えてください。&lt;br&gt;&lt;br&gt;新しいものをドロップするまで、現在のインストールは変更されません。</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>&lt;b&gt;Download verified.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1 has been saved to your Downloads folder:&lt;br&gt;&lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;We&apos;ll open the folder so you can move the new AppImage into place (e.g. replace your existing &lt;code&gt;~/.local/bin/notepatra&lt;/code&gt; or wherever you keep it). Don&apos;t forget &lt;code&gt;chmod +x&lt;/code&gt; if your file manager strips the executable bit. Your current installation is untouched.</source>
        <translation>&lt;b&gt;ダウンロードを検証しました。&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1 をダウンロードフォルダーに保存しました:&lt;br&gt;&lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;新しい AppImage を所定の場所に移動できるよう、フォルダーを開きます (例: 既存の &lt;code&gt;~/.local/bin/notepatra&lt;/code&gt; など、保存している場所のファイルと置き換えます)。ファイルマネージャーが実行権限を外した場合は、&lt;code&gt;chmod +x&lt;/code&gt; を忘れないでください。現在のインストールは変更されていません。</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>&lt;b&gt;Download verified.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1 has been saved to your Downloads folder:&lt;br&gt;&lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;We&apos;ll open the folder so you can extract the tarball and replace the existing &lt;code&gt;notepatra&lt;/code&gt; binary (typically &lt;code&gt;~/.local/bin/notepatra&lt;/code&gt; if you used the install script, or &lt;code&gt;/usr/local/bin/notepatra&lt;/code&gt; for a system-wide install). Example: &lt;code&gt;tar xzf %3 &amp;amp;&amp;amp; mv notepatra ~/.local/bin/&lt;/code&gt;. Your current installation is untouched.</source>
        <extracomment>%1 = version tag, %2 = downloaded file path, %3 = downloaded file name.</extracomment>
        <translation>&lt;b&gt;ダウンロードを検証しました。&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1 をダウンロードフォルダーに保存しました:&lt;br&gt;&lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;tarball を展開して既存の &lt;code&gt;notepatra&lt;/code&gt; バイナリ (インストールスクリプトを使った場合は通常 &lt;code&gt;~/.local/bin/notepatra&lt;/code&gt;、システム全体にインストールした場合は &lt;code&gt;/usr/local/bin/notepatra&lt;/code&gt;) と置き換えられるよう、フォルダーを開きます。例: &lt;code&gt;tar xzf %3 &amp;amp;&amp;amp; mv notepatra ~/.local/bin/&lt;/code&gt;。現在のインストールは変更されていません。</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>&lt;b&gt;Download verified.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1 has been saved to your Downloads folder:&lt;br&gt;&lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;We&apos;ll open the folder so you can open the downloaded file and replace your current Notepatra installation with its contents. Your current installation is untouched.</source>
        <translation>&lt;b&gt;ダウンロードを検証しました。&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1 をダウンロードフォルダーに保存しました:&lt;br&gt;&lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;ダウンロードしたファイルを開き、その内容で現在の Notepatra のインストールを置き換えられるよう、フォルダーを開きます。現在のインストールは変更されていません。</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Ready to Install</source>
        <translation>インストールの準備完了</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Close Notepatra &amp;&amp; Install</source>
        <translation>Notepatra を終了 &amp;&amp; インストール</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Continue</source>
        <translation>続行</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Keep file, do it later</source>
        <translation>ファイルを保持して後で行う</translation>
    </message>
</context>
<context>
    <name>VegaChartRenderer</name>
    <message>
        <location filename="../src/charts/vega_chart_renderer.cpp" line="+235"/>
        <source>WebEngine page failed to load</source>
        <translation>WebEngine のページを読み込めませんでした</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Web view not initialised</source>
        <translation>Web ビューが初期化されていません</translation>
    </message>
    <message>
        <location line="+217"/>
        <source>Inline Vega-Lite charts aren&apos;t available in the macOS build</source>
        <translation>インラインの Vega-Lite グラフは macOS ビルドでは使用できません</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Inline Vega-Lite charts need the Full build (Linux / Windows)</source>
        <translation>インラインの Vega-Lite グラフには Full ビルド (Linux / Windows) が必要です</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Inline Vega-Lite charts aren&apos;t available on macOS (no Apple-Silicon Qt5 WebEngine). Use the View JSON instead button, or a native ```chart block — those render on every platform.</source>
        <translation>インラインの Vega-Lite グラフは macOS では使用できません (Apple Silicon 向けの Qt5 WebEngine がないため)。[代わりに JSON を表示] ボタンを使うか、ネイティブの ```chart ブロックを使ってください — これらはすべてのプラットフォームで描画されます。</translation>
    </message>
    <message>
        <source>Inline Vega-Lite charts aren&apos;t available on macOS (no Apple-Silicon Qt5 WebEngine). Use View JSON, or a native ```chart block — those render on every platform.</source>
        <translation type="vanished">インラインの Vega-Lite グラフは macOS では使用できません (Apple Silicon 向けの Qt5 WebEngine がないため)。[JSON を表示] を使うか、ネイティブの ```chart ブロックを使ってください — これらはすべてのプラットフォームで描画されます。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Available in the Full build (Linux &amp; Windows) — swap your Lite binary for the Full download to render charts.</source>
        <translation>Full ビルド (Linux と Windows) で利用できます — グラフを描画するには、Lite バイナリを Full のダウンロードと置き換えてください。</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Install charts pack</source>
        <translation>グラフパックをインストール</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>View JSON instead</source>
        <translation>代わりに JSON を表示</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>JSON shown below</source>
        <translation>下に JSON を表示しています</translation>
    </message>
</context>
<context>
    <name>VirtualKeyboard</name>
    <message>
        <location filename="../src/vkeyboard.cpp" line="+264"/>
        <source>Keys</source>
        <translation>キー</translation>
    </message>
    <message>
        <location line="+63"/>
        <location line="+46"/>
        <source>Quick insert:</source>
        <translation>クイック挿入:</translation>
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
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Space</translation>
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
        <translation>スクリーンキーボード</translation>
    </message>
    <message>
        <location line="-1019"/>
        <source>Drag to move · resize from the corner</source>
        <translation>ドラッグで移動 · 角からサイズを変更</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Transparent</source>
        <translation>透過</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Let the editor show through the floating keyboard</source>
        <translation>フローティングキーボードを透かしてエディターを表示</translation>
    </message>
    <message>
        <location line="+7"/>
        <location line="+1"/>
        <source>Opacity</source>
        <translation>不透明度</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Layout</source>
        <translation>キー配列</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Click with the mouse</source>
        <translation>マウスでクリック</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Type on your keyboard</source>
        <translation>キーボードで入力</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Each key you press on your own keyboard types the key in the same place on this layout. Shortcuts with Ctrl, Alt or Cmd work as usual.</source>
        <translation>手元のキーボードで押したキーは、この配列の同じ位置にあるキーとして入力されます。Ctrl、Alt、Cmd を使うショートカットは通常どおり動作します。</translation>
    </message>
    <message>
        <location line="+15"/>
        <location line="+1"/>
        <source>Close the keyboard</source>
        <translation>キーボードを閉じる</translation>
    </message>
    <message>
        <location line="+247"/>
        <source>Float</source>
        <translation>フローティング</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Dock at bottom</source>
        <translation>下部にドッキング</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Undock into a window you can move</source>
        <translation>ドッキングを解除して移動できるウィンドウにする</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Dock the keyboard at the bottom of the window</source>
        <translation>キーボードをウィンドウの下部にドッキング</translation>
    </message>
    <message>
        <location line="+161"/>
        <source>Key pressed: %1</source>
        <translation>押されたキー: %1</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Click a text field first</source>
        <translation>先にテキストフィールドをクリックしてください</translation>
    </message>
    <message>
        <location line="+384"/>
        <source>On-Screen Keyboard (%1)</source>
        <extracomment>Tooltip of the keyboard button in the status bar and in dialogs; %1 = its shortcut.</extracomment>
        <translation>スクリーンキーボード (%1)</translation>
    </message>
</context>
<context>
    <name>WelcomeWidget</name>
    <message>
        <location filename="../src/welcome.cpp" line="+239"/>
        <source>Welcome to Notepatra</source>
        <translation>Notepatra へようこそ</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>A native C++/Rust code editor with local-first AI (cloud-optional). Built for the AI era — free forever, no telemetry, no mandatory API key*.</source>
        <translation>ローカル優先の AI (クラウドは任意) を備えたネイティブ C++/Rust コードエディター。AI 時代のために作られ、永久に無料、テレメトリなし、必須の APIキーもありません*。</translation>
    </message>
    <message>
        <source>* You can opt into cloud LLMs (OpenAI / OpenRouter / etc.) via Settings → AI; those requests leave your machine if you do.</source>
        <translation type="vanished">* [設定] → [AI] でクラウドの LLM (OpenAI / OpenRouter など) をオプトインで利用することもできます。その場合、リクエストはマシンの外に送信されます。</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>* You can opt into cloud LLMs (OpenAI / OpenRouter / etc.) in the AI panel; those requests leave your machine if you do.</source>
        <translation>* AI パネルでクラウドの LLM (OpenAI / OpenRouter など) をオプトインで利用することもできます。その場合、リクエストはマシンの外に送信されます。</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>  New file</source>
        <translation>  新規ファイル</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>  Open file…</source>
        <translation>  ファイルを開く…</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>  Open folder…</source>
        <translation>  フォルダーを開く…</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Recent files</source>
        <translation>最近使ったファイル</translation>
    </message>
    <message>
        <location line="+107"/>
        <source>Everything built-in — no plugins to install</source>
        <translation>すべて組み込み済み — インストールするプラグインは不要</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Project Search (%1)</source>
        <translation>プロジェクト検索 (%1)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Lightning-fast recursive search across file names AND contents. Any size, any language. Exact line:col coordinates — double-click a match to jump the caret to the exact character.</source>
        <translation>ファイル名と内容の両方を、非常に高速に再帰検索します。サイズも言語も問いません。正確な 行:列 の位置 — 一致箇所をダブルクリックすると、その文字位置にカーソルが移動します。</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+117"/>
        <source>AI Assistant</source>
        <translation>AIアシスタント</translation>
    </message>
    <message>
        <location line="-116"/>
        <source>Local-first AI — Ollama · llama.cpp (GGUF) · LM Studio · any OpenAI-compatible server. Cloud backends optional: OpenRouter, OpenAI, Azure, Ollama Cloud. Explain · Find Bugs · Refactor · Tests. Zero telemetry.</source>
        <translation>ローカル優先の AI — Ollama · llama.cpp (GGUF) · LM Studio · 任意の OpenAI 互換サーバー。クラウドのバックエンドは任意: OpenRouter、OpenAI、Azure、Ollama Cloud。説明 · バグを探す · リファクタリング · テスト。テレメトリは一切なし。</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+115"/>
        <source>Terminal</source>
        <translation>ターミナル</translation>
    </message>
    <message>
        <location line="-114"/>
        <source>Built-in shell tab. Run git, npm, make, cargo — without leaving the editor.</source>
        <translation>組み込みのシェルタブ。エディターを離れずに git、npm、make、cargo を実行できます。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Compare</source>
        <translation>比較</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Word-level diff with red/green intra-line highlighting. Pick any two tabs or any file on disk.</source>
        <translation>単語単位の差分と、行内の赤/緑の強調表示。任意の 2 つのタブ、またはディスク上の任意のファイルを選べます。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>JSON Tools</source>
        <translation>JSONツール</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Format · Minify · Fix + Format · AI Fix. Fixes trailing commas, unquoted keys, single quotes; says where anything else is wrong.</source>
        <translation>整形 · 圧縮 · 修正 + 整形 · AI修正。末尾のカンマ、引用符のないキー、一重引用符を修正し、それ以外の問題は場所を示します。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>HTML Tools</source>
        <translation>HTMLツール</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Format with configurable indent, minify, check structure, AI Fix suggestions.</source>
        <translation>インデントを設定できる整形、圧縮、構造のチェック、AI修正の提案。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>SQL Formatter</source>
        <translation>SQLフォーマッター</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>T-SQL · PL/SQL · MySQL · PostgreSQL · SQLite. UPPERCASE/lowercase keywords, custom indent.</source>
        <translation>T-SQL · PL/SQL · MySQL · PostgreSQL · SQLite。キーワードの大文字/小文字、カスタムインデント。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Bracket Tools</source>
        <translation>かっこツール</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Checks for mismatched brackets / braces / parens. Auto-fix + AI Fix for anything the parser can&apos;t repair.</source>
        <translation>角かっこ / 波かっこ / 丸かっこの不一致をチェックします。自動修正に加え、パーサーで修復できないものには AI修正を使えます。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>REST Client</source>
        <translation>RESTクライアント</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Built-in HTTP request tester. Pretty-prints JSON responses. Import curl commands.</source>
        <translation>組み込みの HTTP リクエストテスター。JSON のレスポンスを整形して表示します。curl コマンドをインポートできます。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Noter (%1)</source>
        <translation>Noter 会議メモ (%1)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Meeting notes. AI Extract pulls a summary + action items; reminders fire while Notepatra runs (Noter tab not required), all in a central Reminders list. Local-first, no bots.</source>
        <translation>会議メモ。AI 抽出で要約とアクション項目を取り出し、リマインダーは Notepatra の実行中に通知され (Noter タブを開く必要はありません)、すべて中央のリマインダー一覧で管理できます。ローカル優先で、ボットはありません。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Password Generator</source>
        <translation>パスワード生成ツール</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Random passwords, word passphrases and SSH key pairs (Ed25519 / ECDSA / RSA) from the OS random source, with a real entropy readout. Fully offline · nothing written to disk unless you save a key · the clipboard clears itself after 30 seconds.</source>
        <translation>OS の乱数源から、ランダムなパスワード、単語のパスフレーズ、SSH 鍵ペア (Ed25519 / ECDSA / RSA) を生成し、実際のエントロピーを表示します。完全にオフライン · 鍵を保存しない限りディスクには何も書き込まれません · クリップボードは 30 秒後に自動的に消去されます。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Preview Pane (%1)</source>
        <translation>プレビューペイン (%1)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Live Markdown and HTML preview beside the editor, a read-only Jupyter .ipynb viewer, and SQL notebook cells (split on &quot;-- %%&quot; lines) you run one at a time with %1.</source>
        <extracomment>%1 = a keyboard shortcut; &quot;-- %%&quot; is literal SQL notebook cell syntax, keep it.</extracomment>
        <translation>エディターの横での Markdown と HTML のライブプレビュー、読み取り専用の Jupyter .ipynb ビューアー、そして %1 で 1 つずつ実行する SQL ノートブックのセル (&quot;-- %%&quot; 行で分割)。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Data Analyst</source>
        <translation>データ分析</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The Data mode of the AI dock: ask about your CSV files and saved database connections in plain words and get answers with charts inline. Add sources with Manage Connections…</source>
        <translation>AIドックのデータモード: CSV ファイルや保存済みのデータベース接続について普通の言葉で質問すると、グラフ付きの回答がインラインで得られます。ソースは [接続の管理…] で追加します。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Diagram</source>
        <translation>ダイアグラム</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Write flow charts, ER diagrams and system designs as .npd text with a live canvas beside it. AI Generate, Mermaid import, PNG and PDF export. Tools › Diagram.</source>
        <translation>フローチャート、ER図、システム設計を .npd テキストで書き、横にライブキャンバスを表示します。AI 生成、Mermaid のインポート、PNG と PDF のエクスポート。ツール › ダイアグラム。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The notepatra-mcp sidecar lets Claude Desktop and other MCP clients read and edit your open tabs, local only. Every write waits for your Approve in this window. Click for the setup guide.</source>
        <translation>notepatra-mcp サイドカーを使うと、Claude Desktop などの MCP クライアントが、開いているタブをローカルでのみ読み取り、編集できます。書き込みはすべて、このウィンドウでの承認を待ちます。クリックするとセットアップガイドを表示します。</translation>
    </message>
    <message>
        <location line="+47"/>
        <source>Essential keyboard shortcuts</source>
        <translation>主なキーボードショートカット</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>New file</source>
        <translation>新規ファイル</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open file</source>
        <translation>ファイルを開く</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save</source>
        <translation>保存</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save As…</source>
        <translation>名前を付けて保存…</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save All</source>
        <translation>すべて保存</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close tab</source>
        <translation>タブを閉じる</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find</source>
        <translation>検索</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Replace</source>
        <translation>置換</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Go to line</source>
        <translation>指定行へ移動</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Duplicate line</source>
        <translation>行を複製</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle comment</source>
        <translation>コメントの切り替え</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Jump to matching brace</source>
        <translation>対応するかっこへ移動</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find next / previous</source>
        <translation>次を検索 / 前を検索</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Fold all</source>
        <translation>すべて折りたたむ</translation>
    </message>
    <message>
        <location line="+44"/>
        <source>Tip: run &lt;code&gt;ollama pull qwen2.5-coder:3b&lt;/code&gt; for a local AI Assistant. With Ollama, your code stays on your machine. Cloud backends (OpenAI, OpenRouter, Azure, Ollama Cloud) are available too — opt-in.</source>
        <translation>ヒント: ローカルの AIアシスタントを使うには &lt;code&gt;ollama pull qwen2.5-coder:3b&lt;/code&gt; を実行してください。Ollama なら、コードはマシンの外に出ません。クラウドのバックエンド (OpenAI、OpenRouter、Azure、Ollama Cloud) もオプトインで利用できます。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Don&apos;t show this tab on startup</source>
        <translation>起動時にこのタブを表示しない</translation>
    </message>
</context>
<context>
    <name>main</name>
    <message>
        <location filename="../src/main.cpp" line="+592"/>
        <source>Another Notepatra is running but not responding — opened a temporary window; your saved session is untouched.</source>
        <translation>別の Notepatra が実行中ですが応答していません — 一時的なウィンドウを開きました。保存済みのセッションは変更されていません。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Notepatra closed unexpectedly last time.</source>
        <translation>前回、Notepatra は予期せず終了しました。</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Could not open: %1 (not found or not a file)</source>
        <extracomment>%1 is a comma-separated list of the file paths given on the command line</extracomment>
        <translation>開けませんでした: %1 (見つからないか、ファイルではありません)</translation>
    </message>
</context>
</TS>
