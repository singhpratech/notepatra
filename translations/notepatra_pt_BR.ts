<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="pt_BR" sourcelanguage="en">
<context>
    <name>AIPanel</name>
    <message>
        <location filename="../src/aipanel.cpp" line="+404"/>
        <source>&lt;div style=&apos;float:right;&apos;&gt;&lt;a href=&apos;copy-code://message/%1/block/%2&apos; style=&apos;color:#4EC9B0;font-size:10px;font-weight:600;text-decoration:none;padding:2px 8px;border-radius:8px;background:rgba(78,201,176,0.15);&apos;&gt;⧉ Copy code&lt;/a&gt;&lt;/div&gt;</source>
        <translation>&lt;div style=&apos;float:right;&apos;&gt;&lt;a href=&apos;copy-code://message/%1/block/%2&apos; style=&apos;color:#4EC9B0;font-size:10px;font-weight:600;text-decoration:none;padding:2px 8px;border-radius:8px;background:rgba(78,201,176,0.15);&apos;&gt;⧉ Copiar código&lt;/a&gt;&lt;/div&gt;</translation>
    </message>
    <message>
        <location line="+330"/>
        <source>Expand the AI panel to take the full window. Click again to restore. (F11)</source>
        <translation>Expandir o painel da IA para ocupar a janela inteira. Clique de novo para restaurar. (F11)</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Close the AI dock (session stays — press Reset to clear chat)</source>
        <translation>Fechar o painel da IA (a sessão continua — clique em Redefinir para limpar o chat)</translation>
    </message>
    <message>
        <location line="+70"/>
        <source>Local Ollama daemon · 11434</source>
        <translation>Daemon local do Ollama · 11434</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Hosted Ollama models · gpt-oss:120b · qwen3-coder:480b · deepseek-v3.1:671b</source>
        <translation>Modelos Ollama hospedados · gpt-oss:120b · qwen3-coder:480b · deepseek-v3.1:671b</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Self-hosted GGUF · llama-server on 8080</source>
        <translation>GGUF auto-hospedado · llama-server na porta 8080</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>367 models routed across providers · paste OpenRouter key in Settings</source>
        <translation>367 modelos roteados entre provedores · cole a chave do OpenRouter nas Configurações</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>OpenAI direct · GPT-4o / GPT-5 / o-series</source>
        <translation>OpenAI direto · GPT-4o / GPT-5 / série o</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Azure OpenAI · enterprise Azure resource + deployment</source>
        <translation>Azure OpenAI · recurso Azure corporativo + implantação</translation>
    </message>
    <message>
        <location line="+129"/>
        <source>⚠ No %1 API key saved. Click &lt;b&gt;⚙ Settings&lt;/b&gt; next to the model dropdown to add one — both OpenRouter and OpenAI keys can be saved side by side.</source>
        <extracomment>%1 = AI provider name (OpenRouter, OpenAI, ...)</extracomment>
        <translation>⚠ Nenhuma chave de API do %1 salva. Clique em &lt;b&gt;⚙ Configurações&lt;/b&gt; ao lado da lista de modelos para adicionar uma — as chaves do OpenRouter e da OpenAI podem ser salvas lado a lado.</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>✓ %1 connected · key %2 · click &lt;b&gt;⚙&lt;/b&gt; to change or remove</source>
        <extracomment>%1 = AI provider name, %2 = masked API key</extracomment>
        <translation>✓ %1 conectado · chave %2 · clique em &lt;b&gt;⚙&lt;/b&gt; para alterar ou remover</translation>
    </message>
    <message>
        <location line="+48"/>
        <source>type to search (e.g. claude · xai · gpt · gemini)</source>
        <translation>digite para pesquisar (ex.: claude · xai · gpt · gemini)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Refresh model list from the selected backend</source>
        <translation>Atualizar a lista de modelos do back-end selecionado</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>⚙ Settings</source>
        <translation>⚙ Configurações</translation>
    </message>
    <message>
        <source>AI Settings — manage OpenRouter / OpenAI keys</source>
        <translation type="vanished">Configurações de IA — gerenciar chaves do OpenRouter / OpenAI</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Reset</source>
        <translation>Redefinir</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Reset the AI Assistant session</source>
        <translation>Redefinir a sessão do Assistente de IA</translation>
    </message>
    <message>
        <location line="+57"/>
        <source>Chat</source>
        <comment>AI mode</comment>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Chat</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>General chat assistant — explain code, brainstorm, ask anything. Default mode. No agentic file edits, no DB tools.</source>
        <translation>Assistente de chat geral — explica código, ajuda a ter ideias, responde qualquer pergunta. Modo padrão. Sem edição de arquivos por agente, sem ferramentas de banco de dados.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Coding</source>
        <comment>AI mode</comment>
        <translation>Programação</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Coding Agent — full agentic mode: read/write files, search workspace, apply diffs, run shell commands. Returns code, applies changes.</source>
        <translation>Agente de programação — modo agente completo: lê/grava arquivos, pesquisa o espaço de trabalho, aplica diffs, executa comandos de shell. Retorna código, aplica alterações.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Data</source>
        <comment>AI mode</comment>
        <translation>Dados</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Data Analyst — query CSVs and saved DB connections, generate charts inline. Best with capable models (banner appears if a smaller model is loaded).</source>
        <translation>Analista de dados — consulta CSVs e conexões de banco de dados salvas, gera gráficos no chat. Melhor com modelos capazes (um aviso aparece se um modelo menor estiver carregado).</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Think</source>
        <comment>checkbox: show the model&apos;s reasoning</comment>
        <translation>Pensar</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+91"/>
        <source>Show the model&apos;s reasoning blocks (Qwen3, DeepSeek-R1). Off = faster, cleaner answers. On = see how the model thinks.</source>
        <translation>Mostrar os blocos de raciocínio do modelo (Qwen3, DeepSeek-R1). Desligado = respostas mais rápidas e limpas. Ligado = veja como o modelo pensa.</translation>
    </message>
    <message>
        <location line="-82"/>
        <location line="+12"/>
        <source>Auto-attach open file</source>
        <translation>Anexar arquivo aberto automaticamente</translation>
    </message>
    <message>
        <location line="-1"/>
        <source>Auto-attaching open file</source>
        <translation>Anexando o arquivo aberto automaticamente</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>ON — the AI can see your currently-open file (path, language, and content) and any other open editor tabs. Click to revoke.</source>
        <translation>LIGADO — a IA pode ver o arquivo aberto no momento (caminho, linguagem e conteúdo) e as demais abas abertas do editor. Clique para revogar.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>OFF — your open file is not attached to your messages, and the AI is not told which file is open. With a workspace folder open and a model that supports tools, it can still read files in that folder with its read tools when it needs to. Click to attach the open file automatically.</source>
        <translation>DESLIGADO — o arquivo aberto não é anexado às suas mensagens, e a IA não é informada de qual arquivo está aberto. Com uma pasta de espaço de trabalho aberta e um modelo que suporta ferramentas, ela ainda pode ler arquivos dessa pasta com as ferramentas de leitura quando precisar. Clique para anexar o arquivo aberto automaticamente.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Open file is now attached to AI messages</source>
        <translation>O arquivo aberto agora é anexado às mensagens para a IA</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open file is no longer attached to AI messages</source>
        <translation>O arquivo aberto não é mais anexado às mensagens para a IA</translation>
    </message>
    <message>
        <location line="+41"/>
        <location line="+8337"/>
        <source>Coding Mode · e.g. Refactor this function / Add types / Translate to TypeScript</source>
        <translation>Modo Programação · ex.: Refatore esta função / Adicione tipos / Traduza para TypeScript</translation>
    </message>
    <message>
        <location line="-8336"/>
        <location line="+8337"/>
        <source>Data Mode · e.g. summarize this CSV / show top 10 customers / chart revenue by month</source>
        <translation>Modo Dados · ex.: resuma este CSV / mostre os 10 maiores clientes / gráfico da receita por mês</translation>
    </message>
    <message>
        <location line="-8336"/>
        <location line="+8337"/>
        <source>Type a message and press Enter to send…</source>
        <translation>Digite uma mensagem e pressione Enter para enviar…</translation>
    </message>
    <message>
        <source>Disabled while Coding Mode is on — Coding Mode forces code-only output, so reasoning blocks would interfere with the [Apply] button paste. Switch to Chat or Data to use thinking mode.</source>
        <translation type="vanished">Desativado enquanto o modo Programação está ligado — o modo Programação força a saída somente de código, então os blocos de raciocínio atrapalhariam a colagem do botão [Apply]. Mude para Chat ou Dados para usar o modo de raciocínio.</translation>
    </message>
    <message>
        <location line="-8054"/>
        <source>Manage Connections…</source>
        <translation>Gerenciar conexões…</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Add, edit, and test database connections for the query_sql tool. SQLite ships built-in; install Qt SQL plugins for Postgres/MySQL/SQL Server.</source>
        <translation>Adicionar, editar e testar conexões de banco de dados para a ferramenta query_sql. O SQLite já vem incluído; instale os plugins Qt SQL para Postgres/MySQL/SQL Server.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Browse Schemas…</source>
        <translation>Explorar esquemas…</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Lazy-load tables/columns from any saved DB connection. Right-click a table to pin its schema for the next AI question.</source>
        <translation>Carregar sob demanda tabelas/colunas de qualquer conexão de banco de dados salva. Clique com o botão direito em uma tabela para fixar o esquema dela para a próxima pergunta à IA.</translation>
    </message>
    <message>
        <location line="+160"/>
        <location line="+128"/>
        <source>▸ Quick actions</source>
        <translation>▸ Ações rápidas</translation>
    </message>
    <message>
        <location line="-119"/>
        <source>Show/hide the 8 one-click prompt buttons (Explain · Find Bugs · Refactor · …) and the Insert / Replace / Copy apply row.</source>
        <translation>Mostrar/ocultar os 8 botões de prompt com um clique (Explicar · Encontrar bugs · Refatorar · …) e a linha de aplicação Inserir / Substituir / Copiar.</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Explain</source>
        <translation>Explicar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find Bugs</source>
        <translation>Encontrar bugs</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Refactor</source>
        <translation>Refatorar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Write Tests</source>
        <translation>Escrever testes</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Add Comments</source>
        <translation>Adicionar comentários</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Generate Docs</source>
        <translation>Gerar documentação</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Optimize</source>
        <translation>Otimizar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Translate</source>
        <comment>quick action: translate code to another language</comment>
        <translation>Traduzir</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Fix JSON</source>
        <translation>Corrigir JSON</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Fix HTML</source>
        <translation>Corrigir HTML</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Fix SQL</source>
        <translation>Corrigir SQL</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Strict minimal-change fix for the selection (or current file). Won&apos;t add fields, won&apos;t reformat, won&apos;t restructure.</source>
        <translation>Correção estrita com alteração mínima na seleção (ou no arquivo atual). Não adiciona campos, não reformata, não reestrutura.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Tip: For larger or repeated fixes, open Tools → JSON Tools (or HTML / SQL) — dedicated panel with side-by-side diff, regex-first repair, AI fallback.</source>
        <translation>Dica: para correções maiores ou repetidas, abra Ferramentas → Ferramentas JSON (ou HTML / SQL) — painel dedicado com diff lado a lado, reparo primeiro por regex e IA como alternativa.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Insert at Cursor</source>
        <translation>Inserir no cursor</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Replace Selection</source>
        <translation>Substituir seleção</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy</source>
        <translation>Copiar</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>▾ Quick actions</source>
        <translation>▾ Ações rápidas</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>Context:</source>
        <translation>Contexto:</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+1526"/>
        <source>none sent</source>
        <translation>nada enviado</translation>
    </message>
    <message>
        <location line="-1501"/>
        <source>Attach image, PDF, DOCX, PPTX, code, or any text file as context</source>
        <translation>Anexar imagem, PDF, DOCX, PPTX, código ou qualquer arquivo de texto como contexto</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Attach file</source>
        <translation>Anexar arquivo</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Speech to text</source>
        <translation>Fala para texto</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Ask anything about your code, or paste a snippet…</source>
        <translation>Pergunte qualquer coisa sobre o seu código ou cole um trecho…</translation>
    </message>
    <message>
        <location line="+138"/>
        <source>Send</source>
        <translation>Enviar</translation>
    </message>
    <message>
        <location line="+15"/>
        <location line="+8476"/>
        <source>Stop</source>
        <translation>Parar</translation>
    </message>
    <message>
        <location line="-8410"/>
        <source>Ask</source>
        <comment>AI segment: read-only</comment>
        <translation>Perguntar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Ask — read-only. The AI can read workspace files on demand but never writes to disk. Picks how the CURRENT conversation behaves; the Chat / Coding / Data buttons above pick the AI INTENT.</source>
        <translation>Perguntar — somente leitura. A IA pode ler arquivos do espaço de trabalho sob demanda, mas nunca grava no disco. Define como a conversa ATUAL se comporta; os botões Chat / Programação / Dados acima definem a INTENÇÃO da IA.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Compose</source>
        <comment>AI segment: review edits</comment>
        <translation>Compor</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Compose — tools enabled but write_file / apply_diff are forced to dry_run. Proposed edits land in the Edit Plan list (inline below the chat) for you to review + Apply.</source>
        <translation>Compor — ferramentas ativadas, mas write_file / apply_diff são forçadas a dry_run. As edições propostas vão para a lista do Plano de edição (abaixo do chat) para você revisar + aplicar.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Agent</source>
        <comment>AI segment: autonomous</comment>
        <translation>Agente</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Agent — the model runs tools in a loop. Reads run on their own; each write shows an Approve card before it touches disk.</source>
        <translation>Agente — o modelo executa ferramentas em loop. Leituras rodam sozinhas; cada gravação mostra um cartão Aprovar antes de tocar no disco.</translation>
    </message>
    <message>
        <location line="+204"/>
        <location line="+2850"/>
        <source>AI request failed.</source>
        <translation>A requisição à IA falhou.</translation>
    </message>
    <message>
        <location line="-2816"/>
        <source>● Loaded: %1</source>
        <extracomment>%1 = model name currently loaded in llama-server</extracomment>
        <translation>● Carregado: %1</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>— llama-server installed but not running · pick a GGUF below —</source>
        <translation>— llama-server instalado, mas não está em execução · escolha um GGUF abaixo —</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>— llama.cpp not installed · pick one to download a GGUF —</source>
        <translation>— llama.cpp não instalado · escolha um para baixar um GGUF —</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Tiny code model — fast on CPU. ~1 GB. Great default.</source>
        <translation>Modelo de código minúsculo — rápido na CPU. ~1 GB. Ótimo padrão.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Best small-model coding choice. ~4.7 GB.</source>
        <translation>Melhor opção de modelo pequeno para código. ~4,7 GB.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Excellent code model — needs 16 GB+ RAM. ~8.4 GB.</source>
        <translation>Excelente modelo de código — precisa de 16 GB+ de RAM. ~8,4 GB.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>General-purpose chat model from Alibaba.</source>
        <translation>Modelo de chat de uso geral da Alibaba.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Small, fast Meta model. ~2 GB. Good for short chats.</source>
        <translation>Modelo pequeno e rápido da Meta. ~2 GB. Bom para conversas curtas.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Capable mid-size Meta model. ~4.9 GB.</source>
        <translation>Modelo intermediário capaz da Meta. ~4,9 GB.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Microsoft&apos;s smart compact model. ~9 GB.</source>
        <translation>Modelo compacto e inteligente da Microsoft. ~9 GB.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Google&apos;s smallest Gemma — great on weak hardware. ~1.6 GB.</source>
        <translation>O menor Gemma do Google — ótimo em hardware fraco. ~1,6 GB.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Google&apos;s mid-size Gemma. ~5.8 GB.</source>
        <translation>Gemma intermediário do Google. ~5,8 GB.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Mistral&apos;s classic 7B chat model. ~4.4 GB.</source>
        <translation>O clássico modelo de chat 7B da Mistral. ~4,4 GB.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>MoE coding model — only 2.4B active params. ~10 GB.</source>
        <translation>Modelo de código MoE — apenas 2,4B parâmetros ativos. ~10 GB.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Compact code completion model. ~2 GB.</source>
        <translation>Modelo compacto de complemento de código. ~2 GB.</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>%1 · %2 · %3 GB / RAM
%4

GGUF URL: %5</source>
        <extracomment>%1 = model, %2 = parameter count, %3 = RAM range, %4 = description, %5 = download URL</extracomment>
        <translation>%1 · %2 · %3 GB / RAM
%4

URL do GGUF: %5</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>llama.cpp · loaded %1 · plus %2 catalog options below</source>
        <translation>llama.cpp · %1 carregado · mais %2 opções do catálogo abaixo</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>llama-server is installed but not running. Pick a GGUF below and run `llama-server -m &lt;file&gt;`, then click ↻.</source>
        <translation>O llama-server está instalado, mas não está em execução. Escolha um GGUF abaixo e execute `llama-server -m &lt;file&gt;`, depois clique em ↻.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>llama.cpp not installed. Install it (brew install llama.cpp · or build from github.com/ggml-org/llama.cpp), pick a GGUF below, and run `llama-server -m &lt;file&gt;`.</source>
        <translation>llama.cpp não instalado. Instale-o (brew install llama.cpp · ou compile a partir de github.com/ggml-org/llama.cpp), escolha um GGUF abaixo e execute `llama-server -m &lt;file&gt;`.</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>(loading OpenRouter catalog…)</source>
        <extracomment>AI panel model box while the OpenRouter model list loads.</extracomment>
        <translation>(carregando o catálogo do OpenRouter…)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>(loading OpenAI catalog…)</source>
        <translation>(carregando o catálogo da OpenAI…)</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>(no models installed)</source>
        <extracomment>AI panel model box: Ollama runs but has no models.</extracomment>
        <translation>(nenhum modelo instalado)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Ollama running but no models. Pull a small one: ollama pull qwen2.5-coder:3b</source>
        <translation>Ollama em execução, mas sem modelos. Baixe um pequeno: ollama pull qwen2.5-coder:3b</translation>
    </message>
    <message numerus="yes">
        <location line="+29"/>
        <source>Ollama: %n model(s) detected · using %1</source>
        <extracomment>%n = number of models, %1 = selected model</extracomment>
        <translation>
            <numerusform>Ollama: %n modelo detectado · usando %1</numerusform>
            <numerusform>Ollama: %n modelos detectados · usando %1</numerusform>
        </translation>
    </message>
    <message>
        <location line="+72"/>
        <source>Showing cached %1 catalog (%2 models, %3 h old). Click ↻ to refresh from %4 API.</source>
        <extracomment>%1 = provider, %2 = model count, %3 = age in hours, %4 = API host</extracomment>
        <translation>Mostrando o catálogo de %1 em cache (%2 modelos, de %3 h atrás). Clique em ↻ para atualizar pela API de %4.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>OpenRouter API unreachable — paste API key + click ↻, or type a custom model id (e.g. anthropic/claude-3.5-sonnet)</source>
        <translation>API do OpenRouter inacessível — cole a chave de API + clique em ↻, ou digite um ID de modelo personalizado (ex.: anthropic/claude-3.5-sonnet)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>OpenAI API unreachable — paste API key + click ↻, or type a custom model id (e.g. gpt-4o)</source>
        <translation>API da OpenAI inacessível — cole a chave de API + clique em ↻, ou digite um ID de modelo personalizado (ex.: gpt-4o)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>llama.cpp not running — pick a model below and run `llama-server -m &lt;file&gt;`</source>
        <translation>llama.cpp não está em execução — escolha um modelo abaixo e execute `llama-server -m &lt;file&gt;`</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>(Ollama offline)</source>
        <extracomment>AI panel model box: the Ollama server does not answer.</extracomment>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>(Ollama offline)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Run `ollama serve` (or start the Ollama app); then click ↻ to refresh</source>
        <translation>Execute `ollama serve` (ou abra o aplicativo Ollama); depois clique em ↻ para atualizar</translation>
    </message>
    <message>
        <location line="+159"/>
        <source>AI client not ready</source>
        <translation>Cliente de IA não está pronto</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Detecting Ollama models...</source>
        <translation>Detectando modelos do Ollama...</translation>
    </message>
    <message>
        <location line="+122"/>
        <source>could not open file</source>
        <translation>não foi possível abrir o arquivo</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>image format not recognised by Qt</source>
        <translation>formato de imagem não reconhecido pelo Qt</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>file is %1 KB — truncated to 100 KB</source>
        <translation>o arquivo tem %1 KB — truncado para 100 KB</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>pdftotext not installed (apt install poppler-utils)</source>
        <translation>pdftotext não instalado (apt install poppler-utils)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>PDF text extraction returned empty (scanned PDF?)</source>
        <translation>A extração de texto do PDF retornou vazio (PDF digitalizado?)</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>unzip not installed (apt install unzip)</source>
        <translation>unzip não instalado (apt install unzip)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>could not extract %1 from %2</source>
        <translation>não foi possível extrair %1 de %2</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>unsupported file kind: %1</source>
        <translation>tipo de arquivo não suportado: %1</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Attachment removed</source>
        <translation>Anexo removido</translation>
    </message>
    <message>
        <location line="+80"/>
        <source>Speech-to-text is still transcribing the last recording</source>
        <translation>A conversão de fala em texto ainda está transcrevendo a última gravação</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Stopping microphone capture…</source>
        <translation>Parando a captura do microfone…</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>STT unavailable: arecord not installed on this system</source>
        <translation>Fala para texto indisponível: o arecord não está instalado neste sistema</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+57"/>
        <source>STT unavailable: install local whisper CLI first</source>
        <translation>Fala para texto indisponível: instale primeiro a CLI local do whisper</translation>
    </message>
    <message>
        <location line="-51"/>
        <source>STT unavailable: no writable temp directory</source>
        <translation>Fala para texto indisponível: nenhum diretório temporário gravável</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>STT unavailable: could not start microphone recorder</source>
        <translation>Fala para texto indisponível: não foi possível iniciar o gravador do microfone</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Recording… click Stop to transcribe with local whisper</source>
        <translation>Gravando… clique em Parar para transcrever com o whisper local</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>STT recording failed or was too short</source>
        <translation>A gravação de fala para texto falhou ou foi curta demais</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Transcribing speech locally…</source>
        <translation>Transcrevendo a fala localmente…</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>STT unavailable: could not start whisper CLI</source>
        <translation>Fala para texto indisponível: não foi possível iniciar a CLI do whisper</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>STT transcription failed — whisper CLI did not return a transcript</source>
        <translation>A transcrição de fala falhou — a CLI do whisper não retornou uma transcrição</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>STT transcription returned empty text</source>
        <translation>A transcrição de fala retornou texto vazio</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>✓ Speech transcribed into the AI prompt box</source>
        <translation>✓ Fala transcrita na caixa de prompt da IA</translation>
    </message>
    <message>
        <location line="+96"/>
        <source>AI reads files on demand  ▸</source>
        <translation>A IA lê arquivos sob demanda  ▸</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>In Coding mode the AI reads your workspace files as it needs them (read_file / search tools). Click to see what, if anything, is prepended to this message.</source>
        <translation>No modo Programação, a IA lê os arquivos do espaço de trabalho conforme precisa (ferramentas read_file / de pesquisa). Clique para ver o que, se houver algo, é adicionado antes desta mensagem.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>workspace only  ▸</source>
        <translation>somente o espaço de trabalho  ▸</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Only the workspace location is shared; no file contents are prepended to this message.</source>
        <translation>Somente a localização do espaço de trabalho é compartilhada; nenhum conteúdo de arquivo é adicionado antes desta mensagem.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>No workspace is open, so no codebase context is attached to this message.</source>
        <translation>Nenhum espaço de trabalho está aberto, então nenhum contexto da base de código é anexado a esta mensagem.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>this file</source>
        <translation>este arquivo</translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>%n tab(s)</source>
        <translation>
            <numerusform>%n aba</numerusform>
            <numerusform>%n abas</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n file(s)</source>
        <translation>
            <numerusform>%n arquivo</numerusform>
            <numerusform>%n arquivos</numerusform>
        </translation>
    </message>
    <message>
        <location line="+7"/>
        <source>workspace</source>
        <translation>espaço de trabalho</translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>%n redacted</source>
        <translation>
            <numerusform>%n ocultado</numerusform>
            <numerusform>%n ocultados</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Click to see exactly what&apos;s sent to the model (and exclude parts).</source>
        <translation>Clique para ver exatamente o que é enviado ao modelo (e excluir partes).</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Context sent to the model</source>
        <translation>Contexto enviado ao modelo</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Current file</source>
        <translation>Arquivo atual</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Other open tabs</source>
        <translation>Outras abas abertas</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Workspace file tree</source>
        <translation>Árvore de arquivos do espaço de trabalho</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Include:</source>
        <translation>Incluir:</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>No fixed context block is prepended to this message. In Coding mode the AI reads your workspace files on demand via the read_file / search tools (the Include toggles below apply when a block IS prepended, e.g. for Explain / Refactor actions).</source>
        <translation>Nenhum bloco de contexto fixo é adicionado antes desta mensagem. No modo Programação, a IA lê os arquivos do espaço de trabalho sob demanda pelas ferramentas read_file / de pesquisa (as opções Incluir abaixo valem quando um bloco É adicionado, por exemplo nas ações Explicar / Refatorar).</translation>
    </message>
    <message>
        <source>Nothing is prepended — the privacy gate is off, or this message doesn&apos;t trigger workspace context.</source>
        <translation type="vanished">Nada é adicionado — a proteção de privacidade está desligada, ou esta mensagem não aciona o contexto do espaço de trabalho.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>~%1 KB · ~%2 tokens%3 prepended to your message.</source>
        <translation>~%1 KB · ~%2 tokens%3 adicionados antes da sua mensagem.</translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source> · %n credential(s) redacted</source>
        <translation>
            <numerusform> · %n credencial ocultada</numerusform>
            <numerusform> · %n credenciais ocultadas</numerusform>
        </translation>
    </message>
    <message>
        <location line="+5"/>
        <source>(no context attached)</source>
        <translation>(nenhum contexto anexado)</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Close</source>
        <translation>Fechar</translation>
    </message>
    <message>
        <location line="+277"/>
        <source>AI panel not ready — try again in a moment</source>
        <translation>Painel da IA não está pronto — tente de novo em instantes</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>No Ollama model selected</source>
        <translation>Nenhum modelo do Ollama selecionado</translation>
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
        <translation>Nenhum modelo do Ollama selecionado.

1. Instale o Ollama: https://ollama.com
2. Inicie-o: ollama serve
3. Baixe um modelo. Em notebooks só com CPU / 16 GB de RAM, modelos
   pequenos rodam rápido e não usam swap. Escolha um:

     ollama pull qwen2.5-coder:3b   (~2 GB, melhor para código)
     ollama pull qwen2.5:3b         (~2 GB, geral)
     ollama pull gemma2:2b          (~1,6 GB, o menor)
     ollama pull gemma3:4b          (~3 GB, mais novo)
     ollama pull llama3.2:3b        (~2 GB, Meta)

4. Clique no botão de atualizar acima</translation>
    </message>
    <message>
        <location line="+36"/>
        <source>Coding Mode needs an open folder so I can read/edit your files. Open one via File → Open Folder as Workspace... (or drag a folder onto the window), then ask again. If you just want to chat about code in general (no file ops), switch to Chat mode.</source>
        <translation>O modo Programação precisa de uma pasta aberta para eu poder ler/editar seus arquivos. Abra uma em Arquivo → Abrir pasta como espaço de trabalho... (ou arraste uma pasta para a janela) e pergunte de novo. Se você só quer conversar sobre código em geral (sem operações com arquivos), mude para o modo Chat.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Data Mode needs something to analyse. Open or attach a CSV / TSV file (paperclip button next to the input), or click Manage Connections… in the Data row above to add a database connection, then ask again.</source>
        <translation>O modo Dados precisa de algo para analisar. Abra ou anexe um arquivo CSV / TSV (botão de clipe ao lado da entrada), ou clique em Gerenciar conexões… na linha Dados acima para adicionar uma conexão de banco de dados, e pergunte de novo.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Select the code you want this action to work on, then try again. The AI can&apos;t see the rest of your file unless you switch to Coding mode and turn on Auto-attach open file.</source>
        <translation>Selecione o código em que esta ação deve atuar e tente de novo. A IA não vê o resto do arquivo, a menos que você mude para o modo Programação e ative Anexar arquivo aberto automaticamente.</translation>
    </message>
    <message>
        <location line="+267"/>
        <source>Explain this code:</source>
        <extracomment>AI chat: the user&apos;s bubble for the Explain quick action; the code follows.</extracomment>
        <translation>Explicar este código:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Find bugs in:</source>
        <extracomment>AI chat: the user&apos;s bubble for the Find Bugs quick action; the code follows.</extracomment>
        <translation>Encontrar bugs em:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Refactor:</source>
        <extracomment>AI chat: the user&apos;s bubble for the Refactor quick action; the code follows.</extracomment>
        <translation>Refatorar:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Write unit tests for:</source>
        <extracomment>AI chat: the user&apos;s bubble for the Write Tests quick action; the code follows.</extracomment>
        <translation>Escrever testes unitários para:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Add comments to:</source>
        <extracomment>AI chat: the user&apos;s bubble for the Add Comments quick action; the code follows.</extracomment>
        <translation>Adicionar comentários a:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Generate docs for:</source>
        <extracomment>AI chat: the user&apos;s bubble for the Generate Docs quick action; the code follows.</extracomment>
        <translation>Gerar documentação para:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Optimize:</source>
        <extracomment>AI chat: the user&apos;s bubble for the Optimize quick action; the code follows.</extracomment>
        <translation>Otimizar:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Translate Python ↔ JavaScript:</source>
        <extracomment>AI chat: the user&apos;s bubble for the Translate quick action; the code follows.</extracomment>
        <translation>Traduzir Python ↔ JavaScript:</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Fix %1 (minimal change):</source>
        <extracomment>AI chat: the user&apos;s bubble for Fix JSON / HTML / SQL; %1 = JSON, HTML or SQL; the code follows.</extracomment>
        <translation>Corrigir %1 (alteração mínima):</translation>
    </message>
    <message>
        <location line="+71"/>
        <source>✗ attachment error: %1</source>
        <translation>✗ erro no anexo: %1</translation>
    </message>
    <message numerus="yes">
        <location line="+49"/>
        <source>⚠ Redacted %n credential(s) from outgoing prompt — rotate any real secrets</source>
        <translation>
            <numerusform>⚠ %n credencial ocultada do prompt enviado — troque qualquer segredo real</numerusform>
            <numerusform>⚠ %n credenciais ocultadas do prompt enviado — troque qualquer segredo real</numerusform>
        </translation>
    </message>
    <message>
        <location line="+356"/>
        <source>AI Assistant session reset (active mode only)</source>
        <translation>Sessão do Assistente de IA redefinida (somente o modo ativo)</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Stop recording and transcribe the captured speech locally</source>
        <translation>Parar a gravação e transcrever a fala capturada localmente</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Record speech and transcribe it locally with whisper CLI</source>
        <translation>Gravar a fala e transcrevê-la localmente com a CLI do whisper</translation>
    </message>
    <message>
        <location line="+79"/>
        <location line="+83"/>
        <source>⧉ copy</source>
        <translation>⧉ copiar</translation>
    </message>
    <message>
        <location line="-80"/>
        <source>Copy this message to the clipboard</source>
        <translation>Copiar esta mensagem para a área de transferência</translation>
    </message>
    <message>
        <location line="+61"/>
        <location line="+1251"/>
        <source>⏱ %1 tok · %2 tok/s · %3 s</source>
        <translation>⏱ %1 tokens · %2 tokens/s · %3 s</translation>
    </message>
    <message>
        <location line="-1246"/>
        <location line="+1251"/>
        <source>⏱ %1 tok · %2 s</source>
        <translation>⏱ %1 tokens · %2 s</translation>
    </message>
    <message>
        <location line="-1247"/>
        <source>⏱ %1 s</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>⏱ %1 s</translation>
    </message>
    <message>
        <location line="+137"/>
        <source>⚠ Chart spec error: %1</source>
        <translation>⚠ Erro na especificação do gráfico: %1</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>ERROR</source>
        <translation>ERRO</translation>
    </message>
    <message>
        <location line="+57"/>
        <source>✓ Response copied to clipboard</source>
        <translation>✓ Resposta copiada para a área de transferência</translation>
    </message>
    <message>
        <location line="-1362"/>
        <location line="+1583"/>
        <location line="+3253"/>
        <source>%1 %2 (%3 KB) — will be included as context. Click chip to remove.</source>
        <extracomment>%1 = file-type badge such as [pdf], %2 = file name, %3 = size in KB</extracomment>
        <translation>%1 %2 (%3 KB) — será incluído como contexto. Clique no chip para remover.</translation>
    </message>
    <message>
        <location line="-7565"/>
        <source>(detecting…)</source>
        <extracomment>AI panel model box while the model list is being fetched.</extracomment>
        <translation>(detectando…)</translation>
    </message>
    <message>
        <location line="+53"/>
        <source>AI Settings: the context limit and the OpenRouter and OpenAI keys</source>
        <translation>Configurações de IA: o limite de contexto e as chaves do OpenRouter e da OpenAI</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>AI Settings: the context limit</source>
        <translation>Configurações de IA: o limite de contexto</translation>
    </message>
    <message>
        <location line="+2483"/>
        <source>Not sent: you stopped it while it waited for the server; your question is back in the input.</source>
        <translation>Não enviada: você a interrompeu enquanto ela aguardava o servidor; sua pergunta voltou ao campo de entrada.</translation>
    </message>
    <message>
        <location line="+44"/>
        <location line="+83"/>
        <location line="+139"/>
        <source>Asking the server about this model…</source>
        <translation>Consultando o servidor sobre este modelo…</translation>
    </message>
    <message>
        <location line="-115"/>
        <source>%1 was not attached again: %2 is attached now.</source>
        <translation>%1 não foi anexado novamente: %2 está anexado agora.</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>Not sent: the mode changed while your question waited; it is back in the input.</source>
        <translation>Não enviada: o modo mudou enquanto sua pergunta aguardava; ela voltou ao campo de entrada.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Not sent: another model was picked while your question waited; it is back in the input.</source>
        <translation>Não enviada: outro modelo foi escolhido enquanto sua pergunta aguardava; ela voltou ao campo de entrada.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Not sent: the backend changed while your question waited; it is back in the input.</source>
        <translation>Não enviada: o back-end mudou enquanto sua pergunta aguardava; ela voltou ao campo de entrada.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+5811"/>
        <source>Not sent: the segment changed while your question waited; it is back in the input.</source>
        <translation>Não enviada: o segmento mudou enquanto sua pergunta aguardava; ela voltou ao campo de entrada.</translation>
    </message>
    <message>
        <location line="-5631"/>
        <source>The model changed while your question waited; nothing was sent. Your question is back in the input.</source>
        <translation>O modelo mudou enquanto sua pergunta aguardava; nada foi enviado. Sua pergunta voltou ao campo de entrada.</translation>
    </message>
    <message>
        <location line="+761"/>
        <source>AI Assistant session reset (active mode only).</source>
        <translation>Sessão do Assistente de IA redefinida (somente o modo ativo).</translation>
    </message>
    <message>
        <location line="+629"/>
        <source>✓ Attached (drop): %1 (%2)</source>
        <extracomment>%2 = attachment kind keyword (image, pdf, docx, pptx, xlsx, text)</extracomment>
        <translation>✓ Anexado (arrastado): %1 (%2)</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>No databases attached. Click &lt;b&gt;Manage Connections…&lt;/b&gt; to add one — the model only sees data sources listed here.</source>
        <translation>Nenhum banco de dados anexado. Clique em &lt;b&gt;Gerenciar conexões…&lt;/b&gt; para adicionar um — o modelo só vê as fontes de dados listadas aqui.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>&lt;b&gt;%1&lt;/b&gt; (%2 tables)</source>
        <translation>&lt;b&gt;%1&lt;/b&gt; (%2 tabelas)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&lt;b&gt;%1&lt;/b&gt; (in use elsewhere in Notepatra just now)</source>
        <translation>&lt;b&gt;%1&lt;/b&gt; (em uso em outra parte do Notepatra no momento)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&lt;b&gt;%1&lt;/b&gt; &lt;span style=&apos;color:#c0392b&apos;&gt;(can&apos;t connect)&lt;/span&gt;</source>
        <translation>&lt;b&gt;%1&lt;/b&gt; &lt;span style=&apos;color:#c0392b&apos;&gt;(não foi possível conectar)&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✓ Attached: %1 — visible to the model via &lt;code&gt;query_sql&lt;/code&gt;.</source>
        <translation>✓ Anexado: %1 — visível para o modelo via &lt;code&gt;query_sql&lt;/code&gt;.</translation>
    </message>
    <message>
        <location line="+69"/>
        <source>free</source>
        <comment>model price</comment>
        <translation>grátis</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>$%1/$%2 per M</source>
        <extracomment>Price per million tokens: %1 = input, %2 = output</extracomment>
        <translation>$%1/$%2 por M</translation>
    </message>
    <message>
        <location line="+46"/>
        <source>── %1  (%2 models) ──</source>
        <translation>── %1  (%2 modelos) ──</translation>
    </message>
    <message>
        <location line="+36"/>
        <source>%1

%2

Context: %3 tokens · Pricing: %4</source>
        <translation>%1

%2

Contexto: %3 tokens · Preço: %4</translation>
    </message>
    <message>
        <location line="+49"/>
        <source>%1 — %2 models from live API · grouped by provider · type a custom id to override</source>
        <translation>%1 — %2 modelos da API ao vivo · agrupados por provedor · digite um ID personalizado para substituir</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Data Analyst Mode</source>
        <translation>Modo Analista de dados</translation>
    </message>
    <message>
        <location line="+9"/>
        <location line="+149"/>
        <source>Hide</source>
        <translation>Ocultar</translation>
    </message>
    <message>
        <location line="-146"/>
        <location line="+149"/>
        <source>Don&apos;t show this card again — you can re-enable it from Preferences</source>
        <translation>Não mostrar este cartão de novo — você pode reativá-lo nas Preferências</translation>
    </message>
    <message>
        <location line="-122"/>
        <source>&lt;img src=&apos;:/icons/database.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;i&gt;no connections&lt;/i&gt;</source>
        <translation>&lt;img src=&apos;:/icons/database.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;i&gt;nenhuma conexão&lt;/i&gt;</translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>&lt;img src=&apos;:/icons/database.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;b&gt;%n conn(s)&lt;/b&gt;</source>
        <translation>
            <numerusform>&lt;img src=&apos;:/icons/database.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;b&gt;%n conexão&lt;/b&gt;</numerusform>
            <numerusform>&lt;img src=&apos;:/icons/database.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;b&gt;%n conexões&lt;/b&gt;</numerusform>
        </translation>
    </message>
    <message>
        <location line="+16"/>
        <location line="+5"/>
        <location line="+130"/>
        <location line="+5"/>
        <source>(no model)</source>
        <translation>(nenhum modelo)</translation>
    </message>
    <message>
        <location line="-128"/>
        <source>Manage…</source>
        <translation>Gerenciar…</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>&lt;i&gt;Model too small for multi-table SQL. Try &lt;code&gt;ollama pull qwen2.5-coder:14b&lt;/code&gt; or a cloud model (Claude Sonnet · GPT-5 · Gemini 2.5 Pro · DeepSeek-V3).&lt;/i&gt;</source>
        <translation>&lt;i&gt;Modelo pequeno demais para SQL com várias tabelas. Tente &lt;code&gt;ollama pull qwen2.5-coder:14b&lt;/code&gt; ou um modelo na nuvem (Claude Sonnet · GPT-5 · Gemini 2.5 Pro · DeepSeek-V3).&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>&lt;i&gt;Tips: drop a CSV in editor · ask about saved DBs · charts render inline&lt;/i&gt;</source>
        <translation>&lt;i&gt;Dicas: arraste um CSV para o editor · pergunte sobre os bancos salvos · os gráficos aparecem no chat&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+49"/>
        <source>Coding Mode</source>
        <translation>Modo Programação</translation>
    </message>
    <message>
        <location line="+40"/>
        <source>&lt;img src=&apos;:/icons/bot.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  Model:  &lt;b&gt;%1&lt;/b&gt;  &lt;img src=&apos;:/icons/check.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;</source>
        <translation>&lt;img src=&apos;:/icons/bot.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  Modelo:  &lt;b&gt;%1&lt;/b&gt;  &lt;img src=&apos;:/icons/check.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;img src=&apos;:/icons/bot.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  Model:  &lt;b&gt;%1&lt;/b&gt;  &lt;img src=&apos;:/icons/alert-triangle.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;</source>
        <translation>&lt;img src=&apos;:/icons/bot.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  Modelo:  &lt;b&gt;%1&lt;/b&gt;  &lt;img src=&apos;:/icons/alert-triangle.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;</translation>
    </message>
    <message>
        <location line="+79"/>
        <source>&lt;img src=&apos;:/icons/git-branch.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;i&gt;(couldn&apos;t read git)&lt;/i&gt;</source>
        <translation>&lt;img src=&apos;:/icons/git-branch.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;i&gt;(não foi possível ler o git)&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>%1 modified</source>
        <translation>%1 modificados</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 ahead</source>
        <translation>%1 à frente</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 behind</source>
        <translation>%1 atrás</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>clean</source>
        <comment>git status: no changes</comment>
        <translation>limpo</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;img src=&apos;:/icons/git-branch.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;i&gt;no workspace&lt;/i&gt;</source>
        <translation>&lt;img src=&apos;:/icons/git-branch.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;i&gt;nenhum espaço de trabalho&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&lt;img src=&apos;:/icons/git-branch.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;i&gt;not a repo&lt;/i&gt;</source>
        <translation>&lt;img src=&apos;:/icons/git-branch.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;i&gt;não é um repositório&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Initialize repo</source>
        <translation>Inicializar repositório</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Initialize git repository?</source>
        <translation>Inicializar o repositório git?</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Run &lt;code&gt;git init&lt;/code&gt; in:&lt;br&gt;&lt;b&gt;%1&lt;/b&gt;&lt;br&gt;&lt;br&gt;This creates a &lt;code&gt;.git/&lt;/code&gt; folder so the AI can use git tools (log, diff, blame, status) on this workspace.</source>
        <translation>Executar &lt;code&gt;git init&lt;/code&gt; em:&lt;br&gt;&lt;b&gt;%1&lt;/b&gt;&lt;br&gt;&lt;br&gt;Isso cria uma pasta &lt;code&gt;.git/&lt;/code&gt; para que a IA possa usar as ferramentas do git (log, diff, blame, status) neste espaço de trabalho.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>git not installed (apt install git)</source>
        <translation>git não instalado (apt install git)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✓ Initialized git repo in %1</source>
        <translation>✓ Repositório git inicializado em %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>git init failed: %1</source>
        <translation>git init falhou: %1</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>unknown error</source>
        <translation>erro desconhecido</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>&lt;i&gt;For agentic git / file edits, use a tool-capable model: Claude Sonnet · GPT-4o / GPT-5 · Gemini 2.5 Pro · qwen2.5-coder.&lt;/i&gt;</source>
        <translation>&lt;i&gt;Para edições de git / arquivos por agente, use um modelo que suporte ferramentas: Claude Sonnet · GPT-4o / GPT-5 · Gemini 2.5 Pro · qwen2.5-coder.&lt;/i&gt;</translation>
    </message>
    <message>
        <source>&lt;i&gt;Tips: &lt;b&gt;Ctrl+I&lt;/b&gt; in editor · &lt;b&gt;@path/to/file.py&lt;/b&gt; · &lt;b&gt;Composer&lt;/b&gt; tab for multi-file edits&lt;/i&gt;</source>
        <translation type="vanished">&lt;i&gt;Dicas: &lt;b&gt;Ctrl+I&lt;/b&gt; no editor · &lt;b&gt;@path/to/file.py&lt;/b&gt; · aba &lt;b&gt;Composer&lt;/b&gt; para edições em vários arquivos&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>Assistant reply copied</source>
        <translation>Resposta do assistente copiada</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Code block copied</source>
        <translation>Bloco de código copiado</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Could not copy that code block</source>
        <translation>Não foi possível copiar esse bloco de código</translation>
    </message>
    <message>
        <location line="+61"/>
        <source>⏱ generating…</source>
        <translation>⏱ gerando…</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>⏱ generating… %1 s</source>
        <translation>⏱ gerando… %1 s</translation>
    </message>
    <message>
        <location line="+111"/>
        <source>Connection lost mid-response</source>
        <translation>Conexão perdida no meio da resposta</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The model stopped unexpectedly</source>
        <translation>O modelo parou inesperadamente</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Hit the model&apos;s output/context limit</source>
        <translation>Atingiu o limite de saída/contexto do modelo</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Blocked by the provider&apos;s content filter</source>
        <translation>Bloqueado pelo filtro de conteúdo do provedor</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Response cut off</source>
        <translation>Resposta interrompida</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Older tool results in this turn were replaced by a short note.</source>
        <translation>Os resultados de ferramentas mais antigos deste turno foram substituídos por uma nota curta.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Earlier steps of this turn were reduced to one line each.</source>
        <translation>As etapas anteriores deste turno foram reduzidas a uma linha cada.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Large tool results were cut.</source>
        <translation>Resultados de ferramentas grandes foram cortados.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Some results of the last step did not fit and were left out.</source>
        <translation>Alguns resultados da última etapa não couberam e foram omitidos.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Long arguments of the last step&apos;s tool calls were left out.</source>
        <translation>Argumentos longos das chamadas de ferramenta da última etapa foram omitidos.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Earlier messages of this chat were left out.</source>
        <translation>Mensagens anteriores deste chat foram omitidas.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Context shortened to fit the model&apos;s context window.</source>
        <translation>Contexto reduzido para caber na janela de contexto do modelo.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The turn grew too long to keep using tools, so the assistant was asked to answer with what it has.</source>
        <translation>O turno ficou longo demais para continuar usando ferramentas, então o assistente foi instruído a responder com o que tem.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The assistant may need to read something again.</source>
        <translation>O assistente pode precisar ler algo novamente.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Context truncated: a request filled the model&apos;s context window, so Ollama dropped its start and the model did not see all of it.</source>
        <translation>Contexto truncado: uma requisição preencheu a janela de contexto do modelo, então o Ollama descartou o início dela e o modelo não a viu por completo.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Start a new chat, or raise the Context limit in AI Settings if your machine has the memory.</source>
        <translation>Inicie um novo chat ou aumente o limite de contexto nas Configurações de IA, se sua máquina tiver memória suficiente.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Start a new chat, or use a model with a larger context window.</source>
        <translation>Inicie um novo chat ou use um modelo com uma janela de contexto maior.</translation>
    </message>
    <message>
        <location line="+55"/>
        <source>Response cut off — %1</source>
        <translation>Resposta interrompida — %1</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+40"/>
        <source>Retry</source>
        <translation>Tentar novamente</translation>
    </message>
    <message>
        <location line="-6"/>
        <source>Your question is back in the input.</source>
        <extracomment>Under a request that was not sent because it does not fit the model&apos;s window; the question the user typed is back in the input box.</extracomment>
        <translation>Sua pergunta voltou ao campo de entrada.</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>A question is waiting to be sent; Retry works once it is sent, or after Stop.</source>
        <translation>Há uma pergunta aguardando envio; Tentar novamente funciona depois que ela for enviada, ou depois de Parar.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Retry sends the same request to %1 on the server it went to; the backend or server has changed since. Send the question again instead.</source>
        <translation>Tentar novamente envia a mesma requisição para %1 no servidor para onde ela foi; o back-end ou o servidor mudou desde então. Em vez disso, envie a pergunta novamente.</translation>
    </message>
    <message>
        <location line="+115"/>
        <source>Ask Notepatra</source>
        <translation>Pergunte ao Notepatra</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>General assistant — it can&apos;t read your files or write to disk. Switch to Coding mode to work on the workspace.</source>
        <translation>Assistente geral — não pode ler seus arquivos nem gravar no disco. Mude para o modo Programação para trabalhar no espaço de trabalho.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Try:</source>
        <translation>Experimente:</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Explain this error message and how to fix it</source>
        <translation>Explique esta mensagem de erro e como corrigi-la</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Write a regular expression that matches an email address</source>
        <translation>Escreva uma expressão regular que corresponda a um endereço de e-mail</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Summarize the text I&apos;m about to paste</source>
        <translation>Resuma o texto que vou colar</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Click to put this prompt in the input</source>
        <translation>Clique para colocar este prompt na entrada</translation>
    </message>
    <message>
        <location line="+105"/>
        <source>(tool budget used up)</source>
        <translation>(limite de chamadas de ferramentas atingido)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>not run</source>
        <translation>não executado</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>(budget exhausted)</source>
        <translation>(limite atingido)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>skipped</source>
        <translation>ignorado</translation>
    </message>
    <message>
        <location line="+22"/>
        <location line="+11"/>
        <source>(repeated call)</source>
        <translation>(chamada repetida)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>✗ already returned this output</source>
        <translation>✗ já retornou esta saída</translation>
    </message>
    <message>
        <location line="+40"/>
        <source>(malformed args)</source>
        <translation>(argumentos malformados)</translation>
    </message>
    <message>
        <location line="+60"/>
        <source>✗ denied (read-only mode)</source>
        <translation>✗ negado (modo somente leitura)</translation>
    </message>
    <message>
        <location line="+465"/>
        <source>&lt;b&gt;%1&lt;/b&gt; &amp;nbsp; &lt;span style=&apos;color:%2;&apos;&gt;%3&lt;/span&gt; &amp;nbsp; &lt;span style=&apos;color:%4;&apos;&gt;modifies data&lt;/span&gt;</source>
        <extracomment>%1 = tool name, %3 = connection or CSV file; %2/%4 are colours</extracomment>
        <translation>&lt;b&gt;%1&lt;/b&gt; &amp;nbsp; &lt;span style=&apos;color:%2;&apos;&gt;%3&lt;/span&gt; &amp;nbsp; &lt;span style=&apos;color:%4;&apos;&gt;modifica dados&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+155"/>
        <source>&lt;span style=&apos;color:%1;&apos;&gt;✗ Query failed.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:%1;&apos;&gt;✗ A consulta falhou.&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;span style=&apos;color:%1;&apos;&gt;✗ Write failed.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:%1;&apos;&gt;✗ A gravação falhou.&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&lt;span style=&apos;color:%1;&apos;&gt;✓ Approved — query executed.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:%1;&apos;&gt;✓ Aprovado — consulta executada.&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;span style=&apos;color:%1;&apos;&gt;✓ Approved — written to disk.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:%1;&apos;&gt;✓ Aprovado — gravado no disco.&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+35"/>
        <source>&lt;span style=&apos;color:%1;&apos;&gt;✗ Rejected — not run.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:%1;&apos;&gt;✗ Rejeitado — não executado.&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+81"/>
        <location line="+3086"/>
        <source>Cancelled.</source>
        <translation>Cancelado.</translation>
    </message>
    <message>
        <location line="-2967"/>
        <source>Waiting for %1…</source>
        <translation>Aguardando %1…</translation>
    </message>
    <message>
        <location line="+63"/>
        <source>A query waited for %1, and did not run.</source>
        <translation>Uma consulta aguardou %1, e não foi executada.</translation>
    </message>
    <message>
        <location line="+191"/>
        <source>Stopping… waiting for the database to report what happened.</source>
        <translation>Parando… aguardando o banco de dados informar o que aconteceu.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Stop requested, but this database cannot cancel a statement that is already running. The outcome will be shown here when it ends.</source>
        <translation>Parada solicitada, mas este banco de dados não pode cancelar uma instrução que já está em execução. O resultado será mostrado aqui quando ela terminar.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Waiting for %1; it starts when that ends. Stop cancels it.</source>
        <translation>Aguardando %1; começa quando isso terminar. Parar cancela a operação.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Still applying after you moved on. The outcome will be shown here when it ends.</source>
        <translation>Aplicação ainda em andamento depois que você seguiu em frente. O resultado será mostrado aqui quando terminar.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Applying…</source>
        <translation>Aplicando…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Waiting for the change approved before it; it still runs after you moved on, and the outcome will be shown here.</source>
        <translation>Aguardando a alteração aprovada antes desta; a execução continuará mesmo que você tenha seguido em frente, e o resultado será mostrado aqui.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Waiting for the change approved before it…</source>
        <translation>Aguardando a alteração aprovada antes desta…</translation>
    </message>
    <message>
        <location line="+194"/>
        <source>not run: stopped before it started, nothing was changed</source>
        <translation>não executado: interrompido antes de começar, nada foi alterado</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>not run: its connection was changed after you approved it; nothing was changed</source>
        <translation>não executado: a conexão foi alterada depois que você o aprovou; nada foi alterado</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>not run: no connection had this name when you approved it; nothing was changed</source>
        <translation>não executado: nenhuma conexão tinha esse nome quando você o aprovou; nada foi alterado</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>still running when Notepatra closed; its outcome is not known</source>
        <translation>ainda em execução quando o Notepatra foi fechado; o resultado é desconhecido</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>interrupted; the database rolled it back (it reports: %1)</source>
        <translation>interrompido; o banco de dados o reverteu (ele informa: %1)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>failed; the database reports: %1</source>
        <translation>falhou; o banco de dados informa: %1</translation>
    </message>
    <message numerus="yes">
        <location line="+21"/>
        <source>applied, %n row(s) changed</source>
        <translation>
            <numerusform>aplicado, %n linha alterada</numerusform>
            <numerusform>aplicado, %n linhas alteradas</numerusform>
        </translation>
    </message>
    <message>
        <location line="+4"/>
        <source>applied</source>
        <translation>aplicado</translation>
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
        <translation>Uma instrução aprovada não foi executada: o Notepatra estava fechando antes que ela começasse (%1). Nada foi alterado.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>An approved statement was still running when Notepatra closed (%1); its outcome is not known.</source>
        <translation>Uma instrução aprovada ainda estava em execução quando o Notepatra foi fechado (%1); o resultado é desconhecido.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>An approved statement from an earlier step was not run: Stop came before it started (%1). Nothing was changed.</source>
        <translation>Uma instrução aprovada de uma etapa anterior não foi executada: Parar foi acionado antes que ela começasse (%1). Nada foi alterado.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>An approved statement from an earlier step finished after you moved on: %1 : %2.</source>
        <translation>Uma instrução aprovada de uma etapa anterior terminou depois que você seguiu em frente: %1 : %2.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>An approved change of a conversation in another mode has ended; its outcome is shown there.</source>
        <translation>Uma alteração aprovada de uma conversa em outro modo terminou; o resultado é mostrado nessa conversa.</translation>
    </message>
    <message>
        <location line="+204"/>
        <source>AI client unavailable — tool-call results dropped.</source>
        <translation>Cliente de IA indisponível — resultados das chamadas de ferramenta descartados.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>The turn ended: the backend or model changed while it ran.</source>
        <translation>O turno terminou: o back-end ou o modelo mudou durante a execução.</translation>
    </message>
    <message>
        <location line="+46"/>
        <source>Attach file as context</source>
        <translation>Anexar arquivo como contexto</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>All files (*);;Images (*.png *.jpg *.jpeg *.webp *.gif *.bmp);;Documents (*.pdf *.docx *.pptx *.xlsx *.odt);;Text (*.txt *.md *.json *.yaml *.toml *.csv *.xml *.html *.css);;Code (*.py *.js *.ts *.cpp *.h *.c *.rs *.go *.java *.sql *.sh)</source>
        <extracomment>File-dialog filters: translate the names only, keep every (*.ext) pattern and ;; unchanged</extracomment>
        <translation>Todos os arquivos (*);;Imagens (*.png *.jpg *.jpeg *.webp *.gif *.bmp);;Documentos (*.pdf *.docx *.pptx *.xlsx *.odt);;Texto (*.txt *.md *.json *.yaml *.toml *.csv *.xml *.html *.css);;Código (*.py *.js *.ts *.cpp *.h *.c *.rs *.go *.java *.sql *.sh)</translation>
    </message>
    <message>
        <location line="+48"/>
        <source>✓ Attached: %1 (%2)</source>
        <extracomment>%2 = attachment kind keyword (image, pdf, docx, pptx, xlsx, text)</extracomment>
        <translation>✓ Anexado: %1 (%2)</translation>
    </message>
    <message>
        <location line="+61"/>
        <source>  AI  ·  CODING  ·  AGENT</source>
        <translation>  IA  ·  PROGRAMAÇÃO  ·  AGENTE</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Agent mode — the AI writes files directly to disk.</source>
        <translation>Modo Agente — a IA grava arquivos diretamente no disco.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>  AI  ·  CODING  ·  COMPOSE</source>
        <translation>  IA  ·  PROGRAMAÇÃO  ·  COMPOR</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Compose mode — edits are proposed for your review before any write.</source>
        <translation>Modo Compor — as edições são propostas para sua revisão antes de qualquer gravação.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>  AI  ·  CODING  ·  ASK</source>
        <translation>  IA  ·  PROGRAMAÇÃO  ·  PERGUNTAR</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Ask mode — read-only. Reads files on demand; no file edits.</source>
        <translation>Modo Perguntar — somente leitura. Lê arquivos sob demanda; nenhuma edição de arquivo.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>  AI  ·  DATA</source>
        <translation>  IA  ·  DADOS</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Data analyst — queries your CSV files / database connections.</source>
        <translation>Analista de dados — consulta seus arquivos CSV / conexões de banco de dados.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Chat — plain conversation; no file tools.</source>
        <translation>Chat — conversa simples; sem ferramentas de arquivo.</translation>
    </message>
    <message>
        <location line="+362"/>
        <source>OpenRouter  ·  recommended for variety</source>
        <translation>OpenRouter  ·  recomendado pela variedade</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>367+ models — Claude, GPT, Gemini, DeepSeek, Llama, Qwen — one key</source>
        <translation>367+ modelos — Claude, GPT, Gemini, DeepSeek, Llama, Qwen — uma só chave</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Direct OpenAI access — GPT-4o, GPT-5, o-series reasoning</source>
        <translation>Acesso direto à OpenAI — GPT-4o, GPT-5, raciocínio da série o</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Ollama Cloud  ·  hosted big models</source>
        <translation>Ollama Cloud  ·  modelos grandes hospedados</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>your Ollama Cloud key</source>
        <translation>sua chave do Ollama Cloud</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>gpt-oss:120b · qwen3-coder:480b · deepseek-v3.1:671b — subscription based</source>
        <translation>gpt-oss:120b · qwen3-coder:480b · deepseek-v3.1:671b — por assinatura</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Azure OpenAI  ·  enterprise</source>
        <translation>Azure OpenAI  ·  corporativo</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>your Azure OpenAI key</source>
        <translation>sua chave do Azure OpenAI</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Resource + deployment routing · uses api-key header (not Bearer)</source>
        <translation>Roteamento por recurso + implantação · usa o cabeçalho api-key (não Bearer)</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Get a key at &lt;a href=&quot;%1&quot; style=&quot;color:#0B5BAF; text-decoration:none;&quot;&gt;&lt;b&gt;%1&lt;/b&gt;&lt;/a&gt;, paste it below, then click &lt;b&gt;Test&lt;/b&gt; or &lt;b&gt;Save&lt;/b&gt;.</source>
        <translation>Obtenha uma chave em &lt;a href=&quot;%1&quot; style=&quot;color:#0B5BAF; text-decoration:none;&quot;&gt;&lt;b&gt;%1&lt;/b&gt;&lt;/a&gt;, cole-a abaixo e clique em &lt;b&gt;Testar&lt;/b&gt; ou &lt;b&gt;Salvar&lt;/b&gt;.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>&lt;i style=&quot;color:#777;&quot;&gt;Already ran &lt;code style=&quot;background:#EFEDE3; padding:1px 4px; border-radius:2px;&quot;&gt;ollama signin&lt;/code&gt;? Pick the &lt;b&gt;Ollama&lt;/b&gt; backend instead — your local daemon proxies &lt;code&gt;:cloud&lt;/code&gt; models automatically. This section is for using Ollama Cloud without the local CLI.&lt;/i&gt;</source>
        <translation>&lt;i style=&quot;color:#777;&quot;&gt;Já executou &lt;code style=&quot;background:#EFEDE3; padding:1px 4px; border-radius:2px;&quot;&gt;ollama signin&lt;/code&gt;? Escolha o back-end &lt;b&gt;Ollama&lt;/b&gt; — o daemon local encaminha os modelos &lt;code&gt;:cloud&lt;/code&gt; automaticamente. Esta seção serve para usar o Ollama Cloud sem a CLI local.&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Resource name:</source>
        <translation>Nome do recurso:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>e.g. my-org-gpt</source>
        <translation>ex.: my-org-gpt</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Deployment:</source>
        <translation>Implantação:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>e.g. gpt-4o-prod</source>
        <translation>ex.: gpt-4o-prod</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>API version:</source>
        <translation>Versão da API:</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Paste your %1 key here</source>
        <translation>Cole aqui a sua chave do %1</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Test</source>
        <comment>verb: test the API key</comment>
        <translation>Testar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Send a /v1/models probe with this key without saving it</source>
        <translation>Enviar uma sondagem /v1/models com esta chave sem salvá-la</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Save</source>
        <translation>Salvar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Validate, then save locally</source>
        <translation>Validar e depois salvar localmente</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Forget</source>
        <translation>Esquecer</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remove this key from your local config</source>
        <translation>Remover esta chave da configuração local</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>&lt;i style=&quot;color:#888;&quot;&gt;No key saved yet.&lt;/i&gt;</source>
        <translation>&lt;i style=&quot;color:#888;&quot;&gt;Nenhuma chave salva ainda.&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;i style=&quot;color:#666;&quot;&gt;Saved key: &lt;code&gt;%1&lt;/code&gt;&lt;/i&gt;</source>
        <translation>&lt;i style=&quot;color:#666;&quot;&gt;Chave salva: &lt;code&gt;%1&lt;/code&gt;&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+58"/>
        <source>&lt;i&gt;(no key saved)&lt;/i&gt;</source>
        <translation>&lt;i&gt;(nenhuma chave salva)&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>&lt;i&gt;Validating against the provider…&lt;/i&gt;</source>
        <translation>&lt;i&gt;Validando com o provedor…&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>✗ Resource name required</source>
        <translation>✗ Nome do recurso obrigatório</translation>
    </message>
    <message>
        <location line="+47"/>
        <source>✓ Valid &amp;amp; saved · %1 models reachable</source>
        <translation>✓ Válida &amp;amp; salva · %1 modelos acessíveis</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✓ Test passed · %1 models reachable · click Save to persist</source>
        <translation>✓ Teste aprovado · %1 modelos acessíveis · clique em Salvar para manter</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Invalid key (HTTP 401)</source>
        <translation>Chave inválida (HTTP 401)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Forbidden (HTTP 403)</source>
        <translation>Proibido (HTTP 403)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Rate limited (HTTP 429)</source>
        <translation>Limite de requisições excedido (HTTP 429)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✗ %1 — key not saved</source>
        <translation>✗ %1 — chave não salva</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>AI Settings — Cloud Providers</source>
        <translation>Configurações de IA — Provedores de nuvem</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>&lt;b&gt;Configure cloud AI providers.&lt;/b&gt;&lt;br&gt;Both keys can be saved at once — Notepatra picks the right one based on which backend you select in the panel. Keys are stored locally only (in &lt;code&gt;~/.config/notepatra/notepatra.conf&lt;/code&gt;) and never synced or transmitted except as the &lt;code&gt;Authorization: Bearer&lt;/code&gt; header on requests to the provider you chose.</source>
        <translation>&lt;b&gt;Configure os provedores de IA na nuvem.&lt;/b&gt;&lt;br&gt;As duas chaves podem ser salvas ao mesmo tempo — o Notepatra escolhe a certa conforme o back-end que você seleciona no painel. As chaves ficam armazenadas apenas localmente (em &lt;code&gt;~/.config/notepatra/notepatra.conf&lt;/code&gt;) e nunca são sincronizadas nem transmitidas, exceto como o cabeçalho &lt;code&gt;Authorization: Bearer&lt;/code&gt; nas requisições ao provedor que você escolheu.</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>AI Settings</source>
        <translation>Configurações de IA</translation>
    </message>
    <message>
        <location line="+87"/>
        <source>Context limit (tokens):</source>
        <translation>Limite de contexto (tokens):</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Default (%1)</source>
        <translation>Padrão (%1)</translation>
    </message>
    <message>
        <location line="+765"/>
        <source>Its output will be sent to the AI service at %1.</source>
        <extracomment>%1 = host name of the AI service, such as openrouter.ai</extracomment>
        <translation>A saída será enviada ao serviço de IA em %1.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Its output will be sent to Ollama&apos;s cloud service, where the model %1 runs.</source>
        <extracomment>%1 = model name</extracomment>
        <translation>A saída será enviada ao serviço de nuvem do Ollama, onde o modelo %1 é executado.</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>✗ not available in this mode</source>
        <translation>✗ indisponível neste modo</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✗ already declined</source>
        <translation>✗ já recusado</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>✗ already ran; nothing changed since</source>
        <translation>✗ já executado; nada mudou desde então</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>✗ command limit for this turn</source>
        <translation>✗ limite de comandos desta rodada</translation>
    </message>
    <message numerus="yes">
        <location line="+95"/>
        <source>%n min</source>
        <extracomment>Time limit of a project command, shown after &quot;time limit&quot;</extracomment>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>
            <numerusform>%n min</numerusform>
            <numerusform>%n min</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+0"/>
        <source>%n s</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>
            <numerusform>%n s</numerusform>
            <numerusform>%n s</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>in %1 · time limit %2</source>
        <extracomment>Heading of a project-command card, after its title. %1 = folder name (the project&apos;s name for its top folder); %2 = time limit, such as &quot;2 min&quot;</extracomment>
        <translation>em %1 · limite de tempo %2</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Run a command</source>
        <extracomment>Title of the card where the user approves a command the AI agent wants to run</extracomment>
        <translation>Executar um comando</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The agent wants to run this command in your project. Check it, edit it if needed, then choose Run or Don&apos;t run.</source>
        <translation>O agente quer executar este comando no seu projeto. Confira, edite se precisar e escolha Executar ou Não executar.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Ran without asking: you allowed this exact command again in this conversation.</source>
        <translation>Executado sem perguntar: você permitiu este mesmo comando de novo nesta conversa.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>You edited the command before it ran.</source>
        <translation>Você editou o comando antes da execução.</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Runs with %1 in %2. It gets no keyboard input.</source>
        <extracomment>%1 = shell name (bash, zsh, pwsh, cmd...); %2 = full folder path</extracomment>
        <translation>Executa com %1 em %2. Não recebe entrada do teclado.</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Allow this exact command again in this conversation</source>
        <translation>Permitir este mesmo comando de novo nesta conversa</translation>
    </message>
    <message>
        <location line="+28"/>
        <location line="+236"/>
        <source>[earlier output is not shown here; Open full output has all of it]</source>
        <translation>[a saída anterior não é mostrada aqui; Abrir saída completa mostra tudo]</translation>
    </message>
    <message>
        <location line="-222"/>
        <source>Run</source>
        <translation>Executar</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Don&apos;t run</source>
        <translation>Não executar</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Open full output</source>
        <translation>Abrir saída completa</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>Look closely before running it: this command %1.</source>
        <extracomment>%1 = what the command may do, such as &quot;deletes files outside the project folder&quot; (several are separated by semicolons)</extracomment>
        <translation>Confira com atenção antes de executar: este comando %1.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Type a command to run.</source>
        <translation>Digite um comando para executar.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Stopping… (ending it and everything it started)</source>
        <translation>Parando… (encerrando o comando e tudo o que ele iniciou)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Running… Stop ends it and everything it started.</source>
        <translation>Executando… Parar encerra o comando e tudo o que ele iniciou.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>✗ Not run: you chose Don&apos;t run.</source>
        <translation>✗ Não executado: você escolheu Não executar.</translation>
    </message>
    <message>
        <location line="+132"/>
        <source>✗ Could not start %1: %2</source>
        <extracomment>%1 = shell name, %2 = the system&apos;s reason</extracomment>
        <translation>✗ Não foi possível iniciar %1: %2</translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>✗ Timed out after %n s; it was stopped with everything it started.</source>
        <translation>
            <numerusform>✗ Tempo esgotado após %n s; o comando foi parado com tudo o que iniciou.</numerusform>
            <numerusform>✗ Tempo esgotado após %n s; o comando foi parado com tudo o que iniciou.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Stopped after %1 s: the AI panel was closed.</source>
        <translation>Parado após %1 s: o painel da IA foi fechado.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Stopped after %1 s.</source>
        <translation>Parado após %1 s.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>✗ Ended abnormally after %1 s.</source>
        <translation>✗ Terminou de forma anormal após %1 s.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>✓ Finished in %1 s (exit code 0).</source>
        <translation>✓ Concluído em %1 s (código de saída 0).</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>✗ Exit code %1 after %2 s.</source>
        <translation>✗ Código de saída %1 após %2 s.</translation>
    </message>
    <message>
        <location line="+88"/>
        <source>The saved output could not be opened: %1</source>
        <translation>Não foi possível abrir a saída salva: %1</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Command output</source>
        <translation>Saída do comando</translation>
    </message>
    <message>
        <source>Local Ollama models only. Default: %1 tokens (%2 for the first message of a plain Chat, which Ollama answers as a single prompt), or the model&apos;s own smaller trained window; a larger Modelfile num_ctx is used too. Set a value to let the assistant use the model&apos;s window up to this limit. A larger window lets the model see more and uses more memory. A Modelfile num_ctx smaller than the default does not lower it: set a smaller limit here for that. Cloud and other servers use the window they report.</source>
        <translation type="vanished">Somente modelos locais do Ollama. Padrão: %1 tokens (%2 para a primeira mensagem de um Chat simples, que o Ollama responde como um único prompt), ou a janela de treinamento do próprio modelo, se for menor; um num_ctx maior no Modelfile também é usado. Defina um valor para permitir que o assistente use a janela do modelo até este limite. Uma janela maior permite que o modelo veja mais e usa mais memória. Um num_ctx no Modelfile menor que o padrão não o reduz: para isso, defina aqui um limite menor. Provedores de nuvem e outros servidores usam a janela que informam.</translation>
    </message>
    <message>
        <location line="-1292"/>
        <source>Compose · proposed edits land in the Edit Plan for review</source>
        <translation>Compor · as edições propostas vão para o Plano de edição para revisão</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Agent · autonomous loop · edits hit disk on the fly</source>
        <translation>Agente · loop autônomo · as edições vão para o disco na hora</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>(empty path)</source>
        <translation>(caminho vazio)</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>%1 (refused: non-absolute path, %2)</source>
        <translation>%1 (recusado: caminho não absoluto, %2)</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>%1 (refused: protected path)</source>
        <translation>%1 (recusado: caminho protegido)</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>%1 (not written: the current file could not be read)</source>
        <translation>%1 (não gravado: não foi possível ler o arquivo atual)</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>%1 (not written: the new text has characters %2 cannot encode; the file was not changed)</source>
        <extracomment>%1 = file path, %2 = encoding name</extracomment>
        <translation>%1 (não gravado: o novo texto tem caracteres que %2 não consegue codificar; o arquivo não foi alterado)</translation>
    </message>
    <message>
        <source>Composer Apply: %1 wrote, %2 failed:</source>
        <translation type="vanished">Aplicação do Composer: %1 gravados, %2 falharam:</translation>
    </message>
    <message>
        <location line="+203"/>
        <source>%1 (delete failed)</source>
        <translation>%1 (falha ao excluir)</translation>
    </message>
    <message>
        <location line="+59"/>
        <source>Undo apply: %1 reverted, %2 failed:</source>
        <translation>Desfazer aplicação: %1 revertidos, %2 falharam:</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>Please select a model to start chatting. Pick one from the dropdown above — Ollama runs locally on your machine, or click ⚙ to add an API key for OpenRouter / OpenAI / Azure / Ollama Cloud.</source>
        <translation>Selecione um modelo para começar a conversar. Escolha um na lista acima — o Ollama roda localmente na sua máquina, ou clique em ⚙ para adicionar uma chave de API do OpenRouter / OpenAI / Azure / Ollama Cloud.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Please select a model to start chatting. Pick one from the dropdown above — Ollama runs locally on your machine.</source>
        <translation>Selecione um modelo para começar a conversar. Escolha um na lista acima — o Ollama roda localmente na sua máquina.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Ollama is offline. Open a terminal and run `ollama serve`, then click ↻ Refresh above. Alternatively, switch the backend dropdown to llama.cpp / OpenRouter / OpenAI / Azure to use a different runner.</source>
        <translation>O Ollama está offline. Abra um terminal e execute `ollama serve`, depois clique em ↻ Atualizar acima. Ou mude a lista de back-ends para llama.cpp / OpenRouter / OpenAI / Azure para usar outro executor.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Ollama is running but has no models installed yet. Run `ollama pull qwen2.5-coder:7b` for code work (~5 GB), or `ollama pull llama3.2:3b` for a lightweight chat model (~2 GB). Then click ↻ Refresh above.</source>
        <translation>O Ollama está em execução, mas ainda não tem modelos instalados. Execute `ollama pull qwen2.5-coder:7b` para trabalhar com código (~5 GB) ou `ollama pull llama3.2:3b` para um modelo de chat leve (~2 GB). Depois clique em ↻ Atualizar acima.</translation>
    </message>
    <message>
        <source>This backend needs an API key. Click ⚙ Settings (top of the AI dock) to paste your key for OpenRouter / OpenAI / Azure / Ollama Cloud, save, and pick a model from the dropdown.</source>
        <translation type="vanished">Este back-end precisa de uma chave de API. Clique em ⚙ Configurações (no topo do painel da IA) para colar sua chave do OpenRouter / OpenAI / Azure / Ollama Cloud, salve e escolha um modelo na lista.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Detecting available models… If this hangs, click ↻ Refresh or switch the backend dropdown.</source>
        <translation>Detectando modelos disponíveis… Se travar, clique em ↻ Atualizar ou mude a lista de back-ends.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Pick a model first — see the dropdown above</source>
        <translation>Escolha um modelo primeiro — veja a lista acima</translation>
    </message>
    <message>
        <location line="+65"/>
        <source>⚠ Chart error: %1</source>
        <translation>⚠ Erro no gráfico: %1</translation>
    </message>
    <message>
        <location line="+60"/>
        <source>On Windows: download &lt;code&gt;notepatra-windows-x64-full.zip&lt;/code&gt; (or the &lt;code&gt;notepatra-full-*.msi&lt;/code&gt;) from the Releases page below and run it in place of your current install.</source>
        <translation>No Windows: baixe &lt;code&gt;notepatra-windows-x64-full.zip&lt;/code&gt; (ou o &lt;code&gt;notepatra-full-*.msi&lt;/code&gt;) na página de versões abaixo e execute-o no lugar da sua instalação atual.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;b&gt;Inline Vega-Lite charts aren&apos;t available on macOS.&lt;/b&gt; Homebrew&apos;s &lt;code&gt;qt@5&lt;/code&gt; no longer ships QtWebEngine and there is no Apple-Silicon Qt5 WebEngine, so the macOS Full build is DuckDB-only. You can still copy this chart&apos;s spec with &lt;b&gt;View JSON instead&lt;/b&gt;, and the model&apos;s fenced &lt;code&gt;```chart&lt;/code&gt; blocks already render inline natively (QtCharts) on macOS.</source>
        <translation>&lt;b&gt;Gráficos Vega-Lite no chat não estão disponíveis no macOS.&lt;/b&gt; O &lt;code&gt;qt@5&lt;/code&gt; do Homebrew não inclui mais o QtWebEngine e não existe Qt5 WebEngine para Apple Silicon, então a compilação Full do macOS tem apenas o DuckDB. Você ainda pode copiar a especificação deste gráfico com &lt;b&gt;Ver JSON&lt;/b&gt;, e os blocos &lt;code&gt;```chart&lt;/code&gt; do modelo já são renderizados nativamente no chat (QtCharts) no macOS.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>On Linux: download the file named &lt;code&gt;notepatra-linux-x64-full&lt;/code&gt; (or &lt;code&gt;-linux-arm64-full&lt;/code&gt; for ARM), make it executable, and replace your existing &lt;code&gt;notepatra&lt;/code&gt; binary (typically &lt;code&gt;~/.local/bin/notepatra&lt;/code&gt; or &lt;code&gt;/usr/local/bin/notepatra&lt;/code&gt;).</source>
        <translation>No Linux: baixe o arquivo chamado &lt;code&gt;notepatra-linux-x64-full&lt;/code&gt; (ou &lt;code&gt;-linux-arm64-full&lt;/code&gt; para ARM), torne-o executável e substitua o binário &lt;code&gt;notepatra&lt;/code&gt; existente (normalmente &lt;code&gt;~/.local/bin/notepatra&lt;/code&gt; ou &lt;code&gt;/usr/local/bin/notepatra&lt;/code&gt;).</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Install Charts Pack</source>
        <translation>Instalar pacote de gráficos</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&lt;p&gt;&lt;b&gt;Inline Vega-Lite charts ship in the &quot;full&quot; build flavor (Linux and Windows).&lt;/b&gt;&lt;/p&gt;&lt;p&gt;Notepatra ships two binaries per release:&lt;/p&gt;&lt;ul&gt;&lt;li&gt;&lt;b&gt;Lite&lt;/b&gt; — what you&apos;re running now. The native &lt;code&gt;chart&lt;/code&gt; renderer (QtCharts) works everywhere; inline Vega-Lite (&lt;code&gt;generate_chart&lt;/code&gt;) charts do not.&lt;/li&gt;&lt;li&gt;&lt;b&gt;Full&lt;/b&gt; — bundles the DuckDB engine on every platform, plus QtWebEngine for inline Vega-Lite charts on &lt;b&gt;Linux and Windows&lt;/b&gt; (macOS Full is DuckDB-only).&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;%1&lt;/p&gt;&lt;p&gt;Your settings, chat history, and connections are preserved when you swap binaries — they live in your config folder, not the binary itself.&lt;/p&gt;</source>
        <extracomment>%1 = platform-specific install instruction</extracomment>
        <translation>&lt;p&gt;&lt;b&gt;Os gráficos Vega-Lite no chat vêm na variante de compilação &quot;full&quot; (Linux e Windows).&lt;/b&gt;&lt;/p&gt;&lt;p&gt;O Notepatra publica dois binários por versão:&lt;/p&gt;&lt;ul&gt;&lt;li&gt;&lt;b&gt;Lite&lt;/b&gt; — o que você está usando agora. O renderizador nativo de &lt;code&gt;chart&lt;/code&gt; (QtCharts) funciona em todo lugar; os gráficos Vega-Lite no chat (&lt;code&gt;generate_chart&lt;/code&gt;) não.&lt;/li&gt;&lt;li&gt;&lt;b&gt;Full&lt;/b&gt; — inclui o mecanismo DuckDB em todas as plataformas, mais o QtWebEngine para gráficos Vega-Lite no chat no &lt;b&gt;Linux e Windows&lt;/b&gt; (o Full do macOS tem apenas o DuckDB).&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;%1&lt;/p&gt;&lt;p&gt;Suas configurações, histórico de chat e conexões são preservados quando você troca de binário — eles ficam na sua pasta de configuração, não no próprio binário.&lt;/p&gt;</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Open Releases Page</source>
        <translation>Abrir página de versões</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <location line="-2913"/>
        <source>This query changes data. Review the SQL before it runs.</source>
        <translation>Esta consulta altera dados. Revise o SQL antes de executá-lo.</translation>
    </message>
    <message>
        <location line="-6045"/>
        <source>Disabled while Coding Mode is on — Coding Mode forces code-only output, so reasoning blocks would interfere with Insert at Cursor / Replace Selection. Switch to Chat or Data to use thinking mode.</source>
        <translation>Desativado enquanto o modo Programação está ligado — o modo Programação força a saída somente de código, então os blocos de raciocínio atrapalhariam Inserir no cursor / Substituir seleção. Mude para Chat ou Dados para usar o modo de raciocínio.</translation>
    </message>
    <message>
        <location line="+2240"/>
        <source>Nothing is prepended — Auto-attach open file is off, or this message doesn&apos;t trigger workspace context.</source>
        <translation>Nada é adicionado — a opção Anexar arquivo aberto automaticamente está desligada, ou esta mensagem não aciona o contexto do espaço de trabalho.</translation>
    </message>
    <message>
        <location line="+2468"/>
        <source>&lt;i&gt;Tips: &lt;b&gt;Ctrl+I&lt;/b&gt; in editor · &lt;b&gt;@path/to/file.py&lt;/b&gt; · &lt;b&gt;Compose&lt;/b&gt; (Coding mode) for multi-file edits&lt;/i&gt;</source>
        <translation>&lt;i&gt;Dicas: &lt;b&gt;Ctrl+I&lt;/b&gt; no editor · &lt;b&gt;@path/to/file.py&lt;/b&gt; · &lt;b&gt;Compor&lt;/b&gt; (modo Programação) para edições em vários arquivos&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+1338"/>
        <source>Agent wants to write this file. Review before it hits disk.</source>
        <translation>O agente quer gravar este arquivo. Revise antes que ele vá para o disco.</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>✓ Run query</source>
        <translation>✓ Executar consulta</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>✓ Approve</source>
        <translation>✓ Aprovar</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Approve all writes this turn</source>
        <translation>Aprovar todas as gravações deste turno</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reject</source>
        <translation>Rejeitar</translation>
    </message>
    <message>
        <location line="+2164"/>
        <source>Local Ollama models only. Default: %1 tokens, or the model&apos;s own smaller trained window; a larger Modelfile num_ctx is used too. Set a value to let the assistant use the model&apos;s window up to this limit. A larger window lets the model see more and uses more memory. A Modelfile num_ctx smaller than the default does not lower it: set a smaller limit here for that. Cloud and other servers use the window they report.</source>
        <translation>Somente modelos locais do Ollama. Padrão: %1 tokens, ou a janela de treinamento do próprio modelo, se for menor; um num_ctx maior no Modelfile também é usado. Defina um valor para permitir que o assistente use a janela do modelo até este limite. Uma janela maior permite que o modelo veja mais e usa mais memória. Um num_ctx no Modelfile menor que o padrão não o reduz: para isso, defina aqui um limite menor. Provedores de nuvem e outros servidores usam a janela que informam.</translation>
    </message>
    <message>
        <location line="+252"/>
        <source>Compose Apply: %1 wrote, %2 failed:</source>
        <translation>Aplicação do Compor: %1 gravados, %2 falharam:</translation>
    </message>
    <message>
        <location line="+105"/>
        <source>Undo apply — files changed since apply</source>
        <translation>Desfazer aplicação — arquivos alterados desde a aplicação</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>These files changed since you applied them. Reverting will discard those changes:%1</source>
        <translation>Estes arquivos foram alterados depois que você os aplicou. Reverter descartará essas alterações:%1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Revert them anyway, or skip them and revert only the unchanged files?</source>
        <translation>Reverter mesmo assim, ou ignorá-los e reverter só os arquivos inalterados?</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Revert anyway</source>
        <translation>Reverter mesmo assim</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Skip changed files</source>
        <translation>Ignorar arquivos alterados</translation>
    </message>
</context>
<context>
    <name>AgentCommand</name>
    <message>
        <location filename="../src/agent_command.cpp" line="+450"/>
        <source>asks for administrator (root) rights</source>
        <translation>pede direitos de administrador (root)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>deletes files outside the project folder</source>
        <translation>exclui arquivos fora da pasta do projeto</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>deletes everything in the project folder</source>
        <translation>exclui tudo na pasta do projeto</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>deletes a path built from a variable, which may expand to something unexpected</source>
        <translation>exclui um caminho montado a partir de uma variável, que pode se expandir para algo inesperado</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>runs a script downloaded from the internet</source>
        <translation>executa um script baixado da internet</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>force-pushes or deletes branches on a remote repository</source>
        <translation>faz push forçado ou exclui branches em um repositório remoto</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>throws away uncommitted changes or git history</source>
        <translation>descarta alterações sem commit ou o histórico do git</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>can erase or reformat a disk</source>
        <translation>pode apagar ou reformatar um disco</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>shuts down or restarts the computer</source>
        <translation>desliga ou reinicia o computador</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>changes file permissions broadly or outside the project folder</source>
        <translation>altera permissões de arquivos de forma ampla ou fora da pasta do projeto</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>ends other programs running on this computer</source>
        <translation>encerra outros programas em execução neste computador</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>starts processes without limit and can freeze the computer</source>
        <translation>inicia processos sem limite e pode travar o computador</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>writes files outside the project folder</source>
        <translation>grava arquivos fora da pasta do projeto</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>reads or uses a credentials file</source>
        <translation>lê ou usa um arquivo de credenciais</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>publishes to a public registry or release page</source>
        <translation>publica em um registro público ou em uma página de versões</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>reaches the network (downloads or uploads)</source>
        <translation>acessa a rede (downloads ou uploads)</translation>
    </message>
    <message numerus="yes">
        <location line="+1032"/>
        <source>[%n characters of output were not shown here; Open full output has everything]</source>
        <translation>
            <numerusform>[%n caractere da saída não foi mostrado aqui; Abrir saída completa mostra tudo]</numerusform>
            <numerusform>[%n caracteres da saída não foram mostrados aqui; Abrir saída completa mostra tudo]</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>AiLogDialog</name>
    <message>
        <location filename="../src/ai_log_dialog.cpp" line="+53"/>
        <source>AI Interaction Log</source>
        <translation>Log de interações com a IA</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Backend:</source>
        <translation>Back-end:</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+12"/>
        <source>(all)</source>
        <translation>(todos)</translation>
    </message>
    <message>
        <location line="-2"/>
        <source>Mode:</source>
        <translation>Modo:</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Model:</source>
        <translation>Modelo:</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>substring match — empty = all</source>
        <translation>filtra por trecho — vazio = todos</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Refresh</source>
        <translation>Atualizar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Export JSON…</source>
        <translation>Exportar JSON…</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Prune now</source>
        <translation>Remover antigos</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Log AI interactions (7-day rotation)</source>
        <translation>Registrar interações com a IA (rotação de 7 dias)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>When ON, every request/response sent to any cloud or local LLM is recorded into ~/.config/notepatra/ai-logs/interactions.db. Rows older than 7 days are auto-pruned. Total DB size capped at 50 MB. Credentials are scrubbed before write.</source>
        <translation>Quando LIGADO, cada requisição/resposta enviada a qualquer LLM na nuvem ou local é registrada em ~/.config/notepatra/ai-logs/interactions.db. Linhas com mais de 7 dias são removidas automaticamente. O tamanho total do banco fica limitado a 50 MB. As credenciais são removidas antes da gravação.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>When</source>
        <translation>Quando</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Backend</source>
        <translation>Back-end</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Model</source>
        <translation>Modelo</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Mode</source>
        <translation>Modo</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Role</source>
        <translation>Papel</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Preview</source>
        <translation>Prévia</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Tokens/Time</source>
        <translation>Tokens/Tempo</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Select a row to view the full content.</source>
        <translation>Selecione uma linha para ver o conteúdo completo.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Close</source>
        <translation>Fechar</translation>
    </message>
    <message>
        <location line="+53"/>
        <source>%1 tok</source>
        <translation>%1 tokens</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>%1 ms</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>%1 ms</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>When        : </source>
        <extracomment>Field labels in the detail pane, padded so the colons line up.</extracomment>
        <translation>Quando      : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Session     : </source>
        <translation>Sessão      : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Backend     : </source>
        <translation>Back-end    : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Model       : </source>
        <translation>Modelo      : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Mode        : </source>
        <translation>Modo        : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Role        : </source>
        <translation>Papel       : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Prompt tok  : </source>
        <translation>Tok. prompt : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Eval tok    : </source>
        <translation>Tok. aval.  : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Elapsed ms  : </source>
        <translation>Tempo (ms)  : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Tool        : </source>
        <translation>Ferramenta  : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Tool args   :
</source>
        <translation>Args. ferr. :
</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Tool result :
</source>
        <translation>Resultado   :
</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Content     :
</source>
        <translation>Conteúdo    :
</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Error       :
</source>
        <translation>Erro        :
</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Export AI interaction log</source>
        <translation>Exportar log de interações com a IA</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>JSON files (*.json);;All files (*)</source>
        <translation>Arquivos JSON (*.json);;Todos os arquivos (*)</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Export failed</source>
        <translation>Falha na exportação</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not open %1 for writing</source>
        <translation>Não foi possível abrir %1 para gravação</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Export complete</source>
        <translation>Exportação concluída</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Wrote %1 events to %2</source>
        <translation>%1 eventos gravados em %2</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Pruned</source>
        <translation>Registros antigos removidos</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Rows older than 7 days dropped. DB size now %1 KB.</source>
        <translation>Linhas com mais de 7 dias removidas. Tamanho do banco agora: %1 KB.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Logging disabled</source>
        <translation>Registro desativado</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>AI interaction recording is now OFF. Existing rows are preserved but no new events will be written until you re-enable it with this toggle.</source>
        <translation>A gravação das interações com a IA agora está DESLIGADA. As linhas existentes são mantidas, mas nenhum evento novo será gravado até você reativá-la com esta opção.</translation>
    </message>
    <message>
        <source>AI interaction recording is now OFF. Existing rows are preserved but no new events will be written until you re-enable from this toggle or Settings → Privacy.</source>
        <translation type="vanished">A gravação das interações com a IA agora está DESLIGADA. As linhas existentes são mantidas, mas nenhum evento novo será gravado até você reativar nesta opção ou em Configurações → Privacidade.</translation>
    </message>
</context>
<context>
    <name>ChartModalDialog</name>
    <message>
        <location filename="../src/chart_modal.cpp" line="+32"/>
        <source>Chart Viewer</source>
        <translation>Visualizador de gráfico</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Could not render chart: %1</source>
        <translation>Não foi possível renderizar o gráfico: %1</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>unknown error</source>
        <translation>erro desconhecido</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>Copy image</source>
        <translation>Copiar imagem</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Export…</source>
        <translation>Exportar…</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>PNG · 1x (screen size)</source>
        <translation>PNG · 1x (tamanho da tela)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>PNG · 2x (high-DPI)</source>
        <translation>PNG · 2x (alta densidade)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>PNG · 4x (poster)</source>
        <translation>PNG · 4x (pôster)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>SVG · vector — interactive in browser</source>
        <translation>SVG · vetorial — interativo no navegador</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>HTML · fully interactive (hover/zoom)</source>
        <translation>HTML · totalmente interativo (passar o mouse/zoom)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Spec JSON — paste into vega-editor</source>
        <translation>JSON da especificação — cole no vega-editor</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>SVG · Full build only (Linux/Windows)</source>
        <translation>SVG · somente compilação Full (Linux/Windows)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>HTML · Full build only (Linux/Windows)</source>
        <translation>HTML · somente compilação Full (Linux/Windows)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Close</source>
        <translation>Fechar</translation>
    </message>
    <message>
        <location line="+39"/>
        <location line="+59"/>
        <location line="+38"/>
        <location line="+29"/>
        <location line="+23"/>
        <location line="+14"/>
        <source>Save failed</source>
        <translation>Falha ao salvar</translation>
    </message>
    <message>
        <location line="-162"/>
        <location line="+59"/>
        <location line="+38"/>
        <location line="+29"/>
        <location line="+23"/>
        <location line="+14"/>
        <source>Could not write %1</source>
        <translation>Não foi possível gravar %1</translation>
    </message>
    <message>
        <location line="-160"/>
        <location line="+59"/>
        <location line="+90"/>
        <location line="+15"/>
        <source>Saved → %1</source>
        <translation>Salvo → %1</translation>
    </message>
    <message>
        <location line="-150"/>
        <source>Copy failed — chart not ready.</source>
        <translation>Falha ao copiar — o gráfico não está pronto.</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+13"/>
        <source>Image copied to clipboard</source>
        <translation>Imagem copiada para a área de transferência</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Save chart as PNG</source>
        <translation>Salvar gráfico como PNG</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>PNG Image (*.png)</source>
        <translation>Imagem PNG (*.png)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Rendering %1× PNG…</source>
        <translation>Renderizando PNG %1×…</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+38"/>
        <source>Export failed</source>
        <translation>Falha na exportação</translation>
    </message>
    <message>
        <location line="-37"/>
        <location line="+38"/>
        <source>Vega-Lite chart did not finish rendering.</source>
        <translation>O gráfico Vega-Lite não terminou de renderizar.</translation>
    </message>
    <message>
        <location line="-14"/>
        <location line="+26"/>
        <source>SVG export</source>
        <translation>Exportação SVG</translation>
    </message>
    <message>
        <location line="-25"/>
        <source>SVG export requires the Charts Pack (Vega-Lite renderer).</source>
        <translation>A exportação SVG requer o pacote de gráficos (renderizador Vega-Lite).</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Save chart as SVG</source>
        <translation>Salvar gráfico como SVG</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>SVG Image (*.svg)</source>
        <translation>Imagem SVG (*.svg)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Rendering SVG…</source>
        <translation>Renderizando SVG…</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Saved → %1 (open in a browser to interact)</source>
        <translation>Salvo → %1 (abra em um navegador para interagir)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>SVG export requires the Charts Pack.</source>
        <translation>A exportação SVG requer o pacote de gráficos.</translation>
    </message>
    <message>
        <location line="+8"/>
        <location line="+20"/>
        <source>HTML export</source>
        <translation>Exportação HTML</translation>
    </message>
    <message>
        <location line="-19"/>
        <location line="+20"/>
        <source>Interactive HTML export requires the Charts Pack.</source>
        <translation>A exportação HTML interativa requer o pacote de gráficos.</translation>
    </message>
    <message>
        <location line="-16"/>
        <source>Save chart as interactive HTML</source>
        <translation>Salvar gráfico como HTML interativo</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>HTML Document (*.html)</source>
        <translation>Documento HTML (*.html)</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Saved → %1 (full hover/zoom in a browser)</source>
        <translation>Salvo → %1 (passar o mouse/zoom completos em um navegador)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Save chart spec as JSON</source>
        <translation>Salvar especificação do gráfico como JSON</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>JSON spec (*.json)</source>
        <translation>Especificação JSON (*.json)</translation>
    </message>
</context>
<context>
    <name>ChartRender</name>
    <message>
        <location filename="../src/chartrender.cpp" line="+260"/>
        <source>line/scatter spec needs &apos;x&apos; and &apos;y&apos; column names.</source>
        <translation>a especificação line/scatter precisa dos nomes de coluna &apos;x&apos; e &apos;y&apos;.</translation>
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
        <translation>o array de dados está vazio.</translation>
    </message>
    <message>
        <location line="-497"/>
        <source>bar spec needs &apos;x&apos; and &apos;y&apos; column names.</source>
        <translation>a especificação bar precisa dos nomes de coluna &apos;x&apos; e &apos;y&apos;.</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>no usable rows for bar chart.</source>
        <translation>nenhuma linha utilizável para o gráfico de barras.</translation>
    </message>
    <message>
        <location line="+108"/>
        <source>pie spec needs &apos;label&apos; + &apos;value&apos; (or &apos;x&apos; + &apos;y&apos;) column names.</source>
        <translation>a especificação pie precisa dos nomes de coluna &apos;label&apos; + &apos;value&apos; (ou &apos;x&apos; + &apos;y&apos;).</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>no usable rows for pie chart.</source>
        <translation>nenhuma linha utilizável para o gráfico de pizza.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>area spec needs &apos;x&apos; and &apos;y&apos; column names.</source>
        <translation>a especificação area precisa dos nomes de coluna &apos;x&apos; e &apos;y&apos;.</translation>
    </message>
    <message>
        <location line="+75"/>
        <source>horizontal-bar spec needs &apos;x&apos; (category) and &apos;y&apos; (value) column names.</source>
        <translation>a especificação horizontal-bar precisa dos nomes de coluna &apos;x&apos; (categoria) e &apos;y&apos; (valor).</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>no usable rows for horizontal-bar chart.</source>
        <translation>nenhuma linha utilizável para o gráfico de barras horizontais.</translation>
    </message>
    <message>
        <location line="+62"/>
        <source>multi-bar spec needs &apos;x&apos; (category) column name.</source>
        <translation>a especificação multi-bar precisa do nome de coluna &apos;x&apos; (categoria).</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>multi-bar spec needs &apos;y&apos; = array of value column names.</source>
        <translation>a especificação multi-bar precisa de &apos;y&apos; = array de nomes de colunas de valores.</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>value</source>
        <extracomment>Value-axis title when a chart plots several value columns.</extracomment>
        <translation>valor</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>histogram spec needs &apos;x&apos; (numeric column) name.</source>
        <translation>a especificação histogram precisa do nome de &apos;x&apos; (coluna numérica).</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>no numeric values in column &apos;%1&apos;.</source>
        <translation>nenhum valor numérico na coluna &apos;%1&apos;.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>freq(%1)</source>
        <extracomment>Histogram bar-set name; %1 is the column name.</extracomment>
        <translation>frequência(%1)</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Distribution of %1</source>
        <extracomment>Default histogram title; %1 is the column name.</extracomment>
        <translation>Distribuição de %1</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>frequency</source>
        <translation>frequência</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>boxplot spec needs &apos;x&apos; (category) and &apos;y&apos; (numeric) column names.</source>
        <translation>a especificação boxplot precisa dos nomes de coluna &apos;x&apos; (categoria) e &apos;y&apos; (numérica).</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>no usable rows for boxplot.</source>
        <translation>nenhuma linha utilizável para o boxplot.</translation>
    </message>
    <message>
        <location line="+169"/>
        <source>&lt;br&gt;%1% of %2 total</source>
        <extracomment>Bar hover; %1 is a percentage, %2 the category total.</extracomment>
        <translation>&lt;br&gt;%1% de %2 no total</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>&lt;b&gt;%1&lt;/b&gt;&lt;br&gt;min %2 · Q1 %3&lt;br&gt;med %4&lt;br&gt;Q3 %5 · max %6</source>
        <extracomment>Box-plot hover: minimum, first quartile, median, third quartile, maximum.</extracomment>
        <translation>&lt;b&gt;%1&lt;/b&gt;&lt;br&gt;mín. %2 · Q1 %3&lt;br&gt;mediana %4&lt;br&gt;Q3 %5 · máx. %6</translation>
    </message>
    <message>
        <location line="+111"/>
        <source>View larger · export PNG/SVG/HTML/Spec</source>
        <translation>Ampliar · exportar PNG/SVG/HTML/especificação</translation>
    </message>
    <message>
        <location line="+81"/>
        <source>%1 charts need the WebEngine-backed Vega renderer, which isn&apos;t available on macOS. Use a bar / line / scatter ```chart block instead.</source>
        <extracomment>%1 is a chart type keyword such as heatmap (not translated).</extracomment>
        <translation>Gráficos %1 precisam do renderizador Vega baseado em WebEngine, que não está disponível no macOS. Use um bloco ```chart de barras / linhas / dispersão.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 charts need the Full build (Linux/Windows) for the WebEngine-backed Vega renderer; the native ```chart types render in any build.</source>
        <extracomment>%1 is a chart type keyword such as heatmap (not translated).</extracomment>
        <translation>Gráficos %1 precisam da compilação Full (Linux/Windows) para o renderizador Vega baseado em WebEngine; os tipos nativos de ```chart funcionam em qualquer compilação.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Unsupported chart type: %1</source>
        <translation>Tipo de gráfico não suportado: %1</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>View larger · save as PNG · copy</source>
        <translation>Ampliar · salvar como PNG · copiar</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>Chart spec JSON parse error: %1</source>
        <translation>Erro ao analisar o JSON da especificação do gráfico: %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Chart spec must be a JSON object.</source>
        <translation>A especificação do gráfico deve ser um objeto JSON.</translation>
    </message>
</context>
<context>
    <name>CompareDialog</name>
    <message>
        <location filename="../src/compare.cpp" line="+1555"/>
        <source>Compare — %1 ↔ %2</source>
        <translation>Comparar — %1 ↔ %2</translation>
    </message>
</context>
<context>
    <name>CompareWidget</name>
    <message>
        <location line="-872"/>
        <source>Lock Editing</source>
        <translation>Bloquear edição</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Editing is unlocked. Lock to freeze the panes and recompare.</source>
        <translation>A edição está desbloqueada. Bloqueie para congelar os painéis e comparar de novo.</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+34"/>
        <source>Unlock Editing</source>
        <translation>Desbloquear edição</translation>
    </message>
    <message>
        <location line="-33"/>
        <source>Locked by default. Unlock to edit the compare panes directly.</source>
        <translation>Bloqueado por padrão. Desbloqueie para editar os painéis de comparação diretamente.</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>&lt; Prev</source>
        <translation>&lt; Anterior</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Next &gt;</source>
        <translation>Próximo &gt;</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Recompare</source>
        <translation>Comparar de novo</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Close</source>
        <translation>Fechar</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Close the compare view</source>
        <translation>Fechar a visualização de comparação</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Ignore spaces</source>
        <translation>Ignorar espaços</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Ignore case</source>
        <translation>Ignorar maiúsculas/minúsculas</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Ignore empty lines</source>
        <translation>Ignorar linhas vazias</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Diff only</source>
        <translation>Só diferenças</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>ON (default): show only Added / Deleted / Changed rows. Untick to see the full files with matching lines included. Original line numbers are preserved in the gutter either way.</source>
        <translation>LIGADO (padrão): mostra apenas as linhas Adicionadas / Excluídas / Alteradas. Desmarque para ver os arquivos completos, incluindo as linhas iguais. Os números de linha originais são mantidos na margem em ambos os casos.</translation>
    </message>
    <message>
        <location line="+86"/>
        <source>Left file</source>
        <translation>Arquivo da esquerda</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Right file</source>
        <translation>Arquivo da direita</translation>
    </message>
    <message>
        <location line="+182"/>
        <source>These files differ too much to compare line by line quickly; the changes shown may not be the smallest set.</source>
        <translation>Estes arquivos diferem demais para serem comparados linha por linha com rapidez; as alterações mostradas podem não ser o menor conjunto.</translation>
    </message>
    <message>
        <location line="+266"/>
        <source>✓ Files are identical — %1 lines</source>
        <translation>✓ Os arquivos são idênticos — %1 linhas</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>+%1 added   -%2 removed   %3 diffs   %4 lines</source>
        <translation>+%1 adicionadas   -%2 removidas   %3 diferenças   %4 linhas</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Notepatra — Compare</source>
        <translation>Notepatra — Comparar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The two files are identical.

No differences found.</source>
        <translation>Os dois arquivos são idênticos.

Nenhuma diferença encontrada.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Close comparison</source>
        <translation>Fechar comparação</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Keep open</source>
        <translation>Manter aberto</translation>
    </message>
    <message>
        <location line="+47"/>
        <location line="+13"/>
        <source>Diff %1/%2</source>
        <translation>Diferença %1/%2</translation>
    </message>
    <message>
        <location line="+146"/>
        <source>Hunk %1/%2  ·  rows %3–%4</source>
        <translation>Bloco %1/%2  ·  linhas %3–%4</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Jump →</source>
        <translation>Ir →</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Scroll the diff to this hunk</source>
        <translation>Rolar o diff até este bloco</translation>
    </message>
</context>
<context>
    <name>CurlConvert</name>
    <message>
        <location filename="../src/curl_convert.cpp" line="+152"/>
        <source>Unterminated &apos; quote.</source>
        <translation>Aspa &apos; não fechada.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Unterminated $&apos; quote.</source>
        <translation>Aspa $&apos; não fechada.</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Unterminated &quot; quote.</source>
        <translation>Aspa &quot; não fechada.</translation>
    </message>
    <message>
        <location line="+113"/>
        <source>Not a curl command (it must start with curl).</source>
        <translation>Não é um comando curl (ele deve começar com curl).</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Ignored -H &apos;%1&apos; (curl uses it to remove a header).</source>
        <translation>-H &apos;%1&apos; ignorado (o curl o usa para remover um cabeçalho).</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Ignored malformed header: %1</source>
        <translation>Cabeçalho malformado ignorado: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Body from file %1 was not read; paste the body into the Body tab.</source>
        <translation>O corpo do arquivo %1 não foi lido; cole o corpo na aba Corpo.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>--data-urlencode %1 reads a file; it was not read.</source>
        <translation>--data-urlencode %1 lê um arquivo; ele não foi lido.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>--json %1 reads a file; it was not read.</source>
        <translation>--json %1 lê um arquivo; ele não foi lido.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>-u without a password: the Authorization header uses an empty password.</source>
        <translation>-u sem senha: o cabeçalho Authorization usa uma senha vazia.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Cookie file %1 was not read.</source>
        <translation>O arquivo de cookies %1 não foi lido.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>-k ignored: TLS certificate checks stay on.</source>
        <translation>-k ignorado: as verificações de certificado TLS continuam ativas.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>-L noted: the REST client shows redirects instead of following them.</source>
        <translation>-L registrado: o cliente REST mostra os redirecionamentos em vez de segui-los.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>-F (multipart form) is not supported; that part was skipped.</source>
        <translation>-F (formulário multipart) não é suportado; essa parte foi ignorada.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Ignored extra URL: %1</source>
        <translation>URL extra ignorada: %1</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Option %1 needs a value.</source>
        <translation>A opção %1 precisa de um valor.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Option -%1 needs a value.</source>
        <translation>A opção -%1 precisa de um valor.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>No URL found in the curl command.</source>
        <translation>Nenhuma URL encontrada no comando curl.</translation>
    </message>
</context>
<context>
    <name>DbConnectionsDialog</name>
    <message>
        <location filename="../src/dbconnections.cpp" line="+2717"/>
        <source>Database Connections</source>
        <translation>Conexões de banco de dados</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>+ New</source>
        <translation>+ Nova</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Delete</source>
        <translation>Excluir</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>(custom — pick a driver below)</source>
        <translation>(personalizado — escolha um driver abaixo)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>SQL Server (localhost, ODBC)</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>SQL Server (localhost, ODBC)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>SQL Server (Notepatra local Docker, port 14330)</source>
        <translation>SQL Server (Docker local do Notepatra, porta 14330)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>SQL Server Express (named instance, ODBC)</source>
        <translation>SQL Server Express (instância nomeada, ODBC)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Azure SQL Database (ODBC)</source>
        <translation>Banco de Dados SQL do Azure (ODBC)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>PostgreSQL (localhost)</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>PostgreSQL (localhost)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>MySQL / MariaDB (localhost)</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>MySQL / MariaDB (localhost)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>SQLite (file on disk)</source>
        <translation>SQLite (arquivo no disco)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>DuckDB (file or :memory:)</source>
        <translation>DuckDB (arquivo ou :memory:)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>default</source>
        <translation>padrão</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Browse...</source>
        <translation>Procurar...</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Preset:</source>
        <translation>Predefinição:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Name:</source>
        <translation>Nome:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Driver:</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Driver:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Host:</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Host:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Port:</source>
        <translation>Porta:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Database:</source>
        <translation>Banco de dados:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Username:</source>
        <translation>Usuário:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Password:</source>
        <translation>Senha:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Options:</source>
        <translation>Opções:</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Save Changes</source>
        <translation>Salvar alterações</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Test</source>
        <translation>Testar</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Drivers not installed on this system: %1.</source>
        <translation>Drivers não instalados neste sistema: %1.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>All drivers available.</source>
        <translation>Todos os drivers disponíveis.</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>All sources (*.duckdb *.db *.csv *.parquet *.json);;DuckDB files (*.duckdb *.db);;CSV (*.csv);;Parquet (*.parquet);;JSON (*.json *.ndjson);;All files (*)</source>
        <translation>Todas as fontes (*.duckdb *.db *.csv *.parquet *.json);;Arquivos DuckDB (*.duckdb *.db);;CSV (*.csv);;Parquet (*.parquet);;JSON (*.json *.ndjson);;Todos os arquivos (*)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>SQLite databases (*.db *.sqlite *.sqlite3);;All files (*)</source>
        <translation>Bancos de dados SQLite (*.db *.sqlite *.sqlite3);;Todos os arquivos (*)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Select database file</source>
        <translation>Selecionar arquivo de banco de dados</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>(unnamed)</source>
        <translation>(sem nome)</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>New connection %1</source>
        <extracomment>Default name of a newly added database connection; %1 is its number.</extracomment>
        <translation>Nova conexão %1</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Delete connection?</source>
        <translation>Excluir a conexão?</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Delete &apos;%1&apos;? This cannot be undone.</source>
        <translation>Excluir &apos;%1&apos;? Isso não pode ser desfeito.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Saved changes (not yet written to disk — click OK to commit).</source>
        <translation>Alterações salvas (ainda não gravadas no disco — clique em OK para confirmar).</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>✓ Connected successfully.</source>
        <translation>✓ Conectado com sucesso.</translation>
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
            <numerusform>Você está prestes a excluir &lt;b&gt;%n&lt;/b&gt; conexão de banco de dados salva (todas). O arquivo de conexões salvas será apagado.</numerusform>
            <numerusform>Você está prestes a excluir &lt;b&gt;todas as %n&lt;/b&gt; conexões de banco de dados salvas. O arquivo de conexões salvas será apagado.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+4"/>
        <source>You are about to remove &lt;b&gt;%n&lt;/b&gt; saved database connection(s) (was %1, now %2). The change writes immediately to disk.</source>
        <extracomment>%n = connections removed, %1 = count before, %2 = count after</extracomment>
        <translation>
            <numerusform>Você está prestes a remover &lt;b&gt;%n&lt;/b&gt; conexão de banco de dados salva (eram %1, agora %2). A alteração é gravada imediatamente no disco.</numerusform>
            <numerusform>Você está prestes a remover &lt;b&gt;%n&lt;/b&gt; conexões de banco de dados salvas (eram %1, agora %2). A alteração é gravada imediatamente no disco.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Confirm deletion</source>
        <translation>Confirmar exclusão</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&lt;b&gt;This cannot be undone.&lt;/b&gt; Continue?</source>
        <translation>&lt;b&gt;Isso não pode ser desfeito.&lt;/b&gt; Continuar?</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Save failed</source>
        <translation>Falha ao salvar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not write %1</source>
        <translation>Não foi possível gravar %1</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>/path/to/your.db</source>
        <translation>/caminho/para/seu.db</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Optional: QSQLITE_OPEN_URI=1, QSQLITE_BUSY_TIMEOUT=5000, etc.</source>
        <translation>Opcional: QSQLITE_OPEN_URI=1, QSQLITE_BUSY_TIMEOUT=5000 etc.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>:memory:    or    /path/to/file.duckdb    or    /path/to/file.csv    or    /path/to/file.parquet    or    s3://bucket/key</source>
        <translation>:memory:    ou    /caminho/para/arquivo.duckdb    ou    /caminho/para/arquivo.csv    ou    /caminho/para/arquivo.parquet    ou    s3://bucket/key</translation>
    </message>
    <message>
        <source>:memory:    or    /path/to.duckdb    or    /path/to.csv    or    /path/to.parquet    or    s3://bucket/key</source>
        <translation type="vanished">:memory:    ou    /caminho/para.duckdb    ou    /caminho/para.csv    ou    /caminho/para.parquet    ou    s3://bucket/key</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>S3 only: region;access_key_id;secret;session_token  (leave empty for non-S3)</source>
        <translation>Somente S3: region;access_key_id;secret;session_token  (deixe vazio se não for S3)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>e.g. master, NotepatraTest, tempdb</source>
        <translation>ex.: master, NotepatraTest, tempdb</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>127.0.0.1   (or SERVER\INSTANCE for named instances)</source>
        <translation>127.0.0.1   (ou SERVER\INSTANCE para instâncias nomeadas)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>sa   (leave empty for Windows Auth)</source>
        <translation>sa   (deixe vazio para Autenticação do Windows)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>DRIVER={ODBC Driver 18 for SQL Server};Encrypt=no   (add Trusted_Connection=yes for Windows Auth)</source>
        <translation>DRIVER={ODBC Driver 18 for SQL Server};Encrypt=no   (adicione Trusted_Connection=yes para Autenticação do Windows)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>e.g. postgres, myapp_dev</source>
        <translation>ex.: postgres, myapp_dev</translation>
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
        <translatorcomment>same-as-source</translatorcomment>
        <translation>postgres</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Optional: sslmode=disable;connect_timeout=10  (use sslmode=require for production / managed PG)</source>
        <translation>Opcional: sslmode=disable;connect_timeout=10  (use sslmode=require em produção / PG gerenciado)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>e.g. mysql, myapp_dev</source>
        <translation>ex.: mysql, myapp_dev</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>root</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>root</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Optional: SSL_CA=/path/to/ca.pem;MYSQL_OPT_CONNECT_TIMEOUT=10</source>
        <translation>Opcional: SSL_CA=/path/to/ca.pem;MYSQL_OPT_CONNECT_TIMEOUT=10</translation>
    </message>
    <message>
        <location line="+57"/>
        <source>paste from MSSQL_SA_PASSWORD in docker/sql-server-local.yml</source>
        <translation>cole o MSSQL_SA_PASSWORD de docker/sql-server-local.yml</translation>
    </message>
    <message>
        <location line="+77"/>
        <source>&lt;b&gt;SQL Server / ODBC driver is missing.&lt;/b&gt;&lt;br&gt;&lt;b&gt;Linux (Debian/Ubuntu):&lt;/b&gt; install Qt&apos;s ODBC plugin &lt;i&gt;and&lt;/i&gt; Microsoft&apos;s ODBC driver:&lt;br&gt;&lt;code&gt;sudo apt-get install libqt5sql5-odbc unixodbc-dev&lt;/code&gt;&lt;br&gt;&lt;code&gt;curl https://packages.microsoft.com/keys/microsoft.asc | sudo gpg --dearmor -o /usr/share/keyrings/microsoft-prod.gpg&lt;/code&gt;&lt;br&gt;&lt;code&gt;sudo ACCEPT_EULA=Y apt-get install msodbcsql18&lt;/code&gt;&lt;br&gt;&lt;b&gt;macOS:&lt;/b&gt; &lt;code&gt;brew tap microsoft/mssql-release &amp;amp;&amp;amp; HOMEBREW_ACCEPT_EULA=Y brew install msodbcsql18 unixodbc&lt;/code&gt;&lt;br&gt;&lt;b&gt;Windows:&lt;/b&gt; already bundled with Qt — restart Notepatra.</source>
        <translation>&lt;b&gt;O driver SQL Server / ODBC está ausente.&lt;/b&gt;&lt;br&gt;&lt;b&gt;Linux (Debian/Ubuntu):&lt;/b&gt; instale o plugin ODBC do Qt &lt;i&gt;e&lt;/i&gt; o driver ODBC da Microsoft:&lt;br&gt;&lt;code&gt;sudo apt-get install libqt5sql5-odbc unixodbc-dev&lt;/code&gt;&lt;br&gt;&lt;code&gt;curl https://packages.microsoft.com/keys/microsoft.asc | sudo gpg --dearmor -o /usr/share/keyrings/microsoft-prod.gpg&lt;/code&gt;&lt;br&gt;&lt;code&gt;sudo ACCEPT_EULA=Y apt-get install msodbcsql18&lt;/code&gt;&lt;br&gt;&lt;b&gt;macOS:&lt;/b&gt; &lt;code&gt;brew tap microsoft/mssql-release &amp;amp;&amp;amp; HOMEBREW_ACCEPT_EULA=Y brew install msodbcsql18 unixodbc&lt;/code&gt;&lt;br&gt;&lt;b&gt;Windows:&lt;/b&gt; já vem com o Qt — reinicie o Notepatra.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>&lt;b&gt;PostgreSQL driver is missing.&lt;/b&gt;&lt;br&gt;&lt;b&gt;Linux:&lt;/b&gt; &lt;code&gt;sudo apt-get install libqt5sql5-psql&lt;/code&gt;&lt;br&gt;&lt;b&gt;macOS:&lt;/b&gt; already bundled with &lt;code&gt;brew install qt@5&lt;/code&gt;&lt;br&gt;&lt;b&gt;Windows:&lt;/b&gt; already bundled with Qt — restart Notepatra.</source>
        <translation>&lt;b&gt;O driver PostgreSQL está ausente.&lt;/b&gt;&lt;br&gt;&lt;b&gt;Linux:&lt;/b&gt; &lt;code&gt;sudo apt-get install libqt5sql5-psql&lt;/code&gt;&lt;br&gt;&lt;b&gt;macOS:&lt;/b&gt; já vem com &lt;code&gt;brew install qt@5&lt;/code&gt;&lt;br&gt;&lt;b&gt;Windows:&lt;/b&gt; já vem com o Qt — reinicie o Notepatra.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&lt;b&gt;MySQL driver is missing.&lt;/b&gt;&lt;br&gt;&lt;b&gt;Linux:&lt;/b&gt; &lt;code&gt;sudo apt-get install libqt5sql5-mysql&lt;/code&gt;&lt;br&gt;&lt;b&gt;macOS:&lt;/b&gt; already bundled with &lt;code&gt;brew install qt@5&lt;/code&gt;&lt;br&gt;&lt;b&gt;Windows:&lt;/b&gt; already bundled with Qt — restart Notepatra.</source>
        <translation>&lt;b&gt;O driver MySQL está ausente.&lt;/b&gt;&lt;br&gt;&lt;b&gt;Linux:&lt;/b&gt; &lt;code&gt;sudo apt-get install libqt5sql5-mysql&lt;/code&gt;&lt;br&gt;&lt;b&gt;macOS:&lt;/b&gt; já vem com &lt;code&gt;brew install qt@5&lt;/code&gt;&lt;br&gt;&lt;b&gt;Windows:&lt;/b&gt; já vem com o Qt — reinicie o Notepatra.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&lt;b&gt;DuckDB isn&apos;t in this Lite build.&lt;/b&gt; Download the &lt;b&gt;Full&lt;/b&gt; release — Linux, macOS and Windows Full all bundle the DuckDB v1.1.3 engine next to the binary. (Developers can also build the Full flavor from source with &lt;code&gt;-DNOTEPATRA_FULL=ON&lt;/code&gt;.)</source>
        <translation>&lt;b&gt;O DuckDB não está nesta compilação Lite.&lt;/b&gt; Baixe a versão &lt;b&gt;Full&lt;/b&gt; — as compilações Full para Linux, macOS e Windows incluem o mecanismo DuckDB v1.1.3 ao lado do binário. (Desenvolvedores também podem compilar a variante Full a partir do código-fonte com &lt;code&gt;-DNOTEPATRA_FULL=ON&lt;/code&gt;.)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;b&gt;%1 plugin is not available on this system.&lt;/b&gt;</source>
        <translation>&lt;b&gt;O plugin %1 não está disponível neste sistema.&lt;/b&gt;</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>&lt;b&gt;Tip:&lt;/b&gt; for a local SQL Server, run &lt;code&gt;bash scripts/sql-server-local-setup.sh&lt;/code&gt; to spin up a Docker container + seed a sample DB. Named instances (&lt;code&gt;SERVER\SQLEXPRESS&lt;/code&gt;) use the SQL Browser service — leave Port at &lt;i&gt;default&lt;/i&gt;. Windows Auth: clear Username + add &lt;code&gt;Trusted_Connection=yes&lt;/code&gt; in Options.</source>
        <translation>&lt;b&gt;Dica:&lt;/b&gt; para um SQL Server local, execute &lt;code&gt;bash scripts/sql-server-local-setup.sh&lt;/code&gt; para criar um contêiner Docker + popular um banco de exemplo. Instâncias nomeadas (&lt;code&gt;SERVER\SQLEXPRESS&lt;/code&gt;) usam o serviço SQL Browser — deixe a Porta em &lt;i&gt;padrão&lt;/i&gt;. Autenticação do Windows: limpe o Usuário + adicione &lt;code&gt;Trusted_Connection=yes&lt;/code&gt; em Opções.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>&lt;b&gt;Tip:&lt;/b&gt; for managed Postgres (RDS, Cloud SQL, Neon), add &lt;code&gt;sslmode=require&lt;/code&gt; in Options. For Unix-socket connections, leave Host empty and put the socket dir in Options as &lt;code&gt;host=/var/run/postgresql&lt;/code&gt;.</source>
        <translation>&lt;b&gt;Dica:&lt;/b&gt; para Postgres gerenciado (RDS, Cloud SQL, Neon), adicione &lt;code&gt;sslmode=require&lt;/code&gt; em Opções. Para conexões por socket Unix, deixe o Host vazio e coloque o diretório do socket em Opções como &lt;code&gt;host=/var/run/postgresql&lt;/code&gt;.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&lt;b&gt;Tip:&lt;/b&gt; for TLS-required servers (RDS, PlanetScale), add &lt;code&gt;SSL_CA=/path/to/ca.pem&lt;/code&gt; in Options. For Unix sockets, set Host to an empty string and add &lt;code&gt;UNIX_SOCKET=/var/run/mysqld/mysqld.sock&lt;/code&gt; in Options.</source>
        <translation>&lt;b&gt;Dica:&lt;/b&gt; para servidores que exigem TLS (RDS, PlanetScale), adicione &lt;code&gt;SSL_CA=/path/to/ca.pem&lt;/code&gt; em Opções. Para sockets Unix, defina o Host como uma string vazia e adicione &lt;code&gt;UNIX_SOCKET=/var/run/mysqld/mysqld.sock&lt;/code&gt; em Opções.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&lt;b&gt;Tip:&lt;/b&gt; SQLite is file-based — no host / port / credentials. Use &lt;b&gt;Browse…&lt;/b&gt; to pick the .db file. The file is created if it doesn&apos;t exist on first connect.</source>
        <translation>&lt;b&gt;Dica:&lt;/b&gt; o SQLite é baseado em arquivo — sem host / porta / credenciais. Use &lt;b&gt;Procurar…&lt;/b&gt; para escolher o arquivo .db. O arquivo é criado na primeira conexão, se não existir.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;b&gt;Tip:&lt;/b&gt; the Database field accepts &lt;code&gt;:memory:&lt;/code&gt;, a .duckdb file, or a path to CSV / Parquet / JSON / S3 — DuckDB reads them all directly. For S3 sources, fill Options with &lt;code&gt;region;access_key_id;secret;session_token&lt;/code&gt;.</source>
        <translation>&lt;b&gt;Dica:&lt;/b&gt; o campo Banco de dados aceita &lt;code&gt;:memory:&lt;/code&gt;, um arquivo .duckdb ou um caminho para CSV / Parquet / JSON / S3 — o DuckDB lê todos diretamente. Para fontes S3, preencha Opções com &lt;code&gt;region;access_key_id;secret;session_token&lt;/code&gt;.</translation>
    </message>
</context>
<context>
    <name>DbTreeDialog</name>
    <message>
        <location filename="../src/dbtree.cpp" line="+282"/>
        <source>Database Browser</source>
        <translation>Navegador de banco de dados</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Browse your saved database connections. Click a connection to load its tables (lazy — only fetched on click). Right-click a table for schema export, sampling, or quick queries.</source>
        <translation>Explore suas conexões de banco de dados salvas. Clique em uma conexão para carregar as tabelas dela (sob demanda — só são buscadas ao clicar). Clique com o botão direito em uma tabela para exportar o esquema, obter amostras ou fazer consultas rápidas.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Connection:</source>
        <translation>Conexão:</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>(no connections saved)</source>
        <translation>(nenhuma conexão salva)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>↻ Refresh</source>
        <translation>↻ Atualizar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Re-introspect the selected connection</source>
        <translation>Inspecionar novamente a conexão selecionada</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Filter:</source>
        <translation>Filtro:</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>type to filter tables / columns</source>
        <translation>digite para filtrar tabelas / colunas</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Object</source>
        <translation>Objeto</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Type</source>
        <translation>Tipo</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Detail</source>
        <translation>Detalhe</translation>
    </message>
    <message>
        <source>No DB connections saved. Add one in Tools → Database Connections.</source>
        <translation type="vanished">Nenhuma conexão de banco de dados salva. Adicione uma em Ferramentas → Conexões de banco de dados.</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>Click a connection to load its schema.</source>
        <translation>Clique em uma conexão para carregar o esquema dela.</translation>
    </message>
    <message>
        <location line="+12"/>
        <location line="+36"/>
        <source>(click to load)</source>
        <translation>(clique para carregar)</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>✗ Connection &apos;%1&apos; not found</source>
        <translation>✗ Conexão &apos;%1&apos; não encontrada</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Loading schema for %1 …</source>
        <translation>Carregando o esquema de %1 …</translation>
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
        <translation>(padrão)</translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n tables</source>
        <translation>
            <numerusform>%n tabela</numerusform>
            <numerusform>%n tabelas</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>%n cols</source>
        <translation>
            <numerusform>%n coluna</numerusform>
            <numerusform>%n colunas</numerusform>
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
        <translation>Nenhuma conexão de banco de dados salva. Adicione uma com Gerenciar conexões… na linha Dados do painel da IA.</translation>
    </message>
    <message>
        <location line="+92"/>
        <source>(no tables)</source>
        <translation>(nenhuma tabela)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 connected — 0 tables</source>
        <translation>%1 conectado — 0 tabelas</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>%1 connected — %2 tables across %3 schemas</source>
        <translation>%1 conectado — %2 tabelas em %3 esquemas</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Send schema to AI</source>
        <translation>Enviar esquema para a IA</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sample 10 rows (clipboard)</source>
        <translation>Amostra de 10 linhas (área de transferência)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy SELECT * (clipboard)</source>
        <translation>Copiar SELECT * (área de transferência)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✓ Schema for %1 pinned for next AI prompt</source>
        <translation>✓ Esquema de %1 fixado para o próximo prompt da IA</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>✓ SELECT … LIMIT 10 copied to clipboard</source>
        <translation>✓ SELECT … LIMIT 10 copiado para a área de transferência</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>✓ SELECT * copied to clipboard</source>
        <translation>✓ SELECT * copiado para a área de transferência</translation>
    </message>
</context>
<context>
    <name>DiagramAiDialog</name>
    <message>
        <location filename="../src/diagram/diagram_ai_dialog.cpp" line="+66"/>
        <source>Generate diagram with AI</source>
        <translation>Gerar diagrama com IA</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Model:</source>
        <translation>Modelo:</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Describe the diagram you want:</source>
        <translation>Descreva o diagrama que você quer:</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>e.g. A user-login flow: enter credentials, validate, go to the dashboard on success or show an error and retry. Users are stored in a database.</source>
        <translation>ex.: Um fluxo de login de usuário: inserir credenciais, validar, ir para o painel em caso de sucesso ou mostrar um erro e tentar de novo. Os usuários ficam armazenados em um banco de dados.</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+47"/>
        <source>Generate</source>
        <translation>Gerar</translation>
    </message>
    <message>
        <location line="-40"/>
        <source>Review — edit freely before inserting:</source>
        <translation>Revisão — edite à vontade antes de inserir:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Generated .npd appears here for review.</source>
        <translation>O .npd gerado aparece aqui para revisão.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Insert</source>
        <translation>Inserir</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Generating…</source>
        <translation>Gerando…</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Type a description first.</source>
        <translation>Digite uma descrição primeiro.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Generating with the local model…</source>
        <translation>Gerando com o modelo local…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Generating with %1…</source>
        <translation>Gerando com %1…</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Review the .npd above, then Insert (or Generate again).</source>
        <translation>Revise o .npd acima e depois clique em Inserir (ou Gerar de novo).</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Generation failed: %1</source>
        <translation>Falha na geração: %1</translation>
    </message>
</context>
<context>
    <name>DiagramEditor</name>
    <message>
        <location filename="../src/diagram/diagram_editor.cpp" line="+49"/>
        <source>New</source>
        <comment>menu button: new diagram from a template</comment>
        <translation>Novo</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Start a new diagram from a template</source>
        <translation>Começar um novo diagrama a partir de um modelo</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Flow chart</source>
        <translation>Fluxograma</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>ER diagram</source>
        <translation>Diagrama ER</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>System design</source>
        <translation>Projeto de sistema</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Open</source>
        <comment>verb: open a diagram file</comment>
        <translation>Abrir</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Open a .npd diagram file</source>
        <translation>Abrir um arquivo de diagrama .npd</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Save</source>
        <translation>Salvar</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Save the .npd source</source>
        <translation>Salvar o código-fonte .npd</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>AI Generate</source>
        <translation>Gerar com IA</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Describe a diagram in words; review the generated .npd before inserting</source>
        <translation>Descreva um diagrama em palavras; revise o .npd gerado antes de inserir</translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+222"/>
        <source>Import Mermaid</source>
        <translation>Importar Mermaid</translation>
    </message>
    <message>
        <location line="-220"/>
        <source>Paste a Mermaid flowchart and convert it to .npd</source>
        <translation>Colar um fluxograma Mermaid e convertê-lo para .npd</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Export</source>
        <translation>Exportar</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Export the rendered diagram</source>
        <translation>Exportar o diagrama renderizado</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Fit</source>
        <comment>button: fit the diagram to the view</comment>
        <translation>Ajustar</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Fit the diagram to the view</source>
        <translation>Ajustar o diagrama à visualização</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Help</source>
        <translation>Ajuda</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>How to create a diagram + .npd syntax (shapes, icons, arrows)</source>
        <translation>Como criar um diagrama + sintaxe .npd (formas, ícones, setas)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>New diagram</source>
        <translation>Novo diagrama</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Write .npd here — or pick New ▾ for a template.

node a (Start)
node b [Process]
a -&gt; b : go</source>
        <extracomment>The lines after the blank line are .npd source code: keep them unchanged.</extracomment>
        <translation>Escreva o .npd aqui — ou escolha Novo ▾ para um modelo.

node a (Start)
node b [Process]
a -&gt; b : go</translation>
    </message>
    <message>
        <location line="+73"/>
        <source>%1 · %2 · parsed clean</source>
        <extracomment>%1 = &quot;N node(s)&quot;, %2 = &quot;N edge(s)&quot;</extracomment>
        <translation>%1 · %2 · analisado sem erros</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n node(s)</source>
        <translation>
            <numerusform>%n nó</numerusform>
            <numerusform>%n nós</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n edge(s)</source>
        <translation>
            <numerusform>%n aresta</numerusform>
            <numerusform>%n arestas</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+4"/>
        <source>%1 · (%n node(s))</source>
        <extracomment>%1 is a .npd parse error (English; it is shared with the AI and MCP tools).</extracomment>
        <translation>
            <numerusform>%1 · (%n nó)</numerusform>
            <numerusform>%1 · (%n nós)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+17"/>
        <location line="+4"/>
        <source>Open diagram</source>
        <translation>Abrir diagrama</translation>
    </message>
    <message>
        <location line="-4"/>
        <source>Notepatra diagram (*.npd);;All files (*)</source>
        <translation>Diagrama do Notepatra (*.npd);;Todos os arquivos (*)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Could not read:
%1</source>
        <translation>Não foi possível ler:
%1</translation>
    </message>
    <message>
        <location line="+12"/>
        <location line="+18"/>
        <source>Save diagram</source>
        <translation>Salvar diagrama</translation>
    </message>
    <message>
        <location line="-17"/>
        <source>Notepatra diagram (*.npd)</source>
        <translation>Diagrama do Notepatra (*.npd)</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Could not write:
%1</source>
        <translation>Não foi possível gravar:
%1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Could not write:
%1

%2</source>
        <translation>Não foi possível gravar:
%1

%2</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Export diagram</source>
        <translation>Exportar diagrama</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 (*.%2);;All files (*)</source>
        <extracomment>File-dialog filter; %1 is a format name such as PNG, %2 its extension.</extracomment>
        <translation>%1 (*.%2);;Todos os arquivos (*)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Exported %1</source>
        <translation>%1 exportado</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Paste a Mermaid flowchart, then Import:</source>
        <translation>Cole um fluxograma Mermaid e clique em Importar:</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Import</source>
        <translation>Importar</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Nothing to import.</source>
        <translation>Nada para importar.</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Diagrams — how to create one</source>
        <translation>Diagramas — como criar um</translation>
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
&lt;h2&gt;Três maneiras de criar um diagrama&lt;/h2&gt;
&lt;ol&gt;
&lt;li&gt;&lt;b&gt;Gerar com IA&lt;/b&gt; — clique, descreva o que você quer em linguagem comum
    (&quot;um fluxo de login com validação; usuários em um banco de dados&quot;), revise o
    diagrama gerado e clique em Inserir. &lt;i&gt;Nenhuma sintaxe para aprender.&lt;/i&gt;&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Novo&lt;/b&gt; — comece de um modelo de Fluxo, ER ou Sistema e ajuste.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Escreva .npd&lt;/b&gt; no painel esquerdo — a tela de desenho à direita é atualizada enquanto você digita.
    (Ou &lt;b&gt;Importar Mermaid&lt;/b&gt; se você já tiver um fluxograma Mermaid.)&lt;/li&gt;
&lt;/ol&gt;

&lt;h3&gt;Formas — o contorno ao redor de um nó&lt;/h3&gt;
&lt;pre&gt;node a (Start)          pílula   — início / fim
node b [Process]        caixa    — padrão
node c {Valid?}         losango  — decisão
node d ([Users])        cilindro — banco de dados&lt;/pre&gt;

&lt;h3&gt;Ícones — glifos ricos&lt;/h3&gt;
&lt;pre&gt;icon db :database &quot;Users DB&quot;&lt;/pre&gt;
&lt;p&gt;Nomes de ícones: &lt;code&gt;database, server, user, patient, hospital, document,
cloud, gear, table, process, decision, chart&lt;/code&gt;.&lt;/p&gt;

&lt;h3&gt;Setas &amp;amp; conexões&lt;/h3&gt;
&lt;pre&gt;a -&amp;gt; b                  seta de a para b
a -&amp;gt; b : yes            seta com rótulo (espaço antes dos dois-pontos)
a &amp;lt;-&amp;gt; b : sync          bidirecional (rótulo opcional)
a -.-&amp;gt; b                tracejada — assíncrona / opcional / melhor esforço
a &amp;lt;.-&amp;gt; b                tracejada nos dois sentidos
a -&amp;gt; b -&amp;gt; c : ok        cadeia — a para b, depois b para c; o rótulo vai no último trecho&lt;/pre&gt;
&lt;p&gt;As cores vão nas linhas de &lt;b&gt;node&lt;/b&gt; (veja abaixo), não nas linhas de conexão.&lt;/p&gt;

&lt;h3&gt;Formas limpas — detalhes ao passar o mouse&lt;/h3&gt;
&lt;pre&gt;node dash [Dashboard] :: &quot;Loads the saved session and open tabs&quot;&lt;/pre&gt;
&lt;p&gt;O texto curto fica na forma; o texto completo aparece quando você passa o mouse sobre o nó.&lt;/p&gt;

&lt;h3&gt;Colorir símbolos individuais (opcional)&lt;/h3&gt;
&lt;pre&gt;node start (Start) green
node proc  [Process] #1565c0
node check {Valid?} orange
node err   [Error] red&lt;/pre&gt;
&lt;p&gt;Adicione uma cor &lt;b&gt;depois da forma&lt;/b&gt; — um valor &lt;code&gt;#hex&lt;/code&gt; (&lt;code&gt;#1565c0&lt;/code&gt;)
ou um nome comum em inglês (green, blue, orange, red, teal, purple…). Em uma paleta &lt;b&gt;clara&lt;/b&gt;
(paper, slate) o nó é &lt;b&gt;tingido&lt;/b&gt;: um tom suave da cor, uma borda com a cor
plena e o texto escuro normal. Em uma paleta &lt;b&gt;escura&lt;/b&gt; o nó é preenchido com a cor sólida e
texto com contraste automático. De qualquer forma, continua legível. Nós sem cor mantêm a
&lt;b&gt;paleta&lt;/b&gt; do diagrama, então deixar todos sem cor dá o visual monocromático limpo.&lt;/p&gt;
&lt;p&gt;A cor funciona em &lt;b&gt;todo tipo de nó e todo diagrama&lt;/b&gt; — caixas, pílulas, decisões,
cilindros de banco de dados (&lt;code&gt;node t ([Table]) green&lt;/code&gt;) e ícones
(&lt;code&gt;icon db :database &quot;DB&quot; #1565c0&lt;/code&gt;) em diagramas de fluxo, ER &lt;em&gt;e&lt;/em&gt; de sistema.
A cor vem depois da forma e antes de qualquer &lt;code&gt;::&lt;/code&gt; de dica.&lt;/p&gt;

&lt;h3&gt;Agrupar, anotar, explicar&lt;/h3&gt;
&lt;pre&gt;group &quot;Edge tier&quot; : cdn api      desenha um contêiner com rótulo atrás desses nós
note api &quot;Rate-limited to 100 rps&quot;   um pequeno cartão fixado ao lado do nó
legend dashed &quot;async&quot;            linha da legenda — amostra de linha tracejada
legend #cc785c &quot;hot path&quot;        linha da legenda — amostra de cor&lt;/pre&gt;
&lt;p&gt;Todo id em um &lt;code&gt;group&lt;/code&gt; deve ser um nó real, e um nó pode estar em
&lt;b&gt;um&lt;/b&gt; só grupo. A caixa de legenda só aparece quando você escreve pelo menos uma
linha &lt;code&gt;legend&lt;/code&gt;.&lt;/p&gt;

&lt;h3&gt;Título, direção, paleta, legenda de texto&lt;/h3&gt;
&lt;pre&gt;diagram flow            flow | er | system
title &quot;User Login&quot;
direction LR            TB (de cima para baixo, padrão) | LR (da esquerda para a direita)
palette auto            auto | paper | slate | clay | ocean | forest | mono | default
textbox &quot;A caption shown under the diagram.&quot;&lt;/pre&gt;
&lt;p&gt;&lt;b&gt;auto&lt;/b&gt; (o padrão quando você não escreve uma linha palette) segue o tema do aplicativo:
a paleta clara &lt;b&gt;paper&lt;/b&gt; em um tema claro, a paleta escura &lt;b&gt;default&lt;/b&gt; em um
tema escuro. &lt;b&gt;paper&lt;/b&gt; e &lt;b&gt;slate&lt;/b&gt; são claras; as demais são escuras.&lt;/p&gt;

&lt;h3&gt;Tela de desenho &amp;amp; exportação&lt;/h3&gt;
&lt;p&gt;Arraste para mover, role para aplicar zoom, clique duas vezes para ajustar. Exporte o diagrama renderizado
com o botão &lt;b&gt;Exportar&lt;/b&gt; — &lt;b&gt;PNG, JPEG e PDF&lt;/b&gt; em todas as compilações, além de
&lt;b&gt;SVG, HTML e WebP&lt;/b&gt; quando o seu Qt tem o módulo Svg / o plugin de imagem WebP.
O menu lista apenas os formatos que esta compilação consegue gravar.&lt;/p&gt;

&lt;h3&gt;Um exemplo completo&lt;/h3&gt;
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
        <translation>Pré-visualização do diagrama — digite .npd à esquerda</translation>
    </message>
</context>
<context>
    <name>DuckDb</name>
    <message>
        <location filename="../src/ai_tools.cpp" line="+2032"/>
        <source>an approved change from the AI assistant</source>
        <translation>uma alteração aprovada do assistente de IA</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>a query from the AI assistant</source>
        <translation>uma consulta do assistente de IA</translation>
    </message>
    <message>
        <location filename="../src/dbconnections.cpp" line="-894"/>
        <source>a table listing</source>
        <translation>uma listagem de tabelas</translation>
    </message>
    <message>
        <location filename="../src/dbtree.cpp" line="-343"/>
        <source>the database tree</source>
        <translation>a árvore de bancos de dados</translation>
    </message>
    <message>
        <location filename="../src/duckdb_client.cpp" line="+97"/>
        <source>DuckDB, which %1 is using to run statements with writes allowed</source>
        <translation>o DuckDB, que %1 está usando para executar instruções com gravação permitida</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>DuckDB, which %1 is using</source>
        <translation>o DuckDB, que %1 está usando</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>DuckDB, which %1 is waiting to use for statements with writes allowed</source>
        <translation>o DuckDB, que %1 está aguardando para usar em instruções com gravação permitida</translation>
    </message>
    <message>
        <location line="+26"/>
        <location line="+144"/>
        <location line="+149"/>
        <source>another query</source>
        <translation>outra consulta</translation>
    </message>
    <message>
        <location line="-158"/>
        <source>the database file, which %1 is using</source>
        <translation>o arquivo do banco de dados, que %1 está usando</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>the database file, which %1 is waiting to write to</source>
        <translation>o arquivo do banco de dados, no qual %1 está aguardando para gravar</translation>
    </message>
    <message>
        <location filename="../src/mcp_host_control.cpp" line="+755"/>
        <location line="+81"/>
        <location line="+36"/>
        <location line="+36"/>
        <location line="+224"/>
        <source>a query from an MCP client</source>
        <translation>uma consulta de um cliente MCP</translation>
    </message>
    <message>
        <location line="-1"/>
        <source>a change approved for an MCP client</source>
        <translation>uma alteração aprovada para um cliente MCP</translation>
    </message>
    <message>
        <location filename="../src/sql_notebook.cpp" line="+587"/>
        <source>the SQL notebook</source>
        <translation>o notebook SQL</translation>
    </message>
</context>
<context>
    <name>EditPlanList</name>
    <message>
        <location filename="../src/edit_plan.cpp" line="+375"/>
        <source>Apply All</source>
        <translation>Aplicar tudo</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Write every file in the plan to disk</source>
        <translation>Gravar no disco todos os arquivos do plano</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Apply Selected</source>
        <translation>Aplicar selecionados</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Write only checked files</source>
        <translation>Gravar apenas os arquivos marcados</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Reject All</source>
        <translation>Rejeitar tudo</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Discard the plan without writing any files</source>
        <translation>Descartar o plano sem gravar nenhum arquivo</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>↶ Undo apply</source>
        <translation>↶ Desfazer aplicação</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Restore the files from the last Apply to their previous content</source>
        <translation>Restaurar os arquivos da última aplicação para o conteúdo anterior</translation>
    </message>
</context>
<context>
    <name>EditPlanRow</name>
    <message>
        <location line="-190"/>
        <source>Include in Apply Selected</source>
        <translation>Incluir em Aplicar selecionados</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>✓ applied</source>
        <translation>✓ aplicado</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Diff</source>
        <translation>Ver diff</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show before/after preview</source>
        <translation>Mostrar pré-visualização antes/depois</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Remove this edit from the plan</source>
        <translation>Remover esta edição do plano</translation>
    </message>
</context>
<context>
    <name>Editor</name>
    <message>
        <location filename="../src/editor.cpp" line="+338"/>
        <source>%1 px, %2 px</source>
        <extracomment>Crosshair readout: %1 = x, %2 = y position in pixels</extracomment>
        <translation>x: %1 px, y: %2 px</translation>
    </message>
    <message numerus="yes">
        <location line="+530"/>
        <source>%1 cannot store %n character(s) in this document, starting on line %2: %3. Saving in %1 would replace them with &apos;?&apos;. Keep the file in UTF-8 instead (Encoding &gt; Convert to &gt; UTF-8).</source>
        <extracomment>%1 = encoding name, %2 = line number, %3 = the characters with their code points.</extracomment>
        <translation>
            <numerusform>%1 não consegue armazenar %n caractere deste documento, a partir da linha %2: %3. Salvar em %1 o substituiria por &apos;?&apos;. Mantenha o arquivo em UTF-8 (Codificação &gt; Converter para &gt; UTF-8).</numerusform>
            <numerusform>%1 não consegue armazenar %n caracteres deste documento, a partir da linha %2: %3. Salvar em %1 os substituiria por &apos;?&apos;. Mantenha o arquivo em UTF-8 (Codificação &gt; Converter para &gt; UTF-8).</numerusform>
        </translation>
    </message>
    <message>
        <location line="+888"/>
        <source>Select a hex code such as 1F525, or one character.</source>
        <translation>Selecione um código hexadecimal como 1F525, ou um único caractere.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Type a hex code such as 1F525 before the caret first.</source>
        <translation>Primeiro digite um código hexadecimal como 1F525 antes do cursor.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 is a surrogate code point, not a character.</source>
        <translation>%1 é um ponto de código substituto (surrogate), não um caractere.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 is a noncharacter and cannot be inserted.</source>
        <translation>%1 é um não caractere e não pode ser inserido.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>U+0000 (NUL) cannot be inserted.</source>
        <translation>U+0000 (NUL) não pode ser inserido.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 is a control character and is not inserted this way.</source>
        <translation>%1 é um caractere de controle e não é inserido desta forma.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Unicode ends at U+10FFFF.</source>
        <translation>O Unicode termina em U+10FFFF.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 is not an assigned character.</source>
        <translation>%1 não é um caractere atribuído.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>The document is read-only.</source>
        <translation>O documento é somente leitura.</translation>
    </message>
    <message>
        <location line="+533"/>
        <source>&quot;%1&quot; was not opened: %2 GB exceeds your %3 GB memory limit. Raise it in Preferences → Editing → Large files, then open the file again.</source>
        <translation>&quot;%1&quot; não foi aberto: %2 GB excede o seu limite de memória de %3 GB. Aumente-o em Preferências → Edição → Arquivos grandes e abra o arquivo novamente.</translation>
    </message>
    <message>
        <location line="+8"/>
        <location line="+22"/>
        <source>Large file</source>
        <translation>Arquivo grande</translation>
    </message>
    <message>
        <location line="-21"/>
        <source>&quot;%1&quot; is %2 GB, larger than your %3 GB memory limit.

Notepatra can open it, but loading needs roughly that much free RAM and may be slow or fail on a low-memory system. You can raise the limit in Preferences → Editing → Large files.

Open it anyway?</source>
        <translation>&quot;%1&quot; tem %2 GB, mais que o seu limite de memória de %3 GB.

O Notepatra consegue abri-lo, mas o carregamento precisa de aproximadamente essa quantidade de RAM livre e pode ser lento ou falhar em um sistema com pouca memória. Você pode aumentar o limite em Preferências → Edição → Arquivos grandes.

Abrir mesmo assim?</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>&quot;%1&quot;: %2</source>
        <translation>&quot;%1&quot;: %2</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Error</source>
        <translation>Erro</translation>
    </message>
    <message>
        <location line="+669"/>
        <source>Unknown encoding</source>
        <translation>Codificação desconhecida</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not find a codec for %1. Falling back to UTF-8.</source>
        <translation>Não foi encontrado um codec para %1. Usando UTF-8.</translation>
    </message>
    <message>
        <location line="+198"/>
        <source>Pixel rulers</source>
        <translation>Réguas de pixels</translation>
    </message>
    <message>
        <location line="+614"/>
        <source>&amp;Undo</source>
        <translation>&amp;Desfazer</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&amp;Redo</source>
        <translation>&amp;Refazer</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Cu&amp;t</source>
        <translation>Recor&amp;tar</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&amp;Copy</source>
        <translation>&amp;Copiar</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&amp;Paste</source>
        <translation>C&amp;olar</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Emoji &amp;&amp; &amp;Symbols...</source>
        <translation>Emojis &amp;&amp; &amp;símbolos...</translation>
    </message>
    <message>
        <source>&amp;Emoji &amp;&amp; Symbols...</source>
        <translation type="vanished">Emojis &amp;&amp; &amp;símbolos...</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Select &amp;All</source>
        <translation>Selecion&amp;ar tudo</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Toggle &amp;Line Comment  (no syntax for %1)</source>
        <translation>Alternar comentário de &amp;linha  (sem sintaxe para %1)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle &amp;Line Comment  (%1)</source>
        <translation>Alternar comentário de &amp;linha  (%1)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Toggle &amp;Block Comment  (no syntax for %1)</source>
        <translation>Alternar comentário de &amp;bloco  (sem sintaxe para %1)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle &amp;Block Comment  (%1 %2)</source>
        <translation>Alternar comentário de &amp;bloco  (%1 %2)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Comm&amp;ent Line</source>
        <translation>Comentar l&amp;inha</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>U&amp;ncomment Line</source>
        <translation>Remo&amp;ver comentário da linha</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Uncomment Bl&amp;ock</source>
        <translation>Remover come&amp;ntário do bloco</translation>
    </message>
    <message>
        <source>&amp;Comment Line</source>
        <translation type="vanished">Comentar l&amp;inha</translation>
    </message>
    <message>
        <source>&amp;Uncomment Line</source>
        <translation type="vanished">Remo&amp;ver comentário da linha</translation>
    </message>
    <message>
        <location line="-4"/>
        <source>Co&amp;mment Block</source>
        <translation>Co&amp;mentar bloco</translation>
    </message>
    <message>
        <source>Un&amp;comment Block</source>
        <translation type="vanished">Remover com&amp;entário do bloco</translation>
    </message>
    <message>
        <location line="-1574"/>
        <source>Opening &quot;%1&quot; takes about %2 of memory, and %3 is free right now. The system may slow down or close other programs.

Open it anyway?</source>
        <translation>Abrir &quot;%1&quot; exige cerca de %2 de memória, e há %3 livres agora. O sistema pode ficar lento ou fechar outros programas.

Abrir mesmo assim?</translation>
    </message>
    <message>
        <location line="+505"/>
        <source>Format JSON</source>
        <translation>Formatar JSON</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Pretty-print the JSON into short, editable lines. The file changes only when you save.</source>
        <translation>Formata o JSON em linhas curtas e editáveis. O arquivo só muda quando você salvar.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Edit anyway</source>
        <translation>Editar mesmo assim</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show the long lines whole and allow editing. The editor may stop responding for a long time.</source>
        <translation>Mostra as linhas longas inteiras e permite editar. O editor pode parar de responder por muito tempo.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Formatting the JSON...</source>
        <translation>Formatando o JSON...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The JSON was not formatted: %1</source>
        <translation>O JSON não foi formatado: %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>This file has a %1 line. Editing it would be very slow, so it is shown read-only, cut into short lines.</source>
        <translation>Este arquivo tem uma linha de %1. Editá-la seria muito lento, então ela é mostrada somente leitura, dividida em linhas curtas.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The cuts are only on screen: saving and copying keep the file&apos;s own text. Search does not find text that runs across a cut.</source>
        <translation>Os cortes existem só na tela: salvar e copiar mantêm o texto original do arquivo. A busca não encontra texto que atravesse um corte.</translation>
    </message>
</context>
<context>
    <name>EmojiPicker</name>
    <message>
        <location filename="../src/emoji_picker.cpp" line="+320"/>
        <source>Recent</source>
        <translation>Recentes</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Smileys</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Smileys</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>People</source>
        <translation>Pessoas</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Animals &amp; Nature</source>
        <translation>Animais e natureza</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Food &amp; Drink</source>
        <translation>Comidas e bebidas</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Travel &amp; Places</source>
        <translation>Viagens e lugares</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Activities</source>
        <translation>Atividades</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Objects</source>
        <translation>Objetos</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Symbols</source>
        <translation>Símbolos</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Flags</source>
        <translation>Bandeiras</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+20"/>
        <source>Characters</source>
        <translation>Caracteres</translation>
    </message>
    <message>
        <location line="-15"/>
        <source>Punctuation</source>
        <translation>Pontuação</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Spaces and joiners</source>
        <translation>Espaços e junções</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Arrows</source>
        <translation>Setas</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Math</source>
        <translation>Matemática</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Currency</source>
        <translation>Moedas</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Devanagari</source>
        <translation>Devanágari</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Box drawing</source>
        <translation>Desenho de caixas</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Shapes and marks</source>
        <translation>Formas e marcas</translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+1"/>
        <source>Search emoji and symbols</source>
        <translation>Pesquisar emojis e símbolos</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Categories</source>
        <translation>Categorias</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>No skin tone</source>
        <translation>Sem tom de pele</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Light skin tone</source>
        <translation>Pele clara</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Medium-light skin tone</source>
        <translation>Pele morena clara</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Medium skin tone</source>
        <translation>Pele morena</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Medium-dark skin tone</source>
        <translation>Pele morena escura</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Dark skin tone</source>
        <translation>Pele escura</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Enter or click: insert. Shift+Enter or Shift+click: insert and stay open. Ctrl+PgDn / Ctrl+PgUp: next or previous category.</source>
        <translation>Enter ou clique: inserir. Shift+Enter ou Shift+click: inserir e manter aberto. Ctrl+PgDn / Ctrl+PgUp: categoria seguinte ou anterior.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Install a colour emoji font to see these in colour.</source>
        <translation>Instale uma fonte de emojis colorida para vê-los em cores.</translation>
    </message>
    <message>
        <location line="+178"/>
        <source>No matches</source>
        <translation>Nenhum resultado</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Nothing inserted yet</source>
        <translation>Nada inserido ainda</translation>
    </message>
    <message>
        <location line="+31"/>
        <source>The editor this was opened for is closed.</source>
        <translation>O editor para o qual este seletor foi aberto está fechado.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>The document is read-only.</source>
        <translation>O documento é somente leitura.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>This field is read-only.</source>
        <translation>Este campo é somente leitura.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>This does not fit in the field.</source>
        <translation>Isso não cabe no campo.</translation>
    </message>
</context>
<context>
    <name>FileExplorer</name>
    <message>
        <location filename="../src/fileexplorer.cpp" line="+197"/>
        <source>Hide &quot;%1&quot;</source>
        <translation>Ocultar &quot;%1&quot;</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Show hidden (%1)</source>
        <translation>Mostrar ocultos (%1)</translation>
    </message>
</context>
<context>
    <name>FindReplaceDialog</name>
    <message>
        <location filename="../src/findreplace.cpp" line="+271"/>
        <source>Find / Replace</source>
        <translation>Localizar / Substituir</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>Find</source>
        <translation>Localizar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Replace</source>
        <translation>Substituir</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find in Files</source>
        <translation>Localizar em arquivos</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Mark</source>
        <translation>Marcar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Go to</source>
        <translation>Ir para</translation>
    </message>
    <message>
        <location line="+33"/>
        <location line="+108"/>
        <location line="+98"/>
        <location line="+68"/>
        <source>Find what:</source>
        <translation>Localizar:</translation>
    </message>
    <message>
        <location line="-260"/>
        <location line="+113"/>
        <source>Match &amp;case</source>
        <translation>Diferenciar &amp;maiúsculas/minúsculas</translation>
    </message>
    <message>
        <location line="-112"/>
        <location line="+113"/>
        <source>Match &amp;whole word only</source>
        <translation>Somente palavra &amp;inteira</translation>
    </message>
    <message>
        <location line="-112"/>
        <location line="+113"/>
        <source>Wra&amp;p around</source>
        <translation>&amp;Voltar ao início</translation>
    </message>
    <message>
        <location line="-105"/>
        <location line="+113"/>
        <source>Search Mode</source>
        <translation>Modo de pesquisa</translation>
    </message>
    <message>
        <source>&amp;Normal</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation type="vanished">&amp;Normal</translation>
    </message>
    <message>
        <location line="-109"/>
        <source>E&amp;xtended (\n, \r, \t, \0, \x...)</source>
        <translation>E&amp;stendido (\n, \r, \t, \0, \x...)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Regular &amp;expression</source>
        <translation>&amp;Expressão regular</translation>
    </message>
    <message>
        <source>. matches &amp;newline</source>
        <translation type="vanished">. corresponde a &amp;quebra de linha</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Direction</source>
        <translation>Direção</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&amp;Up</source>
        <translation>Para &amp;cima</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Down</source>
        <translation>Para &amp;baixo</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>In se&amp;lection</source>
        <translation>Na se&amp;leção</translation>
    </message>
    <message>
        <location line="+14"/>
        <location line="+88"/>
        <source>Find &amp;Next</source>
        <translation>Localizar &amp;próximo</translation>
    </message>
    <message>
        <location line="-87"/>
        <source>Find Pre&amp;vious</source>
        <translation>Localizar &amp;anterior</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Coun&amp;t</source>
        <translation>Con&amp;tar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find All in Current</source>
        <translation>Localizar tudo no atual</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find All in All &amp;Opened</source>
        <translation>Localizar tudo em t&amp;odos os abertos</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+87"/>
        <location line="+92"/>
        <location line="+47"/>
        <location line="+47"/>
        <source>Close</source>
        <translation>Fechar</translation>
    </message>
    <message>
        <location line="-230"/>
        <source>Replace with:</source>
        <translation>Substituir por:</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Normal</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Normal</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Extended</source>
        <translation>Estendido</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+94"/>
        <location line="+48"/>
        <source>Regex</source>
        <translation>Expressão regular</translation>
    </message>
    <message>
        <location line="-136"/>
        <source>In selection</source>
        <translation>Na seleção</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>&amp;Replace</source>
        <translation>Substitui&amp;r</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Replace &amp;All</source>
        <translation>Substituir &amp;tudo</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Replace All in All &amp;Opened</source>
        <translation>Substituir tudo em t&amp;odos os abertos</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>Directory:</source>
        <translation>Diretório:</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Filters:</source>
        <translation>Filtros:</translation>
    </message>
    <message>
        <location line="+10"/>
        <location line="+48"/>
        <source>Match case</source>
        <translation>Diferenciar maiúsculas/minúsculas</translation>
    </message>
    <message>
        <location line="-47"/>
        <location line="+48"/>
        <source>Whole word</source>
        <translation>Palavra inteira</translation>
    </message>
    <message>
        <location line="-46"/>
        <source>In all sub-folders</source>
        <translation>Em todas as subpastas</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Hidden folders</source>
        <translation>Pastas ocultas</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Find All</source>
        <translation>Localizar tudo</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Select Directory</source>
        <translation>Selecionar diretório</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Purge for each search</source>
        <translation>Limpar a cada pesquisa</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Mark All</source>
        <translation>Marcar tudo</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Clear All Marks</source>
        <translation>Limpar todas as marcas</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>All marks cleared</source>
        <translation>Todas as marcas foram limpas</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Line</source>
        <translation>Linha</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Offset</source>
        <translation>Deslocamento</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Enter line number or byte offset...</source>
        <translation>Digite o número da linha ou o deslocamento em bytes...</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Go</source>
        <translation>Ir</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Enter a whole number of 1 or more</source>
        <translation>Digite um número inteiro igual ou maior que 1</translation>
    </message>
    <message>
        <location line="+62"/>
        <location line="+194"/>
        <source>No editor tab active</source>
        <translation>Nenhuma aba do editor ativa</translation>
    </message>
    <message>
        <location line="-189"/>
        <source>Type something to find</source>
        <translation>Digite algo para localizar</translation>
    </message>
    <message>
        <location line="+31"/>
        <source>Found: &quot;%1&quot;</source>
        <translation>Encontrado: &quot;%1&quot;</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Reached end of document — &quot;%1&quot; not found further</source>
        <translation>Fim do documento atingido — &quot;%1&quot; não encontrado adiante</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reached start of document — &quot;%1&quot; not found further</source>
        <translation>Início do documento atingido — &quot;%1&quot; não encontrado adiante</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Reached end of document — press Find Next again to wrap to top</source>
        <translation>Fim do documento atingido — pressione Localizar próximo de novo para voltar ao início</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reached start of document — press Find Previous again to wrap to bottom</source>
        <translation>Início do documento atingido — pressione Localizar anterior de novo para ir ao final</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Search wrapped — resumed from top: &quot;%1&quot;</source>
        <translation>A pesquisa recomeçou — retomada do início: &quot;%1&quot;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Search wrapped — resumed from bottom: &quot;%1&quot;</source>
        <translation>A pesquisa recomeçou — retomada do final: &quot;%1&quot;</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Not found anywhere: &quot;%1&quot;</source>
        <translation>Não encontrado em lugar nenhum: &quot;%1&quot;</translation>
    </message>
    <message numerus="yes">
        <location line="+456"/>
        <source>Marked first %1 of %n occurrence(s) — capped for performance on large files</source>
        <translation>
            <numerusform>As primeiras %1 de %n ocorrência foram marcadas — limitado para desempenho em arquivos grandes</numerusform>
            <numerusform>As primeiras %1 de %n ocorrências foram marcadas — limitado para desempenho em arquivos grandes</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+4"/>
        <source>Marked %n occurrence(s)</source>
        <translation>
            <numerusform>%n ocorrência marcada</numerusform>
            <numerusform>%n ocorrências marcadas</numerusform>
        </translation>
    </message>
    <message>
        <source>Count: %1 match(es) for &quot;%2&quot;</source>
        <translation type="vanished">Contagem: %1 ocorrência(s) de &quot;%2&quot;</translation>
    </message>
    <message>
        <location line="-418"/>
        <source>Untitled</source>
        <translation>Sem título</translation>
    </message>
    <message numerus="yes">
        <location line="+21"/>
        <source>Find All in Current Document: %n hit(s)</source>
        <translation>
            <numerusform>Localizar tudo no documento atual: %n resultado</numerusform>
            <numerusform>Localizar tudo no documento atual: %n resultados</numerusform>
        </translation>
    </message>
    <message>
        <location line="+46"/>
        <source>Find All in All Opened: %1 in %2</source>
        <comment>%1 = N hit(s), %2 = M file(s)</comment>
        <translation>Localizar tudo em todos os abertos: %1 em %2</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <location line="+290"/>
        <source>%n hit(s)</source>
        <translation>
            <numerusform>%n resultado</numerusform>
            <numerusform>%n resultados</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="-289"/>
        <location line="+195"/>
        <location line="+95"/>
        <source>%n file(s)</source>
        <translation>
            <numerusform>%n arquivo</numerusform>
            <numerusform>%n arquivos</numerusform>
        </translation>
    </message>
    <message>
        <location line="-97"/>
        <source>Replace All in Opened: %1 across %2</source>
        <comment>%1 = N occurrence(s), %2 = M file(s)</comment>
        <translation>Substituir tudo nos abertos: %1 em %2</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n occurrence(s)</source>
        <translation>
            <numerusform>%n ocorrência</numerusform>
            <numerusform>%n ocorrências</numerusform>
        </translation>
    </message>
    <message>
        <location line="+94"/>
        <source>Find in Files: %1 in %2</source>
        <comment>%1 = N hit(s), %2 = M file(s)</comment>
        <translation>Localizar em arquivos: %1 em %2</translation>
    </message>
    <message>
        <location line="-205"/>
        <location line="+31"/>
        <source>Replaced 1 occurrence — next match selected</source>
        <translation>1 ocorrência substituída — próxima ocorrência selecionada</translation>
    </message>
    <message>
        <location line="-704"/>
        <source>No&amp;rmal</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>&amp;Normal</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>. matches newl&amp;ine</source>
        <translation>. corresponde a &amp;quebra de linha</translation>
    </message>
    <message numerus="yes">
        <location line="+489"/>
        <source>Count: %n match(es) for &quot;%1&quot;</source>
        <translation>
            <numerusform>Contagem: %n ocorrência de &quot;%1&quot;</numerusform>
            <numerusform>Contagem: %n ocorrências de &quot;%1&quot;</numerusform>
        </translation>
    </message>
    <message>
        <location line="+161"/>
        <source>This match depends on the text around it and cannot be replaced on its own; use Replace All</source>
        <translation>Esta ocorrência depende do texto ao redor e não pode ser substituída sozinha; use Substituir tudo</translation>
    </message>
    <message>
        <location line="+18"/>
        <location line="+31"/>
        <source>Replaced 1 occurrence — no further matches</source>
        <translation>1 ocorrência substituída — nenhuma outra ocorrência</translation>
    </message>
    <message>
        <location line="-29"/>
        <location line="+31"/>
        <source>Next match selected — press Replace again to replace it</source>
        <translation>Próxima ocorrência selecionada — pressione Substituir de novo para substituí-la</translation>
    </message>
    <message>
        <location line="-29"/>
        <location line="+31"/>
        <source>Not found: &quot;%1&quot;</source>
        <translation>Não encontrado: &quot;%1&quot;</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Replace All: 0 occurrences replaced</source>
        <translation>Substituir tudo: 0 ocorrências substituídas</translation>
    </message>
    <message numerus="yes">
        <location line="+10"/>
        <source>Replace All: %n occurrence(s) replaced</source>
        <translation>
            <numerusform>Substituir tudo: %n ocorrência substituída</numerusform>
            <numerusform>Substituir tudo: %n ocorrências substituídas</numerusform>
        </translation>
    </message>
    <message>
        <location line="+131"/>
        <source>Find in Files: 0 hits for &quot;%1&quot;</source>
        <translation>Localizar em arquivos: 0 resultados para &quot;%1&quot;</translation>
    </message>
    <message>
        <source>Marked first %1 of %2 occurrence(s) — capped for performance on large files</source>
        <translation type="vanished">As primeiras %1 de %2 ocorrência(s) foram marcadas — limitado para desempenho em arquivos grandes</translation>
    </message>
    <message>
        <source>Marked %1 occurrence(s)</source>
        <translation type="vanished">%1 ocorrência(s) marcada(s)</translation>
    </message>
</context>
<context>
    <name>FontPackDialog</name>
    <message>
        <location filename="../src/fontpack_dialog.cpp" line="+23"/>
        <source>Code · Monospace</source>
        <translation>Código · Monoespaçada</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>UI · Sans-serif</source>
        <translation>Interface · Sem serifa</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Serif · Prose</source>
        <translation>Serifa · Prosa</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Display · Distinctive</source>
        <translation>Display · Marcante</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Regular</source>
        <translation>Normal</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Bold</source>
        <translation>Negrito</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Italic</source>
        <translation>Itálico</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Manage Fonts</source>
        <translation>Gerenciar fontes</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;b&gt;Notepatra Font Pack&lt;/b&gt; — install premium open-source fonts on demand. Files are downloaded to &lt;code&gt;%1&lt;/code&gt; and registered with Qt immediately (no restart needed). All fonts are SIL OFL 1.1, Apache 2.0, or MIT — redistributable and royalty-free.</source>
        <translation>&lt;b&gt;Pacote de fontes do Notepatra&lt;/b&gt; — instale fontes premium de código aberto sob demanda. Os arquivos são baixados para &lt;code&gt;%1&lt;/code&gt; e registrados no Qt imediatamente (sem precisar reiniciar). Todas as fontes são SIL OFL 1.1, Apache 2.0 ou MIT — redistribuíveis e livres de royalties.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Font</source>
        <translation>Fonte</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Variant</source>
        <translation>Variante</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Size</source>
        <translation>Tamanho</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>License</source>
        <translation>Licença</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Origin</source>
        <translation>Origem</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Status</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Status</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Select all</source>
        <translation>Selecionar todas</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Select none</source>
        <translation>Selecionar nenhuma</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Remove selected</source>
        <translation>Remover selecionadas</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Install selected</source>
        <translation>Instalar selecionadas</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Close</source>
        <translation>Fechar</translation>
    </message>
    <message>
        <location line="+58"/>
        <source>Installed</source>
        <translation>Instalada</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Not installed</source>
        <translation>Não instalada</translation>
    </message>
    <message>
        <location line="+44"/>
        <location line="+26"/>
        <source>No fonts selected</source>
        <translation>Nenhuma fonte selecionada</translation>
    </message>
    <message>
        <location line="-25"/>
        <source>Tick the fonts you want to install, then click Install.</source>
        <translation>Marque as fontes que deseja instalar e clique em Instalar.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Selected fonts are already installed.</source>
        <translation>As fontes selecionadas já estão instaladas.</translation>
    </message>
    <message numerus="yes">
        <location line="+10"/>
        <source>Downloading %n font(s)…</source>
        <translation>
            <numerusform>Baixando %n fonte…</numerusform>
            <numerusform>Baixando %n fontes…</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+19"/>
        <source>Removed %n font(s). Currently-rendered text keeps the previous family until you restart Notepatra.</source>
        <translation>
            <numerusform>%n fonte removida. O texto já renderizado mantém a família anterior até você reiniciar o Notepatra.</numerusform>
            <numerusform>%n fontes removidas. O texto já renderizado mantém a família anterior até você reiniciar o Notepatra.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+33"/>
        <source>Done — installed %n font(s).</source>
        <translation>
            <numerusform>Concluído — %n fonte instalada.</numerusform>
            <numerusform>Concluído — %n fontes instaladas.</numerusform>
        </translation>
    </message>
    <message>
        <source>Downloading %1 font(s)…</source>
        <translation type="vanished">Baixando %1 fonte(s)…</translation>
    </message>
    <message>
        <location line="-44"/>
        <source>Tick the fonts you want to remove, then click Remove.</source>
        <translation>Marque as fontes que deseja remover e clique em Remover.</translation>
    </message>
    <message>
        <source>Removed %1 font(s). Currently-rendered text keeps the previous family until you restart Notepatra.</source>
        <translation type="vanished">%1 fonte(s) removida(s). O texto já renderizado mantém a família anterior até você reiniciar o Notepatra.</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Downloading %1 %2 — %3 / %4</source>
        <translation>Baixando %1 %2 — %3 / %4</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Failed: %1 %2 — %3</source>
        <translation>Falha: %1 %2 — %3</translation>
    </message>
    <message>
        <source>Done — installed %1 font(s).</source>
        <translation type="vanished">Concluído — %1 fonte(s) instalada(s).</translation>
    </message>
</context>
<context>
    <name>FormatterPanel</name>
    <message>
        <location filename="../src/fmtpanel.cpp" line="+149"/>
        <source>Show Diff</source>
        <translation>Mostrar diff</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Open a side-by-side compare of the last action&apos;s input vs output</source>
        <translation>Abrir uma comparação lado a lado da entrada e da saída da última ação</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>No transformation recorded yet — click Format / Fix / AI Fix first</source>
        <translation>Nenhuma transformação registrada ainda — clique em Formatar / Corrigir / Correção com IA primeiro</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Diff: %1</source>
        <translation>Diferenças: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copy Output</source>
        <translation>Copiar saída</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Nothing to copy — panel is empty</source>
        <translation>Nada para copiar — o painel está vazio</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copied %1 chars to clipboard</source>
        <translation>%1 caracteres copiados para a área de transferência</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Paste content into the panel below, then click a button above</source>
        <translation>Cole o conteúdo no painel abaixo e clique em um botão acima</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>Session log</source>
        <translation>Log da sessão</translation>
    </message>
    <message>
        <location line="+126"/>
        <source>Loaded %1 chars, %2 lines — click a button to transform</source>
        <translation>%1 caracteres, %2 linhas carregados — clique em um botão para transformar</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Empty input — paste content into the panel below first</source>
        <translation>Entrada vazia — cole o conteúdo no painel abaixo primeiro</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Running %1 on %2 chars...</source>
        <extracomment>%1 is the action (button) name, %2 a character count.</extracomment>
        <translation>Executando %1 em %2 caracteres...</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Failed: %1 — %2</source>
        <translation>Falha: %1 — %2</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Failed: %1 (unknown error)</source>
        <translation>Falha: %1 (erro desconhecido)</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Not changed: %1 — %2</source>
        <translation>Sem alteração: %1 — %2</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>not changed: %1</source>
        <translation>sem alteração: %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Failed: %1 returned empty output</source>
        <translation>Falha: %1 retornou saída vazia</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Done: %1 — %2</source>
        <translation>Concluído: %1 — %2</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Done: %1 — %2 chars, %3 lines (%4). Click Show Diff to see changes.</source>
        <extracomment>%1 action name, %2 chars, %3 lines, %4 a short list of changes.</extracomment>
        <translation>Concluído: %1 — %2 caracteres, %3 linhas (%4). Clique em Mostrar diff para ver as alterações.</translation>
    </message>
    <message numerus="yes">
        <location line="+32"/>
        <source>%n comma(s)</source>
        <extracomment>Change summary; a + or − sign is put directly before it.</extracomment>
        <translation>
            <numerusform>%n vírgula</numerusform>
            <numerusform>%n vírgulas</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>%n brace(s)</source>
        <extracomment>Change summary; a + or − sign is put directly before it.</extracomment>
        <translation>
            <numerusform>%n chave</numerusform>
            <numerusform>%n chaves</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>%n bracket(s)</source>
        <extracomment>Change summary; a + or − sign is put directly before it.</extracomment>
        <translation>
            <numerusform>%n colchete</numerusform>
            <numerusform>%n colchetes</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n quote(s)</source>
        <extracomment>Change summary; a + or − sign is put directly before it.</extracomment>
        <translation>
            <numerusform>%n aspa</numerusform>
            <numerusform>%n aspas</numerusform>
        </translation>
    </message>
    <message>
        <location line="+4"/>
        <source>−%1 single→double</source>
        <extracomment>%1 is a count of single quotes turned into double quotes.</extracomment>
        <translation>−%1 simples→duplas</translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>+%n single quote(s)</source>
        <translation>
            <numerusform>+%n aspa simples</numerusform>
            <numerusform>+%n aspas simples</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>%n colon(s)</source>
        <extracomment>Change summary; a + or − sign is put directly before it.</extracomment>
        <translation>
            <numerusform>%n dois-pontos</numerusform>
            <numerusform>%n dois-pontos</numerusform>
        </translation>
    </message>
    <message>
        <location line="+6"/>
        <source>%1%2 lines</source>
        <extracomment>%1 is + or −, %2 a count of lines.</extracomment>
        <translation>%1%2 linhas</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>no structural changes</source>
        <translation>nenhuma alteração estrutural</translation>
    </message>
    <message>
        <location line="+82"/>
        <source>[%1] %2: %3 → %4 chars (%5)</source>
        <extracomment>Session-log entry: [time] action: before → after chars (delta).</extracomment>
        <translation>[%1] %2: %3 → %4 caracteres (%5)</translation>
    </message>
</context>
<context>
    <name>FormatterTools</name>
    <message>
        <location filename="../src/formatter_tools.cpp" line="+60"/>
        <source>no mis-nested or stray tags found; re-indented with 2 spaces (whitespace only)</source>
        <translation>nenhuma tag mal aninhada ou solta encontrada; recuo refeito com 2 espaços (somente espaços em branco)</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Format (2 spaces)</source>
        <translation>Formatar (2 espaços)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Format (4 spaces)</source>
        <translation>Formatar (4 espaços)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+16"/>
        <source>Minify</source>
        <translation>Minificar</translation>
    </message>
    <message>
        <location line="-15"/>
        <source>Check + Format</source>
        <translation>Verificar + Formatar</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Format</source>
        <translation>Formatar</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Fix + Format</source>
        <translation>Corrigir + Formatar</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Check</source>
        <translation>Verificar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Auto-Fix</source>
        <translation>Correção automática</translation>
    </message>
</context>
<context>
    <name>FunctionList</name>
    <message>
        <location filename="../src/functionlist.cpp" line="+15"/>
        <source>  Function List</source>
        <translation>  Lista de funções</translation>
    </message>
    <message>
        <location line="+60"/>
        <source>Classes</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Classes</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Functions</source>
        <translation>Funções</translation>
    </message>
</context>
<context>
    <name>GitConfirmDialog</name>
    <message>
        <location filename="../src/gittool_dialogs.cpp" line="+718"/>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <location line="-15"/>
        <source>delete</source>
        <translation>excluir</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Type %1 to go ahead:</source>
        <translation>Digite %1 para prosseguir:</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Type %1 to go ahead</source>
        <translation>Digite %1 para prosseguir</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>This cannot be taken back with one click, so it asks for a word first.</source>
        <translation>Isto não pode ser desfeito com um clique, por isso pede uma palavra antes.</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Type %1 above first.</source>
        <translation>Primeiro digite %1 acima.</translation>
    </message>
</context>
<context>
    <name>GitConnectDialog</name>
    <message>
        <location line="+670"/>
        <source>Clone a repository</source>
        <translation>Clonar um repositório</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Connect to a server</source>
        <translation>Conectar a um servidor</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Copies a repository from a server, or from another folder, onto this computer with its whole history. Paste the address from the host&apos;s Code or Clone button.</source>
        <translation>Copia um repositório de um servidor, ou de outra pasta, para este computador, com todo o histórico. Cole o endereço do botão Code ou Clone do host.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>A remote is the copy of this repository on a server (GitHub, GitLab, your company&apos;s server). Paste the address from the host&apos;s Code or Clone button.</source>
        <translation>Um remoto é a cópia deste repositório em um servidor (GitHub, GitLab, o servidor da sua empresa). Cole o endereço do botão Code ou Clone do host.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>A short name for this server. &quot;origin&quot; is the usual name for the main one.</source>
        <translation>Um nome curto para este servidor. &quot;origin&quot; é o nome usual do principal.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Name:</source>
        <translation>Nome:</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Repository address</source>
        <translation>Endereço do repositório</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Address:</source>
        <translation>Endereço:</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Sign in with:</source>
        <translation>Entrar com:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>HTTPS (user name + token)</source>
        <translation>HTTPS (usuário + token)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Works everywhere. Git asks for your password or access token the first time.</source>
        <translation>Funciona em qualquer lugar. O Git pede sua senha ou token de acesso na primeira vez.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>SSH (key)</source>
        <translation>SSH (chave)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Uses a key on this computer; no password to type once the key is added to your account.</source>
        <translation>Usa uma chave deste computador; não há senha para digitar depois que a chave é adicionada à sua conta.</translation>
    </message>
    <message>
        <location line="+15"/>
        <location line="+299"/>
        <source>optional</source>
        <translation>opcional</translation>
    </message>
    <message>
        <location line="-298"/>
        <source>Your account user name, or leave blank when using a personal access token (GitLab uses oauth2, GitHub uses x-access-token).</source>
        <translation>Seu nome de usuário da conta, ou deixe em branco ao usar um token de acesso pessoal (GitLab usa oauth2, GitHub usa x-access-token).</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>User name:</source>
        <translation>Nome de usuário:</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Access token</source>
        <translation>Token de acesso</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>optional (access token)</source>
        <translation>opcional (token de acesso)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Personal access token for private GitLab, GitHub or other HTTPS repositories. Never written to the remote URL or git config.</source>
        <translation>Token de acesso pessoal para repositórios HTTPS privados no GitLab, GitHub ou outros. Nunca gravado na URL remota nem na configuração do git.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Show</source>
        <translation>Mostrar</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show the access token as you type it.</source>
        <translation>Mostrar o token de acesso enquanto você digita.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Access token:</source>
        <translation>Token de acesso:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remember me on this computer</source>
        <translation>Lembrar de mim neste computador</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Saves your sign-in to your system&apos;s git credential manager after it succeeds. Notepatra never stores tokens on disk itself.</source>
        <translation>Salva seu login no gerenciador de credenciais git do sistema após o sucesso. O Notepatra nunca grava tokens em disco.</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Paste a personal access token above for private repositories, or leave it blank and Notepatra will ask when needed. Tokens are kept in memory only unless Remember me is ticked.</source>
        <translation>Cole um token de acesso pessoal acima para repositórios privados, ou deixe em branco e o Notepatra perguntará quando precisar. Tokens ficam só na memória salvo se Lembrar-me estiver marcado.</translation>
    </message>
    <message>
        <source>Turns on your system&apos;s git credential manager, which keeps the password or token after the first use. Notepatra never stores it.</source>
        <translation type="vanished">Ativa o gerenciador de credenciais do git do seu sistema, que guarda a senha ou o token após o primeiro uso. O Notepatra nunca o armazena.</translation>
    </message>
    <message>
        <source>Most hosts want an access token instead of your password. Git asks for it the first time you fetch or push; Notepatra never sees or stores it.</source>
        <translation type="vanished">A maioria dos hosts pede um token de acesso em vez da senha. O Git o pede na primeira vez que você faz fetch ou push; o Notepatra nunca o vê nem o armazena.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Create a key with Key Gen</source>
        <translation>Criar uma chave com o Key Gen</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Opens Notepatra&apos;s Key Gen on its SSH key page.</source>
        <translation>Abre o Key Gen do Notepatra na página de chaves SSH.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy public key</source>
        <translation>Copiar chave pública</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copies the public half of the key, to paste into your host&apos;s settings.</source>
        <translation>Copia a metade pública da chave, para colar nas configurações do host.</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Public key copied. Paste it into your host&apos;s SSH key settings.</source>
        <translation>Chave pública copiada. Cole-a nas configurações de chaves SSH do host.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Save in:</source>
        <translation>Salvar em:</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Browse...</source>
        <translation>Procurar...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Choose the folder to clone into.</source>
        <translation>Escolha a pasta onde clonar.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Clone into</source>
        <translation>Clonar em</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Test connection</source>
        <translation>Testar conexão</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Checks that the address works and that you can sign in, without changing anything.</source>
        <translation>Verifica se o endereço funciona e se você consegue entrar, sem alterar nada.</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+189"/>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <location line="-187"/>
        <location line="+189"/>
        <source>Close without changing anything.</source>
        <translation>Fechar sem alterar nada.</translation>
    </message>
    <message>
        <location line="-188"/>
        <source>Clone</source>
        <translation>Clonar</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Connect</source>
        <translation>Conectar</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copies the repository and opens the folder.</source>
        <translation>Copia o repositório e abre a pasta.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Adds the server as a remote of this repository.</source>
        <translation>Adiciona o servidor como remoto deste repositório.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Paste the repository&apos;s address first.</source>
        <translation>Cole primeiro o endereço do repositório.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Give the remote a name, for example origin.</source>
        <translation>Dê um nome ao remoto, por exemplo origin.</translation>
    </message>
    <message>
        <location line="+117"/>
        <source>Paste an https:// or git@ address.</source>
        <translation>Cole um endereço https:// ou git@.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>A repository in a folder on this computer: no sign-in needed.</source>
        <translation>Um repositório em uma pasta deste computador: não é preciso entrar.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Host: %1 · Protocol: %2</source>
        <translation>Host: %1 · Protocolo: %2</translation>
    </message>
    <message>
        <source>No SSH key found in %1. Create one with Key Gen, then add its public half to your account.</source>
        <translation type="vanished">Nenhuma chave SSH encontrada em %1. Crie uma com o Key Gen e adicione a metade pública à sua conta.</translation>
    </message>
    <message>
        <source>Key in use: %1</source>
        <translation type="vanished">Chave em uso: %1</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Open %1&apos;s Add SSH key page</source>
        <translation>Abrir a página de adicionar chave SSH do %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Open %1&apos;s Access Tokens page</source>
        <translation>Abrir a página de tokens de acesso do %1</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>optional (%1)</source>
        <translation>opcional (%1)</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Stop</source>
        <translation>Parar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Stop the check or the download now.</source>
        <translation>Parar a verificação ou o download agora.</translation>
    </message>
</context>
<context>
    <name>GitDialogs</name>
    <message>
        <source>Cancel</source>
        <translation type="obsolete">Cancelar</translation>
    </message>
    <message>
        <location line="-1138"/>
        <source>Close this without changing anything.</source>
        <translation>Fechar sem alterar nada.</translation>
    </message>
</context>
<context>
    <name>GitEngine</name>
    <message>
        <location filename="../src/git_engine.cpp" line="+155"/>
        <source>The address has a password in it, and Notepatra keeps no copy of passwords, so this can&apos;t be undone here. Change the address in the server settings if you need to.</source>
        <translation>O endereço contém uma senha, e o Notepatra não guarda cópia de senhas, então isso não pode ser desfeito aqui. Se precisar, altere o endereço nas configurações do servidor.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Another git program is working in this repository right now (it holds a lock file). Wait for it to finish, then try again. If no git program is running, the lock was left behind by a crash: delete %1, then try again.</source>
        <translation>Outro programa git está trabalhando neste repositório agora (ele mantém um arquivo de bloqueio). Espere ele terminar e tente de novo. Se nenhum programa git estiver em execução, o bloqueio ficou para trás após uma falha: exclua %1 e tente de novo.</translation>
    </message>
    <message>
        <location line="+44"/>
        <source>the .lock file git names</source>
        <translation>o arquivo .lock indicado pelo git</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>ssh won&apos;t use the key %1: other people on this computer can read the file. Choose the key under SSH key and press Make it private (or run chmod 600 on it), then try again.</source>
        <translation>O ssh não vai usar a chave %1: outras pessoas neste computador podem ler o arquivo. Escolha a chave em Chave SSH e clique em Tornar privada (ou execute chmod 600 nela) e tente de novo.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>The passphrase for your SSH key wasn&apos;t given, so the server couldn&apos;t sign you in. Try again and type the key&apos;s passphrase.</source>
        <translation>A frase secreta da sua chave SSH não foi informada, então não foi possível entrar no servidor. Tente de novo e digite a frase secreta da chave.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>The server&apos;s SSH key isn&apos;t trusted on this computer yet. Connect once from the terminal (ssh -T) to accept it, then try again.</source>
        <translation>A chave SSH do servidor ainda não é confiável neste computador. Conecte uma vez pelo terminal (ssh -T) para aceitá-la e tente de novo.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The server didn&apos;t accept your SSH key. Add the key&apos;s public half to your account on the server (Copy public key), or choose the key that is there, then try again.</source>
        <translation>O servidor não aceitou sua chave SSH. Adicione a metade pública da chave à sua conta no servidor (Copiar chave pública) ou escolha a chave que está lá e tente de novo.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The server needs you to sign in. Set up an SSH key, or turn on &quot;Remember me&quot; so git&apos;s credential manager can ask you once, then try again.</source>
        <translation>O servidor pede que você entre. Configure uma chave SSH ou ative &quot;Lembrar de mim&quot; para que o gerenciador de credenciais do git peça uma vez só e tente de novo.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Couldn&apos;t reach the server. Check the address and your connection, then try again.</source>
        <translation>Não foi possível acessar o servidor. Verifique o endereço e sua conexão e tente de novo.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Git couldn&apos;t find that repository, branch or file. Check the name or address.</source>
        <translation>O Git não encontrou esse repositório, branch ou arquivo. Verifique o nome ou o endereço.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Some files have conflicts. Pick a side for each file (or edit it), mark it resolved, then Continue. Or Abort to go back.</source>
        <translation>Alguns arquivos têm conflitos. Escolha um lado para cada arquivo (ou edite-o), marque-o como resolvido e clique em Continuar. Ou Abortar para voltar.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Some files still have conflicts. Resolve or discard them first, then try again.</source>
        <translation>Alguns arquivos ainda têm conflitos. Resolva-os ou descarte-os primeiro e tente de novo.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Your unsaved changes to some files would be overwritten. Commit (Save version), stash or discard them first.</source>
        <translation>Suas alterações não salvas em alguns arquivos seriam sobrescritas. Faça commit (Salvar versão), guarde-as no stash ou descarte-as primeiro.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>The server has newer commits than you. Pull (Get latest) first, then push again.</source>
        <translation>O servidor tem commits mais novos que os seus. Faça Pull (Receber) primeiro e depois o push de novo.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The server branch changed since Notepatra last looked, so nothing was changed there. Fetch, check what changed, then decide again.</source>
        <translation>A branch do servidor mudou desde a última vez que o Notepatra a viu, então nada foi alterado lá. Faça fetch, veja o que mudou e decida de novo.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Git isn&apos;t installed or isn&apos;t on the PATH. Install git, then restart Notepatra.</source>
        <translation>O Git não está instalado ou não está no PATH. Instale o git e reinicie o Notepatra.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>%1 was cancelled.</source>
        <translation>%1: operação cancelada.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 took too long and was stopped.</source>
        <translation>%1: a operação demorou demais e foi interrompida.</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>%1 failed: %2</source>
        <translation>%1 — falha: %2</translation>
    </message>
    <message>
        <location line="+3"/>
        <location filename="../src/git_engine_undo.cpp" line="+281"/>
        <source>Git said: %1</source>
        <translation>O Git disse: %1</translation>
    </message>
    <message>
        <location line="+149"/>
        <source>git could not be started</source>
        <translation>não foi possível iniciar o git</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>(stopped: took too long)</source>
        <translation>(interrompido: demorou demais)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>(cancelled)</source>
        <translation>(cancelado)</translation>
    </message>
    <message>
        <location line="+228"/>
        <source>it stopped with status %1</source>
        <translation>ele parou com o status %1</translation>
    </message>
    <message>
        <location line="+94"/>
        <source>Patches are being applied (git am) in this repository. Finish with git am --continue, or stop with git am --abort, then try again.</source>
        <translation>Patches estão sendo aplicados (git am) neste repositório. Conclua com git am --continue ou pare com git am --abort e tente de novo.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>A merge is in progress. Finish it (Continue) or abort it first, then try again.</source>
        <translation>Há uma mesclagem em andamento. Conclua-a (Continuar) ou aborte-a primeiro e tente de novo.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>A rebase or history rewrite is in progress. Finish it (Continue) or abort it first, then try again.</source>
        <translation>Há um rebase ou uma reescrita do histórico em andamento. Conclua-o (Continuar) ou aborte-o primeiro e tente de novo.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>A cherry-pick is in progress. Finish it (Continue) or abort it first, then try again.</source>
        <translation>Há um cherry-pick em andamento. Conclua-o (Continuar) ou aborte-o primeiro e tente de novo.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>A revert is in progress. Finish it (Continue) or abort it first, then try again.</source>
        <translation>Há uma reversão em andamento. Conclua-a (Continuar) ou aborte-a primeiro e tente de novo.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>A bisect is in progress (git bisect). End it with git bisect reset first, then try again.</source>
        <translation>Há um bisect em andamento (git bisect). Encerre-o primeiro com git bisect reset e tente de novo.</translation>
    </message>
    <message>
        <location line="+185"/>
        <source>the saved versions are no longer in the repository (a clean-up such as git gc removed them), so nothing was changed</source>
        <translation>as versões salvas não estão mais no repositório (uma limpeza como git gc as removeu), então nada foi alterado</translation>
    </message>
    <message>
        <location line="+515"/>
        <source>%1 is a folder now (it was a file). Move it out of the way first; nothing was changed.</source>
        <translation>%1 agora é uma pasta (era um arquivo). Tire-a do caminho primeiro; nada foi alterado.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>%1 is a file now (it was a folder). Move it out of the way first; nothing was changed.</source>
        <translation>%1 agora é um arquivo (era uma pasta). Tire-o do caminho primeiro; nada foi alterado.</translation>
    </message>
    <message>
        <location line="+246"/>
        <source>both deleted</source>
        <translation>ambos excluíram</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>added by us</source>
        <translation>adicionado por nós</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>deleted by them</source>
        <translation>excluído por eles</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>added by them</source>
        <translation>adicionado por eles</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>deleted by us</source>
        <translation>excluído por nós</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>both added</source>
        <translation>ambos adicionaram</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>both modified</source>
        <translation>ambos modificaram</translation>
    </message>
    <message>
        <location line="+169"/>
        <source>The folder doesn&apos;t exist.</source>
        <translation>A pasta não existe.</translation>
    </message>
    <message>
        <location line="+7"/>
        <location filename="../src/mcp_bridge_git.cpp" line="+553"/>
        <source>Git isn&apos;t installed or isn&apos;t on the PATH.</source>
        <translation>O Git não está instalado ou não está no PATH.</translation>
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
        <translation>Esta pasta não é um repositório git.</translation>
    </message>
    <message>
        <source>The %1 it started is still in progress: Continue or Abort it.</source>
        <translation type="vanished">O %1 que ele iniciou ainda está em andamento: Continue ou Aborte.</translation>
    </message>
    <message>
        <location line="-2778"/>
        <source>git&apos;s lock file %1 is still there. If no git program is running, delete it, then go on.</source>
        <translation>O arquivo de bloqueio do git %1 ainda existe. Se nenhum programa git estiver em execução, exclua-o e prossiga.</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Notepatra stopped while this was running (it was closed or crashed).</source>
        <translation>O Notepatra parou enquanto isto era executado (foi fechado ou travou).</translation>
    </message>
    <message>
        <location line="+160"/>
        <source>Once it is done, Undo again finishes the job.</source>
        <translation>Quando terminar, Desfazer de novo conclui o trabalho.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Your post-checkout hook reported a problem afterwards (what was done stands): %1</source>
        <translation>Seu hook post-checkout relatou um problema depois (o que foi feito permanece): %1</translation>
    </message>
    <message>
        <location line="+43"/>
        <source>Nothing changed, so there is nothing to undo.</source>
        <translation>Nada mudou, então não há nada para desfazer.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The action failed, so there is nothing to undo.</source>
        <translation>A ação falhou, então não há nada para desfazer.</translation>
    </message>
    <message>
        <location line="+74"/>
        <location filename="../src/git_engine_undo.cpp" line="+14"/>
        <source>That activity entry no longer exists.</source>
        <translation>Essa entrada de atividade não existe mais.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location filename="../src/git_engine_undo.cpp" line="+2"/>
        <source>This was already undone.</source>
        <translation>Isto já foi desfeito.</translation>
    </message>
    <message>
        <location line="+252"/>
        <source>Test the connection</source>
        <translation>Testar a conexão</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Enter a server address.</source>
        <translation>Digite o endereço de um servidor.</translation>
    </message>
    <message numerus="yes">
        <location line="+20"/>
        <source>The server didn&apos;t answer within %n second(s). Check the address and your network, then try again.</source>
        <translation>
            <numerusform>O servidor não respondeu em %n segundo. Verifique o endereço e sua rede e tente de novo.</numerusform>
            <numerusform>O servidor não respondeu em %n segundos. Verifique o endereço e sua rede e tente de novo.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Connection test</source>
        <translation>Teste de conexão</translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>Connected. The server has %n branch(es).</source>
        <translation>
            <numerusform>Conectado. O servidor tem %n branch.</numerusform>
            <numerusform>Conectado. O servidor tem %n branches.</numerusform>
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
        <translation>Commit desconhecido: %1.</translation>
    </message>
    <message>
        <location line="-1433"/>
        <source>Choose a file inside the repository.</source>
        <translation>Escolha um arquivo dentro do repositório.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>%1 doesn&apos;t exist in your files.</source>
        <translation>%1 não existe nos seus arquivos.</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+22"/>
        <source>%1 is too big to show here.</source>
        <translation>%1 é grande demais para mostrar aqui.</translation>
    </message>
    <message>
        <location line="-11"/>
        <source>Unknown revision %1.</source>
        <translation>Revisão desconhecida: %1.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>%1 isn&apos;t in that version.</source>
        <translation>%1 não está nessa versão.</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Switch to %1 (checkout)</source>
        <translation>Mudar para %1 (checkout)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>There is no branch, tag or commit named &quot;%1&quot;.</source>
        <translation>Não há branch, tag ou commit chamado &quot;%1&quot;.</translation>
    </message>
    <message>
        <location line="+43"/>
        <source>Switching to %1</source>
        <translation>Mudando para %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>You&apos;re now on branch %1. Your files show that branch&apos;s version.</source>
        <translation>Agora você está na branch %1. Seus arquivos mostram a versão dessa branch.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>You&apos;re now looking at %1 directly (no branch). Create a branch here if you want to keep new commits.</source>
        <translation>Agora você está vendo %1 diretamente (sem branch). Crie uma branch aqui se quiser manter novos commits.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Switch back to %1.</source>
        <translation>Voltar para %1.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Create branch %1</source>
        <translation>Criar a branch %1</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&quot;%1&quot; can&apos;t be a branch name. Use letters, numbers, - and /, without spaces.</source>
        <translation>&quot;%1&quot; não pode ser nome de branch. Use letras, números, - e /, sem espaços.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>A branch named %1 already exists.</source>
        <translation>Já existe uma branch chamada %1.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Unknown starting point.</source>
        <translation>Ponto de partida desconhecido.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Creating branch %1</source>
        <translation>Criando a branch %1</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Made a new branch %1 and switched to it. New commits go there.</source>
        <translation>Nova branch %1 criada e ativada. Os novos commits vão para ela.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Made a new branch %1 at %2.</source>
        <translation>Nova branch %1 criada em %2.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Delete branch %1 again.</source>
        <translation>Excluir a branch %1 de novo.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Rename branch %1 to %2</source>
        <translation>Renomear a branch %1 para %2</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&quot;%1&quot; can&apos;t be a branch name.</source>
        <translation>&quot;%1&quot; não pode ser nome de branch.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Renaming branch %1</source>
        <translation>Renomeando a branch %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Branch %1 is now called %2.</source>
        <translation>A branch %1 agora se chama %2.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Rename %1 back to %2.</source>
        <translation>Renomear %1 de volta para %2.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Delete branch %1</source>
        <translation>Excluir a branch %1</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+108"/>
        <source>There is no local branch named %1.</source>
        <translation>Não há branch local chamada %1.</translation>
    </message>
    <message>
        <location line="-96"/>
        <source>Branch %1 has commits that no other branch has. Delete it anyway? (Undo can bring it back.)</source>
        <translation>A branch %1 tem commits que nenhuma outra branch tem. Excluir mesmo assim? (Desfazer pode trazê-la de volta.)</translation>
    </message>
    <message>
        <location line="+5"/>
        <location filename="../src/git_engine_undo.cpp" line="-839"/>
        <source>Deleting branch %1</source>
        <translation>Excluindo a branch %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Deleted branch %1 (it was at %2). Its commits are kept for Undo.</source>
        <translation>Branch %1 excluída (estava em %2). Os commits dela são mantidos para Desfazer.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Bring branch %1 back at %2.</source>
        <translation>Trazer a branch %1 de volta em %2.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Track %1 as %2</source>
        <translation>Rastrear %1 como %2</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>There is no server branch %1. Fetch first.</source>
        <translation>Não há branch %1 no servidor. Faça fetch primeiro.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Can&apos;t use %1 as the local branch name (it is taken or invalid).</source>
        <translation>Não é possível usar %1 como nome da branch local (já está em uso ou é inválido).</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Tracking %1</source>
        <translation>Rastreando %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Made local branch %1 that follows %2 on the server.</source>
        <translation>Criada a branch local %1, que acompanha %2 no servidor.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Delete local branch %1 again.</source>
        <translation>Excluir a branch local %1 de novo.</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Link %1 to %2</source>
        <translation>Vincular %1 a %2</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Linking %1</source>
        <translation>Vinculando %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 no longer follows a server branch.</source>
        <translation>%1 não acompanha mais uma branch do servidor.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>%1 now follows %2: Pull and Push use it.</source>
        <translation>%1 agora acompanha %2: Pull e Push usam essa branch.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Put back %1&apos;s previous link.</source>
        <translation>Restaurar o vínculo anterior de %1.</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>Stage %1</source>
        <translation>Adicionar %1 ao stage</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>Stage %n file(s)</source>
        <translation>
            <numerusform>Adicionar %n arquivo ao stage</numerusform>
            <numerusform>Adicionar %n arquivos ao stage</numerusform>
        </translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+63"/>
        <location line="+83"/>
        <location line="+857"/>
        <source>No files were chosen.</source>
        <translation>Nenhum arquivo foi escolhido.</translation>
    </message>
    <message>
        <location line="-990"/>
        <location line="+28"/>
        <source>Staging</source>
        <translation>Adicionando ao stage</translation>
    </message>
    <message numerus="yes">
        <location line="-24"/>
        <source>Marked %n file(s) to go into the next commit.</source>
        <translation>
            <numerusform>%n arquivo marcado para entrar no próximo commit.</numerusform>
            <numerusform>%n arquivos marcados para entrar no próximo commit.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+28"/>
        <source>Unstage them again.</source>
        <translation>Removê-los do stage de novo.</translation>
    </message>
    <message>
        <location line="-21"/>
        <source>Stage all changes</source>
        <translation>Adicionar todas as alterações ao stage</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>There are no changes to stage.</source>
        <translation>Não há alterações para adicionar ao stage.</translation>
    </message>
    <message numerus="yes">
        <location line="+11"/>
        <source>Marked all changes (%n file(s)) to go into the next commit.</source>
        <translation>
            <numerusform>Todas as alterações (%n arquivo) marcadas para entrar no próximo commit.</numerusform>
            <numerusform>Todas as alterações (%n arquivos) marcadas para entrar no próximo commit.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Unstage %1</source>
        <translation>Remover %1 do stage</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>Unstage %n file(s)</source>
        <translation>
            <numerusform>Remover %n arquivo do stage</numerusform>
            <numerusform>Remover %n arquivos do stage</numerusform>
        </translation>
    </message>
    <message>
        <location line="+26"/>
        <location line="+40"/>
        <source>Unstaging</source>
        <translation>Removendo do stage</translation>
    </message>
    <message numerus="yes">
        <location line="-37"/>
        <source>Took %n file(s) out of the next commit. The files keep your changes.</source>
        <translation>
            <numerusform>%n arquivo retirado do próximo commit. O arquivo mantém suas alterações.</numerusform>
            <numerusform>%n arquivos retirados do próximo commit. Os arquivos mantêm suas alterações.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+7"/>
        <location line="+38"/>
        <source>Stage them again.</source>
        <translation>Adicioná-los ao stage de novo.</translation>
    </message>
    <message>
        <location line="-31"/>
        <source>Unstage everything</source>
        <translation>Remover tudo do stage</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Nothing is staged.</source>
        <translation>Nada está no stage.</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Nothing is staged now. The files keep your changes.</source>
        <translation>Agora nada está no stage. Os arquivos mantêm suas alterações.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Discard changes to %1</source>
        <translation>Descartar as alterações em %1</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>Discard changes to %n file(s)</source>
        <translation>
            <numerusform>Descartar as alterações em %n arquivo</numerusform>
            <numerusform>Descartar as alterações em %n arquivos</numerusform>
        </translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Those files have no changes to discard.</source>
        <translation>Esses arquivos não têm alterações para descartar.</translation>
    </message>
    <message>
        <location line="+9"/>
        <location line="+111"/>
        <source>Couldn&apos;t save a safety copy first, so nothing was discarded: %1</source>
        <translation>Não foi possível salvar uma cópia de segurança antes, então nada foi descartado: %1</translation>
    </message>
    <message>
        <location line="-86"/>
        <source>Bring the discarded changes back from the safety copy.</source>
        <translation>Trazer de volta as alterações descartadas a partir da cópia de segurança.</translation>
    </message>
    <message>
        <location line="+10"/>
        <location line="+121"/>
        <source>Part of it was done before git stopped; Undo brings it all back from the safety copy.</source>
        <translation>Parte disso foi feita antes de o git parar; Desfazer traz tudo de volta a partir da cópia de segurança.</translation>
    </message>
    <message>
        <location line="-109"/>
        <location line="+103"/>
        <source>Discarding</source>
        <translation>Descartando</translation>
    </message>
    <message>
        <location line="-76"/>
        <source>Deleting new files</source>
        <translation>Excluindo arquivos novos</translation>
    </message>
    <message numerus="yes">
        <location line="+5"/>
        <source>Threw away the changes to %n file(s); they match the last commit again. A safety copy is kept, so Undo brings the changes back.</source>
        <translation>
            <numerusform>As alterações em %n arquivo foram descartadas; ele voltou a ser igual ao último commit. Uma cópia de segurança é mantida, então Desfazer traz as alterações de volta.</numerusform>
            <numerusform>As alterações em %n arquivos foram descartadas; eles voltaram a ser iguais ao último commit. Uma cópia de segurança é mantida, então Desfazer traz as alterações de volta.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+4"/>
        <source>There were no changes to keep a copy of.</source>
        <translation>Não havia alterações para copiar.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Discard all changes</source>
        <translation>Descartar todas as alterações</translation>
    </message>
    <message>
        <source>Finish or abort the %1 in progress first.</source>
        <translation type="vanished">Conclua ou aborte primeiro o %1 em andamento.</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>There are no changes to discard.</source>
        <translation>Não há alterações para descartar.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Bring every discarded change back from the safety copy.</source>
        <translation>Trazer de volta todas as alterações descartadas a partir da cópia de segurança.</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>Threw away every change, new files too. A safety copy is kept, so Undo brings it all back.</source>
        <translation>Todas as alterações foram descartadas, inclusive os arquivos novos. Uma cópia de segurança é mantida, então Desfazer traz tudo de volta.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Threw away every change to tracked files. A safety copy is kept, so Undo brings it all back.</source>
        <translation>Todas as alterações nos arquivos rastreados foram descartadas. Uma cópia de segurança é mantida, então Desfazer traz tudo de volta.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Reset to %1 (%2)</source>
        <translation>Redefinir para %1 (%2)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Unknown reset mode %1.</source>
        <translation>Modo de redefinição desconhecido: %1.</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Couldn&apos;t save a safety copy first, so nothing was reset: %1</source>
        <translation>Não foi possível salvar uma cópia de segurança antes, então nada foi redefinido: %1</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Reset</source>
        <translation>Redefinir</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Moved the branch back to %1. Undo moves it forward again.</source>
        <translation>A branch voltou para %1. Desfazer a avança de novo.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Move the branch back to %1.</source>
        <translation>Voltar a branch para %1.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Amend the last commit</source>
        <translation>Corrigir o último commit</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Commit (Save version)</source>
        <translation>Commit (Salvar versão)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Write a short note saying what changed.</source>
        <translation>Escreva uma nota curta dizendo o que mudou.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>There is no commit to amend yet.</source>
        <translation>Ainda não há commit para corrigir.</translation>
    </message>
    <message>
        <location line="+9"/>
        <location line="+86"/>
        <source>Couldn&apos;t write the commit message: %1</source>
        <translation>Não foi possível gravar a mensagem do commit: %1</translation>
    </message>
    <message>
        <location line="-71"/>
        <source>Nothing is staged. Stage the files to save first.</source>
        <translation>Nada está no stage. Primeiro adicione ao stage os arquivos a salvar.</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+78"/>
        <source>Git needs your name and email before the first commit. Set them in the Identity step.</source>
        <translation>O Git precisa do seu nome e e-mail antes do primeiro commit. Defina-os na etapa Identidade.</translation>
    </message>
    <message>
        <location line="-74"/>
        <source>Commit</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Commit</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Replaced the last commit with %1 (new note and staged files).</source>
        <translation>O último commit foi substituído por %1 (nova nota e arquivos do stage).</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Saved a version %1 on %2 with your note. It is only on this computer until you Push.</source>
        <translation>Versão %1 salva em %2 com a sua nota. Ela fica só neste computador até você fazer Push.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>(no branch)</source>
        <translation>(sem branch)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Put the commit back as it was before the amend; the amended changes stay staged.</source>
        <translation>Restaurar o commit como era antes da correção; as alterações corrigidas continuam no stage.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Take the commit back; its changes stay staged, nothing is lost.</source>
        <translation>Desfazer o commit; as alterações dele continuam no stage, nada se perde.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Restore version %1</source>
        <translation>Restaurar a versão %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Unknown version %1.</source>
        <translation>Versão desconhecida: %1.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Some files still have conflicts. Resolve them (or discard them) first, then restore.</source>
        <translation>Alguns arquivos ainda têm conflitos. Resolva-os (ou descarte-os) primeiro e depois restaure.</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Saving a version</source>
        <translation>Salvando uma versão</translation>
    </message>
    <message>
        <location line="+41"/>
        <location filename="../src/git_engine_undo.cpp" line="+514"/>
        <location filename="../src/sqlfmtpanel.cpp" line="+304"/>
        <location line="+41"/>
        <source>Nothing was changed.</source>
        <translation>Nada foi alterado.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Not everything could be put back yet. Undo puts your files, staging and branch back as they were.</source>
        <translation>Ainda não foi possível restaurar tudo. Desfazer devolve seus arquivos, o stage e a branch ao estado anterior.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Put your files, staging and branch back as they were before the restore.</source>
        <translation>Devolver seus arquivos, o stage e a branch ao estado de antes da restauração.</translation>
    </message>
    <message>
        <location line="+11"/>
        <location filename="../src/git_engine_undo.cpp" line="-451"/>
        <location line="+81"/>
        <location line="+847"/>
        <source>Couldn&apos;t save a safety copy first, so nothing changed: %1</source>
        <translation>Não foi possível salvar uma cópia de segurança antes, então nada mudou: %1</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Saving your current files</source>
        <translation>Salvando seus arquivos atuais</translation>
    </message>
    <message>
        <source>Saved before restoring %1</source>
        <translation type="vanished">Salvo antes de restaurar %1</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Restoring</source>
        <translation>Restaurando</translation>
    </message>
    <message>
        <source>Restored the version %1</source>
        <translation type="vanished">Versão %1 restaurada</translation>
    </message>
    <message>
        <location line="-3518"/>
        <source>ssh won&apos;t use your SSH key: other people on this computer can read the key file. Choose the key under SSH key and press Make it private (or run chmod 600 on it), then try again.</source>
        <translation>O ssh não vai usar sua chave SSH: outras pessoas neste computador podem ler o arquivo da chave. Escolha a chave em Chave SSH e clique em Tornar privada (ou execute chmod 600 nela) e tente de novo.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Sign-in was cancelled. Try again and enter your user name and access token.</source>
        <translation>O login foi cancelado. Tente novamente e informe seu usuário e token de acesso.</translation>
    </message>
    <message>
        <location line="+94"/>
        <source>The server&apos;s SSH key is not the one this computer trusted before. That can mean someone is between you and the server. Don&apos;t go on: ask whoever runs the server whether its key changed.</source>
        <translation>A chave SSH do servidor não é a mesma em que este computador confiava antes. Isso pode significar que há alguém entre você e o servidor. Não continue: pergunte a quem administra o servidor se a chave dele mudou.</translation>
    </message>
    <message>
        <location line="+3433"/>
        <source>Your files are back as they were in %1, saved as a new version. The versions in between are kept.</source>
        <translation>Seus arquivos voltaram a ser como em %1, salvos como uma nova versão. As versões intermediárias são mantidas.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Go back to your files as they were before the restore.</source>
        <translation>Voltar seus arquivos ao estado de antes da restauração.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Stash changes (put aside)</source>
        <translation>Fazer stash (guardar as alterações)</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>There are no changes to stash.</source>
        <translation>Não há alterações para guardar no stash.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+12"/>
        <source>Stash</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Stash</translation>
    </message>
    <message>
        <location line="-5"/>
        <source>Put your changes aside; your files match the last commit now. Pop the stash to bring them back.</source>
        <translation>Suas alterações foram guardadas; seus arquivos agora são iguais ao último commit. Faça pop do stash para trazê-las de volta.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Your changes were put in a stash before git stopped. Undo brings them back.</source>
        <translation>Suas alterações foram para um stash antes de o git parar. Desfazer as traz de volta.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Bring the stashed changes back (pop).</source>
        <translation>Trazer de volta as alterações do stash (pop).</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Pop stash %1 (bring back)</source>
        <translation>Pop do stash %1 (trazer de volta)</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+54"/>
        <location filename="../src/git_engine_extra.cpp" line="-139"/>
        <source>There is no stash %1.</source>
        <translation>Não há stash %1.</translation>
    </message>
    <message>
        <location line="-37"/>
        <source>Pop stash</source>
        <translation>Pop do stash</translation>
    </message>
    <message>
        <location line="+2"/>
        <location filename="../src/git_engine_extra.cpp" line="+25"/>
        <source>The stash conflicts with your files. It is still kept. Fix the conflicts or Undo to go back.</source>
        <translation>O stash entra em conflito com seus arquivos. Ele continua guardado. Corrija os conflitos ou use Desfazer para voltar.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Put your files back as before the pop.</source>
        <translation>Devolver seus arquivos ao estado de antes do pop.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Brought the stashed changes back into your files and removed the stash.</source>
        <translation>As alterações do stash voltaram para seus arquivos e o stash foi removido.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Put the changes back into the stash.</source>
        <translation>Colocar as alterações de volta no stash.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Delete stash %1</source>
        <translation>Excluir o stash %1</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Delete stash</source>
        <translation>Excluir stash</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Deleted the stash &quot;%1&quot;. A copy is kept for Undo.</source>
        <translation>Stash &quot;%1&quot; excluído. Uma cópia é mantida para Desfazer.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Put the stash back.</source>
        <translation>Restaurar o stash.</translation>
    </message>
    <message numerus="yes">
        <location line="+39"/>
        <source>%n file(s) have conflicts. Pick a side for each (or edit it), mark it resolved, then Continue. Or Abort, or Undo.</source>
        <translation>
            <numerusform>%n arquivo tem conflitos. Escolha um lado (ou edite-o), marque-o como resolvido e clique em Continuar. Ou Abortar, ou Desfazer.</numerusform>
            <numerusform>%n arquivos têm conflitos. Escolha um lado para cada um (ou edite-o), marque-o como resolvido e clique em Continuar. Ou Abortar, ou Desfazer.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Abort and go back to how things were before.</source>
        <translation>Abortar e voltar ao estado anterior.</translation>
    </message>
    <message>
        <location line="+9"/>
        <location filename="../src/git_engine_extra.cpp" line="+68"/>
        <source>Already up to date; nothing changed.</source>
        <translation>Já está atualizado; nada mudou.</translation>
    </message>
    <message>
        <location line="+9"/>
        <location filename="../src/git_engine_extra.cpp" line="+13"/>
        <source>Move %1 back to %2 (your uncommitted work is kept).</source>
        <translation>Voltar %1 para %2 (seu trabalho sem commit é mantido).</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Merge %1 into the current branch</source>
        <translation>Mesclar %1 na branch atual</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Unknown branch or commit %1.</source>
        <translation>Branch ou commit desconhecido: %1.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Merge</source>
        <translation>Mesclar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Brought the changes from %1 into this branch.</source>
        <translation>As alterações de %1 foram trazidas para esta branch.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Revert %1 (undo it with a new commit)</source>
        <translation>Reverter %1 (desfazer com um novo commit)</translation>
    </message>
    <message>
        <location line="+12"/>
        <location filename="../src/git_engine_undo.cpp" line="-487"/>
        <source>Revert</source>
        <translation>Reverter</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Made a new commit that undoes %1. History is kept, so this is safe even after a push.</source>
        <translation>Foi criado um novo commit que desfaz %1. O histórico é mantido, então isso é seguro mesmo depois de um push.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Copy commit %1 here (cherry-pick)</source>
        <translation>Copiar o commit %1 para cá (cherry-pick)</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Cherry-pick</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Cherry-pick</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copied the changes of %1 onto this branch as a new commit.</source>
        <translation>As alterações de %1 foram copiadas para esta branch como um novo commit.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Resolve %1 (keep %2)</source>
        <translation>Resolver %1 (manter %2)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Choose ours or theirs.</source>
        <translation>Escolha ours ou theirs.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>%1 has no conflict.</source>
        <translation>%1 não tem conflito.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Couldn&apos;t save a safety copy of %1 first, so nothing changed: %2</source>
        <translation>Não foi possível salvar uma cópia de segurança de %1 antes, então nada mudou: %2</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Resolving %1</source>
        <translation>Resolvendo %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Kept your version of %1 and marked it resolved.</source>
        <translation>Sua versão de %1 foi mantida e marcada como resolvida.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Took the incoming version of %1 and marked it resolved.</source>
        <translation>A versão recebida de %1 foi usada e marcada como resolvida.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Put the conflict back in %1, with the file as it was.</source>
        <translation>O conflito voltou para %1, com o arquivo como estava.</translation>
    </message>
    <message numerus="yes">
        <location line="+7"/>
        <source>Mark %n file(s) resolved</source>
        <translation>
            <numerusform>Marcar %n arquivo como resolvido</numerusform>
            <numerusform>Marcar %n arquivos como resolvidos</numerusform>
        </translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Marking resolved</source>
        <translation>Marcando como resolvido</translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>Marked %n file(s) as resolved with their current content.</source>
        <translation>
            <numerusform>%n arquivo marcado como resolvido com o conteúdo atual.</numerusform>
            <numerusform>%n arquivos marcados como resolvidos com o conteúdo atual.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Mark them as conflicted again; their content stays as it is.</source>
        <translation>Marcá-los como em conflito de novo; o conteúdo continua como está.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Create tag %1</source>
        <translation>Criar a tag %1</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&quot;%1&quot; can&apos;t be a tag name.</source>
        <translation>&quot;%1&quot; não pode ser nome de tag.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Tag %1 already exists.</source>
        <translation>A tag %1 já existe.</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Creating tag %1</source>
        <translation>Criando a tag %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Labelled %1 as %2.</source>
        <translation>%1 recebeu a tag %2.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Delete tag %1 again.</source>
        <translation>Excluir a tag %1 de novo.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Delete tag %1</source>
        <translation>Excluir a tag %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>There is no tag %1.</source>
        <translation>Não há tag %1.</translation>
    </message>
    <message>
        <location line="+6"/>
        <location filename="../src/git_engine_undo.cpp" line="-185"/>
        <source>Deleting tag %1</source>
        <translation>Excluindo a tag %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Deleted tag %1 on this computer.</source>
        <translation>Tag %1 excluída neste computador.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Bring tag %1 back.</source>
        <translation>Trazer a tag %1 de volta.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Push tag %1 to %2</source>
        <translation>Enviar a tag %1 para %2</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Unknown remote or tag.</source>
        <translation>Remoto ou tag desconhecido.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Pushing tag %1</source>
        <translation>Enviando a tag %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Uploaded tag %1 to %2.</source>
        <translation>Tag %1 enviada para %2.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Delete tag %1 from %2.</source>
        <translation>Excluir a tag %1 de %2.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Delete the tag from the server</source>
        <translation>Excluir a tag do servidor</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Others may already have downloaded it.</source>
        <translation>Outras pessoas talvez já a tenham baixado.</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Add server %1</source>
        <translation>Adicionar o servidor %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Use a simple name (like origin) and the repository&apos;s address.</source>
        <translation>Use um nome simples (como origin) e o endereço do repositório.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Adding server %1</source>
        <translation>Adicionando o servidor %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>A server named %1 already exists.</source>
        <translation>Já existe um servidor chamado %1.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>This repository now knows the server %1 as &quot;%2&quot;. Fetch or Push to use it.</source>
        <translation>Este repositório agora conhece o servidor %1 como &quot;%2&quot;. Use Fetch ou Push para usá-lo.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Remove server %1 again.</source>
        <translation>Remover o servidor %1 de novo.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Remove server %1</source>
        <translation>Remover o servidor %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Unknown server %1.</source>
        <translation>Servidor desconhecido: %1.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>There is no server named %1.</source>
        <translation>Não há servidor chamado %1.</translation>
    </message>
    <message>
        <location line="+51"/>
        <location filename="../src/git_engine_undo.cpp" line="+29"/>
        <source>Removing server %1</source>
        <translation>Removendo o servidor %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>This repository no longer knows the server %1. Nothing on the server changed.</source>
        <translation>Este repositório não conhece mais o servidor %1. Nada mudou no servidor.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Add server %1 back as it was.</source>
        <translation>Adicionar o servidor %1 de volta como era.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Rename server %1 to %2</source>
        <translation>Renomear o servidor %1 para %2</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Use a simple name like origin.</source>
        <translation>Use um nome simples, como origin.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Renaming server %1</source>
        <translation>Renomeando o servidor %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Server %1 is now called %2.</source>
        <translation>O servidor %1 agora se chama %2.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Rename server %1 back to %2.</source>
        <translation>Renomear o servidor %1 de volta para %2.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Change the address of %1</source>
        <translation>Alterar o endereço de %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Enter the repository&apos;s address.</source>
        <translation>Digite o endereço do repositório.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Changing the address of %1</source>
        <translation>Alterando o endereço de %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>%1 now points to %2.</source>
        <translation>%1 agora aponta para %2.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Point %1 back to %2.</source>
        <translation>Apontar %1 de volta para %2.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Fetch (Check the server for news)</source>
        <translation>Fetch (Ver novidades no servidor)</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Fetch</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Fetch</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Downloaded what&apos;s new on the servers. Your files and branches didn&apos;t change; Pull to bring changes in.</source>
        <translation>As novidades dos servidores foram baixadas. Seus arquivos e branches não mudaram; faça Pull para trazer as alterações.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Fetch only downloads; nothing of yours changed.</source>
        <translation>O Fetch só baixa; nada seu mudou.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Pull (Get latest)</source>
        <translation>Pull (Receber)</translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+174"/>
        <location filename="../src/git_engine_extra.cpp" line="-57"/>
        <source>Unknown server or branch.</source>
        <translation>Servidor ou branch desconhecido.</translation>
    </message>
    <message>
        <location line="-169"/>
        <location line="+47"/>
        <location filename="../src/git_engine_extra.cpp" line="+6"/>
        <source>You&apos;re not on a branch. Switch to a branch first.</source>
        <translation>Você não está em uma branch. Mude para uma branch primeiro.</translation>
    </message>
    <message>
        <location line="-31"/>
        <location filename="../src/git_engine_extra.cpp" line="+19"/>
        <source>This branch isn&apos;t linked to a server branch yet. Push it with &quot;link to server&quot; first, or choose the server and branch to pull.</source>
        <translation>Esta branch ainda não está vinculada a uma branch do servidor. Faça push dela com &quot;vincular ao servidor&quot; primeiro ou escolha o servidor e a branch para o pull.</translation>
    </message>
    <message>
        <location line="+4"/>
        <location filename="../src/git_engine_extra.cpp" line="+14"/>
        <source>Pull</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Pull</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Got the latest changes from the server and merged them into your branch.</source>
        <translation>As alterações mais recentes do servidor foram recebidas e mescladas na sua branch.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Push (Upload)</source>
        <translation>Push (Enviar)</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>There is no local branch %1 (make a commit first).</source>
        <translation>Não há branch local %1 (faça um commit primeiro).</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Add a server first (Connect a host), then push.</source>
        <translation>Adicione um servidor primeiro (Conectar um host) e depois faça push.</translation>
    </message>
    <message>
        <location line="+39"/>
        <location filename="../src/git_engine_undo.cpp" line="+178"/>
        <source>Push</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Push</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The server already had everything; nothing was uploaded.</source>
        <translation>O servidor já tinha tudo; nada foi enviado.</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Uploaded branch %1 to %2 as a new branch there.</source>
        <translation>A branch %1 foi enviada para %2 como uma nova branch lá.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Uploaded your new commits on %1 to %2 (%3 to %4).</source>
        <translation>Seus novos commits em %1 foram enviados para %2 (%3 a %4).</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>A push can&apos;t be taken back silently. Choose Revert and push (safe), or move the server back.</source>
        <translation>Um push não pode ser desfeito em silêncio. Escolha Reverter e enviar (seguro) ou volte o servidor.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Revert and push (safe)</source>
        <translation>Reverter e enviar (seguro)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Makes new commits that undo the uploaded ones and uploads them. History is kept, so nobody&apos;s copy breaks.</source>
        <translation>Cria novos commits que desfazem os enviados e os envia. O histórico é mantido, então a cópia de ninguém quebra.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Delete the branch from the server</source>
        <translation>Excluir a branch do servidor</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Move the server back</source>
        <translation>Voltar o servidor</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Deletes %1 on %2. Anyone who already downloaded it keeps a copy.</source>
        <translation>Exclui %1 em %2. Quem já a baixou mantém uma cópia.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Moves %1 on %2 back to %3 with --force-with-lease. Anyone who already downloaded the new commits will have problems; use only if nobody else uses this branch.</source>
        <translation>Volta %1 em %2 para %3 com --force-with-lease. Quem já baixou os novos commits terá problemas; use só se ninguém mais usa esta branch.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Delete %1 from server %2</source>
        <translation>Excluir %1 do servidor %2</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Deleting %1 from the server</source>
        <translation>Excluindo %1 do servidor</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Deleted branch %1 on %2.</source>
        <translation>Branch %1 excluída em %2.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Notepatra had no copy of that branch (fetch first next time), so it can&apos;t be put back.</source>
        <translation>O Notepatra não tinha cópia dessa branch (faça fetch antes, da próxima vez), então ela não pode ser restaurada.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Upload branch %1 to %2 again at %3.</source>
        <translation>Enviar a branch %1 para %2 de novo em %3.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Clone %1</source>
        <translation>Clonar %1</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Choose a repository address and an empty or new folder.</source>
        <translation>Escolha o endereço de um repositório e uma pasta vazia ou nova.</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Clone</source>
        <translation>Clonar</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Downloaded the repository into %1.</source>
        <translation>O repositório foi baixado em %1.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>To undo a clone, delete the folder %1.</source>
        <translation>Para desfazer um clone, exclua a pasta %1.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Turn on versions for this folder (git init)</source>
        <translation>Ativar versões para esta pasta (git init)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Choose an existing folder.</source>
        <translation>Escolha uma pasta existente.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Versions are already on for this folder.</source>
        <translation>As versões já estão ativadas para esta pasta.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Turning on versions</source>
        <translation>Ativando versões</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>This folder now keeps versions. Nothing is saved yet: save a version to start the timeline.</source>
        <translation>Esta pasta agora guarda versões. Nada foi salvo ainda: salve uma versão para começar a linha do tempo.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>To turn versions off again, delete the hidden .git folder in %1.</source>
        <translation>Para desativar as versões de novo, exclua a pasta oculta .git em %1.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Set your name and email</source>
        <translation>Definir seu nome e e-mail</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Enter your name and an email address.</source>
        <translation>Digite seu nome e um endereço de e-mail.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Setting your identity</source>
        <translation>Definindo sua identidade</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Your commits will be signed as %1 &lt;%2&gt;.</source>
        <translation>Seus commits serão assinados como %1 &lt;%2&gt;.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Put back the previous name and email.</source>
        <translation>Restaurar o nome e o e-mail anteriores.</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>Remember me (sign-in)</source>
        <translation>Lembrar de mim (login)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Setting up sign-in</source>
        <translation>Configurando o login</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Git will remember your sign-in in memory for an hour. No keychain helper was found on this computer; nothing is written to disk.</source>
        <translation>O Git vai lembrar seu login na memória por uma hora. Nenhum auxiliar de chaveiro foi encontrado neste computador; nada é gravado no disco.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Git will remember your sign-in in this computer&apos;s keychain (%1). Notepatra never stores passwords or tokens itself.</source>
        <translation>O Git vai lembrar seu login no chaveiro deste computador (%1). O próprio Notepatra nunca armazena senhas nem tokens.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Put back the previous sign-in setting.</source>
        <translation>Restaurar a configuração de login anterior.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Save sign-in in keychain</source>
        <translation>Salvar login no chaveiro</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Couldn&apos;t save your sign-in to this computer&apos;s keychain. Your token is still remembered in memory until you quit Notepatra.</source>
        <translation>Não foi possível salvar seu login no chaveiro deste computador. Seu token continua na memória até você fechar o Notepatra.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Git saved your sign-in for %1 in this computer&apos;s keychain. Notepatra never stores passwords or tokens itself.</source>
        <translation>O Git salvou seu login para %1 no chaveiro deste computador. O Notepatra nunca armazena senhas ou tokens.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Let ssh choose the SSH key</source>
        <translation>Deixar o ssh escolher a chave SSH</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Use the SSH key %1</source>
        <translation>Usar a chave SSH %1</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>%1 isn&apos;t an SSH private key.</source>
        <translation>%1 não é uma chave privada SSH.</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>Choosing the SSH key</source>
        <translation>Escolhendo a chave SSH</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>ssh chooses the key again for this repository: ssh-agent, ~/.ssh/config, then the usual key files.</source>
        <translation>O ssh volta a escolher a chave para este repositório: ssh-agent, ~/.ssh/config e depois os arquivos de chave habituais.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>This repository signs in to servers with the SSH key %1, in Notepatra and in your terminal. If the key has a passphrase, Notepatra asks for it when it connects.</source>
        <translation>Este repositório faz login nos servidores com a chave SSH %1, no Notepatra e no seu terminal. Se a chave tiver uma frase secreta, o Notepatra vai pedi-la ao se conectar.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Put back the previous SSH key setting.</source>
        <translation>Restaurar a configuração de chave SSH anterior.</translation>
    </message>
    <message>
        <location filename="../src/git_engine_extra.cpp" line="-94"/>
        <source>Apply stash %1 (keep it)</source>
        <translation>Aplicar o stash %1 (mantê-lo)</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Put your files back as before the apply (the stash stays in the list).</source>
        <translation>Devolver seus arquivos ao estado de antes da aplicação (o stash continua na lista).</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Apply stash</source>
        <translation>Aplicar stash</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Brought the stashed changes back into your files. The stash is still in the list.</source>
        <translation>As alterações do stash voltaram para seus arquivos. O stash continua na lista.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Pull (Get latest, fast-forward only)</source>
        <translation>Pull (Receber, só fast-forward)</translation>
    </message>
    <message>
        <location line="+38"/>
        <source>Your branch and the server&apos;s branch have both moved on, so a fast-forward isn&apos;t possible. Nothing changed. Pull with a merge to combine them.</source>
        <translation>Sua branch e a do servidor avançaram as duas, então um fast-forward não é possível. Nada mudou. Faça pull com mesclagem para combiná-las.</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Moved %1 forward to the server&apos;s latest commit.</source>
        <translation>%1 avançou até o commit mais recente do servidor.</translation>
    </message>
    <message>
        <location line="+27"/>
        <location filename="../src/git_engine_undo.cpp" line="+295"/>
        <source>Switch to a branch first.</source>
        <translation>Mude para uma branch primeiro.</translation>
    </message>
    <message>
        <location line="+5"/>
        <location filename="../src/git_engine_undo.cpp" line="+9"/>
        <source>Select the commits to change.</source>
        <translation>Selecione os commits a alterar.</translation>
    </message>
    <message>
        <location line="+34"/>
        <location filename="../src/git_engine_undo.cpp" line="+23"/>
        <source>Select a continuous run of commits that ends with the newest one.</source>
        <translation>Selecione uma sequência contínua de commits que termine no mais recente.</translation>
    </message>
    <message>
        <location line="+14"/>
        <location filename="../src/git_engine_undo.cpp" line="+14"/>
        <source>These commits include a merge. Rewriting merges isn&apos;t supported; pick newer commits.</source>
        <translation>Estes commits incluem uma mesclagem. Reescrever mesclagens não é suportado; escolha commits mais novos.</translation>
    </message>
    <message>
        <location line="+28"/>
        <location filename="../src/git_engine_undo.cpp" line="+62"/>
        <source>A squashed commit needs a kept commit before it to join.</source>
        <translation>Um commit combinado (squash) precisa de um commit mantido antes dele para se juntar.</translation>
    </message>
    <message>
        <location line="+9"/>
        <location filename="../src/git_engine_undo.cpp" line="+12"/>
        <source>Write the new message for %1.</source>
        <translation>Escreva a nova mensagem de %1.</translation>
    </message>
    <message>
        <location line="+8"/>
        <location filename="../src/git_engine_undo.cpp" line="+10"/>
        <source>The very first commit can&apos;t be split.</source>
        <translation>O primeiro commit de todos não pode ser dividido.</translation>
    </message>
    <message>
        <location line="+20"/>
        <location filename="../src/git_engine_undo.cpp" line="+20"/>
        <source>At least one commit must stay.</source>
        <translation>Pelo menos um commit precisa ficar.</translation>
    </message>
    <message numerus="yes">
        <location line="+21"/>
        <source>%n commit(s) after the rewrite.</source>
        <translation>
            <numerusform>%n commit depois da reescrita.</numerusform>
            <numerusform>%n commits depois da reescrita.</numerusform>
        </translation>
    </message>
    <message>
        <location filename="../src/git_engine_undo.cpp" line="-1447"/>
        <source>The previous branch had no commits yet, so Notepatra can&apos;t switch back to it.</source>
        <translation>A branch anterior ainda não tinha commits, então o Notepatra não pode voltar para ela.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Switching back</source>
        <translation>Voltando</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Already back at %1.</source>
        <translation>Já está de volta em %1.</translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+250"/>
        <source>Switch back to %1 first, then Undo.</source>
        <translation>Volte para %1 primeiro e depois use Desfazer.</translation>
    </message>
    <message>
        <location line="-245"/>
        <source>The branch has moved since (newer commits). Undo the newer actions first.</source>
        <translation>A branch mudou desde então (há commits mais novos). Desfaça as ações mais novas primeiro.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>These commits are already on the server, so they can&apos;t be taken back quietly. Use Revert instead.</source>
        <translation>Estes commits já estão no servidor, então não podem ser desfeitos em silêncio. Use Reverter.</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Moving back</source>
        <translation>Voltando</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Moved back, but couldn&apos;t put your staged changes back: %1</source>
        <translation>Voltou, mas não foi possível restaurar suas alterações do stage: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Moved %1 back to %2. Uncommitted work was kept.</source>
        <translation>%1 voltou para %2. O trabalho sem commit foi mantido.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Restoring settings</source>
        <translation>Restaurando as configurações</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Put the previous settings back.</source>
        <translation>Restaurar as configurações anteriores.</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Putting the staged changes back</source>
        <translation>Restaurando as alterações do stage</translation>
    </message>
    <message>
        <location line="+45"/>
        <source>History is back, but some of your changes couldn&apos;t be put back from the safety copy (%1): %2</source>
        <translation>O histórico voltou, mas algumas das suas alterações não puderam ser restauradas da cópia de segurança (%1): %2</translation>
    </message>
    <message numerus="yes">
        <location line="+14"/>
        <source>%n file(s) have conflicts. Fix them, mark them resolved, then Continue. Or Abort / Undo to go back.</source>
        <translation>
            <numerusform>%n arquivo tem conflitos. Corrija-o, marque-o como resolvido e clique em Continuar. Ou Abortar / Desfazer para voltar.</numerusform>
            <numerusform>%n arquivos têm conflitos. Corrija-os, marque-os como resolvidos e clique em Continuar. Ou Abortar / Desfazer para voltar.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Stopped at %1 so you can split it: its changes are now unstaged. Stage and commit them in parts, then Continue.</source>
        <translation>Parado em %1 para você dividi-lo: as alterações dele agora estão fora do stage. Adicione-as ao stage e faça commit em partes, depois clique em Continuar.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>The rewrite is paused. Continue when ready, or Abort.</source>
        <translation>A reescrita está pausada. Continue quando estiver pronto ou Aborte.</translation>
    </message>
    <message>
        <location line="+36"/>
        <source>Choose how to undo this: %1.</source>
        <translation>Escolha como desfazer isto: %1.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>%1: %2 Confirm to go ahead.</source>
        <translation>%1: %2 Confirme para prosseguir.</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>An undo can&apos;t be undone from here; do the action again if you need it.</source>
        <translation>Um desfazer não pode ser desfeito aqui; repita a ação se precisar dela.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>The branch has moved since this commit. Undo the newer actions first.</source>
        <translation>A branch mudou desde este commit. Desfaça as ações mais novas primeiro.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>This commit is already on the server, so it can&apos;t be taken back quietly. Use Revert to undo it with a new commit.</source>
        <translation>Este commit já está no servidor, então não pode ser desfeito em silêncio. Use Reverter para desfazê-lo com um novo commit.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Undo commit</source>
        <translation>Desfazer commit</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Took the commit back. Its changes are staged, so nothing is lost.</source>
        <translation>O commit foi desfeito. As alterações dele estão no stage, então nada se perde.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Putting the staging back</source>
        <translation>Restaurando o stage</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+43"/>
        <source>Your files, staging and branch are back as they were before the restore.</source>
        <translation>Seus arquivos, o stage e a branch voltaram ao estado de antes da restauração.</translation>
    </message>
    <message>
        <location line="-36"/>
        <source>Another %1 is in progress now, not the one this entry started. Finish or abort it first.</source>
        <translation>Outro %1 está em andamento agora, não o que esta entrada iniciou. Conclua-o ou aborte-o primeiro.</translation>
    </message>
    <message>
        <location line="+9"/>
        <location line="+921"/>
        <location line="+17"/>
        <source>Abort</source>
        <translation>Abortar</translation>
    </message>
    <message>
        <location line="-915"/>
        <source>Going back before the saved version</source>
        <translation>Voltando para antes da versão salva</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Another rebase is in progress now, not this rewrite. Finish or abort it first.</source>
        <translation>Outro rebase está em andamento agora, não esta reescrita. Conclua-o ou aborte-o primeiro.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Abort the rewrite</source>
        <translation>Abortar a reescrita</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Stopped the rewrite; history is as before.</source>
        <translation>A reescrita foi interrompida; o histórico está como antes.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>History is back as it was before the rewrite (%1).</source>
        <translation>O histórico voltou ao estado de antes da reescrita (%1).</translation>
    </message>
    <message>
        <location line="+12"/>
        <location line="+44"/>
        <source>Switched back, but couldn&apos;t restore your changes: %1</source>
        <translation>Voltou, mas não foi possível restaurar suas alterações: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Switched back.</source>
        <translation>Voltou.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Branch %1 has new commits since; delete it yourself if you mean to.</source>
        <translation>A branch %1 tem commits novos desde então; exclua-a você mesmo se for essa a intenção.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Branch %1 is already gone.</source>
        <translation>A branch %1 já não existe.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Deleted branch %1 again.</source>
        <translation>Branch %1 excluída de novo.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Renaming back</source>
        <translation>Renomeando de volta</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Branch is called %1 again.</source>
        <translation>A branch se chama %1 de novo.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>A branch named %1 exists again, so it wasn&apos;t replaced.</source>
        <translation>Já existe de novo uma branch chamada %1, então ela não foi substituída.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Branch %1 is back at %2.</source>
        <translation>A branch %1 voltou para %2.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Couldn&apos;t restore the staging area: %1</source>
        <translation>Não foi possível restaurar a área de stage: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The staging area is back as it was.</source>
        <translation>A área de stage voltou ao que era.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>The branch has moved since. Switch back to the commit you were on (%1) first.</source>
        <translation>A branch mudou desde então. Volte primeiro para o commit em que você estava (%1).</translation>
    </message>
    <message>
        <location line="+23"/>
        <location line="+158"/>
        <source>Couldn&apos;t restore the files: %1</source>
        <translation>Não foi possível restaurar os arquivos: %1</translation>
    </message>
    <message>
        <location line="-155"/>
        <source>Brought the discarded changes back.</source>
        <translation>As alterações descartadas voltaram.</translation>
    </message>
    <message>
        <location line="+14"/>
        <location line="+120"/>
        <source>The branch has moved since. Undo the newer actions first.</source>
        <translation>A branch mudou desde então. Desfaça as ações mais novas primeiro.</translation>
    </message>
    <message>
        <location line="-96"/>
        <source>Undo reset</source>
        <translation>Desfazer redefinição</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Moved back, but couldn&apos;t restore your changes: %1</source>
        <translation>Voltou, mas não foi possível restaurar suas alterações: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The branch is back at %1.</source>
        <translation>A branch voltou para %1.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>That stash is gone, so there is nothing to bring back.</source>
        <translation>Esse stash não existe mais, então não há nada para trazer de volta.</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Bringing the stash back</source>
        <translation>Trazendo o stash de volta</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Your files were left as they were; the stash is still there.</source>
        <translation>Seus arquivos ficaram como estavam; o stash continua lá.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Your files could not be put back (%1); the safety copy has them.</source>
        <translation>Não foi possível restaurar seus arquivos (%1); a cópia de segurança os tem.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Your stashed changes are back in your files, but not staged: what was staged no longer fits. A copy of the stash is kept (%1).</source>
        <translation>As alterações do stash voltaram para seus arquivos, mas fora do stage: o que estava no stage não se encaixa mais. Uma cópia do stash é mantida (%1).</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Your stashed changes are back in your files.</source>
        <translation>As alterações do stash voltaram para seus arquivos.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The stash had been removed from the list outside Notepatra; it was brought back from the copy Notepatra keeps.</source>
        <translation>O stash tinha sido removido da lista fora do Notepatra; ele foi recuperado da cópia que o Notepatra mantém.</translation>
    </message>
    <message>
        <location line="+15"/>
        <location line="+27"/>
        <source>Putting the stash back</source>
        <translation>Colocando o stash de volta</translation>
    </message>
    <message>
        <location line="-6"/>
        <source>The changes are back in the stash and your files are as before.</source>
        <translation>As alterações voltaram para o stash e seus arquivos estão como antes.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>The stash is back (at the top of the list).</source>
        <translation>O stash voltou (no topo da lista).</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The merge (or rebase, cherry-pick, revert) is finished, so the conflict can&apos;t come back.</source>
        <translation>A mesclagem (ou rebase, cherry-pick, reversão) foi concluída, então o conflito não pode voltar.</translation>
    </message>
    <message>
        <location line="+49"/>
        <source>Putting the conflict back</source>
        <translation>Restaurando o conflito</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Marked as conflicted again; the files are as you left them.</source>
        <translation>Marcado como em conflito de novo; os arquivos estão como você os deixou.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The conflict is back, with the file as it was before.</source>
        <translation>O conflito voltou, com o arquivo como estava antes.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Tag %1 has changed since; it was left alone.</source>
        <translation>A tag %1 mudou desde então; ela não foi alterada.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Deleted tag %1 again.</source>
        <translation>Tag %1 excluída de novo.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>A tag named %1 exists again, so it wasn&apos;t replaced.</source>
        <translation>Já existe de novo uma tag chamada %1, então ela não foi substituída.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Tag %1 is back.</source>
        <translation>A tag %1 voltou.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Deleting the tag from the server</source>
        <translation>Excluindo a tag do servidor</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Deleted tag %1 from %2.</source>
        <translation>Tag %1 excluída de %2.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Server %1 is removed again.</source>
        <translation>O servidor %1 foi removido de novo.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>A server named %1 exists again, so it was left alone.</source>
        <translation>Já existe de novo um servidor chamado %1, então ele não foi alterado.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Adding server %1 back</source>
        <translation>Adicionando o servidor %1 de volta</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Server %1 is back with its settings.</source>
        <translation>O servidor %1 voltou com as configurações dele.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Renaming the server back</source>
        <translation>Renomeando o servidor de volta</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Server is called %1 again.</source>
        <translation>O servidor se chama %1 de novo.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Restoring the address</source>
        <translation>Restaurando o endereço</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>%1 points to %2 again.</source>
        <translation>%1 aponta para %2 de novo.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Uploading the branch again</source>
        <translation>Enviando a branch de novo</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Branch %1 is back on %2.</source>
        <translation>A branch %1 voltou para %2.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Moving the server back</source>
        <translation>Voltando o servidor</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Deleted %1 from %2.</source>
        <translation>%1 excluído de %2.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>%1 on %2 is back at %3. Your local branch still has the commits; Reset it too if you want them gone here.</source>
        <translation>%1 em %2 voltou para %3. Sua branch local ainda tem os commits; redefina-a também se quiser que eles sumam aqui.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Switch to %1 first, then Undo.</source>
        <translation>Mude para %1 primeiro e depois use Desfazer.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>The upload contains a merge, which can&apos;t be reverted in one step. Revert the merge commit from History instead.</source>
        <translation>O envio contém uma mesclagem, que não pode ser revertida em uma etapa. Reverta o commit de mesclagem pelo Histórico.</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>You have unsaved changes in files the upload changed (%1). Commit (Save version), stash or discard them first, then Undo.</source>
        <translation>Você tem alterações não salvas em arquivos que o envio alterou (%1). Faça commit (Salvar versão), guarde-as no stash ou descarte-as primeiro e depois use Desfazer.</translation>
    </message>
    <message>
        <location line="+35"/>
        <source>The revert commits are made locally; push again when ready.</source>
        <translation>Os commits de reversão são feitos localmente; faça push de novo quando estiver pronto.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Made commits that undo the upload and pushed them. History is kept.</source>
        <translation>Foram criados commits que desfazem o envio, e eles foram enviados. O histórico é mantido.</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>%1 has moved again since; undo the newer actions first.</source>
        <translation>%1 mudou de novo desde então; desfaça as ações mais novas primeiro.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>%1 has commits that are already on the server. Use Revert instead.</source>
        <translation>%1 tem commits que já estão no servidor. Use Reverter.</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Restoring %1</source>
        <translation>Restaurando %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Branches and tags are back as they were before the command.</source>
        <translation>Branches e tags voltaram ao estado de antes do comando.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Unknown undo kind %1.</source>
        <translation>Tipo de desfazer desconhecido: %1.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Undo: %1</source>
        <translation>Desfazer: %1</translation>
    </message>
    <message numerus="yes">
        <location line="+48"/>
        <source>%n file(s) you had deleted are back and were kept, as they have changed since or couldn&apos;t be removed: %1</source>
        <translation>
            <numerusform>%n arquivo que você tinha excluído voltou e foi mantido, pois mudou desde então ou não pôde ser removido: %1</numerusform>
            <numerusform>%n arquivos que você tinha excluído voltaram e foram mantidos, pois mudaram desde então ou não puderam ser removidos: %1</numerusform>
        </translation>
    </message>
    <message>
        <location line="+18"/>
        <location line="+65"/>
        <source>Continue</source>
        <translation>Continuar</translation>
    </message>
    <message>
        <location line="-60"/>
        <location line="+129"/>
        <source>Nothing is in progress.</source>
        <translation>Nada está em andamento.</translation>
    </message>
    <message numerus="yes">
        <location line="-102"/>
        <source>%n file(s) still have conflicts. Resolve them first.</source>
        <translation>
            <numerusform>%n arquivo ainda tem conflitos. Resolva-o primeiro.</numerusform>
            <numerusform>%n arquivos ainda têm conflitos. Resolva-os primeiro.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+51"/>
        <source>Abort and go back to how things were.</source>
        <translation>Abortar e voltar ao estado anterior.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Finished. %1 is at %2.</source>
        <translation>Concluído. %1 está em %2.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>This was started outside Notepatra, so the starting point isn&apos;t known.</source>
        <translation>Isto foi iniciado fora do Notepatra, então o ponto de partida não é conhecido.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Go back to %1, before it all started.</source>
        <translation>Voltar para %1, antes de tudo começar.</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>Stopped and went back to how things were before.</source>
        <translation>Interrompido; tudo voltou ao estado anterior.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>An abort can&apos;t be undone, but a safety copy of your files was saved (%1).</source>
        <translation>Um aborto não pode ser desfeito, mas uma cópia de segurança dos seus arquivos foi salva (%1).</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>nothing to save</source>
        <translation>nada para salvar</translation>
    </message>
    <message numerus="yes">
        <location line="+10"/>
        <source>Rewrite history (%n commit(s))</source>
        <translation>
            <numerusform>Reescrever o histórico (%n commit)</numerusform>
            <numerusform>Reescrever o histórico (%n commits)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+58"/>
        <source>%n of these commits are already on the server. Rewriting them changes history that others may have. Use Revert instead, or confirm to rewrite (you&apos;ll need to push with force-with-lease afterwards).</source>
        <translation>
            <numerusform>%n destes commits já está no servidor. Reescrevê-lo altera um histórico que outras pessoas podem ter. Use Reverter ou confirme para reescrever (depois será preciso fazer push com force-with-lease).</numerusform>
            <numerusform>%n destes commits já estão no servidor. Reescrevê-los altera um histórico que outras pessoas podem ter. Use Reverter ou confirme para reescrever (depois será preciso fazer push com force-with-lease).</numerusform>
        </translation>
    </message>
    <message>
        <location line="+88"/>
        <location line="+15"/>
        <source>Couldn&apos;t prepare the rewrite: %1</source>
        <translation>Não foi possível preparar a reescrita: %1</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>Put history back as it was before the rewrite (%1).</source>
        <translation>Devolver o histórico ao estado de antes da reescrita (%1).</translation>
    </message>
    <message>
        <location line="+15"/>
        <location line="+33"/>
        <location line="+21"/>
        <source>Rewrite</source>
        <translation>Reescrever</translation>
    </message>
    <message>
        <location line="-52"/>
        <location line="+56"/>
        <source>The rewrite didn&apos;t start; nothing changed.</source>
        <translation>A reescrita não começou; nada mudou.</translation>
    </message>
    <message>
        <location line="-42"/>
        <source>Your uncommitted changes are safe in the newest stash entry; apply it to get them back.</source>
        <translation>Suas alterações sem commit estão seguras na entrada mais recente do stash; aplique-a para recuperá-las.</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>The rewrite couldn&apos;t go through, so everything is back as it was.</source>
        <translation>A reescrita não pôde ser concluída, então tudo voltou ao que era.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The rewrite was taken back; nothing changed.</source>
        <translation>A reescrita foi desfeita; nada mudou.</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Rewrote the history of %1. These commits were on the server, so push with force-with-lease to update it. Undo restores the old history.</source>
        <translation>O histórico de %1 foi reescrito. Estes commits estavam no servidor, então faça push com force-with-lease para atualizá-lo. Desfazer restaura o histórico antigo.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Rewrote the history of %1. Undo restores the old history.</source>
        <translation>O histórico de %1 foi reescrito. Desfazer restaura o histórico antigo.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Rewrote history, but your uncommitted changes conflicted when put back. They are safe in the stash.</source>
        <translation>O histórico foi reescrito, mas suas alterações sem commit entraram em conflito ao serem restauradas. Elas estão seguras no stash.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Switched from %1 to %2.</source>
        <translation>Mudou de %1 para %2.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Created tag %1.</source>
        <translation>Tag %1 criada.</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Created branch %1.</source>
        <translation>Branch %1 criada.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Deleted tag %1.</source>
        <translation>Tag %1 excluída.</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Deleted branch %1.</source>
        <translation>Branch %1 excluída.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Moved %1 from %2 to %3.</source>
        <translation>%1 movido de %2 para %3.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Ran in terminal: %1</source>
        <translation>Executado no terminal: %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Interrupted: %1</source>
        <translation>Interrompido: %1</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Notepatra couldn&apos;t see the repository before and after.</source>
        <translation>O Notepatra não conseguiu ver o repositório antes e depois.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>This command didn&apos;t move any branch or tag, so there is nothing Notepatra can undo for it. File changes are in Changes.</source>
        <translation>Este comando não moveu nenhuma branch nem tag, então não há nada que o Notepatra possa desfazer. As alterações de arquivos estão em Alterações.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Put branches and tags back as they were before the command.</source>
        <translation>Devolver branches e tags ao estado de antes do comando.</translation>
    </message>
</context>
<context>
    <name>GitHistoryModel</name>
    <message>
        <location filename="../src/git_history_model.cpp" line="+290"/>
        <source>Message</source>
        <translation>Mensagem</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Author</source>
        <translation>Autor</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Date</source>
        <translation>Data</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Commit</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Commit</translation>
    </message>
</context>
<context>
    <name>GitHost</name>
    <message>
        <location filename="../src/git_host.cpp" line="+111"/>
        <source>This computer</source>
        <translation>Este computador</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Git server</source>
        <translation>Servidor Git</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>a folder on this computer</source>
        <translation>uma pasta neste computador</translation>
    </message>
</context>
<context>
    <name>GitHttpAuthDialog</name>
    <message>
        <location filename="../src/gittool_dialogs.cpp" line="+577"/>
        <source>Sign in to %1</source>
        <translation>Entrar no %1</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Git server</source>
        <translation>Servidor Git</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Enter your user name and personal access token (or password) for %1.</source>
        <translation>Informe seu nome de usuário e token de acesso pessoal (ou senha) para %1.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Enter your user name and personal access token (or password) for %1 (%2).</source>
        <translation>Informe seu nome de usuário e token de acesso pessoal (ou senha) para %1 (%2).</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>User name</source>
        <translation>Nome de usuário</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>optional (%1)</source>
        <translation>opcional (%1)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>User name:</source>
        <translation>Nome de usuário:</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Access token or password</source>
        <translation>Token de acesso ou senha</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Personal access token or password</source>
        <translation>Token de acesso pessoal ou senha</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show</source>
        <translation>Mostrar</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show the token as you type it.</source>
        <translation>Mostrar o token enquanto você digita.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Access token:</source>
        <translation>Token de acesso:</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Open %1&apos;s Access Tokens page</source>
        <translation>Abrir a página de tokens de acesso do %1</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Remember it until I quit Notepatra (kept in memory only, never saved)</source>
        <translation>Lembrar até eu fechar o Notepatra (apenas na memória, nunca salvo)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Fetch, Pull and Push won&apos;t ask again until you quit. Quitting forgets it.</source>
        <translation>Fetch, Pull e Push não perguntarão novamente até você sair. Sair apaga da memória.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Save in this computer&apos;s keychain (git credential manager)</source>
        <translation>Salvar no chaveiro deste computador (gerenciador de credenciais git)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Hands the token to your system&apos;s git credential manager after sign-in succeeds. Notepatra never writes tokens to disk itself.</source>
        <translation>Entrega o token ao gerenciador de credenciais git do sistema após o login. O Notepatra nunca grava tokens em disco.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Don&apos;t sign in: this connection fails.</source>
        <translation>Não entrar: esta conexão falha.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sign in</source>
        <translation>Entrar</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Hand this user name and token to git for this connection.</source>
        <translation>Entregar este nome de usuário e token ao git para esta conexão.</translation>
    </message>
    <message>
        <location line="+33"/>
        <source>Paste your personal access token (or type your password).</source>
        <translation>Cole seu token de acesso pessoal (ou digite sua senha).</translation>
    </message>
</context>
<context>
    <name>GitMergeDialog</name>
    <message>
        <location line="+474"/>
        <source>Couldn&apos;t see what %1 brings in: %2</source>
        <translation>Não foi possível ver o que %1 traz: %2</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Nothing to bring in: %1 already has everything in %2.</source>
        <translation>Nada a trazer: %1 já tem tudo o que há em %2.</translation>
    </message>
    <message numerus="yes">
        <location line="+9"/>
        <source>This brings in more than %n commit(s), the newest first:</source>
        <translation>
            <numerusform>Isto traz mais de %n commit, os mais recentes primeiro:</numerusform>
            <numerusform>Isto traz mais de %n commits, os mais recentes primeiro:</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>This brings in %n commit(s):</source>
        <translation>
            <numerusform>Isto traz %n commit:</numerusform>
            <numerusform>Isto traz %n commits:</numerusform>
        </translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Merge a branch</source>
        <translation>Mesclar uma branch</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Bring changes into &lt;b&gt;%1&lt;/b&gt; from:</source>
        <translation>Trazer alterações para &lt;b&gt;%1&lt;/b&gt; de:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Branch to merge</source>
        <translation>Branch a mesclar</translation>
    </message>
    <message>
        <location line="+15"/>
        <location line="+5"/>
        <source>Looking at what %1 brings in...</source>
        <translation>Vendo o que %1 traz...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Git joins the two lines of work. If both changed the same lines you choose which to keep, and Undo puts things back.</source>
        <translation>O Git junta as duas linhas de trabalho. Se ambas alteraram as mesmas linhas, você escolhe o que manter, e Desfazer restaura tudo.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Merge</source>
        <translation>Mesclar</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Bring the chosen branch&apos;s commits into yours. Undo in Activity takes the merge back.</source>
        <translation>Trazer os commits da branch escolhida para a sua. Desfazer, em Atividade, cancela a mesclagem.</translation>
    </message>
</context>
<context>
    <name>GitOfficeDiff</name>
    <message numerus="yes">
        <location filename="../src/git_office_diff.cpp" line="+40"/>
        <source>[%n more character(s) not shown]</source>
        <translation>
            <numerusform>[mais %n caractere não mostrado]</numerusform>
            <numerusform>[mais %n caracteres não mostrados]</numerusform>
        </translation>
    </message>
    <message>
        <location line="+84"/>
        <source>Cell</source>
        <translation>Célula</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Before</source>
        <translation>Antes</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>After</source>
        <translation>Depois</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Change</source>
        <translation>Alteração</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>edited</source>
        <translation>editada</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>added</source>
        <translation>adicionada</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>removed</source>
        <translation>removida</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>new sheet</source>
        <translation>nova planilha</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>sheet removed</source>
        <translation>planilha removida</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>no cell changed</source>
        <translation>nenhuma célula alterada</translation>
    </message>
    <message numerus="yes">
        <location line="+0"/>
        <source>%n cell(s) changed</source>
        <translation>
            <numerusform>%n célula alterada</numerusform>
            <numerusform>%n células alteradas</numerusform>
        </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>tab moved, %1</source>
        <translation>aba movida, %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>renamed, %1</source>
        <translation>renomeada, %1</translation>
    </message>
    <message numerus="yes">
        <location line="+24"/>
        <source>%n more changed cell(s) in this sheet are not shown.</source>
        <translation>
            <numerusform>Mais %n célula alterada nesta planilha não é mostrada.</numerusform>
            <numerusform>Mais %n células alteradas nesta planilha não são mostradas.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+8"/>
        <source>%n cell(s) changed in this version.</source>
        <translation>
            <numerusform>%n célula alterada nesta versão.</numerusform>
            <numerusform>%n células alteradas nesta versão.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No cell changed; the sheet tabs were reordered.</source>
        <translation>Nenhuma célula mudou; as abas das planilhas foram reordenadas.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No cell changed.</source>
        <translation>Nenhuma célula mudou.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Compares cell values and formulas. Formatting, comments, charts, merged cells and whether a sheet is hidden are not compared; dates show as the number stored in the file.</source>
        <translation>Compara valores e fórmulas das células. Formatação, comentários, gráficos, células mescladas e se uma planilha está oculta não são comparados; datas aparecem como o número guardado no arquivo.</translation>
    </message>
    <message numerus="yes">
        <location line="+14"/>
        <source>%n more sheet(s) are not shown.</source>
        <translation>
            <numerusform>Mais %n planilha não é mostrada.</numerusform>
            <numerusform>Mais %n planilhas não são mostradas.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Showing %1 of %2 changed cells.</source>
        <translation>Mostrando %1 de %2 células alteradas.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>heading %1</source>
        <translation>título %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>list item</source>
        <translation>item de lista</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>table row</source>
        <translation>linha de tabela</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>body text</source>
        <translation>corpo de texto</translation>
    </message>
    <message>
        <location line="+71"/>
        <source>(was %1)</source>
        <translation>(era %1)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>No paragraph changed.</source>
        <translation>Nenhum parágrafo mudou.</translation>
    </message>
    <message numerus="yes">
        <location line="+0"/>
        <source>%n paragraph(s) changed.</source>
        <translation>
            <numerusform>%n parágrafo alterado.</numerusform>
            <numerusform>%n parágrafos alterados.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Compares the body text: paragraphs, headings, lists, tables and text boxes. Headers, footers, footnotes, endnotes, comments and formatting are not compared.</source>
        <translation>Compara o corpo do texto: parágrafos, títulos, listas, tabelas e caixas de texto. Cabeçalhos, rodapés, notas de rodapé, notas de fim, comentários e formatação não são comparados.</translation>
    </message>
    <message numerus="yes">
        <location line="+47"/>
        <source>... %n unchanged paragraph(s) ...</source>
        <translation>
            <numerusform>... %n parágrafo inalterado ...</numerusform>
            <numerusform>... %n parágrafos inalterados ...</numerusform>
        </translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Showing %1 of %2 changed paragraphs.</source>
        <translation>Mostrando %1 de %2 parágrafos alterados.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>One version is a spreadsheet and the other a text document, so they can&apos;t be compared.</source>
        <translation>Uma versão é uma planilha e a outra é um documento de texto, então não podem ser comparadas.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The file is empty.</source>
        <translation>O arquivo está vazio.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The file is protected with a password, so its contents can&apos;t be compared.</source>
        <translation>O arquivo é protegido por senha, então o conteúdo não pode ser comparado.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>This is an old-style .xls or .doc file. Only .xlsx, .ods, .docx and .odt can be compared.</source>
        <translation>Este é um arquivo .xls ou .doc no formato antigo. Só .xlsx, .ods, .docx e .odt podem ser comparados.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The file isn&apos;t a Word, Excel or OpenDocument file.</source>
        <translation>O arquivo não é do Word, do Excel nem do OpenDocument.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>This kind of Office file can&apos;t be compared yet.</source>
        <translation>Este tipo de arquivo do Office ainda não pode ser comparado.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The file is too large to compare here.</source>
        <translation>O arquivo é grande demais para comparar aqui.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The file is damaged or not a valid Office file.</source>
        <translation>O arquivo está danificado ou não é um arquivo do Office válido.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The file couldn&apos;t be compared.</source>
        <translation>Não foi possível comparar o arquivo.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Old version: %1</source>
        <translation>Versão antiga: %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>New version: %1</source>
        <translation>Versão nova: %1</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>New binary file, %1 bytes.</source>
        <translation>Novo arquivo binário, %1 bytes.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Binary file deleted (it had %1 bytes).</source>
        <translation>Arquivo binário excluído (tinha %1 bytes).</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Binary file changed: %1 bytes before, %2 bytes now.</source>
        <translation>Arquivo binário alterado: %1 bytes antes, %2 bytes agora.</translation>
    </message>
</context>
<context>
    <name>GitPassphraseDialog</name>
    <message>
        <location filename="../src/gittool_dialogs.cpp" line="-805"/>
        <source>Unlock SSH key</source>
        <translation>Desbloquear chave SSH</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Your SSH key is locked with a passphrase. Type it so git can sign in to the server.</source>
        <translation>Sua chave SSH está bloqueada com uma frase secreta. Digite-a para que o git possa entrar no servidor.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Your SSH key is locked with a passphrase. Type it so git can sign in to the server (%1).</source>
        <translation>Sua chave SSH está bloqueada com uma frase secreta. Digite-a para que o git possa entrar no servidor (%1).</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Passphrase:</source>
        <translation>Frase secreta:</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Passphrase</source>
        <translation>Frase secreta</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Show</source>
        <translation>Mostrar</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show the passphrase as you type it.</source>
        <translation>Mostrar a frase secreta enquanto você digita.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Remember it until I quit Notepatra (kept in memory only, never saved)</source>
        <translation>Lembrar até eu sair do Notepatra (guardada só na memória, nunca salva)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Fetch, Pull and Push won&apos;t ask again until you quit. Quitting forgets it.</source>
        <translation>Fetch, Pull e Push não vão pedir de novo até você sair. Ao sair, ela é esquecida.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>This key&apos;s older file format can&apos;t be checked here: if the passphrase is wrong, ssh asks again.</source>
        <translation>O formato de arquivo antigo desta chave não pode ser verificado aqui: se a frase secreta estiver errada, o ssh pede de novo.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Don&apos;t unlock the key: this connection fails.</source>
        <translation>Não desbloquear a chave: esta conexão vai falhar.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Unlock</source>
        <translation>Desbloquear</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Check the passphrase and hand it to ssh for this connection.</source>
        <translation>Verificar a frase secreta e entregá-la ao ssh para esta conexão.</translation>
    </message>
    <message>
        <location line="+35"/>
        <source>Type the key&apos;s passphrase.</source>
        <translation>Digite a frase secreta da chave.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>That passphrase doesn&apos;t unlock this key. Check it (Caps Lock?) and try again.</source>
        <translation>Essa frase secreta não desbloqueia esta chave. Verifique-a (Caps Lock?) e tente de novo.</translation>
    </message>
</context>
<context>
    <name>GitResetDialog</name>
    <message>
        <location line="+1148"/>
        <source>Reset to %1</source>
        <translation>Redefinir para %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Move &lt;b&gt;%1&lt;/b&gt; back to commit %2. Commits after it leave the branch (Undo brings them back).</source>
        <translation>Voltar &lt;b&gt;%1&lt;/b&gt; para o commit %2. Os commits posteriores saem da branch (Desfazer os traz de volta).</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Soft: keep the changes, ready to commit again</source>
        <translation>Soft: manter as alterações, prontas para um novo commit</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Mixed: keep the changes as unsaved edits</source>
        <translation>Mixed: manter as alterações como edições não salvas</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Hard: throw the changes away</source>
        <translation>Hard: descartar as alterações</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Hard reset also throws away every change you have not committed. Those can&apos;t be brought back.</source>
        <translation>O reset Hard também descarta todas as alterações sem commit. Elas não podem ser recuperadas.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reset</source>
        <translation>Redefinir</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Move your branch to this commit as chosen above. A copy of your files is kept, so Undo in Activity brings them back.</source>
        <translation>Mover sua branch para este commit, como escolhido acima. Uma cópia dos seus arquivos é mantida, então Desfazer, em Atividade, os traz de volta.</translation>
    </message>
</context>
<context>
    <name>GitRewriteDialog</name>
    <message>
        <location line="-457"/>
        <location line="+52"/>
        <source>Reword</source>
        <translation>Reformular</translation>
    </message>
    <message>
        <location line="-50"/>
        <location line="+51"/>
        <source>Squash</source>
        <translation>Combinar</translation>
    </message>
    <message>
        <location line="-49"/>
        <location line="+51"/>
        <source>Drop</source>
        <translation>Descartar</translation>
    </message>
    <message>
        <location line="-49"/>
        <location line="+50"/>
        <source>Split</source>
        <translation>Dividir</translation>
    </message>
    <message>
        <location line="-46"/>
        <location line="+41"/>
        <source>Keep</source>
        <translation>Manter</translation>
    </message>
    <message>
        <location line="-33"/>
        <location line="+131"/>
        <location line="+274"/>
        <source>Rewrite history</source>
        <translation>Reescrever o histórico</translation>
    </message>
    <message>
        <location line="-395"/>
        <source>Change the most recent commits on this branch. Nothing happens until you press Rewrite history, and the whole rewrite can be undone from the activity log.</source>
        <translation>Altere os commits mais recentes desta branch. Nada acontece até você clicar em Reescrever o histórico, e a reescrita inteira pode ser desfeita pelo registro de atividades.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Commits (newest first)</source>
        <translation>Commits (mais novos primeiro)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Action</source>
        <translation>Ação</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Commit</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Commit</translation>
    </message>
    <message>
        <location line="+0"/>
        <location line="+274"/>
        <source>Message</source>
        <translation>Mensagem</translation>
    </message>
    <message>
        <location line="-272"/>
        <source>Commits to rewrite</source>
        <translation>Commits a reescrever</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Keep the commit as it is.</source>
        <translation>Manter o commit como está.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Change the commit&apos;s message.</source>
        <translation>Alterar a mensagem do commit.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Join the commit into the older one below it.</source>
        <translation>Juntar o commit ao mais antigo abaixo dele.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remove the commit and its changes.</source>
        <translation>Remover o commit e as alterações dele.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Stop at this commit with its changes unsaved, so you can save them as several commits, then press Continue.</source>
        <translation>Parar neste commit com as alterações não salvas, para você salvá-las como vários commits, e depois clicar em Continuar.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Move up (newer)</source>
        <translation>Mover para cima (mais novo)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Move up</source>
        <translation>Mover para cima</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Move down (older)</source>
        <translation>Mover para baixo (mais antigo)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Move down</source>
        <translation>Mover para baixo</translation>
    </message>
    <message>
        <location line="+19"/>
        <location line="+6"/>
        <source>New message</source>
        <translation>Nova mensagem</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Preview: the new history</source>
        <translation>Prévia: o novo histórico</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Preview of the new history</source>
        <translation>Prévia do novo histórico</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Rewrite anyway. I will force-push, and everyone else must fetch again.</source>
        <translation>Reescrever mesmo assim. Vou fazer push forçado, e todos os outros precisam fazer fetch de novo.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Revert instead (safe)</source>
        <translation>Reverter em vez disso (seguro)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Adds new commits that undo the dropped ones; nothing on the server is rewritten.</source>
        <translation>Adiciona novos commits que desfazem os descartados; nada no servidor é reescrito.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Rewrite the commits as shown above. Undo in Activity puts the old history back.</source>
        <translation>Reescrever os commits como mostrado acima. Desfazer, em Atividade, restaura o histórico antigo.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>These commits are on a server. Tick the box to rewrite anyway, or use Revert.</source>
        <translation>Estes commits estão em um servidor. Marque a caixa para reescrever mesmo assim ou use Reverter.</translation>
    </message>
    <message>
        <location line="+45"/>
        <source>The oldest commit here has nothing older to join. Select one more commit below it in History first.</source>
        <translation>O commit mais antigo aqui não tem um mais antigo com que se juntar. Selecione primeiro mais um commit abaixo dele no Histórico.</translation>
    </message>
    <message>
        <location line="+112"/>
        <source>Message of the joined commit</source>
        <translation>Mensagem do commit combinado</translation>
    </message>
    <message>
        <location line="+57"/>
        <source>%1  (split into several commits)</source>
        <translation>%1  (dividido em vários commits)</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>... older history stays as it is</source>
        <translation>... o histórico mais antigo fica como está</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Some of these commits are already on a server. Rewriting them means a force push, and anyone who has them must fetch again.</source>
        <translation>Alguns destes commits já estão em um servidor. Reescrevê-los exige um push forçado, e quem os tem precisa fazer fetch de novo.</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Rewriting...</source>
        <translation>Reescrevendo...</translation>
    </message>
</context>
<context>
    <name>GitSsh</name>
    <message>
        <location filename="../src/git_ssh.cpp" line="+737"/>
        <source>There is no server key to trust.</source>
        <translation>Não há chave do servidor em que confiar.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Couldn&apos;t create the folder %1.</source>
        <translation>Não foi possível criar a pasta %1.</translation>
    </message>
    <message>
        <location line="+17"/>
        <location line="+3"/>
        <source>Couldn&apos;t write %1: %2</source>
        <translation>Não foi possível gravar %1: %2</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>That isn&apos;t an SSH address.</source>
        <translation>Esse não é um endereço SSH.</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>ssh-keyscan wasn&apos;t found, so the server&apos;s key couldn&apos;t be read.</source>
        <translation>O ssh-keyscan não foi encontrado, então não foi possível ler a chave do servidor.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>The server didn&apos;t answer with an SSH key. Check the address and your connection.</source>
        <translation>O servidor não respondeu com uma chave SSH. Verifique o endereço e sua conexão.</translation>
    </message>
</context>
<context>
    <name>GitSshKeyDialog</name>
    <message>
        <location filename="../src/gittool_dialogs.cpp" line="-953"/>
        <source>SSH key for this repository</source>
        <translation>Chave SSH deste repositório</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Fetch, Pull and Push over SSH sign in with this key, here and in your terminal (git&apos;s core.sshCommand). You can undo the change in History.</source>
        <translation>Fetch, Pull e Push via SSH fazem login com esta chave, aqui e no seu terminal (core.sshCommand do git). Você pode desfazer a alteração no Histórico.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close without changing anything.</source>
        <translation>Fechar sem alterar nada.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Use this key</source>
        <translation>Usar esta chave</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Save the choice in this repository&apos;s git settings.</source>
        <translation>Salvar a escolha nas configurações do git deste repositório.</translation>
    </message>
</context>
<context>
    <name>GitSshKeyPicker</name>
    <message>
        <location line="-493"/>
        <source>SSH key:</source>
        <translation>Chave SSH:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>SSH key</source>
        <translation>Chave SSH</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The private key git signs in with. The list shows every key in %1; Browse picks one from anywhere else.</source>
        <translation>A chave privada com que o git faz login. A lista mostra todas as chaves em %1; Procurar escolhe uma de qualquer outro lugar.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Browse...</source>
        <translation>Procurar...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Choose a private key file from anywhere on this computer.</source>
        <translation>Escolher um arquivo de chave privada de qualquer lugar deste computador.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Make it private</source>
        <translation>Tornar privada</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Lets only you read the key file (chmod 600). ssh refuses a key that other people on this computer can read.</source>
        <translation>Faz com que só você possa ler o arquivo da chave (chmod 600). O ssh recusa uma chave que outras pessoas neste computador podem ler.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>This folder doesn&apos;t keep file permissions (a USB stick or a shared drive?). Copy the key into %1 or another folder of yours, then choose it there.</source>
        <translation>Esta pasta não mantém permissões de arquivo (um pen drive ou uma unidade compartilhada?). Copie a chave para %1 ou outra pasta sua e escolha-a lá.</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Let ssh choose (ssh-agent, ~/.ssh/config, the usual key files)</source>
        <translation>Deixar o ssh escolher (ssh-agent, ~/.ssh/config, os arquivos de chave habituais)</translation>
    </message>
    <message>
        <location line="+8"/>
        <location line="+12"/>
        <source>passphrase</source>
        <translation>frase secreta</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Choose your SSH private key</source>
        <translation>Escolha sua chave privada SSH</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>%1 is the public half. Choose the private key file next to it (the same name without .pub).</source>
        <translation>%1 é a metade pública. Escolha o arquivo de chave privada ao lado dele (o mesmo nome sem .pub).</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>%1 isn&apos;t an SSH private key.</source>
        <translation>%1 não é uma chave privada SSH.</translation>
    </message>
    <message>
        <location line="+43"/>
        <source>No usual key file (id_ed25519, id_rsa...) in %1. Choose your key above, or create one with Key Gen.</source>
        <translation>Nenhum arquivo de chave habitual (id_ed25519, id_rsa...) em %1. Escolha sua chave acima ou crie uma com o Key Gen.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>ssh tries the keys in ssh-agent, then %1.</source>
        <translation>O ssh tenta as chaves do ssh-agent e depois %1.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Locked with a passphrase: Notepatra asks for it when it connects.</source>
        <translation>Bloqueada com uma frase secreta: o Notepatra vai pedi-la ao se conectar.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No passphrase.</source>
        <translation>Sem frase secreta.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Other people on this computer can read this key file, so ssh won&apos;t use it. Make it private first.</source>
        <translation>Outras pessoas neste computador podem ler este arquivo de chave, então o ssh não vai usá-lo. Clique em Tornar privada primeiro.</translation>
    </message>
</context>
<context>
    <name>GitTagDialog</name>
    <message>
        <location line="+1339"/>
        <source>Tag %1</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Tag %1</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Name:</source>
        <translation>Nome:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>optional note</source>
        <translation>nota opcional</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Note:</source>
        <translation>Nota:</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>A tag is a name for this exact version, such as a release number. Push the tag to share it.</source>
        <translation>Uma tag é um nome para esta versão exata, como um número de versão. Faça push da tag para compartilhá-la.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Create tag</source>
        <translation>Criar tag</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Name this commit. Push the tag to share it.</source>
        <translation>Dar um nome a este commit. Faça push da tag para compartilhá-la.</translation>
    </message>
</context>
<context>
    <name>GitTextDialog</name>
    <message>
        <location line="-1565"/>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>OK</source>
        <translation>OK</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Use what you typed above.</source>
        <translation>Usar o que você digitou acima.</translation>
    </message>
</context>
<context>
    <name>GitToolWidget</name>
    <message>
        <location filename="../src/gittool.cpp" line="+343"/>
        <source>just now</source>
        <translation>agora mesmo</translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n minute(s) ago</source>
        <translation>
            <numerusform>há %n minuto</numerusform>
            <numerusform>há %n minutos</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n hour(s) ago</source>
        <translation>
            <numerusform>há %n hora</numerusform>
            <numerusform>há %n horas</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n day(s) ago</source>
        <translation>
            <numerusform>há %n dia</numerusform>
            <numerusform>há %n dias</numerusform>
        </translation>
    </message>
    <message>
        <location line="+7"/>
        <source>terminal</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>terminal</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>MCP</source>
        <translation>MCP</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>button</source>
        <translation>botão</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Conflict</source>
        <translation>Conflito</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>New</source>
        <translation>Novo</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Added</source>
        <translation>Adicionado</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Deleted</source>
        <translation>Excluído</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Renamed</source>
        <translation>Renomeado</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copied</source>
        <translation>Copiado</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Type changed</source>
        <translation>Tipo alterado</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Changed</source>
        <translation>Alterado</translation>
    </message>
    <message>
        <location line="+105"/>
        <source>%1 by %2 · %3</source>
        <translation>%1 por %2 · %3</translation>
    </message>
    <message>
        <location line="+61"/>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Stop the git command that is running now.</source>
        <translation>Parar o comando git em execução agora.</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Hide this message</source>
        <translation>Ocultar esta mensagem</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Hide message</source>
        <translation>Ocultar mensagem</translation>
    </message>
    <message>
        <location line="+94"/>
        <source>Open another folder or repository</source>
        <translation>Abrir outra pasta ou repositório</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open another folder</source>
        <translation>Abrir outra pasta</translation>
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
        <translation>A branch em que você está. ↑ commits ainda não enviados, ↓ commits do servidor que você ainda não tem.</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+3779"/>
        <source>Fetch</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Fetch</translation>
    </message>
    <message>
        <location line="-3778"/>
        <source>Check the server for new commits without changing your files (git fetch).</source>
        <translation>Ver se há commits novos no servidor sem alterar seus arquivos (git fetch).</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Pull (Get latest)</source>
        <translation>Pull (Receber)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+2072"/>
        <source>Download the server&apos;s new commits and merge them into this branch (git pull).</source>
        <translation>Baixar os commits novos do servidor e mesclá-los nesta branch (git pull).</translation>
    </message>
    <message>
        <location line="-2069"/>
        <location line="+205"/>
        <location line="+1855"/>
        <source>Push (Upload)</source>
        <translation>Push (Enviar)</translation>
    </message>
    <message>
        <location line="-2059"/>
        <location line="+2062"/>
        <source>Upload your saved versions (commits) to the server (git push).</source>
        <translation>Enviar suas versões salvas (commits) para o servidor (git push).</translation>
    </message>
    <message>
        <location line="-2060"/>
        <source>Merge...</source>
        <translation>Mesclar...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Bring another branch&apos;s changes into this one (git merge).</source>
        <translation>Trazer as alterações de outra branch para esta (git merge).</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Clone...</source>
        <translation>Clonar...</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+1172"/>
        <source>Copy a repository from a server onto this computer (git clone).</source>
        <translation>Copiar um repositório de um servidor para este computador (git clone).</translation>
    </message>
    <message>
        <location line="-1167"/>
        <source>Simple</source>
        <translation>Simples</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Simple: save versions and bring old ones back.</source>
        <translation>Simples: salve versões e recupere as antigas.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Full</source>
        <translation>Completo</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Full: branches, history, remotes, tags and more.</source>
        <translation>Completo: branches, histórico, remotos, tags e mais.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Guide</source>
        <translation>Guia</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Step by step: your name, a host, the first commit and the first push.</source>
        <translation>Passo a passo: seu nome, um host, o primeiro commit e o primeiro push.</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+280"/>
        <source>Terminal</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Terminal</translation>
    </message>
    <message>
        <location line="-279"/>
        <source>Show or hide your own terminal, open in this repository.</source>
        <translation>Mostrar ou ocultar seu próprio terminal, aberto neste repositório.</translation>
    </message>
    <message>
        <location line="+10"/>
        <location line="+616"/>
        <source>More</source>
        <translation>Mais</translation>
    </message>
    <message>
        <location line="-615"/>
        <location line="+616"/>
        <source>The buttons that do not fit in this window</source>
        <translation>Os botões que não cabem nesta janela</translation>
    </message>
    <message>
        <location line="-610"/>
        <source>Read the repository again</source>
        <translation>Ler o repositório de novo</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Refresh</source>
        <translation>Atualizar</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Open a folder</source>
        <translation>Abrir uma pasta</translation>
    </message>
    <message>
        <location line="+45"/>
        <source>Tell git who you are</source>
        <translation>Diga ao git quem você é</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Your name and email go on every commit you make.</source>
        <translation>Seu nome e e-mail vão em cada commit que você faz.</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+1"/>
        <source>Your name</source>
        <translation>Seu nome</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>you@example.com</source>
        <translation>voce@example.com</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Your email</source>
        <translation>Seu e-mail</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save</source>
        <translation>Salvar</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Saves your name and email for all your repositories (git config --global).</source>
        <translation>Salva seu nome e e-mail para todos os seus repositórios (git config --global).</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Connect a host</source>
        <translation>Conectar um host</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Make an empty repository on your host, then paste its address.</source>
        <translation>Crie um repositório vazio no seu host e cole o endereço dele.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Host</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Host</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Create repository</source>
        <translation>Criar repositório</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Opens the host&apos;s &quot;new repository&quot; page in your browser.</source>
        <translation>Abre no navegador a página &quot;novo repositório&quot; do host.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+263"/>
        <source>Connect...</source>
        <translation>Conectar...</translation>
    </message>
    <message>
        <location line="-263"/>
        <source>Paste the new repository&apos;s address.</source>
        <translation>Cole o endereço do novo repositório.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Save your first version</source>
        <translation>Salve sua primeira versão</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Tick the files, write what you did, press Commit.</source>
        <translation>Marque os arquivos, escreva o que você fez e clique em Commit.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Go to changes</source>
        <translation>Ir para as alterações</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Shows the files you changed.</source>
        <translation>Mostra os arquivos que você alterou.</translation>
    </message>
    <message>
        <location line="+7"/>
        <location line="+291"/>
        <location line="+2396"/>
        <location line="+77"/>
        <source>Turn on versions for this folder first.</source>
        <translation>Ative primeiro as versões para esta pasta.</translation>
    </message>
    <message>
        <location line="-2756"/>
        <source>Upload it (push)</source>
        <translation>Enviar (push)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sends your commits to the host so they&apos;re safe and shareable.</source>
        <translation>Envia seus commits para o host, onde ficam seguros e podem ser compartilhados.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Upload your commits to the server (git push).</source>
        <translation>Enviar seus commits para o servidor (git push).</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Words you will see: a commit is a saved version · push uploads your versions · pull downloads other people&apos;s · a branch is a separate line of work you can merge back. Hover any button to see what it does.</source>
        <translation>Palavras que você vai ver: um commit é uma versão salva · push envia suas versões · pull baixa as de outras pessoas · uma branch é uma linha de trabalho separada que você pode mesclar de volta. Passe o mouse sobre um botão para ver o que ele faz.</translation>
    </message>
    <message>
        <location line="+21"/>
        <location line="+28"/>
        <location line="+3"/>
        <location line="+2058"/>
        <location line="+4"/>
        <source>Abort</source>
        <translation>Abortar</translation>
    </message>
    <message>
        <location line="-2093"/>
        <source>Stop and put everything back as it was before.</source>
        <translation>Parar e devolver tudo ao estado anterior.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+2082"/>
        <location line="+4"/>
        <location line="+4"/>
        <source>Continue</source>
        <translation>Continuar</translation>
    </message>
    <message>
        <location line="-2090"/>
        <source>Finish once every conflict is resolved.</source>
        <translation>Concluir quando todos os conflitos estiverem resolvidos.</translation>
    </message>
    <message numerus="yes">
        <location line="+10"/>
        <source>%n file(s) still have conflicts. Keep mine, keep theirs, or edit the file and press Mark resolved.</source>
        <translation>
            <numerusform>%n arquivo ainda tem conflitos. Use Manter a minha, Manter a deles ou edite o arquivo e clique em Marcar como resolvido.</numerusform>
            <numerusform>%n arquivos ainda têm conflitos. Use Manter a minha, Manter a deles ou edite o arquivo e clique em Marcar como resolvido.</numerusform>
        </translation>
    </message>
    <message>
        <source>Stop and put the files back as they were before it started?</source>
        <translation type="vanished">Parar e devolver os arquivos ao estado de antes de começar?</translation>
    </message>
    <message>
        <location line="+274"/>
        <source>Branches, remotes, tags and stashes</source>
        <translation>Branches, remotos, tags e stashes</translation>
    </message>
    <message>
        <location line="+39"/>
        <location line="+1"/>
        <source>New branch name</source>
        <translation>Nome da nova branch</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Create</source>
        <translation>Criar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Make a new branch from where you are now and switch to it.</source>
        <translation>Criar uma nova branch a partir de onde você está e mudar para ela.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>+ Add remote</source>
        <translation>+ Adicionar remoto</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Connect this repository to a server (GitHub, GitLab, ...).</source>
        <translation>Conectar este repositório a um servidor (GitHub, GitLab, ...).</translation>
    </message>
    <message>
        <location line="+9"/>
        <location line="+1"/>
        <source>Stash note</source>
        <translation>Nota do stash</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Stash</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Stash</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Put your uncommitted changes aside so the files are clean; Pop brings them back (git stash).</source>
        <translation>Guardar suas alterações sem commit para deixar os arquivos limpos; Pop as traz de volta (git stash).</translation>
    </message>
    <message>
        <location line="-288"/>
        <location line="+326"/>
        <location line="+40"/>
        <source>History</source>
        <translation>Histórico</translation>
    </message>
    <message>
        <location line="-29"/>
        <location line="+3314"/>
        <source>Reword...</source>
        <translation>Reformular...</translation>
    </message>
    <message>
        <location line="-3314"/>
        <source>Change the message of the selected commits.</source>
        <translation>Alterar a mensagem dos commits selecionados.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+3313"/>
        <source>Squash...</source>
        <translation>Combinar...</translation>
    </message>
    <message>
        <location line="-3313"/>
        <source>Join the selected commits into one.</source>
        <translation>Juntar os commits selecionados em um só.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+3312"/>
        <source>Drop...</source>
        <translation>Descartar...</translation>
    </message>
    <message>
        <location line="-3312"/>
        <source>Remove the selected commits from this branch.</source>
        <translation>Remover os commits selecionados desta branch.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Reorder or split...</source>
        <translation>Reordenar ou dividir...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Move commits up or down, or split one into several. Shows the new history before anything changes.</source>
        <translation>Mover commits para cima ou para baixo, ou dividir um em vários. Mostra o novo histórico antes de qualquer alteração.</translation>
    </message>
    <message>
        <location line="-341"/>
        <location line="+453"/>
        <location line="+1493"/>
        <source>Changes</source>
        <translation>Alterações</translation>
    </message>
    <message>
        <location line="-1490"/>
        <source>Tick all</source>
        <translation>Marcar tudo</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Include every changed file in the next commit (git add -A).</source>
        <translation>Incluir todos os arquivos alterados no próximo commit (git add -A).</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Untick all</source>
        <translation>Desmarcar tudo</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Include nothing yet (git reset).</source>
        <translation>Não incluir nada por enquanto (git reset).</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Discard all...</source>
        <translation>Descartar tudo...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Throw away every uncommitted change. Notepatra keeps a copy first, so Undo brings them back.</source>
        <translation>Descartar todas as alterações sem commit. O Notepatra guarda uma cópia antes, então Desfazer as traz de volta.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Discard all changes</source>
        <translation>Descartar todas as alterações</translation>
    </message>
    <message>
        <source>Throw away every change you have not committed, new files included? Notepatra keeps a copy first, so Undo in the activity log brings them back.</source>
        <translation type="vanished">Descartar todas as alterações sem commit, inclusive os arquivos novos? O Notepatra guarda uma cópia antes, então Desfazer no registro de atividades as traz de volta.</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+3192"/>
        <source>Discard</source>
        <translation>Descartar</translation>
    </message>
    <message>
        <location line="-3181"/>
        <source>Changed files</source>
        <translation>Arquivos alterados</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+132"/>
        <location line="+205"/>
        <source>File</source>
        <translation>Arquivo</translation>
    </message>
    <message>
        <location line="-337"/>
        <source>Status</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Status</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Ticked files go into the next commit. Click a file to see what changed.</source>
        <translation>Os arquivos marcados entram no próximo commit. Clique em um arquivo para ver o que mudou.</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>Describe what you changed</source>
        <translation>Descreva o que você alterou</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Commit message</source>
        <translation>Mensagem do commit</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Commit &amp;&amp; Push</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Commit &amp;&amp; Push</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save a version and upload it to the server in one go.</source>
        <translation>Salvar uma versão e enviá-la para o servidor de uma vez.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Save the ticked files as a new version with your message (git commit). Nothing ticked: every change goes in. %1 in the message does the same.</source>
        <translation>Salva os arquivos marcados como uma nova versão com a sua mensagem (git commit). Nada marcado: todas as alterações entram. %1 na mensagem faz o mesmo.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Commit (Save version)</source>
        <translation>Commit (Salvar versão)</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Commit</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Commit</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Select a commit in History to see who changed what.</source>
        <translation>Selecione um commit no Histórico para ver quem alterou o quê.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Files in this commit</source>
        <translation>Arquivos neste commit</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Click a file to compare it with the version before.</source>
        <translation>Clique em um arquivo para compará-lo com a versão anterior.</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Checkout</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Checkout</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Look at the files exactly as they were in this commit.</source>
        <translation>Ver os arquivos exatamente como estavam neste commit.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+2976"/>
        <source>Revert</source>
        <translation>Reverter</translation>
    </message>
    <message>
        <location line="-2975"/>
        <source>Add a new commit that undoes this one. Safe for commits already on a server.</source>
        <translation>Adicionar um novo commit que desfaz este. Seguro para commits que já estão em um servidor.</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+2978"/>
        <source>Cherry-pick</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Cherry-pick</translation>
    </message>
    <message>
        <location line="-2978"/>
        <source>Copy this commit&apos;s changes onto your branch.</source>
        <translation>Copiar as alterações deste commit para a sua branch.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Tag...</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Tag...</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Give this commit a name, such as v1.0.</source>
        <translation>Dar um nome a este commit, como v1.0.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Reset here...</source>
        <translation>Redefinir aqui...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Move your branch back to this commit (soft, mixed or hard).</source>
        <translation>Voltar sua branch para este commit (soft, mixed ou hard).</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Check out %1</source>
        <translation>Fazer checkout de %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Your files will show this old version, outside any branch. Switch back to a branch to keep working, or create a branch here.</source>
        <translation>Seus arquivos vão mostrar esta versão antiga, fora de qualquer branch. Volte para uma branch para continuar trabalhando ou crie uma branch aqui.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+2739"/>
        <location line="+138"/>
        <source>Check out</source>
        <translation>Fazer checkout</translation>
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
        <translation>Salve uma versão quando quiser. Compare duas versões quaisquer ou recupere uma antiga. Arquivos do Word e do Excel mostram o que mudou dentro deles.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>What did you change? (optional)</source>
        <translation>O que você alterou? (opcional)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Version note</source>
        <translation>Nota da versão</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save a version</source>
        <translation>Salvar uma versão</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Saves every file in this folder as a new version.</source>
        <translation>Salva todos os arquivos desta pasta como uma nova versão.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Saved versions</source>
        <translation>Versões salvas</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>See changes</source>
        <translation>Ver alterações</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Show what changed in this version.</source>
        <translation>Mostrar o que mudou nesta versão.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+2196"/>
        <source>Restore this version</source>
        <translation>Restaurar esta versão</translation>
    </message>
    <message>
        <location line="-2195"/>
        <source>Bring every file back to this version. Your current state is saved as a version first, so nothing is lost.</source>
        <translation>Trazer todos os arquivos de volta a esta versão. Seu estado atual é salvo como uma versão antes, então nada se perde.</translation>
    </message>
    <message>
        <location line="+29"/>
        <location line="+5"/>
        <source>Files in this version</source>
        <translation>Arquivos nesta versão</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Change</source>
        <translation>Alteração</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Click a file to see what changed.</source>
        <translation>Clique em um arquivo para ver o que mudou.</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Keep versions of your work</source>
        <translation>Guarde versões do seu trabalho</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Turn on versions for this folder</source>
        <translation>Ativar versões para esta pasta</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Starts keeping versions of this folder (git init). Nothing is uploaded anywhere.</source>
        <translation>Começa a guardar versões desta pasta (git init). Nada é enviado para lugar nenhum.</translation>
    </message>
    <message>
        <location line="-732"/>
        <location line="+735"/>
        <source>Clone a repository...</source>
        <translation>Clonar um repositório...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open another folder...</source>
        <translation>Abrir outra pasta...</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Pick a different folder.</source>
        <translation>Escolher outra pasta.</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Back</source>
        <translation>Voltar</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Back to the list</source>
        <translation>Voltar à lista</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>What changed</source>
        <translation>O que mudou</translation>
    </message>
    <message>
        <location line="+23"/>
        <location line="+40"/>
        <source>Git activity</source>
        <translation>Atividade do Git</translation>
    </message>
    <message>
        <location line="-39"/>
        <location line="+2"/>
        <source>what the buttons ran, and what it did</source>
        <translation>o que os botões executaram e o que isso fez</translation>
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
        <translation>Desfazer</translation>
    </message>
    <message>
        <location line="-4207"/>
        <source>What you can do with this row (the same menu as a right-click)</source>
        <translation>O que você pode fazer com esta linha (o mesmo menu do clique direito)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Row menu</source>
        <translation>Menu da linha</translation>
    </message>
    <message>
        <location line="+453"/>
        <source>Put things back as they were before this. You type the word undo to confirm.</source>
        <translation>Devolver tudo ao estado de antes disto. Para confirmar, você digita a palavra desfazer.</translation>
    </message>
    <message>
        <location line="+377"/>
        <source>Stop and put the files back as they were before it started? The merge or rebase can&apos;t be picked up again afterwards.</source>
        <translation>Parar e deixar os arquivos como estavam antes de começar? A mesclagem ou o rebase não poderá ser retomado depois.</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Every version saved, newest first, with its branches. Select one to see what it changed.</source>
        <translation>Todas as versões salvas, da mais nova para a mais antiga, com suas branches. Selecione uma para ver o que ela mudou.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The files you changed since the last version: tick them, say what you did, Commit.</source>
        <translation>Os arquivos que você alterou desde a última versão: marque-os, diga o que fez e clique em Commit.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Branches</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Branches</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Branches, servers, tags and stashes. Right-click one for what you can do with it.</source>
        <translation>Branches, servidores, tags e stashes. Clique com o botão direito em um item para ver o que dá para fazer com ele.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Connect</source>
        <translation>Conectar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Where this repository syncs: the server&apos;s address, your SSH key, cloning.</source>
        <translation>Onde este repositório sincroniza: o endereço do servidor, sua chave SSH, a clonagem.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Your own terminal, open in this repository.</source>
        <translation>Seu próprio terminal, aberto neste repositório.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Activity</source>
        <translation>Atividade</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>What every button ran and what it did, with Undo for each.</source>
        <translation>O que cada botão executou e o que isso fez, com Desfazer para cada um.</translation>
    </message>
    <message>
        <location line="+11"/>
        <location line="+69"/>
        <source>Focus</source>
        <translation>Foco</translation>
    </message>
    <message>
        <source>Give this task the whole tab: the bar above and the guide go (Ctrl+Alt+F; Esc brings them back).</source>
        <translation type="vanished">Dar a aba inteira a esta tarefa: a barra de cima e o guia somem (Ctrl+Alt+F; Esc os traz de volta).</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Leave focus</source>
        <translation>Sair do foco</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>Where this repository syncs</source>
        <translation>Onde este repositório sincroniza</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Add a server, or change one, and test that you can sign in.</source>
        <translation>Adicionar um servidor, ou alterar um, e testar se você consegue entrar.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Choose the SSH key this repository signs in with: any key file, in any folder.</source>
        <translation>Escolher a chave SSH que este repositório usa para entrar: qualquer arquivo de chave, em qualquer pasta.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copy a repository from a server to a folder you choose.</source>
        <translation>Copiar um repositório de um servidor para uma pasta de sua escolha.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>More for each server (change its address, rename, remove, open it in the browser) is in Branches: right-click the server.</source>
        <translation>Mais opções para cada servidor (alterar o endereço, renomear, remover, abrir no navegador) ficam em Branches: clique com o botão direito no servidor.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Not connected to a server yet. Connect... adds one, so you can upload (push) and get the latest (pull).</source>
        <translation>Ainda não há conexão com um servidor. Conectar... adiciona um, para você poder enviar (push) e receber o mais recente (pull).</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>%1 to get, %2 to upload</source>
        <translation>%1 para receber, %2 para enviar</translation>
    </message>
    <message>
        <location line="+307"/>
        <source>Throw away every change you have not committed, new files included? Notepatra keeps a copy for at least 14 days, so Undo in Activity brings them back.</source>
        <translation>Descartar todas as alterações sem commit, inclusive os arquivos novos? O Notepatra guarda uma cópia por pelo menos 14 dias, então Desfazer, em Atividade, as traz de volta.</translation>
    </message>
    <message>
        <location line="+464"/>
        <source>Put things back as they were before the selected action.</source>
        <translation>Devolver tudo ao estado de antes da ação selecionada.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Show the activity log and the terminal</source>
        <translation>Mostrar o registro de atividades e o terminal</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Time</source>
        <translation>Hora</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>What</source>
        <translation>O quê</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>From</source>
        <translation>Origem</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Result</source>
        <translation>Resultado</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Commands and output</source>
        <translation>Comandos e saída</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Select an action to see the exact commands, their output, and what it did.</source>
        <translation>Selecione uma ação para ver os comandos exatos, a saída deles e o que ela fez.</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Your terminal</source>
        <translation>Seu terminal</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+2"/>
        <source>type any command; the panels above follow along</source>
        <translation>digite qualquer comando; os painéis acima acompanham</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>opening...</source>
        <translation>abrindo...</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Git is not installed on this computer. Install it from git-scm.com, then open this tab again.</source>
        <translation>O Git não está instalado neste computador. Instale-o de git-scm.com e abra esta aba de novo.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open a file from a project, or choose a folder.</source>
        <translation>Abra um arquivo de um projeto ou escolha uma pasta.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 is your home folder. Choose a project folder inside it to keep versions of.</source>
        <translation>%1 é sua pasta pessoal. Escolha dentro dela uma pasta de projeto para guardar versões.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 doesn&apos;t keep versions yet. Turn them on to save versions of your files and bring old ones back; nothing is uploaded unless you connect a server.</source>
        <translation>%1 ainda não guarda versões. Ative-as para salvar versões dos seus arquivos e recuperar as antigas; nada é enviado a menos que você conecte um servidor.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>no versions yet</source>
        <translation>nenhuma versão ainda</translation>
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
            <numerusform>%n commit carregado, mais ao rolar</numerusform>
            <numerusform>%n commits carregados, mais ao rolar</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n commit(s)</source>
        <translation>
            <numerusform>%n commit</numerusform>
            <numerusform>%n commits</numerusform>
        </translation>
    </message>
    <message>
        <location line="+202"/>
        <source>Make the window taller to see this step&apos;s buttons.</source>
        <translation>Aumente a altura da janela para ver os botões desta etapa.</translation>
    </message>
    <message>
        <location line="+328"/>
        <source>Git couldn&apos;t read this repository. Was the folder moved or deleted?</source>
        <translation>O Git não conseguiu ler este repositório. A pasta foi movida ou excluída?</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Git couldn&apos;t read this repository: %1</source>
        <translation>O Git não conseguiu ler este repositório: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>No versions saved yet. Press Save a version to keep the first one.</source>
        <translation>Nenhuma versão salva ainda. Clique em Salvar uma versão para guardar a primeira.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Nothing changed since the last version.</source>
        <translation>Nada mudou desde a última versão.</translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n file(s) changed since the last version.</source>
        <translation>
            <numerusform>%n arquivo alterado desde a última versão.</numerusform>
            <numerusform>%n arquivos alterados desde a última versão.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Versions of %1</source>
        <translation>Versões de %1</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>no branch (%1)</source>
        <translation>sem branch (%1)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>(not on a server yet)</source>
        <translation>(ainda não está em um servidor)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Publish branch</source>
        <translation>Publicar branch</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Upload this branch to the server for the first time (git push -u).</source>
        <translation>Enviar esta branch para o servidor pela primeira vez (git push -u).</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>This branch isn&apos;t connected to a server branch yet. Publish it first.</source>
        <translation>Esta branch ainda não está conectada a uma branch do servidor. Publique-a primeiro.</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>Local branches</source>
        <translation>Branches locais</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>local only</source>
        <translation>só local</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 is only on this computer. Right-click &gt; Publish to upload it.</source>
        <translation>%1 está só neste computador. Clique com o botão direito &gt; Publicar para enviá-la.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>%1 follows %2. Click to switch to it.</source>
        <translation>%1 acompanha %2. Clique para mudar para ela.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>You&apos;re on %1.</source>
        <translation>Você está em %1.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Remotes</source>
        <translation>Remotos</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>%1 on the server. Double-click to work on it here.</source>
        <translation>%1 no servidor. Clique duas vezes para trabalhar nela aqui.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>No server yet</source>
        <translation>Nenhum servidor ainda</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Tags</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Tags</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Stashes</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Stashes</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Right-click it, or press Enter, to Pop (bring back) or Drop (throw away).</source>
        <translation>Clique com o botão direito ou pressione Enter para Pop (trazer de volta) ou Descartar (jogar fora).</translation>
    </message>
    <message>
        <location line="+59"/>
        <location line="+239"/>
        <source>Renamed from %1</source>
        <translation>Renomeado de %1</translation>
    </message>
    <message>
        <location line="-231"/>
        <source>Changes: couldn&apos;t be read</source>
        <translation>Alterações: não foi possível ler</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Changes: none, everything is saved</source>
        <translation>Alterações: nenhuma, tudo está salvo</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+2"/>
        <source>Changes (%1)</source>
        <translation>Alterações (%1)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>this version (no branch is checked out)</source>
        <translation>uma versão sem branch (nenhuma branch está em checkout)</translation>
    </message>
    <message numerus="yes">
        <location line="+5"/>
        <source>Commit will save %n changed file(s) as a new version on %1.</source>
        <translation>
            <numerusform>Commit vai salvar %n arquivo alterado como uma nova versão em %1.</numerusform>
            <numerusform>Commit vai salvar %n arquivos alterados como uma nova versão em %1.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>Commit will save %n ticked file(s) as a new version on %1; the other changes stay as they are.</source>
        <translation>
            <numerusform>Commit vai salvar %n arquivo marcado como uma nova versão em %1; as outras alterações ficam como estão.</numerusform>
            <numerusform>Commit vai salvar %n arquivos marcados como uma nova versão em %1; as outras alterações ficam como estão.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Commit and Push also uploads it to %1. Nothing is lost: Undo takes a commit back.</source>
        <translation>Commit e Push também envia a versão para %1. Nada se perde: Desfazer anula um commit.</translation>
    </message>
    <message>
        <location line="+44"/>
        <source>Merging into %1</source>
        <translation>Mesclando em %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Merging %1 into %2</source>
        <translation>Mesclando %1 em %2</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Continue merge</source>
        <translation>Continuar mesclagem</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Abort merge</source>
        <translation>Abortar mesclagem</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>History rewrite paused, so you can split a commit: save the pieces as commits, then Continue</source>
        <translation>Reescrita do histórico pausada para você dividir um commit: salve as partes como commits e clique em Continuar</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Rewriting history</source>
        <translation>Reescrevendo o histórico</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Abort rewrite</source>
        <translation>Abortar reescrita</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copying a commit (cherry-pick)</source>
        <translation>Copiando um commit (cherry-pick)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Reverting a commit</source>
        <translation>Revertendo um commit</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>&lt;b&gt;%1&lt;/b&gt; — resolve the conflicts, then continue</source>
        <translation>&lt;b&gt;%1&lt;/b&gt; — resolva os conflitos e continue</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Keep mine</source>
        <translation>Manter a minha</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Use your version of %1.</source>
        <translation>Usar a sua versão de %1.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Keep theirs</source>
        <translation>Manter a deles</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Use the incoming version of %1.</source>
        <translation>Usar a versão recebida de %1.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Open in editor</source>
        <translation>Abrir no editor</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Choose line by line in the editor, then press Mark resolved.</source>
        <translation>Escolha linha por linha no editor e clique em Marcar como resolvido.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Mark resolved</source>
        <translation>Marcar como resolvido</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>You fixed %1 by hand: use it as it is now.</source>
        <translation>Você corrigiu %1 à mão: usar como está agora.</translation>
    </message>
    <message>
        <location line="+31"/>
        <source>%1 still has conflict markers (&lt;&lt;&lt;&lt;&lt;&lt;&lt; or &gt;&gt;&gt;&gt;&gt;&gt;&gt;). Choose a side, or edit them out first.</source>
        <translation>%1 ainda tem marcadores de conflito (&lt;&lt;&lt;&lt;&lt;&lt;&lt; ou &gt;&gt;&gt;&gt;&gt;&gt;&gt;). Escolha um lado ou remova-os editando primeiro.</translation>
    </message>
    <message numerus="yes">
        <location line="+15"/>
        <source>and %n more file(s)</source>
        <translation>
            <numerusform>e mais %n arquivo</numerusform>
            <numerusform>e mais %n arquivos</numerusform>
        </translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Finish.</source>
        <translation>Concluir.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Resolve every file first.</source>
        <translation>Resolva todos os arquivos primeiro.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Step %1 done</source>
        <translation>Etapa %1 concluída</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Step %1 to do</source>
        <translation>Etapa %1 a fazer</translation>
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
            <numerusform>%n arquivo nesta versão</numerusform>
            <numerusform>%n arquivos nesta versão</numerusform>
        </translation>
    </message>
    <message>
        <location line="+14"/>
        <source>%1 in %2</source>
        <translation>%1 em %2</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>(nothing)</source>
        <translation>(nada)</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>%1: your changes</source>
        <translation>%1: suas alterações</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Last commit</source>
        <translation>Último commit</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Working copy</source>
        <translation>Cópia de trabalho</translation>
    </message>
    <message>
        <location line="+60"/>
        <source>Comparing...</source>
        <translation>Comparando...</translation>
    </message>
    <message>
        <location line="+72"/>
        <source>Are you sure?</source>
        <translation>Tem certeza?</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Go ahead</source>
        <translation>Prosseguir</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>Reading the server&apos;s key...</source>
        <translation>Lendo a chave do servidor...</translation>
    </message>
    <message>
        <location line="+33"/>
        <source>Done.</source>
        <translation>Concluído.</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>%1: done.</source>
        <translation>%1: concluído.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>That didn&apos;t work.</source>
        <translation>Isso não funcionou.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Use Add remote &gt; Test connection to check the address and sign-in.</source>
        <translation>Use Adicionar remoto &gt; Testar conexão para verificar o endereço e o login.</translation>
    </message>
    <message>
        <location line="+89"/>
        <source>Connect a server first: Add remote, then Push.</source>
        <translation>Conecte primeiro um servidor: Adicionar remoto e depois Push.</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>There is no other branch to merge yet.</source>
        <translation>Ainda não há outra branch para mesclar.</translation>
    </message>
    <message>
        <location line="+80"/>
        <location line="+117"/>
        <source>Checking %1...</source>
        <translation>Verificando %1...</translation>
    </message>
    <message>
        <location line="-100"/>
        <location line="+115"/>
        <source>Connected. The repository is there and you can read it.</source>
        <translation>Conectado. O repositório existe e você pode lê-lo.</translation>
    </message>
    <message>
        <source>The server wants you to sign in. For HTTPS, git asks for your token the first time; for SSH, add your public key to your account.</source>
        <translation type="vanished">O servidor pede que você entre. Com HTTPS, o git pede seu token na primeira vez; com SSH, adicione sua chave pública à sua conta.</translation>
    </message>
    <message>
        <location line="-110"/>
        <source>Nothing found at that address. Check it, and that the repository exists and you have access.</source>
        <translation>Nada encontrado nesse endereço. Verifique o endereço, se o repositório existe e se você tem acesso.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Couldn&apos;t reach the server. Check your internet connection and the address.</source>
        <translation>Não foi possível acessar o servidor. Verifique sua conexão com a internet e o endereço.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Adding %1...</source>
        <translation>Adicionando %1...</translation>
    </message>
    <message>
        <location line="+103"/>
        <source>Choose a folder that doesn&apos;t exist yet; the copy goes there.</source>
        <translation>Escolha uma pasta que ainda não exista; a cópia vai para lá.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Cloning...</source>
        <translation>Clonando...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Clone</source>
        <translation>Clonar</translation>
    </message>
    <message>
        <location line="+46"/>
        <source>Turning on versions</source>
        <translation>Ativando versões</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Write a short message saying what you changed.</source>
        <translation>Escreva uma mensagem curta dizendo o que você alterou.</translation>
    </message>
    <message>
        <location line="+48"/>
        <source>Version of %1</source>
        <translation>Versão de %1</translation>
    </message>
    <message>
        <location line="+43"/>
        <source>Bring every file back to the version from %1? Your current files are saved as a version first, so you can come back to them.</source>
        <translation>Trazer todos os arquivos de volta à versão de %1? Seus arquivos atuais são salvos como uma versão antes, então você pode voltar a eles.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Restore</source>
        <translation>Restaurar</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Select one or more commits in History first.</source>
        <translation>Selecione primeiro um ou mais commits no Histórico.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Switch to a branch first; history is rewritten on a branch.</source>
        <translation>Mude primeiro para uma branch; o histórico é reescrito em uma branch.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Only commits of the current branch, counted from the newest, can be rewritten. Pick commits on %1.</source>
        <translation>Só commits da branch atual, contados a partir do mais recente, podem ser reescritos. Escolha commits em %1.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>The range includes a merge commit (%1); merges can&apos;t be rewritten here.</source>
        <translation>O intervalo inclui um commit de mesclagem (%1); mesclagens não podem ser reescritas aqui.</translation>
    </message>
    <message>
        <location line="+126"/>
        <source>done</source>
        <translation>concluído</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>failed</source>
        <translation>falhou</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>paused</source>
        <translation>pausado</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>undone</source>
        <translation>desfeito</translation>
    </message>
    <message>
        <location line="+23"/>
        <location line="+59"/>
        <location line="+3"/>
        <source>Already undone.</source>
        <translation>Já desfeito.</translation>
    </message>
    <message>
        <location line="-60"/>
        <location line="+62"/>
        <source>Nothing to undo.</source>
        <translation>Nada para desfazer.</translation>
    </message>
    <message>
        <location line="-56"/>
        <location line="+64"/>
        <source>What this did: %1</source>
        <translation>O que isto fez: %1</translation>
    </message>
    <message>
        <location line="-57"/>
        <source>exit 0</source>
        <translation>saída 0</translation>
    </message>
    <message>
        <location line="+0"/>
        <location line="+63"/>
        <source>exit %1</source>
        <translation>saída %1</translation>
    </message>
    <message>
        <location line="-26"/>
        <source>Select an action in the list to undo it.</source>
        <translation>Selecione uma ação na lista para desfazê-la.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>from the %1</source>
        <translation>pelo %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Problem: %1</source>
        <translation>Problema: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>ok</source>
        <translation>ok</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>That action is already undone.</source>
        <translation>Essa ação já foi desfeita.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>That action is no longer in the log.</source>
        <translation>Essa ação não está mais no registro.</translation>
    </message>
    <message>
        <location line="+12"/>
        <location line="+13"/>
        <source>Undo anyway</source>
        <translation>Desfazer mesmo assim</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Undo: %1</source>
        <translation>Desfazer: %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>This puts things back as they were before: %1</source>
        <translation>Isto devolve tudo ao estado de antes: %1</translation>
    </message>
    <message>
        <location line="+55"/>
        <source>Switch to %1</source>
        <translation>Mudar para %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>%1

Switch anyway? Notepatra keeps a copy of your edits first, so Undo brings them back.</source>
        <translation>%1

Mudar mesmo assim? O Notepatra guarda uma cópia das suas edições antes, então Desfazer as traz de volta.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Switch anyway</source>
        <translation>Mudar mesmo assim</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Publish to %1</source>
        <translation>Publicar em %1</translation>
    </message>
    <message>
        <location line="+8"/>
        <location line="+103"/>
        <source>Merge into %1</source>
        <translation>Mesclar em %1</translation>
    </message>
    <message>
        <location line="-101"/>
        <location line="+68"/>
        <source>Rename...</source>
        <translation>Renomear...</translation>
    </message>
    <message>
        <location line="-67"/>
        <source>Rename branch</source>
        <translation>Renomear branch</translation>
    </message>
    <message>
        <location line="+0"/>
        <location line="+68"/>
        <source>New name for %1:</source>
        <translation>Novo nome para %1:</translation>
    </message>
    <message>
        <location line="-57"/>
        <source>Delete...</source>
        <translation>Excluir...</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+8"/>
        <source>Delete branch</source>
        <translation>Excluir branch</translation>
    </message>
    <message>
        <location line="-7"/>
        <source>Delete the branch %1 on this computer? Undo brings it back.</source>
        <translation>Excluir a branch %1 neste computador? Desfazer a traz de volta.</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+128"/>
        <source>Delete</source>
        <translation>Excluir</translation>
    </message>
    <message>
        <location line="-122"/>
        <source>Delete anyway</source>
        <translation>Excluir mesmo assim</translation>
    </message>
    <message>
        <location line="+10"/>
        <location line="+72"/>
        <source>Push %1 here</source>
        <translation>Fazer push de %1 aqui</translation>
    </message>
    <message>
        <location line="-64"/>
        <source>Copy address</source>
        <translation>Copiar endereço</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Open on %1</source>
        <translation>Abrir no %1</translation>
    </message>
    <message>
        <location line="+95"/>
        <source>Delete tag...</source>
        <translation>Excluir tag...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Delete the tag %1 on this computer? Undo brings it back.</source>
        <translation>Excluir a tag %1 neste computador? Desfazer a traz de volta.</translation>
    </message>
    <message>
        <location line="+100"/>
        <source>Throw away your changes to %1? Notepatra keeps a copy for at least 14 days, so Undo in Activity brings them back.</source>
        <translation>Jogar fora suas alterações em %1? O Notepatra guarda uma cópia por pelo menos 14 dias, então Desfazer, em Atividade, as traz de volta.</translation>
    </message>
    <message>
        <location line="-3536"/>
        <location line="+3348"/>
        <source>SSH key...</source>
        <translation>Chave SSH...</translation>
    </message>
    <message>
        <location line="-3465"/>
        <source>Give this task the whole tab: the bar above and the guide go (%1; Esc brings them back).</source>
        <extracomment>%1 is the Focus shortcut, e.g. Ctrl+Alt+F.</extracomment>
        <translation>Dar a aba inteira a esta tarefa: a barra de cima e o guia somem (%1; Esc os traz de volta).</translation>
    </message>
    <message>
        <location line="+2683"/>
        <source>The server wants you to sign in. Paste an access token above and try again, or switch to SSH and add your public key.</source>
        <translation>O servidor exige login. Cole um token de acesso acima e tente novamente, ou mude para SSH e adicione sua chave pública.</translation>
    </message>
    <message>
        <location line="+784"/>
        <source>Change address...</source>
        <translation>Alterar endereço...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Change address</source>
        <translation>Alterar endereço</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>New address for %1:</source>
        <translation>Novo endereço para %1:</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Rename remote</source>
        <translation>Renomear remoto</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Remove...</source>
        <translation>Remover...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remove remote</source>
        <translation>Remover remoto</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Forget the server %1? Nothing on the server is deleted.</source>
        <translation>Esquecer o servidor %1? Nada no servidor é excluído.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remove</source>
        <translation>Remover</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Work on it here (track)</source>
        <translation>Trabalhar nela aqui (rastrear)</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Delete on server...</source>
        <translation>Excluir no servidor...</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+4"/>
        <source>Delete on server</source>
        <translation>Excluir no servidor</translation>
    </message>
    <message>
        <location line="-3"/>
        <source>Delete the branch %1 from the server %2? Other people lose it too. Undo can put it back.</source>
        <translation>Excluir a branch %1 do servidor %2? Outras pessoas também a perdem. Desfazer pode restaurá-la.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Push tag to %1</source>
        <translation>Enviar a tag para %1</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Delete tag</source>
        <translation>Excluir tag</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Pop (bring back)</source>
        <translation>Pop (trazer de volta)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Apply (keep it in the list)</source>
        <translation>Aplicar (manter na lista)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Drop (throw away)...</source>
        <translation>Descartar (jogar fora)...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Drop stash</source>
        <translation>Descartar stash</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Throw away these put-aside changes? Undo brings them back.</source>
        <translation>Jogar fora estas alterações guardadas? Desfazer as traz de volta.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Drop</source>
        <translation>Descartar</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Create branch here...</source>
        <translation>Criar branch aqui...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>New branch</source>
        <translation>Nova branch</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Name of the new branch at %1:</source>
        <translation>Nome da nova branch em %1:</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>Copy commit id</source>
        <translation>Copiar id do commit</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Show changes</source>
        <translation>Mostrar alterações</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open file</source>
        <translation>Abrir arquivo</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Discard changes...</source>
        <translation>Descartar alterações...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Discard changes</source>
        <translation>Descartar alterações</translation>
    </message>
    <message>
        <source>Throw away your changes to %1? Notepatra keeps a copy first, so Undo brings them back.</source>
        <translation type="vanished">Jogar fora suas alterações em %1? O Notepatra guarda uma cópia antes, então Desfazer as traz de volta.</translation>
    </message>
</context>
<context>
    <name>GitTrustHostDialog</name>
    <message>
        <location filename="../src/gittool_dialogs.cpp" line="-102"/>
        <source>Trust this server?</source>
        <translation>Confiar neste servidor?</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>This computer hasn&apos;t connected to &lt;b&gt;%1&lt;/b&gt; before, and its key couldn&apos;t be read.</source>
        <translation>Este computador nunca se conectou a &lt;b&gt;%1&lt;/b&gt;, e não foi possível ler a chave dele.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>This computer hasn&apos;t connected to &lt;b&gt;%1&lt;/b&gt; before. ssh only signs in to a server you have said you trust. The server identifies itself with:</source>
        <translation>Este computador nunca se conectou a &lt;b&gt;%1&lt;/b&gt;. O ssh só entra em servidores nos quais você disse que confia. O servidor se identifica com:</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>The server key&apos;s fingerprint. Select it to copy.</source>
        <translation>A impressão digital da chave do servidor. Selecione-a para copiar.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>You can also accept it from a terminal: ssh -T git@%1</source>
        <translation>Você também pode aceitar o servidor pelo terminal: ssh -T git@%1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>This is NOT the key %1 publishes. Something between you and the server may be answering in its place. Don&apos;t go on from this network.</source>
        <translation>Esta NÃO é a chave que %1 publica. Algo entre você e o servidor pode estar respondendo no lugar dele. Não continue usando esta rede.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>This matches the key %1 publishes.</source>
        <translation>Corresponde à chave que %1 publica.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Compare it with the fingerprint the server&apos;s owner publishes (hosts list theirs in their SSH help) before you trust it.</source>
        <translation>Compare-a com a impressão digital que o dono do servidor publica (os hosts listam as suas na ajuda sobre SSH) antes de confiar nela.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Trusting it adds the server to this computer&apos;s list of known servers (known_hosts). Then your key&apos;s passphrase is asked for, if it has one.</source>
        <translation>Confiar adiciona o servidor à lista de servidores conhecidos deste computador (known_hosts). Em seguida, a frase secreta da sua chave é pedida, se houver uma.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Don&apos;t connect. Nothing is changed.</source>
        <translation>Não conectar. Nada é alterado.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Trust and continue</source>
        <translation>Confiar e continuar</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Remember this server and go on with what you started.</source>
        <translation>Lembrar deste servidor e continuar o que você começou.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>There is no key that can be trusted.</source>
        <translation>Não há nenhuma chave em que se possa confiar.</translation>
    </message>
</context>
<context>
    <name>GitUndoDialog</name>
    <message>
        <location line="+1612"/>
        <source>Undo: %1</source>
        <translation>Desfazer: %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>This puts things back as they were before:</source>
        <translation>Isto devolve tudo ao estado de antes:</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>How should this be undone?</source>
        <translation>Como isto deve ser desfeito?</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>This rewrites the branch on the server. Anyone who already fetched it will have commits the server no longer has.</source>
        <translation>Isto reescreve a branch no servidor. Quem já fez fetch dela terá commits que o servidor não tem mais.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>I understand, move the server back</source>
        <translation>Entendo; voltar o servidor</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>undo</source>
        <translation>desfazer</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Type %1 to go ahead:</source>
        <translation>Digite %1 para prosseguir:</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Type %1 to go ahead</source>
        <translation>Digite %1 para prosseguir</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Undo changes your files or branches, so it asks for a word first.</source>
        <translation>Desfazer altera seus arquivos ou branches, por isso pede uma palavra antes.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Undo</source>
        <translation>Desfazer</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Put things back as described above. Type the word first.</source>
        <translation>Devolver tudo como descrito acima. Digite a palavra primeiro.</translation>
    </message>
    <message>
        <location line="+59"/>
        <source>Put things back as described above.</source>
        <translation>Devolver tudo como descrito acima.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Type %1 above first.</source>
        <translation>Primeiro digite %1 acima.</translation>
    </message>
</context>
<context>
    <name>GutterHunkPopup</name>
    <message>
        <location filename="../src/gutter_hunk_popup.cpp" line="+78"/>
        <source>Hunk · lines %1–%2</source>
        <translation>Bloco · linhas %1–%2</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Deletion at line %1</source>
        <translation>Exclusão na linha %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Hunk · line %1</source>
        <translation>Bloco · linha %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Stage Hunk</source>
        <translation>Adicionar bloco ao stage</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Revert Hunk</source>
        <translation>Reverter bloco</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy Diff</source>
        <translation>Copiar diff</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>git apply --cached for this hunk only</source>
        <translation>git apply --cached apenas para este bloco</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>git apply --reverse — discard this hunk in the working copy</source>
        <translation>git apply --reverse — descartar este bloco na cópia de trabalho</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy unified-diff text to clipboard</source>
        <translation>Copiar o texto do diff unificado para a área de transferência</translation>
    </message>
    <message>
        <location line="+62"/>
        <source>Stage failed (%1): %2</source>
        <translation>Falha ao adicionar ao stage (%1): %2</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Revert failed (%1): %2</source>
        <translation>Falha ao reverter (%1): %2</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Cannot synthesize patch (%1).</source>
        <translation>Não foi possível gerar o patch (%1).</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Copied!</source>
        <translation>Copiado!</translation>
    </message>
</context>
<context>
    <name>HexEditorDialog</name>
    <message>
        <location filename="../src/hexeditor.cpp" line="+20"/>
        <source>Hex Editor — %1</source>
        <translation>Editor hexadecimal — %1</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Close</source>
        <translation>Fechar</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Error: Cannot open file</source>
        <translation>Erro: não foi possível abrir o arquivo</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>File: %1 | Size: %2 bytes | Showing: %3 bytes</source>
        <translation>Arquivo: %1 | Tamanho: %2 bytes | Exibindo: %3 bytes</translation>
    </message>
    <message>
        <location line="+46"/>
        <source>&lt;br&gt;&lt;span style=&apos;color:#DCDCAA;&apos;&gt;[Showing first %1 of %2 bytes]&lt;/span&gt;</source>
        <translation>&lt;br&gt;&lt;span style=&apos;color:#DCDCAA;&apos;&gt;[Exibindo os primeiros %1 de %2 bytes]&lt;/span&gt;</translation>
    </message>
</context>
<context>
    <name>HttpEditorSupport</name>
    <message>
        <location filename="../src/http_editor_support.cpp" line="+98"/>
        <source>Send Request</source>
        <translation>Enviar requisição</translation>
    </message>
</context>
<context>
    <name>HttpFile</name>
    <message>
        <location filename="../src/http_file.cpp" line="+370"/>
        <source>%1 at offset %2</source>
        <translation>%1 no deslocamento %2</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>top level is not an object</source>
        <translation>o nível superior não é um objeto</translation>
    </message>
</context>
<context>
    <name>InlineEditDialog</name>
    <message>
        <location filename="../src/inlineedit.cpp" line="+51"/>
        <source>Inline Edit</source>
        <translation>Edição embutida</translation>
    </message>
    <message numerus="yes">
        <location line="+20"/>
        <source>%1 · %n line(s)</source>
        <extracomment>%1 = language name, %n = number of selected lines</extracomment>
        <translation>
            <numerusform>%1 · %n linha</numerusform>
            <numerusform>%1 · %n linhas</numerusform>
        </translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Tell me what you want… (e.g. &quot;convert to async/await&quot;, &quot;add error handling&quot;, &quot;rewrite as one expression&quot;)</source>
        <translation>Diga o que você quer… (ex.: &quot;converter para async/await&quot;, &quot;adicionar tratamento de erros&quot;, &quot;reescrever como uma única expressão&quot;)</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+36"/>
        <location line="+52"/>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <location line="-87"/>
        <source>Send</source>
        <translation>Enviar</translation>
    </message>
    <message>
        <location line="+23"/>
        <location line="+148"/>
        <source>Generating…</source>
        <translation>Gerando…</translation>
    </message>
    <message>
        <location line="-89"/>
        <source>&lt;span style=&apos;color:%1&apos;&gt;red&lt;/span&gt; = removed · &lt;span style=&apos;color:%2&apos;&gt;green&lt;/span&gt; = added</source>
        <translation>&lt;span style=&apos;color:%1&apos;&gt;vermelho&lt;/span&gt; = removido · &lt;span style=&apos;color:%2&apos;&gt;verde&lt;/span&gt; = adicionado</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Apply</source>
        <translation>Aplicar</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Close</source>
        <translation>Fechar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Retry</source>
        <translation>Tentar novamente</translation>
    </message>
    <message>
        <location line="+92"/>
        <source>AI returned an empty response. Try a different instruction or model.</source>
        <translation>A IA retornou uma resposta vazia. Tente outra instrução ou outro modelo.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>AI request failed: %1</source>
        <translation>A requisição à IA falhou: %1</translation>
    </message>
</context>
<context>
    <name>InstallKind</name>
    <message>
        <location filename="../src/install_kind.cpp" line="+99"/>
        <source>MSI installer</source>
        <translation>instalador MSI</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>per-user setup</source>
        <translation>instalação por usuário</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>portable zip</source>
        <translation>zip portátil</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>unknown</source>
        <comment>install kind</comment>
        <translation>desconhecido</translation>
    </message>
</context>
<context>
    <name>MainWindow</name>
    <message>
        <location filename="../src/mainwindow.cpp" line="+1014"/>
        <source>&lt;h1&gt;Notepatra Help Guide&lt;/h1&gt;
&lt;p&gt;Open this guide from the top &lt;b&gt;?&lt;/b&gt; menu whenever you need to understand what a built-in tool does or where a feature lives. The icon row exposes the major workflows quickly; the menus expose the rest of the editor.&lt;/p&gt;

</source>
        <translation>&lt;h1&gt;Guia de ajuda do Notepatra&lt;/h1&gt;
&lt;p&gt;Abra este guia no menu &lt;b&gt;?&lt;/b&gt; no topo sempre que precisar entender o que uma ferramenta integrada faz ou onde fica um recurso. A fileira de ícones dá acesso rápido aos principais fluxos de trabalho; os menus dão acesso ao resto do editor.&lt;/p&gt;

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
        <translation>&lt;h2&gt;Primeiros passos&lt;/h2&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Criar e abrir arquivos:&lt;/b&gt; use &lt;code&gt;Ctrl+N&lt;/code&gt;, &lt;code&gt;Ctrl+O&lt;/code&gt;, arrastar e soltar ou o menu Arquivo.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Salvar e restaurar o trabalho:&lt;/b&gt; a restauração de sessão e a recuperação após falhas são integradas. Os arquivos modificados são salvos automaticamente no armazenamento de recuperação.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Navegação no espaço de trabalho:&lt;/b&gt; abra uma pasta como espaço de trabalho e navegue pelos arquivos na barra lateral com &lt;code&gt;Ctrl+Shift+E&lt;/code&gt;.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Barra de status:&lt;/b&gt; a barra inferior mostra linha, coluna, linguagem, codificação, modo de fim de linha, número de linhas, comprimento e número de palavras.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Onde ficam os recursos:&lt;/b&gt; use a fileira de ícones para as principais ferramentas integradas, o menu &lt;b&gt;Ferramentas&lt;/b&gt; para as ferramentas integradas e os painéis de formatação, o menu &lt;b&gt;Utilitários&lt;/b&gt; para auxiliares menores e o menu &lt;b&gt;Plugins&lt;/b&gt; para os plugins que você instalar. No macOS, Utilitários e Plugins ficam no fim do menu Ferramentas.&lt;/li&gt;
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
        <translation>&lt;h2&gt;Edição básica&lt;/h2&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Realce de sintaxe:&lt;/b&gt; use o menu Linguagem ou a detecção pela extensão do arquivo. O Notepatra suporta um amplo conjunto de analisadores léxicos, incluindo Python, JavaScript, C/C++, Java, SQL, JSON, HTML, CSS, Bash, YAML, Markdown, Lua e muitos outros.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Ferramentas de edição de código:&lt;/b&gt; desfazer/refazer, edição em várias abas, correspondência de chaves, marcadores, duplicação de linhas, movimentação de linhas, alternância de comentários, limpeza de espaços em branco, conversão de fim de linha e conversão de maiúsculas/minúsculas são integrados.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Pesquisa:&lt;/b&gt; localizar, substituir, pesquisa por regex, localizar em arquivos, ir para a linha, navegação por marcadores e navegação no painel de resultados são integrados.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Controles de exibição:&lt;/b&gt; quebra de linha automática, recolher/expandir, marcadores de espaços em branco e de fim de linha, guias de recuo, zoom e tela cheia estão disponíveis no menu Exibir.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Temas e fontes:&lt;/b&gt; alterne entre Claro, Escuro e Monokai em &lt;b&gt;Configurações &amp;gt; Tema&lt;/b&gt;. As fontes padrão do editor foram ajustadas para serem mais calmas e confortáveis para os olhos em todo o aplicativo.&lt;/li&gt;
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
        <translation type="vanished">&lt;h2&gt;Fileira de ferramentas integradas&lt;/h2&gt;
&lt;h3&gt;Assistente de IA&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;Abre em uma aba e funciona com modelos locais do Ollama.&lt;/li&gt;
&lt;li&gt;Use-o para explicar código, encontrar bugs, refatorar, gerar testes, adicionar comentários, traduzir, otimizar e redigir documentação.&lt;/li&gt;
&lt;li&gt;O botão de clipe anexa arquivos de texto, imagens, PDFs e documentos do Office como contexto extra do prompt.&lt;/li&gt;
&lt;li&gt;O botão de microfone permite converter fala em texto quando a gravação local e a CLI &lt;code&gt;whisper&lt;/code&gt; estão disponíveis.&lt;/li&gt;
&lt;li&gt;O botão &lt;code&gt;Redefinir&lt;/code&gt; limpa o chat visível e o estado da sessão do assistente.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Log de interações com a IA:&lt;/b&gt; cada requisição e resposta a qualquer back-end de IA — local ou na nuvem, incluindo o Extract do Noter — é registrada por 7 dias em &lt;b&gt;Ferramentas &amp;gt; Log de interações com a IA…&lt;/b&gt;, uma tabela de auditoria navegável e sem credenciais. Vem ativado por padrão e pode ser desativado em &lt;b&gt;Configurações &amp;gt; IA&lt;/b&gt;.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Terminal&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;Abre uma aba de terminal integrado, normalmente no diretório do arquivo atual.&lt;/li&gt;
&lt;li&gt;Útil para comandos de compilação, git, gerenciadores de pacotes e trabalho rápido no shell.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Comparar&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;Abra comparações lado a lado de arquivos ou abas pela entrada Comparar.&lt;/li&gt;
&lt;li&gt;Os botões de navegação passam de uma diferença a outra, e &lt;code&gt;Comparar de novo&lt;/code&gt; recalcula o diff após alterações.&lt;/li&gt;
&lt;li&gt;Linhas modificadas e edições em nível de caractere são destacadas separadamente, para que você identifique tanto as linhas alteradas quanto os caracteres alterados.&lt;/li&gt;
&lt;li&gt;Use a opção de bloqueio para desbloquear os painéis, faça correções diretamente no modo de comparação e depois pressione &lt;code&gt;Comparar de novo&lt;/code&gt;.&lt;/li&gt;
&lt;li&gt;A barra de visão geral dá um mapa visual rápido de onde estão as diferenças no par de arquivos.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;JSON / HTML / SQL / Delimitadores&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Ferramentas JSON:&lt;/b&gt; formatar, minificar, corrigir JSON malformado, comparar a saída antes/depois e, opcionalmente, usar correção por IA local.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Ferramentas HTML:&lt;/b&gt; formatar e limpar conteúdo HTML em um painel de ferramentas dedicado.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Formatador SQL:&lt;/b&gt; formatação de SQL em maiúsculas/minúsculas e comparação antes/depois.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Ferramentas de delimitadores:&lt;/b&gt; correspondência de delimitadores e auxiliares de edição estrutural para limpar código.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;REST e Git&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Cliente REST:&lt;/b&gt; em um arquivo &lt;code&gt;.http&lt;/code&gt; / &lt;code&gt;.rest&lt;/code&gt;, &lt;code&gt;%9&lt;/code&gt; (Ferramentas &amp;gt; Enviar requisição) envia a requisição sob o cursor; &lt;code&gt;{{variables}}&lt;/code&gt;, ambientes de &lt;code&gt;http-client.env.json&lt;/code&gt;, Importar cURL / Copiar como cURL e um histórico de requisições.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Margem do Git:&lt;/b&gt; arquivos modificados mostram marcadores de linhas alteradas diretamente na margem do editor.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Noter&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;code&gt;Ctrl+Alt+N&lt;/code&gt; (ou a fileira de ícones, ou &lt;b&gt;Ferramentas &amp;gt; Noter — Meeting Thinkpad&lt;/b&gt;) alterna o Noter: abre a aba e, se pressionado de novo com a aba em foco, fecha-a. O Noter é um espaço de trabalho de reuniões com dois painéis (lista de notas à esquerda, editor à direita). Totalmente local — as notas ficam em &lt;code&gt;~/Documents/Notepatra/Noter/&lt;/code&gt;, sem contas e sem bots.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;+ Noter&lt;/b&gt; (ou &lt;code&gt;Ctrl+Alt+M&lt;/code&gt;) cria uma nota. Uma pequena barra de ferramentas no topo insere os cabeçalhos de seção &lt;b&gt;Action Items&lt;/b&gt; / &lt;b&gt;What I plan&lt;/b&gt; / &lt;b&gt;To-dos&lt;/b&gt; e marcadores com caixa de seleção; clique em uma caixa de seleção para marcá-la como concluída e riscar a linha.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Extract&lt;/b&gt; (botão no rodapé ou &lt;code&gt;Ctrl+Alt+E&lt;/code&gt;) executa o back-end de IA configurado sobre a nota e retorna um &lt;b&gt;resumo&lt;/b&gt; curto, além de &lt;b&gt;itens de ação, decisões, perguntas e riscos&lt;/b&gt;. Uma ação que menciona um horário (&quot;publicar a compilação amanhã às 10h&quot;) volta com essa data/hora já preenchida.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Lembretes:&lt;/b&gt; clique com o botão direito em uma nota para definir um lembrete, ou agende itens de ação diretamente do Extract (cada um com seletor de calendário + hora). Todo lembrete aparece na seção central &lt;b&gt;Reminders&lt;/b&gt; da barra lateral, agrupado em &lt;i&gt;Overdue / Today / This week / Later&lt;/i&gt; — clique para abrir a nota, no lápis para mudar o horário, no ✕ para excluir. As notificações da área de trabalho disparam no horário marcado sempre que o Notepatra está em execução — a aba do Noter não precisa estar aberta. Lembretes que vencem com o Notepatra fechado chegam como uma única notificação de recuperação na próxima abertura. Executar o Extract de novo sinaliza os itens já agendados para que você não receba duplicatas.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Atalhos do Noter&lt;/b&gt; (ativos enquanto a aba do Noter tem o foco): &lt;code&gt;Ctrl+Alt+M&lt;/code&gt; nova nota, &lt;code&gt;Ctrl+Alt+J&lt;/code&gt; ir para a caixa de pesquisa de notas (troca rápida entre notas), &lt;code&gt;Ctrl+Alt+E&lt;/code&gt; Extract, &lt;code&gt;Ctrl+Alt+T&lt;/code&gt; ir para a seção Reminders na barra lateral, &lt;code&gt;Ctrl+Alt+B&lt;/code&gt; mostrar/ocultar a barra lateral, &lt;code&gt;Ctrl+Alt+P&lt;/code&gt; abrir a nota atual em uma janela própria, &lt;code&gt;F4&lt;/code&gt; alternar a caixa de seleção na linha atual. &lt;code&gt;Ctrl+Alt+N&lt;/code&gt; alterna a própria aba do Noter de qualquer lugar.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Gerador de senhas&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;A fileira de ícones (ao lado de &lt;b&gt;IA&lt;/b&gt;) ou &lt;b&gt;Ferramentas &amp;gt; Gerador de senhas — Senhas / Frases secretas / Chaves SSH&lt;/b&gt; o alterna: pressionar de novo com a aba em foco a fecha. Ele funciona totalmente offline — não há download de lista de palavras, nenhuma chamada de rede e nenhum back-end.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Três páginas&lt;/b&gt;, escolhidas na barra à esquerda com &lt;code&gt;Alt+1&lt;/code&gt;, &lt;code&gt;Alt+2&lt;/code&gt; e &lt;code&gt;Alt+3&lt;/code&gt;. &lt;i&gt;Senha&lt;/i&gt; sorteia caracteres individuais de a-z, A-Z, 0-9 e um conjunto de símbolos seguro para o shell (aspas, barra invertida, crase e barra vertical ficam de fora para que a senha sobreviva a ser colada em uma linha de comando, um arquivo YAML ou uma string de conexão); você pode adicionar seus próprios caracteres, excluir os parecidos &lt;code&gt;0 O 1 l I&lt;/code&gt; e exigir pelo menos um caractere de cada conjunto. &lt;i&gt;Frase secreta&lt;/i&gt; junta palavras de uma lista integrada de 2.048 palavras, então cada palavra vale exatamente 11 bits.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Chave SSH.&lt;/b&gt; Gera um par OpenSSH — Ed25519 (recomendado), ECDSA P-256 / P-384, RSA 3072 / 4096 ou RSA 2048 (legado) — com uma frase secreta opcional que criptografa a chave privada do mesmo jeito que o &lt;code&gt;ssh-keygen&lt;/code&gt;. O comentário fica &lt;b&gt;vazio&lt;/b&gt; de propósito: o &lt;code&gt;ssh-keygen&lt;/code&gt; colocaria &lt;code&gt;user@host&lt;/code&gt; ali, o que copia seu nome de usuário e o nome da máquina para todo &lt;code&gt;authorized_keys&lt;/code&gt; em que a chave for colada. A linha pública e sua impressão digital SHA256 aparecem na hora; a chave privada fica oculta até você marcar &lt;b&gt;Mostrar chave privada&lt;/b&gt;. &lt;b&gt;Salvar chave privada…&lt;/b&gt; define o arquivo como &lt;code&gt;0600&lt;/code&gt; antes de gravar, recusa sobrescrever e grava o &lt;code&gt;.pub&lt;/code&gt; ao lado. A geração acontece fora da thread da interface, então uma RSA-4096 leva alguns segundos sem congelar a janela.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;O número de bits é o real.&lt;/b&gt; É o logaritmo de base 2 de quantos valores distintos as configurações atuais podem produzir, não um palpite sobre quão complicado o resultado parece. Marcar &lt;b&gt;Pelo menos um de cada conjunto&lt;/b&gt; faz o número cair um pouco — isso está correto, porque a garantia exclui toda senha que deixa de fora algum conjunto.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Nada é armazenado.&lt;/b&gt; A aba não é um editor, então nada do que ela mostra é gravado em &lt;code&gt;session.json&lt;/code&gt;, enviado a um back-end de IA ou legível por um cliente MCP conectado. Nada chega ao disco a menos que você escolha &lt;b&gt;Salvar chave privada…&lt;/b&gt;. &lt;b&gt;Copiar&lt;/b&gt; coloca o valor na área de transferência do sistema e o retira após 30 segundos, a menos que você copie outra coisa nesse meio-tempo — essa limpeza vale para a chave privada, não para a pública. Use &lt;b&gt;Inserir no editor&lt;/b&gt; ou &lt;b&gt;Abrir em nova aba&lt;/b&gt; quando quiser o valor em um arquivo.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;A aleatoriedade&lt;/b&gt; vem da fonte aleatória do sistema operacional, pelo núcleo em Rust, tanto para senhas quanto para frases secretas e chaves.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Painel de pré-visualização&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Exibir &amp;gt; Painel de pré-visualização&lt;/b&gt; (&lt;code&gt;%7&lt;/code&gt;, ou &lt;b&gt;Visualizar&lt;/b&gt; na fileira de ícones) abre um painel ao lado do editor que renderiza a aba atual e acompanha você ao trocar de aba.&lt;/li&gt;
&lt;li&gt;As abas &lt;b&gt;Markdown&lt;/b&gt; e &lt;b&gt;HTML&lt;/b&gt; são renderizadas ao vivo enquanto você digita.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Renderização de HTML:&lt;/b&gt; a compilação Lite e todas as compilações para macOS usam renderização básica (HTML mais antigo e uma pequena parte do CSS, sem scripts); o cabeçalho então diz &lt;b&gt;Pré-visualização HTML (básica)&lt;/b&gt;. A compilação Full no Linux e no Windows usa um mecanismo de navegador com scripts desligados e nada carregado da rede, e volta para a renderização básica em arquivos acima de cerca de 1,5 MB. Uma linha abaixo do cabeçalho diz qual delas você está vendo.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Abrir no navegador&lt;/b&gt; no cabeçalho do painel (somente abas HTML) abre o arquivo salvo no navegador padrão, que mostra a página real. Ele mostra a última versão salva, então salve antes; uma aba sem título precisa ser salva antes de poder ser aberta.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Notebooks Jupyter&lt;/b&gt; (&lt;code&gt;.ipynb&lt;/code&gt;) aparecem somente para leitura: células de markdown e de código com as saídas salvas.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Notebooks SQL:&lt;/b&gt; um arquivo SQL dividido em linhas &lt;code&gt;-- %%&lt;/code&gt; vira uma lista de células. Escolha uma conexão salva e clique em &lt;b&gt;Executar&lt;/b&gt; em uma célula, em &lt;b&gt;Executar tudo&lt;/b&gt;, ou pressione &lt;code&gt;%8&lt;/code&gt; no editor para executar a célula sob o cursor. As células são executadas uma de cada vez.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Analista de dados&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;Um modo do painel da IA: abra o painel (&lt;code&gt;%3&lt;/code&gt;) e escolha &lt;b&gt;Dados&lt;/b&gt;. Pergunte sobre seus dados em palavras simples; o assistente consulta arquivos CSV e suas conexões de banco de dados salvas e desenha gráficos no próprio chat.&lt;/li&gt;
&lt;li&gt;O modo Dados precisa de pelo menos uma conexão salva. Adicione uma com &lt;b&gt;Gerenciar conexões…&lt;/b&gt; na linha Dados: SQLite, PostgreSQL, MySQL ou SQL Server, além do DuckDB na compilação Full.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Diagrama&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Ferramentas &amp;gt; Diagrama — Fluxo / ER / Sistema (.npd)&lt;/b&gt; (ou &lt;b&gt;Diagrama&lt;/b&gt; na fileira de ícones) alterna uma aba de Diagrama: texto &lt;code&gt;.npd&lt;/code&gt; de um lado, uma tela de desenho ao vivo do outro.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Novo&lt;/b&gt; começa de um modelo de Fluxograma, Diagrama ER ou Projeto de sistema. &lt;b&gt;Gerar com IA&lt;/b&gt; transforma uma descrição em &lt;code&gt;.npd&lt;/code&gt;, que você revisa antes de ser inserido; &lt;b&gt;Importar Mermaid&lt;/b&gt; converte um fluxograma Mermaid colado.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Exportar&lt;/b&gt; grava PNG, JPEG ou PDF, além de SVG e HTML quando a compilação inclui o Qt SVG.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Sidecar MCP (notepatra-mcp)&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;code&gt;notepatra-mcp&lt;/code&gt; é um programa separado e opcional que permite que o Claude Desktop, o Claude Code e outros clientes MCP vejam suas abas abertas, pesquisem, leiam notas do Noter e, com a sua aprovação, editem e salvem.&lt;/li&gt;
&lt;li&gt;Instale-o com &lt;code&gt;cargo install notepatra-mcp&lt;/code&gt; ou pela página de versões e registre-o no seu cliente usando a opção &lt;code&gt;--socket&lt;/code&gt; para que ele converse com o editor em execução.&lt;/li&gt;
&lt;li&gt;É apenas local: o cliente o inicia via stdio e ele alcança o Notepatra por um socket local por usuário (um named pipe no Windows).&lt;/li&gt;
&lt;li&gt;Toda gravação mostra um cartão &lt;b&gt;Aprovar / Negar&lt;/b&gt; dentro do Notepatra e é negada automaticamente se você não responder. Arquivos de credenciais (chaves SSH, &lt;code&gt;.env&lt;/code&gt;, &lt;code&gt;*.pem&lt;/code&gt; e semelhantes) nunca podem ser lidos por ele.&lt;/li&gt;
&lt;li&gt;Trechos de configuração para cada cliente: &lt;a href=&quot;https://notepatra.org/mcp.html&quot;&gt;notepatra.org/mcp.html&lt;/a&gt;.&lt;/li&gt;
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
        <translation type="vanished">&lt;h2&gt;Ferramentas, utilitários e painéis&lt;/h2&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Ferramentas de Markdown:&lt;/b&gt; convertem seleções em listas, tabelas, títulos, links e blocos de código.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Visualizador hexadecimal:&lt;/b&gt; abre um arquivo salvo na visualização hexadecimal.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Ferramentas de hash:&lt;/b&gt; MD5, SHA-1, SHA-256 e SHA-512 estão disponíveis em &lt;b&gt;Ferramentas&lt;/b&gt;.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Ferramentas Base64:&lt;/b&gt; codifique ou decodifique o texto selecionado diretamente pelo menu &lt;b&gt;Ferramentas&lt;/b&gt;.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Ferramentas de medição:&lt;/b&gt; &lt;b&gt;Ferramentas &amp;gt; Medição&lt;/b&gt; permite ligar ou desligar as réguas do documento e uma mira de medição em pixels quando você precisar.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Ferramentas de codificação:&lt;/b&gt; UTF-8, BOM, UTF-16, codificações legadas e conversão de fim de linha estão integradas ao fluxo da barra de menus.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Macros:&lt;/b&gt; grave e reproduza ações do editor pelo menu &lt;b&gt;Macro&lt;/b&gt;.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Plugins:&lt;/b&gt; os painéis de formatação integrados ficam no menu Ferramentas; o menu Plugins lista os plugins compatíveis que você instalar.&lt;/li&gt;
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
        <translation>&lt;h2&gt;Comportamento de linguagens e analisadores léxicos&lt;/h2&gt;
&lt;ul&gt;
&lt;li&gt;A detecção de linguagem segue as extensões de arquivo sempre que possível, mas você pode substituí-la a qualquer momento pelo menu &lt;b&gt;Linguagem&lt;/b&gt;.&lt;/li&gt;
&lt;li&gt;Se um arquivo usa uma extensão incomum, defina a linguagem manualmente uma vez e trabalhe imediatamente com o analisador léxico, o recolhimento e o realce de palavras-chave corretos.&lt;/li&gt;
&lt;li&gt;O mesmo estilo de linguagem e tema deve ficar consistente nas compilações para Linux, Windows, macOS e Linux ARM.&lt;/li&gt;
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
        <translation>&lt;h2&gt;Atalhos úteis&lt;/h2&gt;
&lt;ul&gt;
&lt;li&gt;&lt;code&gt;Ctrl+N&lt;/code&gt; novo arquivo, &lt;code&gt;Ctrl+O&lt;/code&gt; abrir, &lt;code&gt;Ctrl+S&lt;/code&gt; salvar, &lt;code&gt;Ctrl+W&lt;/code&gt; fechar aba&lt;/li&gt;
&lt;li&gt;&lt;code&gt;Ctrl+F&lt;/code&gt; localizar, &lt;code&gt;%4&lt;/code&gt; substituir, &lt;code&gt;Ctrl+Shift+F&lt;/code&gt; localizar em arquivos, &lt;code&gt;Ctrl+G&lt;/code&gt; ir para a linha&lt;/li&gt;
&lt;li&gt;&lt;code&gt;%3&lt;/code&gt; Assistente de IA, &lt;code&gt;%5&lt;/code&gt; Terminal, &lt;code&gt;Ctrl+Shift+R&lt;/code&gt; Cliente REST, &lt;code&gt;%9&lt;/code&gt; Enviar requisição (.http), &lt;code&gt;Ctrl+Shift+E&lt;/code&gt; Espaço de trabalho&lt;/li&gt;
&lt;li&gt;&lt;code&gt;Ctrl+Alt+N&lt;/code&gt; alternar o Noter, &lt;code&gt;Ctrl+Alt+M&lt;/code&gt; nova nota no Noter (lista completa de atalhos do Noter na seção Noter acima)&lt;/li&gt;
&lt;li&gt;&lt;code&gt;%6&lt;/code&gt; tela cheia, &lt;code&gt;Ctrl+=&lt;/code&gt; / &lt;code&gt;Ctrl+-&lt;/code&gt; zoom, &lt;code&gt;Ctrl+0&lt;/code&gt; redefinir zoom&lt;/li&gt;
&lt;/ul&gt;

</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>&lt;h2&gt;Practical Tip&lt;/h2&gt;
&lt;p&gt;If you are unsure where a feature lives, first check the &lt;b&gt;Help&lt;/b&gt; menu for this guide and the shortcut list. Then use the icon row for the main workflows and the &lt;b&gt;Tools&lt;/b&gt; and &lt;b&gt;Utilities&lt;/b&gt; menus for the deeper editing and utility commands.&lt;/p&gt;
</source>
        <translation>&lt;h2&gt;Dica prática&lt;/h2&gt;
&lt;p&gt;Se não souber onde fica um recurso, consulte primeiro o menu &lt;b&gt;Ajuda&lt;/b&gt; para ver este guia e a lista de atalhos. Depois use a fileira de ícones para os principais fluxos de trabalho e os menus &lt;b&gt;Ferramentas&lt;/b&gt; e &lt;b&gt;Utilitários&lt;/b&gt; para os comandos mais avançados de edição e utilidades.&lt;/p&gt;
</translation>
    </message>
    <message>
        <location line="+265"/>
        <source>Toggle File Explorer · visible inside the AI dock when on (Ctrl+Shift+E)</source>
        <translation>Alternar o Explorador de arquivos · visível dentro do painel da IA quando ativado (Ctrl+Shift+E)</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>FILES</source>
        <translation>ARQUIVOS</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Click to toggle file explorer</source>
        <translation>Clique para alternar o explorador de arquivos</translation>
    </message>
    <message>
        <location line="+95"/>
        <source>Coding Mode — open something to work on</source>
        <translation>Modo Programação — abra algo para trabalhar</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&lt;b&gt;Coding Mode&lt;/b&gt; works best with a folder or file open so the AI can read, edit, and run git operations against real workspace files.</source>
        <translation>O &lt;b&gt;modo Programação&lt;/b&gt; funciona melhor com uma pasta ou arquivo aberto, para que a IA possa ler, editar e executar operações do git nos arquivos reais do espaço de trabalho.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Pick one — you can always change later:</source>
        <translation>Escolha uma opção — você pode mudar depois:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open Folder…</source>
        <translation>Abrir pasta…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Open File…</source>
        <translation>Abrir arquivo…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Skip — continue without a workspace</source>
        <translation>Pular — continuar sem espaço de trabalho</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Open Folder as Workspace</source>
        <translation>Abrir pasta como espaço de trabalho</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Open File(s)</source>
        <translation>Abrir arquivo(s)</translation>
    </message>
    <message>
        <location line="+2243"/>
        <location line="+27"/>
        <source>Save failed</source>
        <translation>Falha ao salvar</translation>
    </message>
    <message>
        <location filename="../src/save_report.h" line="+44"/>
        <source>Could not write to:

%1</source>
        <translation>Não foi possível gravar em:

%1</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="-1955"/>
        <source>Restoring session...</source>
        <translation>Restaurando a sessão...</translation>
    </message>
    <message>
        <location line="+1639"/>
        <source>Could not open: %1 (not found or not a file)</source>
        <translation>Não foi possível abrir: %1 (não encontrado ou não é um arquivo)</translation>
    </message>
    <message>
        <source>Could not write to:

%1

The file may be read-only, locked by another application, or you may lack write permission.</source>
        <translation type="vanished">Não foi possível gravar em:

%1

O arquivo pode ser somente leitura, estar bloqueado por outro aplicativo, ou você pode não ter permissão de gravação.</translation>
    </message>
    <message>
        <location line="+374"/>
        <source>Save As</source>
        <translation>Salvar como</translation>
    </message>
    <message>
        <source>Could not write to:

%1

The path may be invalid, the target drive read-only, or you may lack write permission.</source>
        <translation type="vanished">Não foi possível gravar em:

%1

O caminho pode ser inválido, a unidade de destino somente leitura, ou você pode não ter permissão de gravação.</translation>
    </message>
    <message>
        <location line="+70"/>
        <location line="+55"/>
        <source>Save</source>
        <translation>Salvar</translation>
    </message>
    <message>
        <location line="-54"/>
        <location line="+55"/>
        <source>Save changes to %1?</source>
        <translation>Salvar as alterações em %1?</translation>
    </message>
    <message>
        <source>Could not write to:

%1

Close cancelled — your edits are still in the tab.</source>
        <translation type="vanished">Não foi possível gravar em:

%1

Fechamento cancelado — suas edições continuam na aba.</translation>
    </message>
    <message>
        <location line="-39"/>
        <source>Save File</source>
        <translation>Salvar arquivo</translation>
    </message>
    <message>
        <source>Could not write to:

%1

Close cancelled.</source>
        <translation type="vanished">Não foi possível gravar em:

%1

Fechamento cancelado.</translation>
    </message>
    <message>
        <location line="+202"/>
        <location line="+16"/>
        <location line="+5"/>
        <source>Rename</source>
        <translation>Renomear</translation>
    </message>
    <message>
        <location line="-20"/>
        <source>New filename:</source>
        <translation>Novo nome do arquivo:</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>&quot;%1&quot; is not a valid file name. A name cannot contain a path separator.</source>
        <translation>&quot;%1&quot; não é um nome de arquivo válido. Um nome não pode conter separador de caminho.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>A file named &quot;%1&quot; already exists in this folder.

Nothing was renamed.</source>
        <translation>Já existe um arquivo chamado &quot;%1&quot; nesta pasta.

Nada foi renomeado.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Rename failed</source>
        <translation>Falha ao renomear</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not rename &quot;%1&quot; to &quot;%2&quot;.

%3</source>
        <translation>Não foi possível renomear &quot;%1&quot; para &quot;%2&quot;.

%3</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>&amp;File</source>
        <translation>&amp;Arquivo</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;New</source>
        <translation>&amp;Novo</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Open...</source>
        <translation>&amp;Abrir...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Open</source>
        <translation>Abrir</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>All Files (*)</source>
        <comment>file dialog filter: translate the words only; keep (*) and add no other ASCII parentheses</comment>
        <translation>Todos os arquivos (*)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open Folder as Workspace...</source>
        <translation>Abrir pasta como espaço de trabalho...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open Folder</source>
        <translation>Abrir pasta</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Reload from Disk</source>
        <translation>Recarregar do disco</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&amp;Save</source>
        <translation>&amp;Salvar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save &amp;As...</source>
        <translation>Salvar &amp;como...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save a Copy As...</source>
        <translation>Salvar uma cópia como...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Save a Copy As</source>
        <translation>Salvar uma cópia como</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Save All</source>
        <translation>Salvar tudo</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Rename...</source>
        <translation>Renomear...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&amp;Close</source>
        <translation>&amp;Fechar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close All</source>
        <translation>Fechar tudo</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close All BUT This</source>
        <translation>Fechar todas, EXCETO esta</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Close All to the Left</source>
        <translation>Fechar todas à esquerda</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Close All to the Right</source>
        <translation>Fechar todas à direita</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&amp;Print...</source>
        <translation>Im&amp;primir...</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Recent &amp;Files</source>
        <translation>Arquivos &amp;recentes</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>E&amp;xit</source>
        <translation>Sa&amp;ir</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&amp;Edit</source>
        <translation>&amp;Editar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Undo</source>
        <translation>&amp;Desfazer</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Redo</source>
        <translation>&amp;Refazer</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Cu&amp;t</source>
        <translation>Recor&amp;tar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Copy</source>
        <translation>&amp;Copiar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Paste</source>
        <translation>C&amp;olar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Delete</source>
        <translation>E&amp;xcluir</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Select &amp;All</source>
        <translation>Selecion&amp;ar tudo</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy to Clipboard</source>
        <translation>Copiar para a área de transferência</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy Full Path</source>
        <translation>Copiar caminho completo</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy Filename</source>
        <translation>Copiar nome do arquivo</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy Directory</source>
        <translation>Copiar diretório</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Convert Case to</source>
        <translation>Converter maiúsculas/minúsculas para</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;UPPERCASE</source>
        <translation>MAIÚSC&amp;ULAS</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&amp;lowercase</source>
        <translation>minúscu&amp;las</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&amp;Proper Case</source>
        <translation>I&amp;niciais Maiúsculas</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&amp;Sentence case</source>
        <translation>Tipo &amp;frase</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&amp;iNVERT cASE</source>
        <translation>&amp;iNVERTER mAIÚSCULAS/mINÚSCULAS</translation>
    </message>
    <message>
        <source>Line Opera&amp;tions</source>
        <translation type="vanished">Operações de &amp;linha</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>&amp;Duplicate Current Line</source>
        <translation>D&amp;uplicar linha atual</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>D&amp;elete Current Line</source>
        <translation>&amp;Excluir linha atual</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Move Line &amp;Up</source>
        <translation>Mover linha para &amp;cima</translation>
    </message>
    <message>
        <source>Move Line &amp;Down</source>
        <translation type="vanished">Mover linha para &amp;baixo</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Sort Lexicographically &amp;Ascending</source>
        <translation>&amp;Ordenar lexicograficamente (crescente)</translation>
    </message>
    <message>
        <source>Sort Lexicographically &amp;Descending</source>
        <translation type="vanished">Ordenar lexicograficamente (&amp;decrescente)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Sort as &amp;Integers Ascending</source>
        <translation>Ordenar como &amp;inteiros (crescente)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Sort as Integers Descending</source>
        <translation>Ordenar como inteiros (decrescente)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Sort by &amp;Length Ascending</source>
        <translation>Ordenar por &amp;tamanho (crescente)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Sort by Length Descending</source>
        <translation>Ordenar por tamanho (decrescente)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&amp;Remove Duplicate Lines</source>
        <translation>&amp;Remover linhas duplicadas</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Remove Consecutive Duplicate Lines</source>
        <translation>Remover linhas duplicadas consecutivas</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Remove Empty Lines</source>
        <translation>Remover linhas vazias</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Remove Blank Lines</source>
        <translation>Remover linhas em branco</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>&amp;Join Lines</source>
        <translation>&amp;Juntar linhas</translation>
    </message>
    <message>
        <source>&amp;Reverse Line Order</source>
        <translation type="vanished">In&amp;verter a ordem das linhas</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Comment/Uncomment</source>
        <translation>Comentar/remover comentário</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle &amp;Line Comment</source>
        <translation>Alternar comentário de &amp;linha</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Toggle &amp;Block Comment</source>
        <translation>Alternar comentário de &amp;bloco</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>&amp;Comment Line</source>
        <translation>Comentar l&amp;inha</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&amp;Uncomment Line</source>
        <translation>Remo&amp;ver comentário da linha</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Co&amp;mment Block</source>
        <translation>Co&amp;mentar bloco</translation>
    </message>
    <message>
        <source>Un&amp;comment Block</source>
        <translation type="vanished">Remover com&amp;entário do bloco</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Blank Operations</source>
        <translation>Operações com espaços</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Trim &amp;Trailing Space</source>
        <translation>Aparar espaços &amp;finais</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Trim &amp;Leading Space</source>
        <translation>Aparar espaços &amp;iniciais</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Trim &amp;Both</source>
        <translation>Aparar &amp;ambos</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>TAB to &amp;Space</source>
        <translation>TAB para e&amp;spaço</translation>
    </message>
    <message>
        <source>Space to TA&amp;B</source>
        <translation type="vanished">Espaço para TA&amp;B</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>EOL Conversion</source>
        <translation>Conversão de fim de linha</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Insert</source>
        <translation>Inserir</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Date &amp;Time (short)  — 2026-04-20 13:45</source>
        <translation>Da&amp;ta e hora (curta)  — 2026-04-20 13:45</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&amp;Date (yyyy-MM-dd)</source>
        <translation>&amp;Data (yyyy-MM-dd)</translation>
    </message>
    <message>
        <source>Date (long)  — April 20, 2026</source>
        <translation type="vanished">Data (longa)  — April 20, 2026</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>T&amp;ime (HH:mm:ss)</source>
        <translation>&amp;Hora (HH:mm:ss)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>ISO 8601 timestamp</source>
        <translation>Carimbo de data/hora ISO 8601</translation>
    </message>
    <message>
        <location line="+77"/>
        <source>&amp;Search</source>
        <translation>Pe&amp;squisar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Find...</source>
        <translation>&amp;Localizar...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find in Files...</source>
        <translation>Localizar em arquivos...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find &amp;Next</source>
        <translation>Localizar &amp;próximo</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Find &amp;Previous</source>
        <translation>Localizar &amp;anterior</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&amp;Replace...</source>
        <translation>Substitui&amp;r...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Mark...</source>
        <translation>&amp;Marcar...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&amp;Go to Line...</source>
        <translation>&amp;Ir para a linha...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Go to Matching &amp;Brace</source>
        <translation>Ir para a &amp;chave correspondente</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Bookmarks</source>
        <translation>Marcadores</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle Bookmark</source>
        <translation>Alternar marcador</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Next Bookmark</source>
        <translation>Próximo marcador</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Previous Bookmark</source>
        <translation>Marcador anterior</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Clear All Bookmarks</source>
        <translation>Limpar todos os marcadores</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&amp;View</source>
        <translation>Exi&amp;bir</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Always on Top</source>
        <translation>Sempre visível</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Toggle Full-Screen Mode</source>
        <translation>Alternar modo de tela cheia</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Preview Pane</source>
        <translation>Painel de pré-visualização</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>Run SQL Cell</source>
        <translation>Executar célula SQL</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Run SQL Cell and Advance</source>
        <translation>Executar célula SQL e avançar</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>Show Symbol</source>
        <translation>Mostrar símbolo</translation>
    </message>
    <message>
        <location line="+38"/>
        <source>Show Space and Tab</source>
        <translation>Mostrar espaços e tabulações</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show End of Line</source>
        <translation>Mostrar fim de linha</translation>
    </message>
    <message>
        <source>Show Non-Printing Characters</source>
        <translation type="vanished">Mostrar caracteres não imprimíveis</translation>
    </message>
    <message>
        <source>Reveal invisible Unicode characters such as ZWSP, NBSP and bidirectional controls</source>
        <translation type="vanished">Revelar caracteres Unicode invisíveis, como ZWSP, NBSP e controles bidirecionais</translation>
    </message>
    <message>
        <source>Show Control Characters &amp;&amp; Unicode EOL</source>
        <translation type="vanished">Mostrar caracteres de controle &amp;&amp; fim de linha Unicode</translation>
    </message>
    <message>
        <source>Reveal C0/C1 control characters and NEL, LS and PS</source>
        <translation type="vanished">Revelar caracteres de controle C0/C1 e NEL, LS e PS</translation>
    </message>
    <message>
        <source>Show Every Other Invisible Character</source>
        <translation type="vanished">Mostrar todos os outros caracteres invisíveis</translation>
    </message>
    <message>
        <source>Everything Notepad++&apos;s tables miss: variation selectors, tag characters, Hangul fillers and the rest of Unicode&apos;s format category</source>
        <translation type="vanished">Tudo o que as tabelas do Notepad++ deixam passar: seletores de variação, caracteres de tag, preenchedores Hangul e o resto da categoria de formatação do Unicode</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Show All Characters</source>
        <translation>Mostrar todos os caracteres</translation>
    </message>
    <message>
        <source>Non-Printing Character Display</source>
        <translation type="vanished">Exibição de caracteres não imprimíveis</translation>
    </message>
    <message>
        <source>Abbreviation</source>
        <translation type="vanished">Abreviação</translation>
    </message>
    <message>
        <location line="+38"/>
        <source>Draw U+200B as &quot;ZWSP&quot;</source>
        <translation>Desenhar U+200B como &quot;ZWSP&quot;</translation>
    </message>
    <message>
        <source>Codepoint</source>
        <translation type="vanished">Ponto de código</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Draw U+200B as &quot;U+200B&quot;</source>
        <translation>Desenhar U+200B como &quot;U+200B&quot;</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Show Indent Guide</source>
        <translation>Mostrar guia de recuo</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Show Wrap Symbol</source>
        <translation>Mostrar símbolo de quebra de linha</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Zoom</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Zoom</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Zoom In</source>
        <translation>Ampliar</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Zoom Out</source>
        <translation>Reduzir</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Restore Default Zoom</source>
        <translation>Restaurar zoom padrão</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Word Wrap</source>
        <translation>Quebra de linha automática</translation>
    </message>
    <message>
        <location line="+26"/>
        <location line="+1"/>
        <source>Fold All</source>
        <translation>Recolher tudo</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Unfold All</source>
        <translation>Expandir tudo</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Summary...</source>
        <translation>Resumo...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Summary</source>
        <translation>Resumo</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Path: %1
Lines: %2
Length: %3
Language: %4
Encoding: %5
EOL: %6</source>
        <translation>Caminho: %1
Linhas: %2
Comprimento: %3
Linguagem: %4
Codificação: %5
Fim de linha: %6</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>(unsaved)</source>
        <translation>(não salvo)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Folder as Workspace</source>
        <translation>Pasta como espaço de trabalho</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Folder as Workspace requires Coding mode in the AI dock.</source>
        <translation>Pasta como espaço de trabalho requer o modo Programação no painel da IA.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Function List</source>
        <translation>Lista de funções</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>&amp;Tools</source>
        <translation>Ferramen&amp;tas</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>AI</source>
        <translation>IA</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Dock AI Assistant on Right</source>
        <translation>Assistente de IA à direita</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Toggle the AI Assistant as a right-side panel — 3-column layout with file tree on left, editor in middle.</source>
        <translation>Alternar o Assistente de IA como painel à direita — layout de 3 colunas com a árvore de arquivos à esquerda e o editor no meio.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>AI Assistant</source>
        <translation>Assistente de IA</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Toggle the AI Assistant dock (right side). Persistent chat that sees all your open files + workspace. Configure backends in Settings → Preferences → AI.</source>
        <translation>Alternar o painel do Assistente de IA (lado direito). Chat persistente que vê todos os seus arquivos abertos + o espaço de trabalho. Configure os back-ends em Configurações → Preferências → IA.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>AI Interaction Log…</source>
        <translation>Log de interações com a IA…</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Audit every request/response sent to cloud or local LLMs in the last 7 days. SQLite-backed, credential-scrubbed, opt-out-able.</source>
        <translation>Auditar cada requisição/resposta enviada a LLMs na nuvem ou locais nos últimos 7 dias. Armazenado em SQLite, sem credenciais, pode ser desativado.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Search</source>
        <translation>Pesquisar</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Recursively search file names AND file contents across a folder tree, streamed to a clickable tree.</source>
        <translation>Pesquisar recursivamente nomes E conteúdos de arquivos em uma árvore de pastas, com resultados transmitidos para uma árvore clicável.</translation>
    </message>
    <message>
        <location line="-3"/>
        <location line="+45"/>
        <source>Project Search</source>
        <translation>Pesquisa no projeto</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Workflow</source>
        <translation>Fluxo de trabalho</translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+12"/>
        <source>Terminal</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Terminal</translation>
    </message>
    <message>
        <location line="-9"/>
        <source>Opens a terminal in a new tab.</source>
        <translation>Abre um terminal em uma nova aba.</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Markdown Converter</source>
        <translation>Conversor Markdown</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Selection → Markdown Table</source>
        <translation>Seleção → Tabela Markdown</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Selection → Markdown List</source>
        <translation>Seleção → Lista Markdown</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Selection → Markdown Code Block</source>
        <translation>Seleção → Bloco de código Markdown</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Selection → Bold</source>
        <translation>Seleção → Negrito</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Selection → Italic</source>
        <translation>Seleção → Itálico</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Selection → Link</source>
        <translation>Seleção → Link</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Selection → Heading</source>
        <translation>Seleção → Título</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>HTML → Markdown (strip tags)</source>
        <translation>HTML → Markdown (remover tags)</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>REST Client (.http)</source>
        <translation>Cliente REST (.http)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Opens REST client in a new tab. Select HTTP request first.</source>
        <translation>Abre o cliente REST em uma nova aba. Selecione uma requisição HTTP antes.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>REST Client</source>
        <translation>Cliente REST</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Send Request</source>
        <translation>Enviar requisição</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Send the request under the caret in a .http or .rest file to the REST Client.</source>
        <translation>Enviar ao Cliente REST a requisição sob o cursor em um arquivo .http ou .rest.</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>Noter — Meeting Thinkpad (toggle)</source>
        <translation>Noter — Meeting Thinkpad (alternar)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Toggle Noter — meeting notes with AI Extract (summary + action items) and reminders that fire while Notepatra is running. New note: Ctrl+Alt+M.</source>
        <translation>Alternar o Noter — notas de reunião com Extract por IA (resumo + itens de ação) e lembretes que disparam enquanto o Notepatra está em execução. Nova nota: Ctrl+Alt+M.</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Diagram — Flow / ER / System (.npd)</source>
        <translation>Diagrama — Fluxo / ER / Sistema (.npd)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Author flow charts, ER diagrams and system designs in .npd text with a live canvas preview, AI generation, and PNG/SVG/PDF/HTML export.</source>
        <translation>Crie fluxogramas, diagramas ER e projetos de sistema em texto .npd com pré-visualização ao vivo na tela de desenho, geração por IA e exportação em PNG/SVG/PDF/HTML.</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>Password Generator — Passwords / Passphrases / SSH keys</source>
        <translation>Gerador de senhas — Senhas / Frases secretas / Chaves SSH</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Generate random passwords, word passphrases or SSH key pairs (Ed25519, ECDSA, RSA) from the OS random source, with a live entropy readout. Nothing is written to disk until you save a key, and the clipboard self-clears.</source>
        <translation>Gerar senhas aleatórias, frases secretas de palavras ou pares de chaves SSH (Ed25519, ECDSA, RSA) a partir da fonte aleatória do sistema operacional, com leitura de entropia ao vivo. Nada é gravado no disco até você salvar uma chave, e a área de transferência se limpa sozinha.</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>Hex Editor — View Binary</source>
        <translation>Editor hexadecimal — Ver binário</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Hex Editor</source>
        <translation>Editor hexadecimal</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Save the file first to view in hex mode.</source>
        <translation>Salve o arquivo primeiro para vê-lo no modo hexadecimal.</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>How AI Assistant Works...</source>
        <translation>Como o Assistente de IA funciona...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>AI Assistant — How It Works</source>
        <translation>Assistente de IA — Como funciona</translation>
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
        <translation type="vanished">ASSISTENTE DE IA (integração com o Ollama)

Pré-requisitos:
  1. Instale o Ollama:  curl -fsSL https://ollama.com/install.sh | sh
  2. Baixe um modelo:   ollama pull qwen3.5:9b
  3. Inicie o servidor: ollama serve

Uso:
  1. Selecione código no editor
  2. Abra o painel da IA:  Ctrl+Shift+A
  3. Clique em uma ação:
       Explicar      — explica o que o código faz
       Encontrar bugs — aponta problemas e sugere correções
       Refatorar     — reescreve o código de forma mais limpa
       Escrever testes — gera testes unitários
       Adicionar comentários — anota o código
       Gerar documentação — adiciona docstrings/JSDoc
       Otimizar      — melhorias de desempenho
       Traduzir      — converte para outra linguagem
  4. Ou digite qualquer prompt personalizado
  5. Clique em &apos;Inserir no cursor&apos; ou &apos;Substituir seleção&apos;

Modelos: qwen3.5:9b (padrão), llama3.2:3b, codellama:7b,
        deepseek-coder:6.7b, mistral:7b, phi3:mini

Todo o processamento é LOCAL. Nada sai da sua máquina.</translation>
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
        <translation>&lt;h2&gt;Fileira de ferramentas integradas&lt;/h2&gt;
&lt;h3&gt;Assistente de IA&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;Abre como um painel à direita e funciona com modelos locais (Ollama, llama.cpp) ou com um back-end na nuvem que você adiciona no painel da IA.&lt;/li&gt;
&lt;li&gt;Use-o para explicar código, encontrar bugs, refatorar, gerar testes, adicionar comentários, traduzir, otimizar e redigir documentação.&lt;/li&gt;
&lt;li&gt;O botão de clipe anexa arquivos de texto, imagens, PDFs e documentos do Office como contexto extra do prompt.&lt;/li&gt;
&lt;li&gt;O botão de microfone permite converter fala em texto quando a gravação local e a CLI &lt;code&gt;whisper&lt;/code&gt; estão disponíveis.&lt;/li&gt;
&lt;li&gt;O botão &lt;code&gt;Redefinir&lt;/code&gt; limpa o chat visível e o estado da sessão do assistente.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Log de interações com a IA:&lt;/b&gt; cada requisição e resposta a qualquer back-end de IA — local ou na nuvem, incluindo o Extract do Noter — é registrada por 7 dias em &lt;b&gt;Ferramentas &amp;gt; Log de interações com a IA…&lt;/b&gt;, uma tabela de auditoria navegável e sem credenciais. Vem ativado por padrão e pode ser desativado com &lt;b&gt;Registrar interações com a IA&lt;/b&gt; nessa janela.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Terminal&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;Abre uma aba de terminal integrado, normalmente no diretório do arquivo atual.&lt;/li&gt;
&lt;li&gt;Útil para comandos de compilação, git, gerenciadores de pacotes e trabalho rápido no shell.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Comparar&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;Abra comparações lado a lado de arquivos ou abas pela entrada Comparar.&lt;/li&gt;
&lt;li&gt;Os botões de navegação passam de uma diferença a outra, e &lt;code&gt;Comparar de novo&lt;/code&gt; recalcula o diff após alterações.&lt;/li&gt;
&lt;li&gt;Linhas modificadas e edições em nível de caractere são destacadas separadamente, para que você identifique tanto as linhas alteradas quanto os caracteres alterados.&lt;/li&gt;
&lt;li&gt;Use a opção de bloqueio para desbloquear os painéis, faça correções diretamente no modo de comparação e depois pressione &lt;code&gt;Comparar de novo&lt;/code&gt;.&lt;/li&gt;
&lt;li&gt;A barra de visão geral dá um mapa visual rápido de onde estão as diferenças no par de arquivos.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;JSON / HTML / SQL / Delimitadores&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Ferramentas JSON:&lt;/b&gt; formatar, minificar, corrigir JSON malformado, comparar a saída antes/depois e, opcionalmente, usar correção por IA local.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Ferramentas HTML:&lt;/b&gt; formatar e limpar conteúdo HTML em um painel de ferramentas dedicado.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Formatador SQL:&lt;/b&gt; formatação de SQL em maiúsculas/minúsculas e comparação antes/depois.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Ferramentas de delimitadores:&lt;/b&gt; correspondência de delimitadores e auxiliares de edição estrutural para limpar código.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;REST e Git&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Cliente REST:&lt;/b&gt; em um arquivo &lt;code&gt;.http&lt;/code&gt; / &lt;code&gt;.rest&lt;/code&gt;, &lt;code&gt;%9&lt;/code&gt; (Ferramentas &amp;gt; Enviar requisição) envia a requisição sob o cursor; &lt;code&gt;{{variables}}&lt;/code&gt;, ambientes de &lt;code&gt;http-client.env.json&lt;/code&gt;, Importar cURL / Copiar como cURL e um histórico de requisições.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Margem do Git:&lt;/b&gt; arquivos modificados mostram marcadores de linhas alteradas diretamente na margem do editor.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Noter&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;code&gt;Ctrl+Alt+N&lt;/code&gt; (ou a fileira de ícones, ou &lt;b&gt;Ferramentas &amp;gt; Noter — Meeting Thinkpad&lt;/b&gt;) alterna o Noter: abre a aba e, se pressionado de novo com a aba em foco, fecha-a. O Noter é um espaço de trabalho de reuniões com dois painéis (lista de notas à esquerda, editor à direita). Totalmente local — as notas ficam em &lt;code&gt;~/Documents/Notepatra/Noter/&lt;/code&gt;, sem contas e sem bots.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;+ Noter&lt;/b&gt; (ou &lt;code&gt;Ctrl+Alt+M&lt;/code&gt;) cria uma nota. Uma pequena barra de ferramentas no topo insere os cabeçalhos de seção &lt;b&gt;Action Items&lt;/b&gt; / &lt;b&gt;What I plan&lt;/b&gt; / &lt;b&gt;To-dos&lt;/b&gt; e marcadores com caixa de seleção; clique em uma caixa de seleção para marcá-la como concluída e riscar a linha.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Extract&lt;/b&gt; (botão no rodapé ou &lt;code&gt;Ctrl+Alt+E&lt;/code&gt;) executa o back-end de IA configurado sobre a nota e retorna um &lt;b&gt;resumo&lt;/b&gt; curto, além de &lt;b&gt;itens de ação, decisões, perguntas e riscos&lt;/b&gt;. Uma ação que menciona um horário (&quot;publicar a compilação amanhã às 10h&quot;) volta com essa data/hora já preenchida.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Lembretes:&lt;/b&gt; clique com o botão direito em uma nota para definir um lembrete, ou agende itens de ação diretamente do Extract (cada um com seletor de calendário + hora). Todo lembrete aparece na seção central &lt;b&gt;Reminders&lt;/b&gt; da barra lateral, agrupado em &lt;i&gt;Overdue / Today / This week / Later&lt;/i&gt; — clique para abrir a nota, no lápis para mudar o horário, no ✕ para excluir. As notificações da área de trabalho disparam no horário marcado sempre que o Notepatra está em execução — a aba do Noter não precisa estar aberta. Lembretes que vencem com o Notepatra fechado chegam como uma única notificação de recuperação na próxima abertura. Executar o Extract de novo sinaliza os itens já agendados para que você não receba duplicatas.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Atalhos do Noter&lt;/b&gt; (ativos enquanto a aba do Noter tem o foco): &lt;code&gt;Ctrl+Alt+M&lt;/code&gt; nova nota, &lt;code&gt;Ctrl+Alt+J&lt;/code&gt; ir para a caixa de pesquisa de notas (troca rápida entre notas), &lt;code&gt;Ctrl+Alt+E&lt;/code&gt; Extract, &lt;code&gt;Ctrl+Alt+T&lt;/code&gt; ir para a seção Reminders na barra lateral, &lt;code&gt;Ctrl+Alt+B&lt;/code&gt; mostrar/ocultar a barra lateral, &lt;code&gt;Ctrl+Alt+P&lt;/code&gt; abrir a nota atual em uma janela própria, &lt;code&gt;F4&lt;/code&gt; alternar a caixa de seleção na linha atual. &lt;code&gt;Ctrl+Alt+N&lt;/code&gt; alterna a própria aba do Noter de qualquer lugar.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Gerador de senhas&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;A fileira de ícones (ao lado de &lt;b&gt;IA&lt;/b&gt;) ou &lt;b&gt;Ferramentas &amp;gt; Gerador de senhas — Senhas / Frases secretas / Chaves SSH&lt;/b&gt; o alterna: pressionar de novo com a aba em foco a fecha. Ele funciona totalmente offline — não há download de lista de palavras, nenhuma chamada de rede e nenhum back-end.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Três páginas&lt;/b&gt;, escolhidas na barra à esquerda com &lt;code&gt;Alt+1&lt;/code&gt;, &lt;code&gt;Alt+2&lt;/code&gt; e &lt;code&gt;Alt+3&lt;/code&gt;. &lt;i&gt;Senha&lt;/i&gt; sorteia caracteres individuais de a-z, A-Z, 0-9 e um conjunto de símbolos seguro para o shell (aspas, barra invertida, crase e barra vertical ficam de fora para que a senha sobreviva a ser colada em uma linha de comando, um arquivo YAML ou uma string de conexão); você pode adicionar seus próprios caracteres, excluir os parecidos &lt;code&gt;0 O 1 l I&lt;/code&gt; e exigir pelo menos um caractere de cada conjunto. &lt;i&gt;Frase secreta&lt;/i&gt; junta palavras de uma lista integrada de 2.048 palavras, então cada palavra vale exatamente 11 bits.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Chave SSH.&lt;/b&gt; Gera um par OpenSSH — Ed25519 (recomendado), ECDSA P-256 / P-384, RSA 3072 / 4096 ou RSA 2048 (legado) — com uma frase secreta opcional que criptografa a chave privada do mesmo jeito que o &lt;code&gt;ssh-keygen&lt;/code&gt;. O comentário fica &lt;b&gt;vazio&lt;/b&gt; de propósito: o &lt;code&gt;ssh-keygen&lt;/code&gt; colocaria &lt;code&gt;user@host&lt;/code&gt; ali, o que copia seu nome de usuário e o nome da máquina para todo &lt;code&gt;authorized_keys&lt;/code&gt; em que a chave for colada. A linha pública e sua impressão digital SHA256 aparecem na hora; a chave privada fica oculta até você marcar &lt;b&gt;Mostrar chave privada&lt;/b&gt;. &lt;b&gt;Salvar chave privada…&lt;/b&gt; define o arquivo como &lt;code&gt;0600&lt;/code&gt; antes de gravar, recusa sobrescrever e grava o &lt;code&gt;.pub&lt;/code&gt; ao lado. A geração acontece fora da thread da interface, então uma RSA-4096 leva alguns segundos sem congelar a janela.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;O número de bits é o real.&lt;/b&gt; É o logaritmo de base 2 de quantos valores distintos as configurações atuais podem produzir, não um palpite sobre quão complicado o resultado parece. Marcar &lt;b&gt;Pelo menos um de cada conjunto&lt;/b&gt; faz o número cair um pouco — isso está correto, porque a garantia exclui toda senha que deixa de fora algum conjunto.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Nada é armazenado.&lt;/b&gt; A aba não é um editor, então nada do que ela mostra é gravado em &lt;code&gt;session.json&lt;/code&gt;, enviado a um back-end de IA ou legível por um cliente MCP conectado. Nada chega ao disco a menos que você escolha &lt;b&gt;Salvar chave privada…&lt;/b&gt;. &lt;b&gt;Copiar&lt;/b&gt; coloca o valor na área de transferência do sistema e o retira após 30 segundos, a menos que você copie outra coisa nesse meio-tempo — essa limpeza vale para a chave privada, não para a pública. Use &lt;b&gt;Inserir no editor&lt;/b&gt; ou &lt;b&gt;Abrir em nova aba&lt;/b&gt; quando quiser o valor em um arquivo.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;A aleatoriedade&lt;/b&gt; vem da fonte aleatória do sistema operacional, pelo núcleo em Rust, tanto para senhas quanto para frases secretas e chaves.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Painel de pré-visualização&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Exibir &amp;gt; Painel de pré-visualização&lt;/b&gt; (&lt;code&gt;%7&lt;/code&gt;, ou &lt;b&gt;Visualizar&lt;/b&gt; na fileira de ícones) abre um painel ao lado do editor que renderiza a aba atual e acompanha você ao trocar de aba.&lt;/li&gt;
&lt;li&gt;As abas &lt;b&gt;Markdown&lt;/b&gt; e &lt;b&gt;HTML&lt;/b&gt; são renderizadas ao vivo enquanto você digita.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Renderização de HTML:&lt;/b&gt; a compilação Lite e todas as compilações para macOS usam renderização básica (HTML mais antigo e uma pequena parte do CSS, sem scripts); o cabeçalho então diz &lt;b&gt;Pré-visualização HTML (básica)&lt;/b&gt;. A compilação Full no Linux e no Windows usa um mecanismo de navegador com scripts desligados e nada carregado da rede, e volta para a renderização básica em arquivos acima de cerca de 1,5 MB. Uma linha abaixo do cabeçalho diz qual delas você está vendo.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Abrir no navegador&lt;/b&gt; no cabeçalho do painel (somente abas HTML) abre o arquivo salvo no navegador padrão, que mostra a página real. Ele mostra a última versão salva, então salve antes; uma aba sem título precisa ser salva antes de poder ser aberta.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Notebooks Jupyter&lt;/b&gt; (&lt;code&gt;.ipynb&lt;/code&gt;) aparecem somente para leitura: células de markdown e de código com as saídas salvas.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Notebooks SQL:&lt;/b&gt; um arquivo SQL dividido em linhas &lt;code&gt;-- %%&lt;/code&gt; vira uma lista de células. Escolha uma conexão salva e clique em &lt;b&gt;Executar&lt;/b&gt; em uma célula, em &lt;b&gt;Executar tudo&lt;/b&gt;, ou pressione &lt;code&gt;%8&lt;/code&gt; no editor para executar a célula sob o cursor. As células são executadas uma de cada vez.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Analista de dados&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;Um modo do painel da IA: abra o painel (&lt;code&gt;%3&lt;/code&gt;) e escolha &lt;b&gt;Dados&lt;/b&gt;. Pergunte sobre seus dados em palavras simples; o assistente consulta arquivos CSV e suas conexões de banco de dados salvas e desenha gráficos no próprio chat.&lt;/li&gt;
&lt;li&gt;O modo Dados precisa de pelo menos uma conexão salva. Adicione uma com &lt;b&gt;Gerenciar conexões…&lt;/b&gt; na linha Dados: SQLite, PostgreSQL, MySQL ou SQL Server, além do DuckDB na compilação Full.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Diagrama&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Ferramentas &amp;gt; Diagrama — Fluxo / ER / Sistema (.npd)&lt;/b&gt; (ou &lt;b&gt;Diagrama&lt;/b&gt; na fileira de ícones) alterna uma aba de Diagrama: texto &lt;code&gt;.npd&lt;/code&gt; de um lado, uma tela de desenho ao vivo do outro.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Novo&lt;/b&gt; começa de um modelo de Fluxograma, Diagrama ER ou Projeto de sistema. &lt;b&gt;Gerar com IA&lt;/b&gt; transforma uma descrição em &lt;code&gt;.npd&lt;/code&gt;, que você revisa antes de ser inserido; &lt;b&gt;Importar Mermaid&lt;/b&gt; converte um fluxograma Mermaid colado.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Exportar&lt;/b&gt; grava PNG, JPEG ou PDF, além de SVG e HTML quando a compilação inclui o Qt SVG.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Sidecar MCP (notepatra-mcp)&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;code&gt;notepatra-mcp&lt;/code&gt; é um programa separado e opcional que permite que o Claude Desktop, o Claude Code e outros clientes MCP vejam suas abas abertas, pesquisem, leiam notas do Noter e, com a sua aprovação, editem e salvem.&lt;/li&gt;
&lt;li&gt;Instale-o com &lt;code&gt;cargo install notepatra-mcp&lt;/code&gt; ou pela página de versões e registre-o no seu cliente usando a opção &lt;code&gt;--socket&lt;/code&gt; para que ele converse com o editor em execução.&lt;/li&gt;
&lt;li&gt;É apenas local: o cliente o inicia via stdio e ele alcança o Notepatra por um socket local por usuário (um named pipe no Windows).&lt;/li&gt;
&lt;li&gt;Toda gravação mostra um cartão &lt;b&gt;Aprovar / Negar&lt;/b&gt; dentro do Notepatra e é negada automaticamente se você não responder. Arquivos de credenciais (chaves SSH, &lt;code&gt;.env&lt;/code&gt;, &lt;code&gt;*.pem&lt;/code&gt; e semelhantes) nunca podem ser lidos por ele.&lt;/li&gt;
&lt;li&gt;Trechos de configuração para cada cliente: &lt;a href=&quot;https://notepatra.org/mcp.html&quot;&gt;notepatra.org/mcp.html&lt;/a&gt;.&lt;/li&gt;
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
&lt;li&gt;&lt;b&gt;Tahni&lt;/b&gt; é o cliente git integrado. O botão &lt;b&gt;Tahni&lt;/b&gt; na fileira de ícones, &lt;b&gt;Ferramentas &amp;gt; Tahni&lt;/b&gt; ou &lt;code&gt;%1&lt;/code&gt; o abre para a pasta do arquivo atual: salve versões, mude de branch e mescle branches, leia o histórico, faça push e pull, com &lt;b&gt;Desfazer&lt;/b&gt; para cada ação.&lt;/li&gt;
&lt;li&gt;Ele executa o &lt;code&gt;git&lt;/code&gt;, que precisa estar instalado. &lt;b&gt;Atividade do Git&lt;/b&gt; lista os comandos git que cada botão executou; &lt;b&gt;Seu terminal&lt;/b&gt; aceita qualquer comando git, e os painéis acompanham.&lt;/li&gt;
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
        <translation>&lt;h2&gt;Ferramentas, utilitários e painéis&lt;/h2&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Ferramentas de Markdown:&lt;/b&gt; convertem seleções em listas, tabelas, títulos, links e blocos de código.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Visualizador hexadecimal:&lt;/b&gt; abre um arquivo salvo na visualização hexadecimal.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Ferramentas de hash:&lt;/b&gt; MD5, SHA-1, SHA-256 e SHA-512 estão disponíveis em &lt;b&gt;Utilitários&lt;/b&gt;.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Ferramentas Base64:&lt;/b&gt; codifique ou decodifique o texto selecionado diretamente pelo menu &lt;b&gt;Utilitários&lt;/b&gt;.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Ferramentas de medição:&lt;/b&gt; &lt;b&gt;Utilitários &amp;gt; Medição&lt;/b&gt; permite ligar ou desligar as réguas do documento e uma mira de medição em pixels quando você precisar.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Ferramentas de codificação:&lt;/b&gt; UTF-8, BOM, UTF-16, codificações legadas e conversão de fim de linha estão integradas ao fluxo da barra de menus.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Macros:&lt;/b&gt; grave e reproduza ações do editor pelo menu &lt;b&gt;Macro&lt;/b&gt;.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Plugins:&lt;/b&gt; os painéis de formatação integrados ficam no menu Ferramentas; o menu Plugins lista os plugins compatíveis que você instalar.&lt;/li&gt;
&lt;/ul&gt;

</translation>
    </message>
    <message>
        <location line="+2697"/>
        <source>Save as UTF-8</source>
        <translation>Salvar como UTF-8</translation>
    </message>
    <message>
        <location line="+44"/>
        <source>The file may be read-only, locked by another application, or you may lack write permission.</source>
        <translation>O arquivo pode ser somente leitura, estar bloqueado por outro aplicativo, ou você pode não ter permissão de gravação.</translation>
    </message>
    <message>
        <location line="+80"/>
        <source>The path may be invalid, the target drive read-only, or you may lack write permission.</source>
        <translation>O caminho pode ser inválido, a unidade de destino somente leitura, ou você pode não ter permissão de gravação.</translation>
    </message>
    <message>
        <location line="+36"/>
        <source>Close cancelled — your edits are still in the tab.</source>
        <translation>Fechamento cancelado — suas edições continuam na aba.</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Close cancelled.</source>
        <translation>Fechamento cancelado.</translation>
    </message>
    <message>
        <location line="+159"/>
        <source>Could not save the current changes first.</source>
        <translation>Não foi possível salvar primeiro as alterações atuais.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not save the current changes first: %1</source>
        <translation>Não foi possível salvar primeiro as alterações atuais: %1</translation>
    </message>
    <message>
        <location line="+40"/>
        <source>Nothing was renamed.</source>
        <translation>Nada foi renomeado.</translation>
    </message>
    <message>
        <location line="+103"/>
        <source>The other files are still saved.</source>
        <translation>Os outros arquivos são salvos mesmo assim.</translation>
    </message>
    <message>
        <location line="+84"/>
        <source>Normali&amp;ze Unicode (NFC)</source>
        <translation>&amp;Normalizar Unicode (NFC)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Unicode in the selection normalized to NFC</source>
        <translation>Unicode da seleção normalizado para NFC</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Unicode in the document normalized to NFC</source>
        <translation>Unicode do documento normalizado para NFC</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The selection is already in NFC</source>
        <translation>A seleção já está em NFC</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The document is already in NFC</source>
        <translation>O documento já está em NFC</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&amp;Line Operations</source>
        <translation>Operações de &amp;linha</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Move Line Do&amp;wn</source>
        <translation>Mover linha para &amp;baixo</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Sort Lexicographically Desce&amp;nding</source>
        <translation>Ordenar lexicograficamente (&amp;decrescente)</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Delete lines that have no characters at all. Lines with only spaces or tabs stay.</source>
        <translation>Exclui as linhas sem nenhum caractere. Linhas só com espaços ou tabulações permanecem.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Delete empty lines and lines that have only whitespace (spaces, tabs).</source>
        <translation>Exclui as linhas vazias e as que têm apenas espaços em branco (espaços, tabulações).</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Re&amp;verse Line Order</source>
        <translation>In&amp;verter a ordem das linhas</translation>
    </message>
    <message>
        <location line="+31"/>
        <source>Uncomment Bl&amp;ock</source>
        <translation>Remover com&amp;entário do bloco</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Space to T&amp;AB</source>
        <translation>Espaço para TA&amp;B</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Date (long)  — %1</source>
        <extracomment>%1 = an example long date (20 April 2026) as it will be inserted.</extracomment>
        <translation>Data (longa)  — %1</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>&amp;Emoji &amp;&amp; Symbols...</source>
        <translation>&amp;Emojis &amp;&amp; símbolos...</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+13"/>
        <source>This field is read-only.</source>
        <translation>Este campo é somente leitura.</translation>
    </message>
    <message>
        <location line="-5"/>
        <source>Toggle &amp;Unicode Code / Character</source>
        <extracomment>Shortcut Alt+X: no top-level menu (File, Edit, ...) may use X as its Alt letter.</extracomment>
        <translation>Alternar código &amp;Unicode / caractere</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Hex code before the caret (1F525 or U+1F525) to its character, or the character before the caret to its code</source>
        <translation>Código hexadecimal antes do cursor (1F525 ou U+1F525) para o caractere, ou o caractere antes do cursor para o código</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Phonetic T&amp;yping</source>
        <translation>Digitação &amp;fonética</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&amp;Phonetic Typing</source>
        <translation>Digitação &amp;fonética</translation>
    </message>
    <message>
        <location line="+226"/>
        <source>Show Control Characters and Line Breaks</source>
        <translation>Mostrar caracteres de controle e quebras de linha</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Control characters such as ESC and BEL, and the line breaks that are not CR or LF: vertical tab, form feed, next line, line and paragraph separator</source>
        <translation>Caracteres de controle como ESC e BEL, e as quebras de linha que não são CR nem LF: tabulação vertical, avanço de página, próxima linha, separador de linha e de parágrafo</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show Format Characters and Special Spaces</source>
        <translation>Mostrar caracteres de formatação e espaços especiais</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Zero-width and bidirectional formatting characters, the byte order mark, tag characters, and every space other than the plain one</source>
        <translation>Caracteres de largura zero e de formatação bidirecional, a marca de ordem de bytes, caracteres de tag e todos os espaços que não sejam o espaço comum</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show Default-Ignorable Characters</source>
        <translation>Mostrar caracteres ignoráveis por padrão</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Characters Unicode lets a font draw as nothing: variation selectors, Hangul fillers, joiners and the format characters among them</source>
        <translation>Caracteres que o Unicode permite que uma fonte desenhe como nada: seletores de variação, preenchedores Hangul, caracteres de junção e os caracteres de formatação entre eles</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Symbol Labels</source>
        <translation>Rótulos dos símbolos</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Short Name</source>
        <translation>Nome curto</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Code Point</source>
        <translation>Ponto de código</translation>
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
        <translation>Abre o Tahni, o cliente git integrado: salve versões, branches, histórico, push e pull, com Desfazer para cada ação.</translation>
    </message>
    <message>
        <location line="+225"/>
        <source>On-Screen Keyboard</source>
        <translation>Teclado virtual</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>A keyboard for every supported language that types into the editor: click its keys, or type on yours through its layout.</source>
        <translation>Um teclado para cada idioma compatível que digita no editor: clique nas teclas dele ou digite no seu próprio teclado usando o layout dele.</translation>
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
        <translation>ASSISTENTE DE IA (integração com o Ollama)

Pré-requisitos:
  1. Instale o Ollama:  curl -fsSL https://ollama.com/install.sh | sh
  2. Baixe um modelo:   ollama pull qwen2.5-coder:3b
  3. Inicie o servidor: ollama serve

Uso:
  1. Selecione código no editor
  2. Abra o painel da IA:  Ctrl+Shift+A
  3. Clique em uma ação:
       Explicar      — explica o que o código faz
       Encontrar bugs — aponta problemas e sugere correções
       Refatorar     — reescreve o código de forma mais limpa
       Escrever testes — gera testes unitários
       Adicionar comentários — anota o código
       Gerar documentação — adiciona docstrings/JSDoc
       Otimizar      — melhorias de desempenho
       Traduzir      — converte para outra linguagem
  4. Ou digite qualquer prompt personalizado
  5. Clique em &apos;Inserir no cursor&apos; ou &apos;Substituir seleção&apos;

Modelos: qwen2.5-coder:3b (padrão), llama3.2:3b, codellama:7b,
        deepseek-coder:6.7b, mistral:7b, phi3:mini

Com o Ollama, todo o processamento é local. Nada sai da sua máquina.</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>How REST Client Works...</source>
        <translation>Como o Cliente REST funciona...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>REST Client — How It Works</source>
        <translation>Cliente REST — Como funciona</translation>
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
        <translation>CLIENTE REST (arquivos .http)

Escreva requisições HTTP no editor:

  GET https://api.github.com/users/octocat
  Authorization: Bearer YOUR_TOKEN

  ###

  POST https://api.example.com/data
  Content-Type: application/json

  {&quot;name&quot;: &quot;test&quot;, &quot;value&quot;: 42}

Uso:
  1. Salve o arquivo como .http ou .rest
  2. Coloque o cursor em uma requisição e pressione %1
     (ou clique no marcador verde, ou clique com o botão direito &gt; Enviar requisição)
  3. A aba do Cliente REST mostra o status, o corpo e os cabeçalhos

Variáveis: linhas @nome = valor, {{nome}} em qualquer lugar e
ambientes do http-client.env.json ao lado do arquivo.
### separa várias requisições em um arquivo</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>F&amp;ormat</source>
        <translation>F&amp;ormatar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>E&amp;ncoding</source>
        <translation>&amp;Codificação</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Reinterpret bytes as</source>
        <translation>Reinterpretar bytes como</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Discard unsaved changes?</source>
        <translation>Descartar as alterações não salvas?</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reinterpreting bytes as %1 will reload the file from disk and discard your unsaved edits.

Continue?</source>
        <translation>Reinterpretar os bytes como %1 recarregará o arquivo do disco e descartará suas edições não salvas.

Continuar?</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Encoding error</source>
        <translation>Erro de codificação</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not reload the file as %1. The codec may not be available.</source>
        <translation>Não foi possível recarregar o arquivo como %1. O codec pode não estar disponível.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Convert to</source>
        <translation>Converter para</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Cannot convert</source>
        <translation>Não é possível converter</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Convert to UTF-8 (legacy shortcut)</source>
        <translation>Converter para UTF-8 (atalho legado)</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>&amp;Language</source>
        <translation>&amp;Linguagem</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>SQL Dialects</source>
        <translation>Dialetos SQL</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>More Languages</source>
        <translation>Mais linguagens</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Settin&amp;gs</source>
        <translation>Confi&amp;gurações</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Preferences...</source>
        <translation>&amp;Preferências...</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Manage &amp;Fonts...</source>
        <translation>Gerenciar &amp;fontes...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Download premium open-source fonts (JetBrains Mono, Fira Code, Cascadia Code, IBM Plex, Inter, Source Serif, …) to use as the editor or UI font.</source>
        <translation>Baixar fontes premium de código aberto (JetBrains Mono, Fira Code, Cascadia Code, IBM Plex, Inter, Source Serif, …) para usar como fonte do editor ou da interface.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>&amp;Theme</source>
        <translation>&amp;Tema</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>System (follow OS)</source>
        <translation>Sistema (seguir o SO)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Light</source>
        <comment>theme</comment>
        <translation>Claro</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Dark</source>
        <comment>theme</comment>
        <translation>Escuro</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Tab Settings</source>
        <translation>Configurações de tabulação</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Use Spaces</source>
        <translation>Usar espaços</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Use Tabs</source>
        <translation>Usar tabulações</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Tab Width: %1</source>
        <translation>Largura da tabulação: %1</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Util&amp;ities</source>
        <translation>Util&amp;itários</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Measurement</source>
        <translation>Medição</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Document Rulers</source>
        <translation>Réguas do documento</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Crosshair Pixel Measure</source>
        <translation>Mira de medição em pixels</translation>
    </message>
    <message>
        <location line="+11"/>
        <location line="+7"/>
        <source>Hash</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Hash</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Base64 Encode</source>
        <translation>Codificar em Base64</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Base64 Decode</source>
        <translation>Decodificar Base64</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>URL Encode</source>
        <translation>Codificar URL</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>URL Decode</source>
        <translation>Decodificar URL</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Format SQL</source>
        <translation>Formatar SQL</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Format SQL (lowercase)</source>
        <translation>Formatar SQL (minúsculas)</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Compare with File...</source>
        <translation>Comparar com arquivo...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Select file to compare</source>
        <translation>Selecionar arquivo para comparar</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Current</source>
        <comment>compare pane: the current tab</comment>
        <translation>Atual</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Compare Two Open Tabs...</source>
        <translation>Comparar duas abas abertas...</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+2782"/>
        <source>Compare</source>
        <translation>Comparar</translation>
    </message>
    <message>
        <location line="-2782"/>
        <source>Need at least 2 open tabs to compare.</source>
        <translation>São necessárias pelo menos 2 abas abertas para comparar.</translation>
    </message>
    <message>
        <location line="+35"/>
        <source>Formatters</source>
        <translation>Formatadores</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>SQL Formatter (inbuilt)</source>
        <translation>Formatador SQL (integrado)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>SQL Formatter</source>
        <translation>Formatador SQL</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Compare (inbuilt)</source>
        <translation>Comparar (integrado)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Compare two files or tabs side by side, with every difference marked.</source>
        <translation>Comparação lado a lado de dois arquivos ou abas, com cada diferença marcada.</translation>
    </message>
    <message>
        <source>Working copy</source>
        <translation type="vanished">Cópia de trabalho</translation>
    </message>
    <message>
        <source>Resolve conflicts — %1</source>
        <translation type="vanished">Resolver conflitos — %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>JSON Tools (inbuilt)</source>
        <translation>Ferramentas JSON (integradas)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+252"/>
        <source>JSON Tools</source>
        <translation>Ferramentas JSON</translation>
    </message>
    <message>
        <location line="-237"/>
        <location line="+261"/>
        <location line="+218"/>
        <source>Show thinking (slower, may break format)</source>
        <translation>Mostrar raciocínio (mais lento, pode quebrar o formato)</translation>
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
        <translation>Correção com IA (Ollama)</translation>
    </message>
    <message>
        <location line="-626"/>
        <location line="+254"/>
        <location line="+218"/>
        <source>Before</source>
        <translation>Antes</translation>
    </message>
    <message>
        <location line="-472"/>
        <location line="+254"/>
        <location line="+218"/>
        <source>After</source>
        <translation>Depois</translation>
    </message>
    <message>
        <location line="-446"/>
        <source>Empty input — paste JSON into the panel below first</source>
        <translation>Entrada vazia — cole JSON no painel abaixo primeiro</translation>
    </message>
    <message>
        <location line="+12"/>
        <location line="+242"/>
        <location line="+218"/>
        <source>Ollama not running — start it: ollama serve</source>
        <translation>O Ollama não está em execução — inicie-o: ollama serve</translation>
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
        <translation>O Ollama não está em execução.

Configuração:
  1. Instale:  curl -fsSL https://ollama.com/install.sh | sh
  2. Baixe:    ollama pull qwen2.5:7b
  3. Inicie:   ollama serve
  4. Clique em Correção com IA de novo</translation>
    </message>
    <message>
        <location line="-444"/>
        <location line="+240"/>
        <location line="+218"/>
        <source>No models installed — run: ollama pull qwen2.5:7b</source>
        <translation>Nenhum modelo instalado — execute: ollama pull qwen2.5:7b</translation>
    </message>
    <message>
        <location line="-451"/>
        <source>Asking %1 to fix the JSON (with reasoning)...</source>
        <translation>Pedindo a %1 para corrigir o JSON (com raciocínio)...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Asking %1 to fix the JSON...</source>
        <translation>Pedindo a %1 para corrigir o JSON...</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+240"/>
        <location line="+218"/>
        <source>Asking %1...
</source>
        <translation>Perguntando a %1...
</translation>
    </message>
    <message>
        <location line="-396"/>
        <location line="+233"/>
        <location line="+220"/>
        <source>AI Fixing...</source>
        <translation>Corrigindo com IA...</translation>
    </message>
    <message>
        <location line="-413"/>
        <location line="+224"/>
        <location line="+218"/>
        <source>(model returned empty response after stripping)

Raw response:
%1</source>
        <translation>(o modelo retornou uma resposta vazia após a limpeza)

Resposta bruta:
%1</translation>
    </message>
    <message>
        <location line="-441"/>
        <location line="+224"/>
        <location line="+218"/>
        <source>Failed: AI Fix returned an empty reply — try a different model or enable Show thinking</source>
        <translation>Falha: a Correção com IA retornou uma resposta vazia — tente outro modelo ou ative Mostrar raciocínio</translation>
    </message>
    <message>
        <location line="-436"/>
        <source>Failed: AI Fix — the model&apos;s reply is not valid JSON: %1 (the reply is shown below)</source>
        <translation>Falha: Correção com IA — a resposta do modelo não é um JSON válido: %1 (a resposta aparece abaixo)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>reply is not valid JSON: %1</source>
        <translation>a resposta não é um JSON válido: %1</translation>
    </message>
    <message>
        <location line="+11"/>
        <location line="+213"/>
        <location line="+214"/>
        <source>Done: AI Fix — %1 chars, %2 lines (%3). Click Show Diff to see changes.</source>
        <translation>Concluído: Correção com IA — %1 caracteres, %2 linhas (%3). Clique em Mostrar diff para ver as alterações.</translation>
    </message>
    <message>
        <location line="-410"/>
        <location line="+216"/>
        <location line="+205"/>
        <source>Failed: AI Fix — %1</source>
        <translation>Falha: Correção com IA — %1</translation>
    </message>
    <message>
        <location line="-420"/>
        <location line="+216"/>
        <location line="+205"/>
        <source>Error: %1

Is Ollama running? Try: ollama serve</source>
        <translation>Erro: %1

O Ollama está em execução? Tente: ollama serve</translation>
    </message>
    <message>
        <location line="-408"/>
        <source>HTML Tools (inbuilt)</source>
        <translation>Ferramentas HTML (integradas)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+208"/>
        <source>HTML Tools</source>
        <translation>Ferramentas HTML</translation>
    </message>
    <message>
        <location line="-157"/>
        <source>Empty input — paste HTML into the panel below first</source>
        <translation>Entrada vazia — cole HTML no painel abaixo primeiro</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Asking %1 to fix the HTML (with reasoning)...</source>
        <translation>Pedindo a %1 para corrigir o HTML (com raciocínio)...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Asking %1 to fix the HTML...</source>
        <translation>Pedindo a %1 para corrigir o HTML...</translation>
    </message>
    <message>
        <location line="+106"/>
        <source>Not formatted: AI Fix — the formatter could not follow the model&apos;s HTML: %1 (the reply is shown below as is)</source>
        <translation>Não formatado: Correção com IA — o formatador não conseguiu processar o HTML do modelo: %1 (a resposta aparece abaixo como está)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>reply not formatted: %1</source>
        <translation>resposta não formatada: %1</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Bracket Tools (inbuilt)</source>
        <translation>Ferramentas de delimitadores (integradas)</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+192"/>
        <source>Bracket Tools</source>
        <translation>Ferramentas de delimitadores</translation>
    </message>
    <message>
        <location line="-144"/>
        <source>Empty input — paste code into the panel below first</source>
        <translation>Entrada vazia — cole código no painel abaixo primeiro</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Asking %1 to fix brackets (with reasoning)...</source>
        <translation>Pedindo a %1 para corrigir os delimitadores (com raciocínio)...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Asking %1 to fix brackets...</source>
        <translation>Pedindo a %1 para corrigir os delimitadores...</translation>
    </message>
    <message>
        <location line="+125"/>
        <source>Pl&amp;ugins</source>
        <translation>&amp;Plugins</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>(no user plugins installed)</source>
        <translation>(nenhum plugin de usuário instalado)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Run: %1 v%2</source>
        <translation>Executar: %1 v%2</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Open Plugins Folder</source>
        <translation>Abrir pasta de plugins</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>How to Write a Plugin...</source>
        <translation>Como escrever um plugin...</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Write a Plugin</source>
        <translation>Escrever um plugin</translation>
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
        <translation>API de plugins do Notepatra

Crie myplugin.cpp:

  extern &quot;C&quot; {
    const char* notepatra_plugin_name() { return &quot;Name&quot;; }
    char* notepatra_plugin_run(const char* text, int len) {
      // transform text, return malloc&apos;d result
    }
  }

Compile:  %1
Coloque em:  %2/
Reinicie o Notepatra.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>&amp;Macro</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>&amp;Macro</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Start &amp;Recording</source>
        <translation>Inicia&amp;r gravação</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Macro recording started...</source>
        <translation>Gravação de macro iniciada...</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>S&amp;top Recording</source>
        <translation>P&amp;arar gravação</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Macro recording stopped.</source>
        <translation>Gravação de macro interrompida.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&amp;Playback</source>
        <translation>Re&amp;produzir</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+13"/>
        <source>No macro recorded.</source>
        <translation>Nenhuma macro gravada.</translation>
    </message>
    <message>
        <location line="-7"/>
        <source>Macro played.</source>
        <translation>Macro reproduzida.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Run &amp;Multiple Times...</source>
        <translation>Executar &amp;várias vezes...</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Run Macro Multiple Times</source>
        <translation>Executar macro várias vezes</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Number of times to run:</source>
        <translation>Número de execuções:</translation>
    </message>
    <message numerus="yes">
        <location line="+5"/>
        <source>Macro played %n time(s).</source>
        <translation>
            <numerusform>Macro reproduzida %n vez.</numerusform>
            <numerusform>Macro reproduzida %n vezes.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+232"/>
        <source>

GIT
  %1Tahni (versions, branches, Undo)</source>
        <translation>

GIT
  %1Tahni (versões, branches, Desfazer)</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>&lt;h2 style=&apos;margin:0 0 6px 0;&apos;&gt;%1 v%2&lt;/h2&gt;&lt;p style=&apos;color:#888; margin:0 0 14px 0;&apos;&gt;The first editor built for the AI era.&lt;/p&gt;&lt;p&gt;A blazing-fast native code editor for Linux, macOS, and Windows.&lt;br&gt;Native C++ + Rust. No Electron.&lt;br&gt;%3 file extensions · %4 language lexers. Plugin system. 2 GB files.&lt;br&gt;6 AI backends — Ollama / llama.cpp / OpenRouter / Ollama Cloud / OpenAI / Azure OpenAI. Zero telemetry.&lt;/p&gt;&lt;p&gt;Website: &lt;a href=&apos;https://notepatra.org&apos;&gt;notepatra.org&lt;/a&gt;&lt;br&gt;Source: &lt;a href=&apos;https://github.com/singhpratech/notepatra&apos;&gt;github.com/singhpratech/notepatra&lt;/a&gt;&lt;/p&gt;&lt;p style=&apos;color:#888; font-size:11px; margin-top:14px;&apos;&gt;Envisioned by &lt;a href=&apos;https://theaivibe.org/about&apos;&gt;Prateek Singh&lt;/a&gt;. Built with Claude.&lt;/p&gt;</source>
        <extracomment>%1 = product name, %2 = version number, %3 = file extension count, %4 = lexer count.</extracomment>
        <translation>&lt;h2 style=&apos;margin:0 0 6px 0;&apos;&gt;%1 v%2&lt;/h2&gt;&lt;p style=&apos;color:#888; margin:0 0 14px 0;&apos;&gt;O primeiro editor criado para a era da IA.&lt;/p&gt;&lt;p&gt;Um editor de código nativo e extremamente rápido para Linux, macOS e Windows.&lt;br&gt;C++ + Rust nativos. Sem Electron.&lt;br&gt;%3 extensões de arquivo · %4 analisadores léxicos de linguagens. Sistema de plugins. Arquivos de 2 GB.&lt;br&gt;6 back-ends de IA — Ollama / llama.cpp / OpenRouter / Ollama Cloud / OpenAI / Azure OpenAI. Zero telemetria.&lt;/p&gt;&lt;p&gt;Site: &lt;a href=&apos;https://notepatra.org&apos;&gt;notepatra.org&lt;/a&gt;&lt;br&gt;Código-fonte: &lt;a href=&apos;https://github.com/singhpratech/notepatra&apos;&gt;github.com/singhpratech/notepatra&lt;/a&gt;&lt;/p&gt;&lt;p style=&apos;color:#888; font-size:11px; margin-top:14px;&apos;&gt;Idealizado por &lt;a href=&apos;https://theaivibe.org/about&apos;&gt;Prateek Singh&lt;/a&gt;. Criado com o Claude.&lt;/p&gt;</translation>
    </message>
    <message>
        <location line="+2434"/>
        <source>Typing: %1</source>
        <extracomment>Status bar while phonetic typing is on; %1 = the language in its own script.</extracomment>
        <translation>Digitação: %1</translation>
    </message>
    <message>
        <source>Macro played %1 time(s).</source>
        <translation type="vanished">Macro reproduzida %1 vez(es).</translation>
    </message>
    <message>
        <location line="-2698"/>
        <source>&amp;Save Current Macro...</source>
        <translation>&amp;Salvar macro atual...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>No macro to save.</source>
        <translation>Nenhuma macro para salvar.</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+10"/>
        <source>Save Macro</source>
        <translation>Salvar macro</translation>
    </message>
    <message>
        <location line="-10"/>
        <location line="+17"/>
        <source>Macro Files (*.macro);;All Files (*)</source>
        <comment>file dialog filters: translate the words only; keep the (*.macro) and (*) patterns, the ;; separator, and add no other ASCII parentheses</comment>
        <translation>Arquivos de macro (*.macro);;Todos os arquivos (*)</translation>
    </message>
    <message>
        <location line="-9"/>
        <source>Macro saved to %1</source>
        <translation>Macro salva em %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Could not write to %1</source>
        <translation>Não foi possível gravar em %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&amp;Load Macro...</source>
        <translation>&amp;Carregar macro...</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+4"/>
        <location line="+12"/>
        <source>Load Macro</source>
        <translation>Carregar macro</translation>
    </message>
    <message>
        <location line="-12"/>
        <source>Could not read %1</source>
        <translation>Não foi possível ler %1</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Macro loaded from %1</source>
        <translation>Macro carregada de %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Invalid macro file.</source>
        <translation>Arquivo de macro inválido.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>&amp;Run</source>
        <translation>Executa&amp;r</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Run...</source>
        <translation>Executar...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Run</source>
        <translation>Executar</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Command:</source>
        <translation>Comando:</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Open Containing Folder</source>
        <translation>Abrir pasta do arquivo</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Open in Terminal</source>
        <translation>Abrir no terminal</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>&amp;Window</source>
        <translation>&amp;Janela</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Windows...</source>
        <translation>Janelas...</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Windows</source>
        <comment>dialog title: list of open tabs</comment>
        <translation>Janelas</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>&amp;Help</source>
        <translation>Aju&amp;da</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Feature and Tool Guide...</source>
        <translation>Guia de recursos e ferramentas...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Notepatra Help Guide</source>
        <translation>Guia de ajuda do Notepatra</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Open the built-in help guide to Notepatra&apos;s features and tools</source>
        <translation>Abrir o guia de ajuda integrado sobre os recursos e ferramentas do Notepatra</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Documentation</source>
        <translation>Documentação</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Open the online documentation at notepatra.org/docs.html</source>
        <translation>Abrir a documentação online em notepatra.org/docs.html</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Show Welcome Tab</source>
        <translation>Mostrar aba de Boas-vindas</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Open the Welcome tab (or switch to it if it is already open)</source>
        <translation>Abrir a aba de Boas-vindas (ou ir para ela se já estiver aberta)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>How the AI Assistant works…</source>
        <translation>Como o Assistente de IA funciona…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>How the AI Assistant works</source>
        <translation>Como o Assistente de IA funciona</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&lt;h3&gt;Notepatra AI is local-first&lt;/h3&gt;&lt;p&gt;By default, your code &lt;b&gt;never leaves your machine&lt;/b&gt;. No mandatory API key, no telemetry. The default backend is local (Ollama / llama.cpp).&lt;/p&gt;&lt;p style=&apos;color:#888; font-size:11px;&apos;&gt;You can &lt;em&gt;opt in&lt;/em&gt; to cloud LLMs (OpenAI, OpenRouter, Anthropic-via-proxy, Gemini-via-OpenRouter, etc.) via the OpenAI-compatible backend — those requests leave your machine if you choose them.&lt;/p&gt;&lt;p&gt;Pick a backend in &lt;b&gt;Settings → Preferences → AI&lt;/b&gt;:&lt;/p&gt;&lt;ul&gt;&lt;li&gt;&lt;b&gt;Ollama&lt;/b&gt; (easiest) — install from &lt;a href=&apos;https://ollama.com&apos;&gt;ollama.com&lt;/a&gt;, run &lt;code&gt;ollama serve&lt;/code&gt;, pull a small model: &lt;code&gt;ollama pull qwen2.5-coder:3b&lt;/code&gt;.&lt;/li&gt;&lt;li&gt;&lt;b&gt;llama.cpp&lt;/b&gt; (most control) — grab any &lt;code&gt;.gguf&lt;/code&gt; from &lt;a href=&apos;https://huggingface.co&apos;&gt;huggingface.co&lt;/a&gt; and run &lt;code&gt;llama-server -m model.gguf --port 8080&lt;/code&gt;.&lt;/li&gt;&lt;li&gt;&lt;b&gt;OpenAI-compat&lt;/b&gt; — works with LM Studio, Jan, vLLM, KoboldCpp, llamafile, text-generation-webui, OpenRouter, or OpenAI itself. Paste the base URL (and API key if needed).&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;Once a backend is reachable, the AI panel model dropdown auto-populates and you can click &lt;b&gt;Explain / Find Bugs / Refactor / Write Tests&lt;/b&gt; or type a custom prompt.&lt;/p&gt;&lt;p&gt;For CPU-only / 16 GB laptops, Notepatra auto-picks the smallest installed model: qwen2.5-coder:3b → qwen2.5:3b → gemma2:2b → gemma3:4b → llama3.2:3b.&lt;/p&gt;&lt;p&gt;Shortcut: &lt;b&gt;%1&lt;/b&gt;&lt;/p&gt;&lt;p&gt;Full docs: &lt;a href=&apos;https://notepatra.org/docs.html#ai-overview&apos;&gt;notepatra.org/docs.html#ai-overview&lt;/a&gt;&lt;/p&gt;</source>
        <translation>&lt;h3&gt;A IA do Notepatra é local em primeiro lugar&lt;/h3&gt;&lt;p&gt;Por padrão, seu código &lt;b&gt;nunca sai da sua máquina&lt;/b&gt;. Nenhuma chave de API obrigatória, nenhuma telemetria. O back-end padrão é local (Ollama / llama.cpp).&lt;/p&gt;&lt;p style=&apos;color:#888; font-size:11px;&apos;&gt;Você pode &lt;em&gt;optar&lt;/em&gt; por LLMs na nuvem (OpenAI, OpenRouter, Anthropic via proxy, Gemini via OpenRouter etc.) pelo back-end compatível com OpenAI — essas requisições saem da sua máquina se você escolhê-las.&lt;/p&gt;&lt;p&gt;Escolha um back-end em &lt;b&gt;Configurações → Preferências → IA&lt;/b&gt;:&lt;/p&gt;&lt;ul&gt;&lt;li&gt;&lt;b&gt;Ollama&lt;/b&gt; (o mais fácil) — instale a partir de &lt;a href=&apos;https://ollama.com&apos;&gt;ollama.com&lt;/a&gt;, execute &lt;code&gt;ollama serve&lt;/code&gt; e baixe um modelo pequeno: &lt;code&gt;ollama pull qwen2.5-coder:3b&lt;/code&gt;.&lt;/li&gt;&lt;li&gt;&lt;b&gt;llama.cpp&lt;/b&gt; (mais controle) — pegue qualquer &lt;code&gt;.gguf&lt;/code&gt; em &lt;a href=&apos;https://huggingface.co&apos;&gt;huggingface.co&lt;/a&gt; e execute &lt;code&gt;llama-server -m model.gguf --port 8080&lt;/code&gt;.&lt;/li&gt;&lt;li&gt;&lt;b&gt;Compatível com OpenAI&lt;/b&gt; — funciona com LM Studio, Jan, vLLM, KoboldCpp, llamafile, text-generation-webui, OpenRouter ou a própria OpenAI. Cole a URL base (e a chave de API, se necessário).&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;Quando um back-end estiver acessível, a lista de modelos do painel da IA é preenchida automaticamente e você pode clicar em &lt;b&gt;Explicar / Encontrar bugs / Refatorar / Escrever testes&lt;/b&gt; ou digitar um prompt personalizado.&lt;/p&gt;&lt;p&gt;Em notebooks só com CPU / 16 GB, o Notepatra escolhe automaticamente o menor modelo instalado: qwen2.5-coder:3b → qwen2.5:3b → gemma2:2b → gemma3:4b → llama3.2:3b.&lt;/p&gt;&lt;p&gt;Atalho: &lt;b&gt;%1&lt;/b&gt;&lt;/p&gt;&lt;p&gt;Documentação completa: &lt;a href=&apos;https://notepatra.org/docs.html#ai-overview&apos;&gt;notepatra.org/docs.html#ai-overview&lt;/a&gt;&lt;/p&gt;</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>Explains Notepatra&apos;s three AI backends: Ollama, llama.cpp, OpenAI-compat.</source>
        <translation>Explica os três back-ends de IA do Notepatra: Ollama, llama.cpp, compatível com OpenAI.</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+4"/>
        <source>Keyboard Shortcuts</source>
        <translation>Atalhos de teclado</translation>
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
        <translation>ARQUIVO
  Ctrl+N          Novo
  Ctrl+O          Abrir
  Ctrl+S          Salvar
  Ctrl+Shift+S    Salvar como
  Ctrl+W          Fechar
  Ctrl+P          Imprimir

EDITAR
  Ctrl+Z          Desfazer
  Ctrl+Y          Refazer
  Ctrl+D          Duplicar linha
  Ctrl+Shift+K    Excluir linha
  Ctrl+Shift+Up   Mover linha para cima
  Ctrl+Shift+Down Mover linha para baixo
  Ctrl+/          Alternar comentário
  Ctrl+Shift+U    MAIÚSCULAS
  Ctrl+U          minúsculas

PESQUISAR
  Ctrl+F          Localizar
  %1Substituir
  Ctrl+Shift+F    Localizar em arquivos
  F3              Localizar próximo
  Shift+F3        Localizar anterior
  Ctrl+G          Ir para a linha
  Ctrl+B          Ir para a chave correspondente
  Ctrl+F2         Alternar marcador
  F2              Próximo marcador

EXIBIR
  %2Tela cheia
  Ctrl+=          Ampliar
  Ctrl+-          Reduzir
  Ctrl+0          Redefinir zoom
  Alt+0           Recolher tudo
  Alt+Shift+0     Expandir tudo

PAINÉIS
  %3Terminal
  %4Assistente de IA
  Ctrl+Shift+R    Cliente REST
  %5Enviar requisição (.http)
  Ctrl+Shift+E    Explorador de arquivos
  Ctrl+Shift+M    Gravar macro (menu Macro)

ABAS
  Ctrl+Tab        Próxima aba
  Ctrl+Shift+Tab  Aba anterior
  Clique do meio  Fechar aba
  Clique duplo    Nova aba (em área vazia)</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>

TYPING
  %1Phonetic Typing on/off</source>
        <translation>

DIGITAÇÃO
  %1Ligar/desligar digitação fonética</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>
  %1On-Screen Keyboard</source>
        <translation>
  %1Teclado virtual</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>

INSERT
  %1Emoji &amp; Symbols
  %2Hex code &lt;-&gt; character (as in Word)</source>
        <translation>

INSERIR
  %1Emojis e símbolos
  %2Código hexadecimal &lt;-&gt; caractere (como no Word)</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Check for Updates...</source>
        <translation>Verificar atualizações...</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Notepatra on GitHub</source>
        <translation>Notepatra no GitHub</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Latest Release...</source>
        <translation>Versão mais recente...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Report an Issue...</source>
        <translation>Relatar um problema...</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>About Notepatra</source>
        <translation>Sobre o Notepatra</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>About %1</source>
        <translation>Sobre o %1</translation>
    </message>
    <message>
        <source>&lt;h2 style=&apos;margin:0 0 6px 0;&apos;&gt;%1 v%2&lt;/h2&gt;&lt;p style=&apos;color:#888; margin:0 0 14px 0;&apos;&gt;The first editor built for the AI era.&lt;/p&gt;&lt;p&gt;A blazing-fast native code editor for Linux, macOS, and Windows.&lt;br&gt;Native C++ + Rust. No Electron.&lt;br&gt;238 file extensions · 82 language lexers. Plugin system. 2 GB files.&lt;br&gt;6 AI backends — Ollama / llama.cpp / OpenRouter / Ollama Cloud / OpenAI / Azure OpenAI. Zero telemetry.&lt;/p&gt;&lt;p&gt;🌐 Website: &lt;a href=&apos;https://notepatra.org&apos;&gt;notepatra.org&lt;/a&gt;&lt;br&gt;💻 Source: &lt;a href=&apos;https://github.com/singhpratech/notepatra&apos;&gt;github.com/singhpratech/notepatra&lt;/a&gt;&lt;/p&gt;&lt;p style=&apos;color:#888; font-size:11px; margin-top:14px;&apos;&gt;Envisioned by &lt;a href=&apos;https://theaivibe.org/about&apos;&gt;Prateek Singh&lt;/a&gt;. Built with Claude.&lt;/p&gt;</source>
        <extracomment>%1 = product name, %2 = version number.</extracomment>
        <translation type="vanished">&lt;h2 style=&apos;margin:0 0 6px 0;&apos;&gt;%1 v%2&lt;/h2&gt;&lt;p style=&apos;color:#888; margin:0 0 14px 0;&apos;&gt;O primeiro editor criado para a era da IA.&lt;/p&gt;&lt;p&gt;Um editor de código nativo e extremamente rápido para Linux, macOS e Windows.&lt;br&gt;C++ + Rust nativos. Sem Electron.&lt;br&gt;238 extensões de arquivo · 82 analisadores léxicos de linguagens. Sistema de plugins. Arquivos de 2 GB.&lt;br&gt;6 back-ends de IA — Ollama / llama.cpp / OpenRouter / Ollama Cloud / OpenAI / Azure OpenAI. Zero telemetria.&lt;/p&gt;&lt;p&gt;🌐 Site: &lt;a href=&apos;https://notepatra.org&apos;&gt;notepatra.org&lt;/a&gt;&lt;br&gt;💻 Código-fonte: &lt;a href=&apos;https://github.com/singhpratech/notepatra&apos;&gt;github.com/singhpratech/notepatra&lt;/a&gt;&lt;/p&gt;&lt;p style=&apos;color:#888; font-size:11px; margin-top:14px;&apos;&gt;Idealizado por &lt;a href=&apos;https://theaivibe.org/about&apos;&gt;Prateek Singh&lt;/a&gt;. Criado com o Claude.&lt;/p&gt;</translation>
    </message>
    <message>
        <location line="+87"/>
        <source>Noter reminder</source>
        <translation>Lembrete do Noter</translation>
    </message>
    <message numerus="yes">
        <location line="+9"/>
        <source>Noter — %n reminder(s) fired while you were away</source>
        <translation>
            <numerusform>Noter — %n lembrete disparou enquanto você estava ausente</numerusform>
            <numerusform>Noter — %n lembretes dispararam enquanto você estava ausente</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>
…and %1 more</source>
        <translation>
…e mais %1</translation>
    </message>
    <message>
        <location line="+70"/>
        <source>Diagram</source>
        <translation>Diagrama</translation>
    </message>
    <message>
        <source>No editor tab to insert into — open a file first.</source>
        <translation type="vanished">Nenhuma aba do editor para inserir — abra um arquivo primeiro.</translation>
    </message>
    <message>
        <source>Inserted into &quot;%1&quot;. It is an editor buffer now — it will be written to the session file if you leave it open.</source>
        <translation type="vanished">Inserido em &quot;%1&quot;. Agora é um buffer do editor — ele será gravado no arquivo de sessão se você o deixar aberto.</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Opened as an editor tab. This is no longer covered by the generator&apos;s guarantees — an unsaved buffer is written to the session file and its contents reach the AI context.</source>
        <translation>Aberto como uma aba do editor. Isso não está mais coberto pelas garantias do gerador — um buffer não salvo é gravado no arquivo de sessão e o conteúdo dele chega ao contexto da IA.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Password Generator</source>
        <translation>Gerador de senhas</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Built-in Tools</source>
        <translation>Ferramentas integradas</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Search</source>
        <comment>toolbar button</comment>
        <translation>Pesquisar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Recursively search file names + contents (Ctrl+Shift+G)</source>
        <translation>Pesquisar recursivamente nomes + conteúdos de arquivos (Ctrl+Shift+G)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Toggle AI Assistant dock (%1) — ON / OFF</source>
        <translation>Alternar o painel do Assistente de IA (%1) — LIGADO / DESLIGADO</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Password</source>
        <comment>toolbar button</comment>
        <translation>Senha</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle Password Generator — passwords, passphrases and SSH keys, offline — ON / OFF</source>
        <translation>Alternar o Gerador de senhas — senhas, frases secretas e chaves SSH, offline — LIGADO / DESLIGADO</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Terminal</source>
        <comment>toolbar button</comment>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Terminal</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open the built-in terminal</source>
        <translation>Abrir o terminal integrado</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open Tahni, the git client: branches, history, commit, push and pull</source>
        <translation>Abrir o Tahni, o cliente git: branches, histórico, commit, push e pull</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Compare</source>
        <comment>toolbar button</comment>
        <translation>Comparar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open Compare</source>
        <translation>Abrir Comparar</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open JSON Tools</source>
        <translation>Abrir Ferramentas JSON</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open HTML Tools</source>
        <translation>Abrir Ferramentas HTML</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open SQL Formatter</source>
        <translation>Abrir Formatador SQL</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Brackets</source>
        <comment>toolbar button</comment>
        <translation>Delimitadores</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open Bracket Tools</source>
        <translation>Abrir Ferramentas de delimitadores</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open REST Client</source>
        <translation>Abrir Cliente REST</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Toggle Noter — meeting thinkpad (Ctrl+Alt+N) — ON / OFF</source>
        <translation>Alternar o Noter — meeting thinkpad (Ctrl+Alt+N) — LIGADO / DESLIGADO</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Diagram</source>
        <comment>toolbar button</comment>
        <translation>Diagrama</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle Diagram — flow / ER / system (.npd) — ON / OFF</source>
        <translation>Alternar Diagrama — fluxo / ER / sistema (.npd) — LIGADO / DESLIGADO</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Preview</source>
        <comment>toolbar button</comment>
        <translation>Visualizar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle Preview — Markdown / HTML / .ipynb / SQL cells (%1) — ON / OFF</source>
        <translation>Alternar Pré-visualização — Markdown / HTML / .ipynb / células SQL (%1) — LIGADO / DESLIGADO</translation>
    </message>
    <message>
        <location line="+38"/>
        <source>Open a file first</source>
        <translation>Abra um arquivo primeiro</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Select code first, then press Ctrl+I</source>
        <translation>Selecione o código primeiro e pressione Ctrl+I</translation>
    </message>
    <message>
        <location line="+101"/>
        <source>Unsaved edits from the last session were not replayed: %1.</source>
        <translation>As edições não salvas da última sessão não foram reaplicadas: %1.</translation>
    </message>
    <message>
        <location line="+265"/>
        <source>Another Notepatra window is restoring your saved session — this window opened separately and won&apos;t auto-save the session.</source>
        <translation>Outra janela do Notepatra está restaurando sua sessão salva — esta janela foi aberta separadamente e não salvará a sessão automaticamente.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>The previous Notepatra session didn&apos;t finish restoring — likely a file in your tab list hung on open.
Your tab list is preserved at:
%1
To retry, remove the problematic entry from that file, then rename it back to session.json.</source>
        <translation>A sessão anterior do Notepatra não terminou de ser restaurada — provavelmente um arquivo da sua lista de abas travou ao abrir.
Sua lista de abas foi preservada em:
%1
Para tentar de novo, remova a entrada problemática desse arquivo e renomeie-o de volta para session.json.</translation>
    </message>
    <message>
        <location line="+88"/>
        <source>The latest edits of tab &quot;%1&quot; were not replayed: %2.</source>
        <translation>As últimas edições da aba &quot;%1&quot; não foram reaplicadas: %2.</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>Session tab dropped — file could not be read: %1</source>
        <translation>Aba da sessão descartada — não foi possível ler o arquivo: %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+86"/>
        <source>Session tab dropped — file no longer exists: %1</source>
        <translation>Aba da sessão descartada — o arquivo não existe mais: %1</translation>
    </message>
    <message>
        <location line="+145"/>
        <source>…and %1 more</source>
        <translation>…e mais %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Notepatra — startup notices</source>
        <translation>Notepatra — avisos de inicialização</translation>
    </message>
    <message>
        <location line="+202"/>
        <source>File Deleted</source>
        <translation>Arquivo excluído</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The Git action took &quot;%1&quot; out of the folder.

Keep this file in editor?</source>
        <translation>A ação do Git tirou &quot;%1&quot; da pasta.

Manter este arquivo no editor?</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The file &quot;%1&quot; has been deleted by another program.

Keep this file in editor?</source>
        <translation>O arquivo &quot;%1&quot; foi excluído por outro programa.

Manter este arquivo no editor?</translation>
    </message>
    <message>
        <location line="+49"/>
        <source>File Changed</source>
        <translation>Arquivo alterado</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The Git action changed &quot;%1&quot;, and its tab has changes you have not saved.

Do you want to reload it?

  Yes = Reload from disk (lose your changes)
  No = Keep your version</source>
        <translation>A ação do Git alterou &quot;%1&quot;, e a aba dele tem alterações que você não salvou.

Deseja recarregá-lo?

  Sim = Recarregar do disco (perder suas alterações)
  Não = Manter a sua versão</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>The file &quot;%1&quot; has been modified by another program.

Do you want to reload it?

  Yes = Reload from disk (lose your changes)
  No = Keep your version</source>
        <translation>O arquivo &quot;%1&quot; foi modificado por outro programa.

Deseja recarregá-lo?

  Sim = Recarregar do disco (perder suas alterações)
  Não = Manter a sua versão</translation>
    </message>
    <message>
        <location line="+167"/>
        <source>Clear Recent Files</source>
        <translation>Limpar arquivos recentes</translation>
    </message>
    <message>
        <location line="+76"/>
        <location line="+435"/>
        <source>Open file(s)</source>
        <translation>Abrir arquivo(s)</translation>
    </message>
    <message>
        <location line="-431"/>
        <location line="+435"/>
        <source>Open folder</source>
        <translation>Abrir pasta</translation>
    </message>
    <message>
        <location line="-424"/>
        <location line="+435"/>
        <source>Workspace: %1</source>
        <translation>Espaço de trabalho: %1</translation>
    </message>
    <message>
        <location line="-432"/>
        <location line="+435"/>
        <source>Workspace set to %1 — enable Coding mode in the AI dock (%2) to browse it.</source>
        <translation>Espaço de trabalho definido como %1 — ative o modo Programação no painel da IA (%2) para navegar nele.</translation>
    </message>
    <message>
        <location line="-364"/>
        <source>Tab %1: %2</source>
        <extracomment>Compare picker entry: %1 = tab number, %2 = tab or file name.</extracomment>
        <translation>Aba %1: %2</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Tab %1: %2 ● untitled</source>
        <translation>Aba %1: %2 ● sem título</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Tab %1: %2 ● unsaved</source>
        <translation>Aba %1: %2 ● não salva</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Open at least 1 file first.</source>
        <translation>Abra pelo menos 1 arquivo primeiro.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Browse file from disk...</source>
        <translation>Procurar arquivo no disco...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>%1 — Select LEFT file</source>
        <translation>%1 — Selecionar o arquivo da ESQUERDA</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Left side:</source>
        <translation>Lado esquerdo:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>%1 — Select RIGHT file</source>
        <translation>%1 — Selecionar o arquivo da DIREITA</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Right side:</source>
        <translation>Lado direito:</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Select LEFT file</source>
        <translation>Selecionar o arquivo da ESQUERDA</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Select RIGHT file</source>
        <translation>Selecionar o arquivo da DIREITA</translation>
    </message>
    <message>
        <location line="+286"/>
        <source>Welcome</source>
        <translation>Boas-vindas</translation>
    </message>
    <message>
        <location line="+132"/>
        <location line="+50"/>
        <location line="+28"/>
        <location line="+15"/>
        <location line="+18"/>
        <source>Check for Updates</source>
        <translation>Verificar atualizações</translation>
    </message>
    <message>
        <location line="-107"/>
        <source>&lt;b&gt;Secure connection unavailable on this system.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra can&apos;t reach GitHub over HTTPS because the OpenSSL runtime isn&apos;t present. Open the release page in your browser to download the latest version manually.</source>
        <translation>&lt;b&gt;Conexão segura indisponível neste sistema.&lt;/b&gt;&lt;br&gt;&lt;br&gt;O Notepatra não consegue acessar o GitHub por HTTPS porque o runtime do OpenSSL não está presente. Abra a página de versões no navegador para baixar a versão mais recente manualmente.</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+54"/>
        <source>Open Releases Page</source>
        <translation>Abrir página de versões</translation>
    </message>
    <message>
        <location line="-53"/>
        <location line="+54"/>
        <source>Close</source>
        <translation>Fechar</translation>
    </message>
    <message>
        <location line="-9"/>
        <source>&lt;b&gt;Could not reach GitHub.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Reason: &lt;code&gt;%1&lt;/code&gt;&lt;br&gt;&lt;br&gt;%2</source>
        <extracomment>%1 = the network error, %2 = a one-sentence hint.</extracomment>
        <translation>&lt;b&gt;Não foi possível acessar o GitHub.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Motivo: &lt;code&gt;%1&lt;/code&gt;&lt;br&gt;&lt;br&gt;%2</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>This looks like a TLS/SSL problem — the OpenSSL runtime may be missing. Open the Releases page in your browser to download manually.</source>
        <translation>Parece ser um problema de TLS/SSL — o runtime do OpenSSL pode estar ausente. Abra a página de versões no navegador para baixar manualmente.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Check your internet connection and try again.</source>
        <translation>Verifique sua conexão com a internet e tente novamente.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>GitHub returned an unexpected response. Try again later.</source>
        <translation>O GitHub retornou uma resposta inesperada. Tente novamente mais tarde.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>GitHub returned a response with no release tag.</source>
        <translation>O GitHub retornou uma resposta sem tag de versão.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>You&apos;re on the latest version.

Notepatra v%1</source>
        <translation>Você está na versão mais recente.

Notepatra v%1</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>&lt;b&gt;A new version of Notepatra is available.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Installed: &lt;code&gt;v%1&lt;/code&gt;&lt;br&gt;Latest:&amp;nbsp;&amp;nbsp;&amp;nbsp;&amp;nbsp; &lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;Click &lt;b&gt;Download&lt;/b&gt; to open the release page in your browser.</source>
        <translation>&lt;b&gt;Uma nova versão do Notepatra está disponível.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Instalada: &lt;code&gt;v%1&lt;/code&gt;&lt;br&gt;Mais recente:&amp;nbsp;&amp;nbsp;&amp;nbsp;&amp;nbsp; &lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;Clique em &lt;b&gt;Baixar&lt;/b&gt; para abrir a página da versão no navegador.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Update Available</source>
        <translation>Atualização disponível</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Download</source>
        <translation>Baixar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Release Notes</source>
        <translation>Notas da versão</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Later</source>
        <translation>Mais tarde</translation>
    </message>
    <message>
        <location line="-4182"/>
        <source>Word wrap stays off for files over %1 MB: wrapping them would make the editor freeze.</source>
        <translation>A quebra de linha automática fica desligada em arquivos acima de %1 MB: quebrá-los congelaria o editor.</translation>
    </message>
    <message>
        <location line="+2713"/>
        <source>The unsaved text of tab &quot;%1&quot; could not be restored: its recovery file is missing.</source>
        <translation>Não foi possível restaurar o texto não salvo da aba &quot;%1&quot;: o arquivo de recuperação está faltando.</translation>
    </message>
    <message>
        <location filename="../src/mainwindow_gittool.cpp" line="-37"/>
        <source>Resolve conflicts - %1</source>
        <translation>Resolver conflitos - %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>All conflicts resolved. Save the file, then press Mark resolved in Tahni.</source>
        <translation>Todos os conflitos foram resolvidos. Salve o arquivo e clique em Marcar como resolvido no Tahni.</translation>
    </message>
</context>
<context>
    <name>McpBridge</name>
    <message>
        <location filename="../src/mcp_bridge.cpp" line="+560"/>
        <source>The text is %1 characters long; the preview leaves out %2 characters in the middle.</source>
        <translation>O texto tem %1 caracteres; a pré-visualização omite %2 caracteres do meio.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>
[... %1 characters not shown ...]
</source>
        <translation>
[... %1 caracteres não mostrados ...]
</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The text is %1 lines (%2 characters) long; the preview leaves out %3 lines in the middle.</source>
        <translation>O texto tem %1 linhas (%2 caracteres); a pré-visualização omite %3 linhas do meio.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>
[... %1 lines not shown ...]
</source>
        <translation>
[... %1 linhas não mostradas ...]
</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>... and %1 more</source>
        <translation>... e mais %1</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>[code points: %1]</source>
        <extracomment>Approval card: %1 lists the branch name&apos;s characters as U+XXXX code points.</extracomment>
        <translation>[pontos de código: %1]</translation>
    </message>
    <message>
        <location line="+1757"/>
        <source>insert %1 chars into &apos;%2&apos; at line %3, col %4</source>
        <translation>inserir %1 caracteres em &apos;%2&apos; na linha %3, coluna %4</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>insert %1 chars into &apos;%2&apos; at the cursor</source>
        <translation>inserir %1 caracteres em &apos;%2&apos; no cursor</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>(empty text)</source>
        <translation>(texto vazio)</translation>
    </message>
    <message>
        <location line="+48"/>
        <source>replace the selection in &apos;%1&apos; with %2 chars</source>
        <translation>substituir a seleção em &apos;%1&apos; por %2 caracteres</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>(delete the selection)</source>
        <translation>(excluir a seleção)</translation>
    </message>
    <message>
        <location line="+97"/>
        <source>replace every &apos;%1&apos; with &apos;%2&apos; in &apos;%3&apos;</source>
        <translation>substituir cada &apos;%1&apos; por &apos;%2&apos; em &apos;%3&apos;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>replace the first &apos;%1&apos; with &apos;%2&apos; in &apos;%3&apos;</source>
        <translation>substituir o primeiro &apos;%1&apos; por &apos;%2&apos; em &apos;%3&apos;</translation>
    </message>
    <message>
        <location line="+7"/>
        <location line="+1890"/>
        <source>Find:
</source>
        <extracomment>Card preview heading; the text to find follows on the next line.</extracomment>
        <translation>Localizar:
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

Substituir por:
</translation>
    </message>
    <message>
        <location line="-1889"/>
        <source>(nothing: the match is deleted)</source>
        <translation>(nada: a ocorrência é excluída)</translation>
    </message>
    <message>
        <location line="+106"/>
        <source>OVERWRITE — save &apos;%1&apos; to %2</source>
        <translation>SOBRESCREVER — salvar &apos;%1&apos; em %2</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>save &apos;%1&apos; to %2</source>
        <translation>salvar &apos;%1&apos; em %2</translation>
    </message>
    <message>
        <location line="+329"/>
        <source>create note &apos;%1&apos; (%2 chars)</source>
        <translation>criar a nota &apos;%1&apos; (%2 caracteres)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>(empty body)</source>
        <translation>(corpo vazio)</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>append %1 chars to &apos;%2&apos;</source>
        <translation>acrescentar %1 caracteres a &apos;%2&apos;</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>set reminder on &apos;%1&apos; for %2</source>
        <translation>definir lembrete em &apos;%1&apos; para %2</translation>
    </message>
    <message>
        <location line="+82"/>
        <location line="+377"/>
        <location line="+101"/>
        <location line="+1626"/>
        <source>OVERWRITE existing file: %1</source>
        <translation>SOBRESCREVER o arquivo existente: %1</translation>
    </message>
    <message>
        <location line="-2101"/>
        <source>export &apos;%1&apos; as %2 to %3</source>
        <translation>exportar &apos;%1&apos; como %2 para %3</translation>
    </message>
    <message>
        <location line="+131"/>
        <source>REPLACE the diagram source of &apos;%1&apos; with %2 chars (the canvas re-renders)</source>
        <translation>SUBSTITUIR o código-fonte do diagrama de &apos;%1&apos; por %2 caracteres (a tela de desenho é renderizada de novo)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>(empty source)</source>
        <translation>(código-fonte vazio)</translation>
    </message>
    <message>
        <location line="+240"/>
        <source>export query results from &apos;%1&apos; to %2</source>
        <translation>exportar os resultados da consulta de &apos;%1&apos; para %2</translation>
    </message>
    <message>
        <location line="+100"/>
        <source>export a chart as %1 to %2</source>
        <translation>exportar um gráfico como %1 para %2</translation>
    </message>
    <message>
        <location line="+194"/>
        <source>close_tab: close &apos;%1&apos; and DISCARD its unsaved changes (they will be lost)</source>
        <translation>close_tab: fechar &apos;%1&apos; e DESCARTAR as alterações não salvas (elas serão perdidas)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>close_tab: close &apos;%1&apos;. This kind of tab cannot report whether it holds unsaved work; anything typed or running in it is lost</source>
        <translation>close_tab: fechar &apos;%1&apos;. Este tipo de aba não consegue informar se contém trabalho não salvo; tudo o que foi digitado ou estiver em execução nela será perdido</translation>
    </message>
    <message>
        <source>save_all: save %1 modified file(s) to disk</source>
        <translation type="vanished">save_all: salvar %1 arquivo(s) modificado(s) no disco</translation>
    </message>
    <message>
        <source>save_all: save %1 modified file(s) to disk (%2 untitled tab(s) skipped)</source>
        <translation type="vanished">save_all: salvar %1 arquivo(s) modificado(s) no disco (%2 aba(s) sem título ignorada(s))</translation>
    </message>
    <message>
        <source>%1 in &apos;%2&apos;: %1 the last %3 edit(s)</source>
        <extracomment>%1 is the verb name undo or redo (kept in English), %2 the tab, %3 a count.</extracomment>
        <translation type="vanished">%1 em &apos;%2&apos;: %1 das últimas %3 edição(ões)</translation>
    </message>
    <message>
        <location line="+125"/>
        <source>transform_lines in &apos;%1&apos;: %2 on the selection</source>
        <extracomment>%2 is a line operation name (kept in English).</extracomment>
        <translation>transform_lines em &apos;%1&apos;: %2 na seleção</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>transform_lines in &apos;%1&apos;: %2 on the whole document</source>
        <translation>transform_lines em &apos;%1&apos;: %2 no documento inteiro</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>convert_case in &apos;%1&apos;: %2 case on the selection</source>
        <extracomment>%2 is a case mode name: upper, lower, proper, sentence or invert (kept in English).</extracomment>
        <translation>convert_case em &apos;%1&apos;: caixa %2 na seleção</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>convert_case in &apos;%1&apos;: %2 case on the whole document</source>
        <translation>convert_case em &apos;%1&apos;: caixa %2 no documento inteiro</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>comment_lines in &apos;%1&apos;: %2 %3 comments on lines %4-%5</source>
        <extracomment>%2 is toggle, comment or uncomment; %3 is line or block (both kept in English).</extracomment>
        <translation>comment_lines em &apos;%1&apos;: %2 comentários de %3 nas linhas %4-%5</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>line_edit in &apos;%1&apos;: %2 line %3</source>
        <extracomment>%2 is duplicate, delete, move_up or move_down (kept in English).</extracomment>
        <translation>line_edit em &apos;%1&apos;: %2 da linha %3</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>set_eol in &apos;%1&apos;: line endings to %2, converting every existing line ending</source>
        <extracomment>%2 is CRLF, LF or CR.</extracomment>
        <translation>set_eol em &apos;%1&apos;: fim de linha para %2, convertendo todos os fins de linha existentes</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>set_eol in &apos;%1&apos;: line endings to %2, for new lines only</source>
        <translation>set_eol em &apos;%1&apos;: fim de linha para %2, apenas para novas linhas</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>set_encoding in &apos;%1&apos;: save as %2 from now on (the text is unchanged; the tab becomes modified)</source>
        <translation>set_encoding em &apos;%1&apos;: salvar como %2 daqui em diante (o texto não muda; a aba fica modificada)</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>set_encoding in &apos;%1&apos;: RELOAD from disk decoded as %2 (UNSAVED CHANGES WILL BE LOST)</source>
        <translation>set_encoding em &apos;%1&apos;: RECARREGAR do disco decodificado como %2 (AS ALTERAÇÕES NÃO SALVAS SERÃO PERDIDAS)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>set_encoding in &apos;%1&apos;: RELOAD from disk decoded as %2</source>
        <translation>set_encoding em &apos;%1&apos;: RECARREGAR do disco decodificado como %2</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>reload_tab: reload &apos;%1&apos; from disk (UNSAVED CHANGES WILL BE LOST)</source>
        <translation>reload_tab: recarregar &apos;%1&apos; do disco (AS ALTERAÇÕES NÃO SALVAS SERÃO PERDIDAS)</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>rename_file: rename %1 to &apos;%2&apos; in the same folder (its unsaved changes are saved first)</source>
        <translation>rename_file: renomear %1 para &apos;%2&apos; na mesma pasta (as alterações não salvas são salvas antes)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>rename_file: rename %1 to &apos;%2&apos; in the same folder</source>
        <translation>rename_file: renomear %1 para &apos;%2&apos; na mesma pasta</translation>
    </message>
    <message>
        <location line="+321"/>
        <source>regex</source>
        <extracomment>Search-mode flag on an approval card, listed with commas before &quot;match&quot;.</extracomment>
        <translation>expressão regular</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>literal</source>
        <translation>texto literal</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>case-sensitive</source>
        <translation>diferencia maiúsculas/minúsculas</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>case-insensitive</source>
        <translation>não diferencia maiúsculas/minúsculas</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>whole word</source>
        <translation>palavra inteira</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>replace every %1 match of &apos;%2&apos; with &apos;%3&apos;</source>
        <extracomment>%1 is a comma-separated list of search flags (regex, case-sensitive, ...).</extracomment>
        <translation>substituir cada ocorrência de &apos;%2&apos; (%1) por &apos;%3&apos;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>replace the first %1 match of &apos;%2&apos; with &apos;%3&apos;</source>
        <translation>substituir a primeira ocorrência de &apos;%2&apos; (%1) por &apos;%3&apos;</translation>
    </message>
    <message>
        <source>apply_edit in %1 open tab(s): %2 (%3 match(es) in total)</source>
        <translation type="vanished">apply_edit em %1 aba(s) aberta(s): %2 (%3 ocorrência(s) no total)</translation>
    </message>
    <message>
        <source>apply_edit in &apos;%1&apos;: %2 (%3 match(es))</source>
        <translation type="vanished">apply_edit em &apos;%1&apos;: %2 (%3 ocorrência(s))</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>(nothing: each match is deleted)</source>
        <translation>(nada: cada ocorrência é excluída)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>

Matches per tab:
</source>
        <translation>

Ocorrências por aba:
</translation>
    </message>
    <message>
        <location line="+203"/>
        <source>AI tool (MCP) requests: %1</source>
        <extracomment>Approval card heading; %1 describes the requested change.</extracomment>
        <translation>Uma ferramenta de IA (MCP) solicita: %1</translation>
    </message>
    <message>
        <location line="+50"/>
        <source>Approve</source>
        <translation>Aprovar</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Deny</source>
        <translation>Negar</translation>
    </message>
    <message>
        <location line="+49"/>
        <source>Auto-deny in %1:%2</source>
        <translation>Negação automática em %1:%2</translation>
    </message>
    <message>
        <source>git add in %1: stage %2 file(s)</source>
        <translation type="vanished">git add em %1: adicionar %2 arquivo(s) ao stage</translation>
    </message>
    <message>
        <source>git reset in %1: unstage %2 file(s) (the working copy is kept)</source>
        <translation type="vanished">git reset em %1: remover %2 arquivo(s) do stage (a cópia de trabalho é mantida)</translation>
    </message>
    <message>
        <source>git checkout -- in %1: discard the uncommitted changes in %2 file(s)</source>
        <translation type="vanished">git checkout -- em %1: descartar as alterações sem commit em %2 arquivo(s)</translation>
    </message>
    <message>
        <source>Data loss: the working-tree changes in these files are thrown away and cannot be recovered. Each file goes back to its staged (or last committed) content; staged changes are kept and untracked files are never touched.</source>
        <translation type="vanished">Perda de dados: as alterações da árvore de trabalho nestes arquivos são descartadas e não podem ser recuperadas. Cada arquivo volta ao conteúdo do stage (ou do último commit); as alterações no stage são mantidas e arquivos não rastreados nunca são tocados.</translation>
    </message>
    <message>
        <location filename="../src/mcp_bridge_git.cpp" line="+381"/>
        <source>Staged files on the credential deny-list: %1</source>
        <translation>Arquivos no stage que estão na lista de bloqueio de credenciais: %1</translation>
    </message>
    <message>
        <source>git commit on branch &apos;%1&apos; in %2: %3 staged file(s); hooks run</source>
        <translation type="vanished">git commit na branch &apos;%1&apos; em %2: %3 arquivo(s) no stage; os hooks são executados</translation>
    </message>
    <message numerus="yes">
        <location line="-77"/>
        <source>discard the uncommitted changes (staged and unstaged) in %n file(s) in %1</source>
        <translation>
            <numerusform>descartar as alterações sem commit (no stage e fora dele) em %n arquivo em %1</numerusform>
            <numerusform>descartar as alterações sem commit (no stage e fora dele) em %n arquivos em %1</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>and delete %n untracked file(s)</source>
        <translation>
            <numerusform>e excluir %n arquivo não rastreado</numerusform>
            <numerusform>e excluir %n arquivos não rastreados</numerusform>
        </translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Deleted:</source>
        <translation>Excluídos:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Data loss risk: the uncommitted changes in these files are thrown away (staged ones too). A safety copy is kept, so Undo in Tahni (or git_undo) can bring them back.</source>
        <translation>Risco de perda de dados: as alterações sem commit nestes arquivos são descartadas (inclusive as do stage). Uma cópia de segurança é mantida, então Desfazer no Tahni (ou git_undo) pode trazê-las de volta.</translation>
    </message>
    <message numerus="yes">
        <location line="+70"/>
        <source>git commit --amend on branch &apos;%1&apos; in %2: replace the last commit (%n staged file(s) added); hooks run</source>
        <translation>
            <numerusform>git commit --amend na branch &apos;%1&apos; em %2: substituir o último commit (%n arquivo do stage adicionado); os hooks são executados</numerusform>
            <numerusform>git commit --amend na branch &apos;%1&apos; em %2: substituir o último commit (%n arquivos do stage adicionados); os hooks são executados</numerusform>
        </translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Message:
%1

Staged files:
%2</source>
        <translation>Mensagem:
%1

Arquivos no stage:
%2</translation>
    </message>
    <message>
        <location line="+65"/>
        <source>create branch &apos;%1&apos; at the current commit of &apos;%2&apos; in %3 and switch to it</source>
        <translation>criar a branch &apos;%1&apos; no commit atual de &apos;%2&apos; em %3 e mudar para ela</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>create branch &apos;%1&apos; at the current commit of &apos;%2&apos; in %3</source>
        <translation>criar a branch &apos;%1&apos; no commit atual de &apos;%2&apos; em %3</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>create branch &apos;%1&apos; at &apos;%2&apos; in %3 and switch to it</source>
        <translation>criar a branch &apos;%1&apos; em &apos;%2&apos; em %3 e mudar para ela</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>create branch &apos;%1&apos; at &apos;%2&apos; in %3</source>
        <translation>criar a branch &apos;%1&apos; em &apos;%2&apos; em %3</translation>
    </message>
    <message>
        <location line="+66"/>
        <source>switch branch in %1: &apos;%2&apos; -&gt; &apos;%3&apos; (git refuses if it would overwrite local changes; open files reload from disk)</source>
        <translation>mudar de branch em %1: &apos;%2&apos; -&gt; &apos;%3&apos; (o git recusa se isso sobrescrever alterações locais; os arquivos abertos são recarregados do disco)</translation>
    </message>
    <message numerus="yes">
        <location line="+79"/>
        <source>git stash push in %1: set aside the changes in %n tracked file(s) (untracked files stay)</source>
        <translation>
            <numerusform>git stash push em %1: guardar as alterações de %n arquivo rastreado (os não rastreados ficam)</numerusform>
            <numerusform>git stash push em %1: guardar as alterações de %n arquivos rastreados (os não rastreados ficam)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+33"/>
        <source>git stash drop in %1: delete stash@{%2} (&apos;%3&apos;)</source>
        <translation>git stash drop em %1: excluir stash@{%2} (&apos;%3&apos;)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>A copy is kept, so Undo in Tahni (or git_undo) can bring the stash back.</source>
        <translation>Uma cópia é mantida, então Desfazer no Tahni (ou git_undo) pode trazer o stash de volta.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>git stash %1 in %2: re-apply stash@{%3} (&apos;%4&apos;) and drop it if it applies cleanly</source>
        <extracomment>%1 is the git stash action, pop or apply (kept in English).</extracomment>
        <translation>git stash %1 em %2: reaplicar stash@{%3} (&apos;%4&apos;) e removê-lo se for aplicado sem conflitos</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>git stash %1 in %2: re-apply stash@{%3} (&apos;%4&apos;) and keep it</source>
        <translation>git stash %1 em %2: reaplicar stash@{%3} (&apos;%4&apos;) e mantê-lo</translation>
    </message>
    <message numerus="yes">
        <location line="+39"/>
        <source>git fetch --all --prune in %1: download what is new from %n remote(s) (network; your files and branches do not change)</source>
        <translation>
            <numerusform>git fetch --all --prune em %1: baixar as novidades de %n remoto (rede; seus arquivos e branches não mudam)</numerusform>
            <numerusform>git fetch --all --prune em %1: baixar as novidades de %n remotos (rede; seus arquivos e branches não mudam)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+372"/>
        <source>undo in %1: %2</source>
        <translation>desfazer em %1: %2</translation>
    </message>
    <message numerus="yes">
        <location line="+390"/>
        <source>rewrite history of &apos;%1&apos; in %2: the newest %n commit(s) become %3</source>
        <translation>
            <numerusform>reescrever o histórico de &apos;%1&apos; em %2: %n commit mais recente vira %3</numerusform>
            <numerusform>reescrever o histórico de &apos;%1&apos; em %2: os %n commits mais recentes viram %3</numerusform>
        </translation>
    </message>
    <message>
        <source>Commit ids change. A backup is kept, so Undo in the Git tool (or git_undo) puts the history back.</source>
        <translation type="vanished">Os ids dos commits mudam. Um backup é mantido, então Desfazer na ferramenta Git (ou git_undo) restaura o histórico.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Commit ids change. A backup is kept, so Undo in Tahni (or git_undo) puts the history back.</source>
        <translation>Os ids dos commits mudam. Um backup é mantido, então Desfazer no Tahni (ou git_undo) restaura o histórico.</translation>
    </message>
    <message numerus="yes">
        <location line="+4"/>
        <source>%n of these commits are already on the server.</source>
        <translation>
            <numerusform>%n destes commits já está no servidor.</numerusform>
            <numerusform>%n destes commits já estão no servidor.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+36"/>
        <source>git merge --no-ff &apos;%1&apos; into &apos;%2&apos; in %3 (always makes a merge commit; stops on conflicts)</source>
        <translation>git merge --no-ff &apos;%1&apos; em &apos;%2&apos; em %3 (sempre cria um commit de mesclagem; para em caso de conflitos)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>git merge &apos;%1&apos; into &apos;%2&apos; in %3 (stops on conflicts)</source>
        <translation>git merge &apos;%1&apos; em &apos;%2&apos; em %3 (para em caso de conflitos)</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>git revert %1 in %2: add a new commit on &apos;%3&apos; that undoes it (stops on conflicts)</source>
        <translation>git revert %1 em %2: adicionar um novo commit em &apos;%3&apos; que o desfaz (para em caso de conflitos)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>git cherry-pick %1 in %2: copy it onto &apos;%3&apos; as a new commit (stops on conflicts)</source>
        <translation>git cherry-pick %1 em %2: copiá-lo para &apos;%3&apos; como um novo commit (para em caso de conflitos)</translation>
    </message>
    <message numerus="yes">
        <location line="+70"/>
        <source>mark %n file(s) as resolved in %1 (git add)</source>
        <translation>
            <numerusform>marcar %n arquivo como resolvido em %1 (git add)</numerusform>
            <numerusform>marcar %n arquivos como resolvidos em %1 (git add)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+16"/>
        <source>resolve %n conflicted file(s) in %1 by keeping our side (the current branch)</source>
        <translation>
            <numerusform>resolver %n arquivo em conflito em %1 mantendo o nosso lado (a branch atual)</numerusform>
            <numerusform>resolver %n arquivos em conflito em %1 mantendo o nosso lado (a branch atual)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>resolve %n conflicted file(s) in %1 by keeping their side (the incoming change)</source>
        <translation>
            <numerusform>resolver %n arquivo em conflito em %1 mantendo o lado deles (a alteração recebida)</numerusform>
            <numerusform>resolver %n arquivos em conflito em %1 mantendo o lado deles (a alteração recebida)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The other side&apos;s changes in these files are dropped. Undo in Tahni (or git_undo) brings them back.</source>
        <translation>As alterações do outro lado nestes arquivos são descartadas. Desfazer no Tahni (ou git_undo) as traz de volta.</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>continue the %1 in progress in %2</source>
        <translation>continuar o %1 em andamento em %2</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>abort the %1 in progress in %2 and go back to how things were before it started</source>
        <translation>abortar o %1 em andamento em %2 e voltar ao estado de antes de ele começar</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Changes made while resolving are thrown away. A safety copy of your files is kept.</source>
        <translation>As alterações feitas durante a resolução são descartadas. Uma cópia de segurança dos seus arquivos é mantida.</translation>
    </message>
    <message>
        <location line="+53"/>
        <source>create tag &apos;%1&apos; at %2 in %3</source>
        <translation>criar a tag &apos;%1&apos; em %2 em %3</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>create annotated tag &apos;%1&apos; at %2 in %3</source>
        <translation>criar a tag anotada &apos;%1&apos; em %2 em %3</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>delete tag &apos;%1&apos; in %2 (only here, not on the server)</source>
        <translation>excluir a tag &apos;%1&apos; em %2 (só aqui, não no servidor)</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>git push %1 tag &apos;%2&apos; from %3 (network)</source>
        <translation>git push %1 da tag &apos;%2&apos; a partir de %3 (rede)</translation>
    </message>
    <message>
        <location line="+91"/>
        <source>check that %1 answers (git ls-remote; network; nothing changes)</source>
        <translation>verificar se %1 responde (git ls-remote; rede; nada muda)</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>git remote add &apos;%1&apos; %2 in %3</source>
        <translation>git remote add &apos;%1&apos; %2 em %3</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>point remote &apos;%1&apos; at %2 in %3</source>
        <translation>apontar o remoto &apos;%1&apos; para %2 em %3</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>rename remote &apos;%1&apos; to &apos;%2&apos; in %3</source>
        <translation>renomear o remoto &apos;%1&apos; para &apos;%2&apos; em %3</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>remove remote &apos;%1&apos; from %2</source>
        <translation>remover o remoto &apos;%1&apos; de %2</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Its remote-tracking branches go too. Undo in Tahni (or git_undo) adds it back.</source>
        <translation>As branches de rastreamento remoto dele também saem. Desfazer no Tahni (ou git_undo) o adiciona de volta.</translation>
    </message>
    <message>
        <location line="+82"/>
        <source>create local branch &apos;%1&apos; tracking &apos;%2&apos; in %3 and switch to it</source>
        <translation>criar a branch local &apos;%1&apos; rastreando &apos;%2&apos; em %3 e mudar para ela</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>create local branch &apos;%1&apos; tracking &apos;%2&apos; in %3</source>
        <translation>criar a branch local &apos;%1&apos; rastreando &apos;%2&apos; em %3</translation>
    </message>
    <message>
        <location line="+40"/>
        <source>git push -u %1 %2 in %3: publish &apos;%2&apos; and link it (network; never forced)</source>
        <translation>git push -u %1 %2 em %3: publicar &apos;%2&apos; e vinculá-la (rede; nunca forçado)</translation>
    </message>
    <message>
        <location line="+53"/>
        <source>delete branch &apos;%1&apos; on the server &apos;%2&apos; (from %3; network)</source>
        <translation>excluir a branch &apos;%1&apos; no servidor &apos;%2&apos; (a partir de %3; rede)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Notepatra has no copy of this branch, so it cannot be restored afterwards.</source>
        <translation>O Notepatra não tem cópia desta branch, então ela não poderá ser restaurada depois.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>It goes for everyone using the server. Undo in Tahni (or git_undo) can upload it again.</source>
        <translation>Ela some para todos que usam o servidor. Desfazer no Tahni (ou git_undo) pode enviá-la de novo.</translation>
    </message>
    <message>
        <location line="+65"/>
        <source>rename branch &apos;%1&apos; to &apos;%2&apos; in %3</source>
        <translation>renomear a branch &apos;%1&apos; para &apos;%2&apos; em %3</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>delete branch &apos;%1&apos; in %2, even if it has commits no other branch has (it was at %3)</source>
        <translation>excluir a branch &apos;%1&apos; em %2, mesmo que tenha commits que nenhuma outra branch tem (estava em %3)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>delete branch &apos;%1&apos; in %2 (it was at %3)</source>
        <translation>excluir a branch &apos;%1&apos; em %2 (estava em %3)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Its last commit is kept, so Undo in Tahni (or git_undo) can bring the branch back.</source>
        <translation>O último commit dela é mantido, então Desfazer no Tahni (ou git_undo) pode trazer a branch de volta.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>link branch &apos;%1&apos; to &apos;%2&apos; in %3 (pull and push use it)</source>
        <translation>vincular a branch &apos;%1&apos; a &apos;%2&apos; em %3 (pull e push a usam)</translation>
    </message>
    <message>
        <location line="+94"/>
        <source>git reset --%1 in %2: move &apos;%3&apos; to %4</source>
        <translation>git reset --%1 em %2: mover &apos;%3&apos; para %4</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Commits that leave the branch:</source>
        <translation>Commits que saem da branch:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Uncommitted changes thrown away:</source>
        <translation>Alterações sem commit descartadas:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Data loss risk: uncommitted changes in tracked files are thrown away. A safety copy is kept, so Undo in Tahni (or git_undo) can bring them back.</source>
        <translation>Risco de perda de dados: as alterações sem commit nos arquivos rastreados são descartadas. Uma cópia de segurança é mantida, então Desfazer no Tahni (ou git_undo) pode trazê-las de volta.</translation>
    </message>
    <message>
        <location line="+45"/>
        <source>set your git name and email for every repository (global) to %1 &lt;%2&gt;</source>
        <translation>definir seu nome e e-mail do git para todos os repositórios (global) como %1 &lt;%2&gt;</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>set your git name and email for %3 to %1 &lt;%2&gt;</source>
        <translation>definir seu nome e e-mail do git para %3 como %1 &lt;%2&gt;</translation>
    </message>
    <message>
        <location line="+94"/>
        <source>git clone %1 into %2 (network)</source>
        <translation>git clone %1 em %2 (rede)</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>git init in %1: start keeping versions of this folder</source>
        <translation>git init em %1: começar a guardar versões desta pasta</translation>
    </message>
    <message>
        <source>git stash push -u in %1: set aside the changes in %2 file(s), untracked ones included</source>
        <translation type="vanished">git stash push -u em %1: guardar as alterações de %2 arquivo(s), incluindo os não rastreados</translation>
    </message>
    <message>
        <source>git stash push -u in %1: set aside the changes in %2 file(s), untracked ones included (&apos;%3&apos;)</source>
        <extracomment>%3 is the stash message the client supplied.</extracomment>
        <translation type="vanished">git stash push -u em %1: guardar as alterações de %2 arquivo(s), incluindo os não rastreados (&apos;%3&apos;)</translation>
    </message>
    <message>
        <location line="-1846"/>
        <source>git stash %1 in %2: re-apply the latest stash (stash@{0}) and drop it if it applies cleanly</source>
        <extracomment>%1 is the git stash action, pop or apply (kept in English).</extracomment>
        <translation>git stash %1 em %2: reaplicar o stash mais recente (stash@{0}) e removê-lo se for aplicado sem conflitos</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>git stash %1 in %2: re-apply the latest stash (stash@{0}) and keep it</source>
        <translation>git stash %1 em %2: reaplicar o stash mais recente (stash@{0}) e mantê-lo</translation>
    </message>
    <message>
        <location line="-37"/>
        <location line="+1160"/>
        <source>Message:
</source>
        <translation>Mensagem:
</translation>
    </message>
    <message>
        <source>git fetch from remote &apos;%1&apos; in %2 (network)</source>
        <translation type="vanished">git fetch do remoto &apos;%1&apos; em %2 (rede)</translation>
    </message>
    <message>
        <location line="-1005"/>
        <source>git pull --ff-only: fast-forward &apos;%1&apos; to &apos;%2&apos; in %3 (network; refused if the branches diverged)</source>
        <translation>git pull --ff-only: avançar &apos;%1&apos; até &apos;%2&apos; em %3 (rede; recusado se as branches divergiram)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>git pull: merge &apos;%2&apos; into &apos;%1&apos; in %3 (network; may create a merge commit or stop on conflicts)</source>
        <translation>git pull: mesclar &apos;%2&apos; em &apos;%1&apos; em %3 (rede; pode criar um commit de mesclagem ou parar em caso de conflitos)</translation>
    </message>
    <message>
        <location line="+89"/>
        <source>git push -u: send &apos;%1&apos; to &apos;%2&apos; in %3 and link them (network; never forced)</source>
        <translation>git push -u: enviar &apos;%1&apos; para &apos;%2&apos; em %3 e vinculá-las (rede; nunca forçado)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>git push: send &apos;%1&apos; to &apos;%2&apos; in %3 (network; never forced)</source>
        <translation>git push: enviar &apos;%1&apos; para &apos;%2&apos; em %3 (rede; nunca forçado)</translation>
    </message>
    <message>
        <location filename="../src/mcp_bridge.cpp" line="+243"/>
        <source>stage hunk %1 of %2 (%3) into the git index</source>
        <translation>adicionar o bloco %1 de %2 (%3) ao índice do git</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>revert hunk %1 of %2 (%3) in the working copy</source>
        <translation>reverter o bloco %1 de %2 (%3) na cópia de trabalho</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Data loss: the lines this hunk added or changed are removed from the file and cannot be recovered.</source>
        <translation>Perda de dados: as linhas que este bloco adicionou ou alterou são removidas do arquivo e não podem ser recuperadas.</translation>
    </message>
    <message>
        <location line="+60"/>
        <source>resolve conflict %1 in %2 (lines %3-%4) taking both sides (ours, then theirs), then save the file</source>
        <translation>resolver o conflito %1 em %2 (linhas %3-%4) ficando com os dois lados (ours, depois theirs) e salvar o arquivo</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>resolve conflict %1 in %2 (lines %3-%4) taking %5, then save the file</source>
        <extracomment>%5 is ours or theirs (kept in English).</extracomment>
        <translation>resolver o conflito %1 em %2 (linhas %3-%4) ficando com %5 e salvar o arquivo</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>(the region becomes empty)</source>
        <translation>(a região fica vazia)</translation>
    </message>
    <message>
        <location line="+74"/>
        <source>unknown</source>
        <extracomment>Shown on an approval card when a reminder&apos;s due time is unknown.</extracomment>
        <translation>desconhecido</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>delete the reminder on note &apos;%1&apos; (due %2)</source>
        <translation>excluir o lembrete da nota &apos;%1&apos; (vence em %2)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>dismiss the reminder on note &apos;%1&apos; (due %2); it will not fire again</source>
        <translation>dispensar o lembrete da nota &apos;%1&apos; (vence em %2); ele não disparará de novo</translation>
    </message>
    <message>
        <source>snooze the reminder on note &apos;%1&apos; for %2 minute(s), until %3</source>
        <translation type="vanished">adiar o lembrete da nota &apos;%1&apos; por %2 minuto(s), até %3</translation>
    </message>
    <message numerus="yes">
        <location line="-1244"/>
        <source>save_all: save %n modified file(s) to disk</source>
        <translation>
            <numerusform>save_all: salvar %n arquivo modificado no disco</numerusform>
            <numerusform>save_all: salvar %n arquivos modificados no disco</numerusform>
        </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>save_all: save %1 to disk (%2 skipped)</source>
        <extracomment>%1 = &quot;N modified file(s)&quot;, %2 = &quot;N untitled tab(s)&quot;.</extracomment>
        <translation>save_all: salvar %1 no disco (exceto %2)</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n modified file(s)</source>
        <translation>
            <numerusform>%n arquivo modificado</numerusform>
            <numerusform>%n arquivos modificados</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n untitled tab(s)</source>
        <translation>
            <numerusform>%n aba sem título</numerusform>
            <numerusform>%n abas sem título</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+47"/>
        <source>%1 in &apos;%2&apos;: %1 the last %n edit(s)</source>
        <extracomment>%1 is the verb name undo or redo (kept in English), %2 the tab, %n the number of edits.</extracomment>
        <translation>
            <numerusform>%1 em &apos;%2&apos;: %1 de %n edição (a última)</numerusform>
            <numerusform>%1 em &apos;%2&apos;: %1 das últimas %n edições</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>apply_edit in %1 open tab(s): %2 (%n match(es) in total)</source>
        <extracomment>%1 = number of open tabs, %2 = the edit; %n = matches in total.</extracomment>
        <translation type="vanished">
            <numerusform>apply_edit em %1 aba(s) aberta(s): %2 (%n ocorrência no total)</numerusform>
            <numerusform>apply_edit em %1 aba(s) aberta(s): %2 (%n ocorrências no total)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+467"/>
        <source>apply_edit in %1: %2 (%n match(es) in total)</source>
        <extracomment>%1 = &quot;N open tab(s)&quot;, %2 = the edit; %n = matches in total.</extracomment>
        <translation>
            <numerusform>apply_edit em %1: %2 (%n ocorrência no total)</numerusform>
            <numerusform>apply_edit em %1: %2 (%n ocorrências no total)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n open tab(s)</source>
        <translation>
            <numerusform>%n aba aberta</numerusform>
            <numerusform>%n abas abertas</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+4"/>
        <source>apply_edit in &apos;%1&apos;: %2 (%n match(es))</source>
        <translation>
            <numerusform>apply_edit em &apos;%1&apos;: %2 (%n ocorrência)</numerusform>
            <numerusform>apply_edit em &apos;%1&apos;: %2 (%n ocorrências)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location filename="../src/mcp_bridge_git.cpp" line="-676"/>
        <source>git add in %1: stage %n file(s)</source>
        <translation>
            <numerusform>git add em %1: adicionar %n arquivo ao stage</numerusform>
            <numerusform>git add em %1: adicionar %n arquivos ao stage</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+34"/>
        <source>git reset in %1: unstage %n file(s) (the working copy is kept)</source>
        <translation>
            <numerusform>git reset em %1: remover %n arquivo do stage (a cópia de trabalho é mantida)</numerusform>
            <numerusform>git reset em %1: remover %n arquivos do stage (a cópia de trabalho é mantida)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>git checkout -- in %1: discard the uncommitted changes in %n file(s)</source>
        <translation type="vanished">
            <numerusform>git checkout -- em %1: descartar as alterações sem commit em %n arquivo</numerusform>
            <numerusform>git checkout -- em %1: descartar as alterações sem commit em %n arquivos</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+163"/>
        <source>git commit on branch &apos;%1&apos; in %2: %n staged file(s); hooks run</source>
        <translation>
            <numerusform>git commit na branch &apos;%1&apos; em %2: %n arquivo no stage; os hooks são executados</numerusform>
            <numerusform>git commit na branch &apos;%1&apos; em %2: %n arquivos no stage; os hooks são executados</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+149"/>
        <source>switch branch in %1: &apos;%2&apos; -&gt; &apos;%3&apos;, throwing away the uncommitted changes in %n file(s) (open files reload from disk)</source>
        <translation>
            <numerusform>mudar de branch em %1: &apos;%2&apos; -&gt; &apos;%3&apos;, descartando as alterações sem commit em %n arquivo (os arquivos abertos são recarregados do disco)</numerusform>
            <numerusform>mudar de branch em %1: &apos;%2&apos; -&gt; &apos;%3&apos;, descartando as alterações sem commit em %n arquivos (os arquivos abertos são recarregados do disco)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Data loss risk: uncommitted changes are thrown away. A safety copy is kept, so Undo in Tahni (or git_undo) can bring them back.</source>
        <translation>Risco de perda de dados: as alterações sem commit são descartadas. Uma cópia de segurança é mantida, então Desfazer no Tahni (ou git_undo) pode trazê-las de volta.</translation>
    </message>
    <message numerus="yes">
        <location line="+57"/>
        <source>git stash push -u in %1: set aside the changes in %n file(s), untracked ones included</source>
        <translation>
            <numerusform>git stash push -u em %1: guardar as alterações de %n arquivo, incluindo os não rastreados</numerusform>
            <numerusform>git stash push -u em %1: guardar as alterações de %n arquivos, incluindo os não rastreados</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+5"/>
        <source>git stash push -u in %1: set aside the changes in %n file(s), untracked ones included (&apos;%2&apos;)</source>
        <translation>
            <numerusform>git stash push -u em %1: guardar as alterações de %n arquivo, incluindo os não rastreados (&apos;%2&apos;)</numerusform>
            <numerusform>git stash push -u em %1: guardar as alterações de %n arquivos, incluindo os não rastreados (&apos;%2&apos;)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location filename="../src/mcp_bridge.cpp" line="+725"/>
        <source>snooze the reminder on note &apos;%1&apos; for %n minute(s), until %2</source>
        <translation>
            <numerusform>adiar o lembrete da nota &apos;%1&apos; por %n minuto, até %2</numerusform>
            <numerusform>adiar o lembrete da nota &apos;%1&apos; por %n minutos, até %2</numerusform>
        </translation>
    </message>
    <message>
        <location line="+47"/>
        <source>rename note &apos;%1&apos; to &apos;%2&apos; (the file is renamed to match)</source>
        <translation>renomear a nota &apos;%1&apos; para &apos;%2&apos; (o arquivo é renomeado para corresponder)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>move note &apos;%1&apos; to the Noter Trash (restore_note brings it back)</source>
        <translation>mover a nota &apos;%1&apos; para a Lixeira do Noter (restore_note a traz de volta)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>restore note &apos;%1&apos; from the Noter Trash to the Inbox</source>
        <translation>restaurar a nota &apos;%1&apos; da Lixeira do Noter para a Caixa de entrada</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>This cannot be undone: the note and its backup copies are deleted from disk.</source>
        <translation>Isso não pode ser desfeito: a nota e suas cópias de backup são excluídas do disco.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>permanently delete note &apos;%1&apos; from the Noter Trash</source>
        <translation>excluir permanentemente a nota &apos;%1&apos; da Lixeira do Noter</translation>
    </message>
    <message>
        <location line="+53"/>
        <source>export note &apos;%1&apos; as %2 to %3 (images go to a .assets folder next to it)</source>
        <translation>exportar a nota &apos;%1&apos; como %2 para %3 (as imagens vão para uma pasta .assets ao lado)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>export note &apos;%1&apos; as %2 to %3</source>
        <translation>exportar a nota &apos;%1&apos; como %2 para %3</translation>
    </message>
    <message>
        <location line="+243"/>
        <source>change preference %1: %2 -&gt; %3 (applied to every open editor and saved)</source>
        <extracomment>%1 is a preference key (kept in English); %2 and %3 the old and new values.</extracomment>
        <translation>alterar a preferência %1: %2 -&gt; %3 (aplicado a todos os editores abertos e salvo)</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>set the workspace folder to %1 (was: %2). Read tools such as search_project and the git tools then see the files under it.</source>
        <translation>definir a pasta do espaço de trabalho como %1 (antes: %2). Ferramentas de leitura como search_project e as ferramentas do git passam a ver os arquivos dentro dela.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>none</source>
        <comment>no previous workspace folder</comment>
        <translation>nenhuma</translation>
    </message>
    <message>
        <location line="+48"/>
        <source>driver %1, database %2</source>
        <extracomment>Approval card: a saved database connection. %1 is a Qt SQL driver name.</extracomment>
        <translation>driver %1, banco de dados %2</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>driver %1, database %2, host %3</source>
        <extracomment>Approval card: a saved database connection. %3 is host or host:port.</extracomment>
        <translation>driver %1, banco de dados %2, host %3</translation>
    </message>
    <message>
        <location line="+93"/>
        <source>This changes data in the database. Notepatra cannot undo it.</source>
        <translation>Isso altera dados no banco de dados. O Notepatra não pode desfazer essa alteração.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>run SQL on connection &apos;%1&apos; (%2): 1 statement</source>
        <translation>executar SQL na conexão &apos;%1&apos; (%2): 1 instrução</translation>
    </message>
    <message>
        <location line="+48"/>
        <source>delete the saved database connection &apos;%1&apos; (%2). The database itself is not touched.</source>
        <translation>excluir a conexão de banco de dados salva &apos;%1&apos; (%2). O banco de dados em si não é tocado.</translation>
    </message>
    <message>
        <location line="+110"/>
        <source>The saved password and connection options are cleared because the server or account changes; the user re-enters them in Manage Connections.</source>
        <translation>A senha salva e as opções de conexão são apagadas porque o servidor ou a conta mudam; o usuário as informa de novo em Gerenciar conexões.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>add the database connection &apos;%1&apos; (no password is stored; the user enters it in Manage Connections)</source>
        <translation>adicionar a conexão de banco de dados &apos;%1&apos; (nenhuma senha é armazenada; o usuário a informa em Gerenciar conexões)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>update the database connection &apos;%1&apos;</source>
        <translation>atualizar a conexão de banco de dados &apos;%1&apos;</translation>
    </message>
    <message>
        <location line="+10"/>
        <location line="+4"/>
        <source>loopback: this machine</source>
        <translation>loopback: esta máquina</translation>
    </message>
    <message>
        <location line="-1"/>
        <source>resolved by DNS when sent</source>
        <translation>resolvido por DNS no envio</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>link-local network address</source>
        <translation>endereço de rede link-local</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>private network address</source>
        <translation>endereço de rede privada</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>public address</source>
        <translation>endereço público</translation>
    </message>
    <message>
        <location line="+150"/>
        <source>send HTTP %1 to %2://%3%4%5</source>
        <extracomment>%1 is the HTTP method; %2://%3%4%5 together form the URL (scheme, host, :port, path).</extracomment>
        <translation>enviar HTTP %1 para %2://%3%4%5</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Host: %1 (%2)</source>
        <extracomment>%2 says what kind of address the host is (loopback, private network, ...).</extracomment>
        <translation>Host de destino: %1 (%2)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Query string: %1 characters (not shown)</source>
        <translation>String de consulta: %1 caracteres (não mostrada)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Headers: %1</source>
        <translation>Cabeçalhos: %1</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>none</source>
        <comment>no HTTP headers</comment>
        <translation>nenhum</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Body: %1 bytes</source>
        <translation>Corpo: %1 bytes</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Variables from: the .http file only (no environment)</source>
        <translation>Variáveis de: apenas o arquivo .http (sem ambiente)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Variables from: environment &apos;%1&apos; and the .http file</source>
        <translation>Variáveis de: ambiente &apos;%1&apos; e o arquivo .http</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Exactly this request is sent: variables were resolved for this card and are not resolved again. Redirects are not followed; 30 s timeout. The REST Client tab shows the response; its own request fields are left as they are.</source>
        <translation>Exatamente esta requisição é enviada: as variáveis foram resolvidas para este cartão e não são resolvidas de novo. Redirecionamentos não são seguidos; tempo limite de 30 s. A aba do Cliente REST mostra a resposta; os próprios campos de requisição dela ficam como estão.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>History keeps the request as written ({{variables}} unexpanded) with secrets as &lt;redacted&gt;: secret headers (Authorization, Cookie, any *key* header), URL user-info and token-like query values, and secret-named fields of a JSON or form body; any other body is kept only if it is under 4 KB of text.</source>
        <translation>O histórico guarda a requisição como foi escrita ({{variables}} não expandidas) com os segredos como &lt;redacted&gt;: cabeçalhos secretos (Authorization, Cookie, qualquer cabeçalho *key*), informações de usuário da URL e valores de consulta parecidos com tokens, e campos com nome de segredo em um corpo JSON ou de formulário; qualquer outro corpo só é mantido se tiver menos de 4 KB de texto.</translation>
    </message>
    <message>
        <location line="+36"/>
        <source>clear the recent files list (%1 entries; the files themselves are not touched)</source>
        <translation>limpar a lista de arquivos recentes (%1 entradas; os próprios arquivos não são tocados)</translation>
    </message>
</context>
<context>
    <name>MergeHelperWidget</name>
    <message>
        <location filename="../src/merge_helper_widget.cpp" line="+122"/>
        <source>ours</source>
        <comment>git merge: our side of a conflict</comment>
        <translation>nosso</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>theirs</source>
        <comment>git merge: their side of a conflict</comment>
        <translation>deles</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Conflict %1/%2 — %3 ↔ %4 (line %5)</source>
        <translation>Conflito %1/%2 — %3 ↔ %4 (linha %5)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Take ours</source>
        <translation>Ficar com o nosso</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Take theirs</source>
        <translation>Ficar com o deles</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Take both</source>
        <translation>Ficar com ambos</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Jump →</source>
        <translation>Ir →</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>▼ Conflict %1/%2  —  ours: %3   theirs: %4</source>
        <translation>▼ Conflito %1/%2  —  nosso: %3   deles: %4</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>incoming</source>
        <translation>recebido</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Merge helper — no editor attached.</source>
        <translation>Assistente de mesclagem — nenhum editor associado.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>(unsaved buffer)</source>
        <translation>(buffer não salvo)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✓ %1 — no remaining conflicts</source>
        <translation>✓ %1 — nenhum conflito restante</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Resolve conflicts in %1 — %2 remaining</source>
        <translation>Resolver conflitos em %1 — %2 restantes</translation>
    </message>
</context>
<context>
    <name>MermaidImport</name>
    <message>
        <location filename="../src/diagram/mermaid_import.cpp" line="+168"/>
        <source>Supported: Mermaid flowcharts, i.e. text that starts with &quot;flowchart&quot; or &quot;graph&quot; (TD, TB, BT, LR or RL).</source>
        <translation>Formatos compatíveis: fluxogramas do Mermaid, ou seja, texto que começa com &quot;flowchart&quot; ou &quot;graph&quot; (TD, TB, BT, LR ou RL).</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>there is no Mermaid text to import</source>
        <translation>não há texto do Mermaid para importar</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Mermaid &quot;%1&quot; diagrams cannot be imported. %2</source>
        <extracomment>%1 = a Mermaid diagram type (sequenceDiagram, ...), %2 = the &quot;Supported: ...&quot; sentence.</extracomment>
        <translation>Diagramas &quot;%1&quot; do Mermaid não podem ser importados. %2</translation>
    </message>
    <message>
        <location line="+148"/>
        <source>the Mermaid flowchart has no nodes or edges to import</source>
        <translation>o fluxograma do Mermaid não tem nós nem arestas para importar</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>found no Mermaid flowchart nodes or edges to import. %1</source>
        <extracomment>%1 = the &quot;Supported: ...&quot; sentence.</extracomment>
        <translation>nenhum nó ou aresta de fluxograma do Mermaid encontrado para importar. %1</translation>
    </message>
</context>
<context>
    <name>NotebookRender</name>
    <message>
        <location filename="../src/notebook_render.cpp" line="+185"/>
        <source>invalid notebook JSON: %1</source>
        <translation>JSON de notebook inválido: %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>invalid notebook JSON: top level is not an object</source>
        <translation>JSON de notebook inválido: o nível superior não é um objeto</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>unsupported nbformat %1 (only nbformat 4 is supported)</source>
        <translation>nbformat %1 não suportado (apenas o nbformat 4 é suportado)</translation>
    </message>
    <message>
        <location line="+83"/>
        <source>(empty notebook)</source>
        <translation>(notebook vazio)</translation>
    </message>
</context>
<context>
    <name>NotepatraFontPack::Installer</name>
    <message>
        <location filename="../src/fontpack.cpp" line="+229"/>
        <source>blocked by cloud-free policy — copy the font file into %1 manually</source>
        <translation>bloqueado pela política sem nuvem — copie o arquivo da fonte para %1 manualmente</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>cancelled</source>
        <translation>cancelado</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>payload too small (%1 bytes) — upstream may have returned an error page</source>
        <translation>conteúdo pequeno demais (%1 bytes) — a origem pode ter retornado uma página de erro</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>SHA-256 mismatch — expected %1, got %2</source>
        <translation>SHA-256 não confere — esperado %1, obtido %2</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>could not write %1: %2</source>
        <translation>não foi possível gravar %1: %2</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Qt rejected the font file (corrupt or unsupported format)</source>
        <translation>O Qt rejeitou o arquivo da fonte (corrompido ou formato não suportado)</translation>
    </message>
</context>
<context>
    <name>NotepatraPlugins</name>
    <message>
        <location filename="../src/plugin_loader.cpp" line="+45"/>
        <source>Renders Vega-Lite charts (bar / line / scatter / area / composite) inline in the chat transcript. Powered by QtWebEngine + vega-embed — Linux &amp; Windows Full builds only (macOS Full is DuckDB-only, no inline Vega rendering).</source>
        <translation>Renderiza gráficos Vega-Lite (barras / linhas / dispersão / área / composto) no próprio histórico do chat. Usa QtWebEngine + vega-embed — somente compilações Full para Linux &amp; Windows (o Full do macOS tem apenas o DuckDB, sem renderização Vega no chat).</translation>
    </message>
</context>
<context>
    <name>NpTextField</name>
    <message>
        <location filename="../src/text_field.cpp" line="+165"/>
        <source>The result does not fit in this field.</source>
        <translation>O resultado não cabe neste campo.</translation>
    </message>
</context>
<context>
    <name>NppStatusBar</name>
    <message>
        <location filename="../src/statusbar.cpp" line="+45"/>
        <source>length : %1   lines : %2   words : %3</source>
        <extracomment>Status bar: %1 = document length in characters, %2 = line count, %3 = word count.</extracomment>
        <translation>comprimento : %1   linhas : %2   palavras : %3</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>length : %1   lines : %2</source>
        <extracomment>Status bar: %1 = document length in characters, %2 = line count.</extracomment>
        <translation>comprimento : %1   linhas : %2</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="-3129"/>
        <location filename="../src/statusbar.cpp" line="+10"/>
        <source>Windows (CR LF)</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Windows (CR LF)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location filename="../src/statusbar.cpp" line="+1"/>
        <source>Unix (LF)</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Unix (LF)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location filename="../src/statusbar.cpp" line="+1"/>
        <source>Macintosh (CR)</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Macintosh (CR)</translation>
    </message>
    <message>
        <location filename="../src/statusbar.cpp" line="+1"/>
        <source>Plain Text</source>
        <translation>Texto simples</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Normal text</source>
        <comment>status bar: language of a new tab</comment>
        <translation>Texto normal</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+101"/>
        <source>Click to change language</source>
        <translation>Clique para mudar a linguagem</translation>
    </message>
    <message>
        <location line="-82"/>
        <source>Modified (unsaved) lines · saved-this-session lines</source>
        <translation>Linhas modificadas (não salvas) · linhas salvas nesta sessão</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Phonetic typing is on. Click to change the language or turn it off</source>
        <translation>A digitação fonética está ativada. Clique para mudar o idioma ou desativá-la</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Click to change line endings</source>
        <translation>Clique para mudar o fim de linha</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Click to change encoding</source>
        <translation>Clique para mudar a codificação</translation>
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
        <translation>Lin : %1   Col : %2   Pos : %3</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>%1   |   Sel : %2 | %3</source>
        <extracomment>Status bar: %1 = cursor position text, %2 = selected characters, %3 = selected lines.</extracomment>
        <translation>%1   |   Sel. : %2 | %3</translation>
    </message>
    <message>
        <location line="+35"/>
        <source>%1 modified  ·  %2 saved</source>
        <extracomment>Status bar: lines modified and not saved, lines saved this session.</extracomment>
        <translation>%1 modificadas  ·  %2 salvas</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>OVR</source>
        <comment>status bar: overwrite mode</comment>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>OVR</translation>
    </message>
</context>
<context>
    <name>OllamaClient</name>
    <message>
        <location filename="../src/ollama.cpp" line="+50"/>
        <source>Cloud-free build refused %1 — only localhost / private-network LLM endpoints are allowed in this flavor (notepatra-local-ai).</source>
        <translation>A compilação sem nuvem recusou %1 — apenas endpoints de LLM em localhost / rede privada são permitidos nesta variante (notepatra-local-ai).</translation>
    </message>
    <message>
        <location line="+163"/>
        <source>Authentication failed (HTTP %1) — your API key is invalid, expired, or lacks access to this model. Open the AI panel ⚙ and paste a valid key.</source>
        <translation>Falha na autenticação (HTTP %1) — sua chave de API é inválida, expirou ou não tem acesso a este modelo. Abra o ⚙ do painel da IA e cole uma chave válida.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Payment required (HTTP 402) — your account is out of credits. Top up at your provider, or pick a free model.</source>
        <translation>Pagamento necessário (HTTP 402) — sua conta está sem créditos. Recarregue no seu provedor ou escolha um modelo gratuito.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Not found (HTTP 404) — check the model name and backend URL in the AI panel.</source>
        <translation>Não encontrado (HTTP 404) — verifique o nome do modelo e a URL do back-end no painel da IA.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Rate limited (HTTP 429) — too many requests; wait a moment and try again.</source>
        <translation>Limite de requisições excedido (HTTP 429) — requisições demais; aguarde um momento e tente novamente.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Provider server error (HTTP %1) — the AI service failed; try again shortly.</source>
        <translation>Erro no servidor do provedor (HTTP %1) — o serviço de IA falhou; tente novamente em breve.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Request failed (HTTP %1).</source>
        <translation>A requisição falhou (HTTP %1).</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Request failed.</source>
        <translation>A requisição falhou.</translation>
    </message>
    <message>
        <location line="+95"/>
        <source>Failed to re-send OpenAI-compat request</source>
        <translation>Falha ao reenviar a requisição compatível com OpenAI</translation>
    </message>
    <message>
        <location line="+69"/>
        <source>The window is your Context limit of %1 tokens.</source>
        <translation>A janela é o seu limite de contexto de %1 tokens.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The window is the app&apos;s default of %1 tokens for local models.</source>
        <translation>A janela é o padrão do aplicativo para modelos locais: %1 tokens.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The window is the model&apos;s own, %1 tokens.</source>
        <translation>A janela é a do próprio modelo: %1 tokens.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Raise the Context limit in AI Settings: the model is trained on %1 tokens.</source>
        <translation>Aumente o limite de contexto nas Configurações de IA: o modelo foi treinado com %1 tokens.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Pick a model with a larger context window.</source>
        <translation>Escolha um modelo com uma janela de contexto maior.</translation>
    </message>
    <message>
        <location line="+91"/>
        <source>Switch to Chat mode (not Coding or Data), which sends no tool definitions.</source>
        <translation>Mude para o modo Chat (não Programação nem Dados), que não envia definições de ferramentas.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Send less with your message: a shorter question, or a smaller selection or file.</source>
        <translation>Envie menos junto com sua mensagem: uma pergunta mais curta, ou uma seleção ou um arquivo menor.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Press Refresh next to the model list to start again from the plain estimate: it was multiplied by %1 after the server counted an earlier request higher.</source>
        <translation>Clique em Atualizar ao lado da lista de modelos para recomeçar da estimativa básica: ela foi multiplicada por %1 depois que o servidor contou mais tokens que o estimado em uma requisição anterior.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>This turn was stopped before its next request: the server counts this model&apos;s prompts higher than estimated, and now the system prompt, the tool definitions, your message and this turn&apos;s steps, shortened as far as they go, need about %1 tokens, more than the window leaves after room for the reply.</source>
        <translation>Este turno foi interrompido antes da próxima requisição: o servidor conta mais tokens que o estimado nos prompts deste modelo, e agora o prompt do sistema, as definições de ferramentas, sua mensagem e as etapas deste turno, reduzidos ao máximo, precisam de cerca de %1 tokens, mais do que a janela deixa depois de reservar espaço para a resposta.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>This turn was stopped before its next request: the server counts this model&apos;s prompts higher than estimated, and now the system prompt, your message and this turn&apos;s steps, shortened as far as they go, need about %1 tokens, more than the window leaves after room for the reply.</source>
        <translation>Este turno foi interrompido antes da próxima requisição: o servidor conta mais tokens que o estimado nos prompts deste modelo, e agora o prompt do sistema, sua mensagem e as etapas deste turno, reduzidos ao máximo, precisam de cerca de %1 tokens, mais do que a janela deixa depois de reservar espaço para a resposta.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>This request was not sent: the system prompt, the tool definitions and your message need about %1 tokens, more than the window leaves after room for the reply.</source>
        <translation>Esta requisição não foi enviada: o prompt do sistema, as definições de ferramentas e sua mensagem precisam de cerca de %1 tokens, mais do que a janela deixa depois de reservar espaço para a resposta.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>This request was not sent: the system prompt and your message need about %1 tokens, more than the window leaves after room for the reply.</source>
        <translation>Esta requisição não foi enviada: o prompt do sistema e sua mensagem precisam de cerca de %1 tokens, mais do que a janela deixa depois de reservar espaço para a resposta.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>To fix it, do one of these:</source>
        <translation>Para corrigir, faça uma das seguintes ações:</translation>
    </message>
    <message>
        <location line="+46"/>
        <location line="+214"/>
        <location line="+346"/>
        <source>Network manager unavailable</source>
        <translation>Gerenciador de rede indisponível</translation>
    </message>
    <message>
        <location line="-548"/>
        <location line="+322"/>
        <location line="+67"/>
        <location line="+107"/>
        <location line="+157"/>
        <location line="+34"/>
        <source>Invalid backend URL: %1</source>
        <translation>URL de back-end inválida: %1</translation>
    </message>
    <message>
        <location line="-683"/>
        <source>Cloud-free build refused %1 — pick a local backend (Ollama / llama.cpp).</source>
        <translation>A compilação sem nuvem recusou %1 — escolha um back-end local (Ollama / llama.cpp).</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Failed to start network request</source>
        <translation>Falha ao iniciar a requisição de rede</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Ollama not running. Start it: ollama serve</source>
        <translation>O Ollama não está em execução. Inicie-o: ollama serve</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>llama-server not running on %1. Start it: llama-server -m &lt;model.gguf&gt; --port 8080</source>
        <translation>O llama-server não está em execução em %1. Inicie-o: llama-server -m &lt;model.gguf&gt; --port 8080</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+1467"/>
        <source>No local-AI server reachable at %1</source>
        <translation>Nenhum servidor de IA local acessível em %1</translation>
    </message>
    <message>
        <location line="-1456"/>
        <source>Backend returned malformed JSON: %1</source>
        <translation>O back-end retornou JSON malformado: %1</translation>
    </message>
    <message>
        <location line="+281"/>
        <source>Failed to start chat request</source>
        <translation>Falha ao iniciar a requisição de chat</translation>
    </message>
    <message>
        <location line="+67"/>
        <source>Failed to start generate request</source>
        <translation>Falha ao iniciar a requisição de geração</translation>
    </message>
    <message>
        <location line="+113"/>
        <source>Failed to start OpenAI-compat request</source>
        <translation>Falha ao iniciar a requisição compatível com OpenAI</translation>
    </message>
    <message>
        <location line="+151"/>
        <source>Failed to start tool-result continuation</source>
        <translation>Falha ao iniciar a continuação com o resultado da ferramenta</translation>
    </message>
    <message>
        <location line="+38"/>
        <source>Failed to start OpenAI-compat continuation</source>
        <translation>Falha ao iniciar a continuação compatível com OpenAI</translation>
    </message>
    <message>
        <location line="+85"/>
        <source>The server sent a single line of more than %1 MB without ending it; the reply was stopped.</source>
        <translation>O servidor enviou uma única linha de mais de %1 MB sem terminá-la; a resposta foi interrompida.</translation>
    </message>
    <message>
        <location line="+449"/>
        <source>The server reported an error: %1</source>
        <translation>O servidor informou um erro: %1</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>The connection to the AI server was lost before its reply ended (%1), after the model asked for a tool. The turn ended; ask again to go on.</source>
        <translation>A conexão com o servidor de IA foi perdida antes do fim da resposta (%1), depois que o modelo pediu uma ferramenta. O turno terminou; pergunte novamente para continuar.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>The AI server ended its reply without sending anything.</source>
        <translation>O servidor de IA terminou a resposta sem enviar nada.</translation>
    </message>
    <message>
        <location line="+113"/>
        <source>The server&apos;s reply was not an Ollama stream (HTTP %1).</source>
        <extracomment>%1 = HTTP status code</extracomment>
        <translation>A resposta do servidor não era um fluxo do Ollama (HTTP %1).</translation>
    </message>
    <message>
        <location line="+102"/>
        <source>Connection failed</source>
        <translation>Falha na conexão</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Ollama not running. Start it with: ollama serve</source>
        <translation>O Ollama não está em execução. Inicie-o com: ollama serve</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>llama-server not running. Start it: llama-server -m &lt;model.gguf&gt; --port 8080</source>
        <translation>O llama-server não está em execução. Inicie-o: llama-server -m &lt;model.gguf&gt; --port 8080</translation>
    </message>
</context>
<context>
    <name>OllamaStatus</name>
    <message>
        <location filename="../src/ollamastatus.h" line="+33"/>
        <source>Checking Ollama...</source>
        <translation>Verificando o Ollama...</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Model:</source>
        <translation>Modelo:</translation>
    </message>
    <message numerus="yes">
        <location line="+36"/>
        <source>Ollama running (%n model(s))</source>
        <translation>
            <numerusform>Ollama em execução (%n modelo)</numerusform>
            <numerusform>Ollama em execução (%n modelos)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Ollama not running</source>
        <translation>Ollama não está em execução</translation>
    </message>
</context>
<context>
    <name>PasswordGen</name>
    <message>
        <location filename="../src/passwordgen_core.cpp" line="+199"/>
        <source>Quantum-safe</source>
        <translation>Pós-quântica</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Very weak</source>
        <translation>Muito fraca</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Weak</source>
        <translation>Fraca</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Fair</source>
        <translation>Razoável</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Strong</source>
        <translation>Forte</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Excellent</source>
        <translation>Excelente</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Use at least %1 words.</source>
        <translation>Use pelo menos %1 palavras.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Use at most %1 words.</source>
        <translation>Use no máximo %1 palavras.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The built-in wordlist is unavailable.</source>
        <translation>A lista de palavras integrada não está disponível.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Length must be at least %1.</source>
        <translation>O comprimento deve ser de pelo menos %1.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Length must be at most %1.</source>
        <translation>O comprimento deve ser de no máximo %1.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Pick at least one character set.</source>
        <translation>Escolha pelo menos um conjunto de caracteres.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The selected character set has only one character.</source>
        <translation>O conjunto de caracteres selecionado tem apenas um caractere.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Length must be at least %1 — one character for each of the %1 sets in use (your custom characters count as one).</source>
        <translation>O comprimento deve ser de pelo menos %1 — um caractere para cada um dos %1 conjuntos em uso (seus caracteres personalizados contam como um).</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Length %1 is too short to reliably include one character from each of the %2 selected sets — raise the length or untick &quot;At least one from each set&quot;.</source>
        <translation>O comprimento %1 é curto demais para incluir com segurança um caractere de cada um dos %2 conjuntos selecionados — aumente o comprimento ou desmarque &quot;Pelo menos um de cada conjunto&quot;.</translation>
    </message>
</context>
<context>
    <name>PasswordGenPanel</name>
    <message>
        <location filename="../src/passwordgen.cpp" line="+190"/>
        <source>Press Generate.</source>
        <translation>Clique em Gerar.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>The generated value or values, one per line.

Read-only. Values never wrap: a wrapped password is ambiguous about whether the break is a character, so a long one scrolls sideways instead.</source>
        <translation>O valor ou os valores gerados, um por linha.

Somente leitura. Os valores nunca quebram linha: uma senha quebrada fica ambígua quanto à quebra ser um caractere, então uma senha longa rola para o lado.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Copy</source>
        <translation>Copiar</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copy to the clipboard. It is cleared again after 30 seconds unless you copy something else first.</source>
        <translation>Copiar para a área de transferência. Ela é limpa de novo após 30 segundos, a menos que você copie outra coisa antes.</translation>
    </message>
    <message>
        <source>How many bits of entropy these settings produce — the base-2 logarithm of the number of distinct values they can generate.

This is a count, not a score. It does not look at the password on screen and guess how complicated it seems; it measures the size of the space it was drawn from.

Bands: under 40 very weak · 40-59 weak · 60-79 fair · 80-111 strong · 112+ excellent.</source>
        <translation type="vanished">Quantos bits de entropia estas configurações produzem — o logaritmo de base 2 do número de valores distintos que elas podem gerar.

Isto é uma contagem, não uma nota. Não olha para a senha na tela tentando adivinhar quão complicada ela parece; mede o tamanho do espaço de onde ela foi sorteada.

Faixas: abaixo de 40 muito fraca · 40-59 fraca · 60-79 razoável · 80-111 forte · 112+ excelente.</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>Generate this many independent passwords at once.</source>
        <translation>Gerar esta quantidade de senhas independentes de uma vez.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>How many:</source>
        <translation>Quantidade:</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Generate</source>
        <translation>Gerar</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Generate a fresh value with the current settings.

Changing any setting also regenerates automatically, so what is on screen always matches the bits figure above.</source>
        <translation>Gerar um novo valor com as configurações atuais.

Alterar qualquer configuração também gera de novo automaticamente, então o que está na tela sempre corresponde ao número de bits acima.</translation>
    </message>
    <message>
        <source>Insert into editor</source>
        <translation type="vanished">Inserir no editor</translation>
    </message>
    <message>
        <source>Insert at the caret of the editor tab you were last in.

Once it is in an editor buffer it is no longer covered by this panel&apos;s guarantees — an unsaved buffer is written to the session file, and its contents reach the AI context.</source>
        <translation type="vanished">Inserir no cursor da aba do editor em que você esteve por último.

Depois que estiver em um buffer do editor, não fica mais coberto pelas garantias deste painel — um buffer não salvo é gravado no arquivo de sessão e o conteúdo dele chega ao contexto da IA.</translation>
    </message>
    <message>
        <source>Open in new tab</source>
        <translation type="vanished">Abrir em nova aba</translation>
    </message>
    <message>
        <source>Open the whole batch as a new untitled editor tab.

Once it is in an editor buffer it is no longer covered by this panel&apos;s guarantees — an unsaved buffer is written to the session file, and its contents reach the AI context.</source>
        <translation type="vanished">Abrir o lote inteiro como uma nova aba sem título do editor.

Depois que estiver em um buffer do editor, não fica mais coberto pelas garantias deste painel — um buffer não salvo é gravado no arquivo de sessão e o conteúdo dele chega ao contexto da IA.</translation>
    </message>
    <message>
        <location line="-83"/>
        <source>How many bits of entropy these settings produce — the base-2 logarithm of the number of distinct values they can generate.

This is a count, not a score. It does not look at the password on screen and guess how complicated it seems; it measures the size of the space it was drawn from.

Bands: under 40 very weak · 40-59 weak · 60-79 fair · 80-111 strong · 112-255 excellent · 256+ quantum-safe.</source>
        <translation>Quantos bits de entropia estas configurações produzem — o logaritmo de base 2 do número de valores distintos que elas podem gerar.

Isto é uma contagem, não uma nota. Não olha para a senha na tela tentando adivinhar quão complicada ela parece; mede o tamanho do espaço de onde ela foi sorteada.

Faixas: abaixo de 40 muito fraca · 40-59 fraca · 60-79 razoável · 80-111 forte · 112-255 excelente · 256+ pós-quântica.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>A quantum computer doesn&apos;t make a random password easy to guess. The best known attack (Grover&apos;s search) halves its strength in bits: 256 bits keeps 128, as much as a 128-bit key has today.

It matters most for a password whose hash could be stolen and attacked offline. 256 bits or more is marked Quantum-safe.</source>
        <translation>Um computador quântico não torna fácil adivinhar uma senha aleatória. O melhor ataque conhecido (a busca de Grover) reduz a força dela em bits pela metade: de 256 bits restam 128, tanto quanto uma chave de 128 bits tem hoje.

Isso importa mais para uma senha cujo hash possa ser roubado e atacado offline. 256 bits ou mais recebe a marca Pós-quântica.</translation>
    </message>
    <message>
        <location line="+71"/>
        <location line="+817"/>
        <source>Insert into a new tab</source>
        <translation>Inserir em uma nova aba</translation>
    </message>
    <message>
        <location line="-816"/>
        <source>Opens the value (the whole batch) as a new untitled editor tab. It never goes into a file you have open.

Once it is in an editor buffer it is no longer covered by this panel&apos;s guarantees — an unsaved buffer is written to the session file, and its contents reach the AI context.</source>
        <translation>Abre o valor (o lote inteiro) como uma nova aba sem título do editor. Ele nunca vai para um arquivo que você tenha aberto.

Depois que estiver em um buffer do editor, não fica mais coberto pelas garantias deste painel — um buffer não salvo é gravado no arquivo de sessão e o conteúdo dele chega ao contexto da IA.</translation>
    </message>
    <message>
        <location line="+71"/>
        <source>Password</source>
        <translation>Senha</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Draw single characters from the sets you tick.
Highest entropy per character; hardest to type by hand.

Alt+1</source>
        <translation>Sortear caracteres individuais dos conjuntos que você marcar.
Maior entropia por caractere; mais difícil de digitar à mão.

Alt+1</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+186"/>
        <location line="+489"/>
        <source>Passphrase</source>
        <translation>Frase secreta</translation>
    </message>
    <message>
        <location line="-674"/>
        <source>Join whole words from a built-in word list.
Lower entropy per character but far easier to type, read aloud and remember.

Alt+2</source>
        <translation>Juntar palavras inteiras de uma lista de palavras integrada.
Menor entropia por caractere, mas muito mais fácil de digitar, ler em voz alta e lembrar.

Alt+2</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+633"/>
        <source>SSH key</source>
        <translation>Chave SSH</translation>
    </message>
    <message>
        <location line="-632"/>
        <source>Generate an OpenSSH key pair to put in authorized_keys.
Nothing reaches the disk until you choose Save.

Alt+3</source>
        <translation>Gerar um par de chaves OpenSSH para colocar em authorized_keys.
Nada chega ao disco até você escolher Salvar.

Alt+3</translation>
    </message>
    <message>
        <location line="+80"/>
        <source>Characters</source>
        <translation>Caracteres</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Settings for the random-characters mode: how long the password is, and which characters it may be built from.</source>
        <translation>Configurações do modo de caracteres aleatórios: o comprimento da senha e de quais caracteres ela pode ser formada.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Length</source>
        <translation>Comprimento</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>How many characters to generate, from %1 to %2.

Length buys entropy faster than adding character sets does: one extra character is worth about 6.5 bits at the default alphabet.</source>
        <translation>Quantos caracteres gerar, de %1 a %2.

O comprimento rende entropia mais rápido do que adicionar conjuntos de caracteres: cada caractere extra vale cerca de 6,5 bits com o alfabeto padrão.</translation>
    </message>
    <message>
        <location line="+21"/>
        <location line="+91"/>
        <source>Quantum-safe</source>
        <translation>Pós-quântica</translation>
    </message>
    <message>
        <location line="-89"/>
        <source>Sets the shortest length that reaches 256 bits with the character sets chosen: 128 bits are left even against a quantum computer.</source>
        <translation>Define o menor comprimento que chega a 256 bits com os conjuntos de caracteres escolhidos: restam 128 bits mesmo contra um computador quântico.</translation>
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
        <translation>Símbolos</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Include the 26 lowercase letters a-z.</source>
        <translation>Incluir as 26 letras minúsculas a-z.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Include the 26 uppercase letters A-Z.</source>
        <translation>Incluir as 26 letras maiúsculas A-Z.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Include the 10 digits 0-9.</source>
        <translation>Incluir os 10 dígitos 0-9.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>%1

Quotes, backslash, backtick and pipe are left out so a password survives being pasted into a shell command, a YAML file or a connection string.</source>
        <translation>%1

Aspas, barra invertida, crase e barra vertical ficam de fora para que a senha sobreviva a ser colada em um comando de shell, um arquivo YAML ou uma string de conexão.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Also:</source>
        <translation>Também:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Extra characters to draw from, beyond the sets above.</source>
        <translation>Caracteres extras para sortear, além dos conjuntos acima.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>extra characters</source>
        <translation>caracteres extras</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Any additional characters to draw from. Whitespace, control and invisible formatting characters are ignored, as is anything outside the Basic Multilingual Plane.</source>
        <translation>Quaisquer caracteres adicionais para sortear. Espaços em branco, caracteres de controle e de formatação invisíveis são ignorados, assim como qualquer coisa fora do Plano Multilíngue Básico.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Exclude look-alikes (0 O 1 l I)</source>
        <translation>Excluir caracteres parecidos (0 O 1 l I)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Leave out the five glyphs that get misread off a screen or a printout: zero, capital O, one, lowercase L and capital i.

Costs a little entropy — the alphabet shrinks — but worth it for anything you will read aloud or type from paper.</source>
        <translation>Deixar de fora os cinco glifos que costumam ser lidos errado na tela ou no papel: zero, O maiúsculo, um, L minúsculo e i maiúsculo.

Custa um pouco de entropia — o alfabeto diminui —, mas vale a pena para qualquer coisa que você vá ler em voz alta ou digitar a partir do papel.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>At least one from each set</source>
        <translation>Pelo menos um de cada conjunto</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Guarantees every selected set appears. This narrows the set of possible passwords, so the entropy shown above drops slightly when it is on — that is correct, not a display bug.</source>
        <translation>Garante que todos os conjuntos selecionados apareçam. Isso reduz o conjunto de senhas possíveis, então a entropia mostrada acima cai um pouco quando a opção está ativada — isso está correto, não é um erro de exibição.</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Settings for the passphrase mode: how many words to join, and how to join them.</source>
        <translation>Configurações do modo de frase secreta: quantas palavras juntar e como juntá-las.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Words</source>
        <translation>Palavras</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>How many words to join, from %1 to %2.

Each word is worth exactly %3 bits, so the total is simply words × %3.</source>
        <translation>Quantas palavras juntar, de %1 a %2.

Cada palavra vale exatamente %3 bits, então o total é simplesmente palavras × %3.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Sets the fewest words that reach 256 bits: 128 bits are left even against a quantum computer.</source>
        <translation>Define o menor número de palavras que chega a 256 bits: restam 128 bits mesmo contra um computador quântico.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Separator</source>
        <translation>Separador</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>What to put between the words.

The separator adds no entropy — it is fixed, not chosen at random — but it makes the phrase far easier to read and to type correctly.</source>
        <translation>O que colocar entre as palavras.

O separador não adiciona entropia — ele é fixo, não sorteado —, mas torna a frase muito mais fácil de ler e digitar corretamente.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>hyphen  -</source>
        <translation>hífen  -</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>period  .</source>
        <translation>ponto  .</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>underscore  _</source>
        <translation>sublinhado  _</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>space</source>
        <translation>espaço</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>none</source>
        <translation>nenhum</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Capitalise each word</source>
        <translation>Iniciar cada palavra com maiúscula</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Upper-case the first letter of every word.

Adds no entropy — the change is applied to every word, so it is not a random choice — but some sites demand a capital letter.</source>
        <translation>Colocar em maiúscula a primeira letra de cada palavra.

Não adiciona entropia — a mudança vale para todas as palavras, então não é uma escolha aleatória —, mas alguns sites exigem uma letra maiúscula.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Append two digits</source>
        <translation>Acrescentar dois dígitos</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Add a random two-digit group on the end.

Worth log2(100) ≈ 6.6 bits, and satisfies the sites that insist on a digit.</source>
        <translation>Adicionar um grupo aleatório de dois dígitos no fim.

Vale log2(100) ≈ 6,6 bits e satisfaz os sites que exigem um dígito.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>%1 words in the built-in list — %2 bits per word. The list ships with Notepatra; no dictionary file is read at runtime.</source>
        <translation>%1 palavras na lista integrada — %2 bits por palavra. A lista vem com o Notepatra; nenhum arquivo de dicionário é lido durante a execução.</translation>
    </message>
    <message>
        <location line="+35"/>
        <source>Even %1 words can&apos;t reach 256 bits with these settings.</source>
        <translation>Nem %1 palavras chegam a 256 bits com estas configurações.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>These character sets can&apos;t reach 256 bits within %1 characters. Add another set.</source>
        <translation>Estes conjuntos de caracteres não chegam a 256 bits em até %1 caracteres. Adicione outro conjunto.</translation>
    </message>
    <message>
        <location line="+50"/>
        <source>%1 bits · %2</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>%1 bits · %2</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>%1 bits against a quantum computer</source>
        <translation>%1 bits contra um computador quântico</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Drawing from %1 characters. This panel writes nothing to disk; a copied password is taken back off the clipboard after %2 seconds, though a clipboard-history tool may still keep its own copy.</source>
        <translation>Sorteando entre %1 caracteres. Este painel não grava nada no disco; uma senha copiada é retirada da área de transferência após %2 segundos, embora uma ferramenta de histórico da área de transferência ainda possa guardar a própria cópia.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>This panel writes nothing to disk; a copied passphrase is taken back off the clipboard after %1 seconds, though a clipboard-history tool may still keep its own copy.</source>
        <translation>Este painel não grava nada no disco; uma frase secreta copiada é retirada da área de transferência após %1 segundos, embora uma ferramenta de histórico da área de transferência ainda possa guardar a própria cópia.</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>Could not generate with these settings.</source>
        <translation>Não foi possível gerar com estas configurações.</translation>
    </message>
    <message>
        <location line="+176"/>
        <source>Copied — clipboard clears in %1 seconds.</source>
        <translation>Copiado — a área de transferência será limpa em %1 segundos.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Ed25519 — recommended</source>
        <translation>Ed25519 — recomendado</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>256-bit key, ~128-bit security</source>
        <translation>Chave de 256 bits, segurança de ~128 bits</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The default for new keys. Small (one short line in authorized_keys), fast to sign with, and constant-time by construction. Supported by OpenSSH 6.5 and newer, which is everything shipped since 2014.</source>
        <translation>O padrão para novas chaves. Pequena (uma linha curta em authorized_keys), rápida para assinar e de tempo constante por construção. Suportada pelo OpenSSH 6.5 e posteriores, ou seja, tudo o que foi lançado desde 2014.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>ECDSA P-256</source>
        <translation>ECDSA, curva P-256</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+11"/>
        <source>~128-bit security</source>
        <translation>Segurança de ~128 bits</translation>
    </message>
    <message>
        <location line="-10"/>
        <source>Pick this only when a policy names a NIST curve — a FIPS-constrained environment, or a smartcard that offers nothing else. Ed25519 is the better key everywhere else.</source>
        <translation>Escolha esta somente quando uma política exigir uma curva NIST — um ambiente restrito a FIPS ou um smartcard que não oferece outra opção. Em todos os outros casos, a Ed25519 é a melhor chave.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>ECDSA P-384</source>
        <translation>ECDSA, curva P-384</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>~192-bit security</source>
        <translation>Segurança de ~192 bits</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The larger NIST curve, for the same FIPS-constrained case as P-256 when a policy asks for more than 128-bit strength.</source>
        <translation>A curva NIST maior, para o mesmo caso restrito a FIPS da P-256, quando uma política pede mais de 128 bits de força.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>RSA 3072</source>
        <translation>RSA de 3072 bits</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Use RSA only for an old server or a hardware token that cannot do Ed25519. 3072 bits is the size that matches Ed25519&apos;s strength. Generating it takes a moment.</source>
        <translation>Use RSA somente para um servidor antigo ou um token de hardware que não suporta Ed25519. 3072 bits é o tamanho que equivale à força da Ed25519. A geração leva um momento.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>RSA 4096</source>
        <translation>RSA de 4096 bits</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>~140-bit security</source>
        <translation>Segurança de ~140 bits</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Larger RSA, for the same old-server case. The extra bits buy little over 3072 and cost noticeably more time to generate and to verify on every connection.</source>
        <translation>RSA maior, para o mesmo caso de servidor antigo. Os bits extras rendem pouco a mais que 3072 e custam bem mais tempo para gerar e para verificar a cada conexão.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>RSA 2048 — legacy</source>
        <translation>RSA de 2048 bits — legado</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>~112-bit security</source>
        <translation>Segurança de ~112 bits</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The smallest RSA size still worth issuing, and only for hardware that refuses anything bigger. At about 112-bit strength it is weaker than the 128 bits of the other choices; do not pick it for a key you will keep.</source>
        <translation>O menor tamanho de RSA que ainda vale a pena emitir, e apenas para hardware que recusa algo maior. Com cerca de 112 bits de força, é mais fraco que os 128 bits das outras opções; não o escolha para uma chave que você vai manter.</translation>
    </message>
    <message>
        <location line="+140"/>
        <source>Opens the PUBLIC key as a new untitled editor tab, never into a file you have open. The private key is never handed to an editor buffer.</source>
        <translation>Abre a chave PÚBLICA como uma nova aba sem título do editor, nunca em um arquivo que você tenha aberto. A chave privada nunca é entregue a um buffer do editor.</translation>
    </message>
    <message>
        <source>The smallest RSA size still worth issuing, and only for hardware that refuses anything bigger. Below 112-bit strength; do not pick it for a key you will keep.</source>
        <translation type="vanished">O menor tamanho de RSA que ainda vale a pena emitir, e apenas para hardware que recusa algo maior. Abaixo de 112 bits de força; não o escolha para uma chave que você vai manter.</translation>
    </message>
    <message>
        <location line="-104"/>
        <source>Settings for a new OpenSSH key pair: which algorithm, what comment to label it with, and whether the private key is encrypted with a passphrase.</source>
        <translation>Configurações de um novo par de chaves OpenSSH: qual algoritmo, qual comentário usar como rótulo e se a chave privada é criptografada com uma frase secreta.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Which signature algorithm the key uses. Hover an entry in the list for when to pick it.

Ed25519 unless something forces your hand.</source>
        <translation>Qual algoritmo de assinatura a chave usa. Passe o mouse sobre um item da lista para saber quando escolhê-lo.

Ed25519, a menos que algo obrigue você a outra escolha.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Key type</source>
        <translation>Tipo de chave</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>optional — e.g. work-laptop</source>
        <translation>opcional — ex.: notebook-trabalho</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>A label stored in the public key, and in every authorized_keys file you paste it into.

ssh-keygen defaults this to user@host. This panel deliberately does not, so your username and machine name are not copied onto every server you use.</source>
        <translation>Um rótulo armazenado na chave pública e em todo arquivo authorized_keys em que você a colar.

O ssh-keygen usa user@host como padrão. Este painel deliberadamente não faz isso, para que seu nome de usuário e o nome da máquina não sejam copiados para todos os servidores que você usa.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Comment</source>
        <translation>Comentário</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Encrypts the private key on disk (aes256-ctr with bcrypt-pbkdf, the same as ssh-keygen).

Without one, anyone who can read the file can log in as you.</source>
        <translation>Criptografa a chave privada no disco (aes256-ctr com bcrypt-pbkdf, igual ao ssh-keygen).

Sem ela, qualquer pessoa que consiga ler o arquivo pode entrar como você.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Type the passphrase again. A key you cannot unlock is a key you have lost, so Generate stays off until these two match.</source>
        <translation>Digite a frase secreta de novo. Uma chave que você não consegue desbloquear é uma chave perdida, então Gerar fica desativado até as duas coincidirem.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Confirm</source>
        <translation>Confirmar</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Show</source>
        <translation>Mostrar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reveal both passphrase fields so you can check what you typed.</source>
        <translation>Revelar os dois campos de frase secreta para você conferir o que digitou.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Leave empty for an unencrypted key — fine for automation, not for a laptop.</source>
        <translation>Deixe vazio para uma chave sem criptografia — serve para automação, não para um notebook.</translation>
    </message>
    <message>
        <location line="+8"/>
        <location line="+201"/>
        <source>Generate key</source>
        <translation>Gerar chave</translation>
    </message>
    <message>
        <location line="-198"/>
        <source>Generate a fresh key pair with the settings above.

Unlike the password pages this never runs on its own: changing a setting clears the result instead, so a key you are still using cannot be replaced under you.</source>
        <translation>Gerar um novo par de chaves com as configurações acima.

Ao contrário das páginas de senha, isto nunca roda sozinho: alterar uma configuração limpa o resultado, para que uma chave que você ainda está usando não seja trocada sem você perceber.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Public key</source>
        <translation>Chave pública</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The authorized_keys line. This half is meant to be handed out — paste it into a server, a Git host or a colleague&apos;s message.</source>
        <translation>A linha do authorized_keys. Esta metade é feita para ser distribuída — cole-a em um servidor, em um host Git ou na mensagem de um colega.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Copy public key</source>
        <translation>Copiar chave pública</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copy the authorized_keys line. This one is not taken back off the clipboard — a public key is meant to be pasted.</source>
        <translation>Copiar a linha do authorized_keys. Esta não é retirada da área de transferência — uma chave pública é feita para ser colada.</translation>
    </message>
    <message>
        <source>Insert the PUBLIC key at the caret of the editor tab you were last in. The private key is never handed to an editor buffer.</source>
        <translation type="vanished">Inserir a chave PÚBLICA no cursor da aba do editor em que você esteve por último. A chave privada nunca é entregue a um buffer do editor.</translation>
    </message>
    <message>
        <source>Open the PUBLIC key as a new untitled editor tab. The private key is never handed to an editor buffer.</source>
        <translation type="vanished">Abrir a chave PÚBLICA como uma nova aba sem título do editor. A chave privada nunca é entregue a um buffer do editor.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Fingerprint</source>
        <translation>Impressão digital</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The SHA256 fingerprint, in the same form ssh-keygen -l prints. Compare it against what the server shows to be sure you installed the key you meant to.</source>
        <translation>A impressão digital SHA256, no mesmo formato que o ssh-keygen -l imprime. Compare-a com o que o servidor mostra para ter certeza de que instalou a chave certa.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Save private key…</source>
        <translation>Salvar chave privada…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Write the private key and its .pub companion to disk. Nothing has reached the disk before this.

An existing file is never overwritten — pick another name instead.</source>
        <translation>Gravar a chave privada e o .pub correspondente no disco. Nada chegou ao disco antes disso.

Um arquivo existente nunca é sobrescrito — escolha outro nome.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Show private key</source>
        <translation>Mostrar chave privada</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reveal the private key text. It stays hidden by default so it cannot end up in a screenshot or a screen share by accident.</source>
        <translation>Revelar o texto da chave privada. Ela fica oculta por padrão para que não acabe em uma captura de tela ou em um compartilhamento de tela por acidente.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Anyone who can read this can log in as you.</source>
        <translation>Qualquer pessoa que consiga ler isto pode entrar como você.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>The private key, in OpenSSH format. Treat it the way you would treat a password.</source>
        <translation>A chave privada, no formato OpenSSH. Trate-a como trataria uma senha.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy private key</source>
        <translation>Copiar chave privada</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy the private key. It is taken back off the clipboard after %1 seconds unless you copy something else first.</source>
        <translation>Copiar a chave privada. Ela é retirada da área de transferência após %1 segundos, a menos que você copie outra coisa antes.</translation>
    </message>
    <message>
        <location line="+51"/>
        <source>Public key copied.</source>
        <translation>Chave pública copiada.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Private key copied — clipboard clears in %1 seconds.</source>
        <translation>Chave privada copiada — a área de transferência será limpa em %1 segundos.</translation>
    </message>
    <message>
        <location line="+31"/>
        <location line="+36"/>
        <source>Generating…</source>
        <translation>Gerando…</translation>
    </message>
    <message>
        <location line="-24"/>
        <source>Generated in Rust from the OS random source (getrandom). Nothing is written to disk until you choose Save. An unencrypted private key is only as secret as the file it lives in.

%1: %2.</source>
        <translation>Gerado em Rust a partir da fonte aleatória do sistema operacional (getrandom). Nada é gravado no disco até você escolher Salvar. Uma chave privada sem criptografia é tão secreta quanto o arquivo onde ela está.

%1: %2.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>The passphrase and its confirmation do not match — Generate stays off until they do.</source>
        <translation>A frase secreta e a confirmação não coincidem — Gerar fica desativado até coincidirem.</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Key generation failed.</source>
        <translation>Falha ao gerar a chave.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Key ready. Nothing has been written to disk.</source>
        <translation>Chave pronta. Nada foi gravado no disco.</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+81"/>
        <source>Generate a key first.</source>
        <translation>Gere uma chave primeiro.</translation>
    </message>
    <message>
        <location line="-75"/>
        <source>%1 already exists. Pick another name — a key file is never overwritten.</source>
        <translation>%1 já existe. Escolha outro nome — um arquivo de chave nunca é sobrescrito.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Could not create %1: %2</source>
        <translation>Não foi possível criar %1: %2</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Could not restrict the permissions on %1, so nothing was written.</source>
        <translation>Não foi possível restringir as permissões de %1, então nada foi gravado.</translation>
    </message>
    <message>
        <location line="+7"/>
        <location line="+8"/>
        <source>Could not write %1: %2</source>
        <translation>Não foi possível gravar %1: %2</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Wrote %1 but could not create %2: %3</source>
        <translation>%1 gravado, mas não foi possível criar %2: %3</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Wrote %1 but could not write %2: %3</source>
        <translation>%1 gravado, mas não foi possível gravar %2: %3</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Saved %1 and %2.</source>
        <translation>%1 e %2 salvos.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Check the file&apos;s permissions — OpenSSH refuses a private key other users can read.</source>
        <translation>Verifique as permissões do arquivo — o OpenSSH recusa uma chave privada que outros usuários podem ler.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Save private key</source>
        <translation>Salvar chave privada</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>All Files (*)</source>
        <translation>Todos os arquivos (*)</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Clipboard cleared.</source>
        <translation>Área de transferência limpa.</translation>
    </message>
</context>
<context>
    <name>PreferencesDialog</name>
    <message>
        <location filename="../src/preferences.cpp" line="+79"/>
        <source>Preferences</source>
        <translation>Preferências</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Language</source>
        <translation>Idioma</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Interface language:</source>
        <translation>Idioma da interface:</translation>
    </message>
    <message>
        <location line="+36"/>
        <source>Numbers:</source>
        <extracomment>Preferences &gt; General &gt; Language: which digits numbers are shown with.</extracomment>
        <translation>Algarismos:</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Devanagari (१२३)</source>
        <extracomment>Numbers option: Devanagari digits; keep the sample digits as they are.</extracomment>
        <translation>Devanágari (१२३)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>English (123)</source>
        <extracomment>Numbers option: the digits 0-9; keep the sample digits as they are.</extracomment>
        <translation>Ocidentais (123)</translation>
    </message>
    <message>
        <source>Takes effect the next time Notepatra starts.</source>
        <translation type="vanished">Entra em vigor na próxima vez que o Notepatra for iniciado.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Typing language:</source>
        <translation>Idioma de digitação:</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>%1 turns phonetic typing on and off.</source>
        <extracomment>Preferences &gt; General &gt; Language: %1 = the key that turns phonetic typing on and off.</extracomment>
        <translation>%1 liga ou desliga a digitação fonética.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Turn on typing automatically in text</source>
        <extracomment>Preferences &gt; General &gt; Language: phonetic typing turns itself on where you write text.</extracomment>
        <translation>Ligar a digitação fonética automaticamente em texto</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>On in plain text and Markdown, the Find boxes, the AI prompt and Noter; off in code files and in number, path and password fields. %1 still turns it on or off where you are.</source>
        <extracomment>Tooltip of &quot;Turn on typing automatically in text&quot;; %1 = the key that turns typing on and off.</extracomment>
        <translation>Ligada em texto simples e Markdown, nas caixas de busca, no prompt da IA e no Noter; desligada em arquivos de código e em campos de número, caminho e senha. %1 continua ligando ou desligando onde você estiver.</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Toolbar</source>
        <translation>Barra de ferramentas</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Hide toolbar</source>
        <translation>Ocultar barra de ferramentas</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Tab Bar</source>
        <translation>Barra de abas</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Double-click to close tab</source>
        <translation>Clique duplo para fechar a aba</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show close button on each tab</source>
        <translation>Mostrar botão de fechar em cada aba</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Startup</source>
        <translation>Inicialização</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show Welcome tab on startup (when no session files to restore)</source>
        <translation>Mostrar aba de Boas-vindas ao iniciar (quando não há arquivos de sessão para restaurar)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Accessibility</source>
        <translation>Acessibilidade</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Screen-reader support:</source>
        <translation>Suporte a leitores de tela:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Automatic</source>
        <translation>Automático</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Always on</source>
        <translation>Sempre ativo</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Automatic gives a screen reader the full text of each editor while the system reports one running, and keeps very large files fast otherwise. Choose Always on if your assistive technology is not detected; typing in very large files is then slower.</source>
        <translation>Automático dá a um leitor de tela o texto completo de cada editor enquanto o sistema informar que há um em execução, e mantém arquivos muito grandes rápidos nos outros casos. Escolha Sempre ativo se a sua tecnologia assistiva não for detectada; digitar em arquivos muito grandes fica mais lento.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>General</source>
        <translation>Geral</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Font</source>
        <translation>Fonte</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Family:</source>
        <translation>Família:</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Show all fonts</source>
        <translation>Mostrar todas as fontes</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Size:</source>
        <translation>Tamanho:</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Anti-aliased (smooth) font rendering</source>
        <translation>Renderização de fonte suavizada (antisserrilhamento)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Caret</source>
        <translation>Cursor</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Width:</source>
        <translation>Largura:</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Highlight current line</source>
        <translation>Realçar a linha atual</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Word wrap</source>
        <translation>Quebra de linha automática</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Auto-indent</source>
        <translation>Recuo automático</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Right-margin guide</source>
        <translation>Guia da margem direita</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show vertical line at column</source>
        <translation>Mostrar linha vertical na coluna</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Large files</source>
        <translation>Arquivos grandes</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Memory limit for opening a file:</source>
        <translation>Limite de memória para abrir um arquivo:</translation>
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
        <translation>O padrão é 2 GB. O Notepatra ainda consegue abrir arquivos maiores que isso — ele só pede uma confirmação antes, porque o carregamento precisa dessa quantidade de RAM livre. Aumente o limite se a sua máquina tiver memória de sobra.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Editing</source>
        <translation>Edição</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Fold margin style</source>
        <translation>Estilo da margem de recolhimento</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Boxed tree (default)</source>
        <extracomment>one of the fold-margin marker styles listed in this combo box</extracomment>
        <translation>Árvore com caixas (padrão)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Circle tree</source>
        <translation>Árvore com círculos</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Plain</source>
        <translation>Simples</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Boxed</source>
        <translation>Caixas</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Circle</source>
        <translation>Círculos</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>None (no folding)</source>
        <translation>Nenhum (sem recolhimento)</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Display line numbers</source>
        <translation>Exibir números de linha</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Display bookmark margin</source>
        <translation>Exibir margem de marcadores</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Display indent guides</source>
        <translation>Exibir guias de recuo</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Display document rulers (horizontal + vertical)</source>
        <translation>Exibir réguas do documento (horizontal + vertical)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Show crosshair overlay (caret guide)</source>
        <translation>Mostrar sobreposição de mira (guia do cursor)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Margins</source>
        <translation>Margens</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Tab settings</source>
        <translation>Configurações de tabulação</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Tab size (columns):</source>
        <translation>Tamanho da tabulação (colunas):</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Replace tabs with spaces</source>
        <translation>Substituir tabulações por espaços</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Use tab character</source>
        <translation>Usar caractere de tabulação</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Tab Settings</source>
        <translation>Configurações de tabulação</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Enable auto-completion</source>
        <translation>Ativar o preenchimento automático</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Trigger after N characters:</source>
        <extracomment>N stands for the number chosen in the spin box next to this label</extracomment>
        <translation>Acionar após N caracteres:</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Auto-Completion</source>
        <translation>Preenchimento automático</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Default line ending for new documents</source>
        <translation>Fim de linha padrão para novos documentos</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Windows (CR LF)</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Windows (CR LF)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Unix (LF)</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Unix (LF)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Macintosh (CR — classic Mac OS)</source>
        <translation>Macintosh (CR — Mac OS clássico)</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>New Document</source>
        <translation>Novo documento</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>AI Backend</source>
        <translation>Back-end de IA</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Ollama — ollama serve (default, auto-detect)</source>
        <translation>Ollama — ollama serve (padrão, detecção automática)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>llama.cpp — llama-server --port 8080 (loads GGUF directly)</source>
        <translation>llama.cpp — llama-server --port 8080 (carrega GGUF diretamente)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Custom OpenAI-compatible endpoint — set Base URL + key below</source>
        <translation>Endpoint personalizado compatível com OpenAI — defina a URL base + chave abaixo</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Base URL:</source>
        <translation>URL base:</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Leave empty to use the default for the chosen backend</source>
        <translation>Deixe vazio para usar o padrão do back-end escolhido</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>API Key:</source>
        <translation>Chave de API:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Optional — only needed for OpenAI / OpenRouter / authed endpoints</source>
        <translation>Opcional — necessária apenas para OpenAI / OpenRouter / endpoints com autenticação</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Looking for OpenRouter, OpenAI, Azure, or Ollama Cloud? Add those in the AI panel — open it and use its Settings (gear) button to enter the API key. Cloud backends are configured there so your keys stay in one place.</source>
        <translation>Procurando OpenRouter, OpenAI, Azure ou Ollama Cloud? Adicione-os no painel da IA — abra-o e use o botão Configurações (engrenagem) para informar a chave de API. Os back-ends na nuvem são configurados lá para que suas chaves fiquem em um só lugar.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>AI</source>
        <translation>IA</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Invalid Base URL</source>
        <translation>URL base inválida</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The Base URL does not look like a valid http(s) URL.

Example: https://api.openai.com/v1
Or leave empty to use the default for the chosen backend.</source>
        <translation>A URL base não parece uma URL http(s) válida.

Exemplo: https://api.openai.com/v1
Ou deixe vazio para usar o padrão do back-end escolhido.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Insecure Base URL</source>
        <translation>URL base insegura</translation>
    </message>
    <message>
        <location line="-73"/>
        <source>The Base URL uses http:// to a public host. Your API key would be sent in plaintext and visible to anyone on the network path.

Use https:// or leave the Base URL empty.</source>
        <translation>A URL base usa http:// para um host público. Sua chave de API seria enviada em texto simples e ficaria visível para qualquer um no caminho da rede.

Use https:// ou deixe a URL base vazia.</translation>
    </message>
    <message>
        <location line="-446"/>
        <source>This Base URL uses plain http://: your API key and chat prompts would travel unencrypted, readable by anyone on the network between you and this host.</source>
        <extracomment>Before &quot;You are about to send your API key...&quot;, for a Base URL starting with http://.</extracomment>
        <translation>Esta URL base usa http:// sem criptografia: sua chave de API e seus prompts de chat trafegariam sem criptografia, legíveis por qualquer um na rede entre você e este host.</translation>
    </message>
    <message>
        <location line="+523"/>
        <source>Non-vendor Base URL</source>
        <translation>URL base de terceiros</translation>
    </message>
    <message>
        <location line="-530"/>
        <source>You are about to send your API key and chat prompts to a non-vendor host:

    %1

Only continue if you explicitly trust this host. A malicious &quot;faster mirror&quot; URL is a known way to harvest API keys.

Continue?</source>
        <translation>Você está prestes a enviar sua chave de API e seus prompts de chat para um host que não é do fornecedor:

    %1

Só continue se você confia explicitamente neste host. Uma URL de &quot;espelho mais rápido&quot; maliciosa é uma forma conhecida de roubar chaves de API.

Continuar?</translation>
    </message>
</context>
<context>
    <name>PreviewPane</name>
    <message>
        <location filename="../src/preview_pane.cpp" line="+81"/>
        <source>Preview shows Markdown, HTML, Jupyter notebooks (.ipynb) and SQL notebooks (cells separated by -- %%).</source>
        <translation>A pré-visualização mostra Markdown, HTML, notebooks Jupyter (.ipynb) e notebooks SQL (células separadas por -- %%).</translation>
    </message>
    <message>
        <location line="+57"/>
        <location line="+239"/>
        <source>Preview</source>
        <translation>Pré-visualização</translation>
    </message>
    <message>
        <location line="-232"/>
        <source>Open in browser</source>
        <translation>Abrir no navegador</translation>
    </message>
    <message>
        <location line="+92"/>
        <source>Save the file to open it in a browser</source>
        <translation>Salve o arquivo para abri-lo em um navegador</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Open the saved file in your default browser. It shows the last saved version; unsaved edits are not included.</source>
        <translation>Abrir o arquivo salvo no navegador padrão. Ele mostra a última versão salva; edições não salvas não são incluídas.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open the saved file in your default browser</source>
        <translation>Abrir o arquivo salvo no navegador padrão</translation>
    </message>
    <message>
        <location line="+127"/>
        <source>untitled</source>
        <translation>sem título</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Markdown preview — %1</source>
        <translation>Pré-visualização Markdown — %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>HTML preview — %1</source>
        <translation>Pré-visualização HTML — %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Notebook — %1</source>
        <translation>Notebook Jupyter — %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>SQL notebook — %1</source>
        <translation>Notebook SQL — %1</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>This file is too large to preview.</source>
        <translation>Este arquivo é grande demais para pré-visualizar.</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Scripts are off and nothing is loaded from the network. Use Open in browser to run the page.</source>
        <translation>Os scripts estão desligados e nada é carregado da rede. Use Abrir no navegador para executar a página.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>This file is too large for the full preview, so basic rendering is shown. Use Open in browser for the real page.</source>
        <translation>Este arquivo é grande demais para a pré-visualização completa, então a renderização básica é exibida. Use Abrir no navegador para ver a página real.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Basic rendering: modern CSS and scripts are not shown. Use Open in browser for the real page.</source>
        <translation>Renderização básica: CSS moderno e scripts não são exibidos. Use Abrir no navegador para ver a página real.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Cannot render this notebook: %1</source>
        <translation>Não foi possível renderizar este notebook: %1</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>HTML preview (basic) — %1</source>
        <translation>Pré-visualização HTML (básica) — %1</translation>
    </message>
</context>
<context>
    <name>ProjectSearch</name>
    <message>
        <source>🔍 Project Search</source>
        <translation type="vanished">🔍 Pesquisa no projeto</translation>
    </message>
    <message>
        <location filename="../src/projectsearch.cpp" line="+810"/>
        <source>Error: %1</source>
        <translation>Erro: %1</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>Project Search</source>
        <translation>Pesquisa no projeto</translation>
    </message>
    <message>
        <location line="+31"/>
        <source>Close Project Search</source>
        <translation>Fechar a Pesquisa no projeto</translation>
    </message>
    <message>
        <location line="+16"/>
        <location line="+16"/>
        <source>Stream search across file names + contents. Double-click a match to jump to that line.</source>
        <translation>Pesquisa contínua em nomes + conteúdos de arquivos. Clique duas vezes em uma ocorrência para ir até a linha.</translation>
    </message>
    <message>
        <location line="-5"/>
        <source>Stream search across file names + contents. Double-click a match to jump to that line.  ·  Each row shows match=N% — 100% means your full phrase is on that line; lower % means some of your words are missing.</source>
        <translation>Pesquisa contínua em nomes + conteúdos de arquivos. Clique duas vezes em uma ocorrência para ir até a linha.  ·  Cada linha mostra corresp.=N% — 100% significa que a frase completa está naquela linha; uma % menor significa que algumas palavras estão faltando.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Search any text — words, phrases like &quot;import os&quot;, or regex patterns…</source>
        <translation>Pesquise qualquer texto — palavras, frases como &quot;import os&quot; ou padrões regex…</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Folder:</source>
        <translation>Pasta:</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Browse…</source>
        <translation>Procurar…</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Search in folder</source>
        <translation>Pesquisar na pasta</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Files:</source>
        <translation>Arquivos:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>*.py, *.js, *.cpp  (empty = all files)</source>
        <translation>*.py, *.js, *.cpp  (vazio = todos os arquivos)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Match case</source>
        <translation>Diferenciar maiúsculas/minúsculas</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Tick to make the search case-sensitive (Apple ≠ apple).
Default OFF — most casual searches don&apos;t care about case.</source>
        <translation>Marque para diferenciar maiúsculas de minúsculas na pesquisa (Apple ≠ apple).
DESLIGADO por padrão — a maioria das pesquisas casuais não se importa com isso.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Whole word</source>
        <translation>Palavra inteira</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Match the query only when it appears as a whole word — surrounded
by non-word characters (or start/end of line).

Example: &apos;log&apos; will match &apos;log(x)&apos; but NOT &apos;logger&apos; or &apos;catalog&apos;.</source>
        <translation>Corresponder à consulta somente quando ela aparece como palavra inteira — cercada
por caracteres que não são de palavra (ou início/fim da linha).

Exemplo: &apos;log&apos; corresponde a &apos;log(x)&apos;, mas NÃO a &apos;logger&apos; ou &apos;catalog&apos;.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Regex</source>
        <translation>Expressão regular</translation>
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
        <translation>Interpretar a consulta como uma expressão regular (estilo PCRE).

Exemplos:
   \bclass\s+\w+   — palavra-chave class seguida de identificador
   TODO|FIXME|XXX    — qualquer um dos três marcadores
   ^\s*import\s     — instrução import no início da linha

Com Expressão regular ativada, Palavra inteira e Todas as palavras são ignoradas —
o padrão regex é usado literalmente.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Match all words</source>
        <translation>Todas as palavras</translation>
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
        <translation>DESLIGADO por padrão — sua consulta é pesquisada como frase exata.

Marque para dividir a consulta nos espaços e encontrar arquivos que
contenham TODAS as palavras, em qualquer ordem, em qualquer linha.

Exemplo: com esta opção, &apos;Create abcd&apos; corresponde a &apos;CREATE OR ALTER
PROCEDURE sp_abcd&apos;.

Arquivos que contêm a frase literal que você digitou aparecem no TOPO
dos resultados; arquivos com as palavras espalhadas aparecem
mais abaixo.

Ignorado quando Expressão regular está ativada.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Also match file names</source>
        <translation>Incluir nomes de arquivos</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>A file appears in the results if EITHER its name OR its contents
match the query. Tick this when you&apos;re not sure whether to search
by filename or by file body.

Example: &apos;utils&apos; will find utils.py (name match) AND any file that
mentions the word &apos;utils&apos; inside (content match).</source>
        <translation>Um arquivo aparece nos resultados se o nome OU o conteúdo dele
corresponder à consulta. Marque quando não tiver certeza se deve pesquisar
pelo nome do arquivo ou pelo conteúdo.

Exemplo: &apos;utils&apos; encontra utils.py (pelo nome) E qualquer arquivo que
mencione a palavra &apos;utils&apos; (pelo conteúdo).</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Include binary files</source>
        <translation>Incluir arquivos binários</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>By default binary files (images, archives, compiled objects,
PDFs) are skipped for speed — they contain bytes that aren&apos;t
human-readable text. Tick to force-search them too (slow on
large media folders).</source>
        <translation>Por padrão, arquivos binários (imagens, compactados, objetos compilados,
PDFs) são ignorados por velocidade — eles contêm bytes que não são
texto legível. Marque para pesquisá-los também (lento em
pastas grandes de mídia).</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Search</source>
        <translation>Pesquisar</translation>
    </message>
    <message>
        <location line="+12"/>
        <location line="+490"/>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <location line="-483"/>
        <source>Clear history</source>
        <translation>Limpar histórico</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Remove every stacked search session</source>
        <translation>Remover todas as sessões de pesquisa empilhadas</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Enter a query to start.</source>
        <translation>Digite uma consulta para começar.</translation>
    </message>
    <message>
        <location line="+89"/>
        <source>Copy location (path:line:col)</source>
        <translation>Copiar localização (caminho:linha:coluna)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy full path</source>
        <translation>Copiar caminho completo</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copy match line text</source>
        <translation>Copiar o texto da linha encontrada</translation>
    </message>
    <message>
        <location line="+147"/>
        <source>⚠ Enter something to search for.</source>
        <translation>⚠ Digite algo para pesquisar.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>⚠ Folder does not exist: %1</source>
        <translation>⚠ A pasta não existe: %1</translation>
    </message>
    <message>
        <location line="+51"/>
        <source>&quot;%1&quot;  %2 — searching… · %3 · %4</source>
        <translation>&quot;%1&quot;  %2 — pesquisando… · %3 · %4</translation>
    </message>
    <message numerus="yes">
        <location line="+142"/>
        <source>&lt;b&gt;Found %1 across %n file(s).&lt;/b&gt;</source>
        <extracomment>%1 = &quot;N match(es)&quot;.</extracomment>
        <translation>
            <numerusform>&lt;b&gt;A pesquisa encontrou %1 em %n arquivo.&lt;/b&gt;</numerusform>
            <numerusform>&lt;b&gt;A pesquisa encontrou %1 em %n arquivos.&lt;/b&gt;</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+332"/>
        <source>No matches — scanned %n file(s), %1 lines in %2.</source>
        <translation>
            <numerusform>Nenhuma ocorrência — %n arquivo e %1 linhas verificados em %2.</numerusform>
            <numerusform>Nenhuma ocorrência — %n arquivos e %1 linhas verificados em %2.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+9"/>
        <source>⏸ Stopped at user request — showing %1 across %n file(s) · %2 lines scanned · %3. Search again to see more results.</source>
        <extracomment>%1 = &quot;N match(es)&quot;.</extracomment>
        <translation>
            <numerusform>⏸ Interrompido a seu pedido — mostrando %1 em %n arquivo · %2 linhas verificadas · %3. Pesquise de novo para ver mais resultados.</numerusform>
            <numerusform>⏸ Interrompido a seu pedido — mostrando %1 em %n arquivos · %2 linhas verificadas · %3. Pesquise de novo para ver mais resultados.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+7"/>
        <source>✓ %1 across %n file(s) · scanned %2, %3 lines in %4.</source>
        <extracomment>%1 = &quot;N match(es)&quot;, %2 = &quot;N file(s)&quot; scanned.</extracomment>
        <translation>
            <numerusform>✓ %1 em %n arquivo · %2 e %3 linhas verificados em %4.</numerusform>
            <numerusform>✓ %1 em %n arquivos · %2 e %3 linhas verificados em %4.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+30"/>
        <source>No matches · scanned %n file(s) in %1.</source>
        <translation>
            <numerusform>Nenhuma ocorrência · %n arquivo verificado em %1.</numerusform>
            <numerusform>Nenhuma ocorrência · %n arquivos verificados em %1.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>Stopped at your request · kept %1 across %n file(s) · %2.</source>
        <extracomment>%1 = &quot;N match(es)&quot;.</extracomment>
        <translation>
            <numerusform>Interrompido a seu pedido · resultados mantidos: %1 em %n arquivo · %2.</numerusform>
            <numerusform>Interrompido a seu pedido · resultados mantidos: %1 em %n arquivos · %2.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>Found %1 across %n file(s) in %2.</source>
        <extracomment>%1 = &quot;N match(es)&quot;.</extracomment>
        <translation>
            <numerusform>A pesquisa encontrou %1 em %n arquivo em %2.</numerusform>
            <numerusform>A pesquisa encontrou %1 em %n arquivos em %2.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;Found %1 matches across %n file(s).&lt;/b&gt;</source>
        <translation type="vanished">
            <numerusform>&lt;b&gt;%1 ocorrências encontradas em %n arquivo.&lt;/b&gt;</numerusform>
            <numerusform>&lt;b&gt;%1 ocorrências encontradas em %n arquivos.&lt;/b&gt;</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="-385"/>
        <source>Scanned %1 of %2 files (%3%). %n file(s) still to go.&lt;br&gt;&lt;br&gt;Continuing may use 500&amp;nbsp;MB+ of RAM and take longer. What do you want to do?</source>
        <translation>
            <numerusform>%1 de %2 arquivos verificados (%3%). Falta %n arquivo.&lt;br&gt;&lt;br&gt;Continuar pode usar mais de 500&amp;nbsp;MB de RAM e demorar mais. O que você deseja fazer?</numerusform>
            <numerusform>%1 de %2 arquivos verificados (%3%). Faltam %n arquivos.&lt;br&gt;&lt;br&gt;Continuar pode usar mais de 500&amp;nbsp;MB de RAM e demorar mais. O que você deseja fazer?</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>⏸ Stopped at user request — showing %1 matches across %n file(s) · %2 lines scanned · %3. Search again to see more results.</source>
        <translation type="vanished">
            <numerusform>⏸ Interrompido a seu pedido — mostrando %1 ocorrências em %n arquivo · %2 linhas verificadas · %3. Pesquise de novo para ver mais resultados.</numerusform>
            <numerusform>⏸ Interrompido a seu pedido — mostrando %1 ocorrências em %n arquivos · %2 linhas verificadas · %3. Pesquise de novo para ver mais resultados.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>✓ %1 matches across %n file(s) · scanned %2 files, %3 lines in %4.</source>
        <translation type="vanished">
            <numerusform>✓ %1 ocorrências em %n arquivo · %2 arquivos e %3 linhas verificados em %4.</numerusform>
            <numerusform>✓ %1 ocorrências em %n arquivos · %2 arquivos e %3 linhas verificados em %4.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+439"/>
        <source>&quot;%1&quot;  %2 — %3 · %4 · %5</source>
        <extracomment>Search history row: %1 query, %2 option flags, %3 hit summary, %4 time, %5 folder</extracomment>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>&quot;%1&quot;  %2 — %3 · %4 · %5</translation>
    </message>
    <message>
        <source>🔎  &quot;%1&quot;  %2 — searching… · %3 · %4</source>
        <translation type="vanished">🔎  &quot;%1&quot;  %2 — pesquisando… · %3 · %4</translation>
    </message>
    <message>
        <location line="-551"/>
        <source>Walking folder tree — 0 files discovered (0%)…</source>
        <translation>Percorrendo a árvore de pastas — 0 arquivos encontrados (0%)…</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>Cancelling… (stopping worker threads)</source>
        <translation>Cancelando… (parando as threads de trabalho)</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>⚠ Found %1+ matches — scan is wide. Hit Cancel anytime or narrow your query.</source>
        <translation>⚠ Mais de %1 ocorrências encontradas — a varredura é ampla. Clique em Cancelar a qualquer momento ou restrinja a consulta.</translation>
    </message>
    <message numerus="yes">
        <location line="+12"/>
        <source>%n match(es)</source>
        <translation>
            <numerusform>%n ocorrência</numerusform>
            <numerusform>%n ocorrências</numerusform>
        </translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Project Search — large result set</source>
        <translation>Pesquisa no projeto — conjunto de resultados grande</translation>
    </message>
    <message>
        <source>&lt;b&gt;Found %1 matches across %2 file(s).&lt;/b&gt;</source>
        <translation type="vanished">&lt;b&gt;%1 ocorrências encontradas em %2 arquivo(s).&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Scanned %1 of %2 files (%3%). %4 file(s) still to go.&lt;br&gt;&lt;br&gt;Continuing may use 500&amp;nbsp;MB+ of RAM and take longer. What do you want to do?</source>
        <translation type="vanished">%1 de %2 arquivos verificados (%3%). Faltam %4 arquivo(s).&lt;br&gt;&lt;br&gt;Continuar pode usar 500&amp;nbsp;MB+ de RAM e demorar mais. O que você deseja fazer?</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Continue (find more)</source>
        <translation>Continuar (encontrar mais)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Show me these</source>
        <translation>Mostrar estes</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>▶ Continuing past %1 matches — full scan in progress.</source>
        <translation>▶ Continuando além de %1 ocorrências — varredura completa em andamento.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>⏸ Stopping at your request — wrapping up worker threads… (%1 matches kept)</source>
        <translation>⏸ Parando a seu pedido — finalizando as threads de trabalho… (%1 ocorrências mantidas)</translation>
    </message>
    <message>
        <location line="+46"/>
        <source>filename matches query</source>
        <translation>o nome do arquivo corresponde à consulta</translation>
    </message>
    <message>
        <location line="+66"/>
        <source>match=%1%</source>
        <extracomment>Relevance badge on a search result row; %1 = percentage, right-aligned</extracomment>
        <translation>corresp.=%1%</translation>
    </message>
    <message>
        <location line="+93"/>
        <source>%1 ms</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>%1 ms</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>%1 s</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>%1 s</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>%1 min %2 s</source>
        <translation>%1 min e %2 s</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 h %2 min %3 s</source>
        <translation>%1 h, %2 min e %3 s</translation>
    </message>
    <message>
        <source>No matches — scanned %1 files, %2 lines in %3.</source>
        <translation type="vanished">Nenhuma ocorrência — %1 arquivos e %2 linhas verificados em %3.</translation>
    </message>
    <message>
        <source>⏸ Stopped at user request — showing %1 matches across %2 file(s) · %3 lines scanned · %4. Search again to see more results.</source>
        <translation type="vanished">⏸ Interrompido a seu pedido — mostrando %1 ocorrências em %2 arquivo(s) · %3 linhas verificadas · %4. Pesquise de novo para ver mais resultados.</translation>
    </message>
    <message>
        <source>✓ %1 matches across %2 file(s) · scanned %3 files, %4 lines in %5.</source>
        <translation type="vanished">✓ %1 ocorrências em %2 arquivo(s) · %3 arquivos e %4 linhas verificados em %5.</translation>
    </message>
    <message>
        <location line="+117"/>
        <source>Notepatra — Project Search</source>
        <translation>Notepatra — Pesquisa no projeto</translation>
    </message>
    <message>
        <source>No matches · scanned %1 files in %2.</source>
        <translation type="vanished">Nenhuma ocorrência · %1 arquivos verificados em %2.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Notepatra — Project Search (partial)</source>
        <translation>Notepatra — Pesquisa no projeto (parcial)</translation>
    </message>
    <message>
        <source>Stopped at your request · kept %1 matches across %2 files · %3.</source>
        <translation type="vanished">Interrompido a seu pedido · %1 ocorrências mantidas em %2 arquivos · %3.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Notepatra — Project Search done</source>
        <translation>Notepatra — Pesquisa no projeto concluída</translation>
    </message>
    <message>
        <source>Found %1 matches across %2 files in %3.</source>
        <translation type="vanished">%1 ocorrências encontradas em %2 arquivos em %3.</translation>
    </message>
    <message>
        <location line="+49"/>
        <source>no hits</source>
        <translation>nenhum resultado</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 in %2</source>
        <comment>search hit summary: %1 = N hit(s), %2 = M file(s)</comment>
        <translation>%1 em %2</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n hit(s)</source>
        <translation>
            <numerusform>%n resultado</numerusform>
            <numerusform>%n resultados</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="-454"/>
        <location line="+455"/>
        <source>%n file(s)</source>
        <translation>
            <numerusform>%n arquivo</numerusform>
            <numerusform>%n arquivos</numerusform>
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
        <translation>Percorrendo a árvore de pastas — %1 arquivos encontrados · %2 decorridos</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Searching — %1 / %2 files (%3%) · %4 lines · %5 matches · %6 elapsed</source>
        <translation>Pesquisando — %1 / %2 arquivos (%3%) · %4 linhas · %5 ocorrências · %6 decorridos</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>
· current: %1</source>
        <translation>
· atual: %1</translation>
    </message>
</context>
<context>
    <name>ProjectSearchWorker</name>
    <message>
        <location line="-1812"/>
        <source>Invalid regex: %1</source>
        <translation>Regex inválida: %1</translation>
    </message>
</context>
<context>
    <name>RestClient</name>
    <message>
        <location filename="../src/restclient.cpp" line="+103"/>
        <source>REST Client</source>
        <translation>Cliente REST</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Environment:</source>
        <translation>Ambiente:</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+408"/>
        <source>No environment</source>
        <translation>Nenhum ambiente</translation>
    </message>
    <message>
        <location line="-407"/>
        <location line="+413"/>
        <source>Environments come from http-client.env.json, and http-client.private.env.json for secrets, next to the .http file.</source>
        <translation>Os ambientes vêm de http-client.env.json, e de http-client.private.env.json para segredos, ao lado do arquivo .http.</translation>
    </message>
    <message>
        <location line="-393"/>
        <source>https://api.example.com/users  or  {{baseUrl}}/users</source>
        <translation>https://api.example.com/users  ou  {{baseUrl}}/users</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Send</source>
        <translation>Enviar</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Stop the request that is running</source>
        <translation>Parar a requisição em execução</translation>
    </message>
    <message>
        <location line="+14"/>
        <location line="+41"/>
        <source>Headers</source>
        <translation>Cabeçalhos</translation>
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

Para requisições POST/PUT/PATCH. {{variables}} também funcionam aqui.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+34"/>
        <source>Body</source>
        <translation>Corpo</translation>
    </message>
    <message>
        <location line="-28"/>
        <location line="+1005"/>
        <source>Import cURL</source>
        <translation>Importar cURL</translation>
    </message>
    <message>
        <location line="-1004"/>
        <source>Fill the request from a pasted curl command</source>
        <translation>Preencher a requisição a partir de um comando curl colado</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy as cURL</source>
        <translation>Copiar como cURL</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy this request as a curl command. {{variables}} stay unexpanded so tokens are not put on the clipboard.</source>
        <translation>Copiar esta requisição como um comando curl. As {{variables}} ficam sem expandir para que tokens não vão para a área de transferência.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Response will appear here.</source>
        <translation>A resposta aparecerá aqui.</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Open in tab</source>
        <translation>Abrir em aba</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open the whole response body in a new editor tab</source>
        <translation>Abrir o corpo inteiro da resposta em uma nova aba do editor</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save…</source>
        <translation>Salvar…</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save the raw response bytes to a file</source>
        <translation>Salvar os bytes brutos da resposta em um arquivo</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy</source>
        <translation>Copiar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy the text shown below</source>
        <translation>Copiar o texto mostrado abaixo</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Set a method and URL, or press Send Request (%1) in a .http file. The response body shows here; JSON is pretty-printed.</source>
        <translation>Defina um método e uma URL ou pressione Enviar requisição (%1) em um arquivo .http. O corpo da resposta aparece aqui; JSON é formatado.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Status line and response headers.</source>
        <translation>Linha de status e cabeçalhos da resposta.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>History</source>
        <translation>Histórico</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Double-click to load a request, then press Send. Secret header values are saved as &lt;redacted&gt;; fill them in before re-sending.</source>
        <translation>Clique duas vezes para carregar uma requisição e depois pressione Enviar. Os valores de cabeçalhos secretos são salvos como &lt;redacted&gt;; preencha-os antes de reenviar.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Clear history</source>
        <translation>Limpar histórico</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Time</source>
        <translation>Hora</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Method</source>
        <translation>Método</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>URL</source>
        <translation>URL</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Status</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Status</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>ms</source>
        <translation>ms</translation>
    </message>
    <message>
        <location line="+263"/>
        <source>Environment file problem: %1</source>
        <translation>Problema no arquivo de ambiente: %1</translation>
    </message>
    <message>
        <location line="+10"/>
        <location line="+21"/>
        <location line="+682"/>
        <source>A request is still running. Cancel it first.</source>
        <translation>Uma requisição ainda está em execução. Cancele-a primeiro.</translation>
    </message>
    <message>
        <location line="-698"/>
        <location line="+22"/>
        <source>Not sent</source>
        <translation>Não enviada</translation>
    </message>
    <message>
        <location line="-22"/>
        <source>The selection has no request line (METHOD URL).</source>
        <translation>A seleção não tem linha de requisição (MÉTODO URL).</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>There is no request at line %1. Put the caret inside a request block (between ### lines).</source>
        <translation>Não há requisição na linha %1. Coloque o cursor dentro de um bloco de requisição (entre linhas ###).</translation>
    </message>
    <message numerus="yes">
        <location line="+207"/>
        <source>Not sent: undefined variable(s) %1</source>
        <extracomment>%1 = the variable name(s), comma-separated; the count picks the plural form</extracomment>
        <translation>
            <numerusform>Não enviada: variável indefinida %1</numerusform>
            <numerusform>Não enviada: variáveis indefinidas %1</numerusform>
        </translation>
    </message>
    <message>
        <location line="-40"/>
        <source>Enter a URL first.</source>
        <translation>Digite uma URL primeiro.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Not sent: fill in the &lt;redacted&gt; values</source>
        <translation>Não enviada: preencha os valores &lt;redacted&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>History never stores secrets. Replace each &lt;redacted&gt; value in the URL, headers or body (or use a {{variable}}), or paste back a body history did not keep, and press Send again.</source>
        <translation>O histórico nunca armazena segredos. Substitua cada valor &lt;redacted&gt; na URL, nos cabeçalhos ou no corpo (ou use uma {{variable}}), ou cole de volta um corpo que o histórico não guardou, e pressione Enviar de novo.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Not sent: body from a file</source>
        <translation>Não enviada: corpo de um arquivo</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>A body read from a file (%1) is not supported. Paste the body into the Body tab instead.</source>
        <translation>Um corpo lido de um arquivo (%1) não é suportado. Cole o corpo na aba Corpo.</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Define variables with @name = value in the .http file, or in http-client.env.json / http-client.private.env.json next to it and pick that environment above.</source>
        <translation>Defina variáveis com @nome = valor no arquivo .http, ou em http-client.env.json / http-client.private.env.json ao lado dele, e escolha esse ambiente acima.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>%1 refers back to itself. Define variables with @name = value in the .http file, or in http-client.env.json / http-client.private.env.json next to it and pick that environment above.</source>
        <translation>%1 faz referência a si mesma. Defina variáveis com @nome = valor no arquivo .http, ou em http-client.env.json / http-client.private.env.json ao lado dele, e escolha esse ambiente acima.</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Not sent: unsupported URL</source>
        <translation>Não enviada: URL não suportada</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Only http:// and https:// URLs can be sent.</source>
        <translation>Somente URLs http:// e https:// podem ser enviadas.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Not sent: invalid URL</source>
        <translation>Não enviada: URL inválida</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>Sending…</source>
        <translation>Enviando…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 %2
Sending…</source>
        <translation>%1 %2
Enviando…</translation>
    </message>
    <message>
        <location line="+44"/>
        <source>Timed out after %1 s</source>
        <translation>Tempo esgotado após %1 s</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Stopped: response larger than %1</source>
        <translation>Interrompido: resposta maior que %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Cancelled</source>
        <translation>Cancelado</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>Redirect not followed. Location: %1</source>
        <translation>Redirecionamento não seguido. Location: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+47"/>
        <source>Error</source>
        <translation>Erro</translation>
    </message>
    <message>
        <location line="-42"/>
        <source>DNS lookup failed: check the URL or your network.</source>
        <translation>Falha na consulta DNS: verifique a URL ou a sua rede.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Connection refused: nothing is listening on that port.</source>
        <translation>Conexão recusada: nada está escutando nessa porta.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>TLS handshake failed: invalid, expired or self-signed certificate. Certificate errors are never ignored.</source>
        <translation>Falha no handshake TLS: certificado inválido, expirado ou autoassinado. Erros de certificado nunca são ignorados.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>TLS: %1</source>
        <extracomment>%1 lists the TLS errors Qt reported, separated by semicolons.</extracomment>
        <translation>Erros de TLS: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>No response.</source>
        <translation>Sem resposta.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Binary response, %1 bytes%2. Use Save… to keep it.</source>
        <translation>Resposta binária, %1 bytes%2. Use Salvar… para guardá-la.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Showing the first %1 of %2. Open in tab or Save… gets the whole response.</source>
        <translation>Mostrando os primeiros %1 de %2. Abrir em aba ou Salvar… obtém a resposta inteira.</translation>
    </message>
    <message>
        <location line="+75"/>
        <source>Binary response: not shown as text. Use Save… to keep it.</source>
        <translation>Resposta binária: não exibida como texto. Use Salvar… para guardá-la.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The response has no body.</source>
        <translation>A resposta não tem corpo.</translation>
    </message>
    <message>
        <location line="+68"/>
        <source>All Files (*)</source>
        <translation>Todos os arquivos (*)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>%1 files (*.%2);;All Files (*)</source>
        <translation>Arquivos %1 (*.%2);;Todos os arquivos (*)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save Response</source>
        <translation>Salvar resposta</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Saved %1 bytes to %2</source>
        <translation>%1 bytes salvos em %2</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Could not save: %1</source>
        <translation>Não foi possível salvar: %1</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Import failed</source>
        <translation>Falha na importação</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Imported from cURL. Press Send to run it.</source>
        <translation>Importado do cURL. Pressione Enviar para executar.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Copied as cURL. {{variables}} are left unexpanded so tokens are not put on the clipboard.</source>
        <translation>Copiado como cURL. As {{variables}} ficam sem expandir para que tokens não vão para a área de transferência.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copied as cURL.</source>
        <translation>Copiado como cURL.</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Paste a curl command (bash or Windows cmd). Files (-d @file) are never read, and -k does not turn certificate checks off.</source>
        <translation>Cole um comando curl (bash ou cmd do Windows). Arquivos (-d @file) nunca são lidos, e -k não desativa as verificações de certificado.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Import</source>
        <translation>Importar</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>Loaded from history. Press Send to run it again.</source>
        <translation>Carregado do histórico. Pressione Enviar para executar de novo.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Values marked &lt;redacted&gt; were not saved; fill them in before sending.</source>
        <translation>Os valores marcados como &lt;redacted&gt; não foram salvos; preencha-os antes de enviar.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>History did not keep this body (too large, or not text); paste it in before sending.</source>
        <translation>O histórico não guardou este corpo (grande demais ou não é texto); cole-o antes de enviar.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Ready</source>
        <translation>Pronto</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Could not clear history: %1</source>
        <translation>Não foi possível limpar o histórico: %1</translation>
    </message>
</context>
<context>
    <name>RustCore</name>
    <message>
        <location filename="../src/rustbridge.cpp" line="+346"/>
        <source>Line and column numbers refer to the text before the fix; Show Diff shows both sides.</source>
        <translation>Os números de linha e coluna se referem ao texto antes da correção; Mostrar diff mostra os dois lados.</translation>
    </message>
</context>
<context>
    <name>SearchResultsPanel</name>
    <message>
        <location filename="../src/searchresults.cpp" line="+99"/>
        <source>  Search Results</source>
        <translation>  Resultados da pesquisa</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Close Search Results</source>
        <translation>Fechar os resultados da pesquisa</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Clear</source>
        <translation>Limpar</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Clear all stacked search sessions (and on-disk history)</source>
        <translation>Limpar todas as sessões de pesquisa empilhadas (e o histórico no disco)</translation>
    </message>
    <message>
        <location line="+91"/>
        <source>&amp;Open</source>
        <translation>&amp;Abrir</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&amp;Copy</source>
        <translation>&amp;Copiar</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy &amp;Path</source>
        <translation>Copiar ca&amp;minho</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&amp;Expand all</source>
        <translation>&amp;Expandir tudo</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Co&amp;llapse all</source>
        <translation>Reco&amp;lher tudo</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Select &amp;All</source>
        <translation>Selecionar &amp;tudo</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Clea&amp;r all sessions</source>
        <translation>Limpa&amp;r todas as sessões</translation>
    </message>
    <message>
        <location line="+171"/>
        <source>Search &quot;%1&quot; — searching… · %2</source>
        <extracomment>Search results session row: %1 = search term, %2 = time of day.</extracomment>
        <translation>Pesquisa &quot;%1&quot; — pesquisando… · %2</translation>
    </message>
    <message>
        <location line="+45"/>
        <source>Search &quot;%1&quot; — %2 · %3</source>
        <extracomment>Search results session row: %1 = search term, %2 = hit summary, %3 = time of day.</extracomment>
        <translation>Pesquisa &quot;%1&quot; — %2 · %3</translation>
    </message>
    <message>
        <source>Clear &amp;all sessions</source>
        <translation type="vanished">Limpar todas as &amp;sessões</translation>
    </message>
    <message>
        <source>🔎  Search &quot;%1&quot; — searching… · %2</source>
        <extracomment>Search results session row: %1 = search term, %2 = time of day.</extracomment>
        <translation type="vanished">🔎  Pesquisa &quot;%1&quot; — pesquisando… · %2</translation>
    </message>
    <message>
        <location line="-6"/>
        <source>no hits</source>
        <translation>nenhum resultado</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 in %2</source>
        <comment>search hit summary: %1 = N hit(s), %2 = M file(s)</comment>
        <translation>%1 em %2</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n hit(s)</source>
        <translation>
            <numerusform>%n resultado</numerusform>
            <numerusform>%n resultados</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n file(s)</source>
        <translation>
            <numerusform>%n arquivo</numerusform>
            <numerusform>%n arquivos</numerusform>
        </translation>
    </message>
    <message>
        <source>🔎  Search &quot;%1&quot; — %2 · %3</source>
        <extracomment>Search results session row: %1 = search term, %2 = hit summary, %3 = time of day.</extracomment>
        <translation type="vanished">🔎  Pesquisa &quot;%1&quot; — %2 · %3</translation>
    </message>
    <message numerus="yes">
        <location line="+24"/>
        <source>  %1 (%n hit(s))</source>
        <extracomment>Search results file row: %1 = file name, %n = number of hits.</extracomment>
        <translation>
            <numerusform>  %1 (%n resultado)</numerusform>
            <numerusform>  %1 (%n resultados)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+30"/>
        <source>  Line %1:	%2</source>
        <extracomment>Search results match row: %1 = line number, %2 = the line&apos;s text.</extracomment>
        <translation>  Linha %1:	%2</translation>
    </message>
</context>
<context>
    <name>Shortcuts</name>
    <message>
        <location filename="../src/shortcut_hints.h" line="+117"/>
        <source>%1 or %2</source>
        <extracomment>Two keyboard shortcuts that do the same thing, e.g. &quot;Ctrl+Q or Ctrl+Shift+A&quot;.</extracomment>
        <translation>%1 ou %2</translation>
    </message>
</context>
<context>
    <name>SqlFmtPanel</name>
    <message>
        <location filename="../src/sqlfmtpanel.cpp" line="-314"/>
        <source>SQL Formatter</source>
        <translation>Formatador SQL</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Dialect:</source>
        <translation>Dialeto:</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>UPPERCASE keywords</source>
        <translation>Palavras-chave em MAIÚSCULAS</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Indent:</source>
        <translation>Recuo:</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Format</source>
        <translation>Formatar</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Claude-style expanded formatting — one column per line, JOINs aligned, WHERE predicates stacked, CASE/WHEN expanded.</source>
        <translation>Formatação expandida no estilo do Claude — uma coluna por linha, JOINs alinhados, predicados do WHERE empilhados, CASE/WHEN expandidos.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Compact</source>
        <translation>Compacto</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Compact / one-line-where-possible. Short queries stay on a single line; long ones break only at major clauses (SELECT / FROM / WHERE / GROUP BY).</source>
        <translation>Compacto / em uma linha quando possível. Consultas curtas ficam em uma única linha; as longas quebram só nas cláusulas principais (SELECT / FROM / WHERE / GROUP BY).</translation>
    </message>
    <message>
        <location line="+7"/>
        <location line="+445"/>
        <location line="+37"/>
        <source>AI Fix (Ollama)</source>
        <translation>Correção com IA (Ollama)</translation>
    </message>
    <message>
        <location line="-479"/>
        <source>Ask a local LLM to fix SQL syntax errors (preserves intent).</source>
        <translation>Pedir a um LLM local para corrigir erros de sintaxe SQL (preserva a intenção).</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Copy Output</source>
        <translation>Copiar saída</translation>
    </message>
    <message>
        <source>💡 Paste SQL into the panel below, choose dialect, click Format</source>
        <translation type="vanished">💡 Cole o SQL no painel abaixo, escolha o dialeto e clique em Formatar</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Paste SQL into the panel below, choose dialect, click Format</source>
        <translation>Cole o SQL no painel abaixo, escolha o dialeto e clique em Formatar</translation>
    </message>
    <message>
        <location line="+36"/>
        <source>Dialect: %1 — keyword set updated</source>
        <translation>Dialeto: %1 — conjunto de palavras-chave atualizado</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Nothing to copy — panel is empty</source>
        <translation>Nada para copiar — o painel está vazio</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>✓ Copied %1 chars to clipboard</source>
        <translation>✓ %1 caracteres copiados para a área de transferência</translation>
    </message>
    <message>
        <location line="+124"/>
        <location line="+42"/>
        <location line="+142"/>
        <source>Empty input — paste SQL into the panel below first</source>
        <translation>Entrada vazia — cole o SQL no painel abaixo primeiro</translation>
    </message>
    <message>
        <location line="-179"/>
        <source>Formatting %1 chars (%2)...</source>
        <extracomment>%1 is a character count, %2 the SQL dialect name.</extracomment>
        <translation>Formatando %1 caracteres (%2)...</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>✗ Format failed: %1</source>
        <translation>✗ Falha ao formatar: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>✗ Format failed (unknown error)</source>
        <translation>✗ Falha ao formatar (erro desconhecido)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✗ Formatter returned empty output</source>
        <translation>✗ O formatador retornou saída vazia</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>✓ Formatted — %1 chars, %2 lines</source>
        <translation>✓ Formatado — %1 caracteres, %2 linhas</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Compacting %1 chars (%2)...</source>
        <extracomment>%1 is a character count, %2 the SQL dialect name.</extracomment>
        <translation>Compactando %1 caracteres (%2)...</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>✗ Compact failed: %1</source>
        <translation>✗ Falha ao compactar: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>✗ Compact failed (unknown error)</source>
        <translation>✗ Falha ao compactar (erro desconhecido)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✗ Compact formatter returned empty output</source>
        <translation>✗ O formatador compacto retornou saída vazia</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>✓ Compact — %1 chars, %2 lines</source>
        <translation>✓ Compacto — %1 caracteres, %2 linhas</translation>
    </message>
    <message>
        <location line="+122"/>
        <source>Ollama not running — start it: ollama serve</source>
        <translation>O Ollama não está em execução — inicie-o: ollama serve</translation>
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
        <translation>-- O Ollama não está em execução.
-- Configuração:
--   1. Instale:  curl -fsSL https://ollama.com/install.sh | sh
--   2. Baixe:    ollama pull qwen2.5-coder:7b
--   3. Inicie:   ollama serve
--   4. Clique em Correção com IA de novo
</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>No models installed — run: ollama pull qwen2.5-coder:7b</source>
        <translation>Nenhum modelo instalado — execute: ollama pull qwen2.5-coder:7b</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Calling Ollama (%1)…</source>
        <translation>Chamando o Ollama (%1)…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>AI Fixing…</source>
        <translation>Corrigindo com IA…</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>AI Fixing… (%1 chars)</source>
        <translation>Corrigindo com IA… (%1 caracteres)</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>AI fix returned empty output — try a different model</source>
        <translation>A correção com IA retornou saída vazia — tente outro modelo</translation>
    </message>
    <message numerus="yes">
        <location line="+25"/>
        <source>Fixed in %1 s with %2 char(s) changed</source>
        <extracomment>%1 is seconds, %2 a signed character delta such as +12 or -3.</extracomment>
        <translation>
            <numerusform>Corrigido em %1 s com %2 caractere alterado</numerusform>
            <numerusform>Corrigido em %1 s com %2 caracteres alterados</numerusform>
        </translation>
    </message>
    <message>
        <location line="+9"/>
        <source>AI fix failed: %1</source>
        <translation>A correção com IA falhou: %1</translation>
    </message>
</context>
<context>
    <name>SqlNotebookWidget</name>
    <message numerus="yes">
        <location filename="../src/sql_notebook.cpp" line="-537"/>
        <source>... (%n more lines)</source>
        <extracomment>Shown under a cut-off SQL cell preview; %n is the number of hidden lines.</extracomment>
        <translation>
            <numerusform>... (mais %n linha)</numerusform>
            <numerusform>... (mais %n linhas)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+109"/>
        <source>Connection the cells run against</source>
        <translation>Conexão em que as células são executadas</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Allow writes</source>
        <translation>Permitir gravações</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Let cells run statements that change data. Always on for the temporary scratch databases.</source>
        <translation>Permite que as células executem instruções que alteram dados. Sempre ativado para os bancos de dados temporários de rascunho.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Run All</source>
        <translation>Executar tudo</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Stop</source>
        <translation>Parar</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Tip: add -- %% lines to split this file into cells</source>
        <translation>Dica: adicione linhas -- %% para dividir este arquivo em células</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Without -- %% lines, %1 runs the statement under the cursor.</source>
        <translation>Sem linhas -- %%, %1 executa a instrução sob o cursor.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>No SQL cells yet. Split the file into cells with lines containing -- %%</source>
        <translation>Ainda não há células SQL. Divida o arquivo em células com linhas contendo -- %%</translation>
    </message>
    <message>
        <source>Timed out after %1 s.</source>
        <translation type="vanished">Tempo esgotado após %1 s.</translation>
    </message>
    <message>
        <source>Timed out after %1 ms.</source>
        <translation type="vanished">Tempo esgotado após %1 ms.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>%1 s</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>%1 s</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>%1 ms</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>%1 ms</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Timed out after %1 before the statement started; the cell did not run.</source>
        <translation>Tempo esgotado após %1 antes de a instrução começar; a célula não foi executada.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Waited %1 for %2; the cell did not run. Run it again when that has finished.</source>
        <translation>A célula aguardou durante %1 %2, e não foi executada. Execute-a novamente quando isso terminar.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Timed out after %1.</source>
        <translation>Tempo esgotado após %1.</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>Scratch (SQLite, temporary)</source>
        <translation>Rascunho (SQLite, temporário)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Scratch (DuckDB, temporary)</source>
        <translation>Rascunho (DuckDB, temporário)</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>The selected connection no longer exists.</source>
        <translation>A conexão selecionada não existe mais.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Could not create a temporary folder for the scratch database.</source>
        <translation>Não foi possível criar uma pasta temporária para o banco de dados de rascunho.</translation>
    </message>
    <message>
        <location line="+119"/>
        <source>[%1] Notes</source>
        <translation>[%1] Notas</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>[%1] SQL</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>[%1] SQL</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Run</source>
        <translation>Executar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Run this cell (%1 in the editor; %2 runs and moves to the next cell)</source>
        <translation>Executar esta célula (%1 no editor; %2 executa e vai para a próxima célula)</translation>
    </message>
    <message>
        <location line="+57"/>
        <source>Running...</source>
        <translation>Executando...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Waiting for %1. The cell runs when that has finished.</source>
        <translation>Aguardando %1. A célula será executada quando isso terminar.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>(stale: the cell changed since this run) %1</source>
        <translation>(desatualizado: a célula mudou desde esta execução) %1</translation>
    </message>
    <message>
        <location line="+70"/>
        <location line="+87"/>
        <source>Error: %1</source>
        <translation>Erro: %1</translation>
    </message>
    <message>
        <location line="-43"/>
        <source>The database may still finish the query in the background; its result is discarded.</source>
        <translation>O banco de dados ainda pode terminar a consulta em segundo plano; o resultado é descartado.</translation>
    </message>
    <message numerus="yes">
        <location line="+28"/>
        <source>%n row(s) in %1 ms (truncated: showing the first %2 rows)</source>
        <translation>
            <numerusform>%n linha em %1 ms (truncado: mostrando as primeiras %2 linhas)</numerusform>
            <numerusform>%n linhas em %1 ms (truncado: mostrando as primeiras %2 linhas)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n row(s) in %1 ms</source>
        <translation>
            <numerusform>%n linha em %1 ms</numerusform>
            <numerusform>%n linhas em %1 ms</numerusform>
        </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Done in %1 ms</source>
        <translation>Concluído em %1 ms</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+101"/>
        <source>Stopped.</source>
        <translation>Interrompido.</translation>
    </message>
    <message>
        <location line="-99"/>
        <source>Error: read-only connection. This statement changes data or is not a single statement; tick &quot;Allow writes&quot; to run it.</source>
        <translation>Erro: conexão somente leitura. Esta instrução altera dados ou não é uma instrução única; marque &quot;Permitir gravações&quot; para executá-la.</translation>
    </message>
    <message>
        <location line="+72"/>
        <source>Statement at line %1: </source>
        <translation>Instrução na linha %1: </translation>
    </message>
</context>
<context>
    <name>TabManager</name>
    <message>
        <location filename="../src/tabmanager.cpp" line="+147"/>
        <source>Close</source>
        <translation>Fechar</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Close Multiple</source>
        <translation>Fechar várias</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close All BUT This</source>
        <translation>Fechar todas, EXCETO esta</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close All to the Left</source>
        <translation>Fechar todas à esquerda</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close All to the Right</source>
        <translation>Fechar todas à direita</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close All</source>
        <translation>Fechar tudo</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Save</source>
        <translation>Salvar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save As...</source>
        <translation>Salvar como...</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Rename...</source>
        <translation>Renomear...</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Copy Full Path</source>
        <translation>Copiar caminho completo</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy Filename</source>
        <translation>Copiar nome do arquivo</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy Directory Path</source>
        <translation>Copiar caminho do diretório</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Open Containing Folder</source>
        <translation>Abrir pasta do arquivo</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open Terminal Here</source>
        <translation>Abrir terminal aqui</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Read-Only</source>
        <translation>Somente leitura</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Apply Color to Tab</source>
        <translation>Aplicar cor à aba</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Red</source>
        <translation>Vermelho</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Orange</source>
        <translation>Laranja</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Yellow</source>
        <translation>Amarelo</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Green</source>
        <translation>Verde</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Blue</source>
        <translation>Azul</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Purple</source>
        <translation>Roxo</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Pink</source>
        <translation>Rosa</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Custom Color...</source>
        <translation>Cor personalizada...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Pick Tab Color</source>
        <translation>Escolher a cor da aba</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Remove Color</source>
        <translation>Remover cor</translation>
    </message>
</context>
<context>
    <name>TerminalWidget</name>
    <message>
        <location filename="../src/terminal.cpp" line="+344"/>
        <source>Terminal</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Terminal</translation>
    </message>
    <message>
        <location line="+465"/>
        <source>Type a command and press Enter…</source>
        <translation>Digite um comando e pressione Enter…</translation>
    </message>
    <message>
        <location line="-426"/>
        <source>Stop</source>
        <translation>Parar</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Terminate the running command</source>
        <translation>Encerrar o comando em execução</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copy Output</source>
        <translation>Copiar saída</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy everything this terminal has printed</source>
        <translation>Copiar tudo o que este terminal exibiu</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>&lt;br&gt;&lt;span style=&apos;color:#808080;&apos;&gt;[exit %1]&lt;/span&gt;&lt;br&gt;</source>
        <translation>&lt;br&gt;&lt;span style=&apos;color:#808080;&apos;&gt;[código de saída %1]&lt;/span&gt;&lt;br&gt;</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Terminal — %1</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Terminal — %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;span style=&apos;color:#4EC9B0;&apos;&gt;Notepatra Terminal&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#4EC9B0;&apos;&gt;Terminal do Notepatra&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;span style=&apos;color:#808080;&apos;&gt;Shell: &lt;b&gt;%1&lt;/b&gt; &amp;nbsp; · &amp;nbsp; %2&lt;/span&gt;</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>&lt;span style=&apos;color:#808080;&apos;&gt;Shell: &lt;b&gt;%1&lt;/b&gt; &amp;nbsp; · &amp;nbsp; %2&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&lt;span style=&apos;color:#808080;&apos;&gt;Type commands below. cd, clear, and any %1 syntax work.&lt;/span&gt;
</source>
        <extracomment>%1 = shell name (bash, zsh, pwsh...); &quot;cd&quot; and &quot;clear&quot; are commands, keep them</extracomment>
        <translation>&lt;span style=&apos;color:#808080;&apos;&gt;Digite os comandos abaixo. cd, clear e qualquer sintaxe do %1 funcionam.&lt;/span&gt;
</translation>
    </message>
    <message>
        <location line="+125"/>
        <source>&lt;span style=&apos;color:#F44747;&apos;&gt;cd: %1: No such directory&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#F44747;&apos;&gt;cd: %1: diretório inexistente&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>&lt;span style=&apos;color:#F2C14E;&apos;&gt;⚠ &lt;b&gt;%1&lt;/b&gt; is interactive — opening in a system console window.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#F2C14E;&apos;&gt;⚠ &lt;b&gt;%1&lt;/b&gt; é interativo — abrindo em uma janela de console do sistema.&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;span style=&apos;color:#F44747;&apos;&gt;Could not start cmd.exe.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#F44747;&apos;&gt;Não foi possível iniciar o cmd.exe.&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&lt;span style=&apos;color:#F44747;&apos;&gt;`script` not found — install util-linux to run interactive CLIs inline.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#F44747;&apos;&gt;`script` não encontrado — instale o util-linux para executar CLIs interativas no próprio terminal.&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>&lt;span style=&apos;color:#4EC9B0;&apos;&gt;▶ %1 running — type below to send input, press Stop to end it&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#4EC9B0;&apos;&gt;▶ %1 em execução — digite abaixo para enviar entrada, clique em Parar para encerrá-lo&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>&lt;span style=&apos;color:#F2C14E;&apos;&gt;⚠ &lt;b&gt;%1&lt;/b&gt; is a fullscreen TTY app — opening in your system terminal.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#F2C14E;&apos;&gt;⚠ &lt;b&gt;%1&lt;/b&gt; é um aplicativo TTY de tela cheia — abrindo no terminal do sistema.&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;span style=&apos;color:#F44747;&apos;&gt;No terminal emulator found on PATH.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#F44747;&apos;&gt;Nenhum emulador de terminal encontrado no PATH.&lt;/span&gt;</translation>
    </message>
</context>
<context>
    <name>TypingComposer</name>
    <message>
        <location filename="../src/typing_composer.cpp" line="+269"/>
        <source>You are typing:</source>
        <extracomment>Typing popup header, followed by the Latin letters typed so far.</extracomment>
        <translation>Você está digitando:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Space: pick  ·  Up/Down: choose  ·  Esc: keep Latin</source>
        <extracomment>Typing popup footer: the keys that choose a candidate.</extracomment>
        <translation>Espaço: aceitar  ·  Cima/Baixo: escolher  ·  Esc: manter em latim</translation>
    </message>
</context>
<context>
    <name>Updater</name>
    <message>
        <location filename="../src/updater.cpp" line="+339"/>
        <source>Downloading — %1 / %2 MB</source>
        <translation>Baixando — %1 / %2 MB</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Downloading — %1 MB</source>
        <translation>Baixando — %1 MB</translation>
    </message>
    <message>
        <location line="+53"/>
        <source>Launch Installer</source>
        <translation>Iniciar instalador</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not launch the installer:
%1

The file has been downloaded and verified. You can run it manually.</source>
        <translation>Não foi possível iniciar o instalador:
%1

O arquivo foi baixado e verificado. Você pode executá-lo manualmente.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Open DMG</source>
        <translation>Abrir DMG</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not open the disk image.
It has been downloaded to:
%1</source>
        <translation>Não foi possível abrir a imagem de disco.
Ela foi baixada para:
%1</translation>
    </message>
    <message>
        <location line="+40"/>
        <source>Notepatra could not tell how this copy was installed, so it will not guess which installer to use.</source>
        <translation>O Notepatra não conseguiu identificar como esta cópia foi instalada, então não vai adivinhar qual instalador usar.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>This release has no %1 download, the kind of install this copy came from. Notepatra will not switch it to a different kind of install.</source>
        <translation>Esta versão não tem download de %1, o tipo de instalação de onde esta cópia veio. O Notepatra não vai trocá-la para outro tipo de instalação.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>No installer matching your platform was found in this release.</source>
        <translation>Nenhum instalador compatível com a sua plataforma foi encontrado nesta versão.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+21"/>
        <location line="+13"/>
        <source>Update</source>
        <translation>Atualização</translation>
    </message>
    <message>
        <location line="-33"/>
        <source>%1 Opening the release page so you can pick a download manually.

Your current installation is untouched.</source>
        <translation>%1 Abrindo a página da versão para você escolher um download manualmente.

Sua instalação atual não foi alterada.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>This release does not publish a SHA256SUMS file, so we cannot verify the download. Opening the release page so you can download + verify manually.

Your current installation is untouched.</source>
        <translation>Esta versão não publica um arquivo SHA256SUMS, então não é possível verificar o download. Abrindo a página da versão para você baixar + verificar manualmente.

Sua instalação atual não foi alterada.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Could not locate a writable Downloads folder. Aborting.

Your current installation is untouched.</source>
        <translation>Não foi possível localizar uma pasta Downloads gravável. Cancelando.

Sua instalação atual não foi alterada.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Downloading Notepatra %1</source>
        <translation>Baixando o Notepatra %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Starting download…</source>
        <translation>Iniciando o download…</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Cancel</source>
        <translation>Cancelar</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Download Failed</source>
        <translation>Falha no download</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The download did not complete. Your current installation is untouched.

You can try again later.</source>
        <translation>O download não foi concluído. Sua instalação atual não foi alterada.

Você pode tentar novamente mais tarde.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Verifying checksum…</source>
        <translation>Verificando a soma de verificação…</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Checksum Unreachable</source>
        <translation>Soma de verificação inacessível</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not download the SHA256SUMS file. Refusing to install an unverified download.

Your current installation is untouched.</source>
        <translation>Não foi possível baixar o arquivo SHA256SUMS. A instalação de um download não verificado foi recusada.

Sua instalação atual não foi alterada.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Checksum Missing</source>
        <translation>Soma de verificação ausente</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The SHA256SUMS file does not list %1. Refusing to install an unverified download.

Your current installation is untouched.</source>
        <translation>O arquivo SHA256SUMS não lista %1. A instalação de um download não verificado foi recusada.

Sua instalação atual não foi alterada.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Checksum Mismatch</source>
        <translation>Soma de verificação divergente</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The download does not match the expected SHA-256. It may have been corrupted in transit.

Expected: %1
Actual:&amp;nbsp;&amp;nbsp; %2

The download has been deleted. Your current installation is untouched.</source>
        <translation>O download não corresponde ao SHA-256 esperado. Ele pode ter sido corrompido durante a transferência.

Esperado: %1
Obtido:&amp;nbsp;&amp;nbsp;&amp;nbsp; %2

O download foi excluído. Sua instalação atual não foi alterada.</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>Verifying signature…</source>
        <translation>Verificando a assinatura…</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Signature Verification Failed</source>
        <translation>Falha na verificação da assinatura</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;b&gt;Cosign signature verification failed.&lt;/b&gt;&lt;br&gt;&lt;br&gt;The downloaded file (&lt;code&gt;%1&lt;/code&gt;) does not appear to be a legitimate signed build of Notepatra %2. Refusing to install.&lt;br&gt;&lt;br&gt;The download has been deleted. Your current installation is untouched.&lt;br&gt;&lt;br&gt;&lt;small&gt;cosign stderr: %3&lt;/small&gt;</source>
        <translation>&lt;b&gt;Falha na verificação da assinatura Cosign.&lt;/b&gt;&lt;br&gt;&lt;br&gt;O arquivo baixado (&lt;code&gt;%1&lt;/code&gt;) não parece ser uma compilação assinada legítima do Notepatra %2. A instalação foi recusada.&lt;br&gt;&lt;br&gt;O download foi excluído. Sua instalação atual não foi alterada.&lt;br&gt;&lt;br&gt;&lt;small&gt;stderr do cosign: %3&lt;/small&gt;</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>Rename Failed</source>
        <translation>Falha ao renomear</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not finalize the download file. Your current installation is untouched.</source>
        <translation>Não foi possível finalizar o arquivo baixado. Sua instalação atual não foi alterada.</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>&lt;b&gt;Download verified.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1 has been saved to your Downloads folder:&lt;br&gt;&lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;We&apos;ll open the folder. Close Notepatra, then unpack the zip over the folder this copy runs from:&lt;br&gt;&lt;code&gt;%3&lt;/code&gt;&lt;br&gt;&lt;br&gt;Your current installation is untouched until you do.</source>
        <translation>&lt;b&gt;Download verificado.&lt;/b&gt;&lt;br&gt;&lt;br&gt;O Notepatra %1 foi salvo na sua pasta Downloads:&lt;br&gt;&lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;Vamos abrir a pasta. Feche o Notepatra e descompacte o zip sobre a pasta de onde esta cópia é executada:&lt;br&gt;&lt;code&gt;%3&lt;/code&gt;&lt;br&gt;&lt;br&gt;Sua instalação atual não é alterada até você fazer isso.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>&lt;b&gt;Download verified.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1 is ready to install.&lt;br&gt;&lt;br&gt;&lt;b&gt;This running copy of Notepatra will close now&lt;/b&gt; so the installer can replace it — otherwise Windows will refuse with &amp;ldquo;app already running.&amp;rdquo; Make sure you&apos;ve saved any open files before continuing.&lt;br&gt;&lt;br&gt;The installer launches immediately after; Windows will ask for permission — accept it to complete the install.</source>
        <translation>&lt;b&gt;Download verificado.&lt;/b&gt;&lt;br&gt;&lt;br&gt;O Notepatra %1 está pronto para ser instalado.&lt;br&gt;&lt;br&gt;&lt;b&gt;Esta cópia do Notepatra em execução será fechada agora&lt;/b&gt; para que o instalador possa substituí-la — caso contrário, o Windows recusará com &amp;ldquo;aplicativo já em execução.&amp;rdquo; Salve todos os arquivos abertos antes de continuar.&lt;br&gt;&lt;br&gt;O instalador é iniciado logo em seguida; o Windows pedirá permissão — aceite para concluir a instalação.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>&lt;b&gt;Download verified.&lt;/b&gt;&lt;br&gt;&lt;br&gt;The Notepatra %1 disk image will open in Finder. Drag Notepatra.app into your Applications folder to replace the current version.&lt;br&gt;&lt;br&gt;Your current installation is untouched until you drop the new one in.</source>
        <translation>&lt;b&gt;Download verificado.&lt;/b&gt;&lt;br&gt;&lt;br&gt;A imagem de disco do Notepatra %1 será aberta no Finder. Arraste o Notepatra.app para a pasta Aplicativos para substituir a versão atual.&lt;br&gt;&lt;br&gt;Sua instalação atual não é alterada até você colocar a nova lá.</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>&lt;b&gt;Download verified.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1 has been saved to your Downloads folder:&lt;br&gt;&lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;We&apos;ll open the folder so you can move the new AppImage into place (e.g. replace your existing &lt;code&gt;~/.local/bin/notepatra&lt;/code&gt; or wherever you keep it). Don&apos;t forget &lt;code&gt;chmod +x&lt;/code&gt; if your file manager strips the executable bit. Your current installation is untouched.</source>
        <translation>&lt;b&gt;Download verificado.&lt;/b&gt;&lt;br&gt;&lt;br&gt;O Notepatra %1 foi salvo na sua pasta Downloads:&lt;br&gt;&lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;Vamos abrir a pasta para você mover o novo AppImage para o lugar (ex.: substituir o seu &lt;code&gt;~/.local/bin/notepatra&lt;/code&gt; existente ou onde quer que você o mantenha). Não se esqueça do &lt;code&gt;chmod +x&lt;/code&gt; se o gerenciador de arquivos remover o bit de execução. Sua instalação atual não foi alterada.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>&lt;b&gt;Download verified.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1 has been saved to your Downloads folder:&lt;br&gt;&lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;We&apos;ll open the folder so you can extract the tarball and replace the existing &lt;code&gt;notepatra&lt;/code&gt; binary (typically &lt;code&gt;~/.local/bin/notepatra&lt;/code&gt; if you used the install script, or &lt;code&gt;/usr/local/bin/notepatra&lt;/code&gt; for a system-wide install). Example: &lt;code&gt;tar xzf %3 &amp;amp;&amp;amp; mv notepatra ~/.local/bin/&lt;/code&gt;. Your current installation is untouched.</source>
        <extracomment>%1 = version tag, %2 = downloaded file path, %3 = downloaded file name.</extracomment>
        <translation>&lt;b&gt;Download verificado.&lt;/b&gt;&lt;br&gt;&lt;br&gt;O Notepatra %1 foi salvo na sua pasta Downloads:&lt;br&gt;&lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;Vamos abrir a pasta para você extrair o tarball e substituir o binário &lt;code&gt;notepatra&lt;/code&gt; existente (normalmente &lt;code&gt;~/.local/bin/notepatra&lt;/code&gt; se você usou o script de instalação, ou &lt;code&gt;/usr/local/bin/notepatra&lt;/code&gt; em uma instalação para todo o sistema). Exemplo: &lt;code&gt;tar xzf %3 &amp;amp;&amp;amp; mv notepatra ~/.local/bin/&lt;/code&gt;. Sua instalação atual não foi alterada.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>&lt;b&gt;Download verified.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1 has been saved to your Downloads folder:&lt;br&gt;&lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;We&apos;ll open the folder so you can open the downloaded file and replace your current Notepatra installation with its contents. Your current installation is untouched.</source>
        <translation>&lt;b&gt;Download verificado.&lt;/b&gt;&lt;br&gt;&lt;br&gt;O Notepatra %1 foi salvo na sua pasta Downloads:&lt;br&gt;&lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;Vamos abrir a pasta para você abrir o arquivo baixado e substituir a sua instalação atual do Notepatra pelo conteúdo dele. Sua instalação atual não foi alterada.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Ready to Install</source>
        <translation>Pronto para instalar</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Close Notepatra &amp;&amp; Install</source>
        <translation>Fechar o Notepatra &amp;&amp; instalar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Continue</source>
        <translation>Continuar</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Keep file, do it later</source>
        <translation>Manter o arquivo, fazer isso depois</translation>
    </message>
</context>
<context>
    <name>VegaChartRenderer</name>
    <message>
        <location filename="../src/charts/vega_chart_renderer.cpp" line="+235"/>
        <source>WebEngine page failed to load</source>
        <translation>Falha ao carregar a página do WebEngine</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Web view not initialised</source>
        <translation>Visualização web não inicializada</translation>
    </message>
    <message>
        <location line="+217"/>
        <source>Inline Vega-Lite charts aren&apos;t available in the macOS build</source>
        <translation>Gráficos Vega-Lite no chat não estão disponíveis na compilação para macOS</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Inline Vega-Lite charts need the Full build (Linux / Windows)</source>
        <translation>Gráficos Vega-Lite no chat precisam da compilação Full (Linux / Windows)</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Inline Vega-Lite charts aren&apos;t available on macOS (no Apple-Silicon Qt5 WebEngine). Use the View JSON instead button, or a native ```chart block — those render on every platform.</source>
        <translation>Gráficos Vega-Lite no chat não estão disponíveis no macOS (não existe Qt5 WebEngine para Apple Silicon). Use o botão Ver JSON ou um bloco ```chart nativo — esses são renderizados em todas as plataformas.</translation>
    </message>
    <message>
        <source>Inline Vega-Lite charts aren&apos;t available on macOS (no Apple-Silicon Qt5 WebEngine). Use View JSON, or a native ```chart block — those render on every platform.</source>
        <translation type="vanished">Gráficos Vega-Lite no chat não estão disponíveis no macOS (não existe Qt5 WebEngine para Apple Silicon). Use Ver JSON ou um bloco ```chart nativo — esses são renderizados em todas as plataformas.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Available in the Full build (Linux &amp; Windows) — swap your Lite binary for the Full download to render charts.</source>
        <translation>Disponível na compilação Full (Linux &amp; Windows) — troque o seu binário Lite pelo download Full para renderizar gráficos.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Install charts pack</source>
        <translation>Instalar pacote de gráficos</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>View JSON instead</source>
        <translation>Ver JSON</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>JSON shown below</source>
        <translation>JSON mostrado abaixo</translation>
    </message>
</context>
<context>
    <name>VirtualKeyboard</name>
    <message>
        <location filename="../src/vkeyboard.cpp" line="+264"/>
        <source>Keys</source>
        <translation>Teclas</translation>
    </message>
    <message>
        <location line="+63"/>
        <location line="+46"/>
        <source>Quick insert:</source>
        <translation>Inserção rápida:</translation>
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
        <translation>Espaço</translation>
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
        <translation>Teclado virtual</translation>
    </message>
    <message>
        <location line="-1019"/>
        <source>Drag to move · resize from the corner</source>
        <translation>Arraste para mover · redimensione pelo canto</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Transparent</source>
        <translation>Transparente</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Let the editor show through the floating keyboard</source>
        <translation>Deixa o editor aparecer através do teclado flutuante</translation>
    </message>
    <message>
        <location line="+7"/>
        <location line="+1"/>
        <source>Opacity</source>
        <translation>Opacidade</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Layout</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Layout</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Click with the mouse</source>
        <translation>Clicar com o mouse</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Type on your keyboard</source>
        <translation>Digitar no seu teclado</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Each key you press on your own keyboard types the key in the same place on this layout. Shortcuts with Ctrl, Alt or Cmd work as usual.</source>
        <translation>Cada tecla que você pressiona no seu próprio teclado digita a tecla na mesma posição deste layout. Atalhos com Ctrl, Alt ou Cmd funcionam normalmente.</translation>
    </message>
    <message>
        <location line="+15"/>
        <location line="+1"/>
        <source>Close the keyboard</source>
        <translation>Fechar o teclado</translation>
    </message>
    <message>
        <location line="+247"/>
        <source>Float</source>
        <translation>Desacoplar</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Dock at bottom</source>
        <translation>Acoplar embaixo</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Undock into a window you can move</source>
        <translation>Desacoplar em uma janela que você pode mover</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Dock the keyboard at the bottom of the window</source>
        <translation>Acoplar o teclado na parte inferior da janela</translation>
    </message>
    <message>
        <location line="+161"/>
        <source>Key pressed: %1</source>
        <translation>Tecla pressionada: %1</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Click a text field first</source>
        <translation>Clique primeiro em um campo de texto</translation>
    </message>
    <message>
        <location line="+384"/>
        <source>On-Screen Keyboard (%1)</source>
        <extracomment>Tooltip of the keyboard button in the status bar and in dialogs; %1 = its shortcut.</extracomment>
        <translation>Teclado virtual (%1)</translation>
    </message>
</context>
<context>
    <name>WelcomeWidget</name>
    <message>
        <location filename="../src/welcome.cpp" line="+239"/>
        <source>Welcome to Notepatra</source>
        <translation>Boas-vindas ao Notepatra</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>A native C++/Rust code editor with local-first AI (cloud-optional). Built for the AI era — free forever, no telemetry, no mandatory API key*.</source>
        <translation>Um editor de código nativo em C++/Rust com IA local em primeiro lugar (nuvem opcional). Feito para a era da IA — gratuito para sempre, sem telemetria, sem chave de API obrigatória*.</translation>
    </message>
    <message>
        <source>* You can opt into cloud LLMs (OpenAI / OpenRouter / etc.) via Settings → AI; those requests leave your machine if you do.</source>
        <translation type="vanished">* Você pode optar por LLMs na nuvem (OpenAI / OpenRouter / etc.) em Configurações → IA; essas requisições saem da sua máquina se você fizer isso.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>* You can opt into cloud LLMs (OpenAI / OpenRouter / etc.) in the AI panel; those requests leave your machine if you do.</source>
        <translation>* Você pode optar por LLMs na nuvem (OpenAI / OpenRouter / etc.) no painel da IA; essas requisições saem da sua máquina se você fizer isso.</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>  New file</source>
        <translation>  Novo arquivo</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>  Open file…</source>
        <translation>  Abrir arquivo…</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>  Open folder…</source>
        <translation>  Abrir pasta…</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Recent files</source>
        <translation>Arquivos recentes</translation>
    </message>
    <message>
        <location line="+107"/>
        <source>Everything built-in — no plugins to install</source>
        <translation>Tudo integrado — nenhum plugin para instalar</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Project Search (%1)</source>
        <translation>Pesquisa no projeto (%1)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Lightning-fast recursive search across file names AND contents. Any size, any language. Exact line:col coordinates — double-click a match to jump the caret to the exact character.</source>
        <translation>Pesquisa recursiva extremamente rápida em nomes E conteúdos de arquivos. Qualquer tamanho, qualquer linguagem. Coordenadas exatas linha:coluna — clique duas vezes em uma ocorrência para levar o cursor ao caractere exato.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+117"/>
        <source>AI Assistant</source>
        <translation>Assistente de IA</translation>
    </message>
    <message>
        <location line="-116"/>
        <source>Local-first AI — Ollama · llama.cpp (GGUF) · LM Studio · any OpenAI-compatible server. Cloud backends optional: OpenRouter, OpenAI, Azure, Ollama Cloud. Explain · Find Bugs · Refactor · Tests. Zero telemetry.</source>
        <translation>IA local em primeiro lugar — Ollama · llama.cpp (GGUF) · LM Studio · qualquer servidor compatível com OpenAI. Back-ends na nuvem opcionais: OpenRouter, OpenAI, Azure, Ollama Cloud. Explicar · Encontrar bugs · Refatorar · Testes. Zero telemetria.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+115"/>
        <source>Terminal</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Terminal</translation>
    </message>
    <message>
        <location line="-114"/>
        <source>Built-in shell tab. Run git, npm, make, cargo — without leaving the editor.</source>
        <translation>Aba de shell integrada. Execute git, npm, make, cargo — sem sair do editor.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Compare</source>
        <translation>Comparar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Word-level diff with red/green intra-line highlighting. Pick any two tabs or any file on disk.</source>
        <translation>Diff por palavra com realce vermelho/verde dentro da linha. Escolha quaisquer duas abas ou qualquer arquivo no disco.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>JSON Tools</source>
        <translation>Ferramentas JSON</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Format · Minify · Fix + Format · AI Fix. Fixes trailing commas, unquoted keys, single quotes; says where anything else is wrong.</source>
        <translation>Formatar · Minificar · Corrigir + Formatar · Correção com IA. Corrige vírgulas finais, chaves sem aspas, aspas simples; indica onde qualquer outra coisa está errada.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>HTML Tools</source>
        <translation>Ferramentas HTML</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Format with configurable indent, minify, check structure, AI Fix suggestions.</source>
        <translation>Formatar com recuo configurável, minificar, verificar a estrutura, sugestões de Correção com IA.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>SQL Formatter</source>
        <translation>Formatador SQL</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>T-SQL · PL/SQL · MySQL · PostgreSQL · SQLite. UPPERCASE/lowercase keywords, custom indent.</source>
        <translation>T-SQL · PL/SQL · MySQL · PostgreSQL · SQLite. Palavras-chave em MAIÚSCULAS/minúsculas, recuo personalizado.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Bracket Tools</source>
        <translation>Ferramentas de delimitadores</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Checks for mismatched brackets / braces / parens. Auto-fix + AI Fix for anything the parser can&apos;t repair.</source>
        <translation>Verifica colchetes / chaves / parênteses sem par. Correção automática + Correção com IA para o que o analisador não consegue reparar.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>REST Client</source>
        <translation>Cliente REST</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Built-in HTTP request tester. Pretty-prints JSON responses. Import curl commands.</source>
        <translation>Testador de requisições HTTP integrado. Formata respostas JSON. Importa comandos curl.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Noter (%1)</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Noter (%1)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Meeting notes. AI Extract pulls a summary + action items; reminders fire while Notepatra runs (Noter tab not required), all in a central Reminders list. Local-first, no bots.</source>
        <translation>Notas de reunião. O Extract por IA gera um resumo + itens de ação; os lembretes disparam enquanto o Notepatra está em execução (a aba do Noter não é necessária), todos em uma lista central de Reminders. Local em primeiro lugar, sem bots.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Password Generator</source>
        <translation>Gerador de senhas</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Random passwords, word passphrases and SSH key pairs (Ed25519 / ECDSA / RSA) from the OS random source, with a real entropy readout. Fully offline · nothing written to disk unless you save a key · the clipboard clears itself after 30 seconds.</source>
        <translation>Senhas aleatórias, frases secretas de palavras e pares de chaves SSH (Ed25519 / ECDSA / RSA) a partir da fonte aleatória do sistema operacional, com leitura real de entropia. Totalmente offline · nada é gravado no disco a menos que você salve uma chave · a área de transferência se limpa após 30 segundos.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Preview Pane (%1)</source>
        <translation>Painel de pré-visualização (%1)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Live Markdown and HTML preview beside the editor, a read-only Jupyter .ipynb viewer, and SQL notebook cells (split on &quot;-- %%&quot; lines) you run one at a time with %1.</source>
        <extracomment>%1 = a keyboard shortcut; &quot;-- %%&quot; is literal SQL notebook cell syntax, keep it.</extracomment>
        <translation>Pré-visualização ao vivo de Markdown e HTML ao lado do editor, um visualizador somente leitura de Jupyter .ipynb e células de notebook SQL (divididas em linhas &quot;-- %%&quot;) que você executa uma de cada vez com %1.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Data Analyst</source>
        <translation>Analista de dados</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The Data mode of the AI dock: ask about your CSV files and saved database connections in plain words and get answers with charts inline. Add sources with Manage Connections…</source>
        <translation>O modo Dados do painel da IA: pergunte sobre seus arquivos CSV e conexões de banco de dados salvas em palavras simples e receba respostas com gráficos no próprio chat. Adicione fontes com Gerenciar conexões…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Diagram</source>
        <translation>Diagrama</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Write flow charts, ER diagrams and system designs as .npd text with a live canvas beside it. AI Generate, Mermaid import, PNG and PDF export. Tools › Diagram.</source>
        <translation>Escreva fluxogramas, diagramas ER e projetos de sistema como texto .npd com uma tela de desenho ao vivo ao lado. Gerar com IA, importação de Mermaid, exportação em PNG e PDF. Ferramentas › Diagrama.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The notepatra-mcp sidecar lets Claude Desktop and other MCP clients read and edit your open tabs, local only. Every write waits for your Approve in this window. Click for the setup guide.</source>
        <translation>O sidecar notepatra-mcp permite que o Claude Desktop e outros clientes MCP leiam e editem suas abas abertas, apenas localmente. Toda gravação aguarda o seu Aprovar nesta janela. Clique para ver o guia de configuração.</translation>
    </message>
    <message>
        <location line="+47"/>
        <source>Essential keyboard shortcuts</source>
        <translation>Atalhos de teclado essenciais</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>New file</source>
        <translation>Novo arquivo</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open file</source>
        <translation>Abrir arquivo</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save</source>
        <translation>Salvar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save As…</source>
        <translation>Salvar como…</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save All</source>
        <translation>Salvar tudo</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close tab</source>
        <translation>Fechar aba</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find</source>
        <translation>Localizar</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Replace</source>
        <translation>Substituir</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Go to line</source>
        <translation>Ir para a linha</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Duplicate line</source>
        <translation>Duplicar linha</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle comment</source>
        <translation>Alternar comentário</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Jump to matching brace</source>
        <translation>Ir para a chave correspondente</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find next / previous</source>
        <translation>Localizar próximo / anterior</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Fold all</source>
        <translation>Recolher tudo</translation>
    </message>
    <message>
        <location line="+44"/>
        <source>Tip: run &lt;code&gt;ollama pull qwen2.5-coder:3b&lt;/code&gt; for a local AI Assistant. With Ollama, your code stays on your machine. Cloud backends (OpenAI, OpenRouter, Azure, Ollama Cloud) are available too — opt-in.</source>
        <translation>Dica: execute &lt;code&gt;ollama pull qwen2.5-coder:3b&lt;/code&gt; para ter um Assistente de IA local. Com o Ollama, seu código fica na sua máquina. Back-ends na nuvem (OpenAI, OpenRouter, Azure, Ollama Cloud) também estão disponíveis — por opção.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Don&apos;t show this tab on startup</source>
        <translation>Não mostrar esta aba ao iniciar</translation>
    </message>
</context>
<context>
    <name>main</name>
    <message>
        <location filename="../src/main.cpp" line="+592"/>
        <source>Another Notepatra is running but not responding — opened a temporary window; your saved session is untouched.</source>
        <translation>Outro Notepatra está em execução, mas não responde — uma janela temporária foi aberta; sua sessão salva não foi alterada.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Notepatra closed unexpectedly last time.</source>
        <translation>O Notepatra foi fechado inesperadamente da última vez.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Could not open: %1 (not found or not a file)</source>
        <extracomment>%1 is a comma-separated list of the file paths given on the command line</extracomment>
        <translation>Não foi possível abrir: %1 (não encontrado ou não é um arquivo)</translation>
    </message>
</context>
</TS>
