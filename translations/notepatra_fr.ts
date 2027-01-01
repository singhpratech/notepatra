<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="fr" sourcelanguage="en">
<context>
    <name>AIPanel</name>
    <message>
        <location filename="../src/aipanel.cpp" line="+404"/>
        <source>&lt;div style=&apos;float:right;&apos;&gt;&lt;a href=&apos;copy-code://message/%1/block/%2&apos; style=&apos;color:#4EC9B0;font-size:10px;font-weight:600;text-decoration:none;padding:2px 8px;border-radius:8px;background:rgba(78,201,176,0.15);&apos;&gt;⧉ Copy code&lt;/a&gt;&lt;/div&gt;</source>
        <translation>&lt;div style=&apos;float:right;&apos;&gt;&lt;a href=&apos;copy-code://message/%1/block/%2&apos; style=&apos;color:#4EC9B0;font-size:10px;font-weight:600;text-decoration:none;padding:2px 8px;border-radius:8px;background:rgba(78,201,176,0.15);&apos;&gt;⧉ Copier le code&lt;/a&gt;&lt;/div&gt;</translation>
    </message>
    <message>
        <location line="+330"/>
        <source>Expand the AI panel to take the full window. Click again to restore. (F11)</source>
        <translation>Agrandir le panneau IA à toute la fenêtre. Cliquez à nouveau pour restaurer. (F11)</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Close the AI dock (session stays — press Reset to clear chat)</source>
        <translation>Fermer le panneau IA (la session est conservée — cliquez sur Réinitialiser pour effacer la discussion)</translation>
    </message>
    <message>
        <location line="+70"/>
        <source>Local Ollama daemon · 11434</source>
        <translation>Démon Ollama local · 11434</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Hosted Ollama models · gpt-oss:120b · qwen3-coder:480b · deepseek-v3.1:671b</source>
        <translation>Modèles Ollama hébergés · gpt-oss:120b · qwen3-coder:480b · deepseek-v3.1:671b</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Self-hosted GGUF · llama-server on 8080</source>
        <translation>GGUF auto-hébergé · llama-server sur 8080</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>367 models routed across providers · paste OpenRouter key in Settings</source>
        <translation>367 modèles routés entre fournisseurs · collez la clé OpenRouter dans Paramètres</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>OpenAI direct · GPT-4o / GPT-5 / o-series</source>
        <translation>OpenAI en direct · GPT-4o / GPT-5 / série o</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Azure OpenAI · enterprise Azure resource + deployment</source>
        <translation>Azure OpenAI · ressource Azure d&apos;entreprise + déploiement</translation>
    </message>
    <message>
        <location line="+129"/>
        <source>⚠ No %1 API key saved. Click &lt;b&gt;⚙ Settings&lt;/b&gt; next to the model dropdown to add one — both OpenRouter and OpenAI keys can be saved side by side.</source>
        <extracomment>%1 = AI provider name (OpenRouter, OpenAI, ...)</extracomment>
        <translation>⚠ Aucune clé d&apos;API %1 enregistrée. Cliquez sur &lt;b&gt;⚙ Paramètres&lt;/b&gt; à côté de la liste des modèles pour en ajouter une — les clés OpenRouter et OpenAI peuvent être enregistrées côte à côte.</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>✓ %1 connected · key %2 · click &lt;b&gt;⚙&lt;/b&gt; to change or remove</source>
        <extracomment>%1 = AI provider name, %2 = masked API key</extracomment>
        <translation>✓ %1 connecté · clé %2 · cliquez sur &lt;b&gt;⚙&lt;/b&gt; pour la modifier ou la supprimer</translation>
    </message>
    <message>
        <location line="+48"/>
        <source>type to search (e.g. claude · xai · gpt · gemini)</source>
        <translation>tapez pour rechercher (ex. claude · xai · gpt · gemini)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Refresh model list from the selected backend</source>
        <translation>Actualiser la liste des modèles depuis le moteur sélectionné</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>⚙ Settings</source>
        <translation>⚙ Paramètres</translation>
    </message>
    <message>
        <source>AI Settings — manage OpenRouter / OpenAI keys</source>
        <translation type="vanished">Paramètres IA — gérer les clés OpenRouter / OpenAI</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Reset</source>
        <translation>Réinitialiser</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Reset the AI Assistant session</source>
        <translation>Réinitialiser la session de l&apos;Assistant IA</translation>
    </message>
    <message>
        <location line="+57"/>
        <source>Chat</source>
        <comment>AI mode</comment>
        <translation>Discussion</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>General chat assistant — explain code, brainstorm, ask anything. Default mode. No agentic file edits, no DB tools.</source>
        <translation>Assistant de discussion généraliste — expliquer du code, chercher des idées, poser n&apos;importe quelle question. Mode par défaut. Pas de modification de fichiers par agent, pas d&apos;outils de base de données.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Coding</source>
        <comment>AI mode</comment>
        <translation>Code</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Coding Agent — full agentic mode: read/write files, search workspace, apply diffs, run shell commands. Returns code, applies changes.</source>
        <translation>Agent de code — mode agent complet&#xa0;: lire/écrire des fichiers, rechercher dans l&apos;espace de travail, appliquer des diffs, exécuter des commandes shell. Renvoie du code, applique les modifications.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Data</source>
        <comment>AI mode</comment>
        <translation>Données</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Data Analyst — query CSVs and saved DB connections, generate charts inline. Best with capable models (banner appears if a smaller model is loaded).</source>
        <translation>Analyste de données — interroger des CSV et les connexions de base de données enregistrées, générer des graphiques dans la discussion. Idéal avec des modèles performants (un bandeau s&apos;affiche si un modèle plus petit est chargé).</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Think</source>
        <comment>checkbox: show the model&apos;s reasoning</comment>
        <translation>Réflexion</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+91"/>
        <source>Show the model&apos;s reasoning blocks (Qwen3, DeepSeek-R1). Off = faster, cleaner answers. On = see how the model thinks.</source>
        <translation>Afficher les blocs de raisonnement du modèle (Qwen3, DeepSeek-R1). Désactivé = réponses plus rapides et plus nettes. Activé = voir comment le modèle réfléchit.</translation>
    </message>
    <message>
        <location line="-82"/>
        <location line="+12"/>
        <source>Auto-attach open file</source>
        <translation>Joindre auto. le fichier ouvert</translation>
    </message>
    <message>
        <location line="-1"/>
        <source>Auto-attaching open file</source>
        <translation>Fichier ouvert joint automatiquement</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>ON — the AI can see your currently-open file (path, language, and content) and any other open editor tabs. Click to revoke.</source>
        <translation>ACTIVÉ — l&apos;IA peut voir le fichier actuellement ouvert (chemin, langage et contenu) ainsi que les autres onglets d&apos;éditeur ouverts. Cliquez pour révoquer.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>OFF — your open file is not attached to your messages, and the AI is not told which file is open. With a workspace folder open and a model that supports tools, it can still read files in that folder with its read tools when it needs to. Click to attach the open file automatically.</source>
        <translation>DÉSACTIVÉ — votre fichier ouvert n&apos;est pas joint à vos messages et l&apos;IA ne sait pas quel fichier est ouvert. Si un dossier d&apos;espace de travail est ouvert et que le modèle prend en charge les outils, elle peut toujours lire les fichiers de ce dossier avec ses outils de lecture si nécessaire. Cliquez pour joindre automatiquement le fichier ouvert.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Open file is now attached to AI messages</source>
        <translation>Le fichier ouvert est désormais joint aux messages de l&apos;IA</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open file is no longer attached to AI messages</source>
        <translation>Le fichier ouvert n&apos;est plus joint aux messages de l&apos;IA</translation>
    </message>
    <message>
        <location line="+41"/>
        <location line="+8337"/>
        <source>Coding Mode · e.g. Refactor this function / Add types / Translate to TypeScript</source>
        <translation>Mode Code · ex. Refactoriser cette fonction / Ajouter des types / Traduire en TypeScript</translation>
    </message>
    <message>
        <location line="-8336"/>
        <location line="+8337"/>
        <source>Data Mode · e.g. summarize this CSV / show top 10 customers / chart revenue by month</source>
        <translation>Mode Données · ex. résumer ce CSV / afficher les 10 meilleurs clients / graphique du chiffre d&apos;affaires par mois</translation>
    </message>
    <message>
        <location line="-8336"/>
        <location line="+8337"/>
        <source>Type a message and press Enter to send…</source>
        <translation>Tapez un message et appuyez sur Entrée pour l&apos;envoyer…</translation>
    </message>
    <message>
        <source>Disabled while Coding Mode is on — Coding Mode forces code-only output, so reasoning blocks would interfere with the [Apply] button paste. Switch to Chat or Data to use thinking mode.</source>
        <translation type="vanished">Désactivé tant que le mode Code est actif — le mode Code impose une sortie composée uniquement de code, les blocs de raisonnement gêneraient donc le collage du bouton [Apply]. Passez en mode Discussion ou Données pour utiliser la réflexion.</translation>
    </message>
    <message>
        <location line="-8054"/>
        <source>Manage Connections…</source>
        <translation>Gérer les connexions…</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Add, edit, and test database connections for the query_sql tool. SQLite ships built-in; install Qt SQL plugins for Postgres/MySQL/SQL Server.</source>
        <translation>Ajouter, modifier et tester les connexions de base de données pour l&apos;outil query_sql. SQLite est intégré&#x202f;; installez les plugins Qt SQL pour Postgres/MySQL/SQL Server.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Browse Schemas…</source>
        <translation>Parcourir les schémas…</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Lazy-load tables/columns from any saved DB connection. Right-click a table to pin its schema for the next AI question.</source>
        <translation>Charger à la demande les tables/colonnes de n&apos;importe quelle connexion enregistrée. Clic droit sur une table pour épingler son schéma pour la prochaine question à l&apos;IA.</translation>
    </message>
    <message>
        <location line="+160"/>
        <location line="+128"/>
        <source>▸ Quick actions</source>
        <translation>▸ Actions rapides</translation>
    </message>
    <message>
        <location line="-119"/>
        <source>Show/hide the 8 one-click prompt buttons (Explain · Find Bugs · Refactor · …) and the Insert / Replace / Copy apply row.</source>
        <translation>Afficher/masquer les 8 boutons d&apos;invite en un clic (Expliquer · Trouver les bogues · Refactoriser · …) et la ligne d&apos;application Insérer / Remplacer / Copier.</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Explain</source>
        <translation>Expliquer</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find Bugs</source>
        <translation>Trouver les bogues</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Refactor</source>
        <translation>Refactoriser</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Write Tests</source>
        <translation>Écrire des tests</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Add Comments</source>
        <translation>Ajouter des commentaires</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Generate Docs</source>
        <translation>Générer la doc</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Optimize</source>
        <translation>Optimiser</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Translate</source>
        <comment>quick action: translate code to another language</comment>
        <translation>Traduire</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Fix JSON</source>
        <translation>Corriger le JSON</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Fix HTML</source>
        <translation>Corriger le HTML</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Fix SQL</source>
        <translation>Corriger le SQL</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Strict minimal-change fix for the selection (or current file). Won&apos;t add fields, won&apos;t reformat, won&apos;t restructure.</source>
        <translation>Correction stricte et minimale de la sélection (ou du fichier actuel). N&apos;ajoute pas de champs, ne reformate pas, ne restructure pas.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Tip: For larger or repeated fixes, open Tools → JSON Tools (or HTML / SQL) — dedicated panel with side-by-side diff, regex-first repair, AI fallback.</source>
        <translation>Astuce&#xa0;: pour des corrections plus importantes ou répétées, ouvrez Outils → Outils JSON (ou HTML / SQL) — panneau dédié avec diff côte à côte, réparation d&apos;abord par regex, repli sur l&apos;IA.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Insert at Cursor</source>
        <translation>Insérer au curseur</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Replace Selection</source>
        <translation>Remplacer la sélection</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy</source>
        <translation>Copier</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>▾ Quick actions</source>
        <translation>▾ Actions rapides</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>Context:</source>
        <translation>Contexte&#xa0;:</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+1526"/>
        <source>none sent</source>
        <translation>aucun envoi</translation>
    </message>
    <message>
        <location line="-1501"/>
        <source>Attach image, PDF, DOCX, PPTX, code, or any text file as context</source>
        <translation>Joindre une image, un PDF, un DOCX, un PPTX, du code ou tout fichier texte comme contexte</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Attach file</source>
        <translation>Joindre un fichier</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Speech to text</source>
        <translation>Dictée vocale</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Ask anything about your code, or paste a snippet…</source>
        <translation>Posez une question sur votre code ou collez un extrait…</translation>
    </message>
    <message>
        <location line="+138"/>
        <source>Send</source>
        <translation>Envoyer</translation>
    </message>
    <message>
        <location line="+15"/>
        <location line="+8476"/>
        <source>Stop</source>
        <translation>Arrêter</translation>
    </message>
    <message>
        <location line="-8410"/>
        <source>Ask</source>
        <comment>AI segment: read-only</comment>
        <translation>Demander</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Ask — read-only. The AI can read workspace files on demand but never writes to disk. Picks how the CURRENT conversation behaves; the Chat / Coding / Data buttons above pick the AI INTENT.</source>
        <translation>Demander — lecture seule. L&apos;IA peut lire les fichiers de l&apos;espace de travail à la demande mais n&apos;écrit jamais sur le disque. Détermine le comportement de la conversation EN COURS&#x202f;; les boutons Discussion / Code / Données ci-dessus déterminent l&apos;INTENTION de l&apos;IA.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Compose</source>
        <comment>AI segment: review edits</comment>
        <translation>Proposer</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Compose — tools enabled but write_file / apply_diff are forced to dry_run. Proposed edits land in the Edit Plan list (inline below the chat) for you to review + Apply.</source>
        <translation>Proposer — outils activés, mais write_file / apply_diff sont forcés en dry_run. Les modifications proposées arrivent dans la liste du plan de modifications (sous la discussion) pour que vous les examiniez et les appliquiez.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Agent</source>
        <comment>AI segment: autonomous</comment>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Agent</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Agent — the model runs tools in a loop. Reads run on their own; each write shows an Approve card before it touches disk.</source>
        <translation>Agent — le modèle exécute les outils en boucle. Les lectures s&apos;exécutent seules&#x202f;; chaque écriture affiche une carte d&apos;approbation avant de toucher le disque.</translation>
    </message>
    <message>
        <location line="+204"/>
        <location line="+2850"/>
        <source>AI request failed.</source>
        <translation>La requête IA a échoué.</translation>
    </message>
    <message>
        <location line="-2816"/>
        <source>● Loaded: %1</source>
        <extracomment>%1 = model name currently loaded in llama-server</extracomment>
        <translation>● Chargé&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>— llama-server installed but not running · pick a GGUF below —</source>
        <translation>— llama-server installé mais pas démarré · choisissez un GGUF ci-dessous —</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>— llama.cpp not installed · pick one to download a GGUF —</source>
        <translation>— llama.cpp non installé · choisissez-en un pour télécharger un GGUF —</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Tiny code model — fast on CPU. ~1 GB. Great default.</source>
        <translation>Petit modèle de code — rapide sur CPU. ~1 Go. Excellent choix par défaut.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Best small-model coding choice. ~4.7 GB.</source>
        <translation>Meilleur choix de petit modèle pour le code. ~4,7 Go.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Excellent code model — needs 16 GB+ RAM. ~8.4 GB.</source>
        <translation>Excellent modèle de code — nécessite 16 Go de RAM ou plus. ~8,4 Go.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>General-purpose chat model from Alibaba.</source>
        <translation>Modèle de discussion généraliste d&apos;Alibaba.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Small, fast Meta model. ~2 GB. Good for short chats.</source>
        <translation>Petit modèle Meta rapide. ~2 Go. Bien pour de courtes discussions.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Capable mid-size Meta model. ~4.9 GB.</source>
        <translation>Modèle Meta de taille moyenne performant. ~4,9 Go.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Microsoft&apos;s smart compact model. ~9 GB.</source>
        <translation>Modèle compact et intelligent de Microsoft. ~9 Go.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Google&apos;s smallest Gemma — great on weak hardware. ~1.6 GB.</source>
        <translation>Le plus petit Gemma de Google — idéal sur du matériel modeste. ~1,6 Go.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Google&apos;s mid-size Gemma. ~5.8 GB.</source>
        <translation>Gemma de taille moyenne de Google. ~5,8 Go.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Mistral&apos;s classic 7B chat model. ~4.4 GB.</source>
        <translation>Le modèle de discussion 7B classique de Mistral. ~4,4 Go.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>MoE coding model — only 2.4B active params. ~10 GB.</source>
        <translation>Modèle de code MoE — seulement 2,4 milliards de paramètres actifs. ~10 Go.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Compact code completion model. ~2 GB.</source>
        <translation>Modèle compact de complétion de code. ~2 Go.</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>%1 · %2 · %3 GB / RAM
%4

GGUF URL: %5</source>
        <extracomment>%1 = model, %2 = parameter count, %3 = RAM range, %4 = description, %5 = download URL</extracomment>
        <translation>%1 · %2 · %3 Go / RAM
%4

URL du GGUF&#xa0;: %5</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>llama.cpp · loaded %1 · plus %2 catalog options below</source>
        <translation>llama.cpp · %1 chargé · plus %2 options du catalogue ci-dessous</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>llama-server is installed but not running. Pick a GGUF below and run `llama-server -m &lt;file&gt;`, then click ↻.</source>
        <translation>llama-server est installé mais pas démarré. Choisissez un GGUF ci-dessous et exécutez `llama-server -m &lt;file&gt;`, puis cliquez sur ↻.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>llama.cpp not installed. Install it (brew install llama.cpp · or build from github.com/ggml-org/llama.cpp), pick a GGUF below, and run `llama-server -m &lt;file&gt;`.</source>
        <translation>llama.cpp n&apos;est pas installé. Installez-le (brew install llama.cpp · ou compilez-le depuis github.com/ggml-org/llama.cpp), choisissez un GGUF ci-dessous et exécutez `llama-server -m &lt;file&gt;`.</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>(loading OpenRouter catalog…)</source>
        <extracomment>AI panel model box while the OpenRouter model list loads.</extracomment>
        <translation>(chargement du catalogue OpenRouter…)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>(loading OpenAI catalog…)</source>
        <translation>(chargement du catalogue OpenAI…)</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>(no models installed)</source>
        <extracomment>AI panel model box: Ollama runs but has no models.</extracomment>
        <translation>(aucun modèle installé)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Ollama running but no models. Pull a small one: ollama pull qwen2.5-coder:3b</source>
        <translation>Ollama est démarré mais n&apos;a aucun modèle. Téléchargez-en un petit&#xa0;: ollama pull qwen2.5-coder:3b</translation>
    </message>
    <message numerus="yes">
        <location line="+29"/>
        <source>Ollama: %n model(s) detected · using %1</source>
        <extracomment>%n = number of models, %1 = selected model</extracomment>
        <translation>
            <numerusform>Ollama&#xa0;: %n modèle détecté · utilisé&#xa0;: %1</numerusform>
            <numerusform>Ollama&#xa0;: %n modèles détectés · utilisé&#xa0;: %1</numerusform>
        </translation>
    </message>
    <message>
        <location line="+72"/>
        <source>Showing cached %1 catalog (%2 models, %3 h old). Click ↻ to refresh from %4 API.</source>
        <extracomment>%1 = provider, %2 = model count, %3 = age in hours, %4 = API host</extracomment>
        <translation>Catalogue %1 en cache affiché (%2 modèles, il y a %3 h). Cliquez sur ↻ pour actualiser depuis l&apos;API %4.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>OpenRouter API unreachable — paste API key + click ↻, or type a custom model id (e.g. anthropic/claude-3.5-sonnet)</source>
        <translation>API OpenRouter injoignable — collez la clé d&apos;API et cliquez sur ↻, ou saisissez un identifiant de modèle personnalisé (ex. anthropic/claude-3.5-sonnet)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>OpenAI API unreachable — paste API key + click ↻, or type a custom model id (e.g. gpt-4o)</source>
        <translation>API OpenAI injoignable — collez la clé d&apos;API et cliquez sur ↻, ou saisissez un identifiant de modèle personnalisé (ex. gpt-4o)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>llama.cpp not running — pick a model below and run `llama-server -m &lt;file&gt;`</source>
        <translation>llama.cpp n&apos;est pas démarré — choisissez un modèle ci-dessous et exécutez `llama-server -m &lt;file&gt;`</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>(Ollama offline)</source>
        <extracomment>AI panel model box: the Ollama server does not answer.</extracomment>
        <translation>(Ollama hors ligne)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Run `ollama serve` (or start the Ollama app); then click ↻ to refresh</source>
        <translation>Exécutez `ollama serve` (ou lancez l&apos;application Ollama), puis cliquez sur ↻ pour actualiser</translation>
    </message>
    <message>
        <location line="+159"/>
        <source>AI client not ready</source>
        <translation>Client IA pas prêt</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Detecting Ollama models...</source>
        <translation>Détection des modèles Ollama...</translation>
    </message>
    <message>
        <location line="+122"/>
        <source>could not open file</source>
        <translation>impossible d&apos;ouvrir le fichier</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>image format not recognised by Qt</source>
        <translation>format d&apos;image non reconnu par Qt</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>file is %1 KB — truncated to 100 KB</source>
        <translation>le fichier fait %1 Ko — tronqué à 100 Ko</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>pdftotext not installed (apt install poppler-utils)</source>
        <translation>pdftotext n&apos;est pas installé (apt install poppler-utils)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>PDF text extraction returned empty (scanned PDF?)</source>
        <translation>L&apos;extraction du texte du PDF n&apos;a rien renvoyé (PDF numérisé&#x202f;?)</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>unzip not installed (apt install unzip)</source>
        <translation>unzip n&apos;est pas installé (apt install unzip)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>could not extract %1 from %2</source>
        <translation>impossible d&apos;extraire %1 de %2</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>unsupported file kind: %1</source>
        <translation>type de fichier non pris en charge&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Attachment removed</source>
        <translation>Pièce jointe retirée</translation>
    </message>
    <message>
        <location line="+80"/>
        <source>Speech-to-text is still transcribing the last recording</source>
        <translation>La dictée vocale transcrit encore le dernier enregistrement</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Stopping microphone capture…</source>
        <translation>Arrêt de la capture du microphone…</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>STT unavailable: arecord not installed on this system</source>
        <translation>Dictée vocale indisponible&#xa0;: arecord n&apos;est pas installé sur ce système</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+57"/>
        <source>STT unavailable: install local whisper CLI first</source>
        <translation>Dictée vocale indisponible&#xa0;: installez d&apos;abord la CLI whisper locale</translation>
    </message>
    <message>
        <location line="-51"/>
        <source>STT unavailable: no writable temp directory</source>
        <translation>Dictée vocale indisponible&#xa0;: aucun répertoire temporaire accessible en écriture</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>STT unavailable: could not start microphone recorder</source>
        <translation>Dictée vocale indisponible&#xa0;: impossible de démarrer l&apos;enregistreur du microphone</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Recording… click Stop to transcribe with local whisper</source>
        <translation>Enregistrement… cliquez sur Arrêter pour transcrire avec whisper en local</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>STT recording failed or was too short</source>
        <translation>L&apos;enregistrement vocal a échoué ou était trop court</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Transcribing speech locally…</source>
        <translation>Transcription locale de la parole…</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>STT unavailable: could not start whisper CLI</source>
        <translation>Dictée vocale indisponible&#xa0;: impossible de démarrer la CLI whisper</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>STT transcription failed — whisper CLI did not return a transcript</source>
        <translation>La transcription a échoué — la CLI whisper n&apos;a pas renvoyé de transcription</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>STT transcription returned empty text</source>
        <translation>La transcription n&apos;a renvoyé aucun texte</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>✓ Speech transcribed into the AI prompt box</source>
        <translation>✓ Parole transcrite dans la zone d&apos;invite de l&apos;IA</translation>
    </message>
    <message>
        <location line="+96"/>
        <source>AI reads files on demand  ▸</source>
        <translation>L&apos;IA lit les fichiers à la demande  ▸</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>In Coding mode the AI reads your workspace files as it needs them (read_file / search tools). Click to see what, if anything, is prepended to this message.</source>
        <translation>En mode Code, l&apos;IA lit les fichiers de votre espace de travail au besoin (outils read_file / recherche). Cliquez pour voir ce qui est éventuellement ajouté en tête de ce message.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>workspace only  ▸</source>
        <translation>espace de travail seul  ▸</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Only the workspace location is shared; no file contents are prepended to this message.</source>
        <translation>Seul l&apos;emplacement de l&apos;espace de travail est partagé&#x202f;; aucun contenu de fichier n&apos;est ajouté en tête de ce message.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>No workspace is open, so no codebase context is attached to this message.</source>
        <translation>Aucun espace de travail n&apos;est ouvert, aucun contexte de code n&apos;est donc joint à ce message.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>this file</source>
        <translation>ce fichier</translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>%n tab(s)</source>
        <translation>
            <numerusform>%n onglet</numerusform>
            <numerusform>%n onglets</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n file(s)</source>
        <translation>
            <numerusform>%n fichier</numerusform>
            <numerusform>%n fichiers</numerusform>
        </translation>
    </message>
    <message>
        <location line="+7"/>
        <source>workspace</source>
        <translation>espace de travail</translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>%n redacted</source>
        <translation>
            <numerusform>%n masqué</numerusform>
            <numerusform>%n masqués</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Click to see exactly what&apos;s sent to the model (and exclude parts).</source>
        <translation>Cliquez pour voir exactement ce qui est envoyé au modèle (et exclure des parties).</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Context sent to the model</source>
        <translation>Contexte envoyé au modèle</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Current file</source>
        <translation>Fichier actuel</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Other open tabs</source>
        <translation>Autres onglets ouverts</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Workspace file tree</source>
        <translation>Arborescence de l&apos;espace de travail</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Include:</source>
        <translation>Inclure&#xa0;:</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>No fixed context block is prepended to this message. In Coding mode the AI reads your workspace files on demand via the read_file / search tools (the Include toggles below apply when a block IS prepended, e.g. for Explain / Refactor actions).</source>
        <translation>Aucun bloc de contexte fixe n&apos;est ajouté en tête de ce message. En mode Code, l&apos;IA lit les fichiers de votre espace de travail à la demande via les outils read_file / recherche (les options Inclure ci-dessous s&apos;appliquent quand un bloc EST ajouté, ex. pour les actions Expliquer / Refactoriser).</translation>
    </message>
    <message>
        <source>Nothing is prepended — the privacy gate is off, or this message doesn&apos;t trigger workspace context.</source>
        <translation type="vanished">Rien n&apos;est ajouté en tête — le filtre de confidentialité est désactivé, ou ce message ne déclenche pas le contexte de l&apos;espace de travail.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>~%1 KB · ~%2 tokens%3 prepended to your message.</source>
        <translation>~%1 Ko · ~%2 jetons%3 ajoutés en tête de votre message.</translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source> · %n credential(s) redacted</source>
        <translation>
            <numerusform> · %n identifiant masqué</numerusform>
            <numerusform> · %n identifiants masqués</numerusform>
        </translation>
    </message>
    <message>
        <location line="+5"/>
        <source>(no context attached)</source>
        <translation>(aucun contexte joint)</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Close</source>
        <translation>Fermer</translation>
    </message>
    <message>
        <location line="+277"/>
        <source>AI panel not ready — try again in a moment</source>
        <translation>Panneau IA pas prêt — réessayez dans un instant</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>No Ollama model selected</source>
        <translation>Aucun modèle Ollama sélectionné</translation>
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
        <translation>Aucun modèle Ollama sélectionné.

1. Installez Ollama&#xa0;: https://ollama.com
2. Démarrez-le&#xa0;: ollama serve
3. Téléchargez un modèle. Sur les portables sans GPU / 16 Go de RAM, les petits
   modèles sont rapides et n&apos;utilisent pas le swap. Choisissez-en un&#xa0;:

     ollama pull qwen2.5-coder:3b   (~2 Go, idéal pour le code)
     ollama pull qwen2.5:3b         (~2 Go, généraliste)
     ollama pull gemma2:2b          (~1,6 Go, le plus petit)
     ollama pull gemma3:4b          (~3 Go, plus récent)
     ollama pull llama3.2:3b        (~2 Go, Meta)

4. Cliquez sur le bouton d&apos;actualisation ci-dessus</translation>
    </message>
    <message>
        <location line="+36"/>
        <source>Coding Mode needs an open folder so I can read/edit your files. Open one via File → Open Folder as Workspace... (or drag a folder onto the window), then ask again. If you just want to chat about code in general (no file ops), switch to Chat mode.</source>
        <translation>Le mode Code nécessite un dossier ouvert pour que je puisse lire/modifier vos fichiers. Ouvrez-en un via Fichier → Ouvrir un dossier comme espace de travail... (ou faites glisser un dossier sur la fenêtre), puis reposez votre question. Si vous voulez simplement discuter de code en général (sans opérations sur les fichiers), passez en mode Discussion.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Data Mode needs something to analyse. Open or attach a CSV / TSV file (paperclip button next to the input), or click Manage Connections… in the Data row above to add a database connection, then ask again.</source>
        <translation>Le mode Données a besoin de quelque chose à analyser. Ouvrez ou joignez un fichier CSV / TSV (bouton trombone à côté de la zone de saisie), ou cliquez sur Gérer les connexions… dans la ligne Données ci-dessus pour ajouter une connexion de base de données, puis reposez votre question.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Select the code you want this action to work on, then try again. The AI can&apos;t see the rest of your file unless you switch to Coding mode and turn on Auto-attach open file.</source>
        <translation>Sélectionnez le code sur lequel cette action doit porter, puis réessayez. L&apos;IA ne voit pas le reste de votre fichier, sauf si vous passez en mode Code et activez Joindre auto. le fichier ouvert.</translation>
    </message>
    <message>
        <location line="+267"/>
        <source>Explain this code:</source>
        <extracomment>AI chat: the user&apos;s bubble for the Explain quick action; the code follows.</extracomment>
        <translation>Expliquer ce code&#xa0;:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Find bugs in:</source>
        <extracomment>AI chat: the user&apos;s bubble for the Find Bugs quick action; the code follows.</extracomment>
        <translation>Trouver les bogues dans&#xa0;:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Refactor:</source>
        <extracomment>AI chat: the user&apos;s bubble for the Refactor quick action; the code follows.</extracomment>
        <translation>Refactoriser&#xa0;:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Write unit tests for:</source>
        <extracomment>AI chat: the user&apos;s bubble for the Write Tests quick action; the code follows.</extracomment>
        <translation>Écrire des tests unitaires pour&#xa0;:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Add comments to:</source>
        <extracomment>AI chat: the user&apos;s bubble for the Add Comments quick action; the code follows.</extracomment>
        <translation>Ajouter des commentaires à&#xa0;:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Generate docs for:</source>
        <extracomment>AI chat: the user&apos;s bubble for the Generate Docs quick action; the code follows.</extracomment>
        <translation>Générer la doc pour&#xa0;:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Optimize:</source>
        <extracomment>AI chat: the user&apos;s bubble for the Optimize quick action; the code follows.</extracomment>
        <translation>Optimiser&#xa0;:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Translate Python ↔ JavaScript:</source>
        <extracomment>AI chat: the user&apos;s bubble for the Translate quick action; the code follows.</extracomment>
        <translation>Traduire Python ↔ JavaScript&#xa0;:</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Fix %1 (minimal change):</source>
        <extracomment>AI chat: the user&apos;s bubble for Fix JSON / HTML / SQL; %1 = JSON, HTML or SQL; the code follows.</extracomment>
        <translation>Corriger le %1 (modification minimale)&#xa0;:</translation>
    </message>
    <message>
        <location line="+71"/>
        <source>✗ attachment error: %1</source>
        <translation>✗ erreur de pièce jointe&#xa0;: %1</translation>
    </message>
    <message numerus="yes">
        <location line="+49"/>
        <source>⚠ Redacted %n credential(s) from outgoing prompt — rotate any real secrets</source>
        <translation>
            <numerusform>⚠ %n identifiant masqué dans l&apos;invite envoyée — changez tout secret réel</numerusform>
            <numerusform>⚠ %n identifiants masqués dans l&apos;invite envoyée — changez tout secret réel</numerusform>
        </translation>
    </message>
    <message>
        <location line="+356"/>
        <source>AI Assistant session reset (active mode only)</source>
        <translation>Session de l&apos;Assistant IA réinitialisée (mode actif uniquement)</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Stop recording and transcribe the captured speech locally</source>
        <translation>Arrêter l&apos;enregistrement et transcrire localement la parole capturée</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Record speech and transcribe it locally with whisper CLI</source>
        <translation>Enregistrer la parole et la transcrire localement avec la CLI whisper</translation>
    </message>
    <message>
        <location line="+79"/>
        <location line="+83"/>
        <source>⧉ copy</source>
        <translation>⧉ copier</translation>
    </message>
    <message>
        <location line="-80"/>
        <source>Copy this message to the clipboard</source>
        <translation>Copier ce message dans le presse-papiers</translation>
    </message>
    <message>
        <location line="+61"/>
        <location line="+1251"/>
        <source>⏱ %1 tok · %2 tok/s · %3 s</source>
        <translation>⏱ %1 jet. · %2 jet./s · %3 s</translation>
    </message>
    <message>
        <location line="-1246"/>
        <location line="+1251"/>
        <source>⏱ %1 tok · %2 s</source>
        <translation>⏱ %1 jet. · %2 s</translation>
    </message>
    <message>
        <location line="-1247"/>
        <source>⏱ %1 s</source>
        <translation>⏱ %1&#xa0;s</translation>
    </message>
    <message>
        <location line="+137"/>
        <source>⚠ Chart spec error: %1</source>
        <translation>⚠ Erreur de spécification du graphique&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>ERROR</source>
        <translation>ERREUR</translation>
    </message>
    <message>
        <location line="+57"/>
        <source>✓ Response copied to clipboard</source>
        <translation>✓ Réponse copiée dans le presse-papiers</translation>
    </message>
    <message>
        <location line="-1362"/>
        <location line="+1583"/>
        <location line="+3253"/>
        <source>%1 %2 (%3 KB) — will be included as context. Click chip to remove.</source>
        <extracomment>%1 = file-type badge such as [pdf], %2 = file name, %3 = size in KB</extracomment>
        <translation>%1 %2 (%3 Ko) — sera inclus comme contexte. Cliquez sur la puce pour le retirer.</translation>
    </message>
    <message>
        <location line="-7565"/>
        <source>(detecting…)</source>
        <extracomment>AI panel model box while the model list is being fetched.</extracomment>
        <translation>(détection…)</translation>
    </message>
    <message>
        <location line="+53"/>
        <source>AI Settings: the context limit and the OpenRouter and OpenAI keys</source>
        <translation>Paramètres IA&#xa0;: la limite de contexte et les clés OpenRouter et OpenAI</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>AI Settings: the context limit</source>
        <translation>Paramètres IA&#xa0;: la limite de contexte</translation>
    </message>
    <message>
        <location line="+2483"/>
        <source>Not sent: you stopped it while it waited for the server; your question is back in the input.</source>
        <translation>Non envoyée&#xa0;: vous l&apos;avez arrêtée pendant qu&apos;elle attendait le serveur&#x202f;; votre question est de nouveau dans la zone de saisie.</translation>
    </message>
    <message>
        <location line="+44"/>
        <location line="+83"/>
        <location line="+139"/>
        <source>Asking the server about this model…</source>
        <translation>Interrogation du serveur sur ce modèle…</translation>
    </message>
    <message>
        <location line="-115"/>
        <source>%1 was not attached again: %2 is attached now.</source>
        <translation>%1 n&apos;a pas été joint à nouveau&#xa0;: c&apos;est %2 qui est joint maintenant.</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>Not sent: the mode changed while your question waited; it is back in the input.</source>
        <translation>Non envoyée&#xa0;: le mode a changé pendant que votre question attendait&#x202f;; elle est de nouveau dans la zone de saisie.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Not sent: another model was picked while your question waited; it is back in the input.</source>
        <translation>Non envoyée&#xa0;: un autre modèle a été choisi pendant que votre question attendait&#x202f;; elle est de nouveau dans la zone de saisie.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Not sent: the backend changed while your question waited; it is back in the input.</source>
        <translation>Non envoyée&#xa0;: le moteur a changé pendant que votre question attendait&#x202f;; elle est de nouveau dans la zone de saisie.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+5811"/>
        <source>Not sent: the segment changed while your question waited; it is back in the input.</source>
        <translation>Non envoyée&#xa0;: le segment a changé pendant que votre question attendait&#x202f;; elle est de nouveau dans la zone de saisie.</translation>
    </message>
    <message>
        <location line="-5631"/>
        <source>The model changed while your question waited; nothing was sent. Your question is back in the input.</source>
        <translation>Le modèle a changé pendant que votre question attendait&#x202f;; rien n&apos;a été envoyé. Votre question est de nouveau dans la zone de saisie.</translation>
    </message>
    <message>
        <location line="+761"/>
        <source>AI Assistant session reset (active mode only).</source>
        <translation>Session de l&apos;Assistant IA réinitialisée (mode actif uniquement).</translation>
    </message>
    <message>
        <location line="+629"/>
        <source>✓ Attached (drop): %1 (%2)</source>
        <extracomment>%2 = attachment kind keyword (image, pdf, docx, pptx, xlsx, text)</extracomment>
        <translation>✓ Joint (déposé)&#xa0;: %1 (%2)</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>No databases attached. Click &lt;b&gt;Manage Connections…&lt;/b&gt; to add one — the model only sees data sources listed here.</source>
        <translation>Aucune base de données jointe. Cliquez sur &lt;b&gt;Gérer les connexions…&lt;/b&gt; pour en ajouter une — le modèle ne voit que les sources de données listées ici.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>&lt;b&gt;%1&lt;/b&gt; (%2 tables)</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>&lt;b&gt;%1&lt;/b&gt; (%2 tables)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&lt;b&gt;%1&lt;/b&gt; (in use elsewhere in Notepatra just now)</source>
        <translation>&lt;b&gt;%1&lt;/b&gt; (en cours d&apos;utilisation ailleurs dans Notepatra)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&lt;b&gt;%1&lt;/b&gt; &lt;span style=&apos;color:#c0392b&apos;&gt;(can&apos;t connect)&lt;/span&gt;</source>
        <translation>&lt;b&gt;%1&lt;/b&gt; &lt;span style=&apos;color:#c0392b&apos;&gt;(connexion impossible)&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✓ Attached: %1 — visible to the model via &lt;code&gt;query_sql&lt;/code&gt;.</source>
        <translation>✓ Jointe&#xa0;: %1 — visible par le modèle via &lt;code&gt;query_sql&lt;/code&gt;.</translation>
    </message>
    <message>
        <location line="+69"/>
        <source>free</source>
        <comment>model price</comment>
        <translation>gratuit</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>$%1/$%2 per M</source>
        <extracomment>Price per million tokens: %1 = input, %2 = output</extracomment>
        <translation>%1 $/%2 $ par M</translation>
    </message>
    <message>
        <location line="+46"/>
        <source>── %1  (%2 models) ──</source>
        <translation>── %1  (%2 modèles) ──</translation>
    </message>
    <message>
        <location line="+36"/>
        <source>%1

%2

Context: %3 tokens · Pricing: %4</source>
        <translation>%1

%2

Contexte&#xa0;: %3 jetons · Tarif&#xa0;: %4</translation>
    </message>
    <message>
        <location line="+49"/>
        <source>%1 — %2 models from live API · grouped by provider · type a custom id to override</source>
        <translation>%1 — %2 modèles depuis l&apos;API en direct · groupés par fournisseur · saisissez un identifiant personnalisé pour le remplacer</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Data Analyst Mode</source>
        <translation>Mode Analyste de données</translation>
    </message>
    <message>
        <location line="+9"/>
        <location line="+149"/>
        <source>Hide</source>
        <translation>Masquer</translation>
    </message>
    <message>
        <location line="-146"/>
        <location line="+149"/>
        <source>Don&apos;t show this card again — you can re-enable it from Preferences</source>
        <translation>Ne plus afficher cette carte — vous pouvez la réactiver dans les Préférences</translation>
    </message>
    <message>
        <location line="-122"/>
        <source>&lt;img src=&apos;:/icons/database.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;i&gt;no connections&lt;/i&gt;</source>
        <translation>&lt;img src=&apos;:/icons/database.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;i&gt;aucune connexion&lt;/i&gt;</translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>&lt;img src=&apos;:/icons/database.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;b&gt;%n conn(s)&lt;/b&gt;</source>
        <translation>
            <numerusform>&lt;img src=&apos;:/icons/database.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;b&gt;%n connexion&lt;/b&gt;</numerusform>
            <numerusform>&lt;img src=&apos;:/icons/database.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;b&gt;%n connexions&lt;/b&gt;</numerusform>
        </translation>
    </message>
    <message>
        <location line="+16"/>
        <location line="+5"/>
        <location line="+130"/>
        <location line="+5"/>
        <source>(no model)</source>
        <translation>(aucun modèle)</translation>
    </message>
    <message>
        <location line="-128"/>
        <source>Manage…</source>
        <translation>Gérer…</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>&lt;i&gt;Model too small for multi-table SQL. Try &lt;code&gt;ollama pull qwen2.5-coder:14b&lt;/code&gt; or a cloud model (Claude Sonnet · GPT-5 · Gemini 2.5 Pro · DeepSeek-V3).&lt;/i&gt;</source>
        <translation>&lt;i&gt;Modèle trop petit pour du SQL multi-tables. Essayez &lt;code&gt;ollama pull qwen2.5-coder:14b&lt;/code&gt; ou un modèle cloud (Claude Sonnet · GPT-5 · Gemini 2.5 Pro · DeepSeek-V3).&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>&lt;i&gt;Tips: drop a CSV in editor · ask about saved DBs · charts render inline&lt;/i&gt;</source>
        <translation>&lt;i&gt;Astuces&#xa0;: déposez un CSV dans l&apos;éditeur · posez des questions sur les bases enregistrées · les graphiques s&apos;affichent dans la discussion&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+49"/>
        <source>Coding Mode</source>
        <translation>Mode Code</translation>
    </message>
    <message>
        <location line="+40"/>
        <source>&lt;img src=&apos;:/icons/bot.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  Model:  &lt;b&gt;%1&lt;/b&gt;  &lt;img src=&apos;:/icons/check.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;</source>
        <translation>&lt;img src=&apos;:/icons/bot.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  Modèle&#xa0;:  &lt;b&gt;%1&lt;/b&gt;  &lt;img src=&apos;:/icons/check.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;img src=&apos;:/icons/bot.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  Model:  &lt;b&gt;%1&lt;/b&gt;  &lt;img src=&apos;:/icons/alert-triangle.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;</source>
        <translation>&lt;img src=&apos;:/icons/bot.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  Modèle&#xa0;:  &lt;b&gt;%1&lt;/b&gt;  &lt;img src=&apos;:/icons/alert-triangle.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;</translation>
    </message>
    <message>
        <location line="+79"/>
        <source>&lt;img src=&apos;:/icons/git-branch.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;i&gt;(couldn&apos;t read git)&lt;/i&gt;</source>
        <translation>&lt;img src=&apos;:/icons/git-branch.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;i&gt;(lecture de git impossible)&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>%1 modified</source>
        <translation>%1 modifié(s)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 ahead</source>
        <translation>%1 en avance</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 behind</source>
        <translation>%1 en retard</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>clean</source>
        <comment>git status: no changes</comment>
        <translation>propre</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;img src=&apos;:/icons/git-branch.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;i&gt;no workspace&lt;/i&gt;</source>
        <translation>&lt;img src=&apos;:/icons/git-branch.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;i&gt;aucun espace de travail&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&lt;img src=&apos;:/icons/git-branch.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;i&gt;not a repo&lt;/i&gt;</source>
        <translation>&lt;img src=&apos;:/icons/git-branch.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;i&gt;pas un dépôt&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Initialize repo</source>
        <translation>Initialiser le dépôt</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Initialize git repository?</source>
        <translation>Initialiser un dépôt git&#x202f;?</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Run &lt;code&gt;git init&lt;/code&gt; in:&lt;br&gt;&lt;b&gt;%1&lt;/b&gt;&lt;br&gt;&lt;br&gt;This creates a &lt;code&gt;.git/&lt;/code&gt; folder so the AI can use git tools (log, diff, blame, status) on this workspace.</source>
        <translation>Exécuter &lt;code&gt;git init&lt;/code&gt; dans&#xa0;:&lt;br&gt;&lt;b&gt;%1&lt;/b&gt;&lt;br&gt;&lt;br&gt;Cela crée un dossier &lt;code&gt;.git/&lt;/code&gt; pour que l&apos;IA puisse utiliser les outils git (log, diff, blame, status) dans cet espace de travail.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>git not installed (apt install git)</source>
        <translation>git n&apos;est pas installé (apt install git)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✓ Initialized git repo in %1</source>
        <translation>✓ Dépôt git initialisé dans %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>git init failed: %1</source>
        <translation>Échec de git init&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>unknown error</source>
        <translation>erreur inconnue</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>&lt;i&gt;For agentic git / file edits, use a tool-capable model: Claude Sonnet · GPT-4o / GPT-5 · Gemini 2.5 Pro · qwen2.5-coder.&lt;/i&gt;</source>
        <translation>&lt;i&gt;Pour les modifications git / de fichiers par agent, utilisez un modèle compatible avec les outils&#xa0;: Claude Sonnet · GPT-4o / GPT-5 · Gemini 2.5 Pro · qwen2.5-coder.&lt;/i&gt;</translation>
    </message>
    <message>
        <source>&lt;i&gt;Tips: &lt;b&gt;Ctrl+I&lt;/b&gt; in editor · &lt;b&gt;@path/to/file.py&lt;/b&gt; · &lt;b&gt;Composer&lt;/b&gt; tab for multi-file edits&lt;/i&gt;</source>
        <translation type="vanished">&lt;i&gt;Astuces&#xa0;: &lt;b&gt;Ctrl+I&lt;/b&gt; dans l&apos;éditeur · &lt;b&gt;@path/to/file.py&lt;/b&gt; · onglet &lt;b&gt;Composer&lt;/b&gt; pour les modifications sur plusieurs fichiers&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>Assistant reply copied</source>
        <translation>Réponse de l&apos;assistant copiée</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Code block copied</source>
        <translation>Bloc de code copié</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Could not copy that code block</source>
        <translation>Impossible de copier ce bloc de code</translation>
    </message>
    <message>
        <location line="+61"/>
        <source>⏱ generating…</source>
        <translation>⏱ génération…</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>⏱ generating… %1 s</source>
        <translation>⏱ génération… %1 s</translation>
    </message>
    <message>
        <location line="+111"/>
        <source>Connection lost mid-response</source>
        <translation>Connexion perdue pendant la réponse</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The model stopped unexpectedly</source>
        <translation>Le modèle s&apos;est arrêté de manière inattendue</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Hit the model&apos;s output/context limit</source>
        <translation>Limite de sortie/contexte du modèle atteinte</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Blocked by the provider&apos;s content filter</source>
        <translation>Bloqué par le filtre de contenu du fournisseur</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Response cut off</source>
        <translation>Réponse interrompue</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Older tool results in this turn were replaced by a short note.</source>
        <translation>Les résultats d&apos;outils plus anciens de ce tour ont été remplacés par une courte note.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Earlier steps of this turn were reduced to one line each.</source>
        <translation>Les étapes précédentes de ce tour ont été réduites à une ligne chacune.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Large tool results were cut.</source>
        <translation>Les résultats d&apos;outils volumineux ont été tronqués.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Some results of the last step did not fit and were left out.</source>
        <translation>Certains résultats de la dernière étape ne tenaient pas et ont été omis.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Long arguments of the last step&apos;s tool calls were left out.</source>
        <translation>Les arguments longs des appels d&apos;outils de la dernière étape ont été omis.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Earlier messages of this chat were left out.</source>
        <translation>Les messages précédents de cette discussion ont été omis.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Context shortened to fit the model&apos;s context window.</source>
        <translation>Contexte raccourci pour tenir dans la fenêtre de contexte du modèle.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The turn grew too long to keep using tools, so the assistant was asked to answer with what it has.</source>
        <translation>Le tour est devenu trop long pour continuer à utiliser des outils&#x202f;; l&apos;assistant a donc été invité à répondre avec ce dont il dispose.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The assistant may need to read something again.</source>
        <translation>L&apos;assistant devra peut-être relire certains éléments.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Context truncated: a request filled the model&apos;s context window, so Ollama dropped its start and the model did not see all of it.</source>
        <translation>Contexte tronqué&#xa0;: une requête a rempli la fenêtre de contexte du modèle&#x202f;; Ollama en a donc supprimé le début et le modèle ne l&apos;a pas vue en entier.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Start a new chat, or raise the Context limit in AI Settings if your machine has the memory.</source>
        <translation>Démarrez une nouvelle discussion, ou augmentez la limite de contexte dans Paramètres IA si votre machine a assez de mémoire.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Start a new chat, or use a model with a larger context window.</source>
        <translation>Démarrez une nouvelle discussion, ou utilisez un modèle doté d&apos;une fenêtre de contexte plus grande.</translation>
    </message>
    <message>
        <location line="+55"/>
        <source>Response cut off — %1</source>
        <translation>Réponse interrompue — %1</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+40"/>
        <source>Retry</source>
        <translation>Réessayer</translation>
    </message>
    <message>
        <location line="-6"/>
        <source>Your question is back in the input.</source>
        <extracomment>Under a request that was not sent because it does not fit the model&apos;s window; the question the user typed is back in the input box.</extracomment>
        <translation>Votre question est de nouveau dans la zone de saisie.</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>A question is waiting to be sent; Retry works once it is sent, or after Stop.</source>
        <translation>Une question attend d&apos;être envoyée&#x202f;; Réessayer fonctionne une fois qu&apos;elle est envoyée, ou après Arrêter.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Retry sends the same request to %1 on the server it went to; the backend or server has changed since. Send the question again instead.</source>
        <translation>Réessayer renvoie la même requête à %1&#xa0;sur le serveur qui l&apos;a reçue&#x202f;; le moteur ou le serveur a changé depuis. Envoyez plutôt la question à nouveau.</translation>
    </message>
    <message>
        <location line="+115"/>
        <source>Ask Notepatra</source>
        <translation>Demander à Notepatra</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>General assistant — it can&apos;t read your files or write to disk. Switch to Coding mode to work on the workspace.</source>
        <translation>Assistant généraliste — il ne peut ni lire vos fichiers ni écrire sur le disque. Passez en mode Code pour travailler sur l&apos;espace de travail.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Try:</source>
        <translation>Essayez&#xa0;:</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Explain this error message and how to fix it</source>
        <translation>Explique ce message d&apos;erreur et comment le corriger</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Write a regular expression that matches an email address</source>
        <translation>Écris une expression régulière qui reconnaît une adresse e-mail</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Summarize the text I&apos;m about to paste</source>
        <translation>Résume le texte que je vais coller</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Click to put this prompt in the input</source>
        <translation>Cliquez pour placer cette invite dans la zone de saisie</translation>
    </message>
    <message>
        <location line="+105"/>
        <source>(tool budget used up)</source>
        <translation>(budget d&apos;outils épuisé)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>not run</source>
        <translation>non exécuté</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>(budget exhausted)</source>
        <translation>(budget épuisé)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>skipped</source>
        <translation>ignoré</translation>
    </message>
    <message>
        <location line="+22"/>
        <location line="+11"/>
        <source>(repeated call)</source>
        <translation>(appel répété)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>✗ already returned this output</source>
        <translation>✗ cette sortie a déjà été renvoyée</translation>
    </message>
    <message>
        <location line="+40"/>
        <source>(malformed args)</source>
        <translation>(arguments mal formés)</translation>
    </message>
    <message>
        <location line="+60"/>
        <source>✗ denied (read-only mode)</source>
        <translation>✗ refusé (mode lecture seule)</translation>
    </message>
    <message>
        <location line="+465"/>
        <source>&lt;b&gt;%1&lt;/b&gt; &amp;nbsp; &lt;span style=&apos;color:%2;&apos;&gt;%3&lt;/span&gt; &amp;nbsp; &lt;span style=&apos;color:%4;&apos;&gt;modifies data&lt;/span&gt;</source>
        <extracomment>%1 = tool name, %3 = connection or CSV file; %2/%4 are colours</extracomment>
        <translation>&lt;b&gt;%1&lt;/b&gt; &amp;nbsp; &lt;span style=&apos;color:%2;&apos;&gt;%3&lt;/span&gt; &amp;nbsp; &lt;span style=&apos;color:%4;&apos;&gt;modifie des données&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+155"/>
        <source>&lt;span style=&apos;color:%1;&apos;&gt;✗ Query failed.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:%1;&apos;&gt;✗ La requête a échoué.&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;span style=&apos;color:%1;&apos;&gt;✗ Write failed.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:%1;&apos;&gt;✗ L&apos;écriture a échoué.&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&lt;span style=&apos;color:%1;&apos;&gt;✓ Approved — query executed.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:%1;&apos;&gt;✓ Approuvé — requête exécutée.&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;span style=&apos;color:%1;&apos;&gt;✓ Approved — written to disk.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:%1;&apos;&gt;✓ Approuvé — écrit sur le disque.&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+35"/>
        <source>&lt;span style=&apos;color:%1;&apos;&gt;✗ Rejected — not run.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:%1;&apos;&gt;✗ Rejeté — non exécuté.&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+81"/>
        <location line="+3086"/>
        <source>Cancelled.</source>
        <translation>Annulé.</translation>
    </message>
    <message>
        <location line="-2967"/>
        <source>Waiting for %1…</source>
        <translation>En attente&#xa0;: %1…</translation>
    </message>
    <message>
        <location line="+63"/>
        <source>A query waited for %1, and did not run.</source>
        <translation>Une requête a attendu %1, et n&apos;a pas été exécutée.</translation>
    </message>
    <message>
        <location line="+191"/>
        <source>Stopping… waiting for the database to report what happened.</source>
        <translation>Arrêt en cours… la base de données doit encore indiquer ce qui s&apos;est passé.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Stop requested, but this database cannot cancel a statement that is already running. The outcome will be shown here when it ends.</source>
        <translation>Arrêt demandé, mais cette base de données ne peut pas annuler une instruction déjà en cours d&apos;exécution. Le résultat s&apos;affichera ici une fois l&apos;exécution terminée.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Waiting for %1; it starts when that ends. Stop cancels it.</source>
        <translation>La modification attend %1&#x202f;; elle démarre quand c&apos;est terminé. Arrêter l&apos;annule.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Still applying after you moved on. The outcome will be shown here when it ends.</source>
        <translation>Application toujours en cours alors que vous avez continué. Le résultat s&apos;affichera ici une fois l&apos;exécution terminée.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Applying…</source>
        <translation>Application en cours…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Waiting for the change approved before it; it still runs after you moved on, and the outcome will be shown here.</source>
        <translation>En attente de la modification approuvée avant celle-ci&#x202f;; celle-ci s&apos;exécutera quand même, bien que vous ayez continué, et le résultat s&apos;affichera ici.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Waiting for the change approved before it…</source>
        <translation>En attente de la modification approuvée avant celle-ci…</translation>
    </message>
    <message>
        <location line="+194"/>
        <source>not run: stopped before it started, nothing was changed</source>
        <translation>non exécuté&#xa0;: arrêté avant de démarrer, rien n&apos;a été modifié</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>not run: its connection was changed after you approved it; nothing was changed</source>
        <translation>non exécuté&#xa0;: sa connexion a été modifiée après votre approbation&#x202f;; rien n&apos;a été modifié</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>not run: no connection had this name when you approved it; nothing was changed</source>
        <translation>non exécuté&#xa0;: aucune connexion ne portait ce nom lors de votre approbation&#x202f;; rien n&apos;a été modifié</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>still running when Notepatra closed; its outcome is not known</source>
        <translation>toujours en cours à la fermeture de Notepatra&#x202f;; son résultat est inconnu</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>interrupted; the database rolled it back (it reports: %1)</source>
        <translation>interrompu&#x202f;; la base de données a annulé ses modifications (elle signale&#xa0;: %1)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>failed; the database reports: %1</source>
        <translation>échec&#x202f;; la base de données signale&#xa0;: %1</translation>
    </message>
    <message numerus="yes">
        <location line="+21"/>
        <source>applied, %n row(s) changed</source>
        <translation>
            <numerusform>appliqué, %n ligne modifiée</numerusform>
            <numerusform>appliqué, %n lignes modifiées</numerusform>
        </translation>
    </message>
    <message>
        <location line="+4"/>
        <source>applied</source>
        <translation>appliqué</translation>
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
        <translation>Une instruction approuvée n&apos;a pas été exécutée&#xa0;: Notepatra se fermait avant son démarrage (%1). Rien n&apos;a été modifié.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>An approved statement was still running when Notepatra closed (%1); its outcome is not known.</source>
        <translation>Une instruction approuvée était toujours en cours à la fermeture de Notepatra (%1)&#x202f;; son résultat est inconnu.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>An approved statement from an earlier step was not run: Stop came before it started (%1). Nothing was changed.</source>
        <translation>Une instruction approuvée lors d&apos;une étape précédente n&apos;a pas été exécutée&#xa0;: l&apos;arrêt est intervenu avant son démarrage (%1). Rien n&apos;a été modifié.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>An approved statement from an earlier step finished after you moved on: %1 : %2.</source>
        <translation>Une instruction approuvée lors d&apos;une étape précédente s&apos;est terminée après que vous avez continué&#xa0;: %1&#xa0;: %2.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>An approved change of a conversation in another mode has ended; its outcome is shown there.</source>
        <translation>Une modification approuvée d&apos;une conversation dans un autre mode s&apos;est terminée&#x202f;; son résultat est affiché dans cette conversation.</translation>
    </message>
    <message>
        <location line="+204"/>
        <source>AI client unavailable — tool-call results dropped.</source>
        <translation>Client IA indisponible — résultats des appels d&apos;outils abandonnés.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>The turn ended: the backend or model changed while it ran.</source>
        <translation>Le tour s&apos;est terminé&#xa0;: le moteur ou le modèle a changé pendant son exécution.</translation>
    </message>
    <message>
        <location line="+46"/>
        <source>Attach file as context</source>
        <translation>Joindre un fichier comme contexte</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>All files (*);;Images (*.png *.jpg *.jpeg *.webp *.gif *.bmp);;Documents (*.pdf *.docx *.pptx *.xlsx *.odt);;Text (*.txt *.md *.json *.yaml *.toml *.csv *.xml *.html *.css);;Code (*.py *.js *.ts *.cpp *.h *.c *.rs *.go *.java *.sql *.sh)</source>
        <extracomment>File-dialog filters: translate the names only, keep every (*.ext) pattern and ;; unchanged</extracomment>
        <translation>Tous les fichiers (*);;Images (*.png *.jpg *.jpeg *.webp *.gif *.bmp);;Documents (*.pdf *.docx *.pptx *.xlsx *.odt);;Texte (*.txt *.md *.json *.yaml *.toml *.csv *.xml *.html *.css);;Code (*.py *.js *.ts *.cpp *.h *.c *.rs *.go *.java *.sql *.sh)</translation>
    </message>
    <message>
        <location line="+48"/>
        <source>✓ Attached: %1 (%2)</source>
        <extracomment>%2 = attachment kind keyword (image, pdf, docx, pptx, xlsx, text)</extracomment>
        <translation>✓ Joint&#xa0;: %1 (%2)</translation>
    </message>
    <message>
        <location line="+61"/>
        <source>  AI  ·  CODING  ·  AGENT</source>
        <translation>  IA  ·  CODE  ·  AGENT</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Agent mode — the AI writes files directly to disk.</source>
        <translation>Mode Agent — l&apos;IA écrit les fichiers directement sur le disque.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>  AI  ·  CODING  ·  COMPOSE</source>
        <translation>  IA  ·  CODE  ·  PROPOSER</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Compose mode — edits are proposed for your review before any write.</source>
        <translation>Mode Proposer — les modifications vous sont proposées pour examen avant toute écriture.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>  AI  ·  CODING  ·  ASK</source>
        <translation>  IA  ·  CODE  ·  DEMANDER</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Ask mode — read-only. Reads files on demand; no file edits.</source>
        <translation>Mode Demander — lecture seule. Lit les fichiers à la demande&#x202f;; aucune modification de fichier.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>  AI  ·  DATA</source>
        <translation>  IA  ·  DONNÉES</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Data analyst — queries your CSV files / database connections.</source>
        <translation>Analyste de données — interroge vos fichiers CSV / connexions de base de données.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Chat — plain conversation; no file tools.</source>
        <translation>Discussion — conversation simple&#x202f;; aucun outil de fichier.</translation>
    </message>
    <message>
        <location line="+362"/>
        <source>OpenRouter  ·  recommended for variety</source>
        <translation>OpenRouter  ·  recommandé pour la variété</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>367+ models — Claude, GPT, Gemini, DeepSeek, Llama, Qwen — one key</source>
        <translation>Plus de 367 modèles — Claude, GPT, Gemini, DeepSeek, Llama, Qwen — une seule clé</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Direct OpenAI access — GPT-4o, GPT-5, o-series reasoning</source>
        <translation>Accès direct à OpenAI — GPT-4o, GPT-5, raisonnement série o</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Ollama Cloud  ·  hosted big models</source>
        <translation>Ollama Cloud  ·  grands modèles hébergés</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>your Ollama Cloud key</source>
        <translation>votre clé Ollama Cloud</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>gpt-oss:120b · qwen3-coder:480b · deepseek-v3.1:671b — subscription based</source>
        <translation>gpt-oss:120b · qwen3-coder:480b · deepseek-v3.1:671b — sur abonnement</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Azure OpenAI  ·  enterprise</source>
        <translation>Azure OpenAI  ·  entreprise</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>your Azure OpenAI key</source>
        <translation>votre clé Azure OpenAI</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Resource + deployment routing · uses api-key header (not Bearer)</source>
        <translation>Routage ressource + déploiement · utilise l&apos;en-tête api-key (pas Bearer)</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Get a key at &lt;a href=&quot;%1&quot; style=&quot;color:#0B5BAF; text-decoration:none;&quot;&gt;&lt;b&gt;%1&lt;/b&gt;&lt;/a&gt;, paste it below, then click &lt;b&gt;Test&lt;/b&gt; or &lt;b&gt;Save&lt;/b&gt;.</source>
        <translation>Obtenez une clé sur &lt;a href=&quot;%1&quot; style=&quot;color:#0B5BAF; text-decoration:none;&quot;&gt;&lt;b&gt;%1&lt;/b&gt;&lt;/a&gt;, collez-la ci-dessous, puis cliquez sur &lt;b&gt;Tester&lt;/b&gt; ou &lt;b&gt;Enregistrer&lt;/b&gt;.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>&lt;i style=&quot;color:#777;&quot;&gt;Already ran &lt;code style=&quot;background:#EFEDE3; padding:1px 4px; border-radius:2px;&quot;&gt;ollama signin&lt;/code&gt;? Pick the &lt;b&gt;Ollama&lt;/b&gt; backend instead — your local daemon proxies &lt;code&gt;:cloud&lt;/code&gt; models automatically. This section is for using Ollama Cloud without the local CLI.&lt;/i&gt;</source>
        <translation>&lt;i style=&quot;color:#777;&quot;&gt;Vous avez déjà exécuté &lt;code style=&quot;background:#EFEDE3; padding:1px 4px; border-radius:2px;&quot;&gt;ollama signin&lt;/code&gt;&#x202f;? Choisissez plutôt le moteur &lt;b&gt;Ollama&lt;/b&gt; — votre démon local relaie automatiquement les modèles &lt;code&gt;:cloud&lt;/code&gt;. Cette section sert à utiliser Ollama Cloud sans la CLI locale.&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Resource name:</source>
        <translation>Nom de la ressource&#xa0;:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>e.g. my-org-gpt</source>
        <translation>ex. my-org-gpt</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Deployment:</source>
        <translation>Déploiement&#xa0;:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>e.g. gpt-4o-prod</source>
        <translation>ex. gpt-4o-prod</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>API version:</source>
        <translation>Version de l&apos;API&#xa0;:</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Paste your %1 key here</source>
        <translation>Collez votre clé %1 ici</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Test</source>
        <comment>verb: test the API key</comment>
        <translation>Tester</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Send a /v1/models probe with this key without saving it</source>
        <translation>Envoyer une requête de test /v1/models avec cette clé sans l&apos;enregistrer</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Save</source>
        <translation>Enregistrer</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Validate, then save locally</source>
        <translation>Valider, puis enregistrer localement</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Forget</source>
        <translation>Oublier</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remove this key from your local config</source>
        <translation>Supprimer cette clé de votre configuration locale</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>&lt;i style=&quot;color:#888;&quot;&gt;No key saved yet.&lt;/i&gt;</source>
        <translation>&lt;i style=&quot;color:#888;&quot;&gt;Aucune clé enregistrée pour l&apos;instant.&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;i style=&quot;color:#666;&quot;&gt;Saved key: &lt;code&gt;%1&lt;/code&gt;&lt;/i&gt;</source>
        <translation>&lt;i style=&quot;color:#666;&quot;&gt;Clé enregistrée&#xa0;: &lt;code&gt;%1&lt;/code&gt;&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+58"/>
        <source>&lt;i&gt;(no key saved)&lt;/i&gt;</source>
        <translation>&lt;i&gt;(aucune clé enregistrée)&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>&lt;i&gt;Validating against the provider…&lt;/i&gt;</source>
        <translation>&lt;i&gt;Validation auprès du fournisseur…&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>✗ Resource name required</source>
        <translation>✗ Nom de la ressource requis</translation>
    </message>
    <message>
        <location line="+47"/>
        <source>✓ Valid &amp;amp; saved · %1 models reachable</source>
        <translation>✓ Valide &amp;amp; enregistrée · %1 modèles accessibles</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✓ Test passed · %1 models reachable · click Save to persist</source>
        <translation>✓ Test réussi · %1 modèles accessibles · cliquez sur Enregistrer pour conserver</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Invalid key (HTTP 401)</source>
        <translation>Clé non valide (HTTP 401)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Forbidden (HTTP 403)</source>
        <translation>Accès interdit (HTTP 403)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Rate limited (HTTP 429)</source>
        <translation>Limite de requêtes atteinte (HTTP 429)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✗ %1 — key not saved</source>
        <translation>✗ %1 — clé non enregistrée</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>AI Settings — Cloud Providers</source>
        <translation>Paramètres IA — Fournisseurs cloud</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>&lt;b&gt;Configure cloud AI providers.&lt;/b&gt;&lt;br&gt;Both keys can be saved at once — Notepatra picks the right one based on which backend you select in the panel. Keys are stored locally only (in &lt;code&gt;~/.config/notepatra/notepatra.conf&lt;/code&gt;) and never synced or transmitted except as the &lt;code&gt;Authorization: Bearer&lt;/code&gt; header on requests to the provider you chose.</source>
        <translation>&lt;b&gt;Configurer les fournisseurs d&apos;IA cloud.&lt;/b&gt;&lt;br&gt;Les deux clés peuvent être enregistrées en même temps — Notepatra choisit la bonne selon le moteur sélectionné dans le panneau. Les clés sont stockées uniquement en local (dans &lt;code&gt;~/.config/notepatra/notepatra.conf&lt;/code&gt;) et ne sont jamais synchronisées ni transmises, sauf dans l&apos;en-tête &lt;code&gt;Authorization: Bearer&lt;/code&gt; des requêtes envoyées au fournisseur choisi.</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>AI Settings</source>
        <translation>Paramètres IA</translation>
    </message>
    <message>
        <location line="+87"/>
        <source>Context limit (tokens):</source>
        <translation>Limite de contexte (jetons)&#xa0;:</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Default (%1)</source>
        <translation>Par défaut (%1)</translation>
    </message>
    <message>
        <location line="+765"/>
        <source>Its output will be sent to the AI service at %1.</source>
        <extracomment>%1 = host name of the AI service, such as openrouter.ai</extracomment>
        <translation>Sa sortie sera envoyée au service IA %1.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Its output will be sent to Ollama&apos;s cloud service, where the model %1 runs.</source>
        <extracomment>%1 = model name</extracomment>
        <translation>Sa sortie sera envoyée au service cloud d&apos;Ollama, où s&apos;exécute le modèle %1.</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>✗ not available in this mode</source>
        <translation>✗ non disponible dans ce mode</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✗ already declined</source>
        <translation>✗ déjà refusé</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>✗ already ran; nothing changed since</source>
        <translation>✗ déjà exécuté&#x202f;; rien n&apos;a changé depuis</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>✗ command limit for this turn</source>
        <translation>✗ limite de commandes pour ce tour</translation>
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
        <translation>dans %1 · délai %2</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Run a command</source>
        <extracomment>Title of the card where the user approves a command the AI agent wants to run</extracomment>
        <translation>Exécuter une commande</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The agent wants to run this command in your project. Check it, edit it if needed, then choose Run or Don&apos;t run.</source>
        <translation>L&apos;agent veut exécuter cette commande dans votre projet. Vérifiez-la, modifiez-la si besoin, puis choisissez Exécuter ou Ne pas exécuter.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Ran without asking: you allowed this exact command again in this conversation.</source>
        <translation>Exécutée sans demander&#xa0;: vous avez de nouveau autorisé cette commande exacte dans cette conversation.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>You edited the command before it ran.</source>
        <translation>Vous avez modifié la commande avant son exécution.</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Runs with %1 in %2. It gets no keyboard input.</source>
        <extracomment>%1 = shell name (bash, zsh, pwsh, cmd...); %2 = full folder path</extracomment>
        <translation>S&apos;exécute avec %1 dans %2. Ne reçoit aucune saisie au clavier.</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Allow this exact command again in this conversation</source>
        <translation>Autoriser de nouveau cette commande exacte dans cette conversation</translation>
    </message>
    <message>
        <location line="+28"/>
        <location line="+236"/>
        <source>[earlier output is not shown here; Open full output has all of it]</source>
        <translation>[la sortie antérieure n&apos;est pas affichée ici&#x202f;; Ouvrir la sortie complète contient tout]</translation>
    </message>
    <message>
        <location line="-222"/>
        <source>Run</source>
        <translation>Exécuter</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Don&apos;t run</source>
        <translation>Ne pas exécuter</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Open full output</source>
        <translation>Ouvrir la sortie complète</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>Look closely before running it: this command %1.</source>
        <extracomment>%1 = what the command may do, such as &quot;deletes files outside the project folder&quot; (several are separated by semicolons)</extracomment>
        <translation>Regardez bien avant de l&apos;exécuter&#xa0;: cette commande %1.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Type a command to run.</source>
        <translation>Saisissez une commande à exécuter.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Stopping… (ending it and everything it started)</source>
        <translation>Arrêt… (de la commande et de tout ce qu&apos;elle a lancé)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Running… Stop ends it and everything it started.</source>
        <translation>En cours… Arrêter met fin à la commande et à tout ce qu&apos;elle a lancé.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>✗ Not run: you chose Don&apos;t run.</source>
        <translation>✗ Non exécutée&#xa0;: vous avez choisi Ne pas exécuter.</translation>
    </message>
    <message>
        <location line="+132"/>
        <source>✗ Could not start %1: %2</source>
        <extracomment>%1 = shell name, %2 = the system&apos;s reason</extracomment>
        <translation>✗ Impossible de démarrer %1&#xa0;: %2</translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>✗ Timed out after %n s; it was stopped with everything it started.</source>
        <translation>
            <numerusform>✗ Délai dépassé après %n s&#x202f;; elle a été arrêtée avec tout ce qu&apos;elle avait lancé.</numerusform>
            <numerusform>✗ Délai dépassé après %n s&#x202f;; elle a été arrêtée avec tout ce qu&apos;elle avait lancé.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Stopped after %1 s: the AI panel was closed.</source>
        <translation>Arrêtée après %1 s&#xa0;: le panneau IA a été fermé.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Stopped after %1 s.</source>
        <translation>Arrêtée après %1 s.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>✗ Ended abnormally after %1 s.</source>
        <translation>✗ Terminée anormalement après %1 s.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>✓ Finished in %1 s (exit code 0).</source>
        <translation>✓ Terminée en %1 s (code de sortie 0).</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>✗ Exit code %1 after %2 s.</source>
        <translation>✗ Code de sortie %1 après %2 s.</translation>
    </message>
    <message>
        <location line="+88"/>
        <source>The saved output could not be opened: %1</source>
        <translation>Impossible d&apos;ouvrir la sortie enregistrée&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Command output</source>
        <translation>Sortie de la commande</translation>
    </message>
    <message>
        <source>Local Ollama models only. Default: %1 tokens (%2 for the first message of a plain Chat, which Ollama answers as a single prompt), or the model&apos;s own smaller trained window; a larger Modelfile num_ctx is used too. Set a value to let the assistant use the model&apos;s window up to this limit. A larger window lets the model see more and uses more memory. A Modelfile num_ctx smaller than the default does not lower it: set a smaller limit here for that. Cloud and other servers use the window they report.</source>
        <translation type="vanished">Modèles Ollama locaux uniquement. Par défaut&#xa0;: %1 jetons (%2 pour le premier message en mode Discussion simple, auquel Ollama répond comme à une invite unique), ou la fenêtre d&apos;entraînement du modèle si elle est plus petite&#x202f;; un num_ctx plus grand dans le Modelfile est aussi utilisé. Définissez une valeur pour laisser l&apos;assistant utiliser la fenêtre du modèle jusqu&apos;à cette limite. Une fenêtre plus grande permet au modèle d&apos;en voir davantage et utilise plus de mémoire. Un num_ctx de Modelfile inférieur à la valeur par défaut ne la réduit pas&#xa0;: pour cela, définissez ici une limite plus petite. Les services cloud et les autres serveurs utilisent la fenêtre qu&apos;ils signalent.</translation>
    </message>
    <message>
        <location line="-1292"/>
        <source>Compose · proposed edits land in the Edit Plan for review</source>
        <translation>Proposer · les modifications proposées arrivent dans le plan de modifications pour examen</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Agent · autonomous loop · edits hit disk on the fly</source>
        <translation>Agent · boucle autonome · les modifications sont écrites sur le disque au fil de l&apos;eau</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>(empty path)</source>
        <translation>(chemin vide)</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>%1 (refused: non-absolute path, %2)</source>
        <translation>%1 (refusé&#xa0;: chemin non absolu, %2)</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>%1 (refused: protected path)</source>
        <translation>%1 (refusé&#xa0;: chemin protégé)</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>%1 (not written: the current file could not be read)</source>
        <translation>%1 (non écrit&#xa0;: le fichier actuel n&apos;a pas pu être lu)</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>%1 (not written: the new text has characters %2 cannot encode; the file was not changed)</source>
        <extracomment>%1 = file path, %2 = encoding name</extracomment>
        <translation>%1 (non écrit&#xa0;: le nouveau texte contient des caractères que %2 ne peut pas encoder&#x202f;; le fichier n&apos;a pas été modifié)</translation>
    </message>
    <message>
        <source>Composer Apply: %1 wrote, %2 failed:</source>
        <translation type="vanished">Application du Composer&#xa0;: %1 écrit(s), %2 en échec&#xa0;:</translation>
    </message>
    <message>
        <location line="+203"/>
        <source>%1 (delete failed)</source>
        <translation>%1 (échec de la suppression)</translation>
    </message>
    <message>
        <location line="+59"/>
        <source>Undo apply: %1 reverted, %2 failed:</source>
        <translation>Annulation de l&apos;application&#xa0;: %1 restauré(s), %2 en échec&#xa0;:</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>Please select a model to start chatting. Pick one from the dropdown above — Ollama runs locally on your machine, or click ⚙ to add an API key for OpenRouter / OpenAI / Azure / Ollama Cloud.</source>
        <translation>Sélectionnez un modèle pour commencer à discuter. Choisissez-en un dans la liste ci-dessus — Ollama s&apos;exécute en local sur votre machine, ou cliquez sur ⚙ pour ajouter une clé d&apos;API OpenRouter / OpenAI / Azure / Ollama Cloud.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Please select a model to start chatting. Pick one from the dropdown above — Ollama runs locally on your machine.</source>
        <translation>Sélectionnez un modèle pour commencer à discuter. Choisissez-en un dans la liste ci-dessus — Ollama s&apos;exécute en local sur votre machine.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Ollama is offline. Open a terminal and run `ollama serve`, then click ↻ Refresh above. Alternatively, switch the backend dropdown to llama.cpp / OpenRouter / OpenAI / Azure to use a different runner.</source>
        <translation>Ollama est hors ligne. Ouvrez un terminal et exécutez `ollama serve`, puis cliquez sur ↻ Actualiser ci-dessus. Vous pouvez aussi choisir llama.cpp / OpenRouter / OpenAI / Azure dans la liste des moteurs pour utiliser un autre exécuteur.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Ollama is running but has no models installed yet. Run `ollama pull qwen2.5-coder:7b` for code work (~5 GB), or `ollama pull llama3.2:3b` for a lightweight chat model (~2 GB). Then click ↻ Refresh above.</source>
        <translation>Ollama est démarré mais aucun modèle n&apos;est encore installé. Exécutez `ollama pull qwen2.5-coder:7b` pour le code (~5 Go), ou `ollama pull llama3.2:3b` pour un modèle de discussion léger (~2 Go). Puis cliquez sur ↻ Actualiser ci-dessus.</translation>
    </message>
    <message>
        <source>This backend needs an API key. Click ⚙ Settings (top of the AI dock) to paste your key for OpenRouter / OpenAI / Azure / Ollama Cloud, save, and pick a model from the dropdown.</source>
        <translation type="vanished">Ce moteur nécessite une clé d&apos;API. Cliquez sur ⚙ Paramètres (en haut du panneau IA) pour coller votre clé OpenRouter / OpenAI / Azure / Ollama Cloud, enregistrez, puis choisissez un modèle dans la liste.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Detecting available models… If this hangs, click ↻ Refresh or switch the backend dropdown.</source>
        <translation>Détection des modèles disponibles… Si cela ne répond plus, cliquez sur ↻ Actualiser ou changez de moteur dans la liste.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Pick a model first — see the dropdown above</source>
        <translation>Choisissez d&apos;abord un modèle — voir la liste ci-dessus</translation>
    </message>
    <message>
        <location line="+65"/>
        <source>⚠ Chart error: %1</source>
        <translation>⚠ Erreur de graphique&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+60"/>
        <source>On Windows: download &lt;code&gt;notepatra-windows-x64-full.zip&lt;/code&gt; (or the &lt;code&gt;notepatra-full-*.msi&lt;/code&gt;) from the Releases page below and run it in place of your current install.</source>
        <translation>Sous Windows&#xa0;: téléchargez &lt;code&gt;notepatra-windows-x64-full.zip&lt;/code&gt; (ou &lt;code&gt;notepatra-full-*.msi&lt;/code&gt;) depuis la page des versions ci-dessous et exécutez-le à la place de votre installation actuelle.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;b&gt;Inline Vega-Lite charts aren&apos;t available on macOS.&lt;/b&gt; Homebrew&apos;s &lt;code&gt;qt@5&lt;/code&gt; no longer ships QtWebEngine and there is no Apple-Silicon Qt5 WebEngine, so the macOS Full build is DuckDB-only. You can still copy this chart&apos;s spec with &lt;b&gt;View JSON instead&lt;/b&gt;, and the model&apos;s fenced &lt;code&gt;```chart&lt;/code&gt; blocks already render inline natively (QtCharts) on macOS.</source>
        <translation>&lt;b&gt;Les graphiques Vega-Lite intégrés ne sont pas disponibles sous macOS.&lt;/b&gt; Le &lt;code&gt;qt@5&lt;/code&gt; de Homebrew ne fournit plus QtWebEngine et il n&apos;existe pas de Qt5 WebEngine pour Apple Silicon&#x202f;; la version Full pour macOS se limite donc à DuckDB. Vous pouvez toujours copier la spécification de ce graphique avec &lt;b&gt;Voir le JSON à la place&lt;/b&gt;, et les blocs &lt;code&gt;```chart&lt;/code&gt; du modèle s&apos;affichent déjà nativement dans la discussion (QtCharts) sous macOS.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>On Linux: download the file named &lt;code&gt;notepatra-linux-x64-full&lt;/code&gt; (or &lt;code&gt;-linux-arm64-full&lt;/code&gt; for ARM), make it executable, and replace your existing &lt;code&gt;notepatra&lt;/code&gt; binary (typically &lt;code&gt;~/.local/bin/notepatra&lt;/code&gt; or &lt;code&gt;/usr/local/bin/notepatra&lt;/code&gt;).</source>
        <translation>Sous Linux&#xa0;: téléchargez le fichier nommé &lt;code&gt;notepatra-linux-x64-full&lt;/code&gt; (ou &lt;code&gt;-linux-arm64-full&lt;/code&gt; pour ARM), rendez-le exécutable et remplacez votre binaire &lt;code&gt;notepatra&lt;/code&gt; existant (en général &lt;code&gt;~/.local/bin/notepatra&lt;/code&gt; ou &lt;code&gt;/usr/local/bin/notepatra&lt;/code&gt;).</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Install Charts Pack</source>
        <translation>Installer le pack Graphiques</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&lt;p&gt;&lt;b&gt;Inline Vega-Lite charts ship in the &quot;full&quot; build flavor (Linux and Windows).&lt;/b&gt;&lt;/p&gt;&lt;p&gt;Notepatra ships two binaries per release:&lt;/p&gt;&lt;ul&gt;&lt;li&gt;&lt;b&gt;Lite&lt;/b&gt; — what you&apos;re running now. The native &lt;code&gt;chart&lt;/code&gt; renderer (QtCharts) works everywhere; inline Vega-Lite (&lt;code&gt;generate_chart&lt;/code&gt;) charts do not.&lt;/li&gt;&lt;li&gt;&lt;b&gt;Full&lt;/b&gt; — bundles the DuckDB engine on every platform, plus QtWebEngine for inline Vega-Lite charts on &lt;b&gt;Linux and Windows&lt;/b&gt; (macOS Full is DuckDB-only).&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;%1&lt;/p&gt;&lt;p&gt;Your settings, chat history, and connections are preserved when you swap binaries — they live in your config folder, not the binary itself.&lt;/p&gt;</source>
        <extracomment>%1 = platform-specific install instruction</extracomment>
        <translation>&lt;p&gt;&lt;b&gt;Les graphiques Vega-Lite intégrés sont fournis dans la variante «&#xa0;full&#xa0;» (Linux et Windows).&lt;/b&gt;&lt;/p&gt;&lt;p&gt;Notepatra publie deux binaires par version&#xa0;:&lt;/p&gt;&lt;ul&gt;&lt;li&gt;&lt;b&gt;Lite&lt;/b&gt; — celui que vous utilisez actuellement. Le moteur de rendu natif &lt;code&gt;chart&lt;/code&gt; (QtCharts) fonctionne partout&#x202f;; les graphiques Vega-Lite intégrés (&lt;code&gt;generate_chart&lt;/code&gt;) non.&lt;/li&gt;&lt;li&gt;&lt;b&gt;Full&lt;/b&gt; — intègre le moteur DuckDB sur toutes les plateformes, plus QtWebEngine pour les graphiques Vega-Lite intégrés sous &lt;b&gt;Linux et Windows&lt;/b&gt; (la version Full pour macOS se limite à DuckDB).&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;%1&lt;/p&gt;&lt;p&gt;Vos paramètres, votre historique de discussion et vos connexions sont conservés lorsque vous changez de binaire — ils se trouvent dans votre dossier de configuration, pas dans le binaire lui-même.&lt;/p&gt;</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Open Releases Page</source>
        <translation>Ouvrir la page des versions</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Cancel</source>
        <translation>Annuler</translation>
    </message>
    <message>
        <location line="-2913"/>
        <source>This query changes data. Review the SQL before it runs.</source>
        <translation>Cette requête modifie des données. Vérifiez le SQL avant son exécution.</translation>
    </message>
    <message>
        <location line="-6045"/>
        <source>Disabled while Coding Mode is on — Coding Mode forces code-only output, so reasoning blocks would interfere with Insert at Cursor / Replace Selection. Switch to Chat or Data to use thinking mode.</source>
        <translation>Désactivé tant que le mode Code est actif — le mode Code impose une sortie composée uniquement de code, les blocs de raisonnement gêneraient donc Insérer au curseur / Remplacer la sélection. Passez en mode Discussion ou Données pour utiliser la réflexion.</translation>
    </message>
    <message>
        <location line="+2240"/>
        <source>Nothing is prepended — Auto-attach open file is off, or this message doesn&apos;t trigger workspace context.</source>
        <translation>Rien n&apos;est ajouté en tête — «&#xa0;Joindre auto. le fichier ouvert&#xa0;» est désactivé, ou ce message ne déclenche pas le contexte de l&apos;espace de travail.</translation>
    </message>
    <message>
        <location line="+2468"/>
        <source>&lt;i&gt;Tips: &lt;b&gt;Ctrl+I&lt;/b&gt; in editor · &lt;b&gt;@path/to/file.py&lt;/b&gt; · &lt;b&gt;Compose&lt;/b&gt; (Coding mode) for multi-file edits&lt;/i&gt;</source>
        <translation>&lt;i&gt;Astuces&#xa0;: &lt;b&gt;Ctrl+I&lt;/b&gt; dans l&apos;éditeur · &lt;b&gt;@path/to/file.py&lt;/b&gt; · &lt;b&gt;Proposer&lt;/b&gt; (mode Code) pour les modifications sur plusieurs fichiers&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+1338"/>
        <source>Agent wants to write this file. Review before it hits disk.</source>
        <translation>L&apos;agent veut écrire ce fichier. Vérifiez-le avant qu&apos;il ne soit écrit sur le disque.</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>✓ Run query</source>
        <translation>✓ Exécuter la requête</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>✓ Approve</source>
        <translation>✓ Approuver</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Approve all writes this turn</source>
        <translation>Approuver toutes les écritures de ce tour</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reject</source>
        <translation>Rejeter</translation>
    </message>
    <message>
        <location line="+2164"/>
        <source>Local Ollama models only. Default: %1 tokens, or the model&apos;s own smaller trained window; a larger Modelfile num_ctx is used too. Set a value to let the assistant use the model&apos;s window up to this limit. A larger window lets the model see more and uses more memory. A Modelfile num_ctx smaller than the default does not lower it: set a smaller limit here for that. Cloud and other servers use the window they report.</source>
        <translation>Modèles Ollama locaux uniquement. Par défaut&#xa0;: %1 jetons, ou la fenêtre d&apos;entraînement du modèle si elle est plus petite&#x202f;; un num_ctx plus grand dans le Modelfile est aussi utilisé. Définissez une valeur pour laisser l&apos;assistant utiliser la fenêtre du modèle jusqu&apos;à cette limite. Une fenêtre plus grande permet au modèle d&apos;en voir davantage et utilise plus de mémoire. Un num_ctx de Modelfile inférieur à la valeur par défaut ne la réduit pas&#xa0;: pour cela, définissez ici une limite plus petite. Les services cloud et les autres serveurs utilisent la fenêtre qu&apos;ils signalent.</translation>
    </message>
    <message>
        <location line="+252"/>
        <source>Compose Apply: %1 wrote, %2 failed:</source>
        <translation>Application de Proposer&#xa0;: %1 écrit(s), %2 en échec&#xa0;:</translation>
    </message>
    <message>
        <location line="+105"/>
        <source>Undo apply — files changed since apply</source>
        <translation>Annuler l&apos;application — des fichiers ont changé depuis</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>These files changed since you applied them. Reverting will discard those changes:%1</source>
        <translation>Ces fichiers ont changé depuis que vous les avez appliqués. Les restaurer fera perdre ces modifications&#xa0;:%1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Revert them anyway, or skip them and revert only the unchanged files?</source>
        <translation>Les restaurer quand même, ou les ignorer et ne restaurer que les fichiers inchangés&#x202f;?</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Revert anyway</source>
        <translation>Restaurer quand même</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Skip changed files</source>
        <translation>Ignorer les fichiers modifiés</translation>
    </message>
</context>
<context>
    <name>AgentCommand</name>
    <message>
        <location filename="../src/agent_command.cpp" line="+450"/>
        <source>asks for administrator (root) rights</source>
        <translation>demande les droits d&apos;administrateur (root)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>deletes files outside the project folder</source>
        <translation>supprime des fichiers hors du dossier du projet</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>deletes everything in the project folder</source>
        <translation>supprime tout le contenu du dossier du projet</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>deletes a path built from a variable, which may expand to something unexpected</source>
        <translation>supprime un chemin construit à partir d&apos;une variable, qui peut se développer en quelque chose d&apos;inattendu</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>runs a script downloaded from the internet</source>
        <translation>exécute un script téléchargé depuis Internet</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>force-pushes or deletes branches on a remote repository</source>
        <translation>fait un push forcé ou supprime des branches sur un dépôt distant</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>throws away uncommitted changes or git history</source>
        <translation>abandonne des modifications non validées ou l&apos;historique git</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>can erase or reformat a disk</source>
        <translation>peut effacer ou reformater un disque</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>shuts down or restarts the computer</source>
        <translation>éteint ou redémarre l&apos;ordinateur</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>changes file permissions broadly or outside the project folder</source>
        <translation>modifie largement les permissions de fichiers ou hors du dossier du projet</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>ends other programs running on this computer</source>
        <translation>arrête d&apos;autres programmes en cours sur cet ordinateur</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>starts processes without limit and can freeze the computer</source>
        <translation>lance des processus sans limite et peut figer l&apos;ordinateur</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>writes files outside the project folder</source>
        <translation>écrit des fichiers hors du dossier du projet</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>reads or uses a credentials file</source>
        <translation>lit ou utilise un fichier d&apos;identifiants</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>publishes to a public registry or release page</source>
        <translation>publie sur un registre public ou une page de versions</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>reaches the network (downloads or uploads)</source>
        <translation>accède au réseau (téléchargements ou envois)</translation>
    </message>
    <message numerus="yes">
        <location line="+1032"/>
        <source>[%n characters of output were not shown here; Open full output has everything]</source>
        <translation>
            <numerusform>[%n caractère de sortie n&apos;est pas affiché ici&#x202f;; Ouvrir la sortie complète contient tout]</numerusform>
            <numerusform>[%n caractères de sortie ne sont pas affichés ici&#x202f;; Ouvrir la sortie complète contient tout]</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>AiLogDialog</name>
    <message>
        <location filename="../src/ai_log_dialog.cpp" line="+53"/>
        <source>AI Interaction Log</source>
        <translation>Journal des interactions IA</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Backend:</source>
        <translation>Moteur&#xa0;:</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+12"/>
        <source>(all)</source>
        <translation>(tous)</translation>
    </message>
    <message>
        <location line="-2"/>
        <source>Mode:</source>
        <translation>Mode&#xa0;:</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Model:</source>
        <translation>Modèle&#xa0;:</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>substring match — empty = all</source>
        <translation>recherche de sous-chaîne — vide = tout</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Refresh</source>
        <translation>Actualiser</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Export JSON…</source>
        <translation>Exporter en JSON…</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Prune now</source>
        <translation>Purger maintenant</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Log AI interactions (7-day rotation)</source>
        <translation>Journaliser les interactions IA (rotation sur 7 jours)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>When ON, every request/response sent to any cloud or local LLM is recorded into ~/.config/notepatra/ai-logs/interactions.db. Rows older than 7 days are auto-pruned. Total DB size capped at 50 MB. Credentials are scrubbed before write.</source>
        <translation>Si activé, chaque requête/réponse envoyée à un LLM cloud ou local est enregistrée dans ~/.config/notepatra/ai-logs/interactions.db. Les lignes de plus de 7 jours sont purgées automatiquement. La taille totale de la base est limitée à 50 Mo. Les identifiants sont effacés avant l&apos;écriture.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>When</source>
        <translation>Date</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Backend</source>
        <translation>Moteur</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Model</source>
        <translation>Modèle</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Mode</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Mode</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Role</source>
        <translation>Rôle</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Preview</source>
        <translation>Aperçu</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Tokens/Time</source>
        <translation>Jetons/Durée</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Select a row to view the full content.</source>
        <translation>Sélectionnez une ligne pour afficher le contenu complet.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Close</source>
        <translation>Fermer</translation>
    </message>
    <message>
        <location line="+53"/>
        <source>%1 tok</source>
        <translation>%1 jet.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>%1 ms</source>
        <translation>%1&#xa0;ms</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>When        : </source>
        <extracomment>Field labels in the detail pane, padded so the colons line up.</extracomment>
        <translation>Date        : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Session     : </source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Session     : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Backend     : </source>
        <translation>Moteur      : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Model       : </source>
        <translation>Modèle      : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Mode        : </source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Mode        : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Role        : </source>
        <translation>Rôle        : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Prompt tok  : </source>
        <translation>Jet. invite : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Eval tok    : </source>
        <translation>Jet. éval.  : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Elapsed ms  : </source>
        <translation>Durée ms    : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Tool        : </source>
        <translation>Outil       : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Tool args   :
</source>
        <translation>Args outil  :
</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Tool result :
</source>
        <translation>Rés. outil  :
</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Content     :
</source>
        <translation>Contenu     :
</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Error       :
</source>
        <translation>Erreur      :
</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Export AI interaction log</source>
        <translation>Exporter le journal des interactions IA</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>JSON files (*.json);;All files (*)</source>
        <translation>Fichiers JSON (*.json);;Tous les fichiers (*)</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Export failed</source>
        <translation>Échec de l&apos;exportation</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not open %1 for writing</source>
        <translation>Impossible d&apos;ouvrir %1 en écriture</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Export complete</source>
        <translation>Exportation terminée</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Wrote %1 events to %2</source>
        <translation>%1 événements écrits dans %2</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Pruned</source>
        <translation>Purgé</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Rows older than 7 days dropped. DB size now %1 KB.</source>
        <translation>Lignes de plus de 7 jours supprimées. Taille de la base&#xa0;: %1 Ko.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Logging disabled</source>
        <translation>Journalisation désactivée</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>AI interaction recording is now OFF. Existing rows are preserved but no new events will be written until you re-enable it with this toggle.</source>
        <translation>L&apos;enregistrement des interactions IA est désormais DÉSACTIVÉ. Les lignes existantes sont conservées, mais aucun nouvel événement ne sera écrit tant que vous ne l&apos;aurez pas réactivé avec cette option.</translation>
    </message>
    <message>
        <source>AI interaction recording is now OFF. Existing rows are preserved but no new events will be written until you re-enable from this toggle or Settings → Privacy.</source>
        <translation type="vanished">L&apos;enregistrement des interactions IA est désormais DÉSACTIVÉ. Les lignes existantes sont conservées, mais aucun nouvel événement ne sera écrit tant que vous ne l&apos;aurez pas réactivé avec cette option ou dans Paramètres → Confidentialité.</translation>
    </message>
</context>
<context>
    <name>ChartModalDialog</name>
    <message>
        <location filename="../src/chart_modal.cpp" line="+32"/>
        <source>Chart Viewer</source>
        <translation>Visionneuse de graphiques</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Could not render chart: %1</source>
        <translation>Impossible d&apos;afficher le graphique&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>unknown error</source>
        <translation>erreur inconnue</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>Copy image</source>
        <translation>Copier l&apos;image</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Export…</source>
        <translation>Exporter…</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>PNG · 1x (screen size)</source>
        <translation>PNG · 1x (taille écran)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>PNG · 2x (high-DPI)</source>
        <translation>PNG · 2x (haute densité)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>PNG · 4x (poster)</source>
        <translation>PNG · 4x (affiche)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>SVG · vector — interactive in browser</source>
        <translation>SVG · vectoriel — interactif dans un navigateur</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>HTML · fully interactive (hover/zoom)</source>
        <translation>HTML · entièrement interactif (survol/zoom)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Spec JSON — paste into vega-editor</source>
        <translation>JSON de spécification — à coller dans vega-editor</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>SVG · Full build only (Linux/Windows)</source>
        <translation>SVG · version Full uniquement (Linux/Windows)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>HTML · Full build only (Linux/Windows)</source>
        <translation>HTML · version Full uniquement (Linux/Windows)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Close</source>
        <translation>Fermer</translation>
    </message>
    <message>
        <location line="+39"/>
        <location line="+59"/>
        <location line="+38"/>
        <location line="+29"/>
        <location line="+23"/>
        <location line="+14"/>
        <source>Save failed</source>
        <translation>Échec de l&apos;enregistrement</translation>
    </message>
    <message>
        <location line="-162"/>
        <location line="+59"/>
        <location line="+38"/>
        <location line="+29"/>
        <location line="+23"/>
        <location line="+14"/>
        <source>Could not write %1</source>
        <translation>Impossible d&apos;écrire %1</translation>
    </message>
    <message>
        <location line="-160"/>
        <location line="+59"/>
        <location line="+90"/>
        <location line="+15"/>
        <source>Saved → %1</source>
        <translation>Enregistré → %1</translation>
    </message>
    <message>
        <location line="-150"/>
        <source>Copy failed — chart not ready.</source>
        <translation>Échec de la copie — graphique pas prêt.</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+13"/>
        <source>Image copied to clipboard</source>
        <translation>Image copiée dans le presse-papiers</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Save chart as PNG</source>
        <translation>Enregistrer le graphique en PNG</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>PNG Image (*.png)</source>
        <translation>Image PNG (*.png)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Rendering %1× PNG…</source>
        <translation>Rendu PNG %1×…</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+38"/>
        <source>Export failed</source>
        <translation>Échec de l&apos;exportation</translation>
    </message>
    <message>
        <location line="-37"/>
        <location line="+38"/>
        <source>Vega-Lite chart did not finish rendering.</source>
        <translation>Le rendu du graphique Vega-Lite ne s&apos;est pas terminé.</translation>
    </message>
    <message>
        <location line="-14"/>
        <location line="+26"/>
        <source>SVG export</source>
        <translation>Exportation SVG</translation>
    </message>
    <message>
        <location line="-25"/>
        <source>SVG export requires the Charts Pack (Vega-Lite renderer).</source>
        <translation>L&apos;exportation SVG nécessite le pack Graphiques (moteur de rendu Vega-Lite).</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Save chart as SVG</source>
        <translation>Enregistrer le graphique en SVG</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>SVG Image (*.svg)</source>
        <translation>Image SVG (*.svg)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Rendering SVG…</source>
        <translation>Rendu SVG…</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Saved → %1 (open in a browser to interact)</source>
        <translation>Enregistré → %1 (ouvrir dans un navigateur pour interagir)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>SVG export requires the Charts Pack.</source>
        <translation>L&apos;exportation SVG nécessite le pack Graphiques.</translation>
    </message>
    <message>
        <location line="+8"/>
        <location line="+20"/>
        <source>HTML export</source>
        <translation>Exportation HTML</translation>
    </message>
    <message>
        <location line="-19"/>
        <location line="+20"/>
        <source>Interactive HTML export requires the Charts Pack.</source>
        <translation>L&apos;exportation HTML interactive nécessite le pack Graphiques.</translation>
    </message>
    <message>
        <location line="-16"/>
        <source>Save chart as interactive HTML</source>
        <translation>Enregistrer le graphique en HTML interactif</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>HTML Document (*.html)</source>
        <translation>Document HTML (*.html)</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Saved → %1 (full hover/zoom in a browser)</source>
        <translation>Enregistré → %1 (survol/zoom complets dans un navigateur)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Save chart spec as JSON</source>
        <translation>Enregistrer la spécification du graphique en JSON</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>JSON spec (*.json)</source>
        <translation>Spécification JSON (*.json)</translation>
    </message>
</context>
<context>
    <name>ChartRender</name>
    <message>
        <location filename="../src/chartrender.cpp" line="+260"/>
        <source>line/scatter spec needs &apos;x&apos; and &apos;y&apos; column names.</source>
        <translation>la spécification line/scatter nécessite les noms de colonnes &apos;x&apos; et &apos;y&apos;.</translation>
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
        <translation>le tableau de données est vide.</translation>
    </message>
    <message>
        <location line="-497"/>
        <source>bar spec needs &apos;x&apos; and &apos;y&apos; column names.</source>
        <translation>la spécification bar nécessite les noms de colonnes &apos;x&apos; et &apos;y&apos;.</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>no usable rows for bar chart.</source>
        <translation>aucune ligne exploitable pour le graphique en barres.</translation>
    </message>
    <message>
        <location line="+108"/>
        <source>pie spec needs &apos;label&apos; + &apos;value&apos; (or &apos;x&apos; + &apos;y&apos;) column names.</source>
        <translation>la spécification pie nécessite les noms de colonnes &apos;label&apos; + &apos;value&apos; (ou &apos;x&apos; + &apos;y&apos;).</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>no usable rows for pie chart.</source>
        <translation>aucune ligne exploitable pour le graphique en secteurs.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>area spec needs &apos;x&apos; and &apos;y&apos; column names.</source>
        <translation>la spécification area nécessite les noms de colonnes &apos;x&apos; et &apos;y&apos;.</translation>
    </message>
    <message>
        <location line="+75"/>
        <source>horizontal-bar spec needs &apos;x&apos; (category) and &apos;y&apos; (value) column names.</source>
        <translation>la spécification horizontal-bar nécessite les noms de colonnes &apos;x&apos; (catégorie) et &apos;y&apos; (valeur).</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>no usable rows for horizontal-bar chart.</source>
        <translation>aucune ligne exploitable pour le graphique en barres horizontales.</translation>
    </message>
    <message>
        <location line="+62"/>
        <source>multi-bar spec needs &apos;x&apos; (category) column name.</source>
        <translation>la spécification multi-bar nécessite le nom de colonne &apos;x&apos; (catégorie).</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>multi-bar spec needs &apos;y&apos; = array of value column names.</source>
        <translation>la spécification multi-bar nécessite &apos;y&apos; = tableau de noms de colonnes de valeurs.</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>value</source>
        <extracomment>Value-axis title when a chart plots several value columns.</extracomment>
        <translation>valeur</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>histogram spec needs &apos;x&apos; (numeric column) name.</source>
        <translation>la spécification histogram nécessite le nom &apos;x&apos; (colonne numérique).</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>no numeric values in column &apos;%1&apos;.</source>
        <translation>aucune valeur numérique dans la colonne &apos;%1&apos;.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>freq(%1)</source>
        <extracomment>Histogram bar-set name; %1 is the column name.</extracomment>
        <translation>fréq(%1)</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Distribution of %1</source>
        <extracomment>Default histogram title; %1 is the column name.</extracomment>
        <translation>Distribution de %1</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>frequency</source>
        <translation>fréquence</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>boxplot spec needs &apos;x&apos; (category) and &apos;y&apos; (numeric) column names.</source>
        <translation>la spécification boxplot nécessite les noms de colonnes &apos;x&apos; (catégorie) et &apos;y&apos; (numérique).</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>no usable rows for boxplot.</source>
        <translation>aucune ligne exploitable pour la boîte à moustaches.</translation>
    </message>
    <message>
        <location line="+169"/>
        <source>&lt;br&gt;%1% of %2 total</source>
        <extracomment>Bar hover; %1 is a percentage, %2 the category total.</extracomment>
        <translation>&lt;br&gt;%1&#xa0;% d&apos;un total de %2</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>&lt;b&gt;%1&lt;/b&gt;&lt;br&gt;min %2 · Q1 %3&lt;br&gt;med %4&lt;br&gt;Q3 %5 · max %6</source>
        <extracomment>Box-plot hover: minimum, first quartile, median, third quartile, maximum.</extracomment>
        <translation>&lt;b&gt;%1&lt;/b&gt;&lt;br&gt;min %2 · Q1 %3&lt;br&gt;méd. %4&lt;br&gt;Q3 %5 · max %6</translation>
    </message>
    <message>
        <location line="+111"/>
        <source>View larger · export PNG/SVG/HTML/Spec</source>
        <translation>Agrandir · exporter en PNG/SVG/HTML/spécification</translation>
    </message>
    <message>
        <location line="+81"/>
        <source>%1 charts need the WebEngine-backed Vega renderer, which isn&apos;t available on macOS. Use a bar / line / scatter ```chart block instead.</source>
        <extracomment>%1 is a chart type keyword such as heatmap (not translated).</extracomment>
        <translation>Les graphiques %1 nécessitent le moteur de rendu Vega basé sur WebEngine, indisponible sous macOS. Utilisez plutôt un bloc ```chart bar / line / scatter.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 charts need the Full build (Linux/Windows) for the WebEngine-backed Vega renderer; the native ```chart types render in any build.</source>
        <extracomment>%1 is a chart type keyword such as heatmap (not translated).</extracomment>
        <translation>Les graphiques %1 nécessitent la version Full (Linux/Windows) pour le moteur de rendu Vega basé sur WebEngine&#x202f;; les types ```chart natifs s&apos;affichent dans toutes les versions.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Unsupported chart type: %1</source>
        <translation>Type de graphique non pris en charge&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>View larger · save as PNG · copy</source>
        <translation>Agrandir · enregistrer en PNG · copier</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>Chart spec JSON parse error: %1</source>
        <translation>Erreur d&apos;analyse du JSON de spécification du graphique&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Chart spec must be a JSON object.</source>
        <translation>La spécification du graphique doit être un objet JSON.</translation>
    </message>
</context>
<context>
    <name>CompareDialog</name>
    <message>
        <location filename="../src/compare.cpp" line="+1555"/>
        <source>Compare — %1 ↔ %2</source>
        <translation>Comparer — %1 ↔ %2</translation>
    </message>
</context>
<context>
    <name>CompareWidget</name>
    <message>
        <location line="-872"/>
        <source>Lock Editing</source>
        <translation>Verrouiller la modification</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Editing is unlocked. Lock to freeze the panes and recompare.</source>
        <translation>La modification est déverrouillée. Verrouillez pour figer les volets et relancer la comparaison.</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+34"/>
        <source>Unlock Editing</source>
        <translation>Déverrouiller la modification</translation>
    </message>
    <message>
        <location line="-33"/>
        <source>Locked by default. Unlock to edit the compare panes directly.</source>
        <translation>Verrouillé par défaut. Déverrouillez pour modifier directement les volets de comparaison.</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>&lt; Prev</source>
        <translation>&lt; Préc.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Next &gt;</source>
        <translation>Suiv. &gt;</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Recompare</source>
        <translation>Recomparer</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Close</source>
        <translation>Fermer</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Close the compare view</source>
        <translation>Fermer la vue de comparaison</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Ignore spaces</source>
        <translation>Ignorer les espaces</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Ignore case</source>
        <translation>Ignorer la casse</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Ignore empty lines</source>
        <translation>Ignorer les lignes vides</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Diff only</source>
        <translation>Différences seules</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>ON (default): show only Added / Deleted / Changed rows. Untick to see the full files with matching lines included. Original line numbers are preserved in the gutter either way.</source>
        <translation>ACTIVÉ (par défaut)&#xa0;: n&apos;afficher que les lignes ajoutées / supprimées / modifiées. Décochez pour voir les fichiers complets, lignes identiques comprises. Les numéros de ligne d&apos;origine sont conservés dans la marge dans les deux cas.</translation>
    </message>
    <message>
        <location line="+86"/>
        <source>Left file</source>
        <translation>Fichier de gauche</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Right file</source>
        <translation>Fichier de droite</translation>
    </message>
    <message>
        <location line="+182"/>
        <source>These files differ too much to compare line by line quickly; the changes shown may not be the smallest set.</source>
        <translation>Ces fichiers diffèrent trop pour être comparés rapidement ligne par ligne&#xa0;; les modifications affichées ne sont peut-être pas l’ensemble le plus petit.</translation>
    </message>
    <message>
        <location line="+266"/>
        <source>✓ Files are identical — %1 lines</source>
        <translation>✓ Les fichiers sont identiques — %1 lignes</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>+%1 added   -%2 removed   %3 diffs   %4 lines</source>
        <translation>+%1 ajoutées   -%2 supprimées   %3 différences   %4 lignes</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Notepatra — Compare</source>
        <translation>Notepatra — Comparer</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The two files are identical.

No differences found.</source>
        <translation>Les deux fichiers sont identiques.

Aucune différence trouvée.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Close comparison</source>
        <translation>Fermer la comparaison</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Keep open</source>
        <translation>Laisser ouvert</translation>
    </message>
    <message>
        <location line="+47"/>
        <location line="+13"/>
        <source>Diff %1/%2</source>
        <translation>Différence %1/%2</translation>
    </message>
    <message>
        <location line="+146"/>
        <source>Hunk %1/%2  ·  rows %3–%4</source>
        <translation>Bloc %1/%2  ·  lignes %3–%4</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Jump →</source>
        <translation>Aller →</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Scroll the diff to this hunk</source>
        <translation>Faire défiler le diff jusqu&apos;à ce bloc</translation>
    </message>
</context>
<context>
    <name>CurlConvert</name>
    <message>
        <location filename="../src/curl_convert.cpp" line="+152"/>
        <source>Unterminated &apos; quote.</source>
        <translation>Guillemet &apos; non fermé.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Unterminated $&apos; quote.</source>
        <translation>Guillemet $&apos; non fermé.</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Unterminated &quot; quote.</source>
        <translation>Guillemet &quot; non fermé.</translation>
    </message>
    <message>
        <location line="+113"/>
        <source>Not a curl command (it must start with curl).</source>
        <translation>Ce n&apos;est pas une commande curl (elle doit commencer par curl).</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Ignored -H &apos;%1&apos; (curl uses it to remove a header).</source>
        <translation>-H &apos;%1&apos; ignoré (curl l&apos;utilise pour supprimer un en-tête).</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Ignored malformed header: %1</source>
        <translation>En-tête mal formé ignoré&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Body from file %1 was not read; paste the body into the Body tab.</source>
        <translation>Le corps du fichier %1 n&apos;a pas été lu&#x202f;; collez le corps dans l&apos;onglet Corps.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>--data-urlencode %1 reads a file; it was not read.</source>
        <translation>--data-urlencode %1 lit un fichier&#x202f;; il n&apos;a pas été lu.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>--json %1 reads a file; it was not read.</source>
        <translation>--json %1 lit un fichier&#x202f;; il n&apos;a pas été lu.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>-u without a password: the Authorization header uses an empty password.</source>
        <translation>-u sans mot de passe&#xa0;: l&apos;en-tête Authorization utilise un mot de passe vide.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Cookie file %1 was not read.</source>
        <translation>Le fichier de cookies %1 n&apos;a pas été lu.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>-k ignored: TLS certificate checks stay on.</source>
        <translation>-k ignoré&#xa0;: les vérifications de certificat TLS restent actives.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>-L noted: the REST client shows redirects instead of following them.</source>
        <translation>-L noté&#xa0;: le client REST affiche les redirections au lieu de les suivre.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>-F (multipart form) is not supported; that part was skipped.</source>
        <translation>-F (formulaire multipart) n&apos;est pas pris en charge&#x202f;; cette partie a été ignorée.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Ignored extra URL: %1</source>
        <translation>URL supplémentaire ignorée&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Option %1 needs a value.</source>
        <translation>L&apos;option %1 nécessite une valeur.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Option -%1 needs a value.</source>
        <translation>L&apos;option -%1 nécessite une valeur.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>No URL found in the curl command.</source>
        <translation>Aucune URL trouvée dans la commande curl.</translation>
    </message>
</context>
<context>
    <name>DbConnectionsDialog</name>
    <message>
        <location filename="../src/dbconnections.cpp" line="+2717"/>
        <source>Database Connections</source>
        <translation>Connexions de base de données</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>+ New</source>
        <translation>+ Nouvelle</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Delete</source>
        <translation>Supprimer</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>(custom — pick a driver below)</source>
        <translation>(personnalisé — choisissez un pilote ci-dessous)</translation>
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
        <translation>SQL Server (Docker local Notepatra, port 14330)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>SQL Server Express (named instance, ODBC)</source>
        <translation>SQL Server Express (instance nommée, ODBC)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Azure SQL Database (ODBC)</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Azure SQL Database (ODBC)</translation>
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
        <translation>SQLite (fichier sur disque)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>DuckDB (file or :memory:)</source>
        <translation>DuckDB (fichier ou :memory:)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>default</source>
        <translation>par défaut</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Browse...</source>
        <translation>Parcourir...</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Preset:</source>
        <translation>Préréglage&#xa0;:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Name:</source>
        <translation>Nom&#xa0;:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Driver:</source>
        <translation>Pilote&#xa0;:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Host:</source>
        <translation>Hôte&#xa0;:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Port:</source>
        <translation>Port&#xa0;:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Database:</source>
        <translation>Base de données&#xa0;:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Username:</source>
        <translation>Nom d&apos;utilisateur&#xa0;:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Password:</source>
        <translation>Mot de passe&#xa0;:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Options:</source>
        <translation>Options&#xa0;:</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Save Changes</source>
        <translation>Enregistrer les modifications</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Test</source>
        <translation>Tester</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Drivers not installed on this system: %1.</source>
        <translation>Pilotes non installés sur ce système&#xa0;: %1.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>All drivers available.</source>
        <translation>Tous les pilotes sont disponibles.</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>All sources (*.duckdb *.db *.csv *.parquet *.json);;DuckDB files (*.duckdb *.db);;CSV (*.csv);;Parquet (*.parquet);;JSON (*.json *.ndjson);;All files (*)</source>
        <translation>Toutes les sources (*.duckdb *.db *.csv *.parquet *.json);;Fichiers DuckDB (*.duckdb *.db);;CSV (*.csv);;Parquet (*.parquet);;JSON (*.json *.ndjson);;Tous les fichiers (*)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>SQLite databases (*.db *.sqlite *.sqlite3);;All files (*)</source>
        <translation>Bases de données SQLite (*.db *.sqlite *.sqlite3);;Tous les fichiers (*)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Select database file</source>
        <translation>Sélectionner le fichier de base de données</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>(unnamed)</source>
        <translation>(sans nom)</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>New connection %1</source>
        <extracomment>Default name of a newly added database connection; %1 is its number.</extracomment>
        <translation>Nouvelle connexion %1</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Delete connection?</source>
        <translation>Supprimer la connexion&#x202f;?</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Delete &apos;%1&apos;? This cannot be undone.</source>
        <translation>Supprimer «&#xa0;%1&#xa0;»&#x202f;? Cette action est irréversible.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Saved changes (not yet written to disk — click OK to commit).</source>
        <translation>Modifications enregistrées (pas encore écrites sur le disque — cliquez sur OK pour valider).</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>✓ Connected successfully.</source>
        <translation>✓ Connexion réussie.</translation>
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
            <numerusform>Vous êtes sur le point de supprimer &lt;b&gt;%n&lt;/b&gt; connexion de base de données enregistrée, la seule existante. Le fichier des connexions enregistrées sera effacé.</numerusform>
            <numerusform>Vous êtes sur le point de supprimer &lt;b&gt;toutes les %n&lt;/b&gt; connexions de base de données enregistrées. Le fichier des connexions enregistrées sera effacé.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+4"/>
        <source>You are about to remove &lt;b&gt;%n&lt;/b&gt; saved database connection(s) (was %1, now %2). The change writes immediately to disk.</source>
        <extracomment>%n = connections removed, %1 = count before, %2 = count after</extracomment>
        <translation>
            <numerusform>Vous êtes sur le point de retirer &lt;b&gt;%n&lt;/b&gt; connexion de base de données enregistrée (%1 avant, %2 après). La modification est écrite immédiatement sur le disque.</numerusform>
            <numerusform>Vous êtes sur le point de retirer &lt;b&gt;%n&lt;/b&gt; connexions de base de données enregistrées (%1 avant, %2 après). La modification est écrite immédiatement sur le disque.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Confirm deletion</source>
        <translation>Confirmer la suppression</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&lt;b&gt;This cannot be undone.&lt;/b&gt; Continue?</source>
        <translation>&lt;b&gt;Cette action est irréversible.&lt;/b&gt; Continuer&#x202f;?</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Save failed</source>
        <translation>Échec de l&apos;enregistrement</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not write %1</source>
        <translation>Impossible d&apos;écrire %1</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>/path/to/your.db</source>
        <translation>/chemin/vers/votre.db</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Optional: QSQLITE_OPEN_URI=1, QSQLITE_BUSY_TIMEOUT=5000, etc.</source>
        <translation>Facultatif&#xa0;: QSQLITE_OPEN_URI=1, QSQLITE_BUSY_TIMEOUT=5000, etc.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>:memory:    or    /path/to/file.duckdb    or    /path/to/file.csv    or    /path/to/file.parquet    or    s3://bucket/key</source>
        <translation>:memory:    ou    /chemin/vers/fichier.duckdb    ou    /chemin/vers/fichier.csv    ou    /chemin/vers/fichier.parquet    ou    s3://bucket/key</translation>
    </message>
    <message>
        <source>:memory:    or    /path/to.duckdb    or    /path/to.csv    or    /path/to.parquet    or    s3://bucket/key</source>
        <translation type="vanished">:memory:    ou    /chemin/vers.duckdb    ou    /chemin/vers.csv    ou    /chemin/vers.parquet    ou    s3://bucket/key</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>S3 only: region;access_key_id;secret;session_token  (leave empty for non-S3)</source>
        <translation>S3 uniquement&#xa0;: region;access_key_id;secret;session_token  (laisser vide hors S3)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>e.g. master, NotepatraTest, tempdb</source>
        <translation>ex. master, NotepatraTest, tempdb</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>127.0.0.1   (or SERVER\INSTANCE for named instances)</source>
        <translation>127.0.0.1   (ou SERVEUR\INSTANCE pour les instances nommées)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>sa   (leave empty for Windows Auth)</source>
        <translation>sa   (laisser vide pour l&apos;authentification Windows)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>DRIVER={ODBC Driver 18 for SQL Server};Encrypt=no   (add Trusted_Connection=yes for Windows Auth)</source>
        <translation>DRIVER={ODBC Driver 18 for SQL Server};Encrypt=no   (ajoutez Trusted_Connection=yes pour l&apos;authentification Windows)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>e.g. postgres, myapp_dev</source>
        <translation>ex. postgres, myapp_dev</translation>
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
        <translation>Facultatif&#xa0;: sslmode=disable;connect_timeout=10  (utilisez sslmode=require en production / PG managé)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>e.g. mysql, myapp_dev</source>
        <translation>ex. mysql, myapp_dev</translation>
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
        <translation>Facultatif&#xa0;: SSL_CA=/path/to/ca.pem;MYSQL_OPT_CONNECT_TIMEOUT=10</translation>
    </message>
    <message>
        <location line="+57"/>
        <source>paste from MSSQL_SA_PASSWORD in docker/sql-server-local.yml</source>
        <translation>à coller depuis MSSQL_SA_PASSWORD dans docker/sql-server-local.yml</translation>
    </message>
    <message>
        <location line="+77"/>
        <source>&lt;b&gt;SQL Server / ODBC driver is missing.&lt;/b&gt;&lt;br&gt;&lt;b&gt;Linux (Debian/Ubuntu):&lt;/b&gt; install Qt&apos;s ODBC plugin &lt;i&gt;and&lt;/i&gt; Microsoft&apos;s ODBC driver:&lt;br&gt;&lt;code&gt;sudo apt-get install libqt5sql5-odbc unixodbc-dev&lt;/code&gt;&lt;br&gt;&lt;code&gt;curl https://packages.microsoft.com/keys/microsoft.asc | sudo gpg --dearmor -o /usr/share/keyrings/microsoft-prod.gpg&lt;/code&gt;&lt;br&gt;&lt;code&gt;sudo ACCEPT_EULA=Y apt-get install msodbcsql18&lt;/code&gt;&lt;br&gt;&lt;b&gt;macOS:&lt;/b&gt; &lt;code&gt;brew tap microsoft/mssql-release &amp;amp;&amp;amp; HOMEBREW_ACCEPT_EULA=Y brew install msodbcsql18 unixodbc&lt;/code&gt;&lt;br&gt;&lt;b&gt;Windows:&lt;/b&gt; already bundled with Qt — restart Notepatra.</source>
        <translation>&lt;b&gt;Le pilote SQL Server / ODBC est manquant.&lt;/b&gt;&lt;br&gt;&lt;b&gt;Linux (Debian/Ubuntu)&#xa0;:&lt;/b&gt; installez le plugin ODBC de Qt &lt;i&gt;et&lt;/i&gt; le pilote ODBC de Microsoft&#xa0;:&lt;br&gt;&lt;code&gt;sudo apt-get install libqt5sql5-odbc unixodbc-dev&lt;/code&gt;&lt;br&gt;&lt;code&gt;curl https://packages.microsoft.com/keys/microsoft.asc | sudo gpg --dearmor -o /usr/share/keyrings/microsoft-prod.gpg&lt;/code&gt;&lt;br&gt;&lt;code&gt;sudo ACCEPT_EULA=Y apt-get install msodbcsql18&lt;/code&gt;&lt;br&gt;&lt;b&gt;macOS&#xa0;:&lt;/b&gt; &lt;code&gt;brew tap microsoft/mssql-release &amp;amp;&amp;amp; HOMEBREW_ACCEPT_EULA=Y brew install msodbcsql18 unixodbc&lt;/code&gt;&lt;br&gt;&lt;b&gt;Windows&#xa0;:&lt;/b&gt; déjà inclus avec Qt — redémarrez Notepatra.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>&lt;b&gt;PostgreSQL driver is missing.&lt;/b&gt;&lt;br&gt;&lt;b&gt;Linux:&lt;/b&gt; &lt;code&gt;sudo apt-get install libqt5sql5-psql&lt;/code&gt;&lt;br&gt;&lt;b&gt;macOS:&lt;/b&gt; already bundled with &lt;code&gt;brew install qt@5&lt;/code&gt;&lt;br&gt;&lt;b&gt;Windows:&lt;/b&gt; already bundled with Qt — restart Notepatra.</source>
        <translation>&lt;b&gt;Le pilote PostgreSQL est manquant.&lt;/b&gt;&lt;br&gt;&lt;b&gt;Linux&#xa0;:&lt;/b&gt; &lt;code&gt;sudo apt-get install libqt5sql5-psql&lt;/code&gt;&lt;br&gt;&lt;b&gt;macOS&#xa0;:&lt;/b&gt; déjà inclus avec &lt;code&gt;brew install qt@5&lt;/code&gt;&lt;br&gt;&lt;b&gt;Windows&#xa0;:&lt;/b&gt; déjà inclus avec Qt — redémarrez Notepatra.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&lt;b&gt;MySQL driver is missing.&lt;/b&gt;&lt;br&gt;&lt;b&gt;Linux:&lt;/b&gt; &lt;code&gt;sudo apt-get install libqt5sql5-mysql&lt;/code&gt;&lt;br&gt;&lt;b&gt;macOS:&lt;/b&gt; already bundled with &lt;code&gt;brew install qt@5&lt;/code&gt;&lt;br&gt;&lt;b&gt;Windows:&lt;/b&gt; already bundled with Qt — restart Notepatra.</source>
        <translation>&lt;b&gt;Le pilote MySQL est manquant.&lt;/b&gt;&lt;br&gt;&lt;b&gt;Linux&#xa0;:&lt;/b&gt; &lt;code&gt;sudo apt-get install libqt5sql5-mysql&lt;/code&gt;&lt;br&gt;&lt;b&gt;macOS&#xa0;:&lt;/b&gt; déjà inclus avec &lt;code&gt;brew install qt@5&lt;/code&gt;&lt;br&gt;&lt;b&gt;Windows&#xa0;:&lt;/b&gt; déjà inclus avec Qt — redémarrez Notepatra.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&lt;b&gt;DuckDB isn&apos;t in this Lite build.&lt;/b&gt; Download the &lt;b&gt;Full&lt;/b&gt; release — Linux, macOS and Windows Full all bundle the DuckDB v1.1.3 engine next to the binary. (Developers can also build the Full flavor from source with &lt;code&gt;-DNOTEPATRA_FULL=ON&lt;/code&gt;.)</source>
        <translation>&lt;b&gt;DuckDB n&apos;est pas inclus dans cette version Lite.&lt;/b&gt; Téléchargez la version &lt;b&gt;Full&lt;/b&gt; — les versions Full pour Linux, macOS et Windows intègrent toutes le moteur DuckDB v1.1.3 à côté du binaire. (Les développeurs peuvent aussi compiler la variante Full depuis les sources avec &lt;code&gt;-DNOTEPATRA_FULL=ON&lt;/code&gt;.)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;b&gt;%1 plugin is not available on this system.&lt;/b&gt;</source>
        <translation>&lt;b&gt;Le plugin %1 n&apos;est pas disponible sur ce système.&lt;/b&gt;</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>&lt;b&gt;Tip:&lt;/b&gt; for a local SQL Server, run &lt;code&gt;bash scripts/sql-server-local-setup.sh&lt;/code&gt; to spin up a Docker container + seed a sample DB. Named instances (&lt;code&gt;SERVER\SQLEXPRESS&lt;/code&gt;) use the SQL Browser service — leave Port at &lt;i&gt;default&lt;/i&gt;. Windows Auth: clear Username + add &lt;code&gt;Trusted_Connection=yes&lt;/code&gt; in Options.</source>
        <translation>&lt;b&gt;Astuce&#xa0;:&lt;/b&gt; pour un SQL Server local, exécutez &lt;code&gt;bash scripts/sql-server-local-setup.sh&lt;/code&gt; pour lancer un conteneur Docker et y créer une base d&apos;exemple. Les instances nommées (&lt;code&gt;SERVER\SQLEXPRESS&lt;/code&gt;) utilisent le service SQL Browser — laissez Port sur &lt;i&gt;par défaut&lt;/i&gt;. Authentification Windows&#xa0;: videz Nom d&apos;utilisateur et ajoutez &lt;code&gt;Trusted_Connection=yes&lt;/code&gt; dans Options.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>&lt;b&gt;Tip:&lt;/b&gt; for managed Postgres (RDS, Cloud SQL, Neon), add &lt;code&gt;sslmode=require&lt;/code&gt; in Options. For Unix-socket connections, leave Host empty and put the socket dir in Options as &lt;code&gt;host=/var/run/postgresql&lt;/code&gt;.</source>
        <translation>&lt;b&gt;Astuce&#xa0;:&lt;/b&gt; pour un Postgres managé (RDS, Cloud SQL, Neon), ajoutez &lt;code&gt;sslmode=require&lt;/code&gt; dans Options. Pour les connexions par socket Unix, laissez Hôte vide et indiquez le répertoire du socket dans Options sous la forme &lt;code&gt;host=/var/run/postgresql&lt;/code&gt;.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&lt;b&gt;Tip:&lt;/b&gt; for TLS-required servers (RDS, PlanetScale), add &lt;code&gt;SSL_CA=/path/to/ca.pem&lt;/code&gt; in Options. For Unix sockets, set Host to an empty string and add &lt;code&gt;UNIX_SOCKET=/var/run/mysqld/mysqld.sock&lt;/code&gt; in Options.</source>
        <translation>&lt;b&gt;Astuce&#xa0;:&lt;/b&gt; pour les serveurs exigeant TLS (RDS, PlanetScale), ajoutez &lt;code&gt;SSL_CA=/path/to/ca.pem&lt;/code&gt; dans Options. Pour les sockets Unix, définissez Hôte comme une chaîne vide et ajoutez &lt;code&gt;UNIX_SOCKET=/var/run/mysqld/mysqld.sock&lt;/code&gt; dans Options.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&lt;b&gt;Tip:&lt;/b&gt; SQLite is file-based — no host / port / credentials. Use &lt;b&gt;Browse…&lt;/b&gt; to pick the .db file. The file is created if it doesn&apos;t exist on first connect.</source>
        <translation>&lt;b&gt;Astuce&#xa0;:&lt;/b&gt; SQLite repose sur un fichier — pas d&apos;hôte / port / identifiants. Utilisez &lt;b&gt;Parcourir…&lt;/b&gt; pour choisir le fichier .db. Le fichier est créé à la première connexion s&apos;il n&apos;existe pas.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;b&gt;Tip:&lt;/b&gt; the Database field accepts &lt;code&gt;:memory:&lt;/code&gt;, a .duckdb file, or a path to CSV / Parquet / JSON / S3 — DuckDB reads them all directly. For S3 sources, fill Options with &lt;code&gt;region;access_key_id;secret;session_token&lt;/code&gt;.</source>
        <translation>&lt;b&gt;Astuce&#xa0;:&lt;/b&gt; le champ Base de données accepte &lt;code&gt;:memory:&lt;/code&gt;, un fichier .duckdb ou un chemin vers du CSV / Parquet / JSON / S3 — DuckDB les lit tous directement. Pour les sources S3, remplissez Options avec &lt;code&gt;region;access_key_id;secret;session_token&lt;/code&gt;.</translation>
    </message>
</context>
<context>
    <name>DbTreeDialog</name>
    <message>
        <location filename="../src/dbtree.cpp" line="+282"/>
        <source>Database Browser</source>
        <translation>Explorateur de bases de données</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Browse your saved database connections. Click a connection to load its tables (lazy — only fetched on click). Right-click a table for schema export, sampling, or quick queries.</source>
        <translation>Parcourez vos connexions de base de données enregistrées. Cliquez sur une connexion pour charger ses tables (chargement à la demande, au clic uniquement). Clic droit sur une table pour exporter le schéma, échantillonner ou lancer des requêtes rapides.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Connection:</source>
        <translation>Connexion&#xa0;:</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>(no connections saved)</source>
        <translation>(aucune connexion enregistrée)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>↻ Refresh</source>
        <translation>↻ Actualiser</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Re-introspect the selected connection</source>
        <translation>Réanalyser la connexion sélectionnée</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Filter:</source>
        <translation>Filtre&#xa0;:</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>type to filter tables / columns</source>
        <translation>tapez pour filtrer les tables / colonnes</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Object</source>
        <translation>Objet</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Type</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Type</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Detail</source>
        <translation>Détail</translation>
    </message>
    <message>
        <source>No DB connections saved. Add one in Tools → Database Connections.</source>
        <translation type="vanished">Aucune connexion de base de données enregistrée. Ajoutez-en une dans Outils → Connexions de base de données.</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>Click a connection to load its schema.</source>
        <translation>Cliquez sur une connexion pour charger son schéma.</translation>
    </message>
    <message>
        <location line="+12"/>
        <location line="+36"/>
        <source>(click to load)</source>
        <translation>(cliquez pour charger)</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>✗ Connection &apos;%1&apos; not found</source>
        <translation>✗ Connexion «&#xa0;%1&#xa0;» introuvable</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Loading schema for %1 …</source>
        <translation>Chargement du schéma de %1 …</translation>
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
        <translation>(par défaut)</translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n tables</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>
            <numerusform>%n table</numerusform>
            <numerusform>%n tables</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>%n cols</source>
        <translation>
            <numerusform>%n colonne</numerusform>
            <numerusform>%n colonnes</numerusform>
        </translation>
    </message>
    <message>
        <location line="-28"/>
        <source>✗ %1: %2</source>
        <translation>✗ %1&#xa0;: %2</translation>
    </message>
    <message>
        <location line="-86"/>
        <source>No DB connections saved. Add one with Manage Connections… in the AI panel&apos;s Data row.</source>
        <translation>Aucune connexion de base de données enregistrée. Ajoutez-en une avec Gérer les connexions… dans la rangée Données du panneau IA.</translation>
    </message>
    <message>
        <location line="+92"/>
        <source>(no tables)</source>
        <translation>(aucune table)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 connected — 0 tables</source>
        <translation>%1 connecté — 0 table</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>%1 connected — %2 tables across %3 schemas</source>
        <translation>%1 connecté — %2 tables dans %3 schémas</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Send schema to AI</source>
        <translation>Envoyer le schéma à l&apos;IA</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sample 10 rows (clipboard)</source>
        <translation>Échantillon de 10 lignes (presse-papiers)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy SELECT * (clipboard)</source>
        <translation>Copier SELECT * (presse-papiers)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✓ Schema for %1 pinned for next AI prompt</source>
        <translation>✓ Schéma de %1 épinglé pour la prochaine invite IA</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>✓ SELECT … LIMIT 10 copied to clipboard</source>
        <translation>✓ SELECT … LIMIT 10 copié dans le presse-papiers</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>✓ SELECT * copied to clipboard</source>
        <translation>✓ SELECT * copié dans le presse-papiers</translation>
    </message>
</context>
<context>
    <name>DiagramAiDialog</name>
    <message>
        <location filename="../src/diagram/diagram_ai_dialog.cpp" line="+66"/>
        <source>Generate diagram with AI</source>
        <translation>Générer un diagramme avec l&apos;IA</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Model:</source>
        <translation>Modèle&#xa0;:</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Describe the diagram you want:</source>
        <translation>Décrivez le diagramme souhaité&#xa0;:</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>e.g. A user-login flow: enter credentials, validate, go to the dashboard on success or show an error and retry. Users are stored in a database.</source>
        <translation>ex. Un flux de connexion utilisateur&#xa0;: saisie des identifiants, validation, accès au tableau de bord en cas de succès, sinon affichage d&apos;une erreur et nouvel essai. Les utilisateurs sont stockés dans une base de données.</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+47"/>
        <source>Generate</source>
        <translation>Générer</translation>
    </message>
    <message>
        <location line="-40"/>
        <source>Review — edit freely before inserting:</source>
        <translation>Vérification — modifiez librement avant d&apos;insérer&#xa0;:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Generated .npd appears here for review.</source>
        <translation>Le .npd généré apparaît ici pour vérification.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Insert</source>
        <translation>Insérer</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Generating…</source>
        <translation>Génération…</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Type a description first.</source>
        <translation>Saisissez d&apos;abord une description.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Generating with the local model…</source>
        <translation>Génération avec le modèle local…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Generating with %1…</source>
        <translation>Génération avec %1…</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Review the .npd above, then Insert (or Generate again).</source>
        <translation>Vérifiez le .npd ci-dessus, puis cliquez sur Insérer (ou relancez la génération).</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Generation failed: %1</source>
        <translation>Échec de la génération&#xa0;: %1</translation>
    </message>
</context>
<context>
    <name>DiagramEditor</name>
    <message>
        <location filename="../src/diagram/diagram_editor.cpp" line="+49"/>
        <source>New</source>
        <comment>menu button: new diagram from a template</comment>
        <translation>Nouveau</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Start a new diagram from a template</source>
        <translation>Commencer un nouveau diagramme à partir d&apos;un modèle</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Flow chart</source>
        <translation>Organigramme</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>ER diagram</source>
        <translation>Diagramme ER</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>System design</source>
        <translation>Conception système</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Open</source>
        <comment>verb: open a diagram file</comment>
        <translation>Ouvrir</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Open a .npd diagram file</source>
        <translation>Ouvrir un fichier de diagramme .npd</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Save</source>
        <translation>Enregistrer</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Save the .npd source</source>
        <translation>Enregistrer la source .npd</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>AI Generate</source>
        <translation>Génération IA</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Describe a diagram in words; review the generated .npd before inserting</source>
        <translation>Décrivez un diagramme en mots&#x202f;; vérifiez le .npd généré avant de l&apos;insérer</translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+222"/>
        <source>Import Mermaid</source>
        <translation>Importer Mermaid</translation>
    </message>
    <message>
        <location line="-220"/>
        <source>Paste a Mermaid flowchart and convert it to .npd</source>
        <translation>Coller un organigramme Mermaid et le convertir en .npd</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Export</source>
        <translation>Exporter</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Export the rendered diagram</source>
        <translation>Exporter le diagramme rendu</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Fit</source>
        <comment>button: fit the diagram to the view</comment>
        <translation>Ajuster</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Fit the diagram to the view</source>
        <translation>Ajuster le diagramme à la vue</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Help</source>
        <translation>Aide</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>How to create a diagram + .npd syntax (shapes, icons, arrows)</source>
        <translation>Comment créer un diagramme + syntaxe .npd (formes, icônes, flèches)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>New diagram</source>
        <translation>Nouveau diagramme</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Write .npd here — or pick New ▾ for a template.

node a (Start)
node b [Process]
a -&gt; b : go</source>
        <extracomment>The lines after the blank line are .npd source code: keep them unchanged.</extracomment>
        <translation>Écrivez du .npd ici — ou choisissez Nouveau ▾ pour partir d&apos;un modèle.

node a (Start)
node b [Process]
a -&gt; b : go</translation>
    </message>
    <message>
        <location line="+73"/>
        <source>%1 · %2 · parsed clean</source>
        <extracomment>%1 = &quot;N node(s)&quot;, %2 = &quot;N edge(s)&quot;</extracomment>
        <translation>%1 · %2 · analyse sans erreur</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n node(s)</source>
        <translation>
            <numerusform>%n nœud</numerusform>
            <numerusform>%n nœuds</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n edge(s)</source>
        <translation>
            <numerusform>%n arête</numerusform>
            <numerusform>%n arêtes</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+4"/>
        <source>%1 · (%n node(s))</source>
        <extracomment>%1 is a .npd parse error (English; it is shared with the AI and MCP tools).</extracomment>
        <translation>
            <numerusform>%1 · (%n nœud)</numerusform>
            <numerusform>%1 · (%n nœuds)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+17"/>
        <location line="+4"/>
        <source>Open diagram</source>
        <translation>Ouvrir un diagramme</translation>
    </message>
    <message>
        <location line="-4"/>
        <source>Notepatra diagram (*.npd);;All files (*)</source>
        <translation>Diagramme Notepatra (*.npd);;Tous les fichiers (*)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Could not read:
%1</source>
        <translation>Impossible de lire&#xa0;:
%1</translation>
    </message>
    <message>
        <location line="+12"/>
        <location line="+18"/>
        <source>Save diagram</source>
        <translation>Enregistrer le diagramme</translation>
    </message>
    <message>
        <location line="-17"/>
        <source>Notepatra diagram (*.npd)</source>
        <translation>Diagramme Notepatra (*.npd)</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Could not write:
%1</source>
        <translation>Impossible d&apos;écrire&#xa0;:
%1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Could not write:
%1

%2</source>
        <translation>Impossible d&apos;écrire&#xa0;:
%1

%2</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Export diagram</source>
        <translation>Exporter le diagramme</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 (*.%2);;All files (*)</source>
        <extracomment>File-dialog filter; %1 is a format name such as PNG, %2 its extension.</extracomment>
        <translation>%1 (*.%2);;Tous les fichiers (*)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Exported %1</source>
        <translation>%1 exporté</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Paste a Mermaid flowchart, then Import:</source>
        <translation>Collez un organigramme Mermaid, puis cliquez sur Importer&#xa0;:</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Import</source>
        <translation>Importer</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Nothing to import.</source>
        <translation>Rien à importer.</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Diagrams — how to create one</source>
        <translation>Diagrammes — comment en créer un</translation>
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
&lt;h2&gt;Trois façons de créer un diagramme&lt;/h2&gt;
&lt;ol&gt;
&lt;li&gt;&lt;b&gt;Génération IA&lt;/b&gt; — cliquez dessus, décrivez ce que vous voulez en langage courant
    («&#xa0;un flux de connexion avec validation&#x202f;; utilisateurs dans une base de données&#xa0;»), vérifiez le
    diagramme généré, puis cliquez sur Insérer. &lt;i&gt;Aucune syntaxe à apprendre.&lt;/i&gt;&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Nouveau&lt;/b&gt; — partez d&apos;un modèle Organigramme, Diagramme ER ou Conception système et adaptez-le.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Écrivez du .npd&lt;/b&gt; dans le volet de gauche — le canevas de droite se met à jour pendant la saisie.
    (Ou &lt;b&gt;Importer Mermaid&lt;/b&gt; si vous avez déjà un organigramme Mermaid.)&lt;/li&gt;
&lt;/ol&gt;

&lt;h3&gt;Formes — le contour d&apos;un nœud&lt;/h3&gt;
&lt;pre&gt;node a (Start)          pilule   — début / fin
node b [Process]        boîte    — par défaut
node c {Valid?}         losange  — décision
node d ([Users])        cylindre — base de données&lt;/pre&gt;

&lt;h3&gt;Icônes — glyphes enrichis&lt;/h3&gt;
&lt;pre&gt;icon db :database &quot;Users DB&quot;&lt;/pre&gt;
&lt;p&gt;Noms d&apos;icônes&#xa0;: &lt;code&gt;database, server, user, patient, hospital, document,
cloud, gear, table, process, decision, chart&lt;/code&gt;.&lt;/p&gt;

&lt;h3&gt;Flèches &amp;amp; connexions&lt;/h3&gt;
&lt;pre&gt;a -&amp;gt; b                  flèche de a vers b
a -&amp;gt; b : yes            flèche avec une étiquette (espace avant les deux-points)
a &amp;lt;-&amp;gt; b : sync          bidirectionnelle (étiquette facultative)
a -.-&amp;gt; b                pointillés — asynchrone / facultatif / au mieux
a &amp;lt;.-&amp;gt; b                pointillés dans les deux sens
a -&amp;gt; b -&amp;gt; c : ok        chaîne — de a à b, puis de b à c&#x202f;; l&apos;étiquette va sur le dernier saut&lt;/pre&gt;
&lt;p&gt;Les couleurs se placent sur les lignes &lt;b&gt;node&lt;/b&gt; (voir ci-dessous), pas sur les lignes de connexion.&lt;/p&gt;

&lt;h3&gt;Des formes épurées — le détail au survol&lt;/h3&gt;
&lt;pre&gt;node dash [Dashboard] :: &quot;Loads the saved session and open tabs&quot;&lt;/pre&gt;
&lt;p&gt;Le texte court reste dans la forme&#x202f;; le texte complet s&apos;affiche au survol du nœud.&lt;/p&gt;

&lt;h3&gt;Colorer des symboles individuels (facultatif)&lt;/h3&gt;
&lt;pre&gt;node start (Start) green
node proc  [Process] #1565c0
node check {Valid?} orange
node err   [Error] red&lt;/pre&gt;
&lt;p&gt;Ajoutez une couleur &lt;b&gt;après la forme&lt;/b&gt; — une valeur &lt;code&gt;#hex&lt;/code&gt; (&lt;code&gt;#1565c0&lt;/code&gt;)
ou un nom courant (green, blue, orange, red, teal, purple…). Avec une palette &lt;b&gt;claire&lt;/b&gt;
(paper, slate), le nœud est &lt;b&gt;teinté&lt;/b&gt;&#xa0;: un lavis léger de la couleur, une bordure
en pleine intensité et le texte sombre habituel. Avec une palette &lt;b&gt;sombre&lt;/b&gt;, le nœud est rempli
d&apos;une couleur unie avec un texte à contraste automatique. Dans les deux cas, il reste lisible. Les nœuds sans couleur gardent la
&lt;b&gt;palette&lt;/b&gt; du diagramme&#x202f;; en les laissant tous sans couleur, on obtient un rendu monochrome épuré.&lt;/p&gt;
&lt;p&gt;La couleur fonctionne sur &lt;b&gt;tous les types de nœuds et tous les diagrammes&lt;/b&gt; — boîtes, pilules, décisions,
cylindres de base de données (&lt;code&gt;node t ([Table]) green&lt;/code&gt;) et icônes
(&lt;code&gt;icon db :database &quot;DB&quot; #1565c0&lt;/code&gt;) dans les diagrammes de flux, ER &lt;em&gt;et&lt;/em&gt; système.
La couleur se place après la forme et avant tout survol &lt;code&gt;::&lt;/code&gt;.&lt;/p&gt;

&lt;h3&gt;Grouper, annoter, expliquer&lt;/h3&gt;
&lt;pre&gt;group &quot;Edge tier&quot; : cdn api      dessine un conteneur étiqueté derrière ces nœuds
note api &quot;Rate-limited to 100 rps&quot;   une petite carte épinglée à côté du nœud
legend dashed &quot;async&quot;            ligne de légende — échantillon en pointillés
legend #cc785c &quot;hot path&quot;        ligne de légende — échantillon de couleur&lt;/pre&gt;
&lt;p&gt;Chaque identifiant d&apos;un &lt;code&gt;group&lt;/code&gt; doit être un vrai nœud, et un nœud ne peut appartenir
qu&apos;à &lt;b&gt;un seul&lt;/b&gt; groupe. Le cadre de légende n&apos;apparaît que si vous écrivez au moins une
ligne &lt;code&gt;legend&lt;/code&gt;.&lt;/p&gt;

&lt;h3&gt;Titre, direction, palette, texte d&apos;accompagnement&lt;/h3&gt;
&lt;pre&gt;diagram flow            flow | er | system
title &quot;User Login&quot;
direction LR            TB (de haut en bas, par défaut) | LR (de gauche à droite)
palette auto            auto | paper | slate | clay | ocean | forest | mono | default
textbox &quot;A caption shown under the diagram.&quot;&lt;/pre&gt;
&lt;p&gt;&lt;b&gt;auto&lt;/b&gt; (la valeur par défaut si vous n&apos;écrivez pas de ligne palette) suit le thème de l&apos;application&#xa0;:
la palette claire &lt;b&gt;paper&lt;/b&gt; avec un thème clair, la palette sombre &lt;b&gt;default&lt;/b&gt; avec un
thème sombre. &lt;b&gt;paper&lt;/b&gt; et &lt;b&gt;slate&lt;/b&gt; sont claires&#x202f;; les autres sont sombres.&lt;/p&gt;

&lt;h3&gt;Canevas &amp;amp; exportation&lt;/h3&gt;
&lt;p&gt;Faites glisser pour vous déplacer, utilisez la molette pour zoomer, double-cliquez pour ajuster. Exportez le diagramme rendu
avec le bouton &lt;b&gt;Exporter&lt;/b&gt; — &lt;b&gt;PNG, JPEG et PDF&lt;/b&gt; dans toutes les versions, plus
&lt;b&gt;SVG, HTML et WebP&lt;/b&gt; si votre Qt dispose du module Svg / du plugin d&apos;image WebP.
Le menu ne liste que les formats que cette version peut réellement écrire.&lt;/p&gt;

&lt;h3&gt;Un exemple complet&lt;/h3&gt;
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
        <translation>Aperçu du diagramme — tapez du .npd à gauche</translation>
    </message>
</context>
<context>
    <name>DuckDb</name>
    <message>
        <location filename="../src/ai_tools.cpp" line="+2032"/>
        <source>an approved change from the AI assistant</source>
        <translation>une modification approuvée de l&apos;assistant IA</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>a query from the AI assistant</source>
        <translation>une requête de l&apos;assistant IA</translation>
    </message>
    <message>
        <location filename="../src/dbconnections.cpp" line="-894"/>
        <source>a table listing</source>
        <translation>une liste des tables</translation>
    </message>
    <message>
        <location filename="../src/dbtree.cpp" line="-343"/>
        <source>the database tree</source>
        <translation>l&apos;arborescence des bases de données</translation>
    </message>
    <message>
        <location filename="../src/duckdb_client.cpp" line="+97"/>
        <source>DuckDB, which %1 is using to run statements with writes allowed</source>
        <translation>DuckDB, utilisé par %1 pour exécuter des instructions avec écriture autorisée</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>DuckDB, which %1 is using</source>
        <translation>DuckDB, utilisé par %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>DuckDB, which %1 is waiting to use for statements with writes allowed</source>
        <translation>DuckDB, attendu par %1 pour des instructions avec écriture autorisée</translation>
    </message>
    <message>
        <location line="+26"/>
        <location line="+144"/>
        <location line="+149"/>
        <source>another query</source>
        <translation>une autre requête</translation>
    </message>
    <message>
        <location line="-158"/>
        <source>the database file, which %1 is using</source>
        <translation>le fichier de base de données, utilisé par %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>the database file, which %1 is waiting to write to</source>
        <translation>le fichier de base de données, dans lequel %1 attend d&apos;écrire</translation>
    </message>
    <message>
        <location filename="../src/mcp_host_control.cpp" line="+755"/>
        <location line="+81"/>
        <location line="+36"/>
        <location line="+36"/>
        <location line="+224"/>
        <source>a query from an MCP client</source>
        <translation>une requête d&apos;un client MCP</translation>
    </message>
    <message>
        <location line="-1"/>
        <source>a change approved for an MCP client</source>
        <translation>une modification approuvée pour un client MCP</translation>
    </message>
    <message>
        <location filename="../src/sql_notebook.cpp" line="+587"/>
        <source>the SQL notebook</source>
        <translation>le carnet SQL</translation>
    </message>
</context>
<context>
    <name>EditPlanList</name>
    <message>
        <location filename="../src/edit_plan.cpp" line="+375"/>
        <source>Apply All</source>
        <translation>Tout appliquer</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Write every file in the plan to disk</source>
        <translation>Écrire sur le disque tous les fichiers du plan</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Apply Selected</source>
        <translation>Appliquer la sélection</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Write only checked files</source>
        <translation>N&apos;écrire que les fichiers cochés</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Reject All</source>
        <translation>Tout rejeter</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Discard the plan without writing any files</source>
        <translation>Abandonner le plan sans écrire aucun fichier</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>↶ Undo apply</source>
        <translation>↶ Annuler l&apos;application</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Restore the files from the last Apply to their previous content</source>
        <translation>Restaurer le contenu précédent des fichiers modifiés par la dernière application</translation>
    </message>
</context>
<context>
    <name>EditPlanRow</name>
    <message>
        <location line="-190"/>
        <source>Include in Apply Selected</source>
        <translation>Inclure dans Appliquer la sélection</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>✓ applied</source>
        <translation>✓ appliqué</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Diff</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Diff</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show before/after preview</source>
        <translation>Afficher l&apos;aperçu avant/après</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Remove this edit from the plan</source>
        <translation>Retirer cette modification du plan</translation>
    </message>
</context>
<context>
    <name>Editor</name>
    <message>
        <location filename="../src/editor.cpp" line="+338"/>
        <source>%1 px, %2 px</source>
        <extracomment>Crosshair readout: %1 = x, %2 = y position in pixels</extracomment>
        <translation>%1&#xa0;px, %2&#xa0;px</translation>
    </message>
    <message numerus="yes">
        <location line="+530"/>
        <source>%1 cannot store %n character(s) in this document, starting on line %2: %3. Saving in %1 would replace them with &apos;?&apos;. Keep the file in UTF-8 instead (Encoding &gt; Convert to &gt; UTF-8).</source>
        <extracomment>%1 = encoding name, %2 = line number, %3 = the characters with their code points.</extracomment>
        <translation>
            <numerusform>%1 ne peut pas stocker %n caractère de ce document, à partir de la ligne %2&#xa0;: %3. Enregistrer en %1 le remplacerait par «&#xa0;?&#xa0;». Conservez plutôt le fichier en UTF-8 (Encodage &gt; Convertir en &gt; UTF-8).</numerusform>
            <numerusform>%1 ne peut pas stocker %n caractères de ce document, à partir de la ligne %2&#xa0;: %3. Enregistrer en %1 les remplacerait par «&#xa0;?&#xa0;». Conservez plutôt le fichier en UTF-8 (Encodage &gt; Convertir en &gt; UTF-8).</numerusform>
        </translation>
    </message>
    <message>
        <location line="+888"/>
        <source>Select a hex code such as 1F525, or one character.</source>
        <translation>Sélectionnez un code hexadécimal comme 1F525, ou un seul caractère.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Type a hex code such as 1F525 before the caret first.</source>
        <translation>Tapez d&apos;abord un code hexadécimal comme 1F525 avant le curseur.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 is a surrogate code point, not a character.</source>
        <translation>%1 est un point de code de substitution, pas un caractère.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 is a noncharacter and cannot be inserted.</source>
        <translation>%1 est un non-caractère et ne peut pas être inséré.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>U+0000 (NUL) cannot be inserted.</source>
        <translation>U+0000 (NUL) ne peut pas être inséré.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 is a control character and is not inserted this way.</source>
        <translation>%1 est un caractère de contrôle et ne s&apos;insère pas de cette façon.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Unicode ends at U+10FFFF.</source>
        <translation>Unicode s&apos;arrête à U+10FFFF.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 is not an assigned character.</source>
        <translation>%1 n&apos;est pas un caractère attribué.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>The document is read-only.</source>
        <translation>Le document est en lecture seule.</translation>
    </message>
    <message>
        <location line="+533"/>
        <source>&quot;%1&quot; was not opened: %2 GB exceeds your %3 GB memory limit. Raise it in Preferences → Editing → Large files, then open the file again.</source>
        <translation>«&#xa0;%1&#xa0;» n&apos;a pas été ouvert&#xa0;: %2 Go dépasse votre limite de mémoire de %3 Go. Augmentez-la dans Préférences → Édition → Gros fichiers, puis rouvrez le fichier.</translation>
    </message>
    <message>
        <location line="+8"/>
        <location line="+22"/>
        <source>Large file</source>
        <translation>Gros fichier</translation>
    </message>
    <message>
        <location line="-21"/>
        <source>&quot;%1&quot; is %2 GB, larger than your %3 GB memory limit.

Notepatra can open it, but loading needs roughly that much free RAM and may be slow or fail on a low-memory system. You can raise the limit in Preferences → Editing → Large files.

Open it anyway?</source>
        <translation>«&#xa0;%1&#xa0;» fait %2 Go, plus que votre limite de mémoire de %3 Go.

Notepatra peut l&apos;ouvrir, mais le chargement nécessite à peu près autant de RAM libre et peut être lent ou échouer sur un système disposant de peu de mémoire. Vous pouvez augmenter la limite dans Préférences → Édition → Gros fichiers.

L&apos;ouvrir quand même&#x202f;?</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>&quot;%1&quot;: %2</source>
        <translation>«&#xa0;%1&#xa0;»&#xa0;: %2</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Error</source>
        <translation>Erreur</translation>
    </message>
    <message>
        <location line="+669"/>
        <source>Unknown encoding</source>
        <translation>Encodage inconnu</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not find a codec for %1. Falling back to UTF-8.</source>
        <translation>Codec introuvable pour %1. Retour à UTF-8.</translation>
    </message>
    <message>
        <location line="+198"/>
        <source>Pixel rulers</source>
        <translation>Règles en pixels</translation>
    </message>
    <message>
        <location line="+614"/>
        <source>&amp;Undo</source>
        <translation>Ann&amp;uler</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&amp;Redo</source>
        <translation>&amp;Rétablir</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Cu&amp;t</source>
        <translation>Cou&amp;per</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&amp;Copy</source>
        <translation>&amp;Copier</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&amp;Paste</source>
        <translation>C&amp;oller</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Emoji &amp;&amp; &amp;Symbols...</source>
        <translation>Emojis &amp;&amp; &amp;symboles...</translation>
    </message>
    <message>
        <source>&amp;Emoji &amp;&amp; Symbols...</source>
        <translation type="vanished">Emojis &amp;&amp; &amp;symboles...</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Select &amp;All</source>
        <translation>Sélectionner &amp;tout</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Toggle &amp;Line Comment  (no syntax for %1)</source>
        <translation>Basculer le commentaire de &amp;ligne  (pas de syntaxe pour %1)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle &amp;Line Comment  (%1)</source>
        <translation>Basculer le commentaire de &amp;ligne  (%1)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Toggle &amp;Block Comment  (no syntax for %1)</source>
        <translation>Basculer le commentaire de &amp;bloc  (pas de syntaxe pour %1)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle &amp;Block Comment  (%1 %2)</source>
        <translation>Basculer le commentaire de &amp;bloc  (%1 %2)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Comm&amp;ent Line</source>
        <translation>Co&amp;mmenter la ligne</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>U&amp;ncomment Line</source>
        <translation>&amp;Décommenter la ligne</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Uncomment Bl&amp;ock</source>
        <translation>Décomme&amp;nter le bloc</translation>
    </message>
    <message>
        <source>&amp;Comment Line</source>
        <translation type="vanished">Co&amp;mmenter la ligne</translation>
    </message>
    <message>
        <source>&amp;Uncomment Line</source>
        <translation type="vanished">&amp;Décommenter la ligne</translation>
    </message>
    <message>
        <location line="-4"/>
        <source>Co&amp;mment Block</source>
        <translation>Comm&amp;enter le bloc</translation>
    </message>
    <message>
        <source>Un&amp;comment Block</source>
        <translation type="vanished">Décomme&amp;nter le bloc</translation>
    </message>
    <message>
        <location line="-1574"/>
        <source>Opening &quot;%1&quot; takes about %2 of memory, and %3 is free right now. The system may slow down or close other programs.

Open it anyway?</source>
        <translation>L&apos;ouverture de «&#xa0;%1&#xa0;» demande environ %2 de mémoire, et %3 sont libres en ce moment. Le système peut ralentir ou fermer d&apos;autres programmes.

L&apos;ouvrir quand même&#x202f;?</translation>
    </message>
    <message>
        <location line="+505"/>
        <source>Format JSON</source>
        <translation>Formater le JSON</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Pretty-print the JSON into short, editable lines. The file changes only when you save.</source>
        <translation>Met le JSON en forme sur des lignes courtes et modifiables. Le fichier ne change que lorsque vous enregistrez.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Edit anyway</source>
        <translation>Modifier quand même</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show the long lines whole and allow editing. The editor may stop responding for a long time.</source>
        <translation>Affiche les longues lignes en entier et permet de les modifier. L&apos;éditeur peut cesser de répondre pendant longtemps.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Formatting the JSON...</source>
        <translation>Mise en forme du JSON...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The JSON was not formatted: %1</source>
        <translation>Le JSON n&apos;a pas été mis en forme&#x202f;: %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>This file has a %1 line. Editing it would be very slow, so it is shown read-only, cut into short lines.</source>
        <translation>Ce fichier contient une ligne de %1. La modifier serait très lent, elle est donc affichée en lecture seule, coupée en lignes courtes.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The cuts are only on screen: saving and copying keep the file&apos;s own text. Search does not find text that runs across a cut.</source>
        <translation>Les coupures n&apos;existent qu&apos;à l&apos;écran&#x202f;: l&apos;enregistrement et la copie conservent le texte du fichier. La recherche ne trouve pas un texte qui chevauche une coupure.</translation>
    </message>
</context>
<context>
    <name>EmojiPicker</name>
    <message>
        <location filename="../src/emoji_picker.cpp" line="+320"/>
        <source>Recent</source>
        <translation>Récents</translation>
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
        <translation>Personnes</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Animals &amp; Nature</source>
        <translation>Animaux et nature</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Food &amp; Drink</source>
        <translation>Nourriture et boissons</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Travel &amp; Places</source>
        <translation>Voyages et lieux</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Activities</source>
        <translation>Activités</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Objects</source>
        <translation>Objets</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Symbols</source>
        <translation>Symboles</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Flags</source>
        <translation>Drapeaux</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+20"/>
        <source>Characters</source>
        <translation>Caractères</translation>
    </message>
    <message>
        <location line="-15"/>
        <source>Punctuation</source>
        <translation>Ponctuation</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Spaces and joiners</source>
        <translation>Espaces et liants</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Arrows</source>
        <translation>Flèches</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Math</source>
        <translation>Mathématiques</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Currency</source>
        <translation>Devises</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Devanagari</source>
        <translation>Dévanagari</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Box drawing</source>
        <translation>Filets</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Shapes and marks</source>
        <translation>Formes et signes</translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+1"/>
        <source>Search emoji and symbols</source>
        <translation>Rechercher des emojis et des symboles</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Categories</source>
        <translation>Catégories</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>No skin tone</source>
        <translation>Sans couleur de peau</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Light skin tone</source>
        <translation>Peau claire</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Medium-light skin tone</source>
        <translation>Peau moyennement claire</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Medium skin tone</source>
        <translation>Peau légèrement mate</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Medium-dark skin tone</source>
        <translation>Peau mate</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Dark skin tone</source>
        <translation>Peau foncée</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Enter or click: insert. Shift+Enter or Shift+click: insert and stay open. Ctrl+PgDn / Ctrl+PgUp: next or previous category.</source>
        <translation>Entrée ou clic&#xa0;: insérer. Shift+Enter ou Shift+click&#xa0;: insérer sans fermer. Ctrl+PgDn / Ctrl+PgUp&#xa0;: catégorie suivante ou précédente.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Install a colour emoji font to see these in colour.</source>
        <translation>Installez une police d&apos;emojis en couleur pour les voir en couleur.</translation>
    </message>
    <message>
        <location line="+178"/>
        <source>No matches</source>
        <translation>Aucune correspondance</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Nothing inserted yet</source>
        <translation>Rien n&apos;a encore été inséré</translation>
    </message>
    <message>
        <location line="+31"/>
        <source>The editor this was opened for is closed.</source>
        <translation>L&apos;éditeur pour lequel ce sélecteur a été ouvert est fermé.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>The document is read-only.</source>
        <translation>Le document est en lecture seule.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>This field is read-only.</source>
        <translation>Ce champ est en lecture seule.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>This does not fit in the field.</source>
        <translation>Cela ne tient pas dans le champ.</translation>
    </message>
</context>
<context>
    <name>FileExplorer</name>
    <message>
        <location filename="../src/fileexplorer.cpp" line="+197"/>
        <source>Hide &quot;%1&quot;</source>
        <translation>Masquer «&#xa0;%1&#xa0;»</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Show hidden (%1)</source>
        <translation>Afficher les éléments masqués (%1)</translation>
    </message>
</context>
<context>
    <name>FindReplaceDialog</name>
    <message>
        <location filename="../src/findreplace.cpp" line="+271"/>
        <source>Find / Replace</source>
        <translation>Rechercher / Remplacer</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>Find</source>
        <translation>Rechercher</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Replace</source>
        <translation>Remplacer</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find in Files</source>
        <translation>Rechercher dans les fichiers</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Mark</source>
        <translation>Marquer</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Go to</source>
        <translation>Aller à</translation>
    </message>
    <message>
        <location line="+33"/>
        <location line="+108"/>
        <location line="+98"/>
        <location line="+68"/>
        <source>Find what:</source>
        <translation>Rechercher&#xa0;:</translation>
    </message>
    <message>
        <location line="-260"/>
        <location line="+113"/>
        <source>Match &amp;case</source>
        <translation>Respecter la &amp;casse</translation>
    </message>
    <message>
        <location line="-112"/>
        <location line="+113"/>
        <source>Match &amp;whole word only</source>
        <translation>&amp;Mot entier uniquement</translation>
    </message>
    <message>
        <location line="-112"/>
        <location line="+113"/>
        <source>Wra&amp;p around</source>
        <translation>&amp;Boucler</translation>
    </message>
    <message>
        <location line="-105"/>
        <location line="+113"/>
        <source>Search Mode</source>
        <translation>Mode de recherche</translation>
    </message>
    <message>
        <source>&amp;Normal</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation type="vanished">&amp;Normal</translation>
    </message>
    <message>
        <location line="-109"/>
        <source>E&amp;xtended (\n, \r, \t, \0, \x...)</source>
        <translation>Éten&amp;du (\n, \r, \t, \0, \x...)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Regular &amp;expression</source>
        <translation>&amp;Expression régulière</translation>
    </message>
    <message>
        <source>. matches &amp;newline</source>
        <translation type="vanished">. correspond au saut de li&amp;gne</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Direction</source>
        <translation>Sens</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&amp;Up</source>
        <translation>Vers le &amp;haut</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Down</source>
        <translation>Vers le b&amp;as</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>In se&amp;lection</source>
        <translation>Dans la sé&amp;lection</translation>
    </message>
    <message>
        <location line="+14"/>
        <location line="+88"/>
        <source>Find &amp;Next</source>
        <translation>Rechercher le sui&amp;vant</translation>
    </message>
    <message>
        <location line="-87"/>
        <source>Find Pre&amp;vious</source>
        <translation>Rechercher le &amp;précédent</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Coun&amp;t</source>
        <translation>Comp&amp;ter</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find All in Current</source>
        <translation>Tout rechercher dans le document actuel</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find All in All &amp;Opened</source>
        <translation>Tout rechercher dans tous les documents &amp;ouverts</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+87"/>
        <location line="+92"/>
        <location line="+47"/>
        <location line="+47"/>
        <source>Close</source>
        <translation>Fermer</translation>
    </message>
    <message>
        <location line="-230"/>
        <source>Replace with:</source>
        <translation>Remplacer par&#xa0;:</translation>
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
        <translation>Étendu</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+94"/>
        <location line="+48"/>
        <source>Regex</source>
        <translation>Expression régulière</translation>
    </message>
    <message>
        <location line="-136"/>
        <source>In selection</source>
        <translation>Dans la sélection</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>&amp;Replace</source>
        <translation>&amp;Remplacer</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Replace &amp;All</source>
        <translation>&amp;Tout remplacer</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Replace All in All &amp;Opened</source>
        <translation>Tout remplacer dans tous les documents &amp;ouverts</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>Directory:</source>
        <translation>Répertoire&#xa0;:</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Filters:</source>
        <translation>Filtres&#xa0;:</translation>
    </message>
    <message>
        <location line="+10"/>
        <location line="+48"/>
        <source>Match case</source>
        <translation>Respecter la casse</translation>
    </message>
    <message>
        <location line="-47"/>
        <location line="+48"/>
        <source>Whole word</source>
        <translation>Mot entier</translation>
    </message>
    <message>
        <location line="-46"/>
        <source>In all sub-folders</source>
        <translation>Dans tous les sous-dossiers</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Hidden folders</source>
        <translation>Dossiers masqués</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Find All</source>
        <translation>Tout rechercher</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Select Directory</source>
        <translation>Sélectionner le répertoire</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Purge for each search</source>
        <translation>Effacer à chaque recherche</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Mark All</source>
        <translation>Tout marquer</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Clear All Marks</source>
        <translation>Effacer toutes les marques</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>All marks cleared</source>
        <translation>Toutes les marques ont été effacées</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Line</source>
        <translation>Ligne</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Offset</source>
        <translation>Décalage</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Enter line number or byte offset...</source>
        <translation>Saisissez un numéro de ligne ou un décalage en octets...</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Go</source>
        <translation>Aller</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Enter a whole number of 1 or more</source>
        <translation>Saisissez un nombre entier supérieur ou égal à 1</translation>
    </message>
    <message>
        <location line="+62"/>
        <location line="+194"/>
        <source>No editor tab active</source>
        <translation>Aucun onglet d&apos;éditeur actif</translation>
    </message>
    <message>
        <location line="-189"/>
        <source>Type something to find</source>
        <translation>Saisissez un texte à rechercher</translation>
    </message>
    <message>
        <location line="+31"/>
        <source>Found: &quot;%1&quot;</source>
        <translation>Trouvé&#xa0;: «&#xa0;%1&#xa0;»</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Reached end of document — &quot;%1&quot; not found further</source>
        <translation>Fin du document atteinte — «&#xa0;%1&#xa0;» introuvable plus loin</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reached start of document — &quot;%1&quot; not found further</source>
        <translation>Début du document atteint — «&#xa0;%1&#xa0;» introuvable plus haut</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Reached end of document — press Find Next again to wrap to top</source>
        <translation>Fin du document atteinte — appuyez à nouveau sur Rechercher le suivant pour reprendre au début</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reached start of document — press Find Previous again to wrap to bottom</source>
        <translation>Début du document atteint — appuyez à nouveau sur Rechercher le précédent pour reprendre à la fin</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Search wrapped — resumed from top: &quot;%1&quot;</source>
        <translation>Recherche bouclée — reprise depuis le début&#xa0;: «&#xa0;%1&#xa0;»</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Search wrapped — resumed from bottom: &quot;%1&quot;</source>
        <translation>Recherche bouclée — reprise depuis la fin&#xa0;: «&#xa0;%1&#xa0;»</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Not found anywhere: &quot;%1&quot;</source>
        <translation>Introuvable nulle part&#xa0;: «&#xa0;%1&#xa0;»</translation>
    </message>
    <message numerus="yes">
        <location line="+456"/>
        <source>Marked first %1 of %n occurrence(s) — capped for performance on large files</source>
        <translation>
            <numerusform>Les %1 premières occurrences sur %n ont été marquées — limité pour préserver les performances sur les gros fichiers</numerusform>
            <numerusform>Les %1 premières occurrences sur %n ont été marquées — limité pour préserver les performances sur les gros fichiers</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+4"/>
        <source>Marked %n occurrence(s)</source>
        <translation>
            <numerusform>%n occurrence marquée</numerusform>
            <numerusform>%n occurrences marquées</numerusform>
        </translation>
    </message>
    <message>
        <source>Count: %1 match(es) for &quot;%2&quot;</source>
        <translation type="vanished">Nombre&#xa0;: %1 correspondance(s) pour «&#xa0;%2&#xa0;»</translation>
    </message>
    <message>
        <location line="-418"/>
        <source>Untitled</source>
        <translation>Sans titre</translation>
    </message>
    <message numerus="yes">
        <location line="+21"/>
        <source>Find All in Current Document: %n hit(s)</source>
        <translation>
            <numerusform>Tout rechercher dans le document actuel&#xa0;: %n résultat</numerusform>
            <numerusform>Tout rechercher dans le document actuel&#xa0;: %n résultats</numerusform>
        </translation>
    </message>
    <message>
        <location line="+46"/>
        <source>Find All in All Opened: %1 in %2</source>
        <comment>%1 = N hit(s), %2 = M file(s)</comment>
        <translation>Tout rechercher dans les documents ouverts&#xa0;: %1 dans %2</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <location line="+290"/>
        <source>%n hit(s)</source>
        <translation>
            <numerusform>%n résultat</numerusform>
            <numerusform>%n résultats</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="-289"/>
        <location line="+195"/>
        <location line="+95"/>
        <source>%n file(s)</source>
        <translation>
            <numerusform>%n fichier</numerusform>
            <numerusform>%n fichiers</numerusform>
        </translation>
    </message>
    <message>
        <location line="-97"/>
        <source>Replace All in Opened: %1 across %2</source>
        <comment>%1 = N occurrence(s), %2 = M file(s)</comment>
        <translation>Tout remplacer dans les documents ouverts&#xa0;: %1 dans %2</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n occurrence(s)</source>
        <translation>
            <numerusform>%n occurrence</numerusform>
            <numerusform>%n occurrences</numerusform>
        </translation>
    </message>
    <message>
        <location line="+94"/>
        <source>Find in Files: %1 in %2</source>
        <comment>%1 = N hit(s), %2 = M file(s)</comment>
        <translation>Rechercher dans les fichiers&#xa0;: %1 dans %2</translation>
    </message>
    <message>
        <location line="-205"/>
        <location line="+31"/>
        <source>Replaced 1 occurrence — next match selected</source>
        <translation>1 occurrence remplacée — correspondance suivante sélectionnée</translation>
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
        <translation>. correspond au saut de li&amp;gne</translation>
    </message>
    <message numerus="yes">
        <location line="+489"/>
        <source>Count: %n match(es) for &quot;%1&quot;</source>
        <translation>
            <numerusform>Nombre&#xa0;: %n correspondance pour «&#xa0;%1&#xa0;»</numerusform>
            <numerusform>Nombre&#xa0;: %n correspondances pour «&#xa0;%1&#xa0;»</numerusform>
        </translation>
    </message>
    <message>
        <location line="+161"/>
        <source>This match depends on the text around it and cannot be replaced on its own; use Replace All</source>
        <translation>Cette correspondance dépend du texte qui l&apos;entoure et ne peut pas être remplacée seule&#x202f;; utilisez Tout remplacer</translation>
    </message>
    <message>
        <location line="+18"/>
        <location line="+31"/>
        <source>Replaced 1 occurrence — no further matches</source>
        <translation>1 occurrence remplacée — aucune autre correspondance</translation>
    </message>
    <message>
        <location line="-29"/>
        <location line="+31"/>
        <source>Next match selected — press Replace again to replace it</source>
        <translation>Correspondance suivante sélectionnée — appuyez à nouveau sur Remplacer pour la remplacer</translation>
    </message>
    <message>
        <location line="-29"/>
        <location line="+31"/>
        <source>Not found: &quot;%1&quot;</source>
        <translation>Introuvable&#xa0;: «&#xa0;%1&#xa0;»</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Replace All: 0 occurrences replaced</source>
        <translation>Tout remplacer&#xa0;: 0 occurrence remplacée</translation>
    </message>
    <message numerus="yes">
        <location line="+10"/>
        <source>Replace All: %n occurrence(s) replaced</source>
        <translation>
            <numerusform>Tout remplacer&#xa0;: %n occurrence remplacée</numerusform>
            <numerusform>Tout remplacer&#xa0;: %n occurrences remplacées</numerusform>
        </translation>
    </message>
    <message>
        <location line="+131"/>
        <source>Find in Files: 0 hits for &quot;%1&quot;</source>
        <translation>Rechercher dans les fichiers&#xa0;: 0 résultat pour «&#xa0;%1&#xa0;»</translation>
    </message>
    <message>
        <source>Marked first %1 of %2 occurrence(s) — capped for performance on large files</source>
        <translation type="vanished">%1 premières occurrences marquées sur %2 — limité pour préserver les performances sur les gros fichiers</translation>
    </message>
    <message>
        <source>Marked %1 occurrence(s)</source>
        <translation type="vanished">%1 occurrence(s) marquée(s)</translation>
    </message>
</context>
<context>
    <name>FontPackDialog</name>
    <message>
        <location filename="../src/fontpack_dialog.cpp" line="+23"/>
        <source>Code · Monospace</source>
        <translation>Code · Chasse fixe</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>UI · Sans-serif</source>
        <translation>Interface · Sans empattement</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Serif · Prose</source>
        <translation>Avec empattement · Prose</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Display · Distinctive</source>
        <translation>Titrage · Distinctive</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Regular</source>
        <translation>Normal</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Bold</source>
        <translation>Gras</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Italic</source>
        <translation>Italique</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Manage Fonts</source>
        <translation>Gérer les polices</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;b&gt;Notepatra Font Pack&lt;/b&gt; — install premium open-source fonts on demand. Files are downloaded to &lt;code&gt;%1&lt;/code&gt; and registered with Qt immediately (no restart needed). All fonts are SIL OFL 1.1, Apache 2.0, or MIT — redistributable and royalty-free.</source>
        <translation>&lt;b&gt;Pack de polices Notepatra&lt;/b&gt; — installez à la demande des polices open source de qualité. Les fichiers sont téléchargés dans &lt;code&gt;%1&lt;/code&gt; et enregistrés immédiatement auprès de Qt (sans redémarrage). Toutes les polices sont sous licence SIL OFL 1.1, Apache 2.0 ou MIT — redistribuables et libres de droits.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Font</source>
        <translation>Police</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Variant</source>
        <translation>Variante</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Size</source>
        <translation>Taille</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>License</source>
        <translation>Licence</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Origin</source>
        <translation>Origine</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Status</source>
        <translation>État</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Select all</source>
        <translation>Tout sélectionner</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Select none</source>
        <translation>Ne rien sélectionner</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Remove selected</source>
        <translation>Supprimer la sélection</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Install selected</source>
        <translation>Installer la sélection</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Close</source>
        <translation>Fermer</translation>
    </message>
    <message>
        <location line="+58"/>
        <source>Installed</source>
        <translation>Installée</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Not installed</source>
        <translation>Non installée</translation>
    </message>
    <message>
        <location line="+44"/>
        <location line="+26"/>
        <source>No fonts selected</source>
        <translation>Aucune police sélectionnée</translation>
    </message>
    <message>
        <location line="-25"/>
        <source>Tick the fonts you want to install, then click Install.</source>
        <translation>Cochez les polices à installer, puis cliquez sur Installer.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Selected fonts are already installed.</source>
        <translation>Les polices sélectionnées sont déjà installées.</translation>
    </message>
    <message numerus="yes">
        <location line="+10"/>
        <source>Downloading %n font(s)…</source>
        <translation>
            <numerusform>Téléchargement de %n police…</numerusform>
            <numerusform>Téléchargement de %n polices…</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+19"/>
        <source>Removed %n font(s). Currently-rendered text keeps the previous family until you restart Notepatra.</source>
        <translation>
            <numerusform>%n police supprimée. Le texte déjà affiché conserve l&apos;ancienne famille jusqu&apos;au redémarrage de Notepatra.</numerusform>
            <numerusform>%n polices supprimées. Le texte déjà affiché conserve l&apos;ancienne famille jusqu&apos;au redémarrage de Notepatra.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+33"/>
        <source>Done — installed %n font(s).</source>
        <translation>
            <numerusform>Terminé — %n police installée.</numerusform>
            <numerusform>Terminé — %n polices installées.</numerusform>
        </translation>
    </message>
    <message>
        <source>Downloading %1 font(s)…</source>
        <translation type="vanished">Téléchargement de %1 police(s)…</translation>
    </message>
    <message>
        <location line="-44"/>
        <source>Tick the fonts you want to remove, then click Remove.</source>
        <translation>Cochez les polices à supprimer, puis cliquez sur Supprimer.</translation>
    </message>
    <message>
        <source>Removed %1 font(s). Currently-rendered text keeps the previous family until you restart Notepatra.</source>
        <translation type="vanished">%1 police(s) supprimée(s). Le texte déjà affiché conserve l&apos;ancienne famille jusqu&apos;au redémarrage de Notepatra.</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Downloading %1 %2 — %3 / %4</source>
        <translation>Téléchargement de %1 %2 — %3 / %4</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Failed: %1 %2 — %3</source>
        <translation>Échec&#xa0;: %1 %2 — %3</translation>
    </message>
    <message>
        <source>Done — installed %1 font(s).</source>
        <translation type="vanished">Terminé — %1 police(s) installée(s).</translation>
    </message>
</context>
<context>
    <name>FormatterPanel</name>
    <message>
        <location filename="../src/fmtpanel.cpp" line="+149"/>
        <source>Show Diff</source>
        <translation>Afficher les différences</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Open a side-by-side compare of the last action&apos;s input vs output</source>
        <translation>Ouvrir une comparaison côte à côte de l&apos;entrée et de la sortie de la dernière action</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>No transformation recorded yet — click Format / Fix / AI Fix first</source>
        <translation>Aucune transformation enregistrée pour l&apos;instant — cliquez d&apos;abord sur Mettre en forme / Corriger / Correction IA</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Diff: %1</source>
        <translation>Différences&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copy Output</source>
        <translation>Copier la sortie</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Nothing to copy — panel is empty</source>
        <translation>Rien à copier — le panneau est vide</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copied %1 chars to clipboard</source>
        <translation>%1 caractères copiés dans le presse-papiers</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Paste content into the panel below, then click a button above</source>
        <translation>Collez le contenu dans le panneau ci-dessous, puis cliquez sur un bouton ci-dessus</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>Session log</source>
        <translation>Journal de session</translation>
    </message>
    <message>
        <location line="+126"/>
        <source>Loaded %1 chars, %2 lines — click a button to transform</source>
        <translation>%1 caractères, %2 lignes chargés — cliquez sur un bouton pour transformer</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Empty input — paste content into the panel below first</source>
        <translation>Entrée vide — collez d&apos;abord du contenu dans le panneau ci-dessous</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Running %1 on %2 chars...</source>
        <extracomment>%1 is the action (button) name, %2 a character count.</extracomment>
        <translation>Exécution de %1 sur %2 caractères...</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Failed: %1 — %2</source>
        <translation>Échec&#xa0;: %1 — %2</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Failed: %1 (unknown error)</source>
        <translation>Échec&#xa0;: %1 (erreur inconnue)</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Not changed: %1 — %2</source>
        <translation>Inchangé&#xa0;: %1 — %2</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>not changed: %1</source>
        <translation>inchangé&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Failed: %1 returned empty output</source>
        <translation>Échec&#xa0;: %1 a renvoyé une sortie vide</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Done: %1 — %2</source>
        <translation>Terminé&#xa0;: %1 — %2</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Done: %1 — %2 chars, %3 lines (%4). Click Show Diff to see changes.</source>
        <extracomment>%1 action name, %2 chars, %3 lines, %4 a short list of changes.</extracomment>
        <translation>Terminé&#xa0;: %1 — %2 caractères, %3 lignes (%4). Cliquez sur Afficher les différences pour voir les modifications.</translation>
    </message>
    <message numerus="yes">
        <location line="+32"/>
        <source>%n comma(s)</source>
        <extracomment>Change summary; a + or − sign is put directly before it.</extracomment>
        <translation>
            <numerusform>%n virgule</numerusform>
            <numerusform>%n virgules</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>%n brace(s)</source>
        <extracomment>Change summary; a + or − sign is put directly before it.</extracomment>
        <translation>
            <numerusform>%n accolade</numerusform>
            <numerusform>%n accolades</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>%n bracket(s)</source>
        <extracomment>Change summary; a + or − sign is put directly before it.</extracomment>
        <translation>
            <numerusform>%n crochet</numerusform>
            <numerusform>%n crochets</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n quote(s)</source>
        <extracomment>Change summary; a + or − sign is put directly before it.</extracomment>
        <translation>
            <numerusform>%n guillemet</numerusform>
            <numerusform>%n guillemets</numerusform>
        </translation>
    </message>
    <message>
        <location line="+4"/>
        <source>−%1 single→double</source>
        <extracomment>%1 is a count of single quotes turned into double quotes.</extracomment>
        <translation>−%1 simple→double</translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>+%n single quote(s)</source>
        <translation>
            <numerusform>+%n guillemet simple</numerusform>
            <numerusform>+%n guillemets simples</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>%n colon(s)</source>
        <extracomment>Change summary; a + or − sign is put directly before it.</extracomment>
        <translation>
            <numerusform>%n deux-points</numerusform>
            <numerusform>%n deux-points</numerusform>
        </translation>
    </message>
    <message>
        <location line="+6"/>
        <source>%1%2 lines</source>
        <extracomment>%1 is + or −, %2 a count of lines.</extracomment>
        <translation>%1%2 lignes</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>no structural changes</source>
        <translation>aucune modification structurelle</translation>
    </message>
    <message>
        <location line="+82"/>
        <source>[%1] %2: %3 → %4 chars (%5)</source>
        <extracomment>Session-log entry: [time] action: before → after chars (delta).</extracomment>
        <translation>[%1] %2&#xa0;: %3 → %4 car. (%5)</translation>
    </message>
</context>
<context>
    <name>FormatterTools</name>
    <message>
        <location filename="../src/formatter_tools.cpp" line="+60"/>
        <source>no mis-nested or stray tags found; re-indented with 2 spaces (whitespace only)</source>
        <translation>aucune balise mal imbriquée ou isolée&#x202f;; retrait refait avec 2 espaces (espaces uniquement)</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Format (2 spaces)</source>
        <translation>Mettre en forme (2 espaces)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Format (4 spaces)</source>
        <translation>Mettre en forme (4 espaces)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+16"/>
        <source>Minify</source>
        <translation>Minifier</translation>
    </message>
    <message>
        <location line="-15"/>
        <source>Check + Format</source>
        <translation>Vérifier + mettre en forme</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Format</source>
        <translation>Mettre en forme</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Fix + Format</source>
        <translation>Corriger + mettre en forme</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Check</source>
        <translation>Vérifier</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Auto-Fix</source>
        <translation>Correction auto</translation>
    </message>
</context>
<context>
    <name>FunctionList</name>
    <message>
        <location filename="../src/functionlist.cpp" line="+15"/>
        <source>  Function List</source>
        <translation>  Liste des fonctions</translation>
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
        <translation>Fonctions</translation>
    </message>
</context>
<context>
    <name>GitConfirmDialog</name>
    <message>
        <location filename="../src/gittool_dialogs.cpp" line="+718"/>
        <source>Cancel</source>
        <translation>Annuler</translation>
    </message>
    <message>
        <location line="-15"/>
        <source>delete</source>
        <translation>supprimer</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Type %1 to go ahead:</source>
        <translation>Tapez %1 pour continuer&#xa0;:</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Type %1 to go ahead</source>
        <translation>Tapez %1 pour continuer</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>This cannot be taken back with one click, so it asks for a word first.</source>
        <translation>Cette action ne peut pas être annulée d&apos;un simple clic&#xa0;: un mot est donc demandé d&apos;abord.</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Type %1 above first.</source>
        <translation>Tapez d&apos;abord %1 ci-dessus.</translation>
    </message>
</context>
<context>
    <name>GitConnectDialog</name>
    <message>
        <location line="+670"/>
        <source>Clone a repository</source>
        <translation>Cloner un dépôt</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Connect to a server</source>
        <translation>Se connecter à un serveur</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Copies a repository from a server, or from another folder, onto this computer with its whole history. Paste the address from the host&apos;s Code or Clone button.</source>
        <translation>Copie un dépôt depuis un serveur, ou depuis un autre dossier, sur cet ordinateur avec tout son historique. Collez l&apos;adresse donnée par le bouton Code ou Clone de l&apos;hébergeur.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>A remote is the copy of this repository on a server (GitHub, GitLab, your company&apos;s server). Paste the address from the host&apos;s Code or Clone button.</source>
        <translation>Un dépôt distant est la copie de ce dépôt sur un serveur (GitHub, GitLab, le serveur de votre entreprise). Collez l&apos;adresse donnée par le bouton Code ou Clone de l&apos;hébergeur.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>A short name for this server. &quot;origin&quot; is the usual name for the main one.</source>
        <translation>Un nom court pour ce serveur. «&#xa0;origin&#xa0;» est le nom habituel du serveur principal.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Name:</source>
        <translation>Nom&#xa0;:</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Repository address</source>
        <translation>Adresse du dépôt</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Address:</source>
        <translation>Adresse&#xa0;:</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Sign in with:</source>
        <translation>Se connecter avec&#xa0;:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>HTTPS (user name + token)</source>
        <translation>HTTPS (nom d&apos;utilisateur + jeton)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Works everywhere. Git asks for your password or access token the first time.</source>
        <translation>Fonctionne partout. Git demande votre mot de passe ou votre jeton d&apos;accès la première fois.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>SSH (key)</source>
        <translation>SSH (clé)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Uses a key on this computer; no password to type once the key is added to your account.</source>
        <translation>Utilise une clé de cet ordinateur&#x202f;; plus de mot de passe à saisir une fois la clé ajoutée à votre compte.</translation>
    </message>
    <message>
        <location line="+15"/>
        <location line="+299"/>
        <source>optional</source>
        <translation>facultatif</translation>
    </message>
    <message>
        <location line="-298"/>
        <source>Your account user name, or leave blank when using a personal access token (GitLab uses oauth2, GitHub uses x-access-token).</source>
        <translation>Votre nom d&apos;utilisateur, ou laissez vide avec un jeton d&apos;accès personnel (GitLab utilise oauth2, GitHub utilise x-access-token).</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>User name:</source>
        <translation>Nom d&apos;utilisateur&#xa0;:</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Access token</source>
        <translation>Jeton d&apos;accès</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>optional (access token)</source>
        <translation>facultatif (jeton d&apos;accès)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Personal access token for private GitLab, GitHub or other HTTPS repositories. Never written to the remote URL or git config.</source>
        <translation>Jeton d&apos;accès personnel pour les dépôts HTTPS privés GitLab, GitHub ou autres. Jamais écrit dans l&apos;URL distante ni dans la configuration git.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Show</source>
        <translation>Afficher</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show the access token as you type it.</source>
        <translation>Afficher le jeton d&apos;accès pendant la saisie.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Access token:</source>
        <translation>Jeton d&apos;accès :</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remember me on this computer</source>
        <translation>Se souvenir de moi sur cet ordinateur</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Saves your sign-in to your system&apos;s git credential manager after it succeeds. Notepatra never stores tokens on disk itself.</source>
        <translation>Enregistre votre connexion dans le gestionnaire d&apos;identifiants git du système après réussite. Notepatra n&apos;enregistre jamais de jetons sur le disque.</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Paste a personal access token above for private repositories, or leave it blank and Notepatra will ask when needed. Tokens are kept in memory only unless Remember me is ticked.</source>
        <translation>Collez un jeton d&apos;accès personnel ci-dessus pour les dépôts privés, ou laissez vide et Notepatra le demandera au besoin. Les jetons restent en mémoire uniquement sauf si Se souvenir de moi est coché.</translation>
    </message>
    <message>
        <source>Turns on your system&apos;s git credential manager, which keeps the password or token after the first use. Notepatra never stores it.</source>
        <translation type="vanished">Active le gestionnaire d&apos;identifiants git de votre système, qui conserve le mot de passe ou le jeton après la première utilisation. Notepatra ne le stocke jamais.</translation>
    </message>
    <message>
        <source>Most hosts want an access token instead of your password. Git asks for it the first time you fetch or push; Notepatra never sees or stores it.</source>
        <translation type="vanished">La plupart des hébergeurs demandent un jeton d&apos;accès au lieu de votre mot de passe. Git le demande au premier fetch ou push&#x202f;; Notepatra ne le voit ni ne le stocke jamais.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Create a key with Key Gen</source>
        <translation>Créer une clé avec le Générateur de mots de passe</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Opens Notepatra&apos;s Key Gen on its SSH key page.</source>
        <translation>Ouvre le Générateur de mots de passe de Notepatra sur sa page de clés SSH.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy public key</source>
        <translation>Copier la clé publique</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copies the public half of the key, to paste into your host&apos;s settings.</source>
        <translation>Copie la partie publique de la clé, à coller dans les paramètres de votre hébergeur.</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Public key copied. Paste it into your host&apos;s SSH key settings.</source>
        <translation>Clé publique copiée. Collez-la dans les paramètres de clés SSH de votre hébergeur.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Save in:</source>
        <translation>Enregistrer dans&#xa0;:</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Browse...</source>
        <translation>Parcourir...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Choose the folder to clone into.</source>
        <translation>Choisissez le dossier où cloner.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Clone into</source>
        <translation>Cloner dans</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Test connection</source>
        <translation>Tester la connexion</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Checks that the address works and that you can sign in, without changing anything.</source>
        <translation>Vérifie que l&apos;adresse fonctionne et que vous pouvez vous connecter, sans rien modifier.</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+189"/>
        <source>Cancel</source>
        <translation>Annuler</translation>
    </message>
    <message>
        <location line="-187"/>
        <location line="+189"/>
        <source>Close without changing anything.</source>
        <translation>Fermer sans rien modifier.</translation>
    </message>
    <message>
        <location line="-188"/>
        <source>Clone</source>
        <translation>Cloner</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Connect</source>
        <translation>Connecter</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copies the repository and opens the folder.</source>
        <translation>Copie le dépôt et ouvre le dossier.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Adds the server as a remote of this repository.</source>
        <translation>Ajoute le serveur comme dépôt distant de ce dépôt.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Paste the repository&apos;s address first.</source>
        <translation>Collez d&apos;abord l&apos;adresse du dépôt.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Give the remote a name, for example origin.</source>
        <translation>Donnez un nom au dépôt distant, par exemple origin.</translation>
    </message>
    <message>
        <location line="+117"/>
        <source>Paste an https:// or git@ address.</source>
        <translation>Collez une adresse https:// ou git@.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>A repository in a folder on this computer: no sign-in needed.</source>
        <translation>Un dépôt dans un dossier de cet ordinateur&#xa0;: aucune connexion requise.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Host: %1 · Protocol: %2</source>
        <translation>Hôte&#xa0;: %1 · Protocole&#xa0;: %2</translation>
    </message>
    <message>
        <source>No SSH key found in %1. Create one with Key Gen, then add its public half to your account.</source>
        <translation type="vanished">Aucune clé SSH trouvée dans %1. Créez-en une avec le Générateur de mots de passe, puis ajoutez sa partie publique à votre compte.</translation>
    </message>
    <message>
        <source>Key in use: %1</source>
        <translation type="vanished">Clé utilisée&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Open %1&apos;s Add SSH key page</source>
        <translation>Ouvrir la page d&apos;ajout de clé SSH de %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Open %1&apos;s Access Tokens page</source>
        <translation>Ouvrir la page des jetons d&apos;accès de %1</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>optional (%1)</source>
        <translation>facultatif (%1)</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Stop</source>
        <translation>Arrêter</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Stop the check or the download now.</source>
        <translation>Arrêter maintenant la vérification ou le téléchargement.</translation>
    </message>
</context>
<context>
    <name>GitDialogs</name>
    <message>
        <source>Cancel</source>
        <translation type="obsolete">Annuler</translation>
    </message>
    <message>
        <location line="-1138"/>
        <source>Close this without changing anything.</source>
        <translation>Fermer sans rien modifier.</translation>
    </message>
</context>
<context>
    <name>GitEngine</name>
    <message>
        <location filename="../src/git_engine.cpp" line="+155"/>
        <source>The address has a password in it, and Notepatra keeps no copy of passwords, so this can&apos;t be undone here. Change the address in the server settings if you need to.</source>
        <translation>L&apos;adresse contient un mot de passe, et Notepatra ne garde aucune copie des mots de passe&#xa0;: cette action ne peut donc pas être annulée ici. Modifiez l&apos;adresse dans les paramètres du serveur si nécessaire.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Another git program is working in this repository right now (it holds a lock file). Wait for it to finish, then try again. If no git program is running, the lock was left behind by a crash: delete %1, then try again.</source>
        <translation>Un autre programme git travaille en ce moment dans ce dépôt (il détient un fichier de verrou). Attendez qu&apos;il ait fini, puis réessayez. Si aucun programme git ne tourne, le verrou a été laissé par un plantage&#xa0;: supprimez %1, puis réessayez.</translation>
    </message>
    <message>
        <location line="+44"/>
        <source>the .lock file git names</source>
        <translation>le fichier .lock indiqué par git</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>ssh won&apos;t use the key %1: other people on this computer can read the file. Choose the key under SSH key and press Make it private (or run chmod 600 on it), then try again.</source>
        <translation>ssh refuse d&apos;utiliser la clé %1&#xa0;: d&apos;autres personnes sur cet ordinateur peuvent lire le fichier. Choisissez la clé sous Clé SSH et appuyez sur Rendre privée (ou exécutez chmod 600 dessus), puis réessayez.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>The passphrase for your SSH key wasn&apos;t given, so the server couldn&apos;t sign you in. Try again and type the key&apos;s passphrase.</source>
        <translation>La phrase de passe de votre clé SSH n&apos;a pas été fournie, donc le serveur n&apos;a pas pu vous connecter. Réessayez et saisissez la phrase de passe de la clé.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>The server&apos;s SSH key isn&apos;t trusted on this computer yet. Connect once from the terminal (ssh -T) to accept it, then try again.</source>
        <translation>La clé SSH du serveur n&apos;est pas encore approuvée sur cet ordinateur. Connectez-vous une fois depuis le terminal (ssh -T) pour l&apos;accepter, puis réessayez.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The server didn&apos;t accept your SSH key. Add the key&apos;s public half to your account on the server (Copy public key), or choose the key that is there, then try again.</source>
        <translation>Le serveur n&apos;a pas accepté votre clé SSH. Ajoutez la partie publique de la clé à votre compte sur le serveur (Copier la clé publique), ou choisissez la clé qui s&apos;y trouve, puis réessayez.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The server needs you to sign in. Set up an SSH key, or turn on &quot;Remember me&quot; so git&apos;s credential manager can ask you once, then try again.</source>
        <translation>Le serveur vous demande de vous connecter. Configurez une clé SSH, ou activez «&#xa0;Se souvenir de moi&#xa0;» pour que le gestionnaire d&apos;identifiants de git vous le demande une fois, puis réessayez.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Couldn&apos;t reach the server. Check the address and your connection, then try again.</source>
        <translation>Impossible de joindre le serveur. Vérifiez l&apos;adresse et votre connexion, puis réessayez.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Git couldn&apos;t find that repository, branch or file. Check the name or address.</source>
        <translation>Git n&apos;a pas trouvé ce dépôt, cette branche ou ce fichier. Vérifiez le nom ou l&apos;adresse.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Some files have conflicts. Pick a side for each file (or edit it), mark it resolved, then Continue. Or Abort to go back.</source>
        <translation>Certains fichiers sont en conflit. Choisissez une version pour chaque fichier (ou modifiez-le), marquez-le comme résolu, puis Continuer. Ou Interrompre pour revenir en arrière.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Some files still have conflicts. Resolve or discard them first, then try again.</source>
        <translation>Certains fichiers sont encore en conflit. Résolvez-les ou abandonnez-les d&apos;abord, puis réessayez.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Your unsaved changes to some files would be overwritten. Commit (Save version), stash or discard them first.</source>
        <translation>Vos modifications non enregistrées de certains fichiers seraient écrasées. Validez-les (Enregistrer une version), remisez-les ou abandonnez-les d&apos;abord.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>The server has newer commits than you. Pull (Get latest) first, then push again.</source>
        <translation>Le serveur a des commits plus récents que les vôtres. Faites d&apos;abord un Pull (mettre à jour), puis refaites le push.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The server branch changed since Notepatra last looked, so nothing was changed there. Fetch, check what changed, then decide again.</source>
        <translation>La branche du serveur a changé depuis la dernière vérification de Notepatra, donc rien n&apos;y a été modifié. Faites un fetch, regardez ce qui a changé, puis décidez à nouveau.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Git isn&apos;t installed or isn&apos;t on the PATH. Install git, then restart Notepatra.</source>
        <translation>Git n&apos;est pas installé ou n&apos;est pas dans le PATH. Installez git, puis redémarrez Notepatra.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>%1 was cancelled.</source>
        <translation>Action annulée&#xa0;: %1.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 took too long and was stopped.</source>
        <translation>Action arrêtée car trop longue&#xa0;: %1.</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>%1 failed: %2</source>
        <translation>Échec de l&apos;action %1&#xa0;: %2</translation>
    </message>
    <message>
        <location line="+3"/>
        <location filename="../src/git_engine_undo.cpp" line="+281"/>
        <source>Git said: %1</source>
        <translation>Git indique&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+149"/>
        <source>git could not be started</source>
        <translation>impossible de démarrer git</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>(stopped: took too long)</source>
        <translation>(arrêté&#xa0;: trop long)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>(cancelled)</source>
        <translation>(annulé)</translation>
    </message>
    <message>
        <location line="+228"/>
        <source>it stopped with status %1</source>
        <translation>il s&apos;est arrêté avec le statut %1</translation>
    </message>
    <message>
        <location line="+94"/>
        <source>Patches are being applied (git am) in this repository. Finish with git am --continue, or stop with git am --abort, then try again.</source>
        <translation>Des patchs sont en cours d&apos;application (git am) dans ce dépôt. Terminez avec git am --continue, ou arrêtez avec git am --abort, puis réessayez.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>A merge is in progress. Finish it (Continue) or abort it first, then try again.</source>
        <translation>Une fusion est en cours. Terminez-la (Continuer) ou interrompez-la d&apos;abord, puis réessayez.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>A rebase or history rewrite is in progress. Finish it (Continue) or abort it first, then try again.</source>
        <translation>Un rebasage ou une réécriture de l&apos;historique est en cours. Terminez-le (Continuer) ou interrompez-le d&apos;abord, puis réessayez.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>A cherry-pick is in progress. Finish it (Continue) or abort it first, then try again.</source>
        <translation>Un cherry-pick est en cours. Terminez-le (Continuer) ou interrompez-le d&apos;abord, puis réessayez.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>A revert is in progress. Finish it (Continue) or abort it first, then try again.</source>
        <translation>Une inversion (revert) est en cours. Terminez-la (Continuer) ou interrompez-la d&apos;abord, puis réessayez.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>A bisect is in progress (git bisect). End it with git bisect reset first, then try again.</source>
        <translation>Une bissection est en cours (git bisect). Terminez-la d&apos;abord avec git bisect reset, puis réessayez.</translation>
    </message>
    <message>
        <location line="+185"/>
        <source>the saved versions are no longer in the repository (a clean-up such as git gc removed them), so nothing was changed</source>
        <translation>les versions enregistrées ne sont plus dans le dépôt (un nettoyage comme git gc les a supprimées), donc rien n&apos;a été modifié</translation>
    </message>
    <message>
        <location line="+515"/>
        <source>%1 is a folder now (it was a file). Move it out of the way first; nothing was changed.</source>
        <translation>%1 est maintenant un dossier (c&apos;était un fichier). Déplacez-le d&apos;abord ailleurs&#x202f;; rien n&apos;a été modifié.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>%1 is a file now (it was a folder). Move it out of the way first; nothing was changed.</source>
        <translation>%1 est maintenant un fichier (c&apos;était un dossier). Déplacez-le d&apos;abord ailleurs&#x202f;; rien n&apos;a été modifié.</translation>
    </message>
    <message>
        <location line="+246"/>
        <source>both deleted</source>
        <translation>supprimé des deux côtés</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>added by us</source>
        <translation>ajouté par nous</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>deleted by them</source>
        <translation>supprimé par eux</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>added by them</source>
        <translation>ajouté par eux</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>deleted by us</source>
        <translation>supprimé par nous</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>both added</source>
        <translation>ajouté des deux côtés</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>both modified</source>
        <translation>modifié des deux côtés</translation>
    </message>
    <message>
        <location line="+169"/>
        <source>The folder doesn&apos;t exist.</source>
        <translation>Le dossier n&apos;existe pas.</translation>
    </message>
    <message>
        <location line="+7"/>
        <location filename="../src/mcp_bridge_git.cpp" line="+553"/>
        <source>Git isn&apos;t installed or isn&apos;t on the PATH.</source>
        <translation>Git n&apos;est pas installé ou n&apos;est pas dans le PATH.</translation>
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
        <translation>Ce dossier n&apos;est pas un dépôt git.</translation>
    </message>
    <message>
        <source>The %1 it started is still in progress: Continue or Abort it.</source>
        <translation type="vanished">L&apos;opération lancée (%1) est toujours en cours&#xa0;: continuez-la ou interrompez-la.</translation>
    </message>
    <message>
        <location line="-2778"/>
        <source>git&apos;s lock file %1 is still there. If no git program is running, delete it, then go on.</source>
        <translation>Le fichier de verrou de git %1 est toujours là. Si aucun programme git ne tourne, supprimez-le, puis continuez.</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Notepatra stopped while this was running (it was closed or crashed).</source>
        <translation>Notepatra s&apos;est arrêté pendant cette opération (fermeture ou plantage).</translation>
    </message>
    <message>
        <location line="+160"/>
        <source>Once it is done, Undo again finishes the job.</source>
        <translation>Une fois cela fait, Annuler à nouveau termine le travail.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Your post-checkout hook reported a problem afterwards (what was done stands): %1</source>
        <translation>Votre hook post-checkout a ensuite signalé un problème (ce qui a été fait reste acquis)&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+43"/>
        <source>Nothing changed, so there is nothing to undo.</source>
        <translation>Rien n&apos;a changé, il n&apos;y a donc rien à annuler.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The action failed, so there is nothing to undo.</source>
        <translation>L&apos;action a échoué, il n&apos;y a donc rien à annuler.</translation>
    </message>
    <message>
        <location line="+74"/>
        <location filename="../src/git_engine_undo.cpp" line="+14"/>
        <source>That activity entry no longer exists.</source>
        <translation>Cette entrée d&apos;activité n&apos;existe plus.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location filename="../src/git_engine_undo.cpp" line="+2"/>
        <source>This was already undone.</source>
        <translation>Cela a déjà été annulé.</translation>
    </message>
    <message>
        <location line="+252"/>
        <source>Test the connection</source>
        <translation>Tester la connexion</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Enter a server address.</source>
        <translation>Saisissez une adresse de serveur.</translation>
    </message>
    <message numerus="yes">
        <location line="+20"/>
        <source>The server didn&apos;t answer within %n second(s). Check the address and your network, then try again.</source>
        <translation>
            <numerusform>Le serveur n&apos;a pas répondu en %n seconde. Vérifiez l&apos;adresse et votre réseau, puis réessayez.</numerusform>
            <numerusform>Le serveur n&apos;a pas répondu en %n secondes. Vérifiez l&apos;adresse et votre réseau, puis réessayez.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Connection test</source>
        <translation>Test de connexion</translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>Connected. The server has %n branch(es).</source>
        <translation>
            <numerusform>Connecté. Le serveur a %n branche.</numerusform>
            <numerusform>Connecté. Le serveur a %n branches.</numerusform>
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
        <translation>Commit inconnu&#xa0;: %1.</translation>
    </message>
    <message>
        <location line="-1433"/>
        <source>Choose a file inside the repository.</source>
        <translation>Choisissez un fichier dans le dépôt.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>%1 doesn&apos;t exist in your files.</source>
        <translation>%1 n&apos;existe pas dans vos fichiers.</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+22"/>
        <source>%1 is too big to show here.</source>
        <translation>%1 est trop volumineux pour être affiché ici.</translation>
    </message>
    <message>
        <location line="-11"/>
        <source>Unknown revision %1.</source>
        <translation>Révision inconnue&#xa0;: %1.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>%1 isn&apos;t in that version.</source>
        <translation>%1 ne figure pas dans cette version.</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Switch to %1 (checkout)</source>
        <translation>Basculer sur %1 (checkout)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>There is no branch, tag or commit named &quot;%1&quot;.</source>
        <translation>Il n&apos;existe aucune branche, étiquette ou commit nommé «&#xa0;%1&#xa0;».</translation>
    </message>
    <message>
        <location line="+43"/>
        <source>Switching to %1</source>
        <translation>Bascule sur %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>You&apos;re now on branch %1. Your files show that branch&apos;s version.</source>
        <translation>Vous êtes maintenant sur la branche %1. Vos fichiers montrent la version de cette branche.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>You&apos;re now looking at %1 directly (no branch). Create a branch here if you want to keep new commits.</source>
        <translation>Vous consultez maintenant %1 directement (sans branche). Créez une branche ici si vous voulez conserver de nouveaux commits.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Switch back to %1.</source>
        <translation>Revenir sur %1.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Create branch %1</source>
        <translation>Créer la branche %1</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&quot;%1&quot; can&apos;t be a branch name. Use letters, numbers, - and /, without spaces.</source>
        <translation>«&#xa0;%1&#xa0;» ne peut pas être un nom de branche. Utilisez des lettres, des chiffres, - et /, sans espaces.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>A branch named %1 already exists.</source>
        <translation>Une branche nommée %1 existe déjà.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Unknown starting point.</source>
        <translation>Point de départ inconnu.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Creating branch %1</source>
        <translation>Création de la branche %1</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Made a new branch %1 and switched to it. New commits go there.</source>
        <translation>Nouvelle branche %1 créée et activée. Les nouveaux commits y iront.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Made a new branch %1 at %2.</source>
        <translation>Nouvelle branche %1 créée sur %2.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Delete branch %1 again.</source>
        <translation>Supprimer de nouveau la branche %1.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Rename branch %1 to %2</source>
        <translation>Renommer la branche %1 en %2</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&quot;%1&quot; can&apos;t be a branch name.</source>
        <translation>«&#xa0;%1&#xa0;» ne peut pas être un nom de branche.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Renaming branch %1</source>
        <translation>Renommage de la branche %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Branch %1 is now called %2.</source>
        <translation>La branche %1 s&apos;appelle désormais %2.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Rename %1 back to %2.</source>
        <translation>Renommer %1 à nouveau en %2.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Delete branch %1</source>
        <translation>Supprimer la branche %1</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+108"/>
        <source>There is no local branch named %1.</source>
        <translation>Il n&apos;existe aucune branche locale nommée %1.</translation>
    </message>
    <message>
        <location line="-96"/>
        <source>Branch %1 has commits that no other branch has. Delete it anyway? (Undo can bring it back.)</source>
        <translation>La branche %1 contient des commits qu&apos;aucune autre branche n&apos;a. La supprimer quand même&#x202f;? (Annuler peut la restaurer.)</translation>
    </message>
    <message>
        <location line="+5"/>
        <location filename="../src/git_engine_undo.cpp" line="-839"/>
        <source>Deleting branch %1</source>
        <translation>Suppression de la branche %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Deleted branch %1 (it was at %2). Its commits are kept for Undo.</source>
        <translation>Branche %1 supprimée (elle était sur %2). Ses commits sont conservés pour Annuler.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Bring branch %1 back at %2.</source>
        <translation>Restaurer la branche %1 sur %2.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Track %1 as %2</source>
        <translation>Suivre %1 en tant que %2</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>There is no server branch %1. Fetch first.</source>
        <translation>Il n&apos;existe aucune branche %1 sur le serveur. Faites d&apos;abord un fetch.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Can&apos;t use %1 as the local branch name (it is taken or invalid).</source>
        <translation>Impossible d&apos;utiliser %1 comme nom de branche locale (déjà pris ou invalide).</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Tracking %1</source>
        <translation>Suivi de %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Made local branch %1 that follows %2 on the server.</source>
        <translation>Branche locale %1 créée&#x202f;; elle suit %2 sur le serveur.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Delete local branch %1 again.</source>
        <translation>Supprimer de nouveau la branche locale %1.</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Link %1 to %2</source>
        <translation>Lier %1 à %2</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Linking %1</source>
        <translation>Liaison de %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 no longer follows a server branch.</source>
        <translation>%1 ne suit plus aucune branche du serveur.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>%1 now follows %2: Pull and Push use it.</source>
        <translation>%1 suit désormais %2&#xa0;: Pull et Push l&apos;utilisent.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Put back %1&apos;s previous link.</source>
        <translation>Rétablir le lien précédent de %1.</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>Stage %1</source>
        <translation>Indexer %1</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>Stage %n file(s)</source>
        <translation>
            <numerusform>Indexer %n fichier</numerusform>
            <numerusform>Indexer %n fichiers</numerusform>
        </translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+63"/>
        <location line="+83"/>
        <location line="+857"/>
        <source>No files were chosen.</source>
        <translation>Aucun fichier n&apos;a été choisi.</translation>
    </message>
    <message>
        <location line="-990"/>
        <location line="+28"/>
        <source>Staging</source>
        <translation>Indexation</translation>
    </message>
    <message numerus="yes">
        <location line="-24"/>
        <source>Marked %n file(s) to go into the next commit.</source>
        <translation>
            <numerusform>%n fichier marqué pour le prochain commit.</numerusform>
            <numerusform>%n fichiers marqués pour le prochain commit.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+28"/>
        <source>Unstage them again.</source>
        <translation>Les désindexer de nouveau.</translation>
    </message>
    <message>
        <location line="-21"/>
        <source>Stage all changes</source>
        <translation>Indexer toutes les modifications</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>There are no changes to stage.</source>
        <translation>Aucune modification à indexer.</translation>
    </message>
    <message numerus="yes">
        <location line="+11"/>
        <source>Marked all changes (%n file(s)) to go into the next commit.</source>
        <translation>
            <numerusform>Toutes les modifications (%n fichier) marquées pour le prochain commit.</numerusform>
            <numerusform>Toutes les modifications (%n fichiers) marquées pour le prochain commit.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Unstage %1</source>
        <translation>Désindexer %1</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>Unstage %n file(s)</source>
        <translation>
            <numerusform>Désindexer %n fichier</numerusform>
            <numerusform>Désindexer %n fichiers</numerusform>
        </translation>
    </message>
    <message>
        <location line="+26"/>
        <location line="+40"/>
        <source>Unstaging</source>
        <translation>Désindexation</translation>
    </message>
    <message numerus="yes">
        <location line="-37"/>
        <source>Took %n file(s) out of the next commit. The files keep your changes.</source>
        <translation>
            <numerusform>%n fichier retiré du prochain commit. Le fichier conserve vos modifications.</numerusform>
            <numerusform>%n fichiers retirés du prochain commit. Les fichiers conservent vos modifications.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+7"/>
        <location line="+38"/>
        <source>Stage them again.</source>
        <translation>Les indexer de nouveau.</translation>
    </message>
    <message>
        <location line="-31"/>
        <source>Unstage everything</source>
        <translation>Tout désindexer</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Nothing is staged.</source>
        <translation>Rien n&apos;est indexé.</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Nothing is staged now. The files keep your changes.</source>
        <translation>Plus rien n&apos;est indexé. Les fichiers conservent vos modifications.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Discard changes to %1</source>
        <translation>Abandonner les modifications de %1</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>Discard changes to %n file(s)</source>
        <translation>
            <numerusform>Abandonner les modifications de %n fichier</numerusform>
            <numerusform>Abandonner les modifications de %n fichiers</numerusform>
        </translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Those files have no changes to discard.</source>
        <translation>Ces fichiers n&apos;ont aucune modification à abandonner.</translation>
    </message>
    <message>
        <location line="+9"/>
        <location line="+111"/>
        <source>Couldn&apos;t save a safety copy first, so nothing was discarded: %1</source>
        <translation>Impossible d&apos;enregistrer d&apos;abord une copie de sécurité, donc rien n&apos;a été abandonné&#xa0;: %1</translation>
    </message>
    <message>
        <location line="-86"/>
        <source>Bring the discarded changes back from the safety copy.</source>
        <translation>Restaurer les modifications abandonnées depuis la copie de sécurité.</translation>
    </message>
    <message>
        <location line="+10"/>
        <location line="+121"/>
        <source>Part of it was done before git stopped; Undo brings it all back from the safety copy.</source>
        <translation>Une partie a été faite avant l&apos;arrêt de git&#x202f;; Annuler restaure tout depuis la copie de sécurité.</translation>
    </message>
    <message>
        <location line="-109"/>
        <location line="+103"/>
        <source>Discarding</source>
        <translation>Abandon en cours</translation>
    </message>
    <message>
        <location line="-76"/>
        <source>Deleting new files</source>
        <translation>Suppression des nouveaux fichiers</translation>
    </message>
    <message numerus="yes">
        <location line="+5"/>
        <source>Threw away the changes to %n file(s); they match the last commit again. A safety copy is kept, so Undo brings the changes back.</source>
        <translation>
            <numerusform>Modifications de %n fichier abandonnées&#x202f;; il correspond de nouveau au dernier commit. Une copie de sécurité est conservée&#xa0;: Annuler restaure les modifications.</numerusform>
            <numerusform>Modifications de %n fichiers abandonnées&#x202f;; ils correspondent de nouveau au dernier commit. Une copie de sécurité est conservée&#xa0;: Annuler restaure les modifications.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+4"/>
        <source>There were no changes to keep a copy of.</source>
        <translation>Il n&apos;y avait aucune modification à copier.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Discard all changes</source>
        <translation>Abandonner toutes les modifications</translation>
    </message>
    <message>
        <source>Finish or abort the %1 in progress first.</source>
        <translation type="vanished">Terminez ou interrompez d&apos;abord l&apos;opération en cours (%1).</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>There are no changes to discard.</source>
        <translation>Aucune modification à abandonner.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Bring every discarded change back from the safety copy.</source>
        <translation>Restaurer toutes les modifications abandonnées depuis la copie de sécurité.</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>Threw away every change, new files too. A safety copy is kept, so Undo brings it all back.</source>
        <translation>Toutes les modifications ont été abandonnées, nouveaux fichiers compris. Une copie de sécurité est conservée&#xa0;: Annuler restaure tout.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Threw away every change to tracked files. A safety copy is kept, so Undo brings it all back.</source>
        <translation>Toutes les modifications des fichiers suivis ont été abandonnées. Une copie de sécurité est conservée&#xa0;: Annuler restaure tout.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Reset to %1 (%2)</source>
        <translation>Réinitialiser sur %1 (%2)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Unknown reset mode %1.</source>
        <translation>Mode de réinitialisation inconnu&#xa0;: %1.</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Couldn&apos;t save a safety copy first, so nothing was reset: %1</source>
        <translation>Impossible d&apos;enregistrer d&apos;abord une copie de sécurité, donc rien n&apos;a été réinitialisé&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Reset</source>
        <translation>Réinitialiser</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Moved the branch back to %1. Undo moves it forward again.</source>
        <translation>Branche ramenée sur %1. Annuler la fait avancer de nouveau.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Move the branch back to %1.</source>
        <translation>Ramener la branche sur %1.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Amend the last commit</source>
        <translation>Modifier le dernier commit</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Commit (Save version)</source>
        <translation>Valider (enregistrer une version)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Write a short note saying what changed.</source>
        <translation>Écrivez une courte note indiquant ce qui a changé.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>There is no commit to amend yet.</source>
        <translation>Il n&apos;y a encore aucun commit à modifier.</translation>
    </message>
    <message>
        <location line="+9"/>
        <location line="+86"/>
        <source>Couldn&apos;t write the commit message: %1</source>
        <translation>Impossible d&apos;écrire le message de commit&#xa0;: %1</translation>
    </message>
    <message>
        <location line="-71"/>
        <source>Nothing is staged. Stage the files to save first.</source>
        <translation>Rien n&apos;est indexé. Indexez d&apos;abord les fichiers à enregistrer.</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+78"/>
        <source>Git needs your name and email before the first commit. Set them in the Identity step.</source>
        <translation>Git a besoin de votre nom et de votre e-mail avant le premier commit. Définissez-les à l&apos;étape Identité.</translation>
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
        <translation>Dernier commit remplacé par %1 (nouvelle note et fichiers indexés).</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Saved a version %1 on %2 with your note. It is only on this computer until you Push.</source>
        <translation>Version %1 enregistrée sur %2 avec votre note. Elle reste sur cet ordinateur tant que vous ne faites pas de Push.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>(no branch)</source>
        <translation>(aucune branche)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Put the commit back as it was before the amend; the amended changes stay staged.</source>
        <translation>Rétablir le commit tel qu&apos;il était avant la modification&#x202f;; les changements ajoutés restent indexés.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Take the commit back; its changes stay staged, nothing is lost.</source>
        <translation>Retirer le commit&#x202f;; ses modifications restent indexées, rien n&apos;est perdu.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Restore version %1</source>
        <translation>Restaurer la version %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Unknown version %1.</source>
        <translation>Version inconnue&#xa0;: %1.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Some files still have conflicts. Resolve them (or discard them) first, then restore.</source>
        <translation>Certains fichiers sont encore en conflit. Résolvez-les (ou abandonnez-les) d&apos;abord, puis restaurez.</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Saving a version</source>
        <translation>Enregistrement d&apos;une version</translation>
    </message>
    <message>
        <location line="+41"/>
        <location filename="../src/git_engine_undo.cpp" line="+514"/>
        <location filename="../src/sqlfmtpanel.cpp" line="+304"/>
        <location line="+41"/>
        <source>Nothing was changed.</source>
        <translation>Rien n&apos;a été modifié.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Not everything could be put back yet. Undo puts your files, staging and branch back as they were.</source>
        <translation>Tout n&apos;a pas encore pu être rétabli. Annuler remet vos fichiers, l&apos;index et la branche dans leur état d&apos;avant.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Put your files, staging and branch back as they were before the restore.</source>
        <translation>Remettre vos fichiers, l&apos;index et la branche dans leur état d&apos;avant la restauration.</translation>
    </message>
    <message>
        <location line="+11"/>
        <location filename="../src/git_engine_undo.cpp" line="-451"/>
        <location line="+81"/>
        <location line="+847"/>
        <source>Couldn&apos;t save a safety copy first, so nothing changed: %1</source>
        <translation>Impossible d&apos;enregistrer d&apos;abord une copie de sécurité, donc rien n&apos;a changé&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Saving your current files</source>
        <translation>Enregistrement de vos fichiers actuels</translation>
    </message>
    <message>
        <source>Saved before restoring %1</source>
        <translation type="vanished">Enregistré avant la restauration de %1</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Restoring</source>
        <translation>Restauration</translation>
    </message>
    <message>
        <source>Restored the version %1</source>
        <translation type="vanished">Version %1 restaurée</translation>
    </message>
    <message>
        <location line="-3518"/>
        <source>ssh won&apos;t use your SSH key: other people on this computer can read the key file. Choose the key under SSH key and press Make it private (or run chmod 600 on it), then try again.</source>
        <translation>ssh refuse d&apos;utiliser votre clé SSH&#xa0;: d&apos;autres personnes sur cet ordinateur peuvent lire le fichier de clé. Choisissez la clé sous Clé SSH et appuyez sur Rendre privée (ou exécutez chmod 600 dessus), puis réessayez.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Sign-in was cancelled. Try again and enter your user name and access token.</source>
        <translation>La connexion a été annulée. Réessayez en saisissant votre nom d&apos;utilisateur et votre jeton d&apos;accès.</translation>
    </message>
    <message>
        <location line="+94"/>
        <source>The server&apos;s SSH key is not the one this computer trusted before. That can mean someone is between you and the server. Don&apos;t go on: ask whoever runs the server whether its key changed.</source>
        <translation>La clé SSH du serveur n&apos;est pas celle à laquelle cet ordinateur faisait confiance jusqu&apos;ici. Cela peut signifier que quelqu&apos;un s&apos;est placé entre vous et le serveur. Ne continuez pas&#xa0;: demandez à la personne qui gère le serveur si sa clé a changé.</translation>
    </message>
    <message>
        <location line="+3433"/>
        <source>Your files are back as they were in %1, saved as a new version. The versions in between are kept.</source>
        <translation>Vos fichiers ont retrouvé leur état de %1, enregistré comme nouvelle version. Les versions intermédiaires sont conservées.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Go back to your files as they were before the restore.</source>
        <translation>Revenir à vos fichiers tels qu&apos;ils étaient avant la restauration.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Stash changes (put aside)</source>
        <translation>Remiser les modifications (mettre de côté)</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>There are no changes to stash.</source>
        <translation>Aucune modification à remiser.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+12"/>
        <source>Stash</source>
        <translation>Remise</translation>
    </message>
    <message>
        <location line="-5"/>
        <source>Put your changes aside; your files match the last commit now. Pop the stash to bring them back.</source>
        <translation>Vos modifications ont été mises de côté&#x202f;; vos fichiers correspondent maintenant au dernier commit. Réappliquez la remise pour les récupérer.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Your changes were put in a stash before git stopped. Undo brings them back.</source>
        <translation>Vos modifications ont été placées dans une remise avant l&apos;arrêt de git. Annuler les restaure.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Bring the stashed changes back (pop).</source>
        <translation>Récupérer les modifications remisées (pop).</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Pop stash %1 (bring back)</source>
        <translation>Réappliquer la remise %1 (pop)</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+54"/>
        <location filename="../src/git_engine_extra.cpp" line="-139"/>
        <source>There is no stash %1.</source>
        <translation>Il n&apos;existe aucune remise %1.</translation>
    </message>
    <message>
        <location line="-37"/>
        <source>Pop stash</source>
        <translation>Réappliquer la remise</translation>
    </message>
    <message>
        <location line="+2"/>
        <location filename="../src/git_engine_extra.cpp" line="+25"/>
        <source>The stash conflicts with your files. It is still kept. Fix the conflicts or Undo to go back.</source>
        <translation>La remise entre en conflit avec vos fichiers. Elle est conservée. Corrigez les conflits ou utilisez Annuler pour revenir en arrière.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Put your files back as before the pop.</source>
        <translation>Remettre vos fichiers dans leur état d&apos;avant le pop.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Brought the stashed changes back into your files and removed the stash.</source>
        <translation>Les modifications remisées ont été réappliquées à vos fichiers et la remise supprimée.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Put the changes back into the stash.</source>
        <translation>Remettre les modifications dans la remise.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Delete stash %1</source>
        <translation>Supprimer la remise %1</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Delete stash</source>
        <translation>Supprimer la remise</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Deleted the stash &quot;%1&quot;. A copy is kept for Undo.</source>
        <translation>Remise «&#xa0;%1&#xa0;» supprimée. Une copie est conservée pour Annuler.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Put the stash back.</source>
        <translation>Restaurer la remise.</translation>
    </message>
    <message numerus="yes">
        <location line="+39"/>
        <source>%n file(s) have conflicts. Pick a side for each (or edit it), mark it resolved, then Continue. Or Abort, or Undo.</source>
        <translation>
            <numerusform>%n fichier est en conflit. Choisissez une version (ou modifiez-le), marquez-le comme résolu, puis Continuer. Ou Interrompre, ou Annuler.</numerusform>
            <numerusform>%n fichiers sont en conflit. Choisissez une version pour chacun (ou modifiez-le), marquez-le comme résolu, puis Continuer. Ou Interrompre, ou Annuler.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Abort and go back to how things were before.</source>
        <translation>Interrompre et revenir à l&apos;état d&apos;avant.</translation>
    </message>
    <message>
        <location line="+9"/>
        <location filename="../src/git_engine_extra.cpp" line="+68"/>
        <source>Already up to date; nothing changed.</source>
        <translation>Déjà à jour&#x202f;; rien n&apos;a changé.</translation>
    </message>
    <message>
        <location line="+9"/>
        <location filename="../src/git_engine_extra.cpp" line="+13"/>
        <source>Move %1 back to %2 (your uncommitted work is kept).</source>
        <translation>Ramener %1 sur %2 (votre travail non validé est conservé).</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Merge %1 into the current branch</source>
        <translation>Fusionner %1 dans la branche actuelle</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Unknown branch or commit %1.</source>
        <translation>Branche ou commit inconnu&#xa0;: %1.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Merge</source>
        <translation>Fusion</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Brought the changes from %1 into this branch.</source>
        <translation>Les modifications de %1 ont été intégrées à cette branche.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Revert %1 (undo it with a new commit)</source>
        <translation>Inverser %1 (l&apos;annuler par un nouveau commit)</translation>
    </message>
    <message>
        <location line="+12"/>
        <location filename="../src/git_engine_undo.cpp" line="-487"/>
        <source>Revert</source>
        <translation>Inversion</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Made a new commit that undoes %1. History is kept, so this is safe even after a push.</source>
        <translation>Nouveau commit créé qui annule %1. L&apos;historique est conservé&#xa0;: c&apos;est donc sûr même après un push.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Copy commit %1 here (cherry-pick)</source>
        <translation>Copier le commit %1 ici (cherry-pick)</translation>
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
        <translation>Les modifications de %1 ont été copiées sur cette branche dans un nouveau commit.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Resolve %1 (keep %2)</source>
        <translation>Résoudre %1 (garder %2)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Choose ours or theirs.</source>
        <translation>Choisissez notre version ou la leur.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>%1 has no conflict.</source>
        <translation>%1 n&apos;a aucun conflit.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Couldn&apos;t save a safety copy of %1 first, so nothing changed: %2</source>
        <translation>Impossible d&apos;enregistrer d&apos;abord une copie de sécurité de %1, donc rien n&apos;a changé&#xa0;: %2</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Resolving %1</source>
        <translation>Résolution de %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Kept your version of %1 and marked it resolved.</source>
        <translation>Votre version de %1 a été conservée et marquée comme résolue.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Took the incoming version of %1 and marked it resolved.</source>
        <translation>La version entrante de %1 a été prise et marquée comme résolue.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Put the conflict back in %1, with the file as it was.</source>
        <translation>Rétablir le conflit dans %1, avec le fichier tel qu&apos;il était.</translation>
    </message>
    <message numerus="yes">
        <location line="+7"/>
        <source>Mark %n file(s) resolved</source>
        <translation>
            <numerusform>Marquer %n fichier comme résolu</numerusform>
            <numerusform>Marquer %n fichiers comme résolus</numerusform>
        </translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Marking resolved</source>
        <translation>Marquage comme résolu</translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>Marked %n file(s) as resolved with their current content.</source>
        <translation>
            <numerusform>%n fichier marqué comme résolu avec son contenu actuel.</numerusform>
            <numerusform>%n fichiers marqués comme résolus avec leur contenu actuel.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Mark them as conflicted again; their content stays as it is.</source>
        <translation>Les marquer de nouveau comme en conflit&#x202f;; leur contenu reste tel quel.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Create tag %1</source>
        <translation>Créer l&apos;étiquette %1</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&quot;%1&quot; can&apos;t be a tag name.</source>
        <translation>«&#xa0;%1&#xa0;» ne peut pas être un nom d&apos;étiquette.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Tag %1 already exists.</source>
        <translation>L&apos;étiquette %1 existe déjà.</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Creating tag %1</source>
        <translation>Création de l&apos;étiquette %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Labelled %1 as %2.</source>
        <translation>%1 étiqueté comme %2.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Delete tag %1 again.</source>
        <translation>Supprimer de nouveau l&apos;étiquette %1.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Delete tag %1</source>
        <translation>Supprimer l&apos;étiquette %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>There is no tag %1.</source>
        <translation>Il n&apos;existe aucune étiquette %1.</translation>
    </message>
    <message>
        <location line="+6"/>
        <location filename="../src/git_engine_undo.cpp" line="-185"/>
        <source>Deleting tag %1</source>
        <translation>Suppression de l&apos;étiquette %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Deleted tag %1 on this computer.</source>
        <translation>Étiquette %1 supprimée sur cet ordinateur.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Bring tag %1 back.</source>
        <translation>Restaurer l&apos;étiquette %1.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Push tag %1 to %2</source>
        <translation>Envoyer l&apos;étiquette %1 vers %2</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Unknown remote or tag.</source>
        <translation>Dépôt distant ou étiquette inconnus.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Pushing tag %1</source>
        <translation>Envoi de l&apos;étiquette %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Uploaded tag %1 to %2.</source>
        <translation>Étiquette %1 envoyée vers %2.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Delete tag %1 from %2.</source>
        <translation>Supprimer l&apos;étiquette %1 de %2.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Delete the tag from the server</source>
        <translation>Supprimer l&apos;étiquette du serveur</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Others may already have downloaded it.</source>
        <translation>D&apos;autres l&apos;ont peut-être déjà téléchargée.</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Add server %1</source>
        <translation>Ajouter le serveur %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Use a simple name (like origin) and the repository&apos;s address.</source>
        <translation>Utilisez un nom simple (comme origin) et l&apos;adresse du dépôt.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Adding server %1</source>
        <translation>Ajout du serveur %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>A server named %1 already exists.</source>
        <translation>Un serveur nommé %1 existe déjà.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>This repository now knows the server %1 as &quot;%2&quot;. Fetch or Push to use it.</source>
        <translation>Ce dépôt connaît désormais le serveur %1 sous le nom «&#xa0;%2&#xa0;». Faites un fetch ou un push pour l&apos;utiliser.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Remove server %1 again.</source>
        <translation>Retirer de nouveau le serveur %1.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Remove server %1</source>
        <translation>Retirer le serveur %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Unknown server %1.</source>
        <translation>Serveur inconnu&#xa0;: %1.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>There is no server named %1.</source>
        <translation>Il n&apos;existe aucun serveur nommé %1.</translation>
    </message>
    <message>
        <location line="+51"/>
        <location filename="../src/git_engine_undo.cpp" line="+29"/>
        <source>Removing server %1</source>
        <translation>Retrait du serveur %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>This repository no longer knows the server %1. Nothing on the server changed.</source>
        <translation>Ce dépôt ne connaît plus le serveur %1. Rien n&apos;a changé sur le serveur.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Add server %1 back as it was.</source>
        <translation>Rajouter le serveur %1 tel qu&apos;il était.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Rename server %1 to %2</source>
        <translation>Renommer le serveur %1 en %2</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Use a simple name like origin.</source>
        <translation>Utilisez un nom simple comme origin.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Renaming server %1</source>
        <translation>Renommage du serveur %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Server %1 is now called %2.</source>
        <translation>Le serveur %1 s&apos;appelle désormais %2.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Rename server %1 back to %2.</source>
        <translation>Renommer le serveur %1 à nouveau en %2.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Change the address of %1</source>
        <translation>Modifier l&apos;adresse de %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Enter the repository&apos;s address.</source>
        <translation>Saisissez l&apos;adresse du dépôt.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Changing the address of %1</source>
        <translation>Modification de l&apos;adresse de %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>%1 now points to %2.</source>
        <translation>%1 pointe désormais vers %2.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Point %1 back to %2.</source>
        <translation>Faire de nouveau pointer %1 vers %2.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Fetch (Check the server for news)</source>
        <translation>Fetch (vérifier les nouveautés du serveur)</translation>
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
        <translation>Les nouveautés des serveurs ont été téléchargées. Vos fichiers et branches n&apos;ont pas changé&#x202f;; faites un Pull pour intégrer les modifications.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Fetch only downloads; nothing of yours changed.</source>
        <translation>Le fetch ne fait que télécharger&#x202f;; rien de votre côté n&apos;a changé.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Pull (Get latest)</source>
        <translation>Pull (mettre à jour)</translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+174"/>
        <location filename="../src/git_engine_extra.cpp" line="-57"/>
        <source>Unknown server or branch.</source>
        <translation>Serveur ou branche inconnus.</translation>
    </message>
    <message>
        <location line="-169"/>
        <location line="+47"/>
        <location filename="../src/git_engine_extra.cpp" line="+6"/>
        <source>You&apos;re not on a branch. Switch to a branch first.</source>
        <translation>Vous n&apos;êtes sur aucune branche. Basculez d&apos;abord sur une branche.</translation>
    </message>
    <message>
        <location line="-31"/>
        <location filename="../src/git_engine_extra.cpp" line="+19"/>
        <source>This branch isn&apos;t linked to a server branch yet. Push it with &quot;link to server&quot; first, or choose the server and branch to pull.</source>
        <translation>Cette branche n&apos;est encore liée à aucune branche du serveur. Faites-en d&apos;abord un push avec «&#xa0;lier au serveur&#xa0;», ou choisissez le serveur et la branche à récupérer.</translation>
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
        <translation>Les dernières modifications du serveur ont été récupérées et fusionnées dans votre branche.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Push (Upload)</source>
        <translation>Push (envoyer)</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>There is no local branch %1 (make a commit first).</source>
        <translation>Il n&apos;existe aucune branche locale %1 (faites d&apos;abord un commit).</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Add a server first (Connect a host), then push.</source>
        <translation>Ajoutez d&apos;abord un serveur (Connecter un hébergeur), puis faites le push.</translation>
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
        <translation>Le serveur avait déjà tout&#x202f;; rien n&apos;a été envoyé.</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Uploaded branch %1 to %2 as a new branch there.</source>
        <translation>Branche %1 envoyée vers %2 en tant que nouvelle branche.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Uploaded your new commits on %1 to %2 (%3 to %4).</source>
        <translation>Vos nouveaux commits de %1 ont été envoyés vers %2 (de %3 à %4).</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>A push can&apos;t be taken back silently. Choose Revert and push (safe), or move the server back.</source>
        <translation>Un push ne peut pas être annulé discrètement. Choisissez Inverser et envoyer (sûr), ou ramenez le serveur en arrière.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Revert and push (safe)</source>
        <translation>Inverser et envoyer (sûr)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Makes new commits that undo the uploaded ones and uploads them. History is kept, so nobody&apos;s copy breaks.</source>
        <translation>Crée de nouveaux commits qui annulent ceux envoyés et les envoie. L&apos;historique est conservé&#xa0;: la copie de personne n&apos;est cassée.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Delete the branch from the server</source>
        <translation>Supprimer la branche du serveur</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Move the server back</source>
        <translation>Ramener le serveur en arrière</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Deletes %1 on %2. Anyone who already downloaded it keeps a copy.</source>
        <translation>Supprime %1 sur %2. Ceux qui l&apos;ont déjà téléchargée en gardent une copie.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Moves %1 on %2 back to %3 with --force-with-lease. Anyone who already downloaded the new commits will have problems; use only if nobody else uses this branch.</source>
        <translation>Ramène %1 sur %2 à %3 avec --force-with-lease. Ceux qui ont déjà téléchargé les nouveaux commits auront des problèmes&#x202f;; à utiliser uniquement si personne d&apos;autre n&apos;utilise cette branche.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Delete %1 from server %2</source>
        <translation>Supprimer %1 du serveur %2</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Deleting %1 from the server</source>
        <translation>Suppression de %1 du serveur</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Deleted branch %1 on %2.</source>
        <translation>Branche %1 supprimée sur %2.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Notepatra had no copy of that branch (fetch first next time), so it can&apos;t be put back.</source>
        <translation>Notepatra n&apos;avait aucune copie de cette branche (faites d&apos;abord un fetch la prochaine fois), elle ne peut donc pas être restaurée.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Upload branch %1 to %2 again at %3.</source>
        <translation>Renvoyer la branche %1 vers %2 sur %3.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Clone %1</source>
        <translation>Cloner %1</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Choose a repository address and an empty or new folder.</source>
        <translation>Choisissez une adresse de dépôt et un dossier vide ou nouveau.</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Clone</source>
        <translation>Clonage</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Downloaded the repository into %1.</source>
        <translation>Dépôt téléchargé dans %1.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>To undo a clone, delete the folder %1.</source>
        <translation>Pour annuler un clonage, supprimez le dossier %1.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Turn on versions for this folder (git init)</source>
        <translation>Activer les versions pour ce dossier (git init)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Choose an existing folder.</source>
        <translation>Choisissez un dossier existant.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Versions are already on for this folder.</source>
        <translation>Les versions sont déjà activées pour ce dossier.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Turning on versions</source>
        <translation>Activation des versions</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>This folder now keeps versions. Nothing is saved yet: save a version to start the timeline.</source>
        <translation>Ce dossier conserve désormais des versions. Rien n&apos;est encore enregistré&#xa0;: enregistrez une version pour démarrer la chronologie.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>To turn versions off again, delete the hidden .git folder in %1.</source>
        <translation>Pour désactiver de nouveau les versions, supprimez le dossier caché .git dans %1.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Set your name and email</source>
        <translation>Définir votre nom et votre e-mail</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Enter your name and an email address.</source>
        <translation>Saisissez votre nom et une adresse e-mail.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Setting your identity</source>
        <translation>Définition de votre identité</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Your commits will be signed as %1 &lt;%2&gt;.</source>
        <translation>Vos commits seront signés %1 &lt;%2&gt;.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Put back the previous name and email.</source>
        <translation>Rétablir le nom et l&apos;e-mail précédents.</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>Remember me (sign-in)</source>
        <translation>Se souvenir de moi (connexion)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Setting up sign-in</source>
        <translation>Configuration de la connexion</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Git will remember your sign-in in memory for an hour. No keychain helper was found on this computer; nothing is written to disk.</source>
        <translation>Git mémorisera votre connexion en mémoire pendant une heure. Aucun assistant de trousseau n&apos;a été trouvé sur cet ordinateur&#x202f;; rien n&apos;est écrit sur le disque.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Git will remember your sign-in in this computer&apos;s keychain (%1). Notepatra never stores passwords or tokens itself.</source>
        <translation>Git mémorisera votre connexion dans le trousseau de cet ordinateur (%1). Notepatra ne stocke jamais lui-même de mots de passe ni de jetons.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Put back the previous sign-in setting.</source>
        <translation>Rétablir le réglage de connexion précédent.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Save sign-in in keychain</source>
        <translation>Enregistrer la connexion dans le trousseau</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Couldn&apos;t save your sign-in to this computer&apos;s keychain. Your token is still remembered in memory until you quit Notepatra.</source>
        <translation>Impossible d&apos;enregistrer votre connexion dans le trousseau de cet ordinateur. Votre jeton reste mémorisé en mémoire jusqu&apos;à la fermeture de Notepatra.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Git saved your sign-in for %1 in this computer&apos;s keychain. Notepatra never stores passwords or tokens itself.</source>
        <translation>Git a enregistré votre connexion pour %1 dans le trousseau de cet ordinateur. Notepatra ne stocke jamais de mots de passe ni de jetons.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Let ssh choose the SSH key</source>
        <translation>Laisser ssh choisir la clé SSH</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Use the SSH key %1</source>
        <translation>Utiliser la clé SSH %1</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>%1 isn&apos;t an SSH private key.</source>
        <translation>%1 n&apos;est pas une clé privée SSH.</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>Choosing the SSH key</source>
        <translation>Choix de la clé SSH</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>ssh chooses the key again for this repository: ssh-agent, ~/.ssh/config, then the usual key files.</source>
        <translation>ssh choisit à nouveau la clé pour ce dépôt&#xa0;: ssh-agent, ~/.ssh/config, puis les fichiers de clé habituels.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>This repository signs in to servers with the SSH key %1, in Notepatra and in your terminal. If the key has a passphrase, Notepatra asks for it when it connects.</source>
        <translation>Ce dépôt se connecte aux serveurs avec la clé SSH %1, dans Notepatra et dans votre terminal. Si la clé a une phrase de passe, Notepatra la demande au moment de se connecter.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Put back the previous SSH key setting.</source>
        <translation>Rétablir le réglage de clé SSH précédent.</translation>
    </message>
    <message>
        <location filename="../src/git_engine_extra.cpp" line="-94"/>
        <source>Apply stash %1 (keep it)</source>
        <translation>Appliquer la remise %1 (la garder)</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Put your files back as before the apply (the stash stays in the list).</source>
        <translation>Remettre vos fichiers dans leur état d&apos;avant l&apos;application (la remise reste dans la liste).</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Apply stash</source>
        <translation>Appliquer la remise</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Brought the stashed changes back into your files. The stash is still in the list.</source>
        <translation>Les modifications remisées ont été réappliquées à vos fichiers. La remise est toujours dans la liste.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Pull (Get latest, fast-forward only)</source>
        <translation>Pull (mettre à jour, avance rapide uniquement)</translation>
    </message>
    <message>
        <location line="+38"/>
        <source>Your branch and the server&apos;s branch have both moved on, so a fast-forward isn&apos;t possible. Nothing changed. Pull with a merge to combine them.</source>
        <translation>Votre branche et celle du serveur ont toutes deux avancé&#xa0;: une avance rapide n&apos;est donc pas possible. Rien n&apos;a changé. Faites un Pull avec fusion pour les combiner.</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Moved %1 forward to the server&apos;s latest commit.</source>
        <translation>%1 avancée jusqu&apos;au dernier commit du serveur.</translation>
    </message>
    <message>
        <location line="+27"/>
        <location filename="../src/git_engine_undo.cpp" line="+295"/>
        <source>Switch to a branch first.</source>
        <translation>Basculez d&apos;abord sur une branche.</translation>
    </message>
    <message>
        <location line="+5"/>
        <location filename="../src/git_engine_undo.cpp" line="+9"/>
        <source>Select the commits to change.</source>
        <translation>Sélectionnez les commits à modifier.</translation>
    </message>
    <message>
        <location line="+34"/>
        <location filename="../src/git_engine_undo.cpp" line="+23"/>
        <source>Select a continuous run of commits that ends with the newest one.</source>
        <translation>Sélectionnez une suite continue de commits se terminant par le plus récent.</translation>
    </message>
    <message>
        <location line="+14"/>
        <location filename="../src/git_engine_undo.cpp" line="+14"/>
        <source>These commits include a merge. Rewriting merges isn&apos;t supported; pick newer commits.</source>
        <translation>Ces commits comprennent une fusion. La réécriture des fusions n&apos;est pas prise en charge&#x202f;; choisissez des commits plus récents.</translation>
    </message>
    <message>
        <location line="+28"/>
        <location filename="../src/git_engine_undo.cpp" line="+62"/>
        <source>A squashed commit needs a kept commit before it to join.</source>
        <translation>Un commit combiné a besoin d&apos;un commit conservé avant lui auquel se joindre.</translation>
    </message>
    <message>
        <location line="+9"/>
        <location filename="../src/git_engine_undo.cpp" line="+12"/>
        <source>Write the new message for %1.</source>
        <translation>Écrivez le nouveau message pour %1.</translation>
    </message>
    <message>
        <location line="+8"/>
        <location filename="../src/git_engine_undo.cpp" line="+10"/>
        <source>The very first commit can&apos;t be split.</source>
        <translation>Le tout premier commit ne peut pas être scindé.</translation>
    </message>
    <message>
        <location line="+20"/>
        <location filename="../src/git_engine_undo.cpp" line="+20"/>
        <source>At least one commit must stay.</source>
        <translation>Au moins un commit doit rester.</translation>
    </message>
    <message numerus="yes">
        <location line="+21"/>
        <source>%n commit(s) after the rewrite.</source>
        <translation>
            <numerusform>%n commit après la réécriture.</numerusform>
            <numerusform>%n commits après la réécriture.</numerusform>
        </translation>
    </message>
    <message>
        <location filename="../src/git_engine_undo.cpp" line="-1447"/>
        <source>The previous branch had no commits yet, so Notepatra can&apos;t switch back to it.</source>
        <translation>La branche précédente n&apos;avait encore aucun commit&#xa0;: Notepatra ne peut donc pas y revenir.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Switching back</source>
        <translation>Retour en cours</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Already back at %1.</source>
        <translation>Déjà revenu sur %1.</translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+250"/>
        <source>Switch back to %1 first, then Undo.</source>
        <translation>Revenez d&apos;abord sur %1, puis Annuler.</translation>
    </message>
    <message>
        <location line="-245"/>
        <source>The branch has moved since (newer commits). Undo the newer actions first.</source>
        <translation>La branche a bougé depuis (commits plus récents). Annulez d&apos;abord les actions plus récentes.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>These commits are already on the server, so they can&apos;t be taken back quietly. Use Revert instead.</source>
        <translation>Ces commits sont déjà sur le serveur&#xa0;: ils ne peuvent donc pas être retirés discrètement. Utilisez plutôt Inverser.</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Moving back</source>
        <translation>Retour en arrière</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Moved back, but couldn&apos;t put your staged changes back: %1</source>
        <translation>Retour effectué, mais impossible de rétablir vos modifications indexées&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Moved %1 back to %2. Uncommitted work was kept.</source>
        <translation>%1 ramenée sur %2. Le travail non validé a été conservé.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Restoring settings</source>
        <translation>Restauration des réglages</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Put the previous settings back.</source>
        <translation>Rétablir les réglages précédents.</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Putting the staged changes back</source>
        <translation>Rétablissement des modifications indexées</translation>
    </message>
    <message>
        <location line="+45"/>
        <source>History is back, but some of your changes couldn&apos;t be put back from the safety copy (%1): %2</source>
        <translation>L&apos;historique est rétabli, mais certaines de vos modifications n&apos;ont pas pu être restaurées depuis la copie de sécurité (%1)&#xa0;: %2</translation>
    </message>
    <message numerus="yes">
        <location line="+14"/>
        <source>%n file(s) have conflicts. Fix them, mark them resolved, then Continue. Or Abort / Undo to go back.</source>
        <translation>
            <numerusform>%n fichier est en conflit. Corrigez-le, marquez-le comme résolu, puis Continuer. Ou Interrompre / Annuler pour revenir en arrière.</numerusform>
            <numerusform>%n fichiers sont en conflit. Corrigez-les, marquez-les comme résolus, puis Continuer. Ou Interrompre / Annuler pour revenir en arrière.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Stopped at %1 so you can split it: its changes are now unstaged. Stage and commit them in parts, then Continue.</source>
        <translation>Arrêt sur %1 pour que vous puissiez le scinder&#xa0;: ses modifications sont maintenant désindexées. Indexez-les et validez-les par parties, puis Continuer.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>The rewrite is paused. Continue when ready, or Abort.</source>
        <translation>La réécriture est en pause. Continuez quand vous êtes prêt, ou Interrompre.</translation>
    </message>
    <message>
        <location line="+36"/>
        <source>Choose how to undo this: %1.</source>
        <translation>Choisissez comment annuler ceci&#xa0;: %1.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>%1: %2 Confirm to go ahead.</source>
        <translation>%1&#xa0;: %2 Confirmez pour continuer.</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>An undo can&apos;t be undone from here; do the action again if you need it.</source>
        <translation>Une annulation ne peut pas être annulée d&apos;ici&#x202f;; refaites l&apos;action si vous en avez besoin.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>The branch has moved since this commit. Undo the newer actions first.</source>
        <translation>La branche a bougé depuis ce commit. Annulez d&apos;abord les actions plus récentes.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>This commit is already on the server, so it can&apos;t be taken back quietly. Use Revert to undo it with a new commit.</source>
        <translation>Ce commit est déjà sur le serveur&#xa0;: il ne peut donc pas être retiré discrètement. Utilisez Inverser pour l&apos;annuler par un nouveau commit.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Undo commit</source>
        <translation>Annuler le commit</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Took the commit back. Its changes are staged, so nothing is lost.</source>
        <translation>Commit retiré. Ses modifications sont indexées&#xa0;: rien n&apos;est perdu.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Putting the staging back</source>
        <translation>Rétablissement de l&apos;index</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+43"/>
        <source>Your files, staging and branch are back as they were before the restore.</source>
        <translation>Vos fichiers, l&apos;index et la branche ont retrouvé leur état d&apos;avant la restauration.</translation>
    </message>
    <message>
        <location line="-36"/>
        <source>Another %1 is in progress now, not the one this entry started. Finish or abort it first.</source>
        <translation>Une autre opération (%1) est en cours, pas celle lancée par cette entrée. Terminez-la ou interrompez-la d&apos;abord.</translation>
    </message>
    <message>
        <location line="+9"/>
        <location line="+921"/>
        <location line="+17"/>
        <source>Abort</source>
        <translation>Interrompre</translation>
    </message>
    <message>
        <location line="-915"/>
        <source>Going back before the saved version</source>
        <translation>Retour avant la version enregistrée</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Another rebase is in progress now, not this rewrite. Finish or abort it first.</source>
        <translation>Un autre rebasage est en cours, pas cette réécriture. Terminez-le ou interrompez-le d&apos;abord.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Abort the rewrite</source>
        <translation>Interrompre la réécriture</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Stopped the rewrite; history is as before.</source>
        <translation>Réécriture interrompue&#x202f;; l&apos;historique est comme avant.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>History is back as it was before the rewrite (%1).</source>
        <translation>L&apos;historique a retrouvé son état d&apos;avant la réécriture (%1).</translation>
    </message>
    <message>
        <location line="+12"/>
        <location line="+44"/>
        <source>Switched back, but couldn&apos;t restore your changes: %1</source>
        <translation>Retour effectué, mais impossible de restaurer vos modifications&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Switched back.</source>
        <translation>Retour effectué.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Branch %1 has new commits since; delete it yourself if you mean to.</source>
        <translation>La branche %1 a reçu de nouveaux commits depuis&#x202f;; supprimez-la vous-même si c&apos;est voulu.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Branch %1 is already gone.</source>
        <translation>La branche %1 n&apos;existe déjà plus.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Deleted branch %1 again.</source>
        <translation>Branche %1 de nouveau supprimée.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Renaming back</source>
        <translation>Renommage inverse</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Branch is called %1 again.</source>
        <translation>La branche s&apos;appelle de nouveau %1.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>A branch named %1 exists again, so it wasn&apos;t replaced.</source>
        <translation>Une branche nommée %1 existe de nouveau&#xa0;: elle n&apos;a donc pas été remplacée.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Branch %1 is back at %2.</source>
        <translation>La branche %1 est de retour sur %2.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Couldn&apos;t restore the staging area: %1</source>
        <translation>Impossible de restaurer l&apos;index&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The staging area is back as it was.</source>
        <translation>L&apos;index a retrouvé son état d&apos;avant.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>The branch has moved since. Switch back to the commit you were on (%1) first.</source>
        <translation>La branche a bougé depuis. Revenez d&apos;abord sur le commit où vous étiez (%1).</translation>
    </message>
    <message>
        <location line="+23"/>
        <location line="+158"/>
        <source>Couldn&apos;t restore the files: %1</source>
        <translation>Impossible de restaurer les fichiers&#xa0;: %1</translation>
    </message>
    <message>
        <location line="-155"/>
        <source>Brought the discarded changes back.</source>
        <translation>Les modifications abandonnées ont été restaurées.</translation>
    </message>
    <message>
        <location line="+14"/>
        <location line="+120"/>
        <source>The branch has moved since. Undo the newer actions first.</source>
        <translation>La branche a bougé depuis. Annulez d&apos;abord les actions plus récentes.</translation>
    </message>
    <message>
        <location line="-96"/>
        <source>Undo reset</source>
        <translation>Annuler la réinitialisation</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Moved back, but couldn&apos;t restore your changes: %1</source>
        <translation>Retour effectué, mais impossible de restaurer vos modifications&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The branch is back at %1.</source>
        <translation>La branche est de retour sur %1.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>That stash is gone, so there is nothing to bring back.</source>
        <translation>Cette remise n&apos;existe plus&#xa0;: il n&apos;y a donc rien à restaurer.</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Bringing the stash back</source>
        <translation>Restauration de la remise</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Your files were left as they were; the stash is still there.</source>
        <translation>Vos fichiers ont été laissés tels quels&#x202f;; la remise est toujours là.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Your files could not be put back (%1); the safety copy has them.</source>
        <translation>Vos fichiers n&apos;ont pas pu être rétablis (%1)&#x202f;; la copie de sécurité les contient.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Your stashed changes are back in your files, but not staged: what was staged no longer fits. A copy of the stash is kept (%1).</source>
        <translation>Vos modifications remisées sont de retour dans vos fichiers, mais non indexées&#xa0;: ce qui était indexé ne correspond plus. Une copie de la remise est conservée (%1).</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Your stashed changes are back in your files.</source>
        <translation>Vos modifications remisées sont de retour dans vos fichiers.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The stash had been removed from the list outside Notepatra; it was brought back from the copy Notepatra keeps.</source>
        <translation>La remise avait été retirée de la liste en dehors de Notepatra&#x202f;; elle a été restaurée à partir de la copie que conserve Notepatra.</translation>
    </message>
    <message>
        <location line="+15"/>
        <location line="+27"/>
        <source>Putting the stash back</source>
        <translation>Rétablissement de la remise</translation>
    </message>
    <message>
        <location line="-6"/>
        <source>The changes are back in the stash and your files are as before.</source>
        <translation>Les modifications sont de retour dans la remise et vos fichiers sont comme avant.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>The stash is back (at the top of the list).</source>
        <translation>La remise est de retour (en haut de la liste).</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The merge (or rebase, cherry-pick, revert) is finished, so the conflict can&apos;t come back.</source>
        <translation>La fusion (ou le rebasage, le cherry-pick, l&apos;inversion) est terminée&#xa0;: le conflit ne peut donc pas revenir.</translation>
    </message>
    <message>
        <location line="+49"/>
        <source>Putting the conflict back</source>
        <translation>Rétablissement du conflit</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Marked as conflicted again; the files are as you left them.</source>
        <translation>Marqués de nouveau comme en conflit&#x202f;; les fichiers sont tels que vous les avez laissés.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The conflict is back, with the file as it was before.</source>
        <translation>Le conflit est de retour, avec le fichier tel qu&apos;il était.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Tag %1 has changed since; it was left alone.</source>
        <translation>L&apos;étiquette %1 a changé depuis&#x202f;; elle n&apos;a pas été touchée.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Deleted tag %1 again.</source>
        <translation>Étiquette %1 de nouveau supprimée.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>A tag named %1 exists again, so it wasn&apos;t replaced.</source>
        <translation>Une étiquette nommée %1 existe de nouveau&#xa0;: elle n&apos;a donc pas été remplacée.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Tag %1 is back.</source>
        <translation>L&apos;étiquette %1 est de retour.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Deleting the tag from the server</source>
        <translation>Suppression de l&apos;étiquette du serveur</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Deleted tag %1 from %2.</source>
        <translation>Étiquette %1 supprimée de %2.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Server %1 is removed again.</source>
        <translation>Le serveur %1 est de nouveau retiré.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>A server named %1 exists again, so it was left alone.</source>
        <translation>Un serveur nommé %1 existe de nouveau&#xa0;: il n&apos;a donc pas été touché.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Adding server %1 back</source>
        <translation>Rajout du serveur %1</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Server %1 is back with its settings.</source>
        <translation>Le serveur %1 est de retour avec ses réglages.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Renaming the server back</source>
        <translation>Renommage inverse du serveur</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Server is called %1 again.</source>
        <translation>Le serveur s&apos;appelle de nouveau %1.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Restoring the address</source>
        <translation>Restauration de l&apos;adresse</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>%1 points to %2 again.</source>
        <translation>%1 pointe de nouveau vers %2.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Uploading the branch again</source>
        <translation>Nouvel envoi de la branche</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Branch %1 is back on %2.</source>
        <translation>La branche %1 est de retour sur %2.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Moving the server back</source>
        <translation>Retour en arrière du serveur</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Deleted %1 from %2.</source>
        <translation>%1 supprimé de %2.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>%1 on %2 is back at %3. Your local branch still has the commits; Reset it too if you want them gone here.</source>
        <translation>%1 sur %2 est de retour sur %3. Votre branche locale contient toujours les commits&#x202f;; réinitialisez-la aussi si vous voulez qu&apos;ils disparaissent ici.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Switch to %1 first, then Undo.</source>
        <translation>Basculez d&apos;abord sur %1, puis Annuler.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>The upload contains a merge, which can&apos;t be reverted in one step. Revert the merge commit from History instead.</source>
        <translation>L&apos;envoi contient une fusion, qui ne peut pas être inversée en une seule étape. Inversez plutôt le commit de fusion depuis l&apos;Historique.</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>You have unsaved changes in files the upload changed (%1). Commit (Save version), stash or discard them first, then Undo.</source>
        <translation>Vous avez des modifications non enregistrées dans des fichiers modifiés par l&apos;envoi (%1). Validez-les (Enregistrer une version), remisez-les ou abandonnez-les d&apos;abord, puis Annuler.</translation>
    </message>
    <message>
        <location line="+35"/>
        <source>The revert commits are made locally; push again when ready.</source>
        <translation>Les commits d&apos;inversion sont créés localement&#x202f;; refaites un push quand vous êtes prêt.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Made commits that undo the upload and pushed them. History is kept.</source>
        <translation>Des commits annulant l&apos;envoi ont été créés et envoyés. L&apos;historique est conservé.</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>%1 has moved again since; undo the newer actions first.</source>
        <translation>%1 a de nouveau bougé depuis&#x202f;; annulez d&apos;abord les actions plus récentes.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>%1 has commits that are already on the server. Use Revert instead.</source>
        <translation>%1 contient des commits déjà présents sur le serveur. Utilisez plutôt Inverser.</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Restoring %1</source>
        <translation>Restauration de %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Branches and tags are back as they were before the command.</source>
        <translation>Les branches et les étiquettes ont retrouvé leur état d&apos;avant la commande.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Unknown undo kind %1.</source>
        <translation>Type d&apos;annulation inconnu&#xa0;: %1.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Undo: %1</source>
        <translation>Annuler&#xa0;: %1</translation>
    </message>
    <message numerus="yes">
        <location line="+48"/>
        <source>%n file(s) you had deleted are back and were kept, as they have changed since or couldn&apos;t be removed: %1</source>
        <translation>
            <numerusform>%n fichier que vous aviez supprimé est revenu et a été conservé, car il a changé depuis ou n&apos;a pas pu être retiré&#xa0;: %1</numerusform>
            <numerusform>%n fichiers que vous aviez supprimés sont revenus et ont été conservés, car ils ont changé depuis ou n&apos;ont pas pu être retirés&#xa0;: %1</numerusform>
        </translation>
    </message>
    <message>
        <location line="+18"/>
        <location line="+65"/>
        <source>Continue</source>
        <translation>Continuer</translation>
    </message>
    <message>
        <location line="-60"/>
        <location line="+129"/>
        <source>Nothing is in progress.</source>
        <translation>Rien n&apos;est en cours.</translation>
    </message>
    <message numerus="yes">
        <location line="-102"/>
        <source>%n file(s) still have conflicts. Resolve them first.</source>
        <translation>
            <numerusform>%n fichier est encore en conflit. Résolvez-le d&apos;abord.</numerusform>
            <numerusform>%n fichiers sont encore en conflit. Résolvez-les d&apos;abord.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+51"/>
        <source>Abort and go back to how things were.</source>
        <translation>Interrompre et revenir à l&apos;état initial.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Finished. %1 is at %2.</source>
        <translation>Terminé. %1 est sur %2.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>This was started outside Notepatra, so the starting point isn&apos;t known.</source>
        <translation>Cela a été lancé en dehors de Notepatra&#xa0;: le point de départ est donc inconnu.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Go back to %1, before it all started.</source>
        <translation>Revenir à %1, avant que tout ne commence.</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>Stopped and went back to how things were before.</source>
        <translation>Interrompu et revenu à l&apos;état d&apos;avant.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>An abort can&apos;t be undone, but a safety copy of your files was saved (%1).</source>
        <translation>Une interruption ne peut pas être annulée, mais une copie de sécurité de vos fichiers a été enregistrée (%1).</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>nothing to save</source>
        <translation>rien à enregistrer</translation>
    </message>
    <message numerus="yes">
        <location line="+10"/>
        <source>Rewrite history (%n commit(s))</source>
        <translation>
            <numerusform>Réécrire l&apos;historique (%n commit)</numerusform>
            <numerusform>Réécrire l&apos;historique (%n commits)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+58"/>
        <source>%n of these commits are already on the server. Rewriting them changes history that others may have. Use Revert instead, or confirm to rewrite (you&apos;ll need to push with force-with-lease afterwards).</source>
        <translation>
            <numerusform>%n de ces commits est déjà sur le serveur. Le réécrire modifie un historique que d&apos;autres ont peut-être. Utilisez plutôt Inverser, ou confirmez la réécriture (vous devrez ensuite faire un push avec force-with-lease).</numerusform>
            <numerusform>%n de ces commits sont déjà sur le serveur. Les réécrire modifie un historique que d&apos;autres ont peut-être. Utilisez plutôt Inverser, ou confirmez la réécriture (vous devrez ensuite faire un push avec force-with-lease).</numerusform>
        </translation>
    </message>
    <message>
        <location line="+88"/>
        <location line="+15"/>
        <source>Couldn&apos;t prepare the rewrite: %1</source>
        <translation>Impossible de préparer la réécriture&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>Put history back as it was before the rewrite (%1).</source>
        <translation>Rétablir l&apos;historique tel qu&apos;il était avant la réécriture (%1).</translation>
    </message>
    <message>
        <location line="+15"/>
        <location line="+33"/>
        <location line="+21"/>
        <source>Rewrite</source>
        <translation>Réécriture</translation>
    </message>
    <message>
        <location line="-52"/>
        <location line="+56"/>
        <source>The rewrite didn&apos;t start; nothing changed.</source>
        <translation>La réécriture n&apos;a pas démarré&#x202f;; rien n&apos;a changé.</translation>
    </message>
    <message>
        <location line="-42"/>
        <source>Your uncommitted changes are safe in the newest stash entry; apply it to get them back.</source>
        <translation>Vos modifications non validées sont en sécurité dans la remise la plus récente&#x202f;; appliquez-la pour les récupérer.</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>The rewrite couldn&apos;t go through, so everything is back as it was.</source>
        <translation>La réécriture n&apos;a pas pu aboutir&#xa0;: tout est donc revenu comme avant.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The rewrite was taken back; nothing changed.</source>
        <translation>La réécriture a été annulée&#x202f;; rien n&apos;a changé.</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Rewrote the history of %1. These commits were on the server, so push with force-with-lease to update it. Undo restores the old history.</source>
        <translation>L&apos;historique de %1 a été réécrit. Ces commits étaient sur le serveur&#xa0;: faites un push avec force-with-lease pour le mettre à jour. Annuler restaure l&apos;ancien historique.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Rewrote the history of %1. Undo restores the old history.</source>
        <translation>L&apos;historique de %1 a été réécrit. Annuler restaure l&apos;ancien historique.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Rewrote history, but your uncommitted changes conflicted when put back. They are safe in the stash.</source>
        <translation>L&apos;historique a été réécrit, mais vos modifications non validées sont entrées en conflit lors de leur rétablissement. Elles sont en sécurité dans la remise.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Switched from %1 to %2.</source>
        <translation>Passage de %1 à %2.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Created tag %1.</source>
        <translation>Étiquette %1 créée.</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Created branch %1.</source>
        <translation>Branche %1 créée.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Deleted tag %1.</source>
        <translation>Étiquette %1 supprimée.</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Deleted branch %1.</source>
        <translation>Branche %1 supprimée.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Moved %1 from %2 to %3.</source>
        <translation>%1 déplacé de %2 à %3.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Ran in terminal: %1</source>
        <translation>Exécuté dans le terminal&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Interrupted: %1</source>
        <translation>Interrompu&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Notepatra couldn&apos;t see the repository before and after.</source>
        <translation>Notepatra n&apos;a pas pu voir le dépôt avant et après.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>This command didn&apos;t move any branch or tag, so there is nothing Notepatra can undo for it. File changes are in Changes.</source>
        <translation>Cette commande n&apos;a déplacé aucune branche ni étiquette&#xa0;: Notepatra ne peut donc rien annuler pour elle. Les modifications de fichiers sont dans Modifications.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Put branches and tags back as they were before the command.</source>
        <translation>Rétablir les branches et les étiquettes telles qu&apos;elles étaient avant la commande.</translation>
    </message>
</context>
<context>
    <name>GitHistoryModel</name>
    <message>
        <location filename="../src/git_history_model.cpp" line="+290"/>
        <source>Message</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Message</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Author</source>
        <translation>Auteur</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Date</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Date</translation>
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
        <translation>Cet ordinateur</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Git server</source>
        <translation>Serveur Git</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>a folder on this computer</source>
        <translation>un dossier de cet ordinateur</translation>
    </message>
</context>
<context>
    <name>GitHttpAuthDialog</name>
    <message>
        <location filename="../src/gittool_dialogs.cpp" line="+577"/>
        <source>Sign in to %1</source>
        <translation>Se connecter à %1</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Git server</source>
        <translation>Serveur Git</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Enter your user name and personal access token (or password) for %1.</source>
        <translation>Saisissez votre nom d&apos;utilisateur et votre jeton d&apos;accès personnel (ou mot de passe) pour %1.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Enter your user name and personal access token (or password) for %1 (%2).</source>
        <translation>Saisissez votre nom d&apos;utilisateur et votre jeton d&apos;accès personnel (ou mot de passe) pour %1 (%2).</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>User name</source>
        <translation>Nom d&apos;utilisateur</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>optional (%1)</source>
        <translation>facultatif (%1)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>User name:</source>
        <translation>Nom d&apos;utilisateur :</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Access token or password</source>
        <translation>Jeton d&apos;accès ou mot de passe</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Personal access token or password</source>
        <translation>Jeton d&apos;accès personnel ou mot de passe</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show</source>
        <translation>Afficher</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show the token as you type it.</source>
        <translation>Afficher le jeton pendant la saisie.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Access token:</source>
        <translation>Jeton d&apos;accès :</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Open %1&apos;s Access Tokens page</source>
        <translation>Ouvrir la page des jetons d&apos;accès de %1</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Remember it until I quit Notepatra (kept in memory only, never saved)</source>
        <translation>Mémoriser jusqu&apos;à la fermeture de Notepatra (en mémoire uniquement, jamais enregistré)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Fetch, Pull and Push won&apos;t ask again until you quit. Quitting forgets it.</source>
        <translation>Fetch, Pull et Push ne le redemanderont pas jusqu&apos;à la fermeture. Quitter l&apos;efface.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Save in this computer&apos;s keychain (git credential manager)</source>
        <translation>Enregistrer dans le trousseau de cet ordinateur (gestionnaire d&apos;identifiants git)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Hands the token to your system&apos;s git credential manager after sign-in succeeds. Notepatra never writes tokens to disk itself.</source>
        <translation>Transmet le jeton au gestionnaire d&apos;identifiants git de votre système après connexion. Notepatra n&apos;écrit jamais de jetons sur le disque.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Cancel</source>
        <translation>Annuler</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Don&apos;t sign in: this connection fails.</source>
        <translation>Ne pas se connecter : cette connexion échoue.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sign in</source>
        <translation>Se connecter</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Hand this user name and token to git for this connection.</source>
        <translation>Transmettre ce nom d&apos;utilisateur et ce jeton à git pour cette connexion.</translation>
    </message>
    <message>
        <location line="+33"/>
        <source>Paste your personal access token (or type your password).</source>
        <translation>Collez votre jeton d&apos;accès personnel (ou tapez votre mot de passe).</translation>
    </message>
</context>
<context>
    <name>GitMergeDialog</name>
    <message>
        <location line="+474"/>
        <source>Couldn&apos;t see what %1 brings in: %2</source>
        <translation>Impossible de voir ce que %1 apporte&#xa0;: %2</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Nothing to bring in: %1 already has everything in %2.</source>
        <translation>Rien à intégrer&#xa0;: %1 contient déjà tout ce qui est dans %2.</translation>
    </message>
    <message numerus="yes">
        <location line="+9"/>
        <source>This brings in more than %n commit(s), the newest first:</source>
        <translation>
            <numerusform>Cela intègre plus de %n commit, les plus récents en premier&#xa0;:</numerusform>
            <numerusform>Cela intègre plus de %n commits, les plus récents en premier&#xa0;:</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>This brings in %n commit(s):</source>
        <translation>
            <numerusform>Cela intègre %n commit&#xa0;:</numerusform>
            <numerusform>Cela intègre %n commits&#xa0;:</numerusform>
        </translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Merge a branch</source>
        <translation>Fusionner une branche</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Bring changes into &lt;b&gt;%1&lt;/b&gt; from:</source>
        <translation>Intégrer dans &lt;b&gt;%1&lt;/b&gt; les modifications de&#xa0;:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Branch to merge</source>
        <translation>Branche à fusionner</translation>
    </message>
    <message>
        <location line="+15"/>
        <location line="+5"/>
        <source>Looking at what %1 brings in...</source>
        <translation>Recherche de ce que %1 apporte...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Git joins the two lines of work. If both changed the same lines you choose which to keep, and Undo puts things back.</source>
        <translation>Git réunit les deux lignes de travail. Si les deux ont modifié les mêmes lignes, vous choisissez lesquelles garder, et Annuler remet tout en place.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Cancel</source>
        <translation>Annuler</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Merge</source>
        <translation>Fusionner</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Bring the chosen branch&apos;s commits into yours. Undo in Activity takes the merge back.</source>
        <translation>Intégrer les commits de la branche choisie dans la vôtre. Annuler, dans Activité, défait la fusion.</translation>
    </message>
</context>
<context>
    <name>GitOfficeDiff</name>
    <message numerus="yes">
        <location filename="../src/git_office_diff.cpp" line="+40"/>
        <source>[%n more character(s) not shown]</source>
        <translation>
            <numerusform>[%n caractère de plus non affiché]</numerusform>
            <numerusform>[%n caractères de plus non affichés]</numerusform>
        </translation>
    </message>
    <message>
        <location line="+84"/>
        <source>Cell</source>
        <translation>Cellule</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Before</source>
        <translation>Avant</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>After</source>
        <translation>Après</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Change</source>
        <translation>Modification</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>edited</source>
        <translation>modifié</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>added</source>
        <translation>ajouté</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>removed</source>
        <translation>supprimé</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>new sheet</source>
        <translation>nouvelle feuille</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>sheet removed</source>
        <translation>feuille supprimée</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>no cell changed</source>
        <translation>aucune cellule modifiée</translation>
    </message>
    <message numerus="yes">
        <location line="+0"/>
        <source>%n cell(s) changed</source>
        <translation>
            <numerusform>%n cellule modifiée</numerusform>
            <numerusform>%n cellules modifiées</numerusform>
        </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>tab moved, %1</source>
        <translation>onglet déplacé, %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>renamed, %1</source>
        <translation>renommé, %1</translation>
    </message>
    <message numerus="yes">
        <location line="+24"/>
        <source>%n more changed cell(s) in this sheet are not shown.</source>
        <translation>
            <numerusform>%n autre cellule modifiée de cette feuille n&apos;est pas affichée.</numerusform>
            <numerusform>%n autres cellules modifiées de cette feuille ne sont pas affichées.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+8"/>
        <source>%n cell(s) changed in this version.</source>
        <translation>
            <numerusform>%n cellule modifiée dans cette version.</numerusform>
            <numerusform>%n cellules modifiées dans cette version.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No cell changed; the sheet tabs were reordered.</source>
        <translation>Aucune cellule modifiée&#x202f;; les onglets des feuilles ont été réordonnés.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No cell changed.</source>
        <translation>Aucune cellule modifiée.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Compares cell values and formulas. Formatting, comments, charts, merged cells and whether a sheet is hidden are not compared; dates show as the number stored in the file.</source>
        <translation>Compare les valeurs et les formules des cellules. La mise en forme, les commentaires, les graphiques, les cellules fusionnées et le masquage des feuilles ne sont pas comparés&#x202f;; les dates s&apos;affichent sous la forme du nombre stocké dans le fichier.</translation>
    </message>
    <message numerus="yes">
        <location line="+14"/>
        <source>%n more sheet(s) are not shown.</source>
        <translation>
            <numerusform>%n autre feuille n&apos;est pas affichée.</numerusform>
            <numerusform>%n autres feuilles ne sont pas affichées.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Showing %1 of %2 changed cells.</source>
        <translation>%1 cellules modifiées affichées sur %2.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>heading %1</source>
        <translation>titre %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>list item</source>
        <translation>élément de liste</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>table row</source>
        <translation>ligne de tableau</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>body text</source>
        <translation>corps de texte</translation>
    </message>
    <message>
        <location line="+71"/>
        <source>(was %1)</source>
        <translation>(était %1)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>No paragraph changed.</source>
        <translation>Aucun paragraphe modifié.</translation>
    </message>
    <message numerus="yes">
        <location line="+0"/>
        <source>%n paragraph(s) changed.</source>
        <translation>
            <numerusform>%n paragraphe modifié.</numerusform>
            <numerusform>%n paragraphes modifiés.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Compares the body text: paragraphs, headings, lists, tables and text boxes. Headers, footers, footnotes, endnotes, comments and formatting are not compared.</source>
        <translation>Compare le corps du texte&#xa0;: paragraphes, titres, listes, tableaux et zones de texte. Les en-têtes, pieds de page, notes de bas de page, notes de fin, commentaires et la mise en forme ne sont pas comparés.</translation>
    </message>
    <message numerus="yes">
        <location line="+47"/>
        <source>... %n unchanged paragraph(s) ...</source>
        <translation>
            <numerusform>... %n paragraphe inchangé ...</numerusform>
            <numerusform>... %n paragraphes inchangés ...</numerusform>
        </translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Showing %1 of %2 changed paragraphs.</source>
        <translation>%1 paragraphes modifiés affichés sur %2.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>One version is a spreadsheet and the other a text document, so they can&apos;t be compared.</source>
        <translation>Une version est un classeur et l&apos;autre un document texte&#xa0;: elles ne peuvent donc pas être comparées.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The file is empty.</source>
        <translation>Le fichier est vide.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The file is protected with a password, so its contents can&apos;t be compared.</source>
        <translation>Le fichier est protégé par un mot de passe&#xa0;: son contenu ne peut donc pas être comparé.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>This is an old-style .xls or .doc file. Only .xlsx, .ods, .docx and .odt can be compared.</source>
        <translation>Il s&apos;agit d&apos;un ancien fichier .xls ou .doc. Seuls les fichiers .xlsx, .ods, .docx et .odt peuvent être comparés.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The file isn&apos;t a Word, Excel or OpenDocument file.</source>
        <translation>Le fichier n&apos;est pas un fichier Word, Excel ou OpenDocument.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>This kind of Office file can&apos;t be compared yet.</source>
        <translation>Ce type de fichier Office ne peut pas encore être comparé.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The file is too large to compare here.</source>
        <translation>Le fichier est trop volumineux pour être comparé ici.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The file is damaged or not a valid Office file.</source>
        <translation>Le fichier est endommagé ou n&apos;est pas un fichier Office valide.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The file couldn&apos;t be compared.</source>
        <translation>Le fichier n&apos;a pas pu être comparé.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Old version: %1</source>
        <translation>Ancienne version&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>New version: %1</source>
        <translation>Nouvelle version&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>New binary file, %1 bytes.</source>
        <translation>Nouveau fichier binaire, %1 octets.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Binary file deleted (it had %1 bytes).</source>
        <translation>Fichier binaire supprimé (il faisait %1 octets).</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Binary file changed: %1 bytes before, %2 bytes now.</source>
        <translation>Fichier binaire modifié&#xa0;: %1 octets avant, %2 octets maintenant.</translation>
    </message>
</context>
<context>
    <name>GitPassphraseDialog</name>
    <message>
        <location filename="../src/gittool_dialogs.cpp" line="-805"/>
        <source>Unlock SSH key</source>
        <translation>Déverrouiller la clé SSH</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Your SSH key is locked with a passphrase. Type it so git can sign in to the server.</source>
        <translation>Votre clé SSH est verrouillée par une phrase de passe. Saisissez-la pour que git puisse se connecter au serveur.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Your SSH key is locked with a passphrase. Type it so git can sign in to the server (%1).</source>
        <translation>Votre clé SSH est verrouillée par une phrase de passe. Saisissez-la pour que git puisse se connecter au serveur (%1).</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Passphrase:</source>
        <translation>Phrase de passe&#xa0;:</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Passphrase</source>
        <translation>Phrase de passe</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Show</source>
        <translation>Afficher</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show the passphrase as you type it.</source>
        <translation>Afficher la phrase de passe pendant la saisie.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Remember it until I quit Notepatra (kept in memory only, never saved)</source>
        <translation>La retenir jusqu&apos;à ce que je quitte Notepatra (en mémoire uniquement, jamais enregistrée)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Fetch, Pull and Push won&apos;t ask again until you quit. Quitting forgets it.</source>
        <translation>Fetch, Pull et Push ne la redemanderont pas avant que vous quittiez Notepatra. Elle est oubliée en quittant.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>This key&apos;s older file format can&apos;t be checked here: if the passphrase is wrong, ssh asks again.</source>
        <translation>L&apos;ancien format de fichier de cette clé ne peut pas être vérifié ici&#xa0;: si la phrase de passe est incorrecte, ssh la redemande.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Cancel</source>
        <translation>Annuler</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Don&apos;t unlock the key: this connection fails.</source>
        <translation>Ne pas déverrouiller la clé&#xa0;: cette connexion échoue.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Unlock</source>
        <translation>Déverrouiller</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Check the passphrase and hand it to ssh for this connection.</source>
        <translation>Vérifier la phrase de passe et la transmettre à ssh pour cette connexion.</translation>
    </message>
    <message>
        <location line="+35"/>
        <source>Type the key&apos;s passphrase.</source>
        <translation>Saisissez la phrase de passe de la clé.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>That passphrase doesn&apos;t unlock this key. Check it (Caps Lock?) and try again.</source>
        <translation>Cette phrase de passe ne déverrouille pas cette clé. Vérifiez-la (Verr. Maj activé&#x202f;?) et réessayez.</translation>
    </message>
</context>
<context>
    <name>GitResetDialog</name>
    <message>
        <location line="+1148"/>
        <source>Reset to %1</source>
        <translation>Réinitialiser sur %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Move &lt;b&gt;%1&lt;/b&gt; back to commit %2. Commits after it leave the branch (Undo brings them back).</source>
        <translation>Ramener &lt;b&gt;%1&lt;/b&gt; au commit %2. Les commits suivants quittent la branche (Annuler les restaure).</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Soft: keep the changes, ready to commit again</source>
        <translation>Soft&#xa0;: garder les modifications, prêtes à être validées de nouveau</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Mixed: keep the changes as unsaved edits</source>
        <translation>Mixed&#xa0;: garder les modifications comme changements non enregistrés</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Hard: throw the changes away</source>
        <translation>Hard&#xa0;: jeter les modifications</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Hard reset also throws away every change you have not committed. Those can&apos;t be brought back.</source>
        <translation>Une réinitialisation Hard jette aussi toutes les modifications que vous n&apos;avez pas validées. Elles ne pourront pas être récupérées.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Cancel</source>
        <translation>Annuler</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reset</source>
        <translation>Réinitialiser</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Move your branch to this commit as chosen above. A copy of your files is kept, so Undo in Activity brings them back.</source>
        <translation>Amener votre branche sur ce commit comme choisi ci-dessus. Une copie de vos fichiers est conservée&#xa0;: Annuler, dans Activité, les restaure.</translation>
    </message>
</context>
<context>
    <name>GitRewriteDialog</name>
    <message>
        <location line="-457"/>
        <location line="+52"/>
        <source>Reword</source>
        <translation>Reformuler</translation>
    </message>
    <message>
        <location line="-50"/>
        <location line="+51"/>
        <source>Squash</source>
        <translation>Combiner</translation>
    </message>
    <message>
        <location line="-49"/>
        <location line="+51"/>
        <source>Drop</source>
        <translation>Supprimer</translation>
    </message>
    <message>
        <location line="-49"/>
        <location line="+50"/>
        <source>Split</source>
        <translation>Scinder</translation>
    </message>
    <message>
        <location line="-46"/>
        <location line="+41"/>
        <source>Keep</source>
        <translation>Garder</translation>
    </message>
    <message>
        <location line="-33"/>
        <location line="+131"/>
        <location line="+274"/>
        <source>Rewrite history</source>
        <translation>Réécrire l&apos;historique</translation>
    </message>
    <message>
        <location line="-395"/>
        <source>Change the most recent commits on this branch. Nothing happens until you press Rewrite history, and the whole rewrite can be undone from the activity log.</source>
        <translation>Modifiez les commits les plus récents de cette branche. Rien ne se passe tant que vous n&apos;appuyez pas sur Réécrire l&apos;historique, et toute la réécriture peut être annulée depuis le journal d&apos;activité.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Commits (newest first)</source>
        <translation>Commits (les plus récents d&apos;abord)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Action</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Action</translation>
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
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Message</translation>
    </message>
    <message>
        <location line="-272"/>
        <source>Commits to rewrite</source>
        <translation>Commits à réécrire</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Keep the commit as it is.</source>
        <translation>Garder le commit tel quel.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Change the commit&apos;s message.</source>
        <translation>Modifier le message du commit.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Join the commit into the older one below it.</source>
        <translation>Joindre le commit au plus ancien situé en dessous.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remove the commit and its changes.</source>
        <translation>Supprimer le commit et ses modifications.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Stop at this commit with its changes unsaved, so you can save them as several commits, then press Continue.</source>
        <translation>S&apos;arrêter sur ce commit avec ses modifications non enregistrées, pour que vous puissiez les enregistrer en plusieurs commits, puis appuyer sur Continuer.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Move up (newer)</source>
        <translation>Monter (plus récent)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Move up</source>
        <translation>Monter</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Move down (older)</source>
        <translation>Descendre (plus ancien)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Move down</source>
        <translation>Descendre</translation>
    </message>
    <message>
        <location line="+19"/>
        <location line="+6"/>
        <source>New message</source>
        <translation>Nouveau message</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Preview: the new history</source>
        <translation>Aperçu&#xa0;: le nouvel historique</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Preview of the new history</source>
        <translation>Aperçu du nouvel historique</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Rewrite anyway. I will force-push, and everyone else must fetch again.</source>
        <translation>Réécrire quand même. Je ferai un push forcé, et tous les autres devront refaire un fetch.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Revert instead (safe)</source>
        <translation>Inverser plutôt (sûr)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Adds new commits that undo the dropped ones; nothing on the server is rewritten.</source>
        <translation>Ajoute de nouveaux commits qui annulent ceux supprimés&#x202f;; rien n&apos;est réécrit sur le serveur.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Cancel</source>
        <translation>Annuler</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Rewrite the commits as shown above. Undo in Activity puts the old history back.</source>
        <translation>Réécrire les commits comme indiqué ci-dessus. Annuler, dans Activité, rétablit l&apos;ancien historique.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>These commits are on a server. Tick the box to rewrite anyway, or use Revert.</source>
        <translation>Ces commits sont sur un serveur. Cochez la case pour réécrire quand même, ou utilisez Inverser.</translation>
    </message>
    <message>
        <location line="+45"/>
        <source>The oldest commit here has nothing older to join. Select one more commit below it in History first.</source>
        <translation>Le commit le plus ancien ici n&apos;a rien de plus ancien auquel se joindre. Sélectionnez d&apos;abord un commit de plus en dessous dans l&apos;Historique.</translation>
    </message>
    <message>
        <location line="+112"/>
        <source>Message of the joined commit</source>
        <translation>Message du commit joint</translation>
    </message>
    <message>
        <location line="+57"/>
        <source>%1  (split into several commits)</source>
        <translation>%1  (scindé en plusieurs commits)</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>... older history stays as it is</source>
        <translation>... l&apos;historique plus ancien reste tel quel</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Some of these commits are already on a server. Rewriting them means a force push, and anyone who has them must fetch again.</source>
        <translation>Certains de ces commits sont déjà sur un serveur. Les réécrire implique un push forcé, et tous ceux qui les ont devront refaire un fetch.</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Rewriting...</source>
        <translation>Réécriture...</translation>
    </message>
</context>
<context>
    <name>GitSsh</name>
    <message>
        <location filename="../src/git_ssh.cpp" line="+737"/>
        <source>There is no server key to trust.</source>
        <translation>Il n&apos;y a aucune clé de serveur à laquelle faire confiance.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Couldn&apos;t create the folder %1.</source>
        <translation>Impossible de créer le dossier %1.</translation>
    </message>
    <message>
        <location line="+17"/>
        <location line="+3"/>
        <source>Couldn&apos;t write %1: %2</source>
        <translation>Impossible d&apos;écrire %1&#xa0;: %2</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>That isn&apos;t an SSH address.</source>
        <translation>Ce n&apos;est pas une adresse SSH.</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>ssh-keyscan wasn&apos;t found, so the server&apos;s key couldn&apos;t be read.</source>
        <translation>ssh-keyscan est introuvable&#xa0;: la clé du serveur n&apos;a donc pas pu être lue.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>The server didn&apos;t answer with an SSH key. Check the address and your connection.</source>
        <translation>Le serveur n&apos;a pas répondu avec une clé SSH. Vérifiez l&apos;adresse et votre connexion.</translation>
    </message>
</context>
<context>
    <name>GitSshKeyDialog</name>
    <message>
        <location filename="../src/gittool_dialogs.cpp" line="-953"/>
        <source>SSH key for this repository</source>
        <translation>Clé SSH pour ce dépôt</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Fetch, Pull and Push over SSH sign in with this key, here and in your terminal (git&apos;s core.sshCommand). You can undo the change in History.</source>
        <translation>Fetch, Pull et Push via SSH se connectent avec cette clé, ici et dans votre terminal (core.sshCommand de git). Vous pouvez annuler la modification dans l&apos;Historique.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Cancel</source>
        <translation>Annuler</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close without changing anything.</source>
        <translation>Fermer sans rien modifier.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Use this key</source>
        <translation>Utiliser cette clé</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Save the choice in this repository&apos;s git settings.</source>
        <translation>Enregistrer le choix dans les paramètres git de ce dépôt.</translation>
    </message>
</context>
<context>
    <name>GitSshKeyPicker</name>
    <message>
        <location line="-493"/>
        <source>SSH key:</source>
        <translation>Clé SSH&#xa0;:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>SSH key</source>
        <translation>Clé SSH</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The private key git signs in with. The list shows every key in %1; Browse picks one from anywhere else.</source>
        <translation>La clé privée avec laquelle git se connecte. La liste affiche toutes les clés de %1&#x202f;; Parcourir permet d&apos;en choisir une n&apos;importe où ailleurs.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Browse...</source>
        <translation>Parcourir...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Choose a private key file from anywhere on this computer.</source>
        <translation>Choisir un fichier de clé privée n&apos;importe où sur cet ordinateur.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Make it private</source>
        <translation>Rendre privée</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Lets only you read the key file (chmod 600). ssh refuses a key that other people on this computer can read.</source>
        <translation>Fait en sorte que vous seul puissiez lire le fichier de clé (chmod 600). ssh refuse une clé que d&apos;autres personnes sur cet ordinateur peuvent lire.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>This folder doesn&apos;t keep file permissions (a USB stick or a shared drive?). Copy the key into %1 or another folder of yours, then choose it there.</source>
        <translation>Ce dossier ne conserve pas les droits des fichiers (une clé USB ou un lecteur partagé&#x202f;?). Copiez la clé dans %1 ou dans un autre de vos dossiers, puis choisissez-la à cet endroit.</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Let ssh choose (ssh-agent, ~/.ssh/config, the usual key files)</source>
        <translation>Laisser ssh choisir (ssh-agent, ~/.ssh/config, les fichiers de clé habituels)</translation>
    </message>
    <message>
        <location line="+8"/>
        <location line="+12"/>
        <source>passphrase</source>
        <translation>phrase de passe</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Choose your SSH private key</source>
        <translation>Choisir votre clé privée SSH</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>%1 is the public half. Choose the private key file next to it (the same name without .pub).</source>
        <translation>%1 est la partie publique. Choisissez le fichier de clé privée situé à côté (le même nom sans .pub).</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>%1 isn&apos;t an SSH private key.</source>
        <translation>%1 n&apos;est pas une clé privée SSH.</translation>
    </message>
    <message>
        <location line="+43"/>
        <source>No usual key file (id_ed25519, id_rsa...) in %1. Choose your key above, or create one with Key Gen.</source>
        <translation>Aucun fichier de clé habituel (id_ed25519, id_rsa...) dans %1. Choisissez votre clé ci-dessus, ou créez-en une avec le Générateur de mots de passe.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>ssh tries the keys in ssh-agent, then %1.</source>
        <translation>ssh essaie les clés de ssh-agent, puis %1.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Locked with a passphrase: Notepatra asks for it when it connects.</source>
        <translation>Verrouillée par une phrase de passe&#xa0;: Notepatra la demande au moment de se connecter.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No passphrase.</source>
        <translation>Aucune phrase de passe.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Other people on this computer can read this key file, so ssh won&apos;t use it. Make it private first.</source>
        <translation>D&apos;autres personnes sur cet ordinateur peuvent lire ce fichier de clé, donc ssh ne l&apos;utilisera pas. Appuyez d&apos;abord sur Rendre privée.</translation>
    </message>
</context>
<context>
    <name>GitTagDialog</name>
    <message>
        <location line="+1339"/>
        <source>Tag %1</source>
        <translation>Étiqueter %1</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Name:</source>
        <translation>Nom&#xa0;:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>optional note</source>
        <translation>note facultative</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Note:</source>
        <translation>Note&#xa0;:</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>A tag is a name for this exact version, such as a release number. Push the tag to share it.</source>
        <translation>Une étiquette est un nom pour cette version précise, comme un numéro de version. Envoyez l&apos;étiquette (push) pour la partager.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Cancel</source>
        <translation>Annuler</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Create tag</source>
        <translation>Créer l&apos;étiquette</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Name this commit. Push the tag to share it.</source>
        <translation>Donner un nom à ce commit. Envoyez l&apos;étiquette (push) pour la partager.</translation>
    </message>
</context>
<context>
    <name>GitTextDialog</name>
    <message>
        <location line="-1565"/>
        <source>Cancel</source>
        <translation>Annuler</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>OK</source>
        <translation>OK</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Use what you typed above.</source>
        <translation>Utiliser ce que vous avez saisi ci-dessus.</translation>
    </message>
</context>
<context>
    <name>GitToolWidget</name>
    <message>
        <location filename="../src/gittool.cpp" line="+343"/>
        <source>just now</source>
        <translation>à l&apos;instant</translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n minute(s) ago</source>
        <translation>
            <numerusform>il y a %n minute</numerusform>
            <numerusform>il y a %n minutes</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n hour(s) ago</source>
        <translation>
            <numerusform>il y a %n heure</numerusform>
            <numerusform>il y a %n heures</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n day(s) ago</source>
        <translation>
            <numerusform>il y a %n jour</numerusform>
            <numerusform>il y a %n jours</numerusform>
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
        <translation>bouton</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Conflict</source>
        <translation>Conflit</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>New</source>
        <translation>Nouveau</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Added</source>
        <translation>Ajouté</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Deleted</source>
        <translation>Supprimé</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Renamed</source>
        <translation>Renommé</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copied</source>
        <translation>Copié</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Type changed</source>
        <translation>Type modifié</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Changed</source>
        <translation>Modifié</translation>
    </message>
    <message>
        <location line="+105"/>
        <source>%1 by %2 · %3</source>
        <translation>%1 par %2 · %3</translation>
    </message>
    <message>
        <location line="+61"/>
        <source>Cancel</source>
        <translation>Annuler</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Stop the git command that is running now.</source>
        <translation>Arrêter la commande git en cours.</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Hide this message</source>
        <translation>Masquer ce message</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Hide message</source>
        <translation>Masquer le message</translation>
    </message>
    <message>
        <location line="+94"/>
        <source>Open another folder or repository</source>
        <translation>Ouvrir un autre dossier ou dépôt</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open another folder</source>
        <translation>Ouvrir un autre dossier</translation>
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
        <translation>La branche sur laquelle vous êtes. ↑ commits pas encore envoyés, ↓ commits du serveur que vous n&apos;avez pas encore.</translation>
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
        <translation>Vérifier si le serveur a de nouveaux commits sans modifier vos fichiers (git fetch).</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Pull (Get latest)</source>
        <translation>Pull (mettre à jour)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+2072"/>
        <source>Download the server&apos;s new commits and merge them into this branch (git pull).</source>
        <translation>Télécharger les nouveaux commits du serveur et les fusionner dans cette branche (git pull).</translation>
    </message>
    <message>
        <location line="-2069"/>
        <location line="+205"/>
        <location line="+1855"/>
        <source>Push (Upload)</source>
        <translation>Push (envoyer)</translation>
    </message>
    <message>
        <location line="-2059"/>
        <location line="+2062"/>
        <source>Upload your saved versions (commits) to the server (git push).</source>
        <translation>Envoyer vos versions enregistrées (commits) au serveur (git push).</translation>
    </message>
    <message>
        <location line="-2060"/>
        <source>Merge...</source>
        <translation>Fusionner...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Bring another branch&apos;s changes into this one (git merge).</source>
        <translation>Intégrer les modifications d&apos;une autre branche dans celle-ci (git merge).</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Clone...</source>
        <translation>Cloner...</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+1172"/>
        <source>Copy a repository from a server onto this computer (git clone).</source>
        <translation>Copier un dépôt d&apos;un serveur sur cet ordinateur (git clone).</translation>
    </message>
    <message>
        <location line="-1167"/>
        <source>Simple</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Simple</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Simple: save versions and bring old ones back.</source>
        <translation>Simple&#xa0;: enregistrer des versions et revenir aux anciennes.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Full</source>
        <translation>Complet</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Full: branches, history, remotes, tags and more.</source>
        <translation>Complet&#xa0;: branches, historique, dépôts distants, étiquettes et plus encore.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Guide</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Guide</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Step by step: your name, a host, the first commit and the first push.</source>
        <translation>Pas à pas&#xa0;: votre nom, un hébergeur, le premier commit et le premier push.</translation>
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
        <translation>Afficher ou masquer votre propre terminal, ouvert dans ce dépôt.</translation>
    </message>
    <message>
        <location line="+10"/>
        <location line="+616"/>
        <source>More</source>
        <translation>Plus</translation>
    </message>
    <message>
        <location line="-615"/>
        <location line="+616"/>
        <source>The buttons that do not fit in this window</source>
        <translation>Les boutons qui ne tiennent pas dans cette fenêtre</translation>
    </message>
    <message>
        <location line="-610"/>
        <source>Read the repository again</source>
        <translation>Relire le dépôt</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Refresh</source>
        <translation>Actualiser</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Open a folder</source>
        <translation>Ouvrir un dossier</translation>
    </message>
    <message>
        <location line="+45"/>
        <source>Tell git who you are</source>
        <translation>Dites à git qui vous êtes</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Your name and email go on every commit you make.</source>
        <translation>Votre nom et votre e-mail figurent sur chaque commit que vous faites.</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+1"/>
        <source>Your name</source>
        <translation>Votre nom</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>you@example.com</source>
        <translation>vous@exemple.com</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Your email</source>
        <translation>Votre e-mail</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save</source>
        <translation>Enregistrer</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Saves your name and email for all your repositories (git config --global).</source>
        <translation>Enregistre votre nom et votre e-mail pour tous vos dépôts (git config --global).</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Connect a host</source>
        <translation>Connecter un hébergeur</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Make an empty repository on your host, then paste its address.</source>
        <translation>Créez un dépôt vide chez votre hébergeur, puis collez son adresse.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Host</source>
        <translation>Hébergeur</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Create repository</source>
        <translation>Créer le dépôt</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Opens the host&apos;s &quot;new repository&quot; page in your browser.</source>
        <translation>Ouvre la page «&#xa0;nouveau dépôt&#xa0;» de l&apos;hébergeur dans votre navigateur.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+263"/>
        <source>Connect...</source>
        <translation>Connecter...</translation>
    </message>
    <message>
        <location line="-263"/>
        <source>Paste the new repository&apos;s address.</source>
        <translation>Collez l&apos;adresse du nouveau dépôt.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Save your first version</source>
        <translation>Enregistrer votre première version</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Tick the files, write what you did, press Commit.</source>
        <translation>Cochez les fichiers, écrivez ce que vous avez fait, appuyez sur Valider.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Go to changes</source>
        <translation>Aller aux modifications</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Shows the files you changed.</source>
        <translation>Affiche les fichiers que vous avez modifiés.</translation>
    </message>
    <message>
        <location line="+7"/>
        <location line="+291"/>
        <location line="+2396"/>
        <location line="+77"/>
        <source>Turn on versions for this folder first.</source>
        <translation>Activez d&apos;abord les versions pour ce dossier.</translation>
    </message>
    <message>
        <location line="-2756"/>
        <source>Upload it (push)</source>
        <translation>L&apos;envoyer (push)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sends your commits to the host so they&apos;re safe and shareable.</source>
        <translation>Envoie vos commits à l&apos;hébergeur pour qu&apos;ils soient en sécurité et partageables.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Upload your commits to the server (git push).</source>
        <translation>Envoyer vos commits au serveur (git push).</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Words you will see: a commit is a saved version · push uploads your versions · pull downloads other people&apos;s · a branch is a separate line of work you can merge back. Hover any button to see what it does.</source>
        <translation>Les mots que vous verrez&#xa0;: un commit est une version enregistrée · push envoie vos versions · pull télécharge celles des autres · une branche est une ligne de travail séparée que vous pouvez fusionner ensuite. Survolez un bouton pour voir ce qu&apos;il fait.</translation>
    </message>
    <message>
        <location line="+21"/>
        <location line="+28"/>
        <location line="+3"/>
        <location line="+2058"/>
        <location line="+4"/>
        <source>Abort</source>
        <translation>Interrompre</translation>
    </message>
    <message>
        <location line="-2093"/>
        <source>Stop and put everything back as it was before.</source>
        <translation>Arrêter et tout remettre comme avant.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+2082"/>
        <location line="+4"/>
        <location line="+4"/>
        <source>Continue</source>
        <translation>Continuer</translation>
    </message>
    <message>
        <location line="-2090"/>
        <source>Finish once every conflict is resolved.</source>
        <translation>Terminer une fois tous les conflits résolus.</translation>
    </message>
    <message numerus="yes">
        <location line="+10"/>
        <source>%n file(s) still have conflicts. Keep mine, keep theirs, or edit the file and press Mark resolved.</source>
        <translation>
            <numerusform>%n fichier est encore en conflit. Choisissez Garder la mienne ou Garder la leur, ou modifiez le fichier et appuyez sur Marquer comme résolu.</numerusform>
            <numerusform>%n fichiers sont encore en conflit. Choisissez Garder la mienne ou Garder la leur, ou modifiez le fichier et appuyez sur Marquer comme résolu.</numerusform>
        </translation>
    </message>
    <message>
        <source>Stop and put the files back as they were before it started?</source>
        <translation type="vanished">Arrêter et remettre les fichiers dans leur état d&apos;avant le début&#x202f;?</translation>
    </message>
    <message>
        <location line="+274"/>
        <source>Branches, remotes, tags and stashes</source>
        <translation>Branches, dépôts distants, étiquettes et remises</translation>
    </message>
    <message>
        <location line="+39"/>
        <location line="+1"/>
        <source>New branch name</source>
        <translation>Nom de la nouvelle branche</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Create</source>
        <translation>Créer</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Make a new branch from where you are now and switch to it.</source>
        <translation>Créer une nouvelle branche à partir de votre position actuelle et basculer dessus.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>+ Add remote</source>
        <translation>+ Ajouter un dépôt distant</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Connect this repository to a server (GitHub, GitLab, ...).</source>
        <translation>Connecter ce dépôt à un serveur (GitHub, GitLab, ...).</translation>
    </message>
    <message>
        <location line="+9"/>
        <location line="+1"/>
        <source>Stash note</source>
        <translation>Note de remise</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Stash</source>
        <translation>Remiser</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Put your uncommitted changes aside so the files are clean; Pop brings them back (git stash).</source>
        <translation>Mettre de côté vos modifications non validées pour que les fichiers soient propres&#x202f;; Réappliquer les ramène (git stash).</translation>
    </message>
    <message>
        <location line="-288"/>
        <location line="+326"/>
        <location line="+40"/>
        <source>History</source>
        <translation>Historique</translation>
    </message>
    <message>
        <location line="-29"/>
        <location line="+3314"/>
        <source>Reword...</source>
        <translation>Reformuler...</translation>
    </message>
    <message>
        <location line="-3314"/>
        <source>Change the message of the selected commits.</source>
        <translation>Modifier le message des commits sélectionnés.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+3313"/>
        <source>Squash...</source>
        <translation>Combiner...</translation>
    </message>
    <message>
        <location line="-3313"/>
        <source>Join the selected commits into one.</source>
        <translation>Joindre les commits sélectionnés en un seul.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+3312"/>
        <source>Drop...</source>
        <translation>Supprimer...</translation>
    </message>
    <message>
        <location line="-3312"/>
        <source>Remove the selected commits from this branch.</source>
        <translation>Retirer les commits sélectionnés de cette branche.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Reorder or split...</source>
        <translation>Réordonner ou scinder...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Move commits up or down, or split one into several. Shows the new history before anything changes.</source>
        <translation>Monter ou descendre des commits, ou en scinder un en plusieurs. Affiche le nouvel historique avant tout changement.</translation>
    </message>
    <message>
        <location line="-341"/>
        <location line="+453"/>
        <location line="+1493"/>
        <source>Changes</source>
        <translation>Modifications</translation>
    </message>
    <message>
        <location line="-1490"/>
        <source>Tick all</source>
        <translation>Tout cocher</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Include every changed file in the next commit (git add -A).</source>
        <translation>Inclure chaque fichier modifié dans le prochain commit (git add -A).</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Untick all</source>
        <translation>Tout décocher</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Include nothing yet (git reset).</source>
        <translation>N&apos;inclure rien pour l&apos;instant (git reset).</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Discard all...</source>
        <translation>Tout abandonner...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Throw away every uncommitted change. Notepatra keeps a copy first, so Undo brings them back.</source>
        <translation>Jeter toutes les modifications non validées. Notepatra en garde d&apos;abord une copie&#xa0;: Annuler les restaure.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Discard all changes</source>
        <translation>Abandonner toutes les modifications</translation>
    </message>
    <message>
        <source>Throw away every change you have not committed, new files included? Notepatra keeps a copy first, so Undo in the activity log brings them back.</source>
        <translation type="vanished">Jeter toutes les modifications que vous n&apos;avez pas validées, nouveaux fichiers compris&#x202f;? Notepatra en garde d&apos;abord une copie&#xa0;: Annuler dans le journal d&apos;activité les restaure.</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+3192"/>
        <source>Discard</source>
        <translation>Abandonner</translation>
    </message>
    <message>
        <location line="-3181"/>
        <source>Changed files</source>
        <translation>Fichiers modifiés</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+132"/>
        <location line="+205"/>
        <source>File</source>
        <translation>Fichier</translation>
    </message>
    <message>
        <location line="-337"/>
        <source>Status</source>
        <translation>État</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Ticked files go into the next commit. Click a file to see what changed.</source>
        <translation>Les fichiers cochés iront dans le prochain commit. Cliquez sur un fichier pour voir ce qui a changé.</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>Describe what you changed</source>
        <translation>Décrivez ce que vous avez modifié</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Commit message</source>
        <translation>Message de commit</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Commit &amp;&amp; Push</source>
        <translation>Valider &amp;&amp; envoyer</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save a version and upload it to the server in one go.</source>
        <translation>Enregistrer une version et l&apos;envoyer au serveur en une seule fois.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Save the ticked files as a new version with your message (git commit). Nothing ticked: every change goes in. %1 in the message does the same.</source>
        <translation>Enregistrer les fichiers cochés comme nouvelle version avec votre message (git commit). Rien de coché&#xa0;: toutes les modifications sont incluses. %1 dans le message fait de même.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Commit (Save version)</source>
        <translation>Valider (enregistrer une version)</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Commit</source>
        <translation>Valider</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Select a commit in History to see who changed what.</source>
        <translation>Sélectionnez un commit dans l&apos;Historique pour voir qui a modifié quoi.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Files in this commit</source>
        <translation>Fichiers de ce commit</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Click a file to compare it with the version before.</source>
        <translation>Cliquez sur un fichier pour le comparer à la version précédente.</translation>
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
        <translation>Voir les fichiers exactement tels qu&apos;ils étaient dans ce commit.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+2976"/>
        <source>Revert</source>
        <translation>Inverser</translation>
    </message>
    <message>
        <location line="-2975"/>
        <source>Add a new commit that undoes this one. Safe for commits already on a server.</source>
        <translation>Ajouter un nouveau commit qui annule celui-ci. Sans risque pour les commits déjà sur un serveur.</translation>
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
        <translation>Copier les modifications de ce commit sur votre branche.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Tag...</source>
        <translation>Étiqueter...</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Give this commit a name, such as v1.0.</source>
        <translation>Donner un nom à ce commit, comme v1.0.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Reset here...</source>
        <translation>Réinitialiser ici...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Move your branch back to this commit (soft, mixed or hard).</source>
        <translation>Ramener votre branche à ce commit (soft, mixed ou hard).</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Check out %1</source>
        <translation>Checkout de %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Your files will show this old version, outside any branch. Switch back to a branch to keep working, or create a branch here.</source>
        <translation>Vos fichiers montreront cette ancienne version, en dehors de toute branche. Revenez sur une branche pour continuer à travailler, ou créez une branche ici.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+2739"/>
        <location line="+138"/>
        <source>Check out</source>
        <translation>Checkout</translation>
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
        <translation>Enregistrez une version quand vous le souhaitez. Comparez-en deux, ou revenez à une ancienne. Les fichiers Word et Excel montrent ce qui a changé à l&apos;intérieur.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>What did you change? (optional)</source>
        <translation>Qu&apos;avez-vous modifié&#x202f;? (facultatif)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Version note</source>
        <translation>Note de version</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save a version</source>
        <translation>Enregistrer une version</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Saves every file in this folder as a new version.</source>
        <translation>Enregistre chaque fichier de ce dossier comme une nouvelle version.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Saved versions</source>
        <translation>Versions enregistrées</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>See changes</source>
        <translation>Voir les modifications</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Show what changed in this version.</source>
        <translation>Afficher ce qui a changé dans cette version.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+2196"/>
        <source>Restore this version</source>
        <translation>Restaurer cette version</translation>
    </message>
    <message>
        <location line="-2195"/>
        <source>Bring every file back to this version. Your current state is saved as a version first, so nothing is lost.</source>
        <translation>Ramener chaque fichier à cette version. Votre état actuel est d&apos;abord enregistré comme version&#xa0;: rien n&apos;est perdu.</translation>
    </message>
    <message>
        <location line="+29"/>
        <location line="+5"/>
        <source>Files in this version</source>
        <translation>Fichiers de cette version</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Change</source>
        <translation>Modification</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Click a file to see what changed.</source>
        <translation>Cliquez sur un fichier pour voir ce qui a changé.</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Keep versions of your work</source>
        <translation>Conservez des versions de votre travail</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Turn on versions for this folder</source>
        <translation>Activer les versions pour ce dossier</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Starts keeping versions of this folder (git init). Nothing is uploaded anywhere.</source>
        <translation>Commence à conserver des versions de ce dossier (git init). Rien n&apos;est envoyé nulle part.</translation>
    </message>
    <message>
        <location line="-732"/>
        <location line="+735"/>
        <source>Clone a repository...</source>
        <translation>Cloner un dépôt...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open another folder...</source>
        <translation>Ouvrir un autre dossier...</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Pick a different folder.</source>
        <translation>Choisir un autre dossier.</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Back</source>
        <translation>Retour</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Back to the list</source>
        <translation>Retour à la liste</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>What changed</source>
        <translation>Ce qui a changé</translation>
    </message>
    <message>
        <location line="+23"/>
        <location line="+40"/>
        <source>Git activity</source>
        <translation>Activité Git</translation>
    </message>
    <message>
        <location line="-39"/>
        <location line="+2"/>
        <source>what the buttons ran, and what it did</source>
        <translation>ce que les boutons ont exécuté, et ce que cela a fait</translation>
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
        <translation>Annuler</translation>
    </message>
    <message>
        <location line="-4207"/>
        <source>What you can do with this row (the same menu as a right-click)</source>
        <translation>Ce que vous pouvez faire avec cette ligne (le même menu que par un clic droit)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Row menu</source>
        <translation>Menu de la ligne</translation>
    </message>
    <message>
        <location line="+453"/>
        <source>Put things back as they were before this. You type the word undo to confirm.</source>
        <translation>Tout remettre comme avant cette action. Pour confirmer, il faudra taper le mot annuler.</translation>
    </message>
    <message>
        <location line="+377"/>
        <source>Stop and put the files back as they were before it started? The merge or rebase can&apos;t be picked up again afterwards.</source>
        <translation>Arrêter et remettre les fichiers comme avant le début&#x202f;? La fusion ou le rebase ne pourra pas être repris ensuite.</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Every version saved, newest first, with its branches. Select one to see what it changed.</source>
        <translation>Chaque version enregistrée, de la plus récente à la plus ancienne, avec ses branches. Sélectionnez-en une pour voir ce qu&apos;elle a changé.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The files you changed since the last version: tick them, say what you did, Commit.</source>
        <translation>Les fichiers modifiés depuis la dernière version&#xa0;: cochez-les, dites ce que vous avez fait, puis appuyez sur Valider.</translation>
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
        <translation>Branches, serveurs, étiquettes et remises. Faites un clic droit sur un élément pour voir ce que vous pouvez en faire.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Connect</source>
        <translation>Connecter</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Where this repository syncs: the server&apos;s address, your SSH key, cloning.</source>
        <translation>Où ce dépôt se synchronise&#xa0;: l&apos;adresse du serveur, votre clé SSH, le clonage.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Your own terminal, open in this repository.</source>
        <translation>Votre propre terminal, ouvert dans ce dépôt.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Activity</source>
        <translation>Activité</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>What every button ran and what it did, with Undo for each.</source>
        <translation>Ce que chaque bouton a exécuté et ce que cela a fait, avec Annuler pour chacun.</translation>
    </message>
    <message>
        <location line="+11"/>
        <location line="+69"/>
        <source>Focus</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Focus</translation>
    </message>
    <message>
        <source>Give this task the whole tab: the bar above and the guide go (Ctrl+Alt+F; Esc brings them back).</source>
        <translation type="vanished">Donner tout l&apos;onglet à cette tâche&#xa0;: la barre du haut et le guide disparaissent (Ctrl+Alt+F&#x202f;; Esc les fait revenir).</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Leave focus</source>
        <translation>Quitter le focus</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>Where this repository syncs</source>
        <translation>Où ce dépôt se synchronise</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Add a server, or change one, and test that you can sign in.</source>
        <translation>Ajouter un serveur, ou en modifier un, et vérifier que vous pouvez vous connecter.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Choose the SSH key this repository signs in with: any key file, in any folder.</source>
        <translation>Choisir la clé SSH avec laquelle ce dépôt se connecte&#xa0;: n&apos;importe quel fichier de clé, dans n&apos;importe quel dossier.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copy a repository from a server to a folder you choose.</source>
        <translation>Copier un dépôt d&apos;un serveur vers un dossier de votre choix.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>More for each server (change its address, rename, remove, open it in the browser) is in Branches: right-click the server.</source>
        <translation>D&apos;autres actions pour chaque serveur (modifier son adresse, le renommer, le retirer, l&apos;ouvrir dans le navigateur) se trouvent dans Branches&#xa0;: faites un clic droit sur le serveur.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Not connected to a server yet. Connect... adds one, so you can upload (push) and get the latest (pull).</source>
        <translation>Pas encore connecté à un serveur. Connecter... en ajoute un, pour que vous puissiez envoyer (push) et mettre à jour (pull).</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>%1 to get, %2 to upload</source>
        <translation>%1 pour récupérer, %2 pour envoyer</translation>
    </message>
    <message>
        <location line="+307"/>
        <source>Throw away every change you have not committed, new files included? Notepatra keeps a copy for at least 14 days, so Undo in Activity brings them back.</source>
        <translation>Jeter toutes les modifications non validées, y compris les nouveaux fichiers&#x202f;? Notepatra en garde une copie pendant au moins 14 jours&#xa0;: Annuler, dans Activité, les restaure.</translation>
    </message>
    <message>
        <location line="+464"/>
        <source>Put things back as they were before the selected action.</source>
        <translation>Tout remettre comme avant l&apos;action sélectionnée.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Show the activity log and the terminal</source>
        <translation>Afficher le journal d&apos;activité et le terminal</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Time</source>
        <translation>Heure</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>What</source>
        <translation>Quoi</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>From</source>
        <translation>Origine</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Result</source>
        <translation>Résultat</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Commands and output</source>
        <translation>Commandes et sortie</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Select an action to see the exact commands, their output, and what it did.</source>
        <translation>Sélectionnez une action pour voir les commandes exactes, leur sortie et ce qu&apos;elle a fait.</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Your terminal</source>
        <translation>Votre terminal</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+2"/>
        <source>type any command; the panels above follow along</source>
        <translation>tapez n&apos;importe quelle commande&#x202f;; les panneaux ci-dessus suivent</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>opening...</source>
        <translation>ouverture...</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Git is not installed on this computer. Install it from git-scm.com, then open this tab again.</source>
        <translation>Git n&apos;est pas installé sur cet ordinateur. Installez-le depuis git-scm.com, puis rouvrez cet onglet.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open a file from a project, or choose a folder.</source>
        <translation>Ouvrez un fichier d&apos;un projet, ou choisissez un dossier.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 is your home folder. Choose a project folder inside it to keep versions of.</source>
        <translation>%1 est votre dossier personnel. Choisissez-y un dossier de projet dont conserver des versions.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 doesn&apos;t keep versions yet. Turn them on to save versions of your files and bring old ones back; nothing is uploaded unless you connect a server.</source>
        <translation>%1 ne conserve pas encore de versions. Activez-les pour enregistrer des versions de vos fichiers et revenir aux anciennes&#x202f;; rien n&apos;est envoyé tant que vous ne connectez pas de serveur.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>no versions yet</source>
        <translation>pas encore de versions</translation>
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
            <numerusform>%n commit chargé, d&apos;autres en faisant défiler</numerusform>
            <numerusform>%n commits chargés, d&apos;autres en faisant défiler</numerusform>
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
        <translation>Agrandissez la fenêtre en hauteur pour voir les boutons de cette étape.</translation>
    </message>
    <message>
        <location line="+328"/>
        <source>Git couldn&apos;t read this repository. Was the folder moved or deleted?</source>
        <translation>Git n&apos;a pas pu lire ce dépôt. Le dossier a-t-il été déplacé ou supprimé&#x202f;?</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Git couldn&apos;t read this repository: %1</source>
        <translation>Git n&apos;a pas pu lire ce dépôt&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>No versions saved yet. Press Save a version to keep the first one.</source>
        <translation>Aucune version enregistrée pour l&apos;instant. Appuyez sur Enregistrer une version pour conserver la première.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Nothing changed since the last version.</source>
        <translation>Rien n&apos;a changé depuis la dernière version.</translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n file(s) changed since the last version.</source>
        <translation>
            <numerusform>%n fichier modifié depuis la dernière version.</numerusform>
            <numerusform>%n fichiers modifiés depuis la dernière version.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Versions of %1</source>
        <translation>Versions de %1</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>no branch (%1)</source>
        <translation>aucune branche (%1)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>(not on a server yet)</source>
        <translation>(pas encore sur un serveur)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Publish branch</source>
        <translation>Publier la branche</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Upload this branch to the server for the first time (git push -u).</source>
        <translation>Envoyer cette branche au serveur pour la première fois (git push -u).</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>This branch isn&apos;t connected to a server branch yet. Publish it first.</source>
        <translation>Cette branche n&apos;est encore reliée à aucune branche du serveur. Publiez-la d&apos;abord.</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>Local branches</source>
        <translation>Branches locales</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>local only</source>
        <translation>locale uniquement</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 is only on this computer. Right-click &gt; Publish to upload it.</source>
        <translation>%1 n&apos;existe que sur cet ordinateur. Clic droit &gt; Publier pour l&apos;envoyer.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>%1 follows %2. Click to switch to it.</source>
        <translation>%1 suit %2. Cliquez pour basculer dessus.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>You&apos;re on %1.</source>
        <translation>Vous êtes sur %1.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Remotes</source>
        <translation>Dépôts distants</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>%1 on the server. Double-click to work on it here.</source>
        <translation>%1 sur le serveur. Double-cliquez pour y travailler ici.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>No server yet</source>
        <translation>Pas encore de serveur</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Tags</source>
        <translation>Étiquettes</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Stashes</source>
        <translation>Remises</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Right-click it, or press Enter, to Pop (bring back) or Drop (throw away).</source>
        <translation>Faites un clic droit dessus, ou appuyez sur Entrée, pour la réappliquer (pop) ou la supprimer (drop).</translation>
    </message>
    <message>
        <location line="+59"/>
        <location line="+239"/>
        <source>Renamed from %1</source>
        <translation>Renommé depuis %1</translation>
    </message>
    <message>
        <location line="-231"/>
        <source>Changes: couldn&apos;t be read</source>
        <translation>Modifications&#xa0;: lecture impossible</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Changes: none, everything is saved</source>
        <translation>Modifications&#xa0;: aucune, tout est enregistré</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+2"/>
        <source>Changes (%1)</source>
        <translation>Modifications (%1)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>this version (no branch is checked out)</source>
        <translation>cette version (vous n&apos;êtes sur aucune branche)</translation>
    </message>
    <message numerus="yes">
        <location line="+5"/>
        <source>Commit will save %n changed file(s) as a new version on %1.</source>
        <translation>
            <numerusform>Avec Valider, %n fichier modifié sera enregistré comme nouvelle version sur %1.</numerusform>
            <numerusform>Avec Valider, %n fichiers modifiés seront enregistrés comme nouvelle version sur %1.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>Commit will save %n ticked file(s) as a new version on %1; the other changes stay as they are.</source>
        <translation>
            <numerusform>Avec Valider, %n fichier coché sera enregistré comme nouvelle version sur %1&#x202f;; les autres modifications restent telles quelles.</numerusform>
            <numerusform>Avec Valider, %n fichiers cochés seront enregistrés comme nouvelle version sur %1&#x202f;; les autres modifications restent telles quelles.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Commit and Push also uploads it to %1. Nothing is lost: Undo takes a commit back.</source>
        <translation>Avec Valider et envoyer, elle est aussi envoyée vers %1. Rien n&apos;est perdu&#xa0;: Annuler retire un commit.</translation>
    </message>
    <message>
        <location line="+44"/>
        <source>Merging into %1</source>
        <translation>Fusion dans %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Merging %1 into %2</source>
        <translation>Fusion de %1 dans %2</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Continue merge</source>
        <translation>Continuer la fusion</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Abort merge</source>
        <translation>Interrompre la fusion</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>History rewrite paused, so you can split a commit: save the pieces as commits, then Continue</source>
        <translation>Réécriture de l&apos;historique en pause pour que vous puissiez scinder un commit&#xa0;: enregistrez les morceaux comme commits, puis Continuer</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Rewriting history</source>
        <translation>Réécriture de l&apos;historique</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Abort rewrite</source>
        <translation>Interrompre la réécriture</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copying a commit (cherry-pick)</source>
        <translation>Copie d&apos;un commit (cherry-pick)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Reverting a commit</source>
        <translation>Inversion d&apos;un commit</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>&lt;b&gt;%1&lt;/b&gt; — resolve the conflicts, then continue</source>
        <translation>&lt;b&gt;%1&lt;/b&gt; — résolvez les conflits, puis continuez</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Keep mine</source>
        <translation>Garder la mienne</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Use your version of %1.</source>
        <translation>Utiliser votre version de %1.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Keep theirs</source>
        <translation>Garder la leur</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Use the incoming version of %1.</source>
        <translation>Utiliser la version entrante de %1.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Open in editor</source>
        <translation>Ouvrir dans l&apos;éditeur</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Choose line by line in the editor, then press Mark resolved.</source>
        <translation>Choisissez ligne par ligne dans l&apos;éditeur, puis appuyez sur Marquer comme résolu.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Mark resolved</source>
        <translation>Marquer comme résolu</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>You fixed %1 by hand: use it as it is now.</source>
        <translation>Vous avez corrigé %1 à la main&#xa0;: l&apos;utiliser tel quel.</translation>
    </message>
    <message>
        <location line="+31"/>
        <source>%1 still has conflict markers (&lt;&lt;&lt;&lt;&lt;&lt;&lt; or &gt;&gt;&gt;&gt;&gt;&gt;&gt;). Choose a side, or edit them out first.</source>
        <translation>%1 contient encore des marqueurs de conflit (&lt;&lt;&lt;&lt;&lt;&lt;&lt; ou &gt;&gt;&gt;&gt;&gt;&gt;&gt;). Choisissez une version, ou retirez-les d&apos;abord.</translation>
    </message>
    <message numerus="yes">
        <location line="+15"/>
        <source>and %n more file(s)</source>
        <translation>
            <numerusform>et %n autre fichier</numerusform>
            <numerusform>et %n autres fichiers</numerusform>
        </translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Finish.</source>
        <translation>Terminer.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Resolve every file first.</source>
        <translation>Résolvez d&apos;abord tous les fichiers.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Step %1 done</source>
        <translation>Étape %1 terminée</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Step %1 to do</source>
        <translation>Étape %1 à faire</translation>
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
            <numerusform>%n fichier dans cette version</numerusform>
            <numerusform>%n fichiers dans cette version</numerusform>
        </translation>
    </message>
    <message>
        <location line="+14"/>
        <source>%1 in %2</source>
        <translation>%1 dans %2</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>(nothing)</source>
        <translation>(rien)</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>%1: your changes</source>
        <translation>%1&#xa0;: vos modifications</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Last commit</source>
        <translation>Dernier commit</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Working copy</source>
        <translation>Copie de travail</translation>
    </message>
    <message>
        <location line="+60"/>
        <source>Comparing...</source>
        <translation>Comparaison...</translation>
    </message>
    <message>
        <location line="+72"/>
        <source>Are you sure?</source>
        <translation>Êtes-vous sûr&#x202f;?</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Go ahead</source>
        <translation>Confirmer</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>Reading the server&apos;s key...</source>
        <translation>Lecture de la clé du serveur...</translation>
    </message>
    <message>
        <location line="+33"/>
        <source>Done.</source>
        <translation>Terminé.</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>%1: done.</source>
        <translation>%1&#xa0;: terminé.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>That didn&apos;t work.</source>
        <translation>Cela n&apos;a pas fonctionné.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Use Add remote &gt; Test connection to check the address and sign-in.</source>
        <translation>Utilisez Ajouter un dépôt distant &gt; Tester la connexion pour vérifier l&apos;adresse et la connexion.</translation>
    </message>
    <message>
        <location line="+89"/>
        <source>Connect a server first: Add remote, then Push.</source>
        <translation>Connectez d&apos;abord un serveur&#xa0;: Ajouter un dépôt distant, puis Push.</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>There is no other branch to merge yet.</source>
        <translation>Il n&apos;y a pas encore d&apos;autre branche à fusionner.</translation>
    </message>
    <message>
        <location line="+80"/>
        <location line="+117"/>
        <source>Checking %1...</source>
        <translation>Vérification de %1...</translation>
    </message>
    <message>
        <location line="-100"/>
        <location line="+115"/>
        <source>Connected. The repository is there and you can read it.</source>
        <translation>Connecté. Le dépôt existe et vous pouvez le lire.</translation>
    </message>
    <message>
        <source>The server wants you to sign in. For HTTPS, git asks for your token the first time; for SSH, add your public key to your account.</source>
        <translation type="vanished">Le serveur vous demande de vous connecter. En HTTPS, git demande votre jeton la première fois&#x202f;; en SSH, ajoutez votre clé publique à votre compte.</translation>
    </message>
    <message>
        <location line="-110"/>
        <source>Nothing found at that address. Check it, and that the repository exists and you have access.</source>
        <translation>Rien trouvé à cette adresse. Vérifiez-la, ainsi que l&apos;existence du dépôt et vos droits d&apos;accès.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Couldn&apos;t reach the server. Check your internet connection and the address.</source>
        <translation>Impossible de joindre le serveur. Vérifiez votre connexion Internet et l&apos;adresse.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Adding %1...</source>
        <translation>Ajout de %1...</translation>
    </message>
    <message>
        <location line="+103"/>
        <source>Choose a folder that doesn&apos;t exist yet; the copy goes there.</source>
        <translation>Choisissez un dossier qui n&apos;existe pas encore&#x202f;; la copie y sera placée.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Cloning...</source>
        <translation>Clonage...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Clone</source>
        <translation>Cloner</translation>
    </message>
    <message>
        <location line="+46"/>
        <source>Turning on versions</source>
        <translation>Activation des versions</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Write a short message saying what you changed.</source>
        <translation>Écrivez un court message indiquant ce que vous avez modifié.</translation>
    </message>
    <message>
        <location line="+48"/>
        <source>Version of %1</source>
        <translation>Version du %1</translation>
    </message>
    <message>
        <location line="+43"/>
        <source>Bring every file back to the version from %1? Your current files are saved as a version first, so you can come back to them.</source>
        <translation>Ramener chaque fichier à la version du %1&#x202f;? Vos fichiers actuels sont d&apos;abord enregistrés comme version, pour que vous puissiez y revenir.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Restore</source>
        <translation>Restaurer</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Select one or more commits in History first.</source>
        <translation>Sélectionnez d&apos;abord un ou plusieurs commits dans l&apos;Historique.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Switch to a branch first; history is rewritten on a branch.</source>
        <translation>Basculez d&apos;abord sur une branche&#x202f;; l&apos;historique est réécrit sur une branche.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Only commits of the current branch, counted from the newest, can be rewritten. Pick commits on %1.</source>
        <translation>Seuls les commits de la branche actuelle, comptés à partir du plus récent, peuvent être réécrits. Choisissez des commits sur %1.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>The range includes a merge commit (%1); merges can&apos;t be rewritten here.</source>
        <translation>La plage comprend un commit de fusion (%1)&#x202f;; les fusions ne peuvent pas être réécrites ici.</translation>
    </message>
    <message>
        <location line="+126"/>
        <source>done</source>
        <translation>terminé</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>failed</source>
        <translation>échec</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>paused</source>
        <translation>en pause</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>undone</source>
        <translation>annulé</translation>
    </message>
    <message>
        <location line="+23"/>
        <location line="+59"/>
        <location line="+3"/>
        <source>Already undone.</source>
        <translation>Déjà annulé.</translation>
    </message>
    <message>
        <location line="-60"/>
        <location line="+62"/>
        <source>Nothing to undo.</source>
        <translation>Rien à annuler.</translation>
    </message>
    <message>
        <location line="-56"/>
        <location line="+64"/>
        <source>What this did: %1</source>
        <translation>Ce que cela a fait&#xa0;: %1</translation>
    </message>
    <message>
        <location line="-57"/>
        <source>exit 0</source>
        <translation>code 0</translation>
    </message>
    <message>
        <location line="+0"/>
        <location line="+63"/>
        <source>exit %1</source>
        <translation>code %1</translation>
    </message>
    <message>
        <location line="-26"/>
        <source>Select an action in the list to undo it.</source>
        <translation>Sélectionnez une action dans la liste pour l&apos;annuler.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>from the %1</source>
        <translation>origine&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Problem: %1</source>
        <translation>Problème&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>ok</source>
        <translation>ok</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>That action is already undone.</source>
        <translation>Cette action est déjà annulée.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>That action is no longer in the log.</source>
        <translation>Cette action ne figure plus dans le journal.</translation>
    </message>
    <message>
        <location line="+12"/>
        <location line="+13"/>
        <source>Undo anyway</source>
        <translation>Annuler quand même</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Undo: %1</source>
        <translation>Annuler&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>This puts things back as they were before: %1</source>
        <translation>Cela remet tout comme avant&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+55"/>
        <source>Switch to %1</source>
        <translation>Basculer sur %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>%1

Switch anyway? Notepatra keeps a copy of your edits first, so Undo brings them back.</source>
        <translation>%1

Basculer quand même&#x202f;? Notepatra garde d&apos;abord une copie de vos modifications&#xa0;: Annuler les restaure.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Switch anyway</source>
        <translation>Basculer quand même</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Publish to %1</source>
        <translation>Publier sur %1</translation>
    </message>
    <message>
        <location line="+8"/>
        <location line="+103"/>
        <source>Merge into %1</source>
        <translation>Fusionner dans %1</translation>
    </message>
    <message>
        <location line="-101"/>
        <location line="+68"/>
        <source>Rename...</source>
        <translation>Renommer...</translation>
    </message>
    <message>
        <location line="-67"/>
        <source>Rename branch</source>
        <translation>Renommer la branche</translation>
    </message>
    <message>
        <location line="+0"/>
        <location line="+68"/>
        <source>New name for %1:</source>
        <translation>Nouveau nom pour %1&#xa0;:</translation>
    </message>
    <message>
        <location line="-57"/>
        <source>Delete...</source>
        <translation>Supprimer...</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+8"/>
        <source>Delete branch</source>
        <translation>Supprimer la branche</translation>
    </message>
    <message>
        <location line="-7"/>
        <source>Delete the branch %1 on this computer? Undo brings it back.</source>
        <translation>Supprimer la branche %1 sur cet ordinateur&#x202f;? Annuler la restaure.</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+128"/>
        <source>Delete</source>
        <translation>Supprimer</translation>
    </message>
    <message>
        <location line="-122"/>
        <source>Delete anyway</source>
        <translation>Supprimer quand même</translation>
    </message>
    <message>
        <location line="+10"/>
        <location line="+72"/>
        <source>Push %1 here</source>
        <translation>Envoyer %1 ici</translation>
    </message>
    <message>
        <location line="-64"/>
        <source>Copy address</source>
        <translation>Copier l&apos;adresse</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Open on %1</source>
        <translation>Ouvrir sur %1</translation>
    </message>
    <message>
        <location line="+95"/>
        <source>Delete tag...</source>
        <translation>Supprimer l&apos;étiquette...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Delete the tag %1 on this computer? Undo brings it back.</source>
        <translation>Supprimer l&apos;étiquette %1 sur cet ordinateur&#x202f;? Annuler la restaure.</translation>
    </message>
    <message>
        <location line="+100"/>
        <source>Throw away your changes to %1? Notepatra keeps a copy for at least 14 days, so Undo in Activity brings them back.</source>
        <translation>Jeter vos modifications de %1&#x202f;? Notepatra en garde une copie pendant au moins 14 jours&#xa0;: Annuler, dans Activité, les restaure.</translation>
    </message>
    <message>
        <location line="-3536"/>
        <location line="+3348"/>
        <source>SSH key...</source>
        <translation>Clé SSH...</translation>
    </message>
    <message>
        <location line="-3465"/>
        <source>Give this task the whole tab: the bar above and the guide go (%1; Esc brings them back).</source>
        <extracomment>%1 is the Focus shortcut, e.g. Ctrl+Alt+F.</extracomment>
        <translation>Donner tout l&apos;onglet à cette tâche&#xa0;: la barre du haut et le guide disparaissent (%1&#x202f;; Esc les fait revenir).</translation>
    </message>
    <message>
        <location line="+2683"/>
        <source>The server wants you to sign in. Paste an access token above and try again, or switch to SSH and add your public key.</source>
        <translation>Le serveur demande une connexion. Collez un jeton d&apos;accès ci-dessus et réessayez, ou passez à SSH et ajoutez votre clé publique.</translation>
    </message>
    <message>
        <location line="+784"/>
        <source>Change address...</source>
        <translation>Modifier l&apos;adresse...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Change address</source>
        <translation>Modifier l&apos;adresse</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>New address for %1:</source>
        <translation>Nouvelle adresse pour %1&#xa0;:</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Rename remote</source>
        <translation>Renommer le dépôt distant</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Remove...</source>
        <translation>Retirer...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remove remote</source>
        <translation>Retirer le dépôt distant</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Forget the server %1? Nothing on the server is deleted.</source>
        <translation>Oublier le serveur %1&#x202f;? Rien n&apos;est supprimé sur le serveur.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remove</source>
        <translation>Retirer</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Work on it here (track)</source>
        <translation>Y travailler ici (suivre)</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Delete on server...</source>
        <translation>Supprimer sur le serveur...</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+4"/>
        <source>Delete on server</source>
        <translation>Supprimer sur le serveur</translation>
    </message>
    <message>
        <location line="-3"/>
        <source>Delete the branch %1 from the server %2? Other people lose it too. Undo can put it back.</source>
        <translation>Supprimer la branche %1 du serveur %2&#x202f;? Les autres la perdent aussi. Annuler peut la restaurer.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Push tag to %1</source>
        <translation>Envoyer l&apos;étiquette vers %1</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Delete tag</source>
        <translation>Supprimer l&apos;étiquette</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Pop (bring back)</source>
        <translation>Pop (réappliquer)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Apply (keep it in the list)</source>
        <translation>Appliquer (la garder dans la liste)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Drop (throw away)...</source>
        <translation>Drop (supprimer)...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Drop stash</source>
        <translation>Supprimer la remise</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Throw away these put-aside changes? Undo brings them back.</source>
        <translation>Jeter ces modifications mises de côté&#x202f;? Annuler les restaure.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Drop</source>
        <translation>Supprimer</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Create branch here...</source>
        <translation>Créer une branche ici...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>New branch</source>
        <translation>Nouvelle branche</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Name of the new branch at %1:</source>
        <translation>Nom de la nouvelle branche sur %1&#xa0;:</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>Copy commit id</source>
        <translation>Copier l&apos;ID du commit</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Show changes</source>
        <translation>Afficher les modifications</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open file</source>
        <translation>Ouvrir le fichier</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Discard changes...</source>
        <translation>Abandonner les modifications...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Discard changes</source>
        <translation>Abandonner les modifications</translation>
    </message>
    <message>
        <source>Throw away your changes to %1? Notepatra keeps a copy first, so Undo brings them back.</source>
        <translation type="vanished">Jeter vos modifications de %1&#x202f;? Notepatra en garde d&apos;abord une copie&#xa0;: Annuler les restaure.</translation>
    </message>
</context>
<context>
    <name>GitTrustHostDialog</name>
    <message>
        <location filename="../src/gittool_dialogs.cpp" line="-102"/>
        <source>Trust this server?</source>
        <translation>Faire confiance à ce serveur&#x202f;?</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>This computer hasn&apos;t connected to &lt;b&gt;%1&lt;/b&gt; before, and its key couldn&apos;t be read.</source>
        <translation>Cet ordinateur ne s&apos;est jamais connecté à &lt;b&gt;%1&lt;/b&gt;, et sa clé n&apos;a pas pu être lue.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>This computer hasn&apos;t connected to &lt;b&gt;%1&lt;/b&gt; before. ssh only signs in to a server you have said you trust. The server identifies itself with:</source>
        <translation>Cet ordinateur ne s&apos;est jamais connecté à &lt;b&gt;%1&lt;/b&gt;. ssh ne se connecte qu&apos;à un serveur auquel vous avez dit faire confiance. Le serveur s&apos;identifie avec&#xa0;:</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>The server key&apos;s fingerprint. Select it to copy.</source>
        <translation>L&apos;empreinte de la clé du serveur. Sélectionnez-la pour la copier.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>You can also accept it from a terminal: ssh -T git@%1</source>
        <translation>Vous pouvez aussi l&apos;accepter depuis un terminal&#xa0;: ssh -T git@%1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>This is NOT the key %1 publishes. Something between you and the server may be answering in its place. Don&apos;t go on from this network.</source>
        <translation>Ce n&apos;est PAS la clé que publie %1. Quelque chose entre vous et le serveur répond peut-être à sa place. Ne continuez pas depuis ce réseau.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>This matches the key %1 publishes.</source>
        <translation>Cela correspond à la clé que publie %1.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Compare it with the fingerprint the server&apos;s owner publishes (hosts list theirs in their SSH help) before you trust it.</source>
        <translation>Comparez-la avec l&apos;empreinte publiée par le propriétaire du serveur (les hébergeurs indiquent la leur dans leur aide SSH) avant de lui faire confiance.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Trusting it adds the server to this computer&apos;s list of known servers (known_hosts). Then your key&apos;s passphrase is asked for, if it has one.</source>
        <translation>Si vous lui faites confiance, le serveur est ajouté à la liste des serveurs connus de cet ordinateur (known_hosts). Ensuite, la phrase de passe de votre clé vous est demandée, si elle en a une.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Cancel</source>
        <translation>Annuler</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Don&apos;t connect. Nothing is changed.</source>
        <translation>Ne pas se connecter. Rien n&apos;est modifié.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Trust and continue</source>
        <translation>Faire confiance et continuer</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Remember this server and go on with what you started.</source>
        <translation>Retenir ce serveur et poursuivre ce que vous avez commencé.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>There is no key that can be trusted.</source>
        <translation>Il n&apos;y a aucune clé à laquelle faire confiance.</translation>
    </message>
</context>
<context>
    <name>GitUndoDialog</name>
    <message>
        <location line="+1612"/>
        <source>Undo: %1</source>
        <translation>Annuler&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>This puts things back as they were before:</source>
        <translation>Cela remet tout comme avant&#xa0;:</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>How should this be undone?</source>
        <translation>Comment annuler ceci&#x202f;?</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>This rewrites the branch on the server. Anyone who already fetched it will have commits the server no longer has.</source>
        <translation>Cela réécrit la branche sur le serveur. Ceux qui l&apos;ont déjà récupérée auront des commits que le serveur n&apos;a plus.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>I understand, move the server back</source>
        <translation>J&apos;ai compris, ramener le serveur en arrière</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>undo</source>
        <translation>annuler</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Type %1 to go ahead:</source>
        <translation>Tapez %1 pour continuer&#xa0;:</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Type %1 to go ahead</source>
        <translation>Tapez %1 pour continuer</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Undo changes your files or branches, so it asks for a word first.</source>
        <translation>Annuler modifie vos fichiers ou vos branches&#xa0;: un mot est donc demandé d&apos;abord.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Cancel</source>
        <translation>Annuler</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Undo</source>
        <translation>Annuler</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Put things back as described above. Type the word first.</source>
        <translation>Tout remettre comme décrit ci-dessus. Tapez d&apos;abord le mot.</translation>
    </message>
    <message>
        <location line="+59"/>
        <source>Put things back as described above.</source>
        <translation>Tout remettre comme décrit ci-dessus.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Type %1 above first.</source>
        <translation>Tapez d&apos;abord %1 ci-dessus.</translation>
    </message>
</context>
<context>
    <name>GutterHunkPopup</name>
    <message>
        <location filename="../src/gutter_hunk_popup.cpp" line="+78"/>
        <source>Hunk · lines %1–%2</source>
        <translation>Bloc · lignes %1–%2</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Deletion at line %1</source>
        <translation>Suppression à la ligne %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Hunk · line %1</source>
        <translation>Bloc · ligne %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Stage Hunk</source>
        <translation>Indexer le bloc</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Revert Hunk</source>
        <translation>Annuler le bloc</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy Diff</source>
        <translation>Copier le diff</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>git apply --cached for this hunk only</source>
        <translation>git apply --cached pour ce bloc uniquement</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>git apply --reverse — discard this hunk in the working copy</source>
        <translation>git apply --reverse — abandonner ce bloc dans la copie de travail</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy unified-diff text to clipboard</source>
        <translation>Copier le texte du diff unifié dans le presse-papiers</translation>
    </message>
    <message>
        <location line="+62"/>
        <source>Stage failed (%1): %2</source>
        <translation>Échec de l&apos;indexation (%1)&#xa0;: %2</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Revert failed (%1): %2</source>
        <translation>Échec de l&apos;annulation (%1)&#xa0;: %2</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Cannot synthesize patch (%1).</source>
        <translation>Impossible de générer le correctif (%1).</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Copied!</source>
        <translation>Copié&#x202f;!</translation>
    </message>
</context>
<context>
    <name>HexEditorDialog</name>
    <message>
        <location filename="../src/hexeditor.cpp" line="+20"/>
        <source>Hex Editor — %1</source>
        <translation>Éditeur hexadécimal — %1</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Close</source>
        <translation>Fermer</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Error: Cannot open file</source>
        <translation>Erreur&#xa0;: impossible d&apos;ouvrir le fichier</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>File: %1 | Size: %2 bytes | Showing: %3 bytes</source>
        <translation>Fichier&#xa0;: %1 | Taille&#xa0;: %2 octets | Affichés&#xa0;: %3 octets</translation>
    </message>
    <message>
        <location line="+46"/>
        <source>&lt;br&gt;&lt;span style=&apos;color:#DCDCAA;&apos;&gt;[Showing first %1 of %2 bytes]&lt;/span&gt;</source>
        <translation>&lt;br&gt;&lt;span style=&apos;color:#DCDCAA;&apos;&gt;[Affichage des %1 premiers octets sur %2]&lt;/span&gt;</translation>
    </message>
</context>
<context>
    <name>HttpEditorSupport</name>
    <message>
        <location filename="../src/http_editor_support.cpp" line="+98"/>
        <source>Send Request</source>
        <translation>Envoyer la requête</translation>
    </message>
</context>
<context>
    <name>HttpFile</name>
    <message>
        <location filename="../src/http_file.cpp" line="+370"/>
        <source>%1 at offset %2</source>
        <translation>%1 à la position %2</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>top level is not an object</source>
        <translation>le niveau supérieur n&apos;est pas un objet</translation>
    </message>
</context>
<context>
    <name>InlineEditDialog</name>
    <message>
        <location filename="../src/inlineedit.cpp" line="+51"/>
        <source>Inline Edit</source>
        <translation>Modification intégrée</translation>
    </message>
    <message numerus="yes">
        <location line="+20"/>
        <source>%1 · %n line(s)</source>
        <extracomment>%1 = language name, %n = number of selected lines</extracomment>
        <translation>
            <numerusform>%1 · %n ligne</numerusform>
            <numerusform>%1 · %n lignes</numerusform>
        </translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Tell me what you want… (e.g. &quot;convert to async/await&quot;, &quot;add error handling&quot;, &quot;rewrite as one expression&quot;)</source>
        <translation>Dites-moi ce que vous voulez… (ex. «&#xa0;convertir en async/await&#xa0;», «&#xa0;ajouter la gestion des erreurs&#xa0;», «&#xa0;réécrire en une seule expression&#xa0;»)</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+36"/>
        <location line="+52"/>
        <source>Cancel</source>
        <translation>Annuler</translation>
    </message>
    <message>
        <location line="-87"/>
        <source>Send</source>
        <translation>Envoyer</translation>
    </message>
    <message>
        <location line="+23"/>
        <location line="+148"/>
        <source>Generating…</source>
        <translation>Génération…</translation>
    </message>
    <message>
        <location line="-89"/>
        <source>&lt;span style=&apos;color:%1&apos;&gt;red&lt;/span&gt; = removed · &lt;span style=&apos;color:%2&apos;&gt;green&lt;/span&gt; = added</source>
        <translation>&lt;span style=&apos;color:%1&apos;&gt;rouge&lt;/span&gt; = supprimé · &lt;span style=&apos;color:%2&apos;&gt;vert&lt;/span&gt; = ajouté</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Apply</source>
        <translation>Appliquer</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Close</source>
        <translation>Fermer</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Retry</source>
        <translation>Réessayer</translation>
    </message>
    <message>
        <location line="+92"/>
        <source>AI returned an empty response. Try a different instruction or model.</source>
        <translation>L&apos;IA a renvoyé une réponse vide. Essayez une autre instruction ou un autre modèle.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>AI request failed: %1</source>
        <translation>La requête IA a échoué&#xa0;: %1</translation>
    </message>
</context>
<context>
    <name>InstallKind</name>
    <message>
        <location filename="../src/install_kind.cpp" line="+99"/>
        <source>MSI installer</source>
        <translation>Programme d&apos;installation MSI</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>per-user setup</source>
        <translation>installation par utilisateur</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>portable zip</source>
        <translation>zip portable</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>unknown</source>
        <comment>install kind</comment>
        <translation>inconnu</translation>
    </message>
</context>
<context>
    <name>MainWindow</name>
    <message>
        <location filename="../src/mainwindow.cpp" line="+1014"/>
        <source>&lt;h1&gt;Notepatra Help Guide&lt;/h1&gt;
&lt;p&gt;Open this guide from the top &lt;b&gt;?&lt;/b&gt; menu whenever you need to understand what a built-in tool does or where a feature lives. The icon row exposes the major workflows quickly; the menus expose the rest of the editor.&lt;/p&gt;

</source>
        <translation>&lt;h1&gt;Guide d&apos;aide de Notepatra&lt;/h1&gt;
&lt;p&gt;Ouvrez ce guide depuis le menu &lt;b&gt;?&lt;/b&gt; en haut chaque fois que vous avez besoin de comprendre ce que fait un outil intégré ou de trouver une fonctionnalité. La rangée d&apos;icônes donne un accès rapide aux principaux usages&#x202f;; les menus donnent accès au reste de l&apos;éditeur.&lt;/p&gt;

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
        <translation>&lt;h2&gt;Prise en main&lt;/h2&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Créer et ouvrir des fichiers&#xa0;:&lt;/b&gt; utilisez &lt;code&gt;Ctrl+N&lt;/code&gt;, &lt;code&gt;Ctrl+O&lt;/code&gt;, le glisser-déposer ou le menu Fichier.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Enregistrer et restaurer votre travail&#xa0;:&lt;/b&gt; la restauration de session et la récupération après plantage sont intégrées. Les fichiers modifiés sont enregistrés automatiquement dans un stockage de récupération.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Navigation dans l&apos;espace de travail&#xa0;:&lt;/b&gt; ouvrez un dossier comme espace de travail et parcourez les fichiers depuis la barre latérale avec &lt;code&gt;Ctrl+Shift+E&lt;/code&gt;.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Barre d&apos;état&#xa0;:&lt;/b&gt; la barre du bas affiche la ligne, la colonne, le langage, l&apos;encodage, le mode de fin de ligne, le nombre de lignes, la longueur et le nombre de mots.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Où trouver les fonctionnalités&#xa0;:&lt;/b&gt; utilisez la rangée d&apos;icônes pour les principaux outils intégrés, le menu &lt;b&gt;Outils&lt;/b&gt; pour les outils intégrés et les panneaux de mise en forme, le menu &lt;b&gt;Utilitaires&lt;/b&gt; pour les petits assistants et le menu &lt;b&gt;Plugins&lt;/b&gt; pour les plugins que vous installez. Sous macOS, Utilitaires et Plugins se trouvent à la fin du menu Outils.&lt;/li&gt;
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
        <translation>&lt;h2&gt;Édition de base&lt;/h2&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Coloration syntaxique&#xa0;:&lt;/b&gt; utilisez le menu Langage ou la détection par extension de fichier. Notepatra prend en charge un large éventail d&apos;analyseurs lexicaux, dont Python, JavaScript, C/C++, Java, SQL, JSON, HTML, CSS, Bash, YAML, Markdown, Lua et bien d&apos;autres.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Outils d&apos;édition de code&#xa0;:&lt;/b&gt; annuler/rétablir, édition multi-onglets, correspondance des accolades, signets, duplication et déplacement de lignes, basculement des commentaires, nettoyage des espaces, conversion des fins de ligne et de la casse sont intégrés.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Recherche&#xa0;:&lt;/b&gt; rechercher, remplacer, recherche par regex, recherche dans les fichiers, aller à la ligne, navigation entre signets et dans le panneau des résultats sont intégrés.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Contrôles d&apos;affichage&#xa0;:&lt;/b&gt; retour automatique à la ligne, repli/dépli, marqueurs d&apos;espaces et de fins de ligne, repères de retrait, zoom et plein écran sont disponibles dans le menu Affichage.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Thèmes et polices&#xa0;:&lt;/b&gt; basculez entre Clair, Sombre et Monokai depuis &lt;b&gt;Paramètres &amp;gt; Thème&lt;/b&gt;. Les polices par défaut de l&apos;éditeur sont réglées pour être plus calmes et reposantes pour les yeux dans toute l&apos;application.&lt;/li&gt;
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
        <translation type="vanished">&lt;h2&gt;Rangée d&apos;outils intégrés&lt;/h2&gt;
&lt;h3&gt;Assistant IA&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;S&apos;ouvre dans un onglet et fonctionne avec les modèles Ollama locaux.&lt;/li&gt;
&lt;li&gt;Utilisez-le pour expliquer du code, trouver des bogues, refactoriser, générer des tests, ajouter des commentaires, traduire, optimiser et rédiger de la documentation.&lt;/li&gt;
&lt;li&gt;Le bouton trombone joint des fichiers texte, des images, des PDF et des documents Office comme contexte supplémentaire de l&apos;invite.&lt;/li&gt;
&lt;li&gt;Le bouton microphone permet la dictée vocale lorsque l&apos;enregistrement local et la CLI &lt;code&gt;whisper&lt;/code&gt; sont disponibles.&lt;/li&gt;
&lt;li&gt;Le bouton &lt;code&gt;Réinitialiser&lt;/code&gt; efface la discussion affichée et l&apos;état de session de l&apos;assistant.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Journal des interactions IA&#xa0;:&lt;/b&gt; chaque requête et réponse échangée avec un moteur d&apos;IA — local ou cloud, y compris l&apos;extraction de Noter — est enregistrée pendant 7 jours dans &lt;b&gt;Outils &amp;gt; Journal des interactions IA…&lt;/b&gt;, un tableau d&apos;audit consultable dont les identifiants sont effacés. Il est activé par défaut et peut être désactivé dans &lt;b&gt;Paramètres &amp;gt; IA&lt;/b&gt;.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Terminal&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;Ouvre un onglet de terminal intégré, généralement placé dans le répertoire du fichier actuel.&lt;/li&gt;
&lt;li&gt;Pratique pour les commandes de compilation, git, les gestionnaires de paquets et les petites tâches shell.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Comparer&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;Ouvrez des comparaisons côte à côte de fichiers ou d&apos;onglets depuis l&apos;entrée Comparer.&lt;/li&gt;
&lt;li&gt;Les boutons de navigation passent d&apos;une différence à l&apos;autre, et &lt;code&gt;Recomparer&lt;/code&gt; recalcule le diff après des modifications.&lt;/li&gt;
&lt;li&gt;Les lignes modifiées et les modifications au niveau des caractères sont mises en évidence séparément, pour repérer à la fois les lignes et les caractères modifiés.&lt;/li&gt;
&lt;li&gt;Utilisez le bouton de verrouillage pour déverrouiller les volets, corrigez directement en mode comparaison, puis appuyez sur &lt;code&gt;Recomparer&lt;/code&gt;.&lt;/li&gt;
&lt;li&gt;La barre d&apos;aperçu donne une carte visuelle rapide de l&apos;emplacement des différences dans les deux fichiers.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;JSON / HTML / SQL / Crochets&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Outils JSON&#xa0;:&lt;/b&gt; mettre en forme, minifier, corriger du JSON mal formé, comparer la sortie avant/après et, en option, utiliser la correction par IA locale.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Outils HTML&#xa0;:&lt;/b&gt; mettre en forme et nettoyer du contenu HTML dans un panneau dédié.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Mise en forme SQL&#xa0;:&lt;/b&gt; mise en forme SQL en majuscules/minuscules et comparaison avant/après.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Outils de crochets&#xa0;:&lt;/b&gt; correspondance des crochets et aides à l&apos;édition structurelle pour nettoyer le code.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;REST et Git&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Client REST&#xa0;:&lt;/b&gt; dans un fichier &lt;code&gt;.http&lt;/code&gt; / &lt;code&gt;.rest&lt;/code&gt;, &lt;code&gt;%9&lt;/code&gt; (Outils &amp;gt; Envoyer la requête) envoie la requête sous le curseur&#x202f;; &lt;code&gt;{{variables}}&lt;/code&gt;, environnements depuis &lt;code&gt;http-client.env.json&lt;/code&gt;, Importer cURL / Copier en cURL et historique des requêtes.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Marge Git&#xa0;:&lt;/b&gt; les fichiers modifiés affichent des marqueurs de lignes modifiées directement dans la marge de l&apos;éditeur.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Noter&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;code&gt;Ctrl+Alt+N&lt;/code&gt; (ou la rangée d&apos;icônes, ou &lt;b&gt;Outils &amp;gt; Noter — Meeting Thinkpad&lt;/b&gt;) affiche ou masque Noter&#xa0;: la commande ouvre l&apos;onglet, et la relancer quand l&apos;onglet a le focus le ferme. Noter est un espace de réunion à deux volets (liste des notes à gauche, éditeur à droite). Entièrement local — les notes se trouvent dans &lt;code&gt;~/Documents/Notepatra/Noter/&lt;/code&gt;, sans compte ni robot.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;+ Noter&lt;/b&gt; (ou &lt;code&gt;Ctrl+Alt+M&lt;/code&gt;) crée une note. Une petite barre d&apos;outils en haut insère les en-têtes de section &lt;b&gt;Action Items&lt;/b&gt; / &lt;b&gt;What I plan&lt;/b&gt; / &lt;b&gt;To-dos&lt;/b&gt; et des puces à cocher&#x202f;; cliquez sur une case pour la marquer comme faite et barrer la ligne.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Extraire&lt;/b&gt; (bouton du pied de page ou &lt;code&gt;Ctrl+Alt+E&lt;/code&gt;) exécute le moteur d&apos;IA configuré sur la note et renvoie un court &lt;b&gt;résumé&lt;/b&gt; ainsi que les &lt;b&gt;actions, décisions, questions et risques&lt;/b&gt;. Une action qui mentionne une heure («&#xa0;livrer la version demain à 10 h&#xa0;») revient avec cette date/heure pré-remplie.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Rappels&#xa0;:&lt;/b&gt; clic droit sur une note pour définir un rappel, ou planifiez des actions directement depuis Extraire (chacune avec un calendrier et un sélecteur d&apos;heure). Chaque rappel apparaît dans la section centrale &lt;b&gt;Rappels&lt;/b&gt; de la barre latérale, groupé en &lt;i&gt;En retard / Aujourd&apos;hui / Cette semaine / Plus tard&lt;/i&gt; — cliquez pour ouvrir la note, sur le crayon pour changer l&apos;heure, sur le ✕ pour supprimer. Les notifications de bureau se déclenchent à l&apos;échéance tant que Notepatra est en cours d&apos;exécution — l&apos;onglet Noter n&apos;a pas besoin d&apos;être ouvert. Les rappels arrivés à échéance pendant que Notepatra est fermé sont regroupés en une seule notification de rattrapage au lancement suivant. Relancer Extraire signale les éléments déjà planifiés pour éviter les doublons.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Raccourcis de Noter&lt;/b&gt; (actifs quand l&apos;onglet Noter a le focus)&#xa0;: &lt;code&gt;Ctrl+Alt+M&lt;/code&gt; nouvelle note, &lt;code&gt;Ctrl+Alt+J&lt;/code&gt; aller au champ de recherche des notes (passer rapidement d&apos;une note à l&apos;autre), &lt;code&gt;Ctrl+Alt+E&lt;/code&gt; Extraire, &lt;code&gt;Ctrl+Alt+T&lt;/code&gt; aller à la section Rappels de la barre latérale, &lt;code&gt;Ctrl+Alt+B&lt;/code&gt; afficher/masquer la barre latérale, &lt;code&gt;Ctrl+Alt+P&lt;/code&gt; détacher la note actuelle dans sa propre fenêtre, &lt;code&gt;F4&lt;/code&gt; cocher/décocher la case de la ligne actuelle. &lt;code&gt;Ctrl+Alt+N&lt;/code&gt; affiche ou masque l&apos;onglet Noter depuis n&apos;importe où.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Générateur de mots de passe&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;La rangée d&apos;icônes (à côté de &lt;b&gt;IA&lt;/b&gt;) ou &lt;b&gt;Outils &amp;gt; Générateur de mots de passe — Mots de passe / Phrases de passe / Clés SSH&lt;/b&gt; l&apos;affiche ou le masque&#xa0;: relancer la commande quand l&apos;onglet a le focus le ferme. Il fonctionne entièrement hors ligne — pas de téléchargement de liste de mots, pas d&apos;appel réseau, pas de serveur.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Trois pages&lt;/b&gt;, choisies dans la barre de gauche avec &lt;code&gt;Alt+1&lt;/code&gt;, &lt;code&gt;Alt+2&lt;/code&gt; et &lt;code&gt;Alt+3&lt;/code&gt;. &lt;i&gt;Mot de passe&lt;/i&gt; tire des caractères un par un parmi a-z, A-Z, 0-9 et un jeu de symboles sûr pour le shell (guillemets, barre oblique inverse, accent grave et barre verticale sont exclus pour qu&apos;un mot de passe survive à un collage dans une ligne de commande, un fichier YAML ou une chaîne de connexion)&#x202f;; vous pouvez ajouter vos propres caractères, exclure les caractères ambigus &lt;code&gt;0 O 1 l I&lt;/code&gt; et exiger au moins un caractère de chaque jeu. &lt;i&gt;Phrase de passe&lt;/i&gt; assemble des mots d&apos;une liste intégrée de 2&#xa0;048 mots, chaque mot vaut donc exactement 11 bits.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Clé SSH.&lt;/b&gt; Génère une paire OpenSSH — Ed25519 (recommandé), ECDSA P-256 / P-384, RSA 3072 / 4096 ou RSA 2048 (ancien) — avec une phrase de passe facultative qui chiffre la clé privée comme le fait &lt;code&gt;ssh-keygen&lt;/code&gt;. Le commentaire est laissé &lt;b&gt;vide&lt;/b&gt; exprès&#xa0;: &lt;code&gt;ssh-keygen&lt;/code&gt; y mettrait &lt;code&gt;user@host&lt;/code&gt;, ce qui recopie votre nom d&apos;utilisateur et le nom de votre machine dans chaque &lt;code&gt;authorized_keys&lt;/code&gt; où la clé est collée. La ligne publique et son empreinte SHA256 s&apos;affichent immédiatement&#x202f;; la clé privée reste masquée jusqu&apos;à ce que vous cochiez &lt;b&gt;Afficher la clé privée&lt;/b&gt;. &lt;b&gt;Enregistrer la clé privée…&lt;/b&gt; règle les droits du fichier à &lt;code&gt;0600&lt;/code&gt; avant l&apos;écriture, refuse d&apos;écraser un fichier existant et écrit le &lt;code&gt;.pub&lt;/code&gt; à côté. La génération a lieu hors du thread de l&apos;interface&#xa0;: RSA-4096 prend quelques secondes sans figer la fenêtre.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Le nombre de bits est le vrai.&lt;/b&gt; C&apos;est le logarithme en base 2 du nombre de valeurs distinctes que les paramètres actuels peuvent produire, pas une estimation de la complexité apparente du résultat. Cocher &lt;b&gt;Au moins un de chaque jeu&lt;/b&gt; fait légèrement baisser ce nombre — c&apos;est correct, car cette garantie exclut tous les mots de passe auxquels il manque un jeu.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Rien n&apos;est conservé.&lt;/b&gt; L&apos;onglet n&apos;est pas un éditeur&#xa0;: rien de ce qu&apos;il affiche n&apos;est écrit dans &lt;code&gt;session.json&lt;/code&gt;, envoyé à un moteur d&apos;IA ni lisible par un client MCP connecté. Rien n&apos;atteint le disque sauf si vous choisissez &lt;b&gt;Enregistrer la clé privée…&lt;/b&gt;. &lt;b&gt;Copier&lt;/b&gt; place la valeur dans le presse-papiers du système et l&apos;en retire au bout de 30 secondes, sauf si vous avez copié autre chose entre-temps — cet effacement s&apos;applique à la clé privée, pas à la clé publique. Utilisez &lt;b&gt;Insérer dans l&apos;éditeur&lt;/b&gt; ou &lt;b&gt;Ouvrir dans un nouvel onglet&lt;/b&gt; si vous voulez vraiment la placer dans un fichier.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;L&apos;aléa&lt;/b&gt; provient de la source aléatoire du système d&apos;exploitation, via le cœur Rust, pour les mots de passe, les phrases de passe comme pour les clés.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Volet d&apos;aperçu&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Affichage &amp;gt; Volet d&apos;aperçu&lt;/b&gt; (&lt;code&gt;%7&lt;/code&gt;, ou &lt;b&gt;Aperçu&lt;/b&gt; dans la rangée d&apos;icônes) ouvre à côté de l&apos;éditeur un volet qui affiche le rendu de l&apos;onglet actuel et vous suit quand vous changez d&apos;onglet.&lt;/li&gt;
&lt;li&gt;Les onglets &lt;b&gt;Markdown&lt;/b&gt; et &lt;b&gt;HTML&lt;/b&gt; sont rendus en direct pendant la saisie.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Rendu HTML&#xa0;:&lt;/b&gt; l&apos;édition Lite et toutes les versions macOS utilisent un rendu de base (HTML ancien et une petite partie du CSS, sans scripts)&#x202f;; l&apos;en-tête indique alors &lt;b&gt;Aperçu HTML (de base)&lt;/b&gt;. L&apos;édition Full sous Linux et Windows utilise un moteur de navigateur, scripts désactivés et sans rien charger depuis le réseau, et revient au rendu de base pour les fichiers de plus de 1,5 Mo environ. Une ligne sous l&apos;en-tête indique lequel vous voyez.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Ouvrir dans le navigateur&lt;/b&gt;, dans l&apos;en-tête du volet (onglets HTML uniquement), ouvre le fichier enregistré dans votre navigateur par défaut, qui affiche la vraie page. C&apos;est la dernière version enregistrée qui s&apos;affiche, enregistrez donc d&apos;abord&#x202f;; un onglet sans titre doit être enregistré avant de pouvoir être ouvert.&lt;/li&gt;
&lt;li&gt;Les &lt;b&gt;notebooks Jupyter&lt;/b&gt; (&lt;code&gt;.ipynb&lt;/code&gt;) s&apos;affichent en lecture seule&#xa0;: cellules Markdown et de code avec leurs sorties enregistrées.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Carnets SQL&#xa0;:&lt;/b&gt; un fichier SQL découpé par des lignes &lt;code&gt;-- %%&lt;/code&gt; devient une liste de cellules. Choisissez une connexion enregistrée, puis appuyez sur &lt;b&gt;Exécuter&lt;/b&gt; sur une cellule, sur &lt;b&gt;Tout exécuter&lt;/b&gt;, ou sur &lt;code&gt;%8&lt;/code&gt; dans l&apos;éditeur pour exécuter la cellule sous le curseur. Les cellules s&apos;exécutent une à une.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Analyste de données&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;Un mode du panneau IA&#xa0;: ouvrez le panneau (&lt;code&gt;%3&lt;/code&gt;) et choisissez &lt;b&gt;Données&lt;/b&gt;. Posez vos questions sur vos données avec des mots simples&#x202f;; l&apos;assistant interroge les fichiers CSV et vos connexions de base de données enregistrées, et dessine des graphiques dans la discussion.&lt;/li&gt;
&lt;li&gt;Le mode Données nécessite au moins une connexion enregistrée. Ajoutez-en une avec &lt;b&gt;Gérer les connexions…&lt;/b&gt; dans la ligne Données&#xa0;: SQLite, PostgreSQL, MySQL ou SQL Server, plus DuckDB dans l&apos;édition Full.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Diagramme&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Outils &amp;gt; Diagramme — Flux / ER / Système (.npd)&lt;/b&gt; (ou &lt;b&gt;Diagramme&lt;/b&gt; dans la rangée d&apos;icônes) affiche ou masque un onglet Diagramme&#xa0;: le texte &lt;code&gt;.npd&lt;/code&gt; d&apos;un côté, un canevas en direct de l&apos;autre.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Nouveau&lt;/b&gt; part d&apos;un modèle Organigramme, Diagramme ER ou Conception système. &lt;b&gt;Génération IA&lt;/b&gt; transforme une description en &lt;code&gt;.npd&lt;/code&gt; que vous vérifiez avant son insertion&#x202f;; &lt;b&gt;Importer Mermaid&lt;/b&gt; convertit un organigramme Mermaid collé.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Exporter&lt;/b&gt; produit du PNG, JPEG ou PDF, plus SVG et HTML quand la version inclut Qt SVG.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Module MCP annexe (notepatra-mcp)&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;code&gt;notepatra-mcp&lt;/code&gt; est un programme distinct et facultatif qui permet à Claude Desktop, Claude Code et d&apos;autres clients MCP de voir vos onglets ouverts, de rechercher, de lire les notes Noter et, avec votre approbation, de modifier et d&apos;enregistrer.&lt;/li&gt;
&lt;li&gt;Installez-le avec &lt;code&gt;cargo install notepatra-mcp&lt;/code&gt; ou depuis la page des versions, puis déclarez-le dans votre client avec l&apos;option &lt;code&gt;--socket&lt;/code&gt; pour qu&apos;il communique avec l&apos;éditeur en cours d&apos;exécution.&lt;/li&gt;
&lt;li&gt;Il est uniquement local&#xa0;: le client le démarre via stdio et il atteint Notepatra par un socket local propre à l&apos;utilisateur (un canal nommé sous Windows).&lt;/li&gt;
&lt;li&gt;Chaque écriture affiche une carte &lt;b&gt;Approuver / Refuser&lt;/b&gt; dans Notepatra et est refusée automatiquement si vous ne répondez pas. Les fichiers d&apos;identifiants (clés SSH, &lt;code&gt;.env&lt;/code&gt;, &lt;code&gt;*.pem&lt;/code&gt; et similaires) ne sont jamais lisibles par ce biais.&lt;/li&gt;
&lt;li&gt;Extraits de configuration pour chaque client&#xa0;: &lt;a href=&quot;https://notepatra.org/mcp.html&quot;&gt;notepatra.org/mcp.html&lt;/a&gt;.&lt;/li&gt;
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
        <translation type="vanished">&lt;h2&gt;Outils, utilitaires et panneaux&lt;/h2&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Outils Markdown&#xa0;:&lt;/b&gt; convertir des sélections en listes, tableaux, titres, liens et blocs de code.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Visionneuse hexadécimale&#xa0;:&lt;/b&gt; ouvrir un fichier enregistré en vue hexadécimale.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Outils de hachage&#xa0;:&lt;/b&gt; MD5, SHA-1, SHA-256 et SHA-512 sont disponibles dans &lt;b&gt;Outils&lt;/b&gt;.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Outils Base64&#xa0;:&lt;/b&gt; encoder ou décoder le texte sélectionné directement depuis le menu &lt;b&gt;Outils&lt;/b&gt;.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Outils de mesure&#xa0;:&lt;/b&gt; &lt;b&gt;Outils &amp;gt; Mesure&lt;/b&gt; permet d&apos;activer ou de désactiver les règles du document et la mesure en pixels par réticule quand vous en avez besoin.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Outils d&apos;encodage&#xa0;:&lt;/b&gt; UTF-8, BOM, UTF-16, les encodages historiques et la conversion des fins de ligne sont intégrés à la barre de menus.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Macros&#xa0;:&lt;/b&gt; enregistrez et rejouez des actions de l&apos;éditeur depuis le menu &lt;b&gt;Macro&lt;/b&gt;.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Plugins&#xa0;:&lt;/b&gt; les panneaux de mise en forme intégrés se trouvent dans le menu Outils&#x202f;; le menu Plugins liste les plugins compatibles que vous installez.&lt;/li&gt;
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
        <translation>&lt;h2&gt;Comportement des langages et des analyseurs lexicaux&lt;/h2&gt;
&lt;ul&gt;
&lt;li&gt;La détection du langage se base si possible sur l&apos;extension du fichier, mais vous pouvez la modifier à tout moment depuis le menu &lt;b&gt;Langage&lt;/b&gt;.&lt;/li&gt;
&lt;li&gt;Si un fichier utilise une extension peu courante, définissez une fois le langage manuellement pour bénéficier immédiatement du bon analyseur lexical, du repli et de la coloration des mots-clés.&lt;/li&gt;
&lt;li&gt;Le même style de langage et de thème doit rester cohérent entre les versions Linux, Windows, macOS et Linux ARM.&lt;/li&gt;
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
        <translation>&lt;h2&gt;Raccourcis utiles&lt;/h2&gt;
&lt;ul&gt;
&lt;li&gt;&lt;code&gt;Ctrl+N&lt;/code&gt; nouveau fichier, &lt;code&gt;Ctrl+O&lt;/code&gt; ouvrir, &lt;code&gt;Ctrl+S&lt;/code&gt; enregistrer, &lt;code&gt;Ctrl+W&lt;/code&gt; fermer l&apos;onglet&lt;/li&gt;
&lt;li&gt;&lt;code&gt;Ctrl+F&lt;/code&gt; rechercher, &lt;code&gt;%4&lt;/code&gt; remplacer, &lt;code&gt;Ctrl+Shift+F&lt;/code&gt; rechercher dans les fichiers, &lt;code&gt;Ctrl+G&lt;/code&gt; aller à la ligne&lt;/li&gt;
&lt;li&gt;&lt;code&gt;%3&lt;/code&gt; Assistant IA, &lt;code&gt;%5&lt;/code&gt; Terminal, &lt;code&gt;Ctrl+Shift+R&lt;/code&gt; Client REST, &lt;code&gt;%9&lt;/code&gt; Envoyer la requête (.http), &lt;code&gt;Ctrl+Shift+E&lt;/code&gt; Espace de travail&lt;/li&gt;
&lt;li&gt;&lt;code&gt;Ctrl+Alt+N&lt;/code&gt; afficher/masquer Noter, &lt;code&gt;Ctrl+Alt+M&lt;/code&gt; nouvelle note dans Noter (liste complète des raccourcis de Noter dans la section Noter ci-dessus)&lt;/li&gt;
&lt;li&gt;&lt;code&gt;%6&lt;/code&gt; plein écran, &lt;code&gt;Ctrl+=&lt;/code&gt; / &lt;code&gt;Ctrl+-&lt;/code&gt; zoom, &lt;code&gt;Ctrl+0&lt;/code&gt; réinitialiser le zoom&lt;/li&gt;
&lt;/ul&gt;

</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>&lt;h2&gt;Practical Tip&lt;/h2&gt;
&lt;p&gt;If you are unsure where a feature lives, first check the &lt;b&gt;Help&lt;/b&gt; menu for this guide and the shortcut list. Then use the icon row for the main workflows and the &lt;b&gt;Tools&lt;/b&gt; and &lt;b&gt;Utilities&lt;/b&gt; menus for the deeper editing and utility commands.&lt;/p&gt;
</source>
        <translation>&lt;h2&gt;Conseil pratique&lt;/h2&gt;
&lt;p&gt;Si vous ne savez pas où se trouve une fonctionnalité, consultez d&apos;abord le menu &lt;b&gt;Aide&lt;/b&gt; pour ce guide et la liste des raccourcis. Utilisez ensuite la rangée d&apos;icônes pour les principaux usages, et les menus &lt;b&gt;Outils&lt;/b&gt; et &lt;b&gt;Utilitaires&lt;/b&gt; pour les commandes d&apos;édition avancées et les utilitaires.&lt;/p&gt;
</translation>
    </message>
    <message>
        <location line="+265"/>
        <source>Toggle File Explorer · visible inside the AI dock when on (Ctrl+Shift+E)</source>
        <translation>Afficher/masquer l&apos;explorateur de fichiers · visible dans le panneau IA quand il est activé (Ctrl+Shift+E)</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>FILES</source>
        <translation>FICHIERS</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Click to toggle file explorer</source>
        <translation>Cliquez pour afficher/masquer l&apos;explorateur de fichiers</translation>
    </message>
    <message>
        <location line="+95"/>
        <source>Coding Mode — open something to work on</source>
        <translation>Mode Code — ouvrez quelque chose sur quoi travailler</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&lt;b&gt;Coding Mode&lt;/b&gt; works best with a folder or file open so the AI can read, edit, and run git operations against real workspace files.</source>
        <translation>Le &lt;b&gt;mode Code&lt;/b&gt; fonctionne mieux avec un dossier ou un fichier ouvert, pour que l&apos;IA puisse lire, modifier et exécuter des opérations git sur de vrais fichiers de l&apos;espace de travail.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Pick one — you can always change later:</source>
        <translation>Choisissez une option — vous pourrez toujours changer plus tard&#xa0;:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open Folder…</source>
        <translation>Ouvrir un dossier…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Open File…</source>
        <translation>Ouvrir un fichier…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Skip — continue without a workspace</source>
        <translation>Passer — continuer sans espace de travail</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Open Folder as Workspace</source>
        <translation>Ouvrir un dossier comme espace de travail</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Open File(s)</source>
        <translation>Ouvrir des fichiers</translation>
    </message>
    <message>
        <location line="+2243"/>
        <location line="+27"/>
        <source>Save failed</source>
        <translation>Échec de l&apos;enregistrement</translation>
    </message>
    <message>
        <location filename="../src/save_report.h" line="+44"/>
        <source>Could not write to:

%1</source>
        <translation>Impossible d&apos;écrire dans&#xa0;:

%1</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="-1955"/>
        <source>Restoring session...</source>
        <translation>Restauration de la session...</translation>
    </message>
    <message>
        <location line="+1639"/>
        <source>Could not open: %1 (not found or not a file)</source>
        <translation>Impossible d&apos;ouvrir&#xa0;: %1 (introuvable ou n&apos;est pas un fichier)</translation>
    </message>
    <message>
        <source>Could not write to:

%1

The file may be read-only, locked by another application, or you may lack write permission.</source>
        <translation type="vanished">Impossible d&apos;écrire dans&#xa0;:

%1

Le fichier est peut-être en lecture seule, verrouillé par une autre application, ou vous n&apos;avez peut-être pas l&apos;autorisation d&apos;écriture.</translation>
    </message>
    <message>
        <location line="+374"/>
        <source>Save As</source>
        <translation>Enregistrer sous</translation>
    </message>
    <message>
        <source>Could not write to:

%1

The path may be invalid, the target drive read-only, or you may lack write permission.</source>
        <translation type="vanished">Impossible d&apos;écrire dans&#xa0;:

%1

Le chemin est peut-être invalide, le lecteur cible en lecture seule, ou vous n&apos;avez peut-être pas l&apos;autorisation d&apos;écriture.</translation>
    </message>
    <message>
        <location line="+70"/>
        <location line="+55"/>
        <source>Save</source>
        <translation>Enregistrer</translation>
    </message>
    <message>
        <location line="-54"/>
        <location line="+55"/>
        <source>Save changes to %1?</source>
        <translation>Enregistrer les modifications de %1&#x202f;?</translation>
    </message>
    <message>
        <source>Could not write to:

%1

Close cancelled — your edits are still in the tab.</source>
        <translation type="vanished">Impossible d&apos;écrire dans&#xa0;:

%1

Fermeture annulée — vos modifications sont toujours dans l&apos;onglet.</translation>
    </message>
    <message>
        <location line="-39"/>
        <source>Save File</source>
        <translation>Enregistrer le fichier</translation>
    </message>
    <message>
        <source>Could not write to:

%1

Close cancelled.</source>
        <translation type="vanished">Impossible d&apos;écrire dans&#xa0;:

%1

Fermeture annulée.</translation>
    </message>
    <message>
        <location line="+202"/>
        <location line="+16"/>
        <location line="+5"/>
        <source>Rename</source>
        <translation>Renommer</translation>
    </message>
    <message>
        <location line="-20"/>
        <source>New filename:</source>
        <translation>Nouveau nom de fichier&#xa0;:</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>&quot;%1&quot; is not a valid file name. A name cannot contain a path separator.</source>
        <translation>«&#xa0;%1&#xa0;» n&apos;est pas un nom de fichier valide. Un nom ne peut pas contenir de séparateur de chemin.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>A file named &quot;%1&quot; already exists in this folder.

Nothing was renamed.</source>
        <translation>Un fichier nommé «&#xa0;%1&#xa0;» existe déjà dans ce dossier.

Rien n&apos;a été renommé.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Rename failed</source>
        <translation>Échec du renommage</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not rename &quot;%1&quot; to &quot;%2&quot;.

%3</source>
        <translation>Impossible de renommer «&#xa0;%1&#xa0;» en «&#xa0;%2&#xa0;».

%3</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>&amp;File</source>
        <translation>&amp;Fichier</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;New</source>
        <translation>&amp;Nouveau</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Open...</source>
        <translation>&amp;Ouvrir...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Open</source>
        <translation>Ouvrir</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>All Files (*)</source>
        <comment>file dialog filter: translate the words only; keep (*) and add no other ASCII parentheses</comment>
        <translation>Tous les fichiers (*)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open Folder as Workspace...</source>
        <translation>Ouvrir un dossier comme espace de travail...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open Folder</source>
        <translation>Ouvrir un dossier</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Reload from Disk</source>
        <translation>Recharger depuis le disque</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&amp;Save</source>
        <translation>&amp;Enregistrer</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save &amp;As...</source>
        <translation>Enregistrer &amp;sous...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save a Copy As...</source>
        <translation>Enregistrer une copie sous...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Save a Copy As</source>
        <translation>Enregistrer une copie sous</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Save All</source>
        <translation>Tout enregistrer</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Rename...</source>
        <translation>Renommer...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&amp;Close</source>
        <translation>&amp;Fermer</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close All</source>
        <translation>Tout fermer</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close All BUT This</source>
        <translation>Fermer tout sauf celui-ci</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Close All to the Left</source>
        <translation>Fermer tout à gauche</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Close All to the Right</source>
        <translation>Fermer tout à droite</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&amp;Print...</source>
        <translation>&amp;Imprimer...</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Recent &amp;Files</source>
        <translation>Fichiers &amp;récents</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>E&amp;xit</source>
        <translation>&amp;Quitter</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&amp;Edit</source>
        <translation>É&amp;dition</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Undo</source>
        <translation>Ann&amp;uler</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Redo</source>
        <translation>&amp;Rétablir</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Cu&amp;t</source>
        <translation>Cou&amp;per</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Copy</source>
        <translation>&amp;Copier</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Paste</source>
        <translation>C&amp;oller</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Delete</source>
        <translation>&amp;Supprimer</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Select &amp;All</source>
        <translation>Sélectionner &amp;tout</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy to Clipboard</source>
        <translation>Copier dans le presse-papiers</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy Full Path</source>
        <translation>Copier le chemin complet</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy Filename</source>
        <translation>Copier le nom du fichier</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy Directory</source>
        <translation>Copier le répertoire</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Convert Case to</source>
        <translation>Convertir la casse en</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;UPPERCASE</source>
        <translation>MAJ&amp;USCULES</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&amp;lowercase</source>
        <translation>minuscu&amp;les</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&amp;Proper Case</source>
        <translation>&amp;Majuscule à chaque mot</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&amp;Sentence case</source>
        <translation>Majuscule en début de phra&amp;se</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&amp;iNVERT cASE</source>
        <translation>&amp;iNVERSER lA cASSE</translation>
    </message>
    <message>
        <source>Line Opera&amp;tions</source>
        <translation type="vanished">Opérations sur les &amp;lignes</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>&amp;Duplicate Current Line</source>
        <translation>&amp;Dupliquer la ligne actuelle</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>D&amp;elete Current Line</source>
        <translation>Supprim&amp;er la ligne actuelle</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Move Line &amp;Up</source>
        <translation>Déplacer la ligne vers le &amp;haut</translation>
    </message>
    <message>
        <source>Move Line &amp;Down</source>
        <translation type="vanished">Déplacer la ligne vers le &amp;bas</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Sort Lexicographically &amp;Ascending</source>
        <translation>Trier par ordre lexicographique &amp;croissant</translation>
    </message>
    <message>
        <source>Sort Lexicographically &amp;Descending</source>
        <translation type="vanished">Trier par ordre lexicographique décroi&amp;ssant</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Sort as &amp;Integers Ascending</source>
        <translation>Trier comme ent&amp;iers, croissant</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Sort as Integers Descending</source>
        <translation>Trier comme entiers, décroissant</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Sort by &amp;Length Ascending</source>
        <translation>Trier par &amp;longueur, croissant</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Sort by Length Descending</source>
        <translation>Trier par longueur, décroissant</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&amp;Remove Duplicate Lines</source>
        <translation>Supp&amp;rimer les lignes en double</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Remove Consecutive Duplicate Lines</source>
        <translation>Supprimer les lignes consécutives en double</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Remove Empty Lines</source>
        <translation>Supprimer les lignes vides</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Remove Blank Lines</source>
        <translation>Supprimer les lignes vides ou blanches</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>&amp;Join Lines</source>
        <translation>&amp;Joindre les lignes</translation>
    </message>
    <message>
        <source>&amp;Reverse Line Order</source>
        <translation type="vanished">In&amp;verser l&apos;ordre des lignes</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Comment/Uncomment</source>
        <translation>Commenter/Décommenter</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle &amp;Line Comment</source>
        <translation>Basculer le commentaire de &amp;ligne</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Toggle &amp;Block Comment</source>
        <translation>Basculer le commentaire de &amp;bloc</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>&amp;Comment Line</source>
        <translation>Co&amp;mmenter la ligne</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&amp;Uncomment Line</source>
        <translation>&amp;Décommenter la ligne</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Co&amp;mment Block</source>
        <translation>Comm&amp;enter le bloc</translation>
    </message>
    <message>
        <source>Un&amp;comment Block</source>
        <translation type="vanished">Décomme&amp;nter le bloc</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Blank Operations</source>
        <translation>Opérations sur les blancs</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Trim &amp;Trailing Space</source>
        <translation>Supprimer les espaces de &amp;fin</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Trim &amp;Leading Space</source>
        <translation>Supprimer les espaces de &amp;début</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Trim &amp;Both</source>
        <translation>Supprimer les espaces aux deux e&amp;xtrémités</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>TAB to &amp;Space</source>
        <translation>TAB en e&amp;spaces</translation>
    </message>
    <message>
        <source>Space to TA&amp;B</source>
        <translation type="vanished">Espaces en TA&amp;B</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>EOL Conversion</source>
        <translation>Conversion des fins de ligne</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Insert</source>
        <translation>Insérer</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Date &amp;Time (short)  — 2026-04-20 13:45</source>
        <translation>Date e&amp;t heure (courte)  — 2026-04-20 13:45</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&amp;Date (yyyy-MM-dd)</source>
        <translation>&amp;Date (aaaa-MM-jj)</translation>
    </message>
    <message>
        <source>Date (long)  — April 20, 2026</source>
        <translation type="vanished">Date (longue)  — 20 avril 2026</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>T&amp;ime (HH:mm:ss)</source>
        <translation>&amp;Heure (HH:mm:ss)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>ISO 8601 timestamp</source>
        <translation>Horodatage ISO 8601</translation>
    </message>
    <message>
        <location line="+77"/>
        <source>&amp;Search</source>
        <translation>&amp;Rechercher</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Find...</source>
        <translation>&amp;Rechercher...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find in Files...</source>
        <translation>Rechercher dans les fichiers...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find &amp;Next</source>
        <translation>Rechercher le &amp;suivant</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Find &amp;Previous</source>
        <translation>Rechercher le &amp;précédent</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&amp;Replace...</source>
        <translation>Re&amp;mplacer...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Mark...</source>
        <translation>M&amp;arquer...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&amp;Go to Line...</source>
        <translation>Aller à la &amp;ligne...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Go to Matching &amp;Brace</source>
        <translation>Aller à l&apos;accolade &amp;correspondante</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Bookmarks</source>
        <translation>Signets</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle Bookmark</source>
        <translation>Basculer le signet</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Next Bookmark</source>
        <translation>Signet suivant</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Previous Bookmark</source>
        <translation>Signet précédent</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Clear All Bookmarks</source>
        <translation>Effacer tous les signets</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&amp;View</source>
        <translation>&amp;Affichage</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Always on Top</source>
        <translation>Toujours au premier plan</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Toggle Full-Screen Mode</source>
        <translation>Basculer le mode plein écran</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Preview Pane</source>
        <translation>Volet d&apos;aperçu</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>Run SQL Cell</source>
        <translation>Exécuter la cellule SQL</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Run SQL Cell and Advance</source>
        <translation>Exécuter la cellule SQL et passer à la suivante</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>Show Symbol</source>
        <translation>Afficher les symboles</translation>
    </message>
    <message>
        <location line="+38"/>
        <source>Show Space and Tab</source>
        <translation>Afficher les espaces et tabulations</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show End of Line</source>
        <translation>Afficher les fins de ligne</translation>
    </message>
    <message>
        <source>Show Non-Printing Characters</source>
        <translation type="vanished">Afficher les caractères non imprimables</translation>
    </message>
    <message>
        <source>Reveal invisible Unicode characters such as ZWSP, NBSP and bidirectional controls</source>
        <translation type="vanished">Révéler les caractères Unicode invisibles comme ZWSP, NBSP et les contrôles bidirectionnels</translation>
    </message>
    <message>
        <source>Show Control Characters &amp;&amp; Unicode EOL</source>
        <translation type="vanished">Afficher les caractères de contrôle &amp;&amp; les fins de ligne Unicode</translation>
    </message>
    <message>
        <source>Reveal C0/C1 control characters and NEL, LS and PS</source>
        <translation type="vanished">Révéler les caractères de contrôle C0/C1 ainsi que NEL, LS et PS</translation>
    </message>
    <message>
        <source>Show Every Other Invisible Character</source>
        <translation type="vanished">Afficher tous les autres caractères invisibles</translation>
    </message>
    <message>
        <source>Everything Notepad++&apos;s tables miss: variation selectors, tag characters, Hangul fillers and the rest of Unicode&apos;s format category</source>
        <translation type="vanished">Tout ce que les tables de Notepad++ ignorent&#xa0;: sélecteurs de variante, caractères d&apos;étiquette, caractères de remplissage Hangul et le reste de la catégorie «&#xa0;format&#xa0;» d&apos;Unicode</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Show All Characters</source>
        <translation>Afficher tous les caractères</translation>
    </message>
    <message>
        <source>Non-Printing Character Display</source>
        <translation type="vanished">Affichage des caractères non imprimables</translation>
    </message>
    <message>
        <source>Abbreviation</source>
        <translation type="vanished">Abréviation</translation>
    </message>
    <message>
        <location line="+38"/>
        <source>Draw U+200B as &quot;ZWSP&quot;</source>
        <translation>Afficher U+200B sous la forme «&#xa0;ZWSP&#xa0;»</translation>
    </message>
    <message>
        <source>Codepoint</source>
        <translation type="vanished">Point de code</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Draw U+200B as &quot;U+200B&quot;</source>
        <translation>Afficher U+200B sous la forme «&#xa0;U+200B&#xa0;»</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Show Indent Guide</source>
        <translation>Afficher les repères de retrait</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Show Wrap Symbol</source>
        <translation>Afficher le symbole de retour à la ligne</translation>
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
        <translation>Zoom avant</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Zoom Out</source>
        <translation>Zoom arrière</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Restore Default Zoom</source>
        <translation>Rétablir le zoom par défaut</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Word Wrap</source>
        <translation>Retour automatique à la ligne</translation>
    </message>
    <message>
        <location line="+26"/>
        <location line="+1"/>
        <source>Fold All</source>
        <translation>Tout replier</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Unfold All</source>
        <translation>Tout déplier</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Summary...</source>
        <translation>Résumé...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Summary</source>
        <translation>Résumé</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Path: %1
Lines: %2
Length: %3
Language: %4
Encoding: %5
EOL: %6</source>
        <translation>Chemin&#xa0;: %1
Lignes&#xa0;: %2
Longueur&#xa0;: %3
Langage&#xa0;: %4
Encodage&#xa0;: %5
Fin de ligne&#xa0;: %6</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>(unsaved)</source>
        <translation>(non enregistré)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Folder as Workspace</source>
        <translation>Dossier comme espace de travail</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Folder as Workspace requires Coding mode in the AI dock.</source>
        <translation>«&#xa0;Dossier comme espace de travail&#xa0;» nécessite le mode Code dans le panneau IA.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Function List</source>
        <translation>Liste des fonctions</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>&amp;Tools</source>
        <translation>&amp;Outils</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>AI</source>
        <translation>IA</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Dock AI Assistant on Right</source>
        <translation>Ancrer l&apos;Assistant IA à droite</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Toggle the AI Assistant as a right-side panel — 3-column layout with file tree on left, editor in middle.</source>
        <translation>Afficher/masquer l&apos;Assistant IA en panneau à droite — disposition en 3 colonnes avec l&apos;arborescence des fichiers à gauche et l&apos;éditeur au milieu.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>AI Assistant</source>
        <translation>Assistant IA</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Toggle the AI Assistant dock (right side). Persistent chat that sees all your open files + workspace. Configure backends in Settings → Preferences → AI.</source>
        <translation>Afficher/masquer le panneau de l&apos;Assistant IA (à droite). Discussion persistante qui voit tous vos fichiers ouverts et l&apos;espace de travail. Configurez les moteurs dans Paramètres → Préférences → IA.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>AI Interaction Log…</source>
        <translation>Journal des interactions IA…</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Audit every request/response sent to cloud or local LLMs in the last 7 days. SQLite-backed, credential-scrubbed, opt-out-able.</source>
        <translation>Auditer chaque requête/réponse envoyée aux LLM cloud ou locaux au cours des 7 derniers jours. Stocké dans SQLite, identifiants effacés, désactivable.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Search</source>
        <translation>Rechercher</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Recursively search file names AND file contents across a folder tree, streamed to a clickable tree.</source>
        <translation>Rechercher récursivement dans les noms ET le contenu des fichiers d&apos;une arborescence de dossiers, avec affichage progressif dans une arborescence cliquable.</translation>
    </message>
    <message>
        <location line="-3"/>
        <location line="+45"/>
        <source>Project Search</source>
        <translation>Recherche dans le projet</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Workflow</source>
        <translation>Flux de travail</translation>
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
        <translation>Ouvre un terminal dans un nouvel onglet.</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Markdown Converter</source>
        <translation>Convertisseur Markdown</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Selection → Markdown Table</source>
        <translation>Sélection → Tableau Markdown</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Selection → Markdown List</source>
        <translation>Sélection → Liste Markdown</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Selection → Markdown Code Block</source>
        <translation>Sélection → Bloc de code Markdown</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Selection → Bold</source>
        <translation>Sélection → Gras</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Selection → Italic</source>
        <translation>Sélection → Italique</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Selection → Link</source>
        <translation>Sélection → Lien</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Selection → Heading</source>
        <translation>Sélection → Titre</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>HTML → Markdown (strip tags)</source>
        <translation>HTML → Markdown (supprimer les balises)</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>REST Client (.http)</source>
        <translation>Client REST (.http)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Opens REST client in a new tab. Select HTTP request first.</source>
        <translation>Ouvre le client REST dans un nouvel onglet. Sélectionnez d&apos;abord la requête HTTP.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>REST Client</source>
        <translation>Client REST</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Send Request</source>
        <translation>Envoyer la requête</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Send the request under the caret in a .http or .rest file to the REST Client.</source>
        <translation>Envoyer au client REST la requête située sous le curseur dans un fichier .http ou .rest.</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>Noter — Meeting Thinkpad (toggle)</source>
        <translation>Noter — Meeting Thinkpad (afficher/masquer)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Toggle Noter — meeting notes with AI Extract (summary + action items) and reminders that fire while Notepatra is running. New note: Ctrl+Alt+M.</source>
        <translation>Afficher/masquer Noter — notes de réunion avec extraction par IA (résumé + actions) et rappels déclenchés tant que Notepatra est en cours d&apos;exécution. Nouvelle note&#xa0;: Ctrl+Alt+M.</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Diagram — Flow / ER / System (.npd)</source>
        <translation>Diagramme — Flux / ER / Système (.npd)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Author flow charts, ER diagrams and system designs in .npd text with a live canvas preview, AI generation, and PNG/SVG/PDF/HTML export.</source>
        <translation>Créez des organigrammes, des diagrammes ER et des conceptions système en texte .npd, avec aperçu en direct sur un canevas, génération par IA et exportation PNG/SVG/PDF/HTML.</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>Password Generator — Passwords / Passphrases / SSH keys</source>
        <translation>Générateur de mots de passe — Mots de passe / Phrases de passe / Clés SSH</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Generate random passwords, word passphrases or SSH key pairs (Ed25519, ECDSA, RSA) from the OS random source, with a live entropy readout. Nothing is written to disk until you save a key, and the clipboard self-clears.</source>
        <translation>Générez des mots de passe aléatoires, des phrases de passe ou des paires de clés SSH (Ed25519, ECDSA, RSA) à partir de la source aléatoire du système, avec affichage en direct de l&apos;entropie. Rien n&apos;est écrit sur le disque tant que vous n&apos;enregistrez pas une clé, et le presse-papiers s&apos;efface tout seul.</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>Hex Editor — View Binary</source>
        <translation>Éditeur hexadécimal — Afficher le binaire</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Hex Editor</source>
        <translation>Éditeur hexadécimal</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Save the file first to view in hex mode.</source>
        <translation>Enregistrez d&apos;abord le fichier pour l&apos;afficher en mode hexadécimal.</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>How AI Assistant Works...</source>
        <translation>Fonctionnement de l&apos;Assistant IA...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>AI Assistant — How It Works</source>
        <translation>Assistant IA — Fonctionnement</translation>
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
        <translation type="vanished">ASSISTANT IA (intégration Ollama)

Prérequis&#xa0;:
  1. Installer Ollama&#xa0;:  curl -fsSL https://ollama.com/install.sh | sh
  2. Télécharger un modèle&#xa0;:    ollama pull qwen3.5:9b
  3. Démarrer le serveur&#xa0;:    ollama serve

Utilisation&#xa0;:
  1. Sélectionnez du code dans l&apos;éditeur
  2. Ouvrez le panneau IA&#xa0;:  Ctrl+Shift+A
  3. Cliquez sur une action&#xa0;:
       Expliquer     — explique ce que fait le code
       Trouver les bogues — repère les problèmes et propose des corrections
       Refactoriser    — réécrit le code plus proprement
       Écrire des tests — génère des tests unitaires
       Ajouter des commentaires — annote le code
       Générer la doc — ajoute des docstrings/JSDoc
       Optimiser    — améliore les performances
       Traduire   — convertit vers un autre langage
  4. Ou tapez une invite personnalisée
  5. Cliquez sur «&#xa0;Insérer au curseur&#xa0;» ou «&#xa0;Remplacer la sélection&#xa0;»

Modèles&#xa0;: qwen3.5:9b (par défaut), llama3.2:3b, codellama:7b,
        deepseek-coder:6.7b, mistral:7b, phi3:mini

Tout le traitement est LOCAL. Rien ne quitte votre machine.</translation>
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
        <translation>&lt;h2&gt;Rangée d&apos;outils intégrés&lt;/h2&gt;
&lt;h3&gt;Assistant IA&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;S&apos;ouvre dans un panneau à droite et fonctionne avec des modèles locaux (Ollama, llama.cpp) ou un moteur cloud que vous ajoutez dans le panneau IA.&lt;/li&gt;
&lt;li&gt;Utilisez-le pour expliquer du code, trouver des bogues, refactoriser, générer des tests, ajouter des commentaires, traduire, optimiser et rédiger de la documentation.&lt;/li&gt;
&lt;li&gt;Le bouton trombone joint des fichiers texte, des images, des PDF et des documents Office comme contexte supplémentaire de l&apos;invite.&lt;/li&gt;
&lt;li&gt;Le bouton microphone permet la dictée vocale lorsque l&apos;enregistrement local et la CLI &lt;code&gt;whisper&lt;/code&gt; sont disponibles.&lt;/li&gt;
&lt;li&gt;Le bouton &lt;code&gt;Réinitialiser&lt;/code&gt; efface la discussion affichée et l&apos;état de session de l&apos;assistant.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Journal des interactions IA&#xa0;:&lt;/b&gt; chaque requête et réponse échangée avec un moteur d&apos;IA — local ou cloud, y compris l&apos;extraction de Noter — est enregistrée pendant 7 jours dans &lt;b&gt;Outils &amp;gt; Journal des interactions IA…&lt;/b&gt;, un tableau d&apos;audit consultable dont les identifiants sont effacés. Il est activé par défaut et peut être désactivé avec &lt;b&gt;Journaliser les interactions IA&lt;/b&gt; dans cette fenêtre.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Terminal&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;Ouvre un onglet de terminal intégré, généralement placé dans le répertoire du fichier actuel.&lt;/li&gt;
&lt;li&gt;Pratique pour les commandes de compilation, git, les gestionnaires de paquets et les petites tâches shell.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Comparer&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;Ouvrez des comparaisons côte à côte de fichiers ou d&apos;onglets depuis l&apos;entrée Comparer.&lt;/li&gt;
&lt;li&gt;Les boutons de navigation passent d&apos;une différence à l&apos;autre, et &lt;code&gt;Recomparer&lt;/code&gt; recalcule le diff après des modifications.&lt;/li&gt;
&lt;li&gt;Les lignes modifiées et les modifications au niveau des caractères sont mises en évidence séparément, pour repérer à la fois les lignes et les caractères modifiés.&lt;/li&gt;
&lt;li&gt;Utilisez le bouton de verrouillage pour déverrouiller les volets, corrigez directement en mode comparaison, puis appuyez sur &lt;code&gt;Recomparer&lt;/code&gt;.&lt;/li&gt;
&lt;li&gt;La barre d&apos;aperçu donne une carte visuelle rapide de l&apos;emplacement des différences dans les deux fichiers.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;JSON / HTML / SQL / Crochets&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Outils JSON&#xa0;:&lt;/b&gt; mettre en forme, minifier, corriger du JSON mal formé, comparer la sortie avant/après et, en option, utiliser la correction par IA locale.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Outils HTML&#xa0;:&lt;/b&gt; mettre en forme et nettoyer du contenu HTML dans un panneau dédié.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Mise en forme SQL&#xa0;:&lt;/b&gt; mise en forme SQL en majuscules/minuscules et comparaison avant/après.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Outils de crochets&#xa0;:&lt;/b&gt; correspondance des crochets et aides à l&apos;édition structurelle pour nettoyer le code.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;REST et Git&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Client REST&#xa0;:&lt;/b&gt; dans un fichier &lt;code&gt;.http&lt;/code&gt; / &lt;code&gt;.rest&lt;/code&gt;, &lt;code&gt;%9&lt;/code&gt; (Outils &amp;gt; Envoyer la requête) envoie la requête sous le curseur&#x202f;; &lt;code&gt;{{variables}}&lt;/code&gt;, environnements depuis &lt;code&gt;http-client.env.json&lt;/code&gt;, Importer cURL / Copier en cURL et historique des requêtes.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Marge Git&#xa0;:&lt;/b&gt; les fichiers modifiés affichent des marqueurs de lignes modifiées directement dans la marge de l&apos;éditeur.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Noter&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;code&gt;Ctrl+Alt+N&lt;/code&gt; (ou la rangée d&apos;icônes, ou &lt;b&gt;Outils &amp;gt; Noter — Meeting Thinkpad&lt;/b&gt;) affiche ou masque Noter&#xa0;: la commande ouvre l&apos;onglet, et la relancer quand l&apos;onglet a le focus le ferme. Noter est un espace de réunion à deux volets (liste des notes à gauche, éditeur à droite). Entièrement local — les notes se trouvent dans &lt;code&gt;~/Documents/Notepatra/Noter/&lt;/code&gt;, sans compte ni robot.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;+ Noter&lt;/b&gt; (ou &lt;code&gt;Ctrl+Alt+M&lt;/code&gt;) crée une note. Une petite barre d&apos;outils en haut insère les en-têtes de section &lt;b&gt;Action Items&lt;/b&gt; / &lt;b&gt;What I plan&lt;/b&gt; / &lt;b&gt;To-dos&lt;/b&gt; et des puces à cocher&#x202f;; cliquez sur une case pour la marquer comme faite et barrer la ligne.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Extraire&lt;/b&gt; (bouton du pied de page ou &lt;code&gt;Ctrl+Alt+E&lt;/code&gt;) exécute le moteur d&apos;IA configuré sur la note et renvoie un court &lt;b&gt;résumé&lt;/b&gt; ainsi que les &lt;b&gt;actions, décisions, questions et risques&lt;/b&gt;. Une action qui mentionne une heure («&#xa0;livrer la version demain à 10 h&#xa0;») revient avec cette date/heure pré-remplie.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Rappels&#xa0;:&lt;/b&gt; clic droit sur une note pour définir un rappel, ou planifiez des actions directement depuis Extraire (chacune avec un calendrier et un sélecteur d&apos;heure). Chaque rappel apparaît dans la section centrale &lt;b&gt;Rappels&lt;/b&gt; de la barre latérale, groupé en &lt;i&gt;En retard / Aujourd&apos;hui / Cette semaine / Plus tard&lt;/i&gt; — cliquez pour ouvrir la note, sur le crayon pour changer l&apos;heure, sur le ✕ pour supprimer. Les notifications de bureau se déclenchent à l&apos;échéance tant que Notepatra est en cours d&apos;exécution — l&apos;onglet Noter n&apos;a pas besoin d&apos;être ouvert. Les rappels arrivés à échéance pendant que Notepatra est fermé sont regroupés en une seule notification de rattrapage au lancement suivant. Relancer Extraire signale les éléments déjà planifiés pour éviter les doublons.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Raccourcis de Noter&lt;/b&gt; (actifs quand l&apos;onglet Noter a le focus)&#xa0;: &lt;code&gt;Ctrl+Alt+M&lt;/code&gt; nouvelle note, &lt;code&gt;Ctrl+Alt+J&lt;/code&gt; aller au champ de recherche des notes (passer rapidement d&apos;une note à l&apos;autre), &lt;code&gt;Ctrl+Alt+E&lt;/code&gt; Extraire, &lt;code&gt;Ctrl+Alt+T&lt;/code&gt; aller à la section Rappels de la barre latérale, &lt;code&gt;Ctrl+Alt+B&lt;/code&gt; afficher/masquer la barre latérale, &lt;code&gt;Ctrl+Alt+P&lt;/code&gt; détacher la note actuelle dans sa propre fenêtre, &lt;code&gt;F4&lt;/code&gt; cocher/décocher la case de la ligne actuelle. &lt;code&gt;Ctrl+Alt+N&lt;/code&gt; affiche ou masque l&apos;onglet Noter depuis n&apos;importe où.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Générateur de mots de passe&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;La rangée d&apos;icônes (à côté de &lt;b&gt;IA&lt;/b&gt;) ou &lt;b&gt;Outils &amp;gt; Générateur de mots de passe — Mots de passe / Phrases de passe / Clés SSH&lt;/b&gt; l&apos;affiche ou le masque&#xa0;: relancer la commande quand l&apos;onglet a le focus le ferme. Il fonctionne entièrement hors ligne — pas de téléchargement de liste de mots, pas d&apos;appel réseau, pas de serveur.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Trois pages&lt;/b&gt;, choisies dans la barre de gauche avec &lt;code&gt;Alt+1&lt;/code&gt;, &lt;code&gt;Alt+2&lt;/code&gt; et &lt;code&gt;Alt+3&lt;/code&gt;. &lt;i&gt;Mot de passe&lt;/i&gt; tire des caractères un par un parmi a-z, A-Z, 0-9 et un jeu de symboles sûr pour le shell (guillemets, barre oblique inverse, accent grave et barre verticale sont exclus pour qu&apos;un mot de passe survive à un collage dans une ligne de commande, un fichier YAML ou une chaîne de connexion)&#x202f;; vous pouvez ajouter vos propres caractères, exclure les caractères ambigus &lt;code&gt;0 O 1 l I&lt;/code&gt; et exiger au moins un caractère de chaque jeu. &lt;i&gt;Phrase de passe&lt;/i&gt; assemble des mots d&apos;une liste intégrée de 2&#xa0;048 mots, chaque mot vaut donc exactement 11 bits.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Clé SSH.&lt;/b&gt; Génère une paire OpenSSH — Ed25519 (recommandé), ECDSA P-256 / P-384, RSA 3072 / 4096 ou RSA 2048 (ancien) — avec une phrase de passe facultative qui chiffre la clé privée comme le fait &lt;code&gt;ssh-keygen&lt;/code&gt;. Le commentaire est laissé &lt;b&gt;vide&lt;/b&gt; exprès&#xa0;: &lt;code&gt;ssh-keygen&lt;/code&gt; y mettrait &lt;code&gt;user@host&lt;/code&gt;, ce qui recopie votre nom d&apos;utilisateur et le nom de votre machine dans chaque &lt;code&gt;authorized_keys&lt;/code&gt; où la clé est collée. La ligne publique et son empreinte SHA256 s&apos;affichent immédiatement&#x202f;; la clé privée reste masquée jusqu&apos;à ce que vous cochiez &lt;b&gt;Afficher la clé privée&lt;/b&gt;. &lt;b&gt;Enregistrer la clé privée…&lt;/b&gt; règle les droits du fichier à &lt;code&gt;0600&lt;/code&gt; avant l&apos;écriture, refuse d&apos;écraser un fichier existant et écrit le &lt;code&gt;.pub&lt;/code&gt; à côté. La génération a lieu hors du thread de l&apos;interface&#xa0;: RSA-4096 prend quelques secondes sans figer la fenêtre.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Le nombre de bits est le vrai.&lt;/b&gt; C&apos;est le logarithme en base 2 du nombre de valeurs distinctes que les paramètres actuels peuvent produire, pas une estimation de la complexité apparente du résultat. Cocher &lt;b&gt;Au moins un de chaque jeu&lt;/b&gt; fait légèrement baisser ce nombre — c&apos;est correct, car cette garantie exclut tous les mots de passe auxquels il manque un jeu.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Rien n&apos;est conservé.&lt;/b&gt; L&apos;onglet n&apos;est pas un éditeur&#xa0;: rien de ce qu&apos;il affiche n&apos;est écrit dans &lt;code&gt;session.json&lt;/code&gt;, envoyé à un moteur d&apos;IA ni lisible par un client MCP connecté. Rien n&apos;atteint le disque sauf si vous choisissez &lt;b&gt;Enregistrer la clé privée…&lt;/b&gt;. &lt;b&gt;Copier&lt;/b&gt; place la valeur dans le presse-papiers du système et l&apos;en retire au bout de 30 secondes, sauf si vous avez copié autre chose entre-temps — cet effacement s&apos;applique à la clé privée, pas à la clé publique. Utilisez &lt;b&gt;Insérer dans l&apos;éditeur&lt;/b&gt; ou &lt;b&gt;Ouvrir dans un nouvel onglet&lt;/b&gt; si vous voulez vraiment la placer dans un fichier.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;L&apos;aléa&lt;/b&gt; provient de la source aléatoire du système d&apos;exploitation, via le cœur Rust, pour les mots de passe, les phrases de passe comme pour les clés.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Volet d&apos;aperçu&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Affichage &amp;gt; Volet d&apos;aperçu&lt;/b&gt; (&lt;code&gt;%7&lt;/code&gt;, ou &lt;b&gt;Aperçu&lt;/b&gt; dans la rangée d&apos;icônes) ouvre à côté de l&apos;éditeur un volet qui affiche le rendu de l&apos;onglet actuel et vous suit quand vous changez d&apos;onglet.&lt;/li&gt;
&lt;li&gt;Les onglets &lt;b&gt;Markdown&lt;/b&gt; et &lt;b&gt;HTML&lt;/b&gt; sont rendus en direct pendant la saisie.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Rendu HTML&#xa0;:&lt;/b&gt; l&apos;édition Lite et toutes les versions macOS utilisent un rendu de base (HTML ancien et une petite partie du CSS, sans scripts)&#x202f;; l&apos;en-tête indique alors &lt;b&gt;Aperçu HTML (de base)&lt;/b&gt;. L&apos;édition Full sous Linux et Windows utilise un moteur de navigateur, scripts désactivés et sans rien charger depuis le réseau, et revient au rendu de base pour les fichiers de plus de 1,5 Mo environ. Une ligne sous l&apos;en-tête indique lequel vous voyez.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Ouvrir dans le navigateur&lt;/b&gt;, dans l&apos;en-tête du volet (onglets HTML uniquement), ouvre le fichier enregistré dans votre navigateur par défaut, qui affiche la vraie page. C&apos;est la dernière version enregistrée qui s&apos;affiche, enregistrez donc d&apos;abord&#x202f;; un onglet sans titre doit être enregistré avant de pouvoir être ouvert.&lt;/li&gt;
&lt;li&gt;Les &lt;b&gt;notebooks Jupyter&lt;/b&gt; (&lt;code&gt;.ipynb&lt;/code&gt;) s&apos;affichent en lecture seule&#xa0;: cellules Markdown et de code avec leurs sorties enregistrées.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Carnets SQL&#xa0;:&lt;/b&gt; un fichier SQL découpé par des lignes &lt;code&gt;-- %%&lt;/code&gt; devient une liste de cellules. Choisissez une connexion enregistrée, puis appuyez sur &lt;b&gt;Exécuter&lt;/b&gt; sur une cellule, sur &lt;b&gt;Tout exécuter&lt;/b&gt;, ou sur &lt;code&gt;%8&lt;/code&gt; dans l&apos;éditeur pour exécuter la cellule sous le curseur. Les cellules s&apos;exécutent une à une.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Analyste de données&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;Un mode du panneau IA&#xa0;: ouvrez le panneau (&lt;code&gt;%3&lt;/code&gt;) et choisissez &lt;b&gt;Données&lt;/b&gt;. Posez vos questions sur vos données avec des mots simples&#x202f;; l&apos;assistant interroge les fichiers CSV et vos connexions de base de données enregistrées, et dessine des graphiques dans la discussion.&lt;/li&gt;
&lt;li&gt;Le mode Données nécessite au moins une connexion enregistrée. Ajoutez-en une avec &lt;b&gt;Gérer les connexions…&lt;/b&gt; dans la ligne Données&#xa0;: SQLite, PostgreSQL, MySQL ou SQL Server, plus DuckDB dans l&apos;édition Full.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Diagramme&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Outils &amp;gt; Diagramme — Flux / ER / Système (.npd)&lt;/b&gt; (ou &lt;b&gt;Diagramme&lt;/b&gt; dans la rangée d&apos;icônes) affiche ou masque un onglet Diagramme&#xa0;: le texte &lt;code&gt;.npd&lt;/code&gt; d&apos;un côté, un canevas en direct de l&apos;autre.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Nouveau&lt;/b&gt; part d&apos;un modèle Organigramme, Diagramme ER ou Conception système. &lt;b&gt;Génération IA&lt;/b&gt; transforme une description en &lt;code&gt;.npd&lt;/code&gt; que vous vérifiez avant son insertion&#x202f;; &lt;b&gt;Importer Mermaid&lt;/b&gt; convertit un organigramme Mermaid collé.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Exporter&lt;/b&gt; produit du PNG, JPEG ou PDF, plus SVG et HTML quand la version inclut Qt SVG.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Module MCP annexe (notepatra-mcp)&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;code&gt;notepatra-mcp&lt;/code&gt; est un programme distinct et facultatif qui permet à Claude Desktop, Claude Code et d&apos;autres clients MCP de voir vos onglets ouverts, de rechercher, de lire les notes Noter et, avec votre approbation, de modifier et d&apos;enregistrer.&lt;/li&gt;
&lt;li&gt;Installez-le avec &lt;code&gt;cargo install notepatra-mcp&lt;/code&gt; ou depuis la page des versions, puis déclarez-le dans votre client avec l&apos;option &lt;code&gt;--socket&lt;/code&gt; pour qu&apos;il communique avec l&apos;éditeur en cours d&apos;exécution.&lt;/li&gt;
&lt;li&gt;Il est uniquement local&#xa0;: le client le démarre via stdio et il atteint Notepatra par un socket local propre à l&apos;utilisateur (un canal nommé sous Windows).&lt;/li&gt;
&lt;li&gt;Chaque écriture affiche une carte &lt;b&gt;Approuver / Refuser&lt;/b&gt; dans Notepatra et est refusée automatiquement si vous ne répondez pas. Les fichiers d&apos;identifiants (clés SSH, &lt;code&gt;.env&lt;/code&gt;, &lt;code&gt;*.pem&lt;/code&gt; et similaires) ne sont jamais lisibles par ce biais.&lt;/li&gt;
&lt;li&gt;Extraits de configuration pour chaque client&#xa0;: &lt;a href=&quot;https://notepatra.org/mcp.html&quot;&gt;notepatra.org/mcp.html&lt;/a&gt;.&lt;/li&gt;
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
&lt;li&gt;&lt;b&gt;Tahni&lt;/b&gt; est le client git intégré. Le bouton &lt;b&gt;Tahni&lt;/b&gt; de la rangée d&apos;icônes, &lt;b&gt;Outils &amp;gt; Tahni&lt;/b&gt; ou &lt;code&gt;%1&lt;/code&gt; l&apos;ouvre pour le dossier du fichier actuel&#xa0;: enregistrer des versions, changer de branche et fusionner des branches, lire l&apos;historique, faire push et pull, avec &lt;b&gt;Annuler&lt;/b&gt; pour chaque action.&lt;/li&gt;
&lt;li&gt;Il exécute &lt;code&gt;git&lt;/code&gt;, qui doit être installé. &lt;b&gt;Activité Git&lt;/b&gt; liste les commandes git lancées par chaque bouton&#x202f;; &lt;b&gt;Votre terminal&lt;/b&gt; accepte n&apos;importe quelle commande git, et les panneaux suivent.&lt;/li&gt;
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
        <translation>&lt;h2&gt;Outils, utilitaires et panneaux&lt;/h2&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Outils Markdown&#xa0;:&lt;/b&gt; convertir des sélections en listes, tableaux, titres, liens et blocs de code.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Visionneuse hexadécimale&#xa0;:&lt;/b&gt; ouvrir un fichier enregistré en vue hexadécimale.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Outils de hachage&#xa0;:&lt;/b&gt; MD5, SHA-1, SHA-256 et SHA-512 sont disponibles dans &lt;b&gt;Utilitaires&lt;/b&gt;.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Outils Base64&#xa0;:&lt;/b&gt; encoder ou décoder le texte sélectionné directement depuis le menu &lt;b&gt;Utilitaires&lt;/b&gt;.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Outils de mesure&#xa0;:&lt;/b&gt; &lt;b&gt;Utilitaires &amp;gt; Mesure&lt;/b&gt; permet d&apos;activer ou de désactiver les règles du document et la mesure en pixels par réticule quand vous en avez besoin.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Outils d&apos;encodage&#xa0;:&lt;/b&gt; UTF-8, BOM, UTF-16, les encodages historiques et la conversion des fins de ligne sont intégrés à la barre de menus.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Macros&#xa0;:&lt;/b&gt; enregistrez et rejouez des actions de l&apos;éditeur depuis le menu &lt;b&gt;Macro&lt;/b&gt;.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Plugins&#xa0;:&lt;/b&gt; les panneaux de mise en forme intégrés se trouvent dans le menu Outils&#x202f;; le menu Plugins liste les plugins compatibles que vous installez.&lt;/li&gt;
&lt;/ul&gt;

</translation>
    </message>
    <message>
        <location line="+2697"/>
        <source>Save as UTF-8</source>
        <translation>Enregistrer en UTF-8</translation>
    </message>
    <message>
        <location line="+44"/>
        <source>The file may be read-only, locked by another application, or you may lack write permission.</source>
        <translation>Le fichier est peut-être en lecture seule, verrouillé par une autre application, ou vous n&apos;avez peut-être pas l&apos;autorisation d&apos;écriture.</translation>
    </message>
    <message>
        <location line="+80"/>
        <source>The path may be invalid, the target drive read-only, or you may lack write permission.</source>
        <translation>Le chemin est peut-être invalide, le lecteur cible en lecture seule, ou vous n&apos;avez peut-être pas l&apos;autorisation d&apos;écriture.</translation>
    </message>
    <message>
        <location line="+36"/>
        <source>Close cancelled — your edits are still in the tab.</source>
        <translation>Fermeture annulée — vos modifications sont toujours dans l&apos;onglet.</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Close cancelled.</source>
        <translation>Fermeture annulée.</translation>
    </message>
    <message>
        <location line="+159"/>
        <source>Could not save the current changes first.</source>
        <translation>Impossible d&apos;enregistrer d&apos;abord les modifications en cours.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not save the current changes first: %1</source>
        <translation>Impossible d&apos;enregistrer d&apos;abord les modifications en cours&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+40"/>
        <source>Nothing was renamed.</source>
        <translation>Rien n&apos;a été renommé.</translation>
    </message>
    <message>
        <location line="+103"/>
        <source>The other files are still saved.</source>
        <translation>Les autres fichiers sont tout de même enregistrés.</translation>
    </message>
    <message>
        <location line="+84"/>
        <source>Normali&amp;ze Unicode (NFC)</source>
        <translation>&amp;Normaliser l&apos;Unicode (NFC)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Unicode in the selection normalized to NFC</source>
        <translation>Unicode de la sélection normalisé en NFC</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Unicode in the document normalized to NFC</source>
        <translation>Unicode du document normalisé en NFC</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The selection is already in NFC</source>
        <translation>La sélection est déjà en NFC</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The document is already in NFC</source>
        <translation>Le document est déjà en NFC</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&amp;Line Operations</source>
        <translation>Opérations sur les &amp;lignes</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Move Line Do&amp;wn</source>
        <translation>Déplacer la ligne vers le &amp;bas</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Sort Lexicographically Desce&amp;nding</source>
        <translation>Trier par ordre lexicographique décroi&amp;ssant</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Delete lines that have no characters at all. Lines with only spaces or tabs stay.</source>
        <translation>Supprime les lignes qui ne contiennent aucun caractère. Les lignes ne contenant que des espaces ou des tabulations sont conservées.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Delete empty lines and lines that have only whitespace (spaces, tabs).</source>
        <translation>Supprime les lignes vides et celles qui ne contiennent que des blancs (espaces, tabulations).</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Re&amp;verse Line Order</source>
        <translation>In&amp;verser l&apos;ordre des lignes</translation>
    </message>
    <message>
        <location line="+31"/>
        <source>Uncomment Bl&amp;ock</source>
        <translation>Décomme&amp;nter le bloc</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Space to T&amp;AB</source>
        <translation>Espaces en TA&amp;B</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Date (long)  — %1</source>
        <extracomment>%1 = an example long date (20 April 2026) as it will be inserted.</extracomment>
        <translation>Date (longue)  — %1</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>&amp;Emoji &amp;&amp; Symbols...</source>
        <translation>&amp;Emojis &amp;&amp; symboles...</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+13"/>
        <source>This field is read-only.</source>
        <translation>Ce champ est en lecture seule.</translation>
    </message>
    <message>
        <location line="-5"/>
        <source>Toggle &amp;Unicode Code / Character</source>
        <extracomment>Shortcut Alt+X: no top-level menu (File, Edit, ...) may use X as its Alt letter.</extracomment>
        <translation>Basculer code &amp;Unicode / caractère</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Hex code before the caret (1F525 or U+1F525) to its character, or the character before the caret to its code</source>
        <translation>Code hexadécimal avant le curseur (1F525 ou U+1F525) vers son caractère, ou caractère avant le curseur vers son code</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Phonetic T&amp;yping</source>
        <translation>Sa&amp;isie phonétique</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&amp;Phonetic Typing</source>
        <translation>&amp;Saisie phonétique</translation>
    </message>
    <message>
        <location line="+226"/>
        <source>Show Control Characters and Line Breaks</source>
        <translation>Afficher les caractères de contrôle et les sauts de ligne</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Control characters such as ESC and BEL, and the line breaks that are not CR or LF: vertical tab, form feed, next line, line and paragraph separator</source>
        <translation>Caractères de contrôle comme ESC et BEL, et sauts de ligne autres que CR ou LF&#xa0;: tabulation verticale, saut de page, ligne suivante, séparateurs de ligne et de paragraphe</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show Format Characters and Special Spaces</source>
        <translation>Afficher les caractères de mise en forme et les espaces spéciaux</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Zero-width and bidirectional formatting characters, the byte order mark, tag characters, and every space other than the plain one</source>
        <translation>Caractères de mise en forme de largeur nulle et bidirectionnels, l&apos;indicateur d&apos;ordre des octets, les caractères d&apos;étiquette et tous les espaces autres que l&apos;espace ordinaire</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show Default-Ignorable Characters</source>
        <translation>Afficher les caractères ignorables par défaut</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Characters Unicode lets a font draw as nothing: variation selectors, Hangul fillers, joiners and the format characters among them</source>
        <translation>Caractères qu&apos;Unicode autorise une police à ne pas dessiner&#xa0;: sélecteurs de variante, caractères de remplissage Hangul, liants et les caractères de mise en forme qui en font partie</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Symbol Labels</source>
        <translation>Étiquettes de symboles</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Short Name</source>
        <translation>Nom court</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Code Point</source>
        <translation>Point de code</translation>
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
        <translation>Ouvre Tahni, le client git intégré&#xa0;: enregistrer des versions, branches, historique, push et pull, avec Annuler pour chaque action.</translation>
    </message>
    <message>
        <location line="+225"/>
        <source>On-Screen Keyboard</source>
        <translation>Clavier visuel</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>A keyboard for every supported language that types into the editor: click its keys, or type on yours through its layout.</source>
        <translation>Un clavier pour chaque langue prise en charge, qui tape dans l&apos;éditeur&#xa0;: cliquez sur ses touches, ou tapez sur le vôtre selon sa disposition.</translation>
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
        <translation>ASSISTANT IA (intégration Ollama)

Prérequis&#xa0;:
  1. Installer Ollama&#xa0;:  curl -fsSL https://ollama.com/install.sh | sh
  2. Télécharger un modèle&#xa0;:    ollama pull qwen2.5-coder:3b
  3. Démarrer le serveur&#xa0;:    ollama serve

Utilisation&#xa0;:
  1. Sélectionnez du code dans l&apos;éditeur
  2. Ouvrez le panneau IA&#xa0;:  Ctrl+Shift+A
  3. Cliquez sur une action&#xa0;:
       Expliquer     — explique ce que fait le code
       Trouver les bogues — repère les problèmes et propose des corrections
       Refactoriser    — réécrit le code plus proprement
       Écrire des tests — génère des tests unitaires
       Ajouter des commentaires — annote le code
       Générer la doc — ajoute des docstrings/JSDoc
       Optimiser    — améliore les performances
       Traduire   — convertit vers un autre langage
  4. Ou tapez une invite personnalisée
  5. Cliquez sur «&#xa0;Insérer au curseur&#xa0;» ou «&#xa0;Remplacer la sélection&#xa0;»

Modèles&#xa0;: qwen2.5-coder:3b (par défaut), llama3.2:3b, codellama:7b,
        deepseek-coder:6.7b, mistral:7b, phi3:mini

Avec Ollama, tout le traitement est local. Rien ne quitte votre machine.</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>How REST Client Works...</source>
        <translation>Fonctionnement du client REST...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>REST Client — How It Works</source>
        <translation>Client REST — Fonctionnement</translation>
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
        <translation>CLIENT REST (fichiers .http)

Écrivez des requêtes HTTP dans l&apos;éditeur&#xa0;:

  GET https://api.github.com/users/octocat
  Authorization: Bearer YOUR_TOKEN

  ###

  POST https://api.example.com/data
  Content-Type: application/json

  {&quot;name&quot;: &quot;test&quot;, &quot;value&quot;: 42}

Utilisation&#xa0;:
  1. Enregistrez le fichier en .http ou .rest
  2. Placez le curseur dans une requête et appuyez sur %1
     (ou cliquez sur le marqueur vert, ou clic droit &gt; Envoyer la requête)
  3. L&apos;onglet Client REST affiche l&apos;état, le corps et les en-têtes

Variables&#xa0;: lignes @name = value, {{name}} n&apos;importe où, et
environnements depuis http-client.env.json à côté du fichier.
### sépare plusieurs requêtes dans un même fichier</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>F&amp;ormat</source>
        <translation>Forma&amp;t</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>E&amp;ncoding</source>
        <translation>E&amp;ncodage</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Reinterpret bytes as</source>
        <translation>Réinterpréter les octets comme</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Discard unsaved changes?</source>
        <translation>Abandonner les modifications non enregistrées&#x202f;?</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reinterpreting bytes as %1 will reload the file from disk and discard your unsaved edits.

Continue?</source>
        <translation>Réinterpréter les octets comme %1 rechargera le fichier depuis le disque et abandonnera vos modifications non enregistrées.

Continuer&#x202f;?</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Encoding error</source>
        <translation>Erreur d&apos;encodage</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not reload the file as %1. The codec may not be available.</source>
        <translation>Impossible de recharger le fichier en %1. Le codec n&apos;est peut-être pas disponible.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Convert to</source>
        <translation>Convertir en</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Cannot convert</source>
        <translation>Conversion impossible</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Convert to UTF-8 (legacy shortcut)</source>
        <translation>Convertir en UTF-8 (raccourci historique)</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>&amp;Language</source>
        <translation>&amp;Langage</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>SQL Dialects</source>
        <translation>Dialectes SQL</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>More Languages</source>
        <translation>Autres langages</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Settin&amp;gs</source>
        <translation>Paramètre&amp;s</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Preferences...</source>
        <translation>&amp;Préférences...</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Manage &amp;Fonts...</source>
        <translation>Gérer les p&amp;olices...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Download premium open-source fonts (JetBrains Mono, Fira Code, Cascadia Code, IBM Plex, Inter, Source Serif, …) to use as the editor or UI font.</source>
        <translation>Télécharger des polices open source de qualité (JetBrains Mono, Fira Code, Cascadia Code, IBM Plex, Inter, Source Serif, …) à utiliser comme police de l&apos;éditeur ou de l&apos;interface.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>&amp;Theme</source>
        <translation>&amp;Thème</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>System (follow OS)</source>
        <translation>Système (suivre l&apos;OS)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Light</source>
        <comment>theme</comment>
        <translation>Clair</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Dark</source>
        <comment>theme</comment>
        <translation>Sombre</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Tab Settings</source>
        <translation>Paramètres de tabulation</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Use Spaces</source>
        <translation>Utiliser des espaces</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Use Tabs</source>
        <translation>Utiliser des tabulations</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Tab Width: %1</source>
        <translation>Largeur de tabulation&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Util&amp;ities</source>
        <translation>&amp;Utilitaires</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Measurement</source>
        <translation>Mesure</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Document Rulers</source>
        <translation>Règles du document</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Crosshair Pixel Measure</source>
        <translation>Mesure en pixels par réticule</translation>
    </message>
    <message>
        <location line="+11"/>
        <location line="+7"/>
        <source>Hash</source>
        <translation>Hachage</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Base64 Encode</source>
        <translation>Encoder en Base64</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Base64 Decode</source>
        <translation>Décoder du Base64</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>URL Encode</source>
        <translation>Encoder l&apos;URL</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>URL Decode</source>
        <translation>Décoder l&apos;URL</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Format SQL</source>
        <translation>Mettre en forme le SQL</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Format SQL (lowercase)</source>
        <translation>Mettre en forme le SQL (minuscules)</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Compare with File...</source>
        <translation>Comparer avec un fichier...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Select file to compare</source>
        <translation>Sélectionner le fichier à comparer</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Current</source>
        <comment>compare pane: the current tab</comment>
        <translation>Actuel</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Compare Two Open Tabs...</source>
        <translation>Comparer deux onglets ouverts...</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+2782"/>
        <source>Compare</source>
        <translation>Comparer</translation>
    </message>
    <message>
        <location line="-2782"/>
        <source>Need at least 2 open tabs to compare.</source>
        <translation>Il faut au moins 2 onglets ouverts pour comparer.</translation>
    </message>
    <message>
        <location line="+35"/>
        <source>Formatters</source>
        <translation>Outils de mise en forme</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>SQL Formatter (inbuilt)</source>
        <translation>Mise en forme SQL (intégré)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>SQL Formatter</source>
        <translation>Mise en forme SQL</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Compare (inbuilt)</source>
        <translation>Comparer (intégré)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Compare two files or tabs side by side, with every difference marked.</source>
        <translation>Comparaison côte à côte de deux fichiers ou onglets, chaque différence étant marquée.</translation>
    </message>
    <message>
        <source>Working copy</source>
        <translation type="vanished">Copie de travail</translation>
    </message>
    <message>
        <source>Resolve conflicts — %1</source>
        <translation type="vanished">Résoudre les conflits — %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>JSON Tools (inbuilt)</source>
        <translation>Outils JSON (intégré)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+252"/>
        <source>JSON Tools</source>
        <translation>Outils JSON</translation>
    </message>
    <message>
        <location line="-237"/>
        <location line="+261"/>
        <location line="+218"/>
        <source>Show thinking (slower, may break format)</source>
        <translation>Afficher la réflexion (plus lent, peut casser le format)</translation>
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
        <translation>Correction IA (Ollama)</translation>
    </message>
    <message>
        <location line="-626"/>
        <location line="+254"/>
        <location line="+218"/>
        <source>Before</source>
        <translation>Avant</translation>
    </message>
    <message>
        <location line="-472"/>
        <location line="+254"/>
        <location line="+218"/>
        <source>After</source>
        <translation>Après</translation>
    </message>
    <message>
        <location line="-446"/>
        <source>Empty input — paste JSON into the panel below first</source>
        <translation>Entrée vide — collez d&apos;abord du JSON dans le panneau ci-dessous</translation>
    </message>
    <message>
        <location line="+12"/>
        <location line="+242"/>
        <location line="+218"/>
        <source>Ollama not running — start it: ollama serve</source>
        <translation>Ollama n&apos;est pas démarré — lancez-le&#xa0;: ollama serve</translation>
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
        <translation>Ollama n&apos;est pas démarré.

Installation&#xa0;:
  1. Installer&#xa0;:  curl -fsSL https://ollama.com/install.sh | sh
  2. Télécharger&#xa0;:     ollama pull qwen2.5:7b
  3. Démarrer&#xa0;:    ollama serve
  4. Cliquez à nouveau sur Correction IA</translation>
    </message>
    <message>
        <location line="-444"/>
        <location line="+240"/>
        <location line="+218"/>
        <source>No models installed — run: ollama pull qwen2.5:7b</source>
        <translation>Aucun modèle installé — exécutez&#xa0;: ollama pull qwen2.5:7b</translation>
    </message>
    <message>
        <location line="-451"/>
        <source>Asking %1 to fix the JSON (with reasoning)...</source>
        <translation>Demande à %1 de corriger le JSON (avec raisonnement)...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Asking %1 to fix the JSON...</source>
        <translation>Demande à %1 de corriger le JSON...</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+240"/>
        <location line="+218"/>
        <source>Asking %1...
</source>
        <translation>Demande à %1...
</translation>
    </message>
    <message>
        <location line="-396"/>
        <location line="+233"/>
        <location line="+220"/>
        <source>AI Fixing...</source>
        <translation>Correction IA en cours...</translation>
    </message>
    <message>
        <location line="-413"/>
        <location line="+224"/>
        <location line="+218"/>
        <source>(model returned empty response after stripping)

Raw response:
%1</source>
        <translation>(le modèle a renvoyé une réponse vide après nettoyage)

Réponse brute&#xa0;:
%1</translation>
    </message>
    <message>
        <location line="-441"/>
        <location line="+224"/>
        <location line="+218"/>
        <source>Failed: AI Fix returned an empty reply — try a different model or enable Show thinking</source>
        <translation>Échec&#xa0;: la correction IA a renvoyé une réponse vide — essayez un autre modèle ou activez Afficher la réflexion</translation>
    </message>
    <message>
        <location line="-436"/>
        <source>Failed: AI Fix — the model&apos;s reply is not valid JSON: %1 (the reply is shown below)</source>
        <translation>Échec&#xa0;: correction IA — la réponse du modèle n&apos;est pas du JSON valide&#xa0;: %1 (la réponse est affichée ci-dessous)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>reply is not valid JSON: %1</source>
        <translation>la réponse n&apos;est pas du JSON valide&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+11"/>
        <location line="+213"/>
        <location line="+214"/>
        <source>Done: AI Fix — %1 chars, %2 lines (%3). Click Show Diff to see changes.</source>
        <translation>Terminé&#xa0;: correction IA — %1 caractères, %2 lignes (%3). Cliquez sur Afficher les différences pour voir les modifications.</translation>
    </message>
    <message>
        <location line="-410"/>
        <location line="+216"/>
        <location line="+205"/>
        <source>Failed: AI Fix — %1</source>
        <translation>Échec&#xa0;: correction IA — %1</translation>
    </message>
    <message>
        <location line="-420"/>
        <location line="+216"/>
        <location line="+205"/>
        <source>Error: %1

Is Ollama running? Try: ollama serve</source>
        <translation>Erreur&#xa0;: %1

Ollama est-il démarré&#x202f;? Essayez&#xa0;: ollama serve</translation>
    </message>
    <message>
        <location line="-408"/>
        <source>HTML Tools (inbuilt)</source>
        <translation>Outils HTML (intégré)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+208"/>
        <source>HTML Tools</source>
        <translation>Outils HTML</translation>
    </message>
    <message>
        <location line="-157"/>
        <source>Empty input — paste HTML into the panel below first</source>
        <translation>Entrée vide — collez d&apos;abord du HTML dans le panneau ci-dessous</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Asking %1 to fix the HTML (with reasoning)...</source>
        <translation>Demande à %1 de corriger le HTML (avec raisonnement)...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Asking %1 to fix the HTML...</source>
        <translation>Demande à %1 de corriger le HTML...</translation>
    </message>
    <message>
        <location line="+106"/>
        <source>Not formatted: AI Fix — the formatter could not follow the model&apos;s HTML: %1 (the reply is shown below as is)</source>
        <translation>Non mis en forme&#xa0;: correction IA — l&apos;outil de mise en forme n&apos;a pas pu traiter le HTML du modèle&#xa0;: %1 (la réponse est affichée ci-dessous telle quelle)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>reply not formatted: %1</source>
        <translation>réponse non mise en forme&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Bracket Tools (inbuilt)</source>
        <translation>Outils de crochets (intégré)</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+192"/>
        <source>Bracket Tools</source>
        <translation>Outils de crochets</translation>
    </message>
    <message>
        <location line="-144"/>
        <source>Empty input — paste code into the panel below first</source>
        <translation>Entrée vide — collez d&apos;abord du code dans le panneau ci-dessous</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Asking %1 to fix brackets (with reasoning)...</source>
        <translation>Demande à %1 de corriger les crochets (avec raisonnement)...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Asking %1 to fix brackets...</source>
        <translation>Demande à %1 de corriger les crochets...</translation>
    </message>
    <message>
        <location line="+125"/>
        <source>Pl&amp;ugins</source>
        <translation>&amp;Plugins</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>(no user plugins installed)</source>
        <translation>(aucun plugin utilisateur installé)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Run: %1 v%2</source>
        <translation>Exécuter&#xa0;: %1 v%2</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Open Plugins Folder</source>
        <translation>Ouvrir le dossier des plugins</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>How to Write a Plugin...</source>
        <translation>Comment écrire un plugin...</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Write a Plugin</source>
        <translation>Écrire un plugin</translation>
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
        <translation>API des plugins Notepatra

Créez myplugin.cpp&#xa0;:

  extern &quot;C&quot; {
    const char* notepatra_plugin_name() { return &quot;Name&quot;; }
    char* notepatra_plugin_run(const char* text, int len) {
      // transform text, return malloc&apos;d result
    }
  }

Compiler&#xa0;:  %1
Déposer dans&#xa0;:  %2/
Redémarrez Notepatra.</translation>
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
        <translation>Démarrer l&apos;en&amp;registrement</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Macro recording started...</source>
        <translation>Enregistrement de la macro démarré...</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>S&amp;top Recording</source>
        <translation>Arrê&amp;ter l&apos;enregistrement</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Macro recording stopped.</source>
        <translation>Enregistrement de la macro arrêté.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&amp;Playback</source>
        <translation>&amp;Lecture</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+13"/>
        <source>No macro recorded.</source>
        <translation>Aucune macro enregistrée.</translation>
    </message>
    <message>
        <location line="-7"/>
        <source>Macro played.</source>
        <translation>Macro exécutée.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Run &amp;Multiple Times...</source>
        <translation>Exécuter &amp;plusieurs fois...</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Run Macro Multiple Times</source>
        <translation>Exécuter la macro plusieurs fois</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Number of times to run:</source>
        <translation>Nombre d&apos;exécutions&#xa0;:</translation>
    </message>
    <message numerus="yes">
        <location line="+5"/>
        <source>Macro played %n time(s).</source>
        <translation>
            <numerusform>Macro exécutée %n fois.</numerusform>
            <numerusform>Macro exécutée %n fois.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+232"/>
        <source>

GIT
  %1Tahni (versions, branches, Undo)</source>
        <translation>

GIT
  %1Tahni (versions, branches, Annuler)</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>&lt;h2 style=&apos;margin:0 0 6px 0;&apos;&gt;%1 v%2&lt;/h2&gt;&lt;p style=&apos;color:#888; margin:0 0 14px 0;&apos;&gt;The first editor built for the AI era.&lt;/p&gt;&lt;p&gt;A blazing-fast native code editor for Linux, macOS, and Windows.&lt;br&gt;Native C++ + Rust. No Electron.&lt;br&gt;%3 file extensions · %4 language lexers. Plugin system. 2 GB files.&lt;br&gt;6 AI backends — Ollama / llama.cpp / OpenRouter / Ollama Cloud / OpenAI / Azure OpenAI. Zero telemetry.&lt;/p&gt;&lt;p&gt;Website: &lt;a href=&apos;https://notepatra.org&apos;&gt;notepatra.org&lt;/a&gt;&lt;br&gt;Source: &lt;a href=&apos;https://github.com/singhpratech/notepatra&apos;&gt;github.com/singhpratech/notepatra&lt;/a&gt;&lt;/p&gt;&lt;p style=&apos;color:#888; font-size:11px; margin-top:14px;&apos;&gt;Envisioned by &lt;a href=&apos;https://theaivibe.org/about&apos;&gt;Prateek Singh&lt;/a&gt;. Built with Claude.&lt;/p&gt;</source>
        <extracomment>%1 = product name, %2 = version number, %3 = file extension count, %4 = lexer count.</extracomment>
        <translation>&lt;h2 style=&apos;margin:0 0 6px 0;&apos;&gt;%1 v%2&lt;/h2&gt;&lt;p style=&apos;color:#888; margin:0 0 14px 0;&apos;&gt;Le premier éditeur conçu pour l&apos;ère de l&apos;IA.&lt;/p&gt;&lt;p&gt;Un éditeur de code natif ultra-rapide pour Linux, macOS et Windows.&lt;br&gt;C++ natif + Rust. Pas d&apos;Electron.&lt;br&gt;%3 extensions de fichier · %4 analyseurs lexicaux. Système de plugins. Fichiers de 2 Go.&lt;br&gt;6 moteurs d&apos;IA — Ollama / llama.cpp / OpenRouter / Ollama Cloud / OpenAI / Azure OpenAI. Aucune télémétrie.&lt;/p&gt;&lt;p&gt;Site web&#xa0;: &lt;a href=&apos;https://notepatra.org&apos;&gt;notepatra.org&lt;/a&gt;&lt;br&gt;Code source&#xa0;: &lt;a href=&apos;https://github.com/singhpratech/notepatra&apos;&gt;github.com/singhpratech/notepatra&lt;/a&gt;&lt;/p&gt;&lt;p style=&apos;color:#888; font-size:11px; margin-top:14px;&apos;&gt;Imaginé par &lt;a href=&apos;https://theaivibe.org/about&apos;&gt;Prateek Singh&lt;/a&gt;. Conçu avec Claude.&lt;/p&gt;</translation>
    </message>
    <message>
        <location line="+2434"/>
        <source>Typing: %1</source>
        <extracomment>Status bar while phonetic typing is on; %1 = the language in its own script.</extracomment>
        <translation>Saisie&#xa0;: %1</translation>
    </message>
    <message>
        <source>Macro played %1 time(s).</source>
        <translation type="vanished">Macro exécutée %1 fois.</translation>
    </message>
    <message>
        <location line="-2698"/>
        <source>&amp;Save Current Macro...</source>
        <translation>Enregi&amp;strer la macro actuelle...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>No macro to save.</source>
        <translation>Aucune macro à enregistrer.</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+10"/>
        <source>Save Macro</source>
        <translation>Enregistrer la macro</translation>
    </message>
    <message>
        <location line="-10"/>
        <location line="+17"/>
        <source>Macro Files (*.macro);;All Files (*)</source>
        <comment>file dialog filters: translate the words only; keep the (*.macro) and (*) patterns, the ;; separator, and add no other ASCII parentheses</comment>
        <translation>Fichiers de macro (*.macro);;Tous les fichiers (*)</translation>
    </message>
    <message>
        <location line="-9"/>
        <source>Macro saved to %1</source>
        <translation>Macro enregistrée dans %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Could not write to %1</source>
        <translation>Impossible d&apos;écrire dans %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&amp;Load Macro...</source>
        <translation>&amp;Charger une macro...</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+4"/>
        <location line="+12"/>
        <source>Load Macro</source>
        <translation>Charger une macro</translation>
    </message>
    <message>
        <location line="-12"/>
        <source>Could not read %1</source>
        <translation>Impossible de lire %1</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Macro loaded from %1</source>
        <translation>Macro chargée depuis %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Invalid macro file.</source>
        <translation>Fichier de macro non valide.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>&amp;Run</source>
        <translation>Exé&amp;cuter</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Run...</source>
        <translation>Exécuter...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Run</source>
        <translation>Exécuter</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Command:</source>
        <translation>Commande&#xa0;:</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Open Containing Folder</source>
        <translation>Ouvrir le dossier parent</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Open in Terminal</source>
        <translation>Ouvrir dans le terminal</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>&amp;Window</source>
        <translation>F&amp;enêtre</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Windows...</source>
        <translation>Fenêtres...</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Windows</source>
        <comment>dialog title: list of open tabs</comment>
        <translation>Fenêtres</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>&amp;Help</source>
        <translation>A&amp;ide</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Feature and Tool Guide...</source>
        <translation>Guide des fonctionnalités et des outils...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Notepatra Help Guide</source>
        <translation>Guide d&apos;aide de Notepatra</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Open the built-in help guide to Notepatra&apos;s features and tools</source>
        <translation>Ouvrir le guide d&apos;aide intégré sur les fonctionnalités et les outils de Notepatra</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Documentation</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Documentation</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Open the online documentation at notepatra.org/docs.html</source>
        <translation>Ouvrir la documentation en ligne sur notepatra.org/docs.html</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Show Welcome Tab</source>
        <translation>Afficher l&apos;onglet Bienvenue</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Open the Welcome tab (or switch to it if it is already open)</source>
        <translation>Ouvrir l&apos;onglet Bienvenue (ou y basculer s&apos;il est déjà ouvert)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>How the AI Assistant works…</source>
        <translation>Fonctionnement de l&apos;Assistant IA…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>How the AI Assistant works</source>
        <translation>Fonctionnement de l&apos;Assistant IA</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&lt;h3&gt;Notepatra AI is local-first&lt;/h3&gt;&lt;p&gt;By default, your code &lt;b&gt;never leaves your machine&lt;/b&gt;. No mandatory API key, no telemetry. The default backend is local (Ollama / llama.cpp).&lt;/p&gt;&lt;p style=&apos;color:#888; font-size:11px;&apos;&gt;You can &lt;em&gt;opt in&lt;/em&gt; to cloud LLMs (OpenAI, OpenRouter, Anthropic-via-proxy, Gemini-via-OpenRouter, etc.) via the OpenAI-compatible backend — those requests leave your machine if you choose them.&lt;/p&gt;&lt;p&gt;Pick a backend in &lt;b&gt;Settings → Preferences → AI&lt;/b&gt;:&lt;/p&gt;&lt;ul&gt;&lt;li&gt;&lt;b&gt;Ollama&lt;/b&gt; (easiest) — install from &lt;a href=&apos;https://ollama.com&apos;&gt;ollama.com&lt;/a&gt;, run &lt;code&gt;ollama serve&lt;/code&gt;, pull a small model: &lt;code&gt;ollama pull qwen2.5-coder:3b&lt;/code&gt;.&lt;/li&gt;&lt;li&gt;&lt;b&gt;llama.cpp&lt;/b&gt; (most control) — grab any &lt;code&gt;.gguf&lt;/code&gt; from &lt;a href=&apos;https://huggingface.co&apos;&gt;huggingface.co&lt;/a&gt; and run &lt;code&gt;llama-server -m model.gguf --port 8080&lt;/code&gt;.&lt;/li&gt;&lt;li&gt;&lt;b&gt;OpenAI-compat&lt;/b&gt; — works with LM Studio, Jan, vLLM, KoboldCpp, llamafile, text-generation-webui, OpenRouter, or OpenAI itself. Paste the base URL (and API key if needed).&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;Once a backend is reachable, the AI panel model dropdown auto-populates and you can click &lt;b&gt;Explain / Find Bugs / Refactor / Write Tests&lt;/b&gt; or type a custom prompt.&lt;/p&gt;&lt;p&gt;For CPU-only / 16 GB laptops, Notepatra auto-picks the smallest installed model: qwen2.5-coder:3b → qwen2.5:3b → gemma2:2b → gemma3:4b → llama3.2:3b.&lt;/p&gt;&lt;p&gt;Shortcut: &lt;b&gt;%1&lt;/b&gt;&lt;/p&gt;&lt;p&gt;Full docs: &lt;a href=&apos;https://notepatra.org/docs.html#ai-overview&apos;&gt;notepatra.org/docs.html#ai-overview&lt;/a&gt;&lt;/p&gt;</source>
        <translation>&lt;h3&gt;L&apos;IA de Notepatra privilégie le local&lt;/h3&gt;&lt;p&gt;Par défaut, votre code &lt;b&gt;ne quitte jamais votre machine&lt;/b&gt;. Aucune clé d&apos;API obligatoire, aucune télémétrie. Le moteur par défaut est local (Ollama / llama.cpp).&lt;/p&gt;&lt;p style=&apos;color:#888; font-size:11px;&apos;&gt;Vous pouvez &lt;em&gt;choisir&lt;/em&gt; d&apos;utiliser des LLM cloud (OpenAI, OpenRouter, Anthropic via proxy, Gemini via OpenRouter, etc.) grâce au moteur compatible OpenAI — ces requêtes quittent votre machine si vous les choisissez.&lt;/p&gt;&lt;p&gt;Choisissez un moteur dans &lt;b&gt;Paramètres → Préférences → IA&lt;/b&gt;&#xa0;:&lt;/p&gt;&lt;ul&gt;&lt;li&gt;&lt;b&gt;Ollama&lt;/b&gt; (le plus simple) — installez-le depuis &lt;a href=&apos;https://ollama.com&apos;&gt;ollama.com&lt;/a&gt;, exécutez &lt;code&gt;ollama serve&lt;/code&gt;, téléchargez un petit modèle&#xa0;: &lt;code&gt;ollama pull qwen2.5-coder:3b&lt;/code&gt;.&lt;/li&gt;&lt;li&gt;&lt;b&gt;llama.cpp&lt;/b&gt; (le plus de contrôle) — récupérez n&apos;importe quel &lt;code&gt;.gguf&lt;/code&gt; sur &lt;a href=&apos;https://huggingface.co&apos;&gt;huggingface.co&lt;/a&gt; et exécutez &lt;code&gt;llama-server -m model.gguf --port 8080&lt;/code&gt;.&lt;/li&gt;&lt;li&gt;&lt;b&gt;Compatible OpenAI&lt;/b&gt; — fonctionne avec LM Studio, Jan, vLLM, KoboldCpp, llamafile, text-generation-webui, OpenRouter ou OpenAI lui-même. Collez l&apos;URL de base (et la clé d&apos;API si nécessaire).&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;Dès qu&apos;un moteur est joignable, la liste des modèles du panneau IA se remplit automatiquement et vous pouvez cliquer sur &lt;b&gt;Expliquer / Trouver les bogues / Refactoriser / Écrire des tests&lt;/b&gt; ou saisir une invite personnalisée.&lt;/p&gt;&lt;p&gt;Sur les portables sans GPU / 16 Go, Notepatra choisit automatiquement le plus petit modèle installé&#xa0;: qwen2.5-coder:3b → qwen2.5:3b → gemma2:2b → gemma3:4b → llama3.2:3b.&lt;/p&gt;&lt;p&gt;Raccourci&#xa0;: &lt;b&gt;%1&lt;/b&gt;&lt;/p&gt;&lt;p&gt;Documentation complète&#xa0;: &lt;a href=&apos;https://notepatra.org/docs.html#ai-overview&apos;&gt;notepatra.org/docs.html#ai-overview&lt;/a&gt;&lt;/p&gt;</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>Explains Notepatra&apos;s three AI backends: Ollama, llama.cpp, OpenAI-compat.</source>
        <translation>Présente les trois moteurs d&apos;IA de Notepatra&#xa0;: Ollama, llama.cpp, compatible OpenAI.</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+4"/>
        <source>Keyboard Shortcuts</source>
        <translation>Raccourcis clavier</translation>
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
        <translation>FICHIER
  Ctrl+N          Nouveau
  Ctrl+O          Ouvrir
  Ctrl+S          Enregistrer
  Ctrl+Shift+S    Enregistrer sous
  Ctrl+W          Fermer
  Ctrl+P          Imprimer

ÉDITION
  Ctrl+Z          Annuler
  Ctrl+Y          Rétablir
  Ctrl+D          Dupliquer la ligne
  Ctrl+Shift+K    Supprimer la ligne
  Ctrl+Shift+Up   Déplacer la ligne vers le haut
  Ctrl+Shift+Down Déplacer la ligne vers le bas
  Ctrl+/          Basculer le commentaire
  Ctrl+Shift+U    MAJUSCULES
  Ctrl+U          minuscules

RECHERCHE
  Ctrl+F          Rechercher
  %1Remplacer
  Ctrl+Shift+F    Rechercher dans les fichiers
  F3              Rechercher le suivant
  Shift+F3        Rechercher le précédent
  Ctrl+G          Aller à la ligne
  Ctrl+B          Aller à l&apos;accolade correspondante
  Ctrl+F2         Basculer le signet
  F2              Signet suivant

AFFICHAGE
  %2Plein écran
  Ctrl+=          Zoom avant
  Ctrl+-          Zoom arrière
  Ctrl+0          Réinitialiser le zoom
  Alt+0           Tout replier
  Alt+Shift+0     Tout déplier

PANNEAUX
  %3Terminal
  %4Assistant IA
  Ctrl+Shift+R    Client REST
  %5Envoyer la requête (.http)
  Ctrl+Shift+E    Explorateur de fichiers
  Ctrl+Shift+M    Enregistrer une macro (menu Macro)

ONGLETS
  Ctrl+Tab        Onglet suivant
  Ctrl+Shift+Tab  Onglet précédent
  Clic milieu     Fermer l&apos;onglet
  Double-clic     Nouvel onglet (sur une zone vide)</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>

TYPING
  %1Phonetic Typing on/off</source>
        <translation>

SAISIE
  %1Saisie phonétique activée/désactivée</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>
  %1On-Screen Keyboard</source>
        <translation>
  %1Clavier visuel</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>

INSERT
  %1Emoji &amp; Symbols
  %2Hex code &lt;-&gt; character (as in Word)</source>
        <translation>

INSERTION
  %1Emojis et symboles
  %2Code hexadécimal &lt;-&gt; caractère (comme dans Word)</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Check for Updates...</source>
        <translation>Rechercher des mises à jour...</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Notepatra on GitHub</source>
        <translation>Notepatra sur GitHub</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Latest Release...</source>
        <translation>Dernière version...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Report an Issue...</source>
        <translation>Signaler un problème...</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>About Notepatra</source>
        <translation>À propos de Notepatra</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>About %1</source>
        <translation>À propos de %1</translation>
    </message>
    <message>
        <source>&lt;h2 style=&apos;margin:0 0 6px 0;&apos;&gt;%1 v%2&lt;/h2&gt;&lt;p style=&apos;color:#888; margin:0 0 14px 0;&apos;&gt;The first editor built for the AI era.&lt;/p&gt;&lt;p&gt;A blazing-fast native code editor for Linux, macOS, and Windows.&lt;br&gt;Native C++ + Rust. No Electron.&lt;br&gt;238 file extensions · 82 language lexers. Plugin system. 2 GB files.&lt;br&gt;6 AI backends — Ollama / llama.cpp / OpenRouter / Ollama Cloud / OpenAI / Azure OpenAI. Zero telemetry.&lt;/p&gt;&lt;p&gt;🌐 Website: &lt;a href=&apos;https://notepatra.org&apos;&gt;notepatra.org&lt;/a&gt;&lt;br&gt;💻 Source: &lt;a href=&apos;https://github.com/singhpratech/notepatra&apos;&gt;github.com/singhpratech/notepatra&lt;/a&gt;&lt;/p&gt;&lt;p style=&apos;color:#888; font-size:11px; margin-top:14px;&apos;&gt;Envisioned by &lt;a href=&apos;https://theaivibe.org/about&apos;&gt;Prateek Singh&lt;/a&gt;. Built with Claude.&lt;/p&gt;</source>
        <extracomment>%1 = product name, %2 = version number.</extracomment>
        <translation type="vanished">&lt;h2 style=&apos;margin:0 0 6px 0;&apos;&gt;%1 v%2&lt;/h2&gt;&lt;p style=&apos;color:#888; margin:0 0 14px 0;&apos;&gt;Le premier éditeur conçu pour l&apos;ère de l&apos;IA.&lt;/p&gt;&lt;p&gt;Un éditeur de code natif ultra-rapide pour Linux, macOS et Windows.&lt;br&gt;C++ natif + Rust. Pas d&apos;Electron.&lt;br&gt;238 extensions de fichier · 82 analyseurs lexicaux. Système de plugins. Fichiers de 2 Go.&lt;br&gt;6 moteurs d&apos;IA — Ollama / llama.cpp / OpenRouter / Ollama Cloud / OpenAI / Azure OpenAI. Aucune télémétrie.&lt;/p&gt;&lt;p&gt;🌐 Site web&#xa0;: &lt;a href=&apos;https://notepatra.org&apos;&gt;notepatra.org&lt;/a&gt;&lt;br&gt;💻 Code source&#xa0;: &lt;a href=&apos;https://github.com/singhpratech/notepatra&apos;&gt;github.com/singhpratech/notepatra&lt;/a&gt;&lt;/p&gt;&lt;p style=&apos;color:#888; font-size:11px; margin-top:14px;&apos;&gt;Imaginé par &lt;a href=&apos;https://theaivibe.org/about&apos;&gt;Prateek Singh&lt;/a&gt;. Conçu avec Claude.&lt;/p&gt;</translation>
    </message>
    <message>
        <location line="+87"/>
        <source>Noter reminder</source>
        <translation>Rappel Noter</translation>
    </message>
    <message numerus="yes">
        <location line="+9"/>
        <source>Noter — %n reminder(s) fired while you were away</source>
        <translation>
            <numerusform>Noter — %n rappel déclenché pendant votre absence</numerusform>
            <numerusform>Noter — %n rappels déclenchés pendant votre absence</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>
…and %1 more</source>
        <translation>
…et %1 de plus</translation>
    </message>
    <message>
        <location line="+70"/>
        <source>Diagram</source>
        <translation>Diagramme</translation>
    </message>
    <message>
        <source>No editor tab to insert into — open a file first.</source>
        <translation type="vanished">Aucun onglet d&apos;éditeur dans lequel insérer — ouvrez d&apos;abord un fichier.</translation>
    </message>
    <message>
        <source>Inserted into &quot;%1&quot;. It is an editor buffer now — it will be written to the session file if you leave it open.</source>
        <translation type="vanished">Inséré dans «&#xa0;%1&#xa0;». C&apos;est désormais un tampon d&apos;éditeur — il sera écrit dans le fichier de session si vous le laissez ouvert.</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Opened as an editor tab. This is no longer covered by the generator&apos;s guarantees — an unsaved buffer is written to the session file and its contents reach the AI context.</source>
        <translation>Ouvert dans un onglet d&apos;éditeur. Les garanties du générateur ne s&apos;appliquent plus — un tampon non enregistré est écrit dans le fichier de session et son contenu parvient au contexte de l&apos;IA.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Password Generator</source>
        <translation>Générateur de mots de passe</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Built-in Tools</source>
        <translation>Outils intégrés</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Search</source>
        <comment>toolbar button</comment>
        <translation>Rechercher</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Recursively search file names + contents (Ctrl+Shift+G)</source>
        <translation>Rechercher récursivement dans les noms + le contenu des fichiers (Ctrl+Shift+G)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Toggle AI Assistant dock (%1) — ON / OFF</source>
        <translation>Afficher/masquer le panneau de l&apos;Assistant IA (%1) — ACTIVÉ / DÉSACTIVÉ</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Password</source>
        <comment>toolbar button</comment>
        <translation>Mot de passe</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle Password Generator — passwords, passphrases and SSH keys, offline — ON / OFF</source>
        <translation>Afficher/masquer le générateur de mots de passe — mots de passe, phrases de passe et clés SSH, hors ligne — ACTIVÉ / DÉSACTIVÉ</translation>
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
        <translation>Ouvrir le terminal intégré</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open Tahni, the git client: branches, history, commit, push and pull</source>
        <translation>Ouvrir Tahni, le client git&#xa0;: branches, historique, commit, push et pull</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Compare</source>
        <comment>toolbar button</comment>
        <translation>Comparer</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open Compare</source>
        <translation>Ouvrir la comparaison</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open JSON Tools</source>
        <translation>Ouvrir les outils JSON</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open HTML Tools</source>
        <translation>Ouvrir les outils HTML</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open SQL Formatter</source>
        <translation>Ouvrir la mise en forme SQL</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Brackets</source>
        <comment>toolbar button</comment>
        <translation>Crochets</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open Bracket Tools</source>
        <translation>Ouvrir les outils de crochets</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open REST Client</source>
        <translation>Ouvrir le client REST</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Toggle Noter — meeting thinkpad (Ctrl+Alt+N) — ON / OFF</source>
        <translation>Afficher/masquer Noter — meeting thinkpad (Ctrl+Alt+N) — ACTIVÉ / DÉSACTIVÉ</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Diagram</source>
        <comment>toolbar button</comment>
        <translation>Diagramme</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle Diagram — flow / ER / system (.npd) — ON / OFF</source>
        <translation>Afficher/masquer Diagramme — flux / ER / système (.npd) — ACTIVÉ / DÉSACTIVÉ</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Preview</source>
        <comment>toolbar button</comment>
        <translation>Aperçu</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle Preview — Markdown / HTML / .ipynb / SQL cells (%1) — ON / OFF</source>
        <translation>Afficher/masquer l&apos;aperçu — Markdown / HTML / .ipynb / cellules SQL (%1) — ACTIVÉ / DÉSACTIVÉ</translation>
    </message>
    <message>
        <location line="+38"/>
        <source>Open a file first</source>
        <translation>Ouvrez d&apos;abord un fichier</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Select code first, then press Ctrl+I</source>
        <translation>Sélectionnez d&apos;abord du code, puis appuyez sur Ctrl+I</translation>
    </message>
    <message>
        <location line="+101"/>
        <source>Unsaved edits from the last session were not replayed: %1.</source>
        <translation>Les modifications non enregistrées de la dernière session n&apos;ont pas été rejouées&#xa0;: %1.</translation>
    </message>
    <message>
        <location line="+265"/>
        <source>Another Notepatra window is restoring your saved session — this window opened separately and won&apos;t auto-save the session.</source>
        <translation>Une autre fenêtre de Notepatra restaure votre session enregistrée — cette fenêtre s&apos;est ouverte séparément et n&apos;enregistrera pas automatiquement la session.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>The previous Notepatra session didn&apos;t finish restoring — likely a file in your tab list hung on open.
Your tab list is preserved at:
%1
To retry, remove the problematic entry from that file, then rename it back to session.json.</source>
        <translation>La restauration de la session Notepatra précédente ne s&apos;est pas terminée — un fichier de votre liste d&apos;onglets a probablement bloqué à l&apos;ouverture.
Votre liste d&apos;onglets est conservée dans&#xa0;:
%1
Pour réessayer, supprimez l&apos;entrée problématique de ce fichier, puis renommez-le à nouveau en session.json.</translation>
    </message>
    <message>
        <location line="+88"/>
        <source>The latest edits of tab &quot;%1&quot; were not replayed: %2.</source>
        <translation>Les dernières modifications de l&apos;onglet «&#xa0;%1&#xa0;» n&apos;ont pas été rejouées&#xa0;: %2.</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>Session tab dropped — file could not be read: %1</source>
        <translation>Onglet de session abandonné — le fichier n&apos;a pas pu être lu&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+86"/>
        <source>Session tab dropped — file no longer exists: %1</source>
        <translation>Onglet de session abandonné — le fichier n&apos;existe plus&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+145"/>
        <source>…and %1 more</source>
        <translation>…et %1 de plus</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Notepatra — startup notices</source>
        <translation>Notepatra — avis au démarrage</translation>
    </message>
    <message>
        <location line="+202"/>
        <source>File Deleted</source>
        <translation>Fichier supprimé</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The Git action took &quot;%1&quot; out of the folder.

Keep this file in editor?</source>
        <translation>L&apos;action Git a retiré «&#xa0;%1&#xa0;» du dossier.

Conserver ce fichier dans l&apos;éditeur&#x202f;?</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The file &quot;%1&quot; has been deleted by another program.

Keep this file in editor?</source>
        <translation>Le fichier «&#xa0;%1&#xa0;» a été supprimé par un autre programme.

Conserver ce fichier dans l&apos;éditeur&#x202f;?</translation>
    </message>
    <message>
        <location line="+49"/>
        <source>File Changed</source>
        <translation>Fichier modifié</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The Git action changed &quot;%1&quot;, and its tab has changes you have not saved.

Do you want to reload it?

  Yes = Reload from disk (lose your changes)
  No = Keep your version</source>
        <translation>L&apos;action Git a modifié «&#xa0;%1&#xa0;», et son onglet contient des modifications que vous n&apos;avez pas enregistrées.

Voulez-vous le recharger&#x202f;?

  Oui = Recharger depuis le disque (vos modifications seront perdues)
  Non = Conserver votre version</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>The file &quot;%1&quot; has been modified by another program.

Do you want to reload it?

  Yes = Reload from disk (lose your changes)
  No = Keep your version</source>
        <translation>Le fichier «&#xa0;%1&#xa0;» a été modifié par un autre programme.

Voulez-vous le recharger&#x202f;?

  Oui = Recharger depuis le disque (vos modifications seront perdues)
  Non = Conserver votre version</translation>
    </message>
    <message>
        <location line="+167"/>
        <source>Clear Recent Files</source>
        <translation>Effacer les fichiers récents</translation>
    </message>
    <message>
        <location line="+76"/>
        <location line="+435"/>
        <source>Open file(s)</source>
        <translation>Ouvrir des fichiers</translation>
    </message>
    <message>
        <location line="-431"/>
        <location line="+435"/>
        <source>Open folder</source>
        <translation>Ouvrir un dossier</translation>
    </message>
    <message>
        <location line="-424"/>
        <location line="+435"/>
        <source>Workspace: %1</source>
        <translation>Espace de travail&#xa0;: %1</translation>
    </message>
    <message>
        <location line="-432"/>
        <location line="+435"/>
        <source>Workspace set to %1 — enable Coding mode in the AI dock (%2) to browse it.</source>
        <translation>Espace de travail défini sur %1 — activez le mode Code dans le panneau IA (%2) pour le parcourir.</translation>
    </message>
    <message>
        <location line="-364"/>
        <source>Tab %1: %2</source>
        <extracomment>Compare picker entry: %1 = tab number, %2 = tab or file name.</extracomment>
        <translation>Onglet %1&#xa0;: %2</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Tab %1: %2 ● untitled</source>
        <translation>Onglet %1&#xa0;: %2 ● sans titre</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Tab %1: %2 ● unsaved</source>
        <translation>Onglet %1&#xa0;: %2 ● non enregistré</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Open at least 1 file first.</source>
        <translation>Ouvrez d&apos;abord au moins 1 fichier.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Browse file from disk...</source>
        <translation>Parcourir un fichier sur le disque...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>%1 — Select LEFT file</source>
        <translation>%1 — Sélectionner le fichier de GAUCHE</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Left side:</source>
        <translation>Côté gauche&#xa0;:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>%1 — Select RIGHT file</source>
        <translation>%1 — Sélectionner le fichier de DROITE</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Right side:</source>
        <translation>Côté droit&#xa0;:</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Select LEFT file</source>
        <translation>Sélectionner le fichier de GAUCHE</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Select RIGHT file</source>
        <translation>Sélectionner le fichier de DROITE</translation>
    </message>
    <message>
        <location line="+286"/>
        <source>Welcome</source>
        <translation>Bienvenue</translation>
    </message>
    <message>
        <location line="+132"/>
        <location line="+50"/>
        <location line="+28"/>
        <location line="+15"/>
        <location line="+18"/>
        <source>Check for Updates</source>
        <translation>Rechercher des mises à jour</translation>
    </message>
    <message>
        <location line="-107"/>
        <source>&lt;b&gt;Secure connection unavailable on this system.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra can&apos;t reach GitHub over HTTPS because the OpenSSL runtime isn&apos;t present. Open the release page in your browser to download the latest version manually.</source>
        <translation>&lt;b&gt;Connexion sécurisée indisponible sur ce système.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra ne peut pas joindre GitHub en HTTPS car la bibliothèque OpenSSL est absente. Ouvrez la page des versions dans votre navigateur pour télécharger manuellement la dernière version.</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+54"/>
        <source>Open Releases Page</source>
        <translation>Ouvrir la page des versions</translation>
    </message>
    <message>
        <location line="-53"/>
        <location line="+54"/>
        <source>Close</source>
        <translation>Fermer</translation>
    </message>
    <message>
        <location line="-9"/>
        <source>&lt;b&gt;Could not reach GitHub.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Reason: &lt;code&gt;%1&lt;/code&gt;&lt;br&gt;&lt;br&gt;%2</source>
        <extracomment>%1 = the network error, %2 = a one-sentence hint.</extracomment>
        <translation>&lt;b&gt;Impossible de joindre GitHub.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Raison&#xa0;: &lt;code&gt;%1&lt;/code&gt;&lt;br&gt;&lt;br&gt;%2</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>This looks like a TLS/SSL problem — the OpenSSL runtime may be missing. Open the Releases page in your browser to download manually.</source>
        <translation>Cela ressemble à un problème TLS/SSL — la bibliothèque OpenSSL est peut-être absente. Ouvrez la page des versions dans votre navigateur pour télécharger manuellement.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Check your internet connection and try again.</source>
        <translation>Vérifiez votre connexion Internet et réessayez.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>GitHub returned an unexpected response. Try again later.</source>
        <translation>GitHub a renvoyé une réponse inattendue. Réessayez plus tard.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>GitHub returned a response with no release tag.</source>
        <translation>GitHub a renvoyé une réponse sans étiquette de version.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>You&apos;re on the latest version.

Notepatra v%1</source>
        <translation>Vous utilisez la dernière version.

Notepatra v%1</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>&lt;b&gt;A new version of Notepatra is available.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Installed: &lt;code&gt;v%1&lt;/code&gt;&lt;br&gt;Latest:&amp;nbsp;&amp;nbsp;&amp;nbsp;&amp;nbsp; &lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;Click &lt;b&gt;Download&lt;/b&gt; to open the release page in your browser.</source>
        <translation>&lt;b&gt;Une nouvelle version de Notepatra est disponible.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Installée&#xa0;: &lt;code&gt;v%1&lt;/code&gt;&lt;br&gt;Dernière :&amp;nbsp;&amp;nbsp;&amp;nbsp;&amp;nbsp; &lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;Cliquez sur &lt;b&gt;Télécharger&lt;/b&gt; pour ouvrir la page de la version dans votre navigateur.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Update Available</source>
        <translation>Mise à jour disponible</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Download</source>
        <translation>Télécharger</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Release Notes</source>
        <translation>Notes de version</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Later</source>
        <translation>Plus tard</translation>
    </message>
    <message>
        <location line="-4182"/>
        <source>Word wrap stays off for files over %1 MB: wrapping them would make the editor freeze.</source>
        <translation>Le retour automatique à la ligne reste désactivé pour les fichiers de plus de %1 Mo&#x202f;: les renvoyer à la ligne figerait l&apos;éditeur.</translation>
    </message>
    <message>
        <location line="+2713"/>
        <source>The unsaved text of tab &quot;%1&quot; could not be restored: its recovery file is missing.</source>
        <translation>Le texte non enregistré de l&apos;onglet «&#xa0;%1&#xa0;» n&apos;a pas pu être restauré&#x202f;: son fichier de récupération est introuvable.</translation>
    </message>
    <message>
        <location filename="../src/mainwindow_gittool.cpp" line="-37"/>
        <source>Resolve conflicts - %1</source>
        <translation>Résoudre les conflits - %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>All conflicts resolved. Save the file, then press Mark resolved in Tahni.</source>
        <translation>Tous les conflits sont résolus. Enregistrez le fichier, puis appuyez sur Marquer comme résolu dans Tahni.</translation>
    </message>
</context>
<context>
    <name>McpBridge</name>
    <message>
        <location filename="../src/mcp_bridge.cpp" line="+560"/>
        <source>The text is %1 characters long; the preview leaves out %2 characters in the middle.</source>
        <translation>Le texte fait %1 caractères&#x202f;; l&apos;aperçu omet %2 caractères au milieu.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>
[... %1 characters not shown ...]
</source>
        <translation>
[... %1 caractères non affichés ...]
</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The text is %1 lines (%2 characters) long; the preview leaves out %3 lines in the middle.</source>
        <translation>Le texte fait %1 lignes (%2 caractères)&#x202f;; l&apos;aperçu omet %3 lignes au milieu.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>
[... %1 lines not shown ...]
</source>
        <translation>
[... %1 lignes non affichées ...]
</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>... and %1 more</source>
        <translation>... et %1 de plus</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>[code points: %1]</source>
        <extracomment>Approval card: %1 lists the branch name&apos;s characters as U+XXXX code points.</extracomment>
        <translation>[points de code&#xa0;: %1]</translation>
    </message>
    <message>
        <location line="+1757"/>
        <source>insert %1 chars into &apos;%2&apos; at line %3, col %4</source>
        <translation>insérer %1 caractères dans «&#xa0;%2&#xa0;» à la ligne %3, col. %4</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>insert %1 chars into &apos;%2&apos; at the cursor</source>
        <translation>insérer %1 caractères dans «&#xa0;%2&#xa0;» au curseur</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>(empty text)</source>
        <translation>(texte vide)</translation>
    </message>
    <message>
        <location line="+48"/>
        <source>replace the selection in &apos;%1&apos; with %2 chars</source>
        <translation>remplacer la sélection dans «&#xa0;%1&#xa0;» par %2 caractères</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>(delete the selection)</source>
        <translation>(supprimer la sélection)</translation>
    </message>
    <message>
        <location line="+97"/>
        <source>replace every &apos;%1&apos; with &apos;%2&apos; in &apos;%3&apos;</source>
        <translation>remplacer chaque «&#xa0;%1&#xa0;» par «&#xa0;%2&#xa0;» dans «&#xa0;%3&#xa0;»</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>replace the first &apos;%1&apos; with &apos;%2&apos; in &apos;%3&apos;</source>
        <translation>remplacer le premier «&#xa0;%1&#xa0;» par «&#xa0;%2&#xa0;» dans «&#xa0;%3&#xa0;»</translation>
    </message>
    <message>
        <location line="+7"/>
        <location line="+1890"/>
        <source>Find:
</source>
        <extracomment>Card preview heading; the text to find follows on the next line.</extracomment>
        <translation>Rechercher&#xa0;:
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

Remplacer par&#xa0;:
</translation>
    </message>
    <message>
        <location line="-1889"/>
        <source>(nothing: the match is deleted)</source>
        <translation>(rien&#xa0;: la correspondance est supprimée)</translation>
    </message>
    <message>
        <location line="+106"/>
        <source>OVERWRITE — save &apos;%1&apos; to %2</source>
        <translation>ÉCRASER — enregistrer «&#xa0;%1&#xa0;» dans %2</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>save &apos;%1&apos; to %2</source>
        <translation>enregistrer «&#xa0;%1&#xa0;» dans %2</translation>
    </message>
    <message>
        <location line="+329"/>
        <source>create note &apos;%1&apos; (%2 chars)</source>
        <translation>créer la note «&#xa0;%1&#xa0;» (%2 caractères)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>(empty body)</source>
        <translation>(corps vide)</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>append %1 chars to &apos;%2&apos;</source>
        <translation>ajouter %1 caractères à la fin de «&#xa0;%2&#xa0;»</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>set reminder on &apos;%1&apos; for %2</source>
        <translation>définir un rappel sur «&#xa0;%1&#xa0;» pour %2</translation>
    </message>
    <message>
        <location line="+82"/>
        <location line="+377"/>
        <location line="+101"/>
        <location line="+1626"/>
        <source>OVERWRITE existing file: %1</source>
        <translation>ÉCRASER le fichier existant&#xa0;: %1</translation>
    </message>
    <message>
        <location line="-2101"/>
        <source>export &apos;%1&apos; as %2 to %3</source>
        <translation>exporter «&#xa0;%1&#xa0;» en %2 vers %3</translation>
    </message>
    <message>
        <location line="+131"/>
        <source>REPLACE the diagram source of &apos;%1&apos; with %2 chars (the canvas re-renders)</source>
        <translation>REMPLACER la source du diagramme «&#xa0;%1&#xa0;» par %2 caractères (le canevas est redessiné)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>(empty source)</source>
        <translation>(source vide)</translation>
    </message>
    <message>
        <location line="+240"/>
        <source>export query results from &apos;%1&apos; to %2</source>
        <translation>exporter les résultats de la requête de «&#xa0;%1&#xa0;» vers %2</translation>
    </message>
    <message>
        <location line="+100"/>
        <source>export a chart as %1 to %2</source>
        <translation>exporter un graphique en %1 vers %2</translation>
    </message>
    <message>
        <location line="+194"/>
        <source>close_tab: close &apos;%1&apos; and DISCARD its unsaved changes (they will be lost)</source>
        <translation>close_tab&#xa0;: fermer «&#xa0;%1&#xa0;» et ABANDONNER ses modifications non enregistrées (elles seront perdues)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>close_tab: close &apos;%1&apos;. This kind of tab cannot report whether it holds unsaved work; anything typed or running in it is lost</source>
        <translation>close_tab&#xa0;: fermer «&#xa0;%1&#xa0;». Ce type d&apos;onglet ne peut pas indiquer s&apos;il contient du travail non enregistré&#x202f;; tout ce qui y a été saisi ou s&apos;y exécute sera perdu</translation>
    </message>
    <message>
        <source>save_all: save %1 modified file(s) to disk</source>
        <translation type="vanished">save_all&#xa0;: enregistrer %1 fichier(s) modifié(s) sur le disque</translation>
    </message>
    <message>
        <source>save_all: save %1 modified file(s) to disk (%2 untitled tab(s) skipped)</source>
        <translation type="vanished">save_all&#xa0;: enregistrer %1 fichier(s) modifié(s) sur le disque (%2 onglet(s) sans titre ignoré(s))</translation>
    </message>
    <message>
        <source>%1 in &apos;%2&apos;: %1 the last %3 edit(s)</source>
        <extracomment>%1 is the verb name undo or redo (kept in English), %2 the tab, %3 a count.</extracomment>
        <translation type="vanished">%1 dans «&#xa0;%2&#xa0;»&#xa0;: %1 des %3 dernière(s) modification(s)</translation>
    </message>
    <message>
        <location line="+125"/>
        <source>transform_lines in &apos;%1&apos;: %2 on the selection</source>
        <extracomment>%2 is a line operation name (kept in English).</extracomment>
        <translation>transform_lines dans «&#xa0;%1&#xa0;»&#xa0;: %2 sur la sélection</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>transform_lines in &apos;%1&apos;: %2 on the whole document</source>
        <translation>transform_lines dans «&#xa0;%1&#xa0;»&#xa0;: %2 sur tout le document</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>convert_case in &apos;%1&apos;: %2 case on the selection</source>
        <extracomment>%2 is a case mode name: upper, lower, proper, sentence or invert (kept in English).</extracomment>
        <translation>convert_case dans «&#xa0;%1&#xa0;»&#xa0;: casse %2 sur la sélection</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>convert_case in &apos;%1&apos;: %2 case on the whole document</source>
        <translation>convert_case dans «&#xa0;%1&#xa0;»&#xa0;: casse %2 sur tout le document</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>comment_lines in &apos;%1&apos;: %2 %3 comments on lines %4-%5</source>
        <extracomment>%2 is toggle, comment or uncomment; %3 is line or block (both kept in English).</extracomment>
        <translation>comment_lines dans «&#xa0;%1&#xa0;»&#xa0;: %2 des commentaires %3 sur les lignes %4-%5</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>line_edit in &apos;%1&apos;: %2 line %3</source>
        <extracomment>%2 is duplicate, delete, move_up or move_down (kept in English).</extracomment>
        <translation>line_edit dans «&#xa0;%1&#xa0;»&#xa0;: %2 de la ligne %3</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>set_eol in &apos;%1&apos;: line endings to %2, converting every existing line ending</source>
        <extracomment>%2 is CRLF, LF or CR.</extracomment>
        <translation>set_eol dans «&#xa0;%1&#xa0;»&#xa0;: fins de ligne en %2, avec conversion de toutes les fins de ligne existantes</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>set_eol in &apos;%1&apos;: line endings to %2, for new lines only</source>
        <translation>set_eol dans «&#xa0;%1&#xa0;»&#xa0;: fins de ligne en %2, pour les nouvelles lignes uniquement</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>set_encoding in &apos;%1&apos;: save as %2 from now on (the text is unchanged; the tab becomes modified)</source>
        <translation>set_encoding dans «&#xa0;%1&#xa0;»&#xa0;: enregistrer en %2 désormais (le texte est inchangé&#x202f;; l&apos;onglet devient modifié)</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>set_encoding in &apos;%1&apos;: RELOAD from disk decoded as %2 (UNSAVED CHANGES WILL BE LOST)</source>
        <translation>set_encoding dans «&#xa0;%1&#xa0;»&#xa0;: RECHARGER depuis le disque en décodant en %2 (LES MODIFICATIONS NON ENREGISTRÉES SERONT PERDUES)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>set_encoding in &apos;%1&apos;: RELOAD from disk decoded as %2</source>
        <translation>set_encoding dans «&#xa0;%1&#xa0;»&#xa0;: RECHARGER depuis le disque en décodant en %2</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>reload_tab: reload &apos;%1&apos; from disk (UNSAVED CHANGES WILL BE LOST)</source>
        <translation>reload_tab&#xa0;: recharger «&#xa0;%1&#xa0;» depuis le disque (LES MODIFICATIONS NON ENREGISTRÉES SERONT PERDUES)</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>rename_file: rename %1 to &apos;%2&apos; in the same folder (its unsaved changes are saved first)</source>
        <translation>rename_file&#xa0;: renommer %1 en «&#xa0;%2&#xa0;» dans le même dossier (ses modifications non enregistrées sont d&apos;abord enregistrées)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>rename_file: rename %1 to &apos;%2&apos; in the same folder</source>
        <translation>rename_file&#xa0;: renommer %1 en «&#xa0;%2&#xa0;» dans le même dossier</translation>
    </message>
    <message>
        <location line="+321"/>
        <source>regex</source>
        <extracomment>Search-mode flag on an approval card, listed with commas before &quot;match&quot;.</extracomment>
        <translation>expr. régulière</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>literal</source>
        <translation>littérale</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>case-sensitive</source>
        <translation>sensible à la casse</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>case-insensitive</source>
        <translation>insensible à la casse</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>whole word</source>
        <translation>mot entier</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>replace every %1 match of &apos;%2&apos; with &apos;%3&apos;</source>
        <extracomment>%1 is a comma-separated list of search flags (regex, case-sensitive, ...).</extracomment>
        <translation>remplacer chaque correspondance (%1) de «&#xa0;%2&#xa0;» par «&#xa0;%3&#xa0;»</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>replace the first %1 match of &apos;%2&apos; with &apos;%3&apos;</source>
        <translation>remplacer la première correspondance (%1) de «&#xa0;%2&#xa0;» par «&#xa0;%3&#xa0;»</translation>
    </message>
    <message>
        <source>apply_edit in %1 open tab(s): %2 (%3 match(es) in total)</source>
        <translation type="vanished">apply_edit dans %1 onglet(s) ouvert(s)&#xa0;: %2 (%3 correspondance(s) au total)</translation>
    </message>
    <message>
        <source>apply_edit in &apos;%1&apos;: %2 (%3 match(es))</source>
        <translation type="vanished">apply_edit dans «&#xa0;%1&#xa0;»&#xa0;: %2 (%3 correspondance(s))</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>(nothing: each match is deleted)</source>
        <translation>(rien&#xa0;: chaque correspondance est supprimée)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>

Matches per tab:
</source>
        <translation>

Correspondances par onglet&#xa0;:
</translation>
    </message>
    <message>
        <location line="+203"/>
        <source>AI tool (MCP) requests: %1</source>
        <extracomment>Approval card heading; %1 describes the requested change.</extracomment>
        <translation>Demande d&apos;un outil d&apos;IA (MCP)&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+50"/>
        <source>Approve</source>
        <translation>Approuver</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Deny</source>
        <translation>Refuser</translation>
    </message>
    <message>
        <location line="+49"/>
        <source>Auto-deny in %1:%2</source>
        <translation>Refus automatique dans %1:%2</translation>
    </message>
    <message>
        <source>git add in %1: stage %2 file(s)</source>
        <translation type="vanished">git add dans %1&#xa0;: indexer %2 fichier(s)</translation>
    </message>
    <message>
        <source>git reset in %1: unstage %2 file(s) (the working copy is kept)</source>
        <translation type="vanished">git reset dans %1&#xa0;: désindexer %2 fichier(s) (la copie de travail est conservée)</translation>
    </message>
    <message>
        <source>git checkout -- in %1: discard the uncommitted changes in %2 file(s)</source>
        <translation type="vanished">git checkout -- dans %1&#xa0;: abandonner les modifications non validées de %2 fichier(s)</translation>
    </message>
    <message>
        <source>Data loss: the working-tree changes in these files are thrown away and cannot be recovered. Each file goes back to its staged (or last committed) content; staged changes are kept and untracked files are never touched.</source>
        <translation type="vanished">Perte de données&#xa0;: les modifications de l&apos;arbre de travail de ces fichiers sont abandonnées et ne pourront pas être récupérées. Chaque fichier revient à son contenu indexé (ou du dernier commit)&#x202f;; les modifications indexées sont conservées et les fichiers non suivis ne sont jamais touchés.</translation>
    </message>
    <message>
        <location filename="../src/mcp_bridge_git.cpp" line="+381"/>
        <source>Staged files on the credential deny-list: %1</source>
        <translation>Fichiers indexés figurant sur la liste de refus des identifiants&#xa0;: %1</translation>
    </message>
    <message>
        <source>git commit on branch &apos;%1&apos; in %2: %3 staged file(s); hooks run</source>
        <translation type="vanished">git commit sur la branche «&#xa0;%1&#xa0;» dans %2&#xa0;: %3 fichier(s) indexé(s)&#x202f;; les hooks s&apos;exécutent</translation>
    </message>
    <message numerus="yes">
        <location line="-77"/>
        <source>discard the uncommitted changes (staged and unstaged) in %n file(s) in %1</source>
        <translation>
            <numerusform>abandonner les modifications non validées (indexées ou non) de %n fichier dans %1</numerusform>
            <numerusform>abandonner les modifications non validées (indexées ou non) de %n fichiers dans %1</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>and delete %n untracked file(s)</source>
        <translation>
            <numerusform>et supprimer %n fichier non suivi</numerusform>
            <numerusform>et supprimer %n fichiers non suivis</numerusform>
        </translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Deleted:</source>
        <translation>Supprimés&#xa0;:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Data loss risk: the uncommitted changes in these files are thrown away (staged ones too). A safety copy is kept, so Undo in Tahni (or git_undo) can bring them back.</source>
        <translation>Risque de perte de données&#xa0;: les modifications non validées de ces fichiers sont abandonnées (y compris celles indexées). Une copie de sécurité est conservée&#xa0;: Annuler dans Tahni (ou git_undo) peut les restaurer.</translation>
    </message>
    <message numerus="yes">
        <location line="+70"/>
        <source>git commit --amend on branch &apos;%1&apos; in %2: replace the last commit (%n staged file(s) added); hooks run</source>
        <translation>
            <numerusform>git commit --amend sur la branche «&#xa0;%1&#xa0;» dans %2&#xa0;: remplacer le dernier commit (%n fichier indexé ajouté)&#x202f;; les hooks s&apos;exécutent</numerusform>
            <numerusform>git commit --amend sur la branche «&#xa0;%1&#xa0;» dans %2&#xa0;: remplacer le dernier commit (%n fichiers indexés ajoutés)&#x202f;; les hooks s&apos;exécutent</numerusform>
        </translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Message:
%1

Staged files:
%2</source>
        <translation>Message&#xa0;:
%1

Fichiers indexés&#xa0;:
%2</translation>
    </message>
    <message>
        <location line="+65"/>
        <source>create branch &apos;%1&apos; at the current commit of &apos;%2&apos; in %3 and switch to it</source>
        <translation>créer la branche «&#xa0;%1&#xa0;» au commit actuel de «&#xa0;%2&#xa0;» dans %3 et basculer dessus</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>create branch &apos;%1&apos; at the current commit of &apos;%2&apos; in %3</source>
        <translation>créer la branche «&#xa0;%1&#xa0;» au commit actuel de «&#xa0;%2&#xa0;» dans %3</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>create branch &apos;%1&apos; at &apos;%2&apos; in %3 and switch to it</source>
        <translation>créer la branche «&#xa0;%1&#xa0;» sur «&#xa0;%2&#xa0;» dans %3 et basculer dessus</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>create branch &apos;%1&apos; at &apos;%2&apos; in %3</source>
        <translation>créer la branche «&#xa0;%1&#xa0;» sur «&#xa0;%2&#xa0;» dans %3</translation>
    </message>
    <message>
        <location line="+66"/>
        <source>switch branch in %1: &apos;%2&apos; -&gt; &apos;%3&apos; (git refuses if it would overwrite local changes; open files reload from disk)</source>
        <translation>changer de branche dans %1&#xa0;: «&#xa0;%2&#xa0;» -&gt; «&#xa0;%3&#xa0;» (git refuse si cela écrase des modifications locales&#x202f;; les fichiers ouverts sont rechargés depuis le disque)</translation>
    </message>
    <message numerus="yes">
        <location line="+79"/>
        <source>git stash push in %1: set aside the changes in %n tracked file(s) (untracked files stay)</source>
        <translation>
            <numerusform>git stash push dans %1&#xa0;: mettre de côté les modifications de %n fichier suivi (les fichiers non suivis restent)</numerusform>
            <numerusform>git stash push dans %1&#xa0;: mettre de côté les modifications de %n fichiers suivis (les fichiers non suivis restent)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+33"/>
        <source>git stash drop in %1: delete stash@{%2} (&apos;%3&apos;)</source>
        <translation>git stash drop dans %1&#xa0;: supprimer stash@{%2} («&#xa0;%3&#xa0;»)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>A copy is kept, so Undo in Tahni (or git_undo) can bring the stash back.</source>
        <translation>Une copie est conservée&#xa0;: Annuler dans Tahni (ou git_undo) peut restaurer la remise.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>git stash %1 in %2: re-apply stash@{%3} (&apos;%4&apos;) and drop it if it applies cleanly</source>
        <extracomment>%1 is the git stash action, pop or apply (kept in English).</extracomment>
        <translation>git stash %1 dans %2&#xa0;: réappliquer la remise stash@{%3} («&#xa0;%4&#xa0;») et la supprimer si elle s&apos;applique proprement</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>git stash %1 in %2: re-apply stash@{%3} (&apos;%4&apos;) and keep it</source>
        <translation>git stash %1 dans %2&#xa0;: réappliquer la remise stash@{%3} («&#xa0;%4&#xa0;») et la conserver</translation>
    </message>
    <message numerus="yes">
        <location line="+39"/>
        <source>git fetch --all --prune in %1: download what is new from %n remote(s) (network; your files and branches do not change)</source>
        <translation>
            <numerusform>git fetch --all --prune dans %1&#xa0;: télécharger les nouveautés de %n dépôt distant (réseau&#x202f;; vos fichiers et branches ne changent pas)</numerusform>
            <numerusform>git fetch --all --prune dans %1&#xa0;: télécharger les nouveautés de %n dépôts distants (réseau&#x202f;; vos fichiers et branches ne changent pas)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+372"/>
        <source>undo in %1: %2</source>
        <translation>annuler dans %1&#xa0;: %2</translation>
    </message>
    <message numerus="yes">
        <location line="+390"/>
        <source>rewrite history of &apos;%1&apos; in %2: the newest %n commit(s) become %3</source>
        <translation>
            <numerusform>réécrire l&apos;historique de «&#xa0;%1&#xa0;» dans %2&#xa0;: le commit le plus récent (%n) devient %3</numerusform>
            <numerusform>réécrire l&apos;historique de «&#xa0;%1&#xa0;» dans %2&#xa0;: les %n commits les plus récents deviennent %3</numerusform>
        </translation>
    </message>
    <message>
        <source>Commit ids change. A backup is kept, so Undo in the Git tool (or git_undo) puts the history back.</source>
        <translation type="vanished">Les identifiants des commits changent. Une sauvegarde est conservée&#xa0;: Annuler dans l&apos;outil Git (ou git_undo) rétablit l&apos;historique.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Commit ids change. A backup is kept, so Undo in Tahni (or git_undo) puts the history back.</source>
        <translation>Les identifiants des commits changent. Une sauvegarde est conservée&#xa0;: Annuler dans Tahni (ou git_undo) rétablit l&apos;historique.</translation>
    </message>
    <message numerus="yes">
        <location line="+4"/>
        <source>%n of these commits are already on the server.</source>
        <translation>
            <numerusform>%n de ces commits est déjà sur le serveur.</numerusform>
            <numerusform>%n de ces commits sont déjà sur le serveur.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+36"/>
        <source>git merge --no-ff &apos;%1&apos; into &apos;%2&apos; in %3 (always makes a merge commit; stops on conflicts)</source>
        <translation>git merge --no-ff «&#xa0;%1&#xa0;» dans «&#xa0;%2&#xa0;» dans %3 (crée toujours un commit de fusion&#x202f;; s&apos;arrête en cas de conflit)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>git merge &apos;%1&apos; into &apos;%2&apos; in %3 (stops on conflicts)</source>
        <translation>git merge «&#xa0;%1&#xa0;» dans «&#xa0;%2&#xa0;» dans %3 (s&apos;arrête en cas de conflit)</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>git revert %1 in %2: add a new commit on &apos;%3&apos; that undoes it (stops on conflicts)</source>
        <translation>git revert %1 dans %2&#xa0;: ajouter sur «&#xa0;%3&#xa0;» un nouveau commit qui l&apos;annule (s&apos;arrête en cas de conflit)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>git cherry-pick %1 in %2: copy it onto &apos;%3&apos; as a new commit (stops on conflicts)</source>
        <translation>git cherry-pick %1 dans %2&#xa0;: le copier sur «&#xa0;%3&#xa0;» comme nouveau commit (s&apos;arrête en cas de conflit)</translation>
    </message>
    <message numerus="yes">
        <location line="+70"/>
        <source>mark %n file(s) as resolved in %1 (git add)</source>
        <translation>
            <numerusform>marquer %n fichier comme résolu dans %1 (git add)</numerusform>
            <numerusform>marquer %n fichiers comme résolus dans %1 (git add)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+16"/>
        <source>resolve %n conflicted file(s) in %1 by keeping our side (the current branch)</source>
        <translation>
            <numerusform>résoudre %n fichier en conflit dans %1 en gardant notre version (la branche actuelle)</numerusform>
            <numerusform>résoudre %n fichiers en conflit dans %1 en gardant notre version (la branche actuelle)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>resolve %n conflicted file(s) in %1 by keeping their side (the incoming change)</source>
        <translation>
            <numerusform>résoudre %n fichier en conflit dans %1 en gardant leur version (la modification entrante)</numerusform>
            <numerusform>résoudre %n fichiers en conflit dans %1 en gardant leur version (la modification entrante)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The other side&apos;s changes in these files are dropped. Undo in Tahni (or git_undo) brings them back.</source>
        <translation>Les modifications de l&apos;autre version dans ces fichiers sont abandonnées. Annuler dans Tahni (ou git_undo) les restaure.</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>continue the %1 in progress in %2</source>
        <translation>continuer l&apos;opération en cours (%1) dans %2</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>abort the %1 in progress in %2 and go back to how things were before it started</source>
        <translation>interrompre l&apos;opération en cours (%1) dans %2 et revenir à l&apos;état d&apos;avant son lancement</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Changes made while resolving are thrown away. A safety copy of your files is kept.</source>
        <translation>Les modifications faites pendant la résolution sont abandonnées. Une copie de sécurité de vos fichiers est conservée.</translation>
    </message>
    <message>
        <location line="+53"/>
        <source>create tag &apos;%1&apos; at %2 in %3</source>
        <translation>créer l&apos;étiquette «&#xa0;%1&#xa0;» sur %2 dans %3</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>create annotated tag &apos;%1&apos; at %2 in %3</source>
        <translation>créer l&apos;étiquette annotée «&#xa0;%1&#xa0;» sur %2 dans %3</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>delete tag &apos;%1&apos; in %2 (only here, not on the server)</source>
        <translation>supprimer l&apos;étiquette «&#xa0;%1&#xa0;» dans %2 (ici seulement, pas sur le serveur)</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>git push %1 tag &apos;%2&apos; from %3 (network)</source>
        <translation>git push %1 de l&apos;étiquette «&#xa0;%2&#xa0;» depuis %3 (réseau)</translation>
    </message>
    <message>
        <location line="+91"/>
        <source>check that %1 answers (git ls-remote; network; nothing changes)</source>
        <translation>vérifier que %1 répond (git ls-remote&#x202f;; réseau&#x202f;; rien ne change)</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>git remote add &apos;%1&apos; %2 in %3</source>
        <translation>git remote add «&#xa0;%1&#xa0;» %2 dans %3</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>point remote &apos;%1&apos; at %2 in %3</source>
        <translation>faire pointer le dépôt distant «&#xa0;%1&#xa0;» vers %2 dans %3</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>rename remote &apos;%1&apos; to &apos;%2&apos; in %3</source>
        <translation>renommer le dépôt distant «&#xa0;%1&#xa0;» en «&#xa0;%2&#xa0;» dans %3</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>remove remote &apos;%1&apos; from %2</source>
        <translation>retirer le dépôt distant «&#xa0;%1&#xa0;» de %2</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Its remote-tracking branches go too. Undo in Tahni (or git_undo) adds it back.</source>
        <translation>Ses branches de suivi distantes disparaissent aussi. Annuler dans Tahni (ou git_undo) le rajoute.</translation>
    </message>
    <message>
        <location line="+82"/>
        <source>create local branch &apos;%1&apos; tracking &apos;%2&apos; in %3 and switch to it</source>
        <translation>créer la branche locale «&#xa0;%1&#xa0;» qui suit «&#xa0;%2&#xa0;» dans %3 et basculer dessus</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>create local branch &apos;%1&apos; tracking &apos;%2&apos; in %3</source>
        <translation>créer la branche locale «&#xa0;%1&#xa0;» qui suit «&#xa0;%2&#xa0;» dans %3</translation>
    </message>
    <message>
        <location line="+40"/>
        <source>git push -u %1 %2 in %3: publish &apos;%2&apos; and link it (network; never forced)</source>
        <translation>git push -u %1 %2 dans %3&#xa0;: publier «&#xa0;%2&#xa0;» et la lier (réseau&#x202f;; jamais forcé)</translation>
    </message>
    <message>
        <location line="+53"/>
        <source>delete branch &apos;%1&apos; on the server &apos;%2&apos; (from %3; network)</source>
        <translation>supprimer la branche «&#xa0;%1&#xa0;» sur le serveur «&#xa0;%2&#xa0;» (depuis %3&#x202f;; réseau)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Notepatra has no copy of this branch, so it cannot be restored afterwards.</source>
        <translation>Notepatra n&apos;a aucune copie de cette branche&#xa0;: elle ne pourra donc pas être restaurée ensuite.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>It goes for everyone using the server. Undo in Tahni (or git_undo) can upload it again.</source>
        <translation>Elle disparaît pour tous ceux qui utilisent le serveur. Annuler dans Tahni (ou git_undo) peut la renvoyer.</translation>
    </message>
    <message>
        <location line="+65"/>
        <source>rename branch &apos;%1&apos; to &apos;%2&apos; in %3</source>
        <translation>renommer la branche «&#xa0;%1&#xa0;» en «&#xa0;%2&#xa0;» dans %3</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>delete branch &apos;%1&apos; in %2, even if it has commits no other branch has (it was at %3)</source>
        <translation>supprimer la branche «&#xa0;%1&#xa0;» dans %2, même si elle contient des commits qu&apos;aucune autre branche n&apos;a (elle était sur %3)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>delete branch &apos;%1&apos; in %2 (it was at %3)</source>
        <translation>supprimer la branche «&#xa0;%1&#xa0;» dans %2 (elle était sur %3)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Its last commit is kept, so Undo in Tahni (or git_undo) can bring the branch back.</source>
        <translation>Son dernier commit est conservé&#xa0;: Annuler dans Tahni (ou git_undo) peut restaurer la branche.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>link branch &apos;%1&apos; to &apos;%2&apos; in %3 (pull and push use it)</source>
        <translation>lier la branche «&#xa0;%1&#xa0;» à «&#xa0;%2&#xa0;» dans %3 (pull et push l&apos;utilisent)</translation>
    </message>
    <message>
        <location line="+94"/>
        <source>git reset --%1 in %2: move &apos;%3&apos; to %4</source>
        <translation>git reset --%1 dans %2&#xa0;: déplacer «&#xa0;%3&#xa0;» vers %4</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Commits that leave the branch:</source>
        <translation>Commits qui quittent la branche&#xa0;:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Uncommitted changes thrown away:</source>
        <translation>Modifications non validées abandonnées&#xa0;:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Data loss risk: uncommitted changes in tracked files are thrown away. A safety copy is kept, so Undo in Tahni (or git_undo) can bring them back.</source>
        <translation>Risque de perte de données&#xa0;: les modifications non validées des fichiers suivis sont abandonnées. Une copie de sécurité est conservée&#xa0;: Annuler dans Tahni (ou git_undo) peut les restaurer.</translation>
    </message>
    <message>
        <location line="+45"/>
        <source>set your git name and email for every repository (global) to %1 &lt;%2&gt;</source>
        <translation>définir votre nom et votre e-mail git pour tous les dépôts (global) sur %1 &lt;%2&gt;</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>set your git name and email for %3 to %1 &lt;%2&gt;</source>
        <translation>définir votre nom et votre e-mail git pour %3 sur %1 &lt;%2&gt;</translation>
    </message>
    <message>
        <location line="+94"/>
        <source>git clone %1 into %2 (network)</source>
        <translation>git clone %1 dans %2 (réseau)</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>git init in %1: start keeping versions of this folder</source>
        <translation>git init dans %1&#xa0;: commencer à conserver des versions de ce dossier</translation>
    </message>
    <message>
        <source>git stash push -u in %1: set aside the changes in %2 file(s), untracked ones included</source>
        <translation type="vanished">git stash push -u dans %1&#xa0;: mettre de côté les modifications de %2 fichier(s), fichiers non suivis compris</translation>
    </message>
    <message>
        <source>git stash push -u in %1: set aside the changes in %2 file(s), untracked ones included (&apos;%3&apos;)</source>
        <extracomment>%3 is the stash message the client supplied.</extracomment>
        <translation type="vanished">git stash push -u dans %1&#xa0;: mettre de côté les modifications de %2 fichier(s), fichiers non suivis compris («&#xa0;%3&#xa0;»)</translation>
    </message>
    <message>
        <location line="-1846"/>
        <source>git stash %1 in %2: re-apply the latest stash (stash@{0}) and drop it if it applies cleanly</source>
        <extracomment>%1 is the git stash action, pop or apply (kept in English).</extracomment>
        <translation>git stash %1 dans %2&#xa0;: réappliquer la dernière remise (stash@{0}) et la supprimer si elle s&apos;applique proprement</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>git stash %1 in %2: re-apply the latest stash (stash@{0}) and keep it</source>
        <translation>git stash %1 dans %2&#xa0;: réappliquer la dernière remise (stash@{0}) et la conserver</translation>
    </message>
    <message>
        <location line="-37"/>
        <location line="+1160"/>
        <source>Message:
</source>
        <translation>Message&#xa0;:
</translation>
    </message>
    <message>
        <source>git fetch from remote &apos;%1&apos; in %2 (network)</source>
        <translation type="vanished">git fetch depuis le dépôt distant «&#xa0;%1&#xa0;» dans %2 (réseau)</translation>
    </message>
    <message>
        <location line="-1005"/>
        <source>git pull --ff-only: fast-forward &apos;%1&apos; to &apos;%2&apos; in %3 (network; refused if the branches diverged)</source>
        <translation>git pull --ff-only&#xa0;: avance rapide de «&#xa0;%1&#xa0;» vers «&#xa0;%2&#xa0;» dans %3 (réseau&#x202f;; refusé si les branches ont divergé)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>git pull: merge &apos;%2&apos; into &apos;%1&apos; in %3 (network; may create a merge commit or stop on conflicts)</source>
        <translation>git pull&#xa0;: fusionner «&#xa0;%2&#xa0;» dans «&#xa0;%1&#xa0;» dans %3 (réseau&#x202f;; peut créer un commit de fusion ou s&apos;arrêter en cas de conflit)</translation>
    </message>
    <message>
        <location line="+89"/>
        <source>git push -u: send &apos;%1&apos; to &apos;%2&apos; in %3 and link them (network; never forced)</source>
        <translation>git push -u&#xa0;: envoyer «&#xa0;%1&#xa0;» vers «&#xa0;%2&#xa0;» dans %3 et les lier (réseau&#x202f;; jamais forcé)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>git push: send &apos;%1&apos; to &apos;%2&apos; in %3 (network; never forced)</source>
        <translation>git push&#xa0;: envoyer «&#xa0;%1&#xa0;» vers «&#xa0;%2&#xa0;» dans %3 (réseau&#x202f;; jamais forcé)</translation>
    </message>
    <message>
        <location filename="../src/mcp_bridge.cpp" line="+243"/>
        <source>stage hunk %1 of %2 (%3) into the git index</source>
        <translation>indexer le bloc %1 sur %2 (%3) dans l&apos;index git</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>revert hunk %1 of %2 (%3) in the working copy</source>
        <translation>annuler le bloc %1 sur %2 (%3) dans la copie de travail</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Data loss: the lines this hunk added or changed are removed from the file and cannot be recovered.</source>
        <translation>Perte de données&#xa0;: les lignes ajoutées ou modifiées par ce bloc sont retirées du fichier et ne pourront pas être récupérées.</translation>
    </message>
    <message>
        <location line="+60"/>
        <source>resolve conflict %1 in %2 (lines %3-%4) taking both sides (ours, then theirs), then save the file</source>
        <translation>résoudre le conflit %1 dans %2 (lignes %3-%4) en gardant les deux côtés (ours, puis theirs), puis enregistrer le fichier</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>resolve conflict %1 in %2 (lines %3-%4) taking %5, then save the file</source>
        <extracomment>%5 is ours or theirs (kept in English).</extracomment>
        <translation>résoudre le conflit %1 dans %2 (lignes %3-%4) en gardant %5, puis enregistrer le fichier</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>(the region becomes empty)</source>
        <translation>(la zone devient vide)</translation>
    </message>
    <message>
        <location line="+74"/>
        <source>unknown</source>
        <extracomment>Shown on an approval card when a reminder&apos;s due time is unknown.</extracomment>
        <translation>inconnue</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>delete the reminder on note &apos;%1&apos; (due %2)</source>
        <translation>supprimer le rappel de la note «&#xa0;%1&#xa0;» (échéance %2)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>dismiss the reminder on note &apos;%1&apos; (due %2); it will not fire again</source>
        <translation>ignorer le rappel de la note «&#xa0;%1&#xa0;» (échéance %2)&#x202f;; il ne se déclenchera plus</translation>
    </message>
    <message>
        <source>snooze the reminder on note &apos;%1&apos; for %2 minute(s), until %3</source>
        <translation type="vanished">reporter le rappel de la note «&#xa0;%1&#xa0;» de %2 minute(s), jusqu&apos;à %3</translation>
    </message>
    <message numerus="yes">
        <location line="-1244"/>
        <source>save_all: save %n modified file(s) to disk</source>
        <translation>
            <numerusform>save_all&#xa0;: enregistrer %n fichier modifié sur le disque</numerusform>
            <numerusform>save_all&#xa0;: enregistrer %n fichiers modifiés sur le disque</numerusform>
        </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>save_all: save %1 to disk (%2 skipped)</source>
        <extracomment>%1 = &quot;N modified file(s)&quot;, %2 = &quot;N untitled tab(s)&quot;.</extracomment>
        <translation>save_all&#xa0;: enregistrer %1 sur le disque (hors %2)</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n modified file(s)</source>
        <translation>
            <numerusform>%n fichier modifié</numerusform>
            <numerusform>%n fichiers modifiés</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n untitled tab(s)</source>
        <translation>
            <numerusform>%n onglet sans titre</numerusform>
            <numerusform>%n onglets sans titre</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+47"/>
        <source>%1 in &apos;%2&apos;: %1 the last %n edit(s)</source>
        <extracomment>%1 is the verb name undo or redo (kept in English), %2 the tab, %n the number of edits.</extracomment>
        <translation>
            <numerusform>%1 dans «&#xa0;%2&#xa0;»&#xa0;: %1 de %n modification (la dernière)</numerusform>
            <numerusform>%1 dans «&#xa0;%2&#xa0;»&#xa0;: %1 des %n dernières modifications</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>apply_edit in %1 open tab(s): %2 (%n match(es) in total)</source>
        <extracomment>%1 = number of open tabs, %2 = the edit; %n = matches in total.</extracomment>
        <translation type="vanished">
            <numerusform>apply_edit dans %1 onglet(s) ouvert(s)&#xa0;: %2 (%n correspondance au total)</numerusform>
            <numerusform>apply_edit dans %1 onglet(s) ouvert(s)&#xa0;: %2 (%n correspondances au total)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+467"/>
        <source>apply_edit in %1: %2 (%n match(es) in total)</source>
        <extracomment>%1 = &quot;N open tab(s)&quot;, %2 = the edit; %n = matches in total.</extracomment>
        <translation>
            <numerusform>apply_edit dans %1&#xa0;: %2 (%n correspondance au total)</numerusform>
            <numerusform>apply_edit dans %1&#xa0;: %2 (%n correspondances au total)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n open tab(s)</source>
        <translation>
            <numerusform>%n onglet ouvert</numerusform>
            <numerusform>%n onglets ouverts</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+4"/>
        <source>apply_edit in &apos;%1&apos;: %2 (%n match(es))</source>
        <translation>
            <numerusform>apply_edit dans «&#xa0;%1&#xa0;»&#xa0;: %2 (%n correspondance)</numerusform>
            <numerusform>apply_edit dans «&#xa0;%1&#xa0;»&#xa0;: %2 (%n correspondances)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location filename="../src/mcp_bridge_git.cpp" line="-676"/>
        <source>git add in %1: stage %n file(s)</source>
        <translation>
            <numerusform>git add dans %1&#xa0;: indexer %n fichier</numerusform>
            <numerusform>git add dans %1&#xa0;: indexer %n fichiers</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+34"/>
        <source>git reset in %1: unstage %n file(s) (the working copy is kept)</source>
        <translation>
            <numerusform>git reset dans %1&#xa0;: désindexer %n fichier (la copie de travail est conservée)</numerusform>
            <numerusform>git reset dans %1&#xa0;: désindexer %n fichiers (la copie de travail est conservée)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>git checkout -- in %1: discard the uncommitted changes in %n file(s)</source>
        <translation type="vanished">
            <numerusform>git checkout -- dans %1&#xa0;: abandonner les modifications non validées de %n fichier</numerusform>
            <numerusform>git checkout -- dans %1&#xa0;: abandonner les modifications non validées de %n fichiers</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+163"/>
        <source>git commit on branch &apos;%1&apos; in %2: %n staged file(s); hooks run</source>
        <translation>
            <numerusform>git commit sur la branche «&#xa0;%1&#xa0;» dans %2&#xa0;: %n fichier indexé&#x202f;; les hooks s&apos;exécutent</numerusform>
            <numerusform>git commit sur la branche «&#xa0;%1&#xa0;» dans %2&#xa0;: %n fichiers indexés&#x202f;; les hooks s&apos;exécutent</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+149"/>
        <source>switch branch in %1: &apos;%2&apos; -&gt; &apos;%3&apos;, throwing away the uncommitted changes in %n file(s) (open files reload from disk)</source>
        <translation>
            <numerusform>changer de branche dans %1&#xa0;: «&#xa0;%2&#xa0;» -&gt; «&#xa0;%3&#xa0;», en abandonnant les modifications non validées de %n fichier (les fichiers ouverts sont rechargés depuis le disque)</numerusform>
            <numerusform>changer de branche dans %1&#xa0;: «&#xa0;%2&#xa0;» -&gt; «&#xa0;%3&#xa0;», en abandonnant les modifications non validées de %n fichiers (les fichiers ouverts sont rechargés depuis le disque)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Data loss risk: uncommitted changes are thrown away. A safety copy is kept, so Undo in Tahni (or git_undo) can bring them back.</source>
        <translation>Risque de perte de données&#xa0;: les modifications non validées sont abandonnées. Une copie de sécurité est conservée&#xa0;: Annuler dans Tahni (ou git_undo) peut les restaurer.</translation>
    </message>
    <message numerus="yes">
        <location line="+57"/>
        <source>git stash push -u in %1: set aside the changes in %n file(s), untracked ones included</source>
        <translation>
            <numerusform>git stash push -u dans %1&#xa0;: mettre de côté les modifications de %n fichier, fichiers non suivis compris</numerusform>
            <numerusform>git stash push -u dans %1&#xa0;: mettre de côté les modifications de %n fichiers, fichiers non suivis compris</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+5"/>
        <source>git stash push -u in %1: set aside the changes in %n file(s), untracked ones included (&apos;%2&apos;)</source>
        <translation>
            <numerusform>git stash push -u dans %1&#xa0;: mettre de côté les modifications de %n fichier, fichiers non suivis compris («&#xa0;%2&#xa0;»)</numerusform>
            <numerusform>git stash push -u dans %1&#xa0;: mettre de côté les modifications de %n fichiers, fichiers non suivis compris («&#xa0;%2&#xa0;»)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location filename="../src/mcp_bridge.cpp" line="+725"/>
        <source>snooze the reminder on note &apos;%1&apos; for %n minute(s), until %2</source>
        <translation>
            <numerusform>reporter le rappel de la note «&#xa0;%1&#xa0;» de %n minute, jusqu&apos;à %2</numerusform>
            <numerusform>reporter le rappel de la note «&#xa0;%1&#xa0;» de %n minutes, jusqu&apos;à %2</numerusform>
        </translation>
    </message>
    <message>
        <location line="+47"/>
        <source>rename note &apos;%1&apos; to &apos;%2&apos; (the file is renamed to match)</source>
        <translation>renommer la note «&#xa0;%1&#xa0;» en «&#xa0;%2&#xa0;» (le fichier est renommé en conséquence)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>move note &apos;%1&apos; to the Noter Trash (restore_note brings it back)</source>
        <translation>déplacer la note «&#xa0;%1&#xa0;» dans la corbeille de Noter (restore_note la restaure)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>restore note &apos;%1&apos; from the Noter Trash to the Inbox</source>
        <translation>restaurer la note «&#xa0;%1&#xa0;» de la corbeille de Noter vers la boîte de réception</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>This cannot be undone: the note and its backup copies are deleted from disk.</source>
        <translation>Action irréversible&#xa0;: la note et ses copies de sauvegarde sont supprimées du disque.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>permanently delete note &apos;%1&apos; from the Noter Trash</source>
        <translation>supprimer définitivement la note «&#xa0;%1&#xa0;» de la corbeille de Noter</translation>
    </message>
    <message>
        <location line="+53"/>
        <source>export note &apos;%1&apos; as %2 to %3 (images go to a .assets folder next to it)</source>
        <translation>exporter la note «&#xa0;%1&#xa0;» en %2 vers %3 (les images vont dans un dossier .assets à côté)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>export note &apos;%1&apos; as %2 to %3</source>
        <translation>exporter la note «&#xa0;%1&#xa0;» en %2 vers %3</translation>
    </message>
    <message>
        <location line="+243"/>
        <source>change preference %1: %2 -&gt; %3 (applied to every open editor and saved)</source>
        <extracomment>%1 is a preference key (kept in English); %2 and %3 the old and new values.</extracomment>
        <translation>modifier la préférence %1&#xa0;: %2 -&gt; %3 (appliqué à tous les éditeurs ouverts et enregistré)</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>set the workspace folder to %1 (was: %2). Read tools such as search_project and the git tools then see the files under it.</source>
        <translation>définir le dossier de l&apos;espace de travail sur %1 (auparavant&#xa0;: %2). Les outils de lecture comme search_project et les outils git voient alors les fichiers qu&apos;il contient.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>none</source>
        <comment>no previous workspace folder</comment>
        <translation>aucun</translation>
    </message>
    <message>
        <location line="+48"/>
        <source>driver %1, database %2</source>
        <extracomment>Approval card: a saved database connection. %1 is a Qt SQL driver name.</extracomment>
        <translation>pilote %1, base de données %2</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>driver %1, database %2, host %3</source>
        <extracomment>Approval card: a saved database connection. %3 is host or host:port.</extracomment>
        <translation>pilote %1, base de données %2, hôte %3</translation>
    </message>
    <message>
        <location line="+93"/>
        <source>This changes data in the database. Notepatra cannot undo it.</source>
        <translation>Ceci modifie des données dans la base. Notepatra ne peut pas l&apos;annuler.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>run SQL on connection &apos;%1&apos; (%2): 1 statement</source>
        <translation>exécuter du SQL sur la connexion «&#xa0;%1&#xa0;» (%2)&#xa0;: 1 instruction</translation>
    </message>
    <message>
        <location line="+48"/>
        <source>delete the saved database connection &apos;%1&apos; (%2). The database itself is not touched.</source>
        <translation>supprimer la connexion de base de données enregistrée «&#xa0;%1&#xa0;» (%2). La base de données elle-même n&apos;est pas touchée.</translation>
    </message>
    <message>
        <location line="+110"/>
        <source>The saved password and connection options are cleared because the server or account changes; the user re-enters them in Manage Connections.</source>
        <translation>Le mot de passe et les options de connexion enregistrés sont effacés car le serveur ou le compte change&#x202f;; l&apos;utilisateur les saisit à nouveau dans Gérer les connexions.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>add the database connection &apos;%1&apos; (no password is stored; the user enters it in Manage Connections)</source>
        <translation>ajouter la connexion de base de données «&#xa0;%1&#xa0;» (aucun mot de passe n&apos;est stocké&#x202f;; l&apos;utilisateur le saisit dans Gérer les connexions)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>update the database connection &apos;%1&apos;</source>
        <translation>mettre à jour la connexion de base de données «&#xa0;%1&#xa0;»</translation>
    </message>
    <message>
        <location line="+10"/>
        <location line="+4"/>
        <source>loopback: this machine</source>
        <translation>boucle locale&#xa0;: cette machine</translation>
    </message>
    <message>
        <location line="-1"/>
        <source>resolved by DNS when sent</source>
        <translation>résolu par DNS à l&apos;envoi</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>link-local network address</source>
        <translation>adresse réseau link-local</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>private network address</source>
        <translation>adresse de réseau privé</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>public address</source>
        <translation>adresse publique</translation>
    </message>
    <message>
        <location line="+150"/>
        <source>send HTTP %1 to %2://%3%4%5</source>
        <extracomment>%1 is the HTTP method; %2://%3%4%5 together form the URL (scheme, host, :port, path).</extracomment>
        <translation>envoyer HTTP %1 à %2://%3%4%5</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Host: %1 (%2)</source>
        <extracomment>%2 says what kind of address the host is (loopback, private network, ...).</extracomment>
        <translation>Hôte&#xa0;: %1 (%2)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Query string: %1 characters (not shown)</source>
        <translation>Chaîne de requête&#xa0;: %1 caractères (non affichée)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Headers: %1</source>
        <translation>En-têtes&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>none</source>
        <comment>no HTTP headers</comment>
        <translation>aucun</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Body: %1 bytes</source>
        <translation>Corps&#xa0;: %1 octets</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Variables from: the .http file only (no environment)</source>
        <translation>Variables issues&#xa0;: du fichier .http uniquement (pas d&apos;environnement)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Variables from: environment &apos;%1&apos; and the .http file</source>
        <translation>Variables issues&#xa0;: de l&apos;environnement «&#xa0;%1&#xa0;» et du fichier .http</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Exactly this request is sent: variables were resolved for this card and are not resolved again. Redirects are not followed; 30 s timeout. The REST Client tab shows the response; its own request fields are left as they are.</source>
        <translation>C&apos;est exactement cette requête qui est envoyée&#xa0;: les variables ont été résolues pour cette carte et ne le sont pas à nouveau. Les redirections ne sont pas suivies&#x202f;; délai d&apos;expiration de 30 s. L&apos;onglet Client REST affiche la réponse&#x202f;; ses propres champs de requête restent inchangés.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>History keeps the request as written ({{variables}} unexpanded) with secrets as &lt;redacted&gt;: secret headers (Authorization, Cookie, any *key* header), URL user-info and token-like query values, and secret-named fields of a JSON or form body; any other body is kept only if it is under 4 KB of text.</source>
        <translation>L&apos;historique conserve la requête telle qu&apos;écrite ({{variables}} non développées) avec les secrets remplacés par &lt;redacted&gt;&#xa0;: en-têtes secrets (Authorization, Cookie, tout en-tête *key*), informations utilisateur de l&apos;URL et valeurs de requête ressemblant à des jetons, et champs à nom secret d&apos;un corps JSON ou de formulaire&#x202f;; tout autre corps n&apos;est conservé que s&apos;il fait moins de 4 Ko de texte.</translation>
    </message>
    <message>
        <location line="+36"/>
        <source>clear the recent files list (%1 entries; the files themselves are not touched)</source>
        <translation>effacer la liste des fichiers récents (%1 entrées&#x202f;; les fichiers eux-mêmes ne sont pas touchés)</translation>
    </message>
</context>
<context>
    <name>MergeHelperWidget</name>
    <message>
        <location filename="../src/merge_helper_widget.cpp" line="+122"/>
        <source>ours</source>
        <comment>git merge: our side of a conflict</comment>
        <translation>la nôtre (ours)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>theirs</source>
        <comment>git merge: their side of a conflict</comment>
        <translation>la leur (theirs)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Conflict %1/%2 — %3 ↔ %4 (line %5)</source>
        <translation>Conflit %1/%2 — %3 ↔ %4 (ligne %5)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Take ours</source>
        <translation>Garder la nôtre</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Take theirs</source>
        <translation>Garder la leur</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Take both</source>
        <translation>Garder les deux</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Jump →</source>
        <translation>Aller →</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>▼ Conflict %1/%2  —  ours: %3   theirs: %4</source>
        <translation>▼ Conflit %1/%2  —  nôtre&#xa0;: %3   leur&#xa0;: %4</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>incoming</source>
        <translation>entrant</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Merge helper — no editor attached.</source>
        <translation>Assistant de fusion — aucun éditeur associé.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>(unsaved buffer)</source>
        <translation>(tampon non enregistré)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✓ %1 — no remaining conflicts</source>
        <translation>✓ %1 — plus aucun conflit</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Resolve conflicts in %1 — %2 remaining</source>
        <translation>Résoudre les conflits dans %1 — %2 restant(s)</translation>
    </message>
</context>
<context>
    <name>MermaidImport</name>
    <message>
        <location filename="../src/diagram/mermaid_import.cpp" line="+168"/>
        <source>Supported: Mermaid flowcharts, i.e. text that starts with &quot;flowchart&quot; or &quot;graph&quot; (TD, TB, BT, LR or RL).</source>
        <translation>Pris en charge&#xa0;: les organigrammes Mermaid, c&apos;est-à-dire un texte qui commence par «&#xa0;flowchart&#xa0;» ou «&#xa0;graph&#xa0;» (TD, TB, BT, LR ou RL).</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>there is no Mermaid text to import</source>
        <translation>il n&apos;y a aucun texte Mermaid à importer</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Mermaid &quot;%1&quot; diagrams cannot be imported. %2</source>
        <extracomment>%1 = a Mermaid diagram type (sequenceDiagram, ...), %2 = the &quot;Supported: ...&quot; sentence.</extracomment>
        <translation>Les diagrammes Mermaid «&#xa0;%1&#xa0;» ne peuvent pas être importés. %2</translation>
    </message>
    <message>
        <location line="+148"/>
        <source>the Mermaid flowchart has no nodes or edges to import</source>
        <translation>l&apos;organigramme Mermaid n&apos;a aucun nœud ni aucune arête à importer</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>found no Mermaid flowchart nodes or edges to import. %1</source>
        <extracomment>%1 = the &quot;Supported: ...&quot; sentence.</extracomment>
        <translation>aucun nœud ni aucune arête d&apos;organigramme Mermaid à importer n&apos;a été trouvé. %1</translation>
    </message>
</context>
<context>
    <name>NotebookRender</name>
    <message>
        <location filename="../src/notebook_render.cpp" line="+185"/>
        <source>invalid notebook JSON: %1</source>
        <translation>JSON de notebook non valide&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>invalid notebook JSON: top level is not an object</source>
        <translation>JSON de notebook non valide&#xa0;: le niveau supérieur n&apos;est pas un objet</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>unsupported nbformat %1 (only nbformat 4 is supported)</source>
        <translation>nbformat %1 non pris en charge (seul nbformat 4 est pris en charge)</translation>
    </message>
    <message>
        <location line="+83"/>
        <source>(empty notebook)</source>
        <translation>(notebook vide)</translation>
    </message>
</context>
<context>
    <name>NotepatraFontPack::Installer</name>
    <message>
        <location filename="../src/fontpack.cpp" line="+229"/>
        <source>blocked by cloud-free policy — copy the font file into %1 manually</source>
        <translation>bloqué par la politique sans cloud — copiez manuellement le fichier de police dans %1</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>cancelled</source>
        <translation>annulé</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>payload too small (%1 bytes) — upstream may have returned an error page</source>
        <translation>contenu trop petit (%1 octets) — la source a peut-être renvoyé une page d&apos;erreur</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>SHA-256 mismatch — expected %1, got %2</source>
        <translation>SHA-256 différent — attendu %1, obtenu %2</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>could not write %1: %2</source>
        <translation>impossible d&apos;écrire %1&#xa0;: %2</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Qt rejected the font file (corrupt or unsupported format)</source>
        <translation>Qt a rejeté le fichier de police (corrompu ou format non pris en charge)</translation>
    </message>
</context>
<context>
    <name>NotepatraPlugins</name>
    <message>
        <location filename="../src/plugin_loader.cpp" line="+45"/>
        <source>Renders Vega-Lite charts (bar / line / scatter / area / composite) inline in the chat transcript. Powered by QtWebEngine + vega-embed — Linux &amp; Windows Full builds only (macOS Full is DuckDB-only, no inline Vega rendering).</source>
        <translation>Affiche les graphiques Vega-Lite (barres / lignes / nuages de points / aires / composites) directement dans la discussion. Basé sur QtWebEngine + vega-embed — versions Full pour Linux et Windows uniquement (la version Full pour macOS se limite à DuckDB, sans rendu Vega intégré).</translation>
    </message>
</context>
<context>
    <name>NpTextField</name>
    <message>
        <location filename="../src/text_field.cpp" line="+165"/>
        <source>The result does not fit in this field.</source>
        <translation>Le résultat ne tient pas dans ce champ.</translation>
    </message>
</context>
<context>
    <name>NppStatusBar</name>
    <message>
        <location filename="../src/statusbar.cpp" line="+45"/>
        <source>length : %1   lines : %2   words : %3</source>
        <extracomment>Status bar: %1 = document length in characters, %2 = line count, %3 = word count.</extracomment>
        <translation>longueur&#xa0;: %1   lignes&#xa0;: %2   mots&#xa0;: %3</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>length : %1   lines : %2</source>
        <extracomment>Status bar: %1 = document length in characters, %2 = line count.</extracomment>
        <translation>longueur&#xa0;: %1   lignes&#xa0;: %2</translation>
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
        <translation>Texte brut</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Normal text</source>
        <comment>status bar: language of a new tab</comment>
        <translation>Texte normal</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+101"/>
        <source>Click to change language</source>
        <translation>Cliquez pour changer de langage</translation>
    </message>
    <message>
        <location line="-82"/>
        <source>Modified (unsaved) lines · saved-this-session lines</source>
        <translation>Lignes modifiées (non enregistrées) · lignes enregistrées pendant cette session</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Phonetic typing is on. Click to change the language or turn it off</source>
        <translation>La saisie phonétique est activée. Cliquez pour changer de langue ou la désactiver</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Click to change line endings</source>
        <translation>Cliquez pour changer les fins de ligne</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Click to change encoding</source>
        <translation>Cliquez pour changer d&apos;encodage</translation>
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
        <translation>Ln&#xa0;: %1   Col&#xa0;: %2   Pos&#xa0;: %3</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>%1   |   Sel : %2 | %3</source>
        <extracomment>Status bar: %1 = cursor position text, %2 = selected characters, %3 = selected lines.</extracomment>
        <translation>%1   |   Sél&#xa0;: %2 | %3</translation>
    </message>
    <message>
        <location line="+35"/>
        <source>%1 modified  ·  %2 saved</source>
        <extracomment>Status bar: lines modified and not saved, lines saved this session.</extracomment>
        <translation>%1 modifiée(s)  ·  %2 enregistrée(s)</translation>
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
        <translation>La version sans cloud a refusé %1 — seuls les points de terminaison LLM sur localhost / réseau privé sont autorisés dans cette variante (notepatra-local-ai).</translation>
    </message>
    <message>
        <location line="+163"/>
        <source>Authentication failed (HTTP %1) — your API key is invalid, expired, or lacks access to this model. Open the AI panel ⚙ and paste a valid key.</source>
        <translation>Échec de l&apos;authentification (HTTP %1) — votre clé d&apos;API est invalide, expirée ou n&apos;a pas accès à ce modèle. Ouvrez ⚙ dans le panneau IA et collez une clé valide.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Payment required (HTTP 402) — your account is out of credits. Top up at your provider, or pick a free model.</source>
        <translation>Paiement requis (HTTP 402) — votre compte n&apos;a plus de crédits. Rechargez-le chez votre fournisseur ou choisissez un modèle gratuit.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Not found (HTTP 404) — check the model name and backend URL in the AI panel.</source>
        <translation>Introuvable (HTTP 404) — vérifiez le nom du modèle et l&apos;URL du moteur dans le panneau IA.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Rate limited (HTTP 429) — too many requests; wait a moment and try again.</source>
        <translation>Limite de requêtes atteinte (HTTP 429) — trop de requêtes&#x202f;; patientez un instant et réessayez.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Provider server error (HTTP %1) — the AI service failed; try again shortly.</source>
        <translation>Erreur du serveur du fournisseur (HTTP %1) — le service d&apos;IA a échoué&#x202f;; réessayez dans un instant.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Request failed (HTTP %1).</source>
        <translation>La requête a échoué (HTTP %1).</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Request failed.</source>
        <translation>La requête a échoué.</translation>
    </message>
    <message>
        <location line="+95"/>
        <source>Failed to re-send OpenAI-compat request</source>
        <translation>Impossible de renvoyer la requête compatible OpenAI</translation>
    </message>
    <message>
        <location line="+69"/>
        <source>The window is your Context limit of %1 tokens.</source>
        <translation>La fenêtre correspond à votre limite de contexte de %1 jetons.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The window is the app&apos;s default of %1 tokens for local models.</source>
        <translation>La fenêtre est la valeur par défaut de l&apos;application pour les modèles locaux, soit %1 jetons.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The window is the model&apos;s own, %1 tokens.</source>
        <translation>La fenêtre est celle du modèle, soit %1 jetons.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Raise the Context limit in AI Settings: the model is trained on %1 tokens.</source>
        <translation>Augmentez la limite de contexte dans Paramètres IA&#xa0;: le modèle est entraîné sur %1 jetons.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Pick a model with a larger context window.</source>
        <translation>Choisissez un modèle doté d&apos;une fenêtre de contexte plus grande.</translation>
    </message>
    <message>
        <location line="+91"/>
        <source>Switch to Chat mode (not Coding or Data), which sends no tool definitions.</source>
        <translation>Passez en mode Discussion (et non Code ou Données), qui n&apos;envoie aucune définition d&apos;outil.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Send less with your message: a shorter question, or a smaller selection or file.</source>
        <translation>Envoyez moins de contenu avec votre message&#xa0;: une question plus courte, ou une sélection ou un fichier plus petit.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Press Refresh next to the model list to start again from the plain estimate: it was multiplied by %1 after the server counted an earlier request higher.</source>
        <translation>Cliquez sur Actualiser à côté de la liste des modèles pour repartir de l&apos;estimation de base&#xa0;: elle a été multipliée par %1 après que le serveur a compté plus de jetons que prévu pour une requête précédente.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>This turn was stopped before its next request: the server counts this model&apos;s prompts higher than estimated, and now the system prompt, the tool definitions, your message and this turn&apos;s steps, shortened as far as they go, need about %1 tokens, more than the window leaves after room for the reply.</source>
        <translation>Ce tour a été arrêté avant sa requête suivante&#xa0;: le serveur compte plus de jetons que prévu pour les invites de ce modèle, et maintenant l&apos;invite système, les définitions d&apos;outils, votre message et les étapes de ce tour, raccourcis au maximum, nécessitent environ %1 jetons, soit plus que ce que la fenêtre laisse après la place réservée à la réponse.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>This turn was stopped before its next request: the server counts this model&apos;s prompts higher than estimated, and now the system prompt, your message and this turn&apos;s steps, shortened as far as they go, need about %1 tokens, more than the window leaves after room for the reply.</source>
        <translation>Ce tour a été arrêté avant sa requête suivante&#xa0;: le serveur compte plus de jetons que prévu pour les invites de ce modèle, et maintenant l&apos;invite système, votre message et les étapes de ce tour, raccourcis au maximum, nécessitent environ %1 jetons, soit plus que ce que la fenêtre laisse après la place réservée à la réponse.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>This request was not sent: the system prompt, the tool definitions and your message need about %1 tokens, more than the window leaves after room for the reply.</source>
        <translation>Cette requête n&apos;a pas été envoyée&#xa0;: l&apos;invite système, les définitions d&apos;outils et votre message nécessitent environ %1 jetons, soit plus que ce que la fenêtre laisse après la place réservée à la réponse.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>This request was not sent: the system prompt and your message need about %1 tokens, more than the window leaves after room for the reply.</source>
        <translation>Cette requête n&apos;a pas été envoyée&#xa0;: l&apos;invite système et votre message nécessitent environ %1 jetons, soit plus que ce que la fenêtre laisse après la place réservée à la réponse.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>To fix it, do one of these:</source>
        <translation>Pour y remédier, faites l&apos;une des choses suivantes&#xa0;:</translation>
    </message>
    <message>
        <location line="+46"/>
        <location line="+214"/>
        <location line="+346"/>
        <source>Network manager unavailable</source>
        <translation>Gestionnaire réseau indisponible</translation>
    </message>
    <message>
        <location line="-548"/>
        <location line="+322"/>
        <location line="+67"/>
        <location line="+107"/>
        <location line="+157"/>
        <location line="+34"/>
        <source>Invalid backend URL: %1</source>
        <translation>URL de moteur non valide&#xa0;: %1</translation>
    </message>
    <message>
        <location line="-683"/>
        <source>Cloud-free build refused %1 — pick a local backend (Ollama / llama.cpp).</source>
        <translation>La version sans cloud a refusé %1 — choisissez un moteur local (Ollama / llama.cpp).</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Failed to start network request</source>
        <translation>Impossible de démarrer la requête réseau</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Ollama not running. Start it: ollama serve</source>
        <translation>Ollama n&apos;est pas démarré. Lancez-le&#xa0;: ollama serve</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>llama-server not running on %1. Start it: llama-server -m &lt;model.gguf&gt; --port 8080</source>
        <translation>llama-server n&apos;est pas démarré sur %1. Lancez-le&#xa0;: llama-server -m &lt;model.gguf&gt; --port 8080</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+1467"/>
        <source>No local-AI server reachable at %1</source>
        <translation>Aucun serveur d&apos;IA locale joignable à %1</translation>
    </message>
    <message>
        <location line="-1456"/>
        <source>Backend returned malformed JSON: %1</source>
        <translation>Le moteur a renvoyé du JSON mal formé&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+281"/>
        <source>Failed to start chat request</source>
        <translation>Impossible de démarrer la requête de discussion</translation>
    </message>
    <message>
        <location line="+67"/>
        <source>Failed to start generate request</source>
        <translation>Impossible de démarrer la requête de génération</translation>
    </message>
    <message>
        <location line="+113"/>
        <source>Failed to start OpenAI-compat request</source>
        <translation>Impossible de démarrer la requête compatible OpenAI</translation>
    </message>
    <message>
        <location line="+151"/>
        <source>Failed to start tool-result continuation</source>
        <translation>Impossible de démarrer la suite après résultat d&apos;outil</translation>
    </message>
    <message>
        <location line="+38"/>
        <source>Failed to start OpenAI-compat continuation</source>
        <translation>Impossible de démarrer la suite compatible OpenAI</translation>
    </message>
    <message>
        <location line="+85"/>
        <source>The server sent a single line of more than %1 MB without ending it; the reply was stopped.</source>
        <translation>Le serveur a envoyé une seule ligne de plus de %1 Mo sans la terminer&#x202f;; la réponse a été arrêtée.</translation>
    </message>
    <message>
        <location line="+449"/>
        <source>The server reported an error: %1</source>
        <translation>Le serveur a signalé une erreur&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>The connection to the AI server was lost before its reply ended (%1), after the model asked for a tool. The turn ended; ask again to go on.</source>
        <translation>La connexion au serveur d&apos;IA a été perdue avant la fin de sa réponse (%1), après que le modèle a demandé un outil. Le tour est terminé&#x202f;; reposez votre question pour continuer.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>The AI server ended its reply without sending anything.</source>
        <translation>Le serveur d&apos;IA a terminé sa réponse sans rien envoyer.</translation>
    </message>
    <message>
        <location line="+113"/>
        <source>The server&apos;s reply was not an Ollama stream (HTTP %1).</source>
        <extracomment>%1 = HTTP status code</extracomment>
        <translation>La réponse du serveur n&apos;était pas un flux Ollama (HTTP %1).</translation>
    </message>
    <message>
        <location line="+102"/>
        <source>Connection failed</source>
        <translation>Échec de la connexion</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Ollama not running. Start it with: ollama serve</source>
        <translation>Ollama n&apos;est pas démarré. Lancez-le avec&#xa0;: ollama serve</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>llama-server not running. Start it: llama-server -m &lt;model.gguf&gt; --port 8080</source>
        <translation>llama-server n&apos;est pas démarré. Lancez-le&#xa0;: llama-server -m &lt;model.gguf&gt; --port 8080</translation>
    </message>
</context>
<context>
    <name>OllamaStatus</name>
    <message>
        <location filename="../src/ollamastatus.h" line="+33"/>
        <source>Checking Ollama...</source>
        <translation>Vérification d&apos;Ollama...</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Model:</source>
        <translation>Modèle&#xa0;:</translation>
    </message>
    <message numerus="yes">
        <location line="+36"/>
        <source>Ollama running (%n model(s))</source>
        <translation>
            <numerusform>Ollama démarré (%n modèle)</numerusform>
            <numerusform>Ollama démarré (%n modèles)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Ollama not running</source>
        <translation>Ollama n&apos;est pas démarré</translation>
    </message>
</context>
<context>
    <name>PasswordGen</name>
    <message>
        <location filename="../src/passwordgen_core.cpp" line="+199"/>
        <source>Quantum-safe</source>
        <translation>Résistante au quantique</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Very weak</source>
        <translation>Très faible</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Weak</source>
        <translation>Faible</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Fair</source>
        <translation>Moyenne</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Strong</source>
        <translation>Forte</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Excellent</source>
        <translation>Excellente</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Use at least %1 words.</source>
        <translation>Utilisez au moins %1 mots.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Use at most %1 words.</source>
        <translation>Utilisez au plus %1 mots.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The built-in wordlist is unavailable.</source>
        <translation>La liste de mots intégrée est indisponible.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Length must be at least %1.</source>
        <translation>La longueur doit être d&apos;au moins %1.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Length must be at most %1.</source>
        <translation>La longueur doit être d&apos;au plus %1.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Pick at least one character set.</source>
        <translation>Choisissez au moins un jeu de caractères.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The selected character set has only one character.</source>
        <translation>Le jeu de caractères sélectionné ne contient qu&apos;un seul caractère.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Length must be at least %1 — one character for each of the %1 sets in use (your custom characters count as one).</source>
        <translation>La longueur doit être d&apos;au moins %1 — un caractère pour chacun des %1 jeux utilisés (vos caractères personnalisés comptent pour un).</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Length %1 is too short to reliably include one character from each of the %2 selected sets — raise the length or untick &quot;At least one from each set&quot;.</source>
        <translation>La longueur %1 est trop courte pour inclure de façon fiable un caractère de chacun des %2 jeux sélectionnés — augmentez la longueur ou décochez «&#xa0;Au moins un de chaque jeu&#xa0;».</translation>
    </message>
</context>
<context>
    <name>PasswordGenPanel</name>
    <message>
        <location filename="../src/passwordgen.cpp" line="+190"/>
        <source>Press Generate.</source>
        <translation>Cliquez sur Générer.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>The generated value or values, one per line.

Read-only. Values never wrap: a wrapped password is ambiguous about whether the break is a character, so a long one scrolls sideways instead.</source>
        <translation>La ou les valeurs générées, une par ligne.

Lecture seule. Les valeurs ne sont jamais renvoyées à la ligne&#xa0;: un mot de passe coupé laisserait un doute sur la nature du saut (caractère ou non), un mot de passe long défile donc horizontalement.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Copy</source>
        <translation>Copier</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copy to the clipboard. It is cleared again after 30 seconds unless you copy something else first.</source>
        <translation>Copier dans le presse-papiers. Il est à nouveau effacé au bout de 30 secondes, sauf si vous copiez autre chose avant.</translation>
    </message>
    <message>
        <source>How many bits of entropy these settings produce — the base-2 logarithm of the number of distinct values they can generate.

This is a count, not a score. It does not look at the password on screen and guess how complicated it seems; it measures the size of the space it was drawn from.

Bands: under 40 very weak · 40-59 weak · 60-79 fair · 80-111 strong · 112+ excellent.</source>
        <translation type="vanished">Nombre de bits d&apos;entropie produits par ces paramètres — le logarithme en base 2 du nombre de valeurs distinctes qu&apos;ils peuvent générer.

C&apos;est un décompte, pas une note. Il n&apos;examine pas le mot de passe affiché pour deviner s&apos;il paraît compliqué&#x202f;; il mesure la taille de l&apos;espace dans lequel il a été tiré.

Seuils&#xa0;: moins de 40 très faible · 40-59 faible · 60-79 moyenne · 80-111 forte · 112+ excellente.</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>Generate this many independent passwords at once.</source>
        <translation>Générer ce nombre de mots de passe indépendants en une fois.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>How many:</source>
        <translation>Combien&#xa0;:</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Generate</source>
        <translation>Générer</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Generate a fresh value with the current settings.

Changing any setting also regenerates automatically, so what is on screen always matches the bits figure above.</source>
        <translation>Générer une nouvelle valeur avec les paramètres actuels.

Modifier un paramètre régénère aussi automatiquement la valeur, pour que ce qui est affiché corresponde toujours au nombre de bits ci-dessus.</translation>
    </message>
    <message>
        <source>Insert into editor</source>
        <translation type="vanished">Insérer dans l&apos;éditeur</translation>
    </message>
    <message>
        <source>Insert at the caret of the editor tab you were last in.

Once it is in an editor buffer it is no longer covered by this panel&apos;s guarantees — an unsaved buffer is written to the session file, and its contents reach the AI context.</source>
        <translation type="vanished">Insérer au curseur dans le dernier onglet d&apos;éditeur utilisé.

Une fois dans un tampon d&apos;éditeur, la valeur n&apos;est plus couverte par les garanties de ce panneau — un tampon non enregistré est écrit dans le fichier de session, et son contenu parvient au contexte de l&apos;IA.</translation>
    </message>
    <message>
        <source>Open in new tab</source>
        <translation type="vanished">Ouvrir dans un nouvel onglet</translation>
    </message>
    <message>
        <source>Open the whole batch as a new untitled editor tab.

Once it is in an editor buffer it is no longer covered by this panel&apos;s guarantees — an unsaved buffer is written to the session file, and its contents reach the AI context.</source>
        <translation type="vanished">Ouvrir tout le lot dans un nouvel onglet d&apos;éditeur sans titre.

Une fois dans un tampon d&apos;éditeur, la valeur n&apos;est plus couverte par les garanties de ce panneau — un tampon non enregistré est écrit dans le fichier de session, et son contenu parvient au contexte de l&apos;IA.</translation>
    </message>
    <message>
        <location line="-83"/>
        <source>How many bits of entropy these settings produce — the base-2 logarithm of the number of distinct values they can generate.

This is a count, not a score. It does not look at the password on screen and guess how complicated it seems; it measures the size of the space it was drawn from.

Bands: under 40 very weak · 40-59 weak · 60-79 fair · 80-111 strong · 112-255 excellent · 256+ quantum-safe.</source>
        <translation>Nombre de bits d&apos;entropie produits par ces paramètres — le logarithme en base 2 du nombre de valeurs distinctes qu&apos;ils peuvent générer.

C&apos;est un décompte, pas une note. Il n&apos;examine pas le mot de passe affiché pour deviner s&apos;il paraît compliqué&#x202f;; il mesure la taille de l&apos;espace dans lequel il a été tiré.

Seuils&#xa0;: moins de 40 très faible · 40-59 faible · 60-79 moyenne · 80-111 forte · 112-255 excellente · 256+ résistante au quantique.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>A quantum computer doesn&apos;t make a random password easy to guess. The best known attack (Grover&apos;s search) halves its strength in bits: 256 bits keeps 128, as much as a 128-bit key has today.

It matters most for a password whose hash could be stolen and attacked offline. 256 bits or more is marked Quantum-safe.</source>
        <translation>Un ordinateur quantique ne rend pas un mot de passe aléatoire facile à deviner. La meilleure attaque connue (la recherche de Grover) divise par deux sa robustesse en bits&#xa0;: 256 bits en gardent 128, autant qu&apos;une clé de 128 bits aujourd&apos;hui.

C&apos;est surtout important pour un mot de passe dont le hachage pourrait être volé et attaqué hors ligne. À partir de 256 bits, il est marqué «&#xa0;Résistante au quantique&#xa0;».</translation>
    </message>
    <message>
        <location line="+71"/>
        <location line="+817"/>
        <source>Insert into a new tab</source>
        <translation>Insérer dans un nouvel onglet</translation>
    </message>
    <message>
        <location line="-816"/>
        <source>Opens the value (the whole batch) as a new untitled editor tab. It never goes into a file you have open.

Once it is in an editor buffer it is no longer covered by this panel&apos;s guarantees — an unsaved buffer is written to the session file, and its contents reach the AI context.</source>
        <translation>Ouvre la valeur (tout le lot) dans un nouvel onglet d&apos;éditeur sans titre. Elle ne va jamais dans un fichier que vous avez ouvert.

Une fois dans un tampon d&apos;éditeur, la valeur n&apos;est plus couverte par les garanties de ce panneau — un tampon non enregistré est écrit dans le fichier de session, et son contenu parvient au contexte de l&apos;IA.</translation>
    </message>
    <message>
        <location line="+71"/>
        <source>Password</source>
        <translation>Mot de passe</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Draw single characters from the sets you tick.
Highest entropy per character; hardest to type by hand.

Alt+1</source>
        <translation>Tirer des caractères un par un dans les jeux que vous cochez.
Entropie par caractère la plus élevée&#x202f;; le plus difficile à taper à la main.

Alt+1</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+186"/>
        <location line="+489"/>
        <source>Passphrase</source>
        <translation>Phrase de passe</translation>
    </message>
    <message>
        <location line="-674"/>
        <source>Join whole words from a built-in word list.
Lower entropy per character but far easier to type, read aloud and remember.

Alt+2</source>
        <translation>Assembler des mots entiers d&apos;une liste intégrée.
Entropie par caractère plus faible, mais bien plus facile à taper, à lire à voix haute et à retenir.

Alt+2</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+633"/>
        <source>SSH key</source>
        <translation>Clé SSH</translation>
    </message>
    <message>
        <location line="-632"/>
        <source>Generate an OpenSSH key pair to put in authorized_keys.
Nothing reaches the disk until you choose Save.

Alt+3</source>
        <translation>Générer une paire de clés OpenSSH à placer dans authorized_keys.
Rien n&apos;atteint le disque tant que vous ne choisissez pas Enregistrer.

Alt+3</translation>
    </message>
    <message>
        <location line="+80"/>
        <source>Characters</source>
        <translation>Caractères</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Settings for the random-characters mode: how long the password is, and which characters it may be built from.</source>
        <translation>Paramètres du mode caractères aléatoires&#xa0;: longueur du mot de passe et caractères qui peuvent le composer.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Length</source>
        <translation>Longueur</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>How many characters to generate, from %1 to %2.

Length buys entropy faster than adding character sets does: one extra character is worth about 6.5 bits at the default alphabet.</source>
        <translation>Nombre de caractères à générer, de %1 à %2.

La longueur apporte de l&apos;entropie plus vite que l&apos;ajout de jeux de caractères&#xa0;: un caractère de plus vaut environ 6,5 bits avec l&apos;alphabet par défaut.</translation>
    </message>
    <message>
        <location line="+21"/>
        <location line="+91"/>
        <source>Quantum-safe</source>
        <translation>Résistant au quantique</translation>
    </message>
    <message>
        <location line="-89"/>
        <source>Sets the shortest length that reaches 256 bits with the character sets chosen: 128 bits are left even against a quantum computer.</source>
        <translation>Définit la longueur la plus courte qui atteint 256 bits avec les jeux de caractères choisis&#xa0;: il reste 128 bits même face à un ordinateur quantique.</translation>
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
        <translation>Symboles</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Include the 26 lowercase letters a-z.</source>
        <translation>Inclure les 26 lettres minuscules a-z.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Include the 26 uppercase letters A-Z.</source>
        <translation>Inclure les 26 lettres majuscules A-Z.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Include the 10 digits 0-9.</source>
        <translation>Inclure les 10 chiffres 0-9.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>%1

Quotes, backslash, backtick and pipe are left out so a password survives being pasted into a shell command, a YAML file or a connection string.</source>
        <translation>%1

Les guillemets, la barre oblique inverse, l&apos;accent grave et la barre verticale sont exclus pour qu&apos;un mot de passe survive à un collage dans une commande shell, un fichier YAML ou une chaîne de connexion.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Also:</source>
        <translation>Et aussi&#xa0;:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Extra characters to draw from, beyond the sets above.</source>
        <translation>Caractères supplémentaires à utiliser, en plus des jeux ci-dessus.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>extra characters</source>
        <translation>caractères supplémentaires</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Any additional characters to draw from. Whitespace, control and invisible formatting characters are ignored, as is anything outside the Basic Multilingual Plane.</source>
        <translation>Tout caractère supplémentaire à utiliser. Les espaces, les caractères de contrôle et les caractères de mise en forme invisibles sont ignorés, de même que tout ce qui est hors du plan multilingue de base.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Exclude look-alikes (0 O 1 l I)</source>
        <translation>Exclure les caractères ambigus (0 O 1 l I)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Leave out the five glyphs that get misread off a screen or a printout: zero, capital O, one, lowercase L and capital i.

Costs a little entropy — the alphabet shrinks — but worth it for anything you will read aloud or type from paper.</source>
        <translation>Exclure les cinq glyphes que l&apos;on confond à l&apos;écran ou sur papier&#xa0;: zéro, O majuscule, un, L minuscule et i majuscule.

Coûte un peu d&apos;entropie — l&apos;alphabet se réduit — mais en vaut la peine pour tout ce que vous lirez à voix haute ou taperez depuis une feuille.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>At least one from each set</source>
        <translation>Au moins un de chaque jeu</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Guarantees every selected set appears. This narrows the set of possible passwords, so the entropy shown above drops slightly when it is on — that is correct, not a display bug.</source>
        <translation>Garantit la présence de chaque jeu sélectionné. Cela restreint l&apos;ensemble des mots de passe possibles, l&apos;entropie affichée ci-dessus baisse donc légèrement quand l&apos;option est activée — c&apos;est correct, ce n&apos;est pas un bogue d&apos;affichage.</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Settings for the passphrase mode: how many words to join, and how to join them.</source>
        <translation>Paramètres du mode phrase de passe&#xa0;: nombre de mots à assembler et façon de les assembler.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Words</source>
        <translation>Mots</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>How many words to join, from %1 to %2.

Each word is worth exactly %3 bits, so the total is simply words × %3.</source>
        <translation>Nombre de mots à assembler, de %1 à %2.

Chaque mot vaut exactement %3 bits&#x202f;; le total est donc simplement mots × %3.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Sets the fewest words that reach 256 bits: 128 bits are left even against a quantum computer.</source>
        <translation>Définit le plus petit nombre de mots qui atteint 256 bits&#xa0;: il reste 128 bits même face à un ordinateur quantique.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Separator</source>
        <translation>Séparateur</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>What to put between the words.

The separator adds no entropy — it is fixed, not chosen at random — but it makes the phrase far easier to read and to type correctly.</source>
        <translation>Ce qui est placé entre les mots.

Le séparateur n&apos;ajoute pas d&apos;entropie — il est fixe, pas tiré au hasard — mais il rend la phrase bien plus facile à lire et à taper correctement.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>hyphen  -</source>
        <translation>trait d&apos;union  -</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>period  .</source>
        <translation>point  .</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>underscore  _</source>
        <translation>tiret bas  _</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>space</source>
        <translation>espace</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>none</source>
        <translation>aucun</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Capitalise each word</source>
        <translation>Majuscule à chaque mot</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Upper-case the first letter of every word.

Adds no entropy — the change is applied to every word, so it is not a random choice — but some sites demand a capital letter.</source>
        <translation>Mettre en majuscule la première lettre de chaque mot.

N&apos;ajoute pas d&apos;entropie — la modification s&apos;applique à tous les mots, ce n&apos;est donc pas un choix aléatoire — mais certains sites exigent une majuscule.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Append two digits</source>
        <translation>Ajouter deux chiffres</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Add a random two-digit group on the end.

Worth log2(100) ≈ 6.6 bits, and satisfies the sites that insist on a digit.</source>
        <translation>Ajouter un groupe aléatoire de deux chiffres à la fin.

Vaut log2(100) ≈ 6,6 bits et satisfait les sites qui exigent un chiffre.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>%1 words in the built-in list — %2 bits per word. The list ships with Notepatra; no dictionary file is read at runtime.</source>
        <translation>%1 mots dans la liste intégrée — %2 bits par mot. La liste est fournie avec Notepatra&#x202f;; aucun fichier de dictionnaire n&apos;est lu à l&apos;exécution.</translation>
    </message>
    <message>
        <location line="+35"/>
        <source>Even %1 words can&apos;t reach 256 bits with these settings.</source>
        <translation>Même %1 mots ne suffisent pas à atteindre 256 bits avec ces paramètres.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>These character sets can&apos;t reach 256 bits within %1 characters. Add another set.</source>
        <translation>Ces jeux de caractères ne peuvent pas atteindre 256 bits en %1 caractères au plus. Ajoutez un autre jeu.</translation>
    </message>
    <message>
        <location line="+50"/>
        <source>%1 bits · %2</source>
        <translation>%1&#xa0;bits · %2</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>%1 bits against a quantum computer</source>
        <translation>%1 bits face à un ordinateur quantique</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Drawing from %1 characters. This panel writes nothing to disk; a copied password is taken back off the clipboard after %2 seconds, though a clipboard-history tool may still keep its own copy.</source>
        <translation>Tirage parmi %1 caractères. Ce panneau n&apos;écrit rien sur le disque&#x202f;; un mot de passe copié est retiré du presse-papiers au bout de %2 secondes, mais un outil d&apos;historique du presse-papiers peut en garder sa propre copie.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>This panel writes nothing to disk; a copied passphrase is taken back off the clipboard after %1 seconds, though a clipboard-history tool may still keep its own copy.</source>
        <translation>Ce panneau n&apos;écrit rien sur le disque&#x202f;; une phrase de passe copiée est retirée du presse-papiers au bout de %1 secondes, mais un outil d&apos;historique du presse-papiers peut en garder sa propre copie.</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>Could not generate with these settings.</source>
        <translation>Impossible de générer avec ces paramètres.</translation>
    </message>
    <message>
        <location line="+176"/>
        <source>Copied — clipboard clears in %1 seconds.</source>
        <translation>Copié — le presse-papiers sera effacé dans %1 secondes.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Ed25519 — recommended</source>
        <translation>Ed25519 — recommandé</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>256-bit key, ~128-bit security</source>
        <translation>Clé de 256 bits, sécurité ~128 bits</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The default for new keys. Small (one short line in authorized_keys), fast to sign with, and constant-time by construction. Supported by OpenSSH 6.5 and newer, which is everything shipped since 2014.</source>
        <translation>Le choix par défaut pour les nouvelles clés. Petite (une ligne courte dans authorized_keys), rapide pour signer et à temps constant par construction. Prise en charge par OpenSSH 6.5 et versions ultérieures, c&apos;est-à-dire tout ce qui est distribué depuis 2014.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>ECDSA P-256</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>ECDSA P-256</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+11"/>
        <source>~128-bit security</source>
        <translation>sécurité ~128 bits</translation>
    </message>
    <message>
        <location line="-10"/>
        <source>Pick this only when a policy names a NIST curve — a FIPS-constrained environment, or a smartcard that offers nothing else. Ed25519 is the better key everywhere else.</source>
        <translation>Ne choisissez ceci que si une politique impose une courbe NIST — un environnement soumis à FIPS, ou une carte à puce qui ne propose rien d&apos;autre. Ed25519 est la meilleure clé partout ailleurs.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>ECDSA P-384</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>ECDSA P-384</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>~192-bit security</source>
        <translation>sécurité ~192 bits</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The larger NIST curve, for the same FIPS-constrained case as P-256 when a policy asks for more than 128-bit strength.</source>
        <translation>La plus grande courbe NIST, pour le même cas soumis à FIPS que P-256 lorsqu&apos;une politique exige plus de 128 bits de robustesse.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>RSA 3072</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>RSA 3072</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Use RSA only for an old server or a hardware token that cannot do Ed25519. 3072 bits is the size that matches Ed25519&apos;s strength. Generating it takes a moment.</source>
        <translation>N&apos;utilisez RSA que pour un ancien serveur ou un jeton matériel qui ne gère pas Ed25519. 3072 bits est la taille qui correspond à la robustesse d&apos;Ed25519. La génération prend un instant.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>RSA 4096</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>RSA 4096</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>~140-bit security</source>
        <translation>sécurité ~140 bits</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Larger RSA, for the same old-server case. The extra bits buy little over 3072 and cost noticeably more time to generate and to verify on every connection.</source>
        <translation>RSA plus grand, pour le même cas d&apos;ancien serveur. Les bits supplémentaires apportent peu par rapport à 3072 et coûtent nettement plus de temps à la génération et à la vérification à chaque connexion.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>RSA 2048 — legacy</source>
        <translation>RSA 2048 — ancien</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>~112-bit security</source>
        <translation>sécurité ~112 bits</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The smallest RSA size still worth issuing, and only for hardware that refuses anything bigger. At about 112-bit strength it is weaker than the 128 bits of the other choices; do not pick it for a key you will keep.</source>
        <translation>La plus petite taille RSA qu&apos;il vaille encore la peine d&apos;émettre, et seulement pour du matériel qui refuse toute taille supérieure. Avec environ 112 bits de robustesse, elle est plus faible que les 128 bits des autres choix&#x202f;; ne la choisissez pas pour une clé que vous garderez.</translation>
    </message>
    <message>
        <location line="+140"/>
        <source>Opens the PUBLIC key as a new untitled editor tab, never into a file you have open. The private key is never handed to an editor buffer.</source>
        <translation>Ouvre la clé PUBLIQUE dans un nouvel onglet d&apos;éditeur sans titre, jamais dans un fichier que vous avez ouvert. La clé privée n&apos;est jamais transmise à un tampon d&apos;éditeur.</translation>
    </message>
    <message>
        <source>The smallest RSA size still worth issuing, and only for hardware that refuses anything bigger. Below 112-bit strength; do not pick it for a key you will keep.</source>
        <translation type="vanished">La plus petite taille RSA qui vaille encore la peine, et seulement pour du matériel qui refuse plus grand. En dessous de 112 bits de robustesse&#x202f;; ne la choisissez pas pour une clé que vous garderez.</translation>
    </message>
    <message>
        <location line="-104"/>
        <source>Settings for a new OpenSSH key pair: which algorithm, what comment to label it with, and whether the private key is encrypted with a passphrase.</source>
        <translation>Paramètres d&apos;une nouvelle paire de clés OpenSSH&#xa0;: algorithme, commentaire servant d&apos;étiquette, et chiffrement ou non de la clé privée par une phrase de passe.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Which signature algorithm the key uses. Hover an entry in the list for when to pick it.

Ed25519 unless something forces your hand.</source>
        <translation>Algorithme de signature utilisé par la clé. Survolez une entrée de la liste pour savoir quand la choisir.

Ed25519, sauf contrainte particulière.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Key type</source>
        <translation>Type de clé</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>optional — e.g. work-laptop</source>
        <translation>facultatif — ex. portable-travail</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>A label stored in the public key, and in every authorized_keys file you paste it into.

ssh-keygen defaults this to user@host. This panel deliberately does not, so your username and machine name are not copied onto every server you use.</source>
        <translation>Une étiquette stockée dans la clé publique et dans chaque fichier authorized_keys où vous la collez.

ssh-keygen la définit par défaut à user@host. Ce panneau ne le fait délibérément pas, pour que votre nom d&apos;utilisateur et le nom de votre machine ne soient pas recopiés sur chaque serveur que vous utilisez.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Comment</source>
        <translation>Commentaire</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Encrypts the private key on disk (aes256-ctr with bcrypt-pbkdf, the same as ssh-keygen).

Without one, anyone who can read the file can log in as you.</source>
        <translation>Chiffre la clé privée sur le disque (aes256-ctr avec bcrypt-pbkdf, comme ssh-keygen).

Sans phrase de passe, quiconque peut lire le fichier peut se connecter à votre place.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Type the passphrase again. A key you cannot unlock is a key you have lost, so Generate stays off until these two match.</source>
        <translation>Saisissez à nouveau la phrase de passe. Une clé que vous ne pouvez pas déverrouiller est une clé perdue&#xa0;: Générer reste donc désactivé tant que les deux ne correspondent pas.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Confirm</source>
        <translation>Confirmer</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Show</source>
        <translation>Afficher</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reveal both passphrase fields so you can check what you typed.</source>
        <translation>Afficher les deux champs de phrase de passe pour vérifier ce que vous avez tapé.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Leave empty for an unencrypted key — fine for automation, not for a laptop.</source>
        <translation>Laissez vide pour une clé non chiffrée — convient à l&apos;automatisation, pas à un portable.</translation>
    </message>
    <message>
        <location line="+8"/>
        <location line="+201"/>
        <source>Generate key</source>
        <translation>Générer la clé</translation>
    </message>
    <message>
        <location line="-198"/>
        <source>Generate a fresh key pair with the settings above.

Unlike the password pages this never runs on its own: changing a setting clears the result instead, so a key you are still using cannot be replaced under you.</source>
        <translation>Générer une nouvelle paire de clés avec les paramètres ci-dessus.

Contrairement aux pages de mots de passe, cette génération n&apos;est jamais automatique&#xa0;: modifier un paramètre efface le résultat, pour qu&apos;une clé que vous utilisez encore ne puisse pas être remplacée à votre insu.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Public key</source>
        <translation>Clé publique</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The authorized_keys line. This half is meant to be handed out — paste it into a server, a Git host or a colleague&apos;s message.</source>
        <translation>La ligne authorized_keys. Cette moitié est faite pour être distribuée — collez-la sur un serveur, un hébergeur Git ou dans un message à un collègue.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Copy public key</source>
        <translation>Copier la clé publique</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copy the authorized_keys line. This one is not taken back off the clipboard — a public key is meant to be pasted.</source>
        <translation>Copier la ligne authorized_keys. Celle-ci n&apos;est pas retirée du presse-papiers — une clé publique est faite pour être collée.</translation>
    </message>
    <message>
        <source>Insert the PUBLIC key at the caret of the editor tab you were last in. The private key is never handed to an editor buffer.</source>
        <translation type="vanished">Insérer la clé PUBLIQUE au curseur dans le dernier onglet d&apos;éditeur utilisé. La clé privée n&apos;est jamais transmise à un tampon d&apos;éditeur.</translation>
    </message>
    <message>
        <source>Open the PUBLIC key as a new untitled editor tab. The private key is never handed to an editor buffer.</source>
        <translation type="vanished">Ouvrir la clé PUBLIQUE dans un nouvel onglet d&apos;éditeur sans titre. La clé privée n&apos;est jamais transmise à un tampon d&apos;éditeur.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Fingerprint</source>
        <translation>Empreinte</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The SHA256 fingerprint, in the same form ssh-keygen -l prints. Compare it against what the server shows to be sure you installed the key you meant to.</source>
        <translation>L&apos;empreinte SHA256, sous la même forme que celle affichée par ssh-keygen -l. Comparez-la à celle affichée par le serveur pour vous assurer d&apos;avoir installé la bonne clé.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Save private key…</source>
        <translation>Enregistrer la clé privée…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Write the private key and its .pub companion to disk. Nothing has reached the disk before this.

An existing file is never overwritten — pick another name instead.</source>
        <translation>Écrire la clé privée et son fichier .pub associé sur le disque. Rien n&apos;a atteint le disque avant cela.

Un fichier existant n&apos;est jamais écrasé — choisissez plutôt un autre nom.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Show private key</source>
        <translation>Afficher la clé privée</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reveal the private key text. It stays hidden by default so it cannot end up in a screenshot or a screen share by accident.</source>
        <translation>Afficher le texte de la clé privée. Il est masqué par défaut pour ne pas se retrouver par accident dans une capture d&apos;écran ou un partage d&apos;écran.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Anyone who can read this can log in as you.</source>
        <translation>Quiconque peut lire ceci peut se connecter à votre place.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>The private key, in OpenSSH format. Treat it the way you would treat a password.</source>
        <translation>La clé privée, au format OpenSSH. Traitez-la comme un mot de passe.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy private key</source>
        <translation>Copier la clé privée</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy the private key. It is taken back off the clipboard after %1 seconds unless you copy something else first.</source>
        <translation>Copier la clé privée. Elle est retirée du presse-papiers au bout de %1 secondes, sauf si vous copiez autre chose avant.</translation>
    </message>
    <message>
        <location line="+51"/>
        <source>Public key copied.</source>
        <translation>Clé publique copiée.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Private key copied — clipboard clears in %1 seconds.</source>
        <translation>Clé privée copiée — le presse-papiers sera effacé dans %1 secondes.</translation>
    </message>
    <message>
        <location line="+31"/>
        <location line="+36"/>
        <source>Generating…</source>
        <translation>Génération…</translation>
    </message>
    <message>
        <location line="-24"/>
        <source>Generated in Rust from the OS random source (getrandom). Nothing is written to disk until you choose Save. An unencrypted private key is only as secret as the file it lives in.

%1: %2.</source>
        <translation>Générée en Rust à partir de la source aléatoire du système (getrandom). Rien n&apos;est écrit sur le disque tant que vous ne choisissez pas Enregistrer. Une clé privée non chiffrée n&apos;est pas plus secrète que le fichier qui la contient.

%1&#xa0;: %2.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>The passphrase and its confirmation do not match — Generate stays off until they do.</source>
        <translation>La phrase de passe et sa confirmation ne correspondent pas — Générer reste désactivé tant que ce n&apos;est pas le cas.</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Key generation failed.</source>
        <translation>Échec de la génération de la clé.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Key ready. Nothing has been written to disk.</source>
        <translation>Clé prête. Rien n&apos;a été écrit sur le disque.</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+81"/>
        <source>Generate a key first.</source>
        <translation>Générez d&apos;abord une clé.</translation>
    </message>
    <message>
        <location line="-75"/>
        <source>%1 already exists. Pick another name — a key file is never overwritten.</source>
        <translation>%1 existe déjà. Choisissez un autre nom — un fichier de clé n&apos;est jamais écrasé.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Could not create %1: %2</source>
        <translation>Impossible de créer %1&#xa0;: %2</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Could not restrict the permissions on %1, so nothing was written.</source>
        <translation>Impossible de restreindre les droits de %1, rien n&apos;a donc été écrit.</translation>
    </message>
    <message>
        <location line="+7"/>
        <location line="+8"/>
        <source>Could not write %1: %2</source>
        <translation>Impossible d&apos;écrire %1&#xa0;: %2</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Wrote %1 but could not create %2: %3</source>
        <translation>%1 écrit, mais impossible de créer %2&#xa0;: %3</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Wrote %1 but could not write %2: %3</source>
        <translation>%1 écrit, mais impossible d&apos;écrire %2&#xa0;: %3</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Saved %1 and %2.</source>
        <translation>%1 et %2 enregistrés.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Check the file&apos;s permissions — OpenSSH refuses a private key other users can read.</source>
        <translation>Vérifiez les droits du fichier — OpenSSH refuse une clé privée lisible par d&apos;autres utilisateurs.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Save private key</source>
        <translation>Enregistrer la clé privée</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>All Files (*)</source>
        <translation>Tous les fichiers (*)</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Clipboard cleared.</source>
        <translation>Presse-papiers effacé.</translation>
    </message>
</context>
<context>
    <name>PreferencesDialog</name>
    <message>
        <location filename="../src/preferences.cpp" line="+79"/>
        <source>Preferences</source>
        <translation>Préférences</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Language</source>
        <translation>Langue</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Interface language:</source>
        <translation>Langue de l&apos;interface&#xa0;:</translation>
    </message>
    <message>
        <location line="+36"/>
        <source>Numbers:</source>
        <extracomment>Preferences &gt; General &gt; Language: which digits numbers are shown with.</extracomment>
        <translation>Chiffres&#xa0;:</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Devanagari (१२३)</source>
        <extracomment>Numbers option: Devanagari digits; keep the sample digits as they are.</extracomment>
        <translation>Dévanagari (१२३)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>English (123)</source>
        <extracomment>Numbers option: the digits 0-9; keep the sample digits as they are.</extracomment>
        <translation>Occidentaux (123)</translation>
    </message>
    <message>
        <source>Takes effect the next time Notepatra starts.</source>
        <translation type="vanished">Prend effet au prochain démarrage de Notepatra.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Typing language:</source>
        <translation>Langue de saisie&#xa0;:</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>%1 turns phonetic typing on and off.</source>
        <extracomment>Preferences &gt; General &gt; Language: %1 = the key that turns phonetic typing on and off.</extracomment>
        <translation>%1 active ou désactive la saisie phonétique.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Turn on typing automatically in text</source>
        <extracomment>Preferences &gt; General &gt; Language: phonetic typing turns itself on where you write text.</extracomment>
        <translation>Activer automatiquement la saisie phonétique dans le texte</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>On in plain text and Markdown, the Find boxes, the AI prompt and Noter; off in code files and in number, path and password fields. %1 still turns it on or off where you are.</source>
        <extracomment>Tooltip of &quot;Turn on typing automatically in text&quot;; %1 = the key that turns typing on and off.</extracomment>
        <translation>Activée dans le texte brut et le Markdown, les champs de recherche, l’invite de l’IA et Noter&#xa0;; désactivée dans les fichiers de code et les champs de nombre, de chemin et de mot de passe. %1 l’active ou la désactive toujours là où vous êtes.</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Toolbar</source>
        <translation>Barre d&apos;outils</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Hide toolbar</source>
        <translation>Masquer la barre d&apos;outils</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Tab Bar</source>
        <translation>Barre d&apos;onglets</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Double-click to close tab</source>
        <translation>Double-cliquer pour fermer l&apos;onglet</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show close button on each tab</source>
        <translation>Afficher un bouton de fermeture sur chaque onglet</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Startup</source>
        <translation>Démarrage</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show Welcome tab on startup (when no session files to restore)</source>
        <translation>Afficher l&apos;onglet Bienvenue au démarrage (quand il n&apos;y a aucun fichier de session à restaurer)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Accessibility</source>
        <translation>Accessibilité</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Screen-reader support:</source>
        <translation>Prise en charge des lecteurs d’écran&#xa0;:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Automatic</source>
        <translation>Automatique</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Always on</source>
        <translation>Toujours active</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Automatic gives a screen reader the full text of each editor while the system reports one running, and keeps very large files fast otherwise. Choose Always on if your assistive technology is not detected; typing in very large files is then slower.</source>
        <translation>Automatique donne à un lecteur d’écran le texte complet de chaque éditeur tant que le système en signale un en cours d’exécution, et garde sinon les très gros fichiers rapides. Choisissez Toujours active si votre technologie d’assistance n’est pas détectée&#xa0;; la saisie dans les très gros fichiers est alors plus lente.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>General</source>
        <translation>Général</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Font</source>
        <translation>Police</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Family:</source>
        <translation>Famille&#xa0;:</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Show all fonts</source>
        <translation>Afficher toutes les polices</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Size:</source>
        <translation>Taille&#xa0;:</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Anti-aliased (smooth) font rendering</source>
        <translation>Rendu des polices avec anticrénelage (lissé)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Caret</source>
        <translation>Curseur</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Width:</source>
        <translation>Largeur&#xa0;:</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Highlight current line</source>
        <translation>Mettre en évidence la ligne actuelle</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Word wrap</source>
        <translation>Retour automatique à la ligne</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Auto-indent</source>
        <translation>Retrait automatique</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Right-margin guide</source>
        <translation>Repère de marge droite</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show vertical line at column</source>
        <translation>Afficher une ligne verticale à la colonne</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Large files</source>
        <translation>Gros fichiers</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Memory limit for opening a file:</source>
        <translation>Limite de mémoire pour ouvrir un fichier&#xa0;:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source> GB</source>
        <extracomment>unit after the memory-limit number (gigabytes); keep the leading space</extracomment>
        <translation> Go</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Default is 2 GB. Notepatra can still open files larger than this — it just asks you to confirm first, because the load needs that much free RAM. Raise the limit if your machine has the memory to spare.</source>
        <translation>La valeur par défaut est 2 Go. Notepatra peut tout de même ouvrir des fichiers plus gros — il vous demande simplement de confirmer avant, car le chargement nécessite autant de RAM libre. Augmentez la limite si votre machine dispose de mémoire en réserve.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Editing</source>
        <translation>Édition</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Fold margin style</source>
        <translation>Style de la marge de repli</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Boxed tree (default)</source>
        <extracomment>one of the fold-margin marker styles listed in this combo box</extracomment>
        <translation>Arbre encadré (par défaut)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Circle tree</source>
        <translation>Arbre à cercles</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Plain</source>
        <translation>Simple</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Boxed</source>
        <translation>Encadré</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Circle</source>
        <translation>Cercle</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>None (no folding)</source>
        <translation>Aucun (pas de repli)</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Display line numbers</source>
        <translation>Afficher les numéros de ligne</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Display bookmark margin</source>
        <translation>Afficher la marge des signets</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Display indent guides</source>
        <translation>Afficher les repères de retrait</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Display document rulers (horizontal + vertical)</source>
        <translation>Afficher les règles du document (horizontale + verticale)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Show crosshair overlay (caret guide)</source>
        <translation>Afficher le réticule (repère du curseur)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Margins</source>
        <translation>Marges</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Tab settings</source>
        <translation>Paramètres de tabulation</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Tab size (columns):</source>
        <translation>Taille de tabulation (colonnes)&#xa0;:</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Replace tabs with spaces</source>
        <translation>Remplacer les tabulations par des espaces</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Use tab character</source>
        <translation>Utiliser le caractère de tabulation</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Tab Settings</source>
        <translation>Paramètres de tabulation</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Enable auto-completion</source>
        <translation>Activer la saisie semi-automatique</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Trigger after N characters:</source>
        <extracomment>N stands for the number chosen in the spin box next to this label</extracomment>
        <translation>Déclencher après N caractères&#xa0;:</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Auto-Completion</source>
        <translation>Saisie semi-automatique</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Default line ending for new documents</source>
        <translation>Fin de ligne par défaut des nouveaux documents</translation>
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
        <translation>Macintosh (CR — Mac OS classique)</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>New Document</source>
        <translation>Nouveau document</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>AI Backend</source>
        <translation>Moteur d&apos;IA</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Ollama — ollama serve (default, auto-detect)</source>
        <translation>Ollama — ollama serve (par défaut, détection automatique)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>llama.cpp — llama-server --port 8080 (loads GGUF directly)</source>
        <translation>llama.cpp — llama-server --port 8080 (charge directement les GGUF)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Custom OpenAI-compatible endpoint — set Base URL + key below</source>
        <translation>Point de terminaison personnalisé compatible OpenAI — définissez l&apos;URL de base + la clé ci-dessous</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Base URL:</source>
        <translation>URL de base&#xa0;:</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Leave empty to use the default for the chosen backend</source>
        <translation>Laissez vide pour utiliser la valeur par défaut du moteur choisi</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>API Key:</source>
        <translation>Clé d&apos;API&#xa0;:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Optional — only needed for OpenAI / OpenRouter / authed endpoints</source>
        <translation>Facultatif — nécessaire seulement pour OpenAI / OpenRouter / les points de terminaison authentifiés</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Looking for OpenRouter, OpenAI, Azure, or Ollama Cloud? Add those in the AI panel — open it and use its Settings (gear) button to enter the API key. Cloud backends are configured there so your keys stay in one place.</source>
        <translation>Vous cherchez OpenRouter, OpenAI, Azure ou Ollama Cloud&#x202f;? Ajoutez-les dans le panneau IA — ouvrez-le et utilisez son bouton Paramètres (engrenage) pour saisir la clé d&apos;API. Les moteurs cloud y sont configurés pour que vos clés restent au même endroit.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>AI</source>
        <translation>IA</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Invalid Base URL</source>
        <translation>URL de base non valide</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The Base URL does not look like a valid http(s) URL.

Example: https://api.openai.com/v1
Or leave empty to use the default for the chosen backend.</source>
        <translation>L&apos;URL de base ne ressemble pas à une URL http(s) valide.

Exemple&#xa0;: https://api.openai.com/v1
Ou laissez vide pour utiliser la valeur par défaut du moteur choisi.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Insecure Base URL</source>
        <translation>URL de base non sécurisée</translation>
    </message>
    <message>
        <location line="-73"/>
        <source>The Base URL uses http:// to a public host. Your API key would be sent in plaintext and visible to anyone on the network path.

Use https:// or leave the Base URL empty.</source>
        <translation>L&apos;URL de base utilise http:// vers un hôte public. Votre clé d&apos;API serait envoyée en clair et visible par quiconque sur le chemin réseau.

Utilisez https:// ou laissez l&apos;URL de base vide.</translation>
    </message>
    <message>
        <location line="-446"/>
        <source>This Base URL uses plain http://: your API key and chat prompts would travel unencrypted, readable by anyone on the network between you and this host.</source>
        <extracomment>Before &quot;You are about to send your API key...&quot;, for a Base URL starting with http://.</extracomment>
        <translation>Cette URL de base utilise http:// sans chiffrement&#xa0;: votre clé d&apos;API et vos invites de discussion circuleraient en clair, lisibles par quiconque sur le réseau entre vous et cet hôte.</translation>
    </message>
    <message>
        <location line="+523"/>
        <source>Non-vendor Base URL</source>
        <translation>URL de base hors fournisseur</translation>
    </message>
    <message>
        <location line="-530"/>
        <source>You are about to send your API key and chat prompts to a non-vendor host:

    %1

Only continue if you explicitly trust this host. A malicious &quot;faster mirror&quot; URL is a known way to harvest API keys.

Continue?</source>
        <translation>Vous êtes sur le point d&apos;envoyer votre clé d&apos;API et vos invites de discussion à un hôte qui n&apos;est pas celui d&apos;un fournisseur&#xa0;:

    %1

Ne continuez que si vous faites explicitement confiance à cet hôte. Une URL malveillante de «&#xa0;miroir plus rapide&#xa0;» est une méthode connue pour récolter des clés d&apos;API.

Continuer&#x202f;?</translation>
    </message>
</context>
<context>
    <name>PreviewPane</name>
    <message>
        <location filename="../src/preview_pane.cpp" line="+81"/>
        <source>Preview shows Markdown, HTML, Jupyter notebooks (.ipynb) and SQL notebooks (cells separated by -- %%).</source>
        <translation>L&apos;aperçu affiche le Markdown, le HTML, les notebooks Jupyter (.ipynb) et les carnets SQL (cellules séparées par -- %%).</translation>
    </message>
    <message>
        <location line="+57"/>
        <location line="+239"/>
        <source>Preview</source>
        <translation>Aperçu</translation>
    </message>
    <message>
        <location line="-232"/>
        <source>Open in browser</source>
        <translation>Ouvrir dans le navigateur</translation>
    </message>
    <message>
        <location line="+92"/>
        <source>Save the file to open it in a browser</source>
        <translation>Enregistrez le fichier pour l&apos;ouvrir dans un navigateur</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Open the saved file in your default browser. It shows the last saved version; unsaved edits are not included.</source>
        <translation>Ouvrir le fichier enregistré dans votre navigateur par défaut. C&apos;est la dernière version enregistrée qui s&apos;affiche&#x202f;; les modifications non enregistrées ne sont pas incluses.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open the saved file in your default browser</source>
        <translation>Ouvrir le fichier enregistré dans votre navigateur par défaut</translation>
    </message>
    <message>
        <location line="+127"/>
        <source>untitled</source>
        <translation>sans titre</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Markdown preview — %1</source>
        <translation>Aperçu Markdown — %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>HTML preview — %1</source>
        <translation>Aperçu HTML — %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Notebook — %1</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Notebook — %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>SQL notebook — %1</source>
        <translation>Carnet SQL — %1</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>This file is too large to preview.</source>
        <translation>Ce fichier est trop volumineux pour l&apos;aperçu.</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Scripts are off and nothing is loaded from the network. Use Open in browser to run the page.</source>
        <translation>Les scripts sont désactivés et rien n&apos;est chargé depuis le réseau. Utilisez Ouvrir dans le navigateur pour exécuter la page.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>This file is too large for the full preview, so basic rendering is shown. Use Open in browser for the real page.</source>
        <translation>Ce fichier est trop volumineux pour l&apos;aperçu complet, un rendu de base est donc affiché. Utilisez Ouvrir dans le navigateur pour voir la vraie page.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Basic rendering: modern CSS and scripts are not shown. Use Open in browser for the real page.</source>
        <translation>Rendu de base&#xa0;: le CSS moderne et les scripts ne sont pas pris en compte. Utilisez Ouvrir dans le navigateur pour voir la vraie page.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Cannot render this notebook: %1</source>
        <translation>Impossible d&apos;afficher ce notebook&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>HTML preview (basic) — %1</source>
        <translation>Aperçu HTML (de base) — %1</translation>
    </message>
</context>
<context>
    <name>ProjectSearch</name>
    <message>
        <source>🔍 Project Search</source>
        <translation type="vanished">🔍 Recherche dans le projet</translation>
    </message>
    <message>
        <location filename="../src/projectsearch.cpp" line="+810"/>
        <source>Error: %1</source>
        <translation>Erreur&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>Project Search</source>
        <translation>Recherche dans le projet</translation>
    </message>
    <message>
        <location line="+31"/>
        <source>Close Project Search</source>
        <translation>Fermer la recherche dans le projet</translation>
    </message>
    <message>
        <location line="+16"/>
        <location line="+16"/>
        <source>Stream search across file names + contents. Double-click a match to jump to that line.</source>
        <translation>Recherche progressive dans les noms + le contenu des fichiers. Double-cliquez sur une correspondance pour aller à cette ligne.</translation>
    </message>
    <message>
        <location line="-5"/>
        <source>Stream search across file names + contents. Double-click a match to jump to that line.  ·  Each row shows match=N% — 100% means your full phrase is on that line; lower % means some of your words are missing.</source>
        <translation>Recherche progressive dans les noms + le contenu des fichiers. Double-cliquez sur une correspondance pour aller à cette ligne.  ·  Chaque ligne affiche pertinence=N&#xa0;% — 100&#xa0;% signifie que toute votre expression figure sur cette ligne&#x202f;; un pourcentage plus bas signifie qu&apos;il manque certains de vos mots.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Search any text — words, phrases like &quot;import os&quot;, or regex patterns…</source>
        <translation>Recherchez n&apos;importe quel texte — mots, expressions comme «&#xa0;import os&#xa0;», ou motifs regex…</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Folder:</source>
        <translation>Dossier&#xa0;:</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Browse…</source>
        <translation>Parcourir…</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Search in folder</source>
        <translation>Rechercher dans le dossier</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Files:</source>
        <translation>Fichiers&#xa0;:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>*.py, *.js, *.cpp  (empty = all files)</source>
        <translation>*.py, *.js, *.cpp  (vide = tous les fichiers)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Match case</source>
        <translation>Respecter la casse</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Tick to make the search case-sensitive (Apple ≠ apple).
Default OFF — most casual searches don&apos;t care about case.</source>
        <translation>Cochez pour rendre la recherche sensible à la casse (Apple ≠ apple).
Désactivé par défaut — la plupart des recherches courantes ignorent la casse.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Whole word</source>
        <translation>Mot entier</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Match the query only when it appears as a whole word — surrounded
by non-word characters (or start/end of line).

Example: &apos;log&apos; will match &apos;log(x)&apos; but NOT &apos;logger&apos; or &apos;catalog&apos;.</source>
        <translation>Ne trouver la requête que lorsqu&apos;elle apparaît comme mot entier — entourée
de caractères hors mot (ou en début/fin de ligne).

Exemple&#xa0;: &apos;log&apos; trouvera &apos;log(x)&apos; mais PAS &apos;logger&apos; ni &apos;catalog&apos;.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Regex</source>
        <translation>Expression régulière</translation>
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
        <translation>Interpréter la requête comme une expression régulière (style PCRE).

Exemples&#xa0;:
   \bclass\s+\w+   — mot-clé class suivi d&apos;un identifiant
   TODO|FIXME|XXX    — l&apos;un des trois marqueurs
   ^\s*import\s     — instruction import en début de ligne

Quand Expression régulière est cochée, Mot entier et Tous les mots sont ignorés —
le motif regex est utilisé tel quel.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Match all words</source>
        <translation>Tous les mots</translation>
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
        <translation>Désactivé par défaut — votre requête est recherchée comme une expression exacte.

Cochez cette option pour découper la requête aux espaces et trouver les fichiers qui
contiennent CHAQUE mot, dans n&apos;importe quel ordre, sur n&apos;importe quelle ligne.

Exemple&#xa0;: avec cette option, &apos;Create abcd&apos; trouve &apos;CREATE OR ALTER
PROCEDURE sp_abcd&apos;.

Les fichiers contenant l&apos;expression exacte saisie apparaissent EN HAUT
des résultats&#x202f;; ceux où les mots sont dispersés apparaissent
plus bas.

Ignoré quand Expression régulière est cochée.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Also match file names</source>
        <translation>Chercher aussi dans les noms de fichiers</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>A file appears in the results if EITHER its name OR its contents
match the query. Tick this when you&apos;re not sure whether to search
by filename or by file body.

Example: &apos;utils&apos; will find utils.py (name match) AND any file that
mentions the word &apos;utils&apos; inside (content match).</source>
        <translation>Un fichier apparaît dans les résultats si son nom OU son contenu
correspond à la requête. Cochez cette option si vous ne savez pas s&apos;il faut chercher
par nom de fichier ou dans le contenu.

Exemple&#xa0;: &apos;utils&apos; trouvera utils.py (correspondance du nom) ET tout fichier qui
mentionne le mot &apos;utils&apos; (correspondance du contenu).</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Include binary files</source>
        <translation>Inclure les fichiers binaires</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>By default binary files (images, archives, compiled objects,
PDFs) are skipped for speed — they contain bytes that aren&apos;t
human-readable text. Tick to force-search them too (slow on
large media folders).</source>
        <translation>Par défaut, les fichiers binaires (images, archives, objets compilés,
PDF) sont ignorés pour gagner du temps — ils contiennent des octets qui ne sont pas
du texte lisible. Cochez pour les inclure quand même (lent sur
les gros dossiers multimédias).</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Search</source>
        <translation>Rechercher</translation>
    </message>
    <message>
        <location line="+12"/>
        <location line="+490"/>
        <source>Cancel</source>
        <translation>Annuler</translation>
    </message>
    <message>
        <location line="-483"/>
        <source>Clear history</source>
        <translation>Effacer l&apos;historique</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Remove every stacked search session</source>
        <translation>Supprimer toutes les sessions de recherche empilées</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Enter a query to start.</source>
        <translation>Saisissez une requête pour commencer.</translation>
    </message>
    <message>
        <location line="+89"/>
        <source>Copy location (path:line:col)</source>
        <translation>Copier l&apos;emplacement (chemin:ligne:col)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy full path</source>
        <translation>Copier le chemin complet</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copy match line text</source>
        <translation>Copier le texte de la ligne trouvée</translation>
    </message>
    <message>
        <location line="+147"/>
        <source>⚠ Enter something to search for.</source>
        <translation>⚠ Saisissez un texte à rechercher.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>⚠ Folder does not exist: %1</source>
        <translation>⚠ Le dossier n&apos;existe pas&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+51"/>
        <source>&quot;%1&quot;  %2 — searching… · %3 · %4</source>
        <translation>«&#xa0;%1&#xa0;»  %2 — recherche… · %3 · %4</translation>
    </message>
    <message numerus="yes">
        <location line="+142"/>
        <source>&lt;b&gt;Found %1 across %n file(s).&lt;/b&gt;</source>
        <extracomment>%1 = &quot;N match(es)&quot;.</extracomment>
        <translation>
            <numerusform>&lt;b&gt;La recherche a trouvé %1 dans %n fichier.&lt;/b&gt;</numerusform>
            <numerusform>&lt;b&gt;La recherche a trouvé %1 dans %n fichiers.&lt;/b&gt;</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+332"/>
        <source>No matches — scanned %n file(s), %1 lines in %2.</source>
        <translation>
            <numerusform>Aucune correspondance — %n fichier et %1 lignes analysés en %2.</numerusform>
            <numerusform>Aucune correspondance — %n fichiers et %1 lignes analysés en %2.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+9"/>
        <source>⏸ Stopped at user request — showing %1 across %n file(s) · %2 lines scanned · %3. Search again to see more results.</source>
        <extracomment>%1 = &quot;N match(es)&quot;.</extracomment>
        <translation>
            <numerusform>⏸ Arrêté à la demande de l&apos;utilisateur — affichage de %1 dans %n fichier · %2 lignes analysées · %3. Relancez la recherche pour voir plus de résultats.</numerusform>
            <numerusform>⏸ Arrêté à la demande de l&apos;utilisateur — affichage de %1 dans %n fichiers · %2 lignes analysées · %3. Relancez la recherche pour voir plus de résultats.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+7"/>
        <source>✓ %1 across %n file(s) · scanned %2, %3 lines in %4.</source>
        <extracomment>%1 = &quot;N match(es)&quot;, %2 = &quot;N file(s)&quot; scanned.</extracomment>
        <translation>
            <numerusform>✓ %1 dans %n fichier · %2 et %3 lignes analysés en %4.</numerusform>
            <numerusform>✓ %1 dans %n fichiers · %2 et %3 lignes analysés en %4.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+30"/>
        <source>No matches · scanned %n file(s) in %1.</source>
        <translation>
            <numerusform>Aucune correspondance · %n fichier analysé en %1.</numerusform>
            <numerusform>Aucune correspondance · %n fichiers analysés en %1.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>Stopped at your request · kept %1 across %n file(s) · %2.</source>
        <extracomment>%1 = &quot;N match(es)&quot;.</extracomment>
        <translation>
            <numerusform>Arrêté à votre demande · résultats conservés&#xa0;: %1 dans %n fichier · %2.</numerusform>
            <numerusform>Arrêté à votre demande · résultats conservés&#xa0;: %1 dans %n fichiers · %2.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>Found %1 across %n file(s) in %2.</source>
        <extracomment>%1 = &quot;N match(es)&quot;.</extracomment>
        <translation>
            <numerusform>La recherche a trouvé %1 dans %n fichier en %2.</numerusform>
            <numerusform>La recherche a trouvé %1 dans %n fichiers en %2.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;Found %1 matches across %n file(s).&lt;/b&gt;</source>
        <translation type="vanished">
            <numerusform>&lt;b&gt;%1 correspondances trouvées dans %n fichier.&lt;/b&gt;</numerusform>
            <numerusform>&lt;b&gt;%1 correspondances trouvées dans %n fichiers.&lt;/b&gt;</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="-385"/>
        <source>Scanned %1 of %2 files (%3%). %n file(s) still to go.&lt;br&gt;&lt;br&gt;Continuing may use 500&amp;nbsp;MB+ of RAM and take longer. What do you want to do?</source>
        <translation>
            <numerusform>%1 fichiers analysés sur %2 (%3&#xa0;%). Encore %n fichier à traiter.&lt;br&gt;&lt;br&gt;Continuer peut utiliser plus de 500&amp;nbsp;Mo de RAM et prendre plus de temps. Que voulez-vous faire&#x202f;?</numerusform>
            <numerusform>%1 fichiers analysés sur %2 (%3&#xa0;%). Encore %n fichiers à traiter.&lt;br&gt;&lt;br&gt;Continuer peut utiliser plus de 500&amp;nbsp;Mo de RAM et prendre plus de temps. Que voulez-vous faire&#x202f;?</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>⏸ Stopped at user request — showing %1 matches across %n file(s) · %2 lines scanned · %3. Search again to see more results.</source>
        <translation type="vanished">
            <numerusform>⏸ Arrêté à la demande de l&apos;utilisateur — %1 correspondances affichées dans %n fichier · %2 lignes analysées · %3. Relancez la recherche pour voir plus de résultats.</numerusform>
            <numerusform>⏸ Arrêté à la demande de l&apos;utilisateur — %1 correspondances affichées dans %n fichiers · %2 lignes analysées · %3. Relancez la recherche pour voir plus de résultats.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>✓ %1 matches across %n file(s) · scanned %2 files, %3 lines in %4.</source>
        <translation type="vanished">
            <numerusform>✓ %1 correspondances dans %n fichier · %2 fichiers, %3 lignes analysés en %4.</numerusform>
            <numerusform>✓ %1 correspondances dans %n fichiers · %2 fichiers, %3 lignes analysés en %4.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+439"/>
        <source>&quot;%1&quot;  %2 — %3 · %4 · %5</source>
        <extracomment>Search history row: %1 query, %2 option flags, %3 hit summary, %4 time, %5 folder</extracomment>
        <translation>«&#xa0;%1&#xa0;»  %2 — %3 · %4 · %5</translation>
    </message>
    <message>
        <source>🔎  &quot;%1&quot;  %2 — searching… · %3 · %4</source>
        <translation type="vanished">🔎  «&#xa0;%1&#xa0;»  %2 — recherche… · %3 · %4</translation>
    </message>
    <message>
        <location line="-551"/>
        <source>Walking folder tree — 0 files discovered (0%)…</source>
        <translation>Parcours de l&apos;arborescence — 0 fichier trouvé (0&#xa0;%)…</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>Cancelling… (stopping worker threads)</source>
        <translation>Annulation… (arrêt des threads de travail)</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>⚠ Found %1+ matches — scan is wide. Hit Cancel anytime or narrow your query.</source>
        <translation>⚠ Plus de %1 correspondances trouvées — la recherche est large. Cliquez sur Annuler à tout moment ou affinez votre requête.</translation>
    </message>
    <message numerus="yes">
        <location line="+12"/>
        <source>%n match(es)</source>
        <translation>
            <numerusform>%n correspondance</numerusform>
            <numerusform>%n correspondances</numerusform>
        </translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Project Search — large result set</source>
        <translation>Recherche dans le projet — résultats nombreux</translation>
    </message>
    <message>
        <source>&lt;b&gt;Found %1 matches across %2 file(s).&lt;/b&gt;</source>
        <translation type="vanished">&lt;b&gt;%1 correspondances trouvées dans %2 fichier(s).&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Scanned %1 of %2 files (%3%). %4 file(s) still to go.&lt;br&gt;&lt;br&gt;Continuing may use 500&amp;nbsp;MB+ of RAM and take longer. What do you want to do?</source>
        <translation type="vanished">%1 fichiers analysés sur %2 (%3&#xa0;%). Encore %4 fichier(s) à traiter.&lt;br&gt;&lt;br&gt;Continuer peut utiliser plus de 500&amp;nbsp;Mo de RAM et prendre plus de temps. Que voulez-vous faire&#x202f;?</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Continue (find more)</source>
        <translation>Continuer (trouver plus)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Show me these</source>
        <translation>Afficher ceux-ci</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>▶ Continuing past %1 matches — full scan in progress.</source>
        <translation>▶ Poursuite au-delà de %1 correspondances — analyse complète en cours.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>⏸ Stopping at your request — wrapping up worker threads… (%1 matches kept)</source>
        <translation>⏸ Arrêt à votre demande — fin des threads de travail… (%1 correspondances conservées)</translation>
    </message>
    <message>
        <location line="+46"/>
        <source>filename matches query</source>
        <translation>le nom du fichier correspond à la requête</translation>
    </message>
    <message>
        <location line="+66"/>
        <source>match=%1%</source>
        <extracomment>Relevance badge on a search result row; %1 = percentage, right-aligned</extracomment>
        <translation>pertinence=%1&#xa0;%</translation>
    </message>
    <message>
        <location line="+93"/>
        <source>%1 ms</source>
        <translation>%1&#xa0;ms</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>%1 s</source>
        <translation>%1&#xa0;s</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>%1 min %2 s</source>
        <translation>%1&#xa0;min %2&#xa0;s</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 h %2 min %3 s</source>
        <translation>%1&#xa0;h %2&#xa0;min %3&#xa0;s</translation>
    </message>
    <message>
        <source>No matches — scanned %1 files, %2 lines in %3.</source>
        <translation type="vanished">Aucune correspondance — %1 fichiers, %2 lignes analysés en %3.</translation>
    </message>
    <message>
        <source>⏸ Stopped at user request — showing %1 matches across %2 file(s) · %3 lines scanned · %4. Search again to see more results.</source>
        <translation type="vanished">⏸ Arrêté à la demande de l&apos;utilisateur — %1 correspondances affichées dans %2 fichier(s) · %3 lignes analysées · %4. Relancez la recherche pour voir plus de résultats.</translation>
    </message>
    <message>
        <source>✓ %1 matches across %2 file(s) · scanned %3 files, %4 lines in %5.</source>
        <translation type="vanished">✓ %1 correspondances dans %2 fichier(s) · %3 fichiers, %4 lignes analysés en %5.</translation>
    </message>
    <message>
        <location line="+117"/>
        <source>Notepatra — Project Search</source>
        <translation>Notepatra — Recherche dans le projet</translation>
    </message>
    <message>
        <source>No matches · scanned %1 files in %2.</source>
        <translation type="vanished">Aucune correspondance · %1 fichiers analysés en %2.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Notepatra — Project Search (partial)</source>
        <translation>Notepatra — Recherche dans le projet (partielle)</translation>
    </message>
    <message>
        <source>Stopped at your request · kept %1 matches across %2 files · %3.</source>
        <translation type="vanished">Arrêté à votre demande · %1 correspondances conservées dans %2 fichiers · %3.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Notepatra — Project Search done</source>
        <translation>Notepatra — Recherche dans le projet terminée</translation>
    </message>
    <message>
        <source>Found %1 matches across %2 files in %3.</source>
        <translation type="vanished">%1 correspondances trouvées dans %2 fichiers en %3.</translation>
    </message>
    <message>
        <location line="+49"/>
        <source>no hits</source>
        <translation>aucun résultat</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 in %2</source>
        <comment>search hit summary: %1 = N hit(s), %2 = M file(s)</comment>
        <translation>%1 dans %2</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n hit(s)</source>
        <translation>
            <numerusform>%n résultat</numerusform>
            <numerusform>%n résultats</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="-454"/>
        <location line="+455"/>
        <source>%n file(s)</source>
        <translation>
            <numerusform>%n fichier</numerusform>
            <numerusform>%n fichiers</numerusform>
        </translation>
    </message>
    <message>
        <source>🔎  &quot;%1&quot;  %2 — %3 · %4 · %5</source>
        <extracomment>Search history row: %1 query, %2 option flags, %3 hit summary, %4 time, %5 folder</extracomment>
        <translation type="vanished">🔎  «&#xa0;%1&#xa0;»  %2 — %3 · %4 · %5</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Walking folder tree — %1 files discovered · %2 elapsed</source>
        <translation>Parcours de l&apos;arborescence — %1 fichiers trouvés · %2 écoulé</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Searching — %1 / %2 files (%3%) · %4 lines · %5 matches · %6 elapsed</source>
        <translation>Recherche — %1 / %2 fichiers (%3&#xa0;%) · %4 lignes · %5 correspondances · %6 écoulé</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>
· current: %1</source>
        <translation>
· actuel&#xa0;: %1</translation>
    </message>
</context>
<context>
    <name>ProjectSearchWorker</name>
    <message>
        <location line="-1812"/>
        <source>Invalid regex: %1</source>
        <translation>Regex non valide&#xa0;: %1</translation>
    </message>
</context>
<context>
    <name>RestClient</name>
    <message>
        <location filename="../src/restclient.cpp" line="+103"/>
        <source>REST Client</source>
        <translation>Client REST</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Environment:</source>
        <translation>Environnement&#xa0;:</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+408"/>
        <source>No environment</source>
        <translation>Aucun environnement</translation>
    </message>
    <message>
        <location line="-407"/>
        <location line="+413"/>
        <source>Environments come from http-client.env.json, and http-client.private.env.json for secrets, next to the .http file.</source>
        <translation>Les environnements proviennent de http-client.env.json, et de http-client.private.env.json pour les secrets, à côté du fichier .http.</translation>
    </message>
    <message>
        <location line="-393"/>
        <source>https://api.example.com/users  or  {{baseUrl}}/users</source>
        <translation>https://api.example.com/users  ou  {{baseUrl}}/users</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Send</source>
        <translation>Envoyer</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Cancel</source>
        <translation>Annuler</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Stop the request that is running</source>
        <translation>Arrêter la requête en cours</translation>
    </message>
    <message>
        <location line="+14"/>
        <location line="+41"/>
        <source>Headers</source>
        <translation>En-têtes</translation>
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

Pour les requêtes POST/PUT/PATCH. Les {{variables}} fonctionnent aussi ici.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+34"/>
        <source>Body</source>
        <translation>Corps</translation>
    </message>
    <message>
        <location line="-28"/>
        <location line="+1005"/>
        <source>Import cURL</source>
        <translation>Importer cURL</translation>
    </message>
    <message>
        <location line="-1004"/>
        <source>Fill the request from a pasted curl command</source>
        <translation>Remplir la requête à partir d&apos;une commande curl collée</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy as cURL</source>
        <translation>Copier en cURL</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy this request as a curl command. {{variables}} stay unexpanded so tokens are not put on the clipboard.</source>
        <translation>Copier cette requête sous forme de commande curl. Les {{variables}} ne sont pas développées pour que les jetons ne se retrouvent pas dans le presse-papiers.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Response will appear here.</source>
        <translation>La réponse s&apos;affichera ici.</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Open in tab</source>
        <translation>Ouvrir dans un onglet</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open the whole response body in a new editor tab</source>
        <translation>Ouvrir tout le corps de la réponse dans un nouvel onglet d&apos;éditeur</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save…</source>
        <translation>Enregistrer…</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save the raw response bytes to a file</source>
        <translation>Enregistrer les octets bruts de la réponse dans un fichier</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy</source>
        <translation>Copier</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy the text shown below</source>
        <translation>Copier le texte affiché ci-dessous</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Set a method and URL, or press Send Request (%1) in a .http file. The response body shows here; JSON is pretty-printed.</source>
        <translation>Définissez une méthode et une URL, ou appuyez sur Envoyer la requête (%1) dans un fichier .http. Le corps de la réponse s&apos;affiche ici&#x202f;; le JSON est mis en forme.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Status line and response headers.</source>
        <translation>Ligne d&apos;état et en-têtes de la réponse.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>History</source>
        <translation>Historique</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Double-click to load a request, then press Send. Secret header values are saved as &lt;redacted&gt;; fill them in before re-sending.</source>
        <translation>Double-cliquez pour charger une requête, puis appuyez sur Envoyer. Les valeurs d&apos;en-têtes secrètes sont enregistrées sous la forme &lt;redacted&gt;&#x202f;; remplissez-les avant de renvoyer.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Clear history</source>
        <translation>Effacer l&apos;historique</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Time</source>
        <translation>Heure</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Method</source>
        <translation>Méthode</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>URL</source>
        <translation>URL</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Status</source>
        <translation>État</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>ms</source>
        <translation>ms</translation>
    </message>
    <message>
        <location line="+263"/>
        <source>Environment file problem: %1</source>
        <translation>Problème dans le fichier d&apos;environnement&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+10"/>
        <location line="+21"/>
        <location line="+682"/>
        <source>A request is still running. Cancel it first.</source>
        <translation>Une requête est encore en cours. Annulez-la d&apos;abord.</translation>
    </message>
    <message>
        <location line="-698"/>
        <location line="+22"/>
        <source>Not sent</source>
        <translation>Non envoyée</translation>
    </message>
    <message>
        <location line="-22"/>
        <source>The selection has no request line (METHOD URL).</source>
        <translation>La sélection ne contient pas de ligne de requête (MÉTHODE URL).</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>There is no request at line %1. Put the caret inside a request block (between ### lines).</source>
        <translation>Il n&apos;y a pas de requête à la ligne %1. Placez le curseur dans un bloc de requête (entre des lignes ###).</translation>
    </message>
    <message numerus="yes">
        <location line="+207"/>
        <source>Not sent: undefined variable(s) %1</source>
        <extracomment>%1 = the variable name(s), comma-separated; the count picks the plural form</extracomment>
        <translation>
            <numerusform>Non envoyée&#xa0;: variable non définie %1</numerusform>
            <numerusform>Non envoyée&#xa0;: variables non définies %1</numerusform>
        </translation>
    </message>
    <message>
        <location line="-40"/>
        <source>Enter a URL first.</source>
        <translation>Saisissez d&apos;abord une URL.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Not sent: fill in the &lt;redacted&gt; values</source>
        <translation>Non envoyée&#xa0;: remplissez les valeurs &lt;redacted&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>History never stores secrets. Replace each &lt;redacted&gt; value in the URL, headers or body (or use a {{variable}}), or paste back a body history did not keep, and press Send again.</source>
        <translation>L&apos;historique ne stocke jamais de secrets. Remplacez chaque valeur &lt;redacted&gt; dans l&apos;URL, les en-têtes ou le corps (ou utilisez une {{variable}}), ou recollez un corps que l&apos;historique n&apos;a pas conservé, puis appuyez à nouveau sur Envoyer.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Not sent: body from a file</source>
        <translation>Non envoyée&#xa0;: corps issu d&apos;un fichier</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>A body read from a file (%1) is not supported. Paste the body into the Body tab instead.</source>
        <translation>Un corps lu depuis un fichier (%1) n&apos;est pas pris en charge. Collez plutôt le corps dans l&apos;onglet Corps.</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Define variables with @name = value in the .http file, or in http-client.env.json / http-client.private.env.json next to it and pick that environment above.</source>
        <translation>Définissez les variables avec @name = value dans le fichier .http, ou dans http-client.env.json / http-client.private.env.json à côté de celui-ci, et choisissez cet environnement ci-dessus.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>%1 refers back to itself. Define variables with @name = value in the .http file, or in http-client.env.json / http-client.private.env.json next to it and pick that environment above.</source>
        <translation>%1 fait référence à elle-même. Définissez les variables avec @name = value dans le fichier .http, ou dans http-client.env.json / http-client.private.env.json à côté de celui-ci, et choisissez cet environnement ci-dessus.</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Not sent: unsupported URL</source>
        <translation>Non envoyée&#xa0;: URL non prise en charge</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Only http:// and https:// URLs can be sent.</source>
        <translation>Seules les URL http:// et https:// peuvent être envoyées.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Not sent: invalid URL</source>
        <translation>Non envoyée&#xa0;: URL non valide</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>Sending…</source>
        <translation>Envoi…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 %2
Sending…</source>
        <translation>%1 %2
Envoi…</translation>
    </message>
    <message>
        <location line="+44"/>
        <source>Timed out after %1 s</source>
        <translation>Délai dépassé après %1&#xa0;s</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Stopped: response larger than %1</source>
        <translation>Arrêté&#xa0;: réponse plus grande que %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Cancelled</source>
        <translation>Annulée</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>Redirect not followed. Location: %1</source>
        <translation>Redirection non suivie. Location&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+47"/>
        <source>Error</source>
        <translation>Erreur</translation>
    </message>
    <message>
        <location line="-42"/>
        <source>DNS lookup failed: check the URL or your network.</source>
        <translation>Échec de la résolution DNS&#xa0;: vérifiez l&apos;URL ou votre réseau.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Connection refused: nothing is listening on that port.</source>
        <translation>Connexion refusée&#xa0;: rien n&apos;écoute sur ce port.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>TLS handshake failed: invalid, expired or self-signed certificate. Certificate errors are never ignored.</source>
        <translation>Échec de la négociation TLS&#xa0;: certificat non valide, expiré ou auto-signé. Les erreurs de certificat ne sont jamais ignorées.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>TLS: %1</source>
        <extracomment>%1 lists the TLS errors Qt reported, separated by semicolons.</extracomment>
        <translation>TLS&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>No response.</source>
        <translation>Aucune réponse.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Binary response, %1 bytes%2. Use Save… to keep it.</source>
        <translation>Réponse binaire, %1 octets%2. Utilisez Enregistrer… pour la conserver.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Showing the first %1 of %2. Open in tab or Save… gets the whole response.</source>
        <translation>Affichage des %1 premiers sur %2. Ouvrir dans un onglet ou Enregistrer… récupère la réponse complète.</translation>
    </message>
    <message>
        <location line="+75"/>
        <source>Binary response: not shown as text. Use Save… to keep it.</source>
        <translation>Réponse binaire&#xa0;: non affichée en texte. Utilisez Enregistrer… pour la conserver.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The response has no body.</source>
        <translation>La réponse n&apos;a pas de corps.</translation>
    </message>
    <message>
        <location line="+68"/>
        <source>All Files (*)</source>
        <translation>Tous les fichiers (*)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>%1 files (*.%2);;All Files (*)</source>
        <translation>Fichiers %1 (*.%2);;Tous les fichiers (*)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save Response</source>
        <translation>Enregistrer la réponse</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Saved %1 bytes to %2</source>
        <translation>%1 octets enregistrés dans %2</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Could not save: %1</source>
        <translation>Impossible d&apos;enregistrer&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Import failed</source>
        <translation>Échec de l&apos;importation</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Imported from cURL. Press Send to run it.</source>
        <translation>Importé depuis cURL. Appuyez sur Envoyer pour l&apos;exécuter.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Copied as cURL. {{variables}} are left unexpanded so tokens are not put on the clipboard.</source>
        <translation>Copié en cURL. Les {{variables}} ne sont pas développées pour que les jetons ne se retrouvent pas dans le presse-papiers.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copied as cURL.</source>
        <translation>Copié en cURL.</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Paste a curl command (bash or Windows cmd). Files (-d @file) are never read, and -k does not turn certificate checks off.</source>
        <translation>Collez une commande curl (bash ou cmd Windows). Les fichiers (-d @file) ne sont jamais lus, et -k ne désactive pas la vérification des certificats.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Import</source>
        <translation>Importer</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>Loaded from history. Press Send to run it again.</source>
        <translation>Chargée depuis l&apos;historique. Appuyez sur Envoyer pour l&apos;exécuter à nouveau.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Values marked &lt;redacted&gt; were not saved; fill them in before sending.</source>
        <translation>Les valeurs marquées &lt;redacted&gt; n&apos;ont pas été enregistrées&#x202f;; remplissez-les avant l&apos;envoi.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>History did not keep this body (too large, or not text); paste it in before sending.</source>
        <translation>L&apos;historique n&apos;a pas conservé ce corps (trop volumineux ou pas du texte)&#x202f;; collez-le avant l&apos;envoi.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Ready</source>
        <translation>Prêt</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Could not clear history: %1</source>
        <translation>Impossible d&apos;effacer l&apos;historique&#xa0;: %1</translation>
    </message>
</context>
<context>
    <name>RustCore</name>
    <message>
        <location filename="../src/rustbridge.cpp" line="+346"/>
        <source>Line and column numbers refer to the text before the fix; Show Diff shows both sides.</source>
        <translation>Les numéros de ligne et de colonne se rapportent au texte d&apos;avant la correction&#x202f;; Afficher les différences montre les deux versions.</translation>
    </message>
</context>
<context>
    <name>SearchResultsPanel</name>
    <message>
        <location filename="../src/searchresults.cpp" line="+99"/>
        <source>  Search Results</source>
        <translation>  Résultats de la recherche</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Close Search Results</source>
        <translation>Fermer les résultats de la recherche</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Clear</source>
        <translation>Effacer</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Clear all stacked search sessions (and on-disk history)</source>
        <translation>Effacer toutes les sessions de recherche empilées (et l&apos;historique sur disque)</translation>
    </message>
    <message>
        <location line="+91"/>
        <source>&amp;Open</source>
        <translation>&amp;Ouvrir</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&amp;Copy</source>
        <translation>&amp;Copier</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy &amp;Path</source>
        <translation>Copier le c&amp;hemin</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&amp;Expand all</source>
        <translation>Tout dév&amp;elopper</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Co&amp;llapse all</source>
        <translation>Tout &amp;réduire</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Select &amp;All</source>
        <translation>Sélectionner &amp;tout</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Clea&amp;r all sessions</source>
        <translation>Effacer toutes les &amp;sessions</translation>
    </message>
    <message>
        <location line="+171"/>
        <source>Search &quot;%1&quot; — searching… · %2</source>
        <extracomment>Search results session row: %1 = search term, %2 = time of day.</extracomment>
        <translation>Recherche «&#xa0;%1&#xa0;» — en cours… · %2</translation>
    </message>
    <message>
        <location line="+45"/>
        <source>Search &quot;%1&quot; — %2 · %3</source>
        <extracomment>Search results session row: %1 = search term, %2 = hit summary, %3 = time of day.</extracomment>
        <translation>Recherche «&#xa0;%1&#xa0;» — %2 · %3</translation>
    </message>
    <message>
        <source>Clear &amp;all sessions</source>
        <translation type="vanished">Effacer toutes les &amp;sessions</translation>
    </message>
    <message>
        <source>🔎  Search &quot;%1&quot; — searching… · %2</source>
        <extracomment>Search results session row: %1 = search term, %2 = time of day.</extracomment>
        <translation type="vanished">🔎  Recherche «&#xa0;%1&#xa0;» — en cours… · %2</translation>
    </message>
    <message>
        <location line="-6"/>
        <source>no hits</source>
        <translation>aucun résultat</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 in %2</source>
        <comment>search hit summary: %1 = N hit(s), %2 = M file(s)</comment>
        <translation>%1 dans %2</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n hit(s)</source>
        <translation>
            <numerusform>%n résultat</numerusform>
            <numerusform>%n résultats</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n file(s)</source>
        <translation>
            <numerusform>%n fichier</numerusform>
            <numerusform>%n fichiers</numerusform>
        </translation>
    </message>
    <message>
        <source>🔎  Search &quot;%1&quot; — %2 · %3</source>
        <extracomment>Search results session row: %1 = search term, %2 = hit summary, %3 = time of day.</extracomment>
        <translation type="vanished">🔎  Recherche «&#xa0;%1&#xa0;» — %2 · %3</translation>
    </message>
    <message numerus="yes">
        <location line="+24"/>
        <source>  %1 (%n hit(s))</source>
        <extracomment>Search results file row: %1 = file name, %n = number of hits.</extracomment>
        <translation>
            <numerusform>  %1 (%n résultat)</numerusform>
            <numerusform>  %1 (%n résultats)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+30"/>
        <source>  Line %1:	%2</source>
        <extracomment>Search results match row: %1 = line number, %2 = the line&apos;s text.</extracomment>
        <translation>  Ligne %1&#xa0;:	%2</translation>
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
        <translation>Mise en forme SQL</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Dialect:</source>
        <translation>Dialecte&#xa0;:</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>UPPERCASE keywords</source>
        <translation>Mots-clés en MAJUSCULES</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Indent:</source>
        <translation>Retrait&#xa0;:</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Format</source>
        <translation>Mettre en forme</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Claude-style expanded formatting — one column per line, JOINs aligned, WHERE predicates stacked, CASE/WHEN expanded.</source>
        <translation>Mise en forme développée à la manière de Claude — une colonne par ligne, JOIN alignés, prédicats WHERE empilés, CASE/WHEN développés.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Compact</source>
        <translation>Compacter</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Compact / one-line-where-possible. Short queries stay on a single line; long ones break only at major clauses (SELECT / FROM / WHERE / GROUP BY).</source>
        <translation>Compact / sur une ligne quand c&apos;est possible. Les requêtes courtes restent sur une seule ligne&#x202f;; les longues ne sont coupées qu&apos;aux clauses principales (SELECT / FROM / WHERE / GROUP BY).</translation>
    </message>
    <message>
        <location line="+7"/>
        <location line="+445"/>
        <location line="+37"/>
        <source>AI Fix (Ollama)</source>
        <translation>Correction IA (Ollama)</translation>
    </message>
    <message>
        <location line="-479"/>
        <source>Ask a local LLM to fix SQL syntax errors (preserves intent).</source>
        <translation>Demander à un LLM local de corriger les erreurs de syntaxe SQL (en préservant l&apos;intention).</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Copy Output</source>
        <translation>Copier la sortie</translation>
    </message>
    <message>
        <source>💡 Paste SQL into the panel below, choose dialect, click Format</source>
        <translation type="vanished">💡 Collez du SQL dans le panneau ci-dessous, choisissez le dialecte, cliquez sur Mettre en forme</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Paste SQL into the panel below, choose dialect, click Format</source>
        <translation>Collez du SQL dans le panneau ci-dessous, choisissez le dialecte, cliquez sur Mettre en forme</translation>
    </message>
    <message>
        <location line="+36"/>
        <source>Dialect: %1 — keyword set updated</source>
        <translation>Dialecte&#xa0;: %1 — jeu de mots-clés mis à jour</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Nothing to copy — panel is empty</source>
        <translation>Rien à copier — le panneau est vide</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>✓ Copied %1 chars to clipboard</source>
        <translation>✓ %1 caractères copiés dans le presse-papiers</translation>
    </message>
    <message>
        <location line="+124"/>
        <location line="+42"/>
        <location line="+142"/>
        <source>Empty input — paste SQL into the panel below first</source>
        <translation>Entrée vide — collez d&apos;abord du SQL dans le panneau ci-dessous</translation>
    </message>
    <message>
        <location line="-179"/>
        <source>Formatting %1 chars (%2)...</source>
        <extracomment>%1 is a character count, %2 the SQL dialect name.</extracomment>
        <translation>Mise en forme de %1 caractères (%2)...</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>✗ Format failed: %1</source>
        <translation>✗ Échec de la mise en forme&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>✗ Format failed (unknown error)</source>
        <translation>✗ Échec de la mise en forme (erreur inconnue)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✗ Formatter returned empty output</source>
        <translation>✗ L&apos;outil de mise en forme a renvoyé une sortie vide</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>✓ Formatted — %1 chars, %2 lines</source>
        <translation>✓ Mis en forme — %1 caractères, %2 lignes</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Compacting %1 chars (%2)...</source>
        <extracomment>%1 is a character count, %2 the SQL dialect name.</extracomment>
        <translation>Compactage de %1 caractères (%2)...</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>✗ Compact failed: %1</source>
        <translation>✗ Échec du compactage&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>✗ Compact failed (unknown error)</source>
        <translation>✗ Échec du compactage (erreur inconnue)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✗ Compact formatter returned empty output</source>
        <translation>✗ Le compactage a renvoyé une sortie vide</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>✓ Compact — %1 chars, %2 lines</source>
        <translation>✓ Compacté — %1 caractères, %2 lignes</translation>
    </message>
    <message>
        <location line="+122"/>
        <source>Ollama not running — start it: ollama serve</source>
        <translation>Ollama n&apos;est pas démarré — lancez-le&#xa0;: ollama serve</translation>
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
        <translation>-- Ollama n&apos;est pas démarré.
-- Installation&#xa0;:
--   1. Installer&#xa0;:  curl -fsSL https://ollama.com/install.sh | sh
--   2. Télécharger&#xa0;:     ollama pull qwen2.5-coder:7b
--   3. Démarrer&#xa0;:    ollama serve
--   4. Cliquez à nouveau sur Correction IA
</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>No models installed — run: ollama pull qwen2.5-coder:7b</source>
        <translation>Aucun modèle installé — exécutez&#xa0;: ollama pull qwen2.5-coder:7b</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Calling Ollama (%1)…</source>
        <translation>Appel d&apos;Ollama (%1)…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>AI Fixing…</source>
        <translation>Correction IA en cours…</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>AI Fixing… (%1 chars)</source>
        <translation>Correction IA en cours… (%1 caractères)</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>AI fix returned empty output — try a different model</source>
        <translation>La correction IA a renvoyé une sortie vide — essayez un autre modèle</translation>
    </message>
    <message numerus="yes">
        <location line="+25"/>
        <source>Fixed in %1 s with %2 char(s) changed</source>
        <extracomment>%1 is seconds, %2 a signed character delta such as +12 or -3.</extracomment>
        <translation>
            <numerusform>Corrigé en %1&#xa0;s avec %2 caractère modifié</numerusform>
            <numerusform>Corrigé en %1&#xa0;s avec %2 caractères modifiés</numerusform>
        </translation>
    </message>
    <message>
        <location line="+9"/>
        <source>AI fix failed: %1</source>
        <translation>Échec de la correction IA&#xa0;: %1</translation>
    </message>
</context>
<context>
    <name>SqlNotebookWidget</name>
    <message numerus="yes">
        <location filename="../src/sql_notebook.cpp" line="-537"/>
        <source>... (%n more lines)</source>
        <extracomment>Shown under a cut-off SQL cell preview; %n is the number of hidden lines.</extracomment>
        <translation>
            <numerusform>... (%n ligne de plus)</numerusform>
            <numerusform>... (%n lignes de plus)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+109"/>
        <source>Connection the cells run against</source>
        <translation>Connexion sur laquelle les cellules s&apos;exécutent</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Allow writes</source>
        <translation>Autoriser les écritures</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Let cells run statements that change data. Always on for the temporary scratch databases.</source>
        <translation>Permettre aux cellules d&apos;exécuter des instructions qui modifient des données. Toujours activé pour les bases brouillon temporaires.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Run All</source>
        <translation>Tout exécuter</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Stop</source>
        <translation>Arrêter</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Tip: add -- %% lines to split this file into cells</source>
        <translation>Astuce&#xa0;: ajoutez des lignes -- %% pour découper ce fichier en cellules</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Without -- %% lines, %1 runs the statement under the cursor.</source>
        <translation>Sans lignes -- %%, %1 exécute l&apos;instruction sous le curseur.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>No SQL cells yet. Split the file into cells with lines containing -- %%</source>
        <translation>Aucune cellule SQL pour l&apos;instant. Découpez le fichier en cellules avec des lignes contenant -- %%</translation>
    </message>
    <message>
        <source>Timed out after %1 s.</source>
        <translation type="vanished">Délai dépassé après %1&#xa0;s.</translation>
    </message>
    <message>
        <source>Timed out after %1 ms.</source>
        <translation type="vanished">Délai dépassé après %1&#xa0;ms.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>%1 s</source>
        <translation>%1&#xa0;s</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>%1 ms</source>
        <translation>%1&#xa0;ms</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Timed out after %1 before the statement started; the cell did not run.</source>
        <translation>Délai dépassé après %1 avant le démarrage de l&apos;instruction&#x202f;; la cellule n&apos;a pas été exécutée.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Waited %1 for %2; the cell did not run. Run it again when that has finished.</source>
        <translation>La cellule a attendu pendant %1 %2, et n&apos;a pas été exécutée. Relancez-la une fois que c&apos;est terminé.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Timed out after %1.</source>
        <translation>Délai dépassé après %1.</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>Scratch (SQLite, temporary)</source>
        <translation>Brouillon (SQLite, temporaire)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Scratch (DuckDB, temporary)</source>
        <translation>Brouillon (DuckDB, temporaire)</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>The selected connection no longer exists.</source>
        <translation>La connexion sélectionnée n&apos;existe plus.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Could not create a temporary folder for the scratch database.</source>
        <translation>Impossible de créer un dossier temporaire pour la base brouillon.</translation>
    </message>
    <message>
        <location line="+119"/>
        <source>[%1] Notes</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>[%1] Notes</translation>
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
        <translation>Exécuter</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Run this cell (%1 in the editor; %2 runs and moves to the next cell)</source>
        <translation>Exécuter cette cellule (%1 dans l&apos;éditeur&#x202f;; %2 l&apos;exécute et passe à la cellule suivante)</translation>
    </message>
    <message>
        <location line="+57"/>
        <source>Running...</source>
        <translation>Exécution...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Waiting for %1. The cell runs when that has finished.</source>
        <translation>La cellule attend %1. Elle s&apos;exécutera une fois que ce sera terminé.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>(stale: the cell changed since this run) %1</source>
        <translation>(périmé&#xa0;: la cellule a changé depuis cette exécution) %1</translation>
    </message>
    <message>
        <location line="+70"/>
        <location line="+87"/>
        <source>Error: %1</source>
        <translation>Erreur&#xa0;: %1</translation>
    </message>
    <message>
        <location line="-43"/>
        <source>The database may still finish the query in the background; its result is discarded.</source>
        <translation>La base de données peut encore terminer la requête en arrière-plan&#x202f;; son résultat est ignoré.</translation>
    </message>
    <message numerus="yes">
        <location line="+28"/>
        <source>%n row(s) in %1 ms (truncated: showing the first %2 rows)</source>
        <translation>
            <numerusform>%n ligne en %1&#xa0;ms (tronqué&#xa0;: affichage des %2 premières lignes)</numerusform>
            <numerusform>%n lignes en %1&#xa0;ms (tronqué&#xa0;: affichage des %2 premières lignes)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n row(s) in %1 ms</source>
        <translation>
            <numerusform>%n ligne en %1&#xa0;ms</numerusform>
            <numerusform>%n lignes en %1&#xa0;ms</numerusform>
        </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Done in %1 ms</source>
        <translation>Terminé en %1&#xa0;ms</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+101"/>
        <source>Stopped.</source>
        <translation>Arrêté.</translation>
    </message>
    <message>
        <location line="-99"/>
        <source>Error: read-only connection. This statement changes data or is not a single statement; tick &quot;Allow writes&quot; to run it.</source>
        <translation>Erreur&#xa0;: connexion en lecture seule. Cette instruction modifie des données ou n&apos;est pas une instruction unique&#x202f;; cochez «&#xa0;Autoriser les écritures&#xa0;» pour l&apos;exécuter.</translation>
    </message>
    <message>
        <location line="+72"/>
        <source>Statement at line %1: </source>
        <translation>Instruction à la ligne %1&#xa0;: </translation>
    </message>
</context>
<context>
    <name>TabManager</name>
    <message>
        <location filename="../src/tabmanager.cpp" line="+147"/>
        <source>Close</source>
        <translation>Fermer</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Close Multiple</source>
        <translation>Fermer plusieurs</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close All BUT This</source>
        <translation>Fermer tout sauf celui-ci</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close All to the Left</source>
        <translation>Fermer tout à gauche</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close All to the Right</source>
        <translation>Fermer tout à droite</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close All</source>
        <translation>Tout fermer</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Save</source>
        <translation>Enregistrer</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save As...</source>
        <translation>Enregistrer sous...</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Rename...</source>
        <translation>Renommer...</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Copy Full Path</source>
        <translation>Copier le chemin complet</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy Filename</source>
        <translation>Copier le nom du fichier</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy Directory Path</source>
        <translation>Copier le chemin du répertoire</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Open Containing Folder</source>
        <translation>Ouvrir le dossier parent</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open Terminal Here</source>
        <translation>Ouvrir un terminal ici</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Read-Only</source>
        <translation>Lecture seule</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Apply Color to Tab</source>
        <translation>Appliquer une couleur à l&apos;onglet</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Red</source>
        <translation>Rouge</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Orange</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Orange</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Yellow</source>
        <translation>Jaune</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Green</source>
        <translation>Vert</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Blue</source>
        <translation>Bleu</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Purple</source>
        <translation>Violet</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Pink</source>
        <translation>Rose</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Custom Color...</source>
        <translation>Couleur personnalisée...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Pick Tab Color</source>
        <translation>Choisir la couleur de l&apos;onglet</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Remove Color</source>
        <translation>Retirer la couleur</translation>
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
        <translation>Tapez une commande et appuyez sur Entrée…</translation>
    </message>
    <message>
        <location line="-426"/>
        <source>Stop</source>
        <translation>Arrêter</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Terminate the running command</source>
        <translation>Interrompre la commande en cours</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copy Output</source>
        <translation>Copier la sortie</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy everything this terminal has printed</source>
        <translation>Copier tout ce que ce terminal a affiché</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>&lt;br&gt;&lt;span style=&apos;color:#808080;&apos;&gt;[exit %1]&lt;/span&gt;&lt;br&gt;</source>
        <translation>&lt;br&gt;&lt;span style=&apos;color:#808080;&apos;&gt;[code de sortie %1]&lt;/span&gt;&lt;br&gt;</translation>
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
        <translation>&lt;span style=&apos;color:#4EC9B0;&apos;&gt;Terminal Notepatra&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;span style=&apos;color:#808080;&apos;&gt;Shell: &lt;b&gt;%1&lt;/b&gt; &amp;nbsp; · &amp;nbsp; %2&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#808080;&apos;&gt;Shell&#xa0;: &lt;b&gt;%1&lt;/b&gt; &amp;nbsp; · &amp;nbsp; %2&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&lt;span style=&apos;color:#808080;&apos;&gt;Type commands below. cd, clear, and any %1 syntax work.&lt;/span&gt;
</source>
        <extracomment>%1 = shell name (bash, zsh, pwsh...); &quot;cd&quot; and &quot;clear&quot; are commands, keep them</extracomment>
        <translation>&lt;span style=&apos;color:#808080;&apos;&gt;Tapez vos commandes ci-dessous. cd, clear et toute la syntaxe %1 fonctionnent.&lt;/span&gt;
</translation>
    </message>
    <message>
        <location line="+125"/>
        <source>&lt;span style=&apos;color:#F44747;&apos;&gt;cd: %1: No such directory&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#F44747;&apos;&gt;cd: %1: répertoire introuvable&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>&lt;span style=&apos;color:#F2C14E;&apos;&gt;⚠ &lt;b&gt;%1&lt;/b&gt; is interactive — opening in a system console window.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#F2C14E;&apos;&gt;⚠ &lt;b&gt;%1&lt;/b&gt; est interactif — ouverture dans une fenêtre de console système.&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;span style=&apos;color:#F44747;&apos;&gt;Could not start cmd.exe.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#F44747;&apos;&gt;Impossible de démarrer cmd.exe.&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&lt;span style=&apos;color:#F44747;&apos;&gt;`script` not found — install util-linux to run interactive CLIs inline.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#F44747;&apos;&gt;`script` introuvable — installez util-linux pour exécuter des CLI interactives dans le terminal intégré.&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>&lt;span style=&apos;color:#4EC9B0;&apos;&gt;▶ %1 running — type below to send input, press Stop to end it&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#4EC9B0;&apos;&gt;▶ %1 en cours — tapez ci-dessous pour envoyer une saisie, cliquez sur Arrêter pour y mettre fin&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>&lt;span style=&apos;color:#F2C14E;&apos;&gt;⚠ &lt;b&gt;%1&lt;/b&gt; is a fullscreen TTY app — opening in your system terminal.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#F2C14E;&apos;&gt;⚠ &lt;b&gt;%1&lt;/b&gt; est une application TTY plein écran — ouverture dans votre terminal système.&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;span style=&apos;color:#F44747;&apos;&gt;No terminal emulator found on PATH.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#F44747;&apos;&gt;Aucun émulateur de terminal trouvé dans le PATH.&lt;/span&gt;</translation>
    </message>
</context>
<context>
    <name>TypingComposer</name>
    <message>
        <location filename="../src/typing_composer.cpp" line="+269"/>
        <source>You are typing:</source>
        <extracomment>Typing popup header, followed by the Latin letters typed so far.</extracomment>
        <translation>Vous tapez&#xa0;:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Space: pick  ·  Up/Down: choose  ·  Esc: keep Latin</source>
        <extracomment>Typing popup footer: the keys that choose a candidate.</extracomment>
        <translation>Espace&#xa0;: valider  ·  Haut/Bas&#xa0;: choisir  ·  Échap&#xa0;: garder en latin</translation>
    </message>
</context>
<context>
    <name>Updater</name>
    <message>
        <location filename="../src/updater.cpp" line="+339"/>
        <source>Downloading — %1 / %2 MB</source>
        <translation>Téléchargement — %1 / %2 Mo</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Downloading — %1 MB</source>
        <translation>Téléchargement — %1 Mo</translation>
    </message>
    <message>
        <location line="+53"/>
        <source>Launch Installer</source>
        <translation>Lancer le programme d&apos;installation</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not launch the installer:
%1

The file has been downloaded and verified. You can run it manually.</source>
        <translation>Impossible de lancer le programme d&apos;installation&#xa0;:
%1

Le fichier a été téléchargé et vérifié. Vous pouvez l&apos;exécuter manuellement.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Open DMG</source>
        <translation>Ouvrir le DMG</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not open the disk image.
It has been downloaded to:
%1</source>
        <translation>Impossible d&apos;ouvrir l&apos;image disque.
Elle a été téléchargée dans&#xa0;:
%1</translation>
    </message>
    <message>
        <location line="+40"/>
        <source>Notepatra could not tell how this copy was installed, so it will not guess which installer to use.</source>
        <translation>Notepatra n&apos;a pas pu déterminer comment cette copie a été installée&#x202f;; il ne devinera donc pas quel programme d&apos;installation utiliser.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>This release has no %1 download, the kind of install this copy came from. Notepatra will not switch it to a different kind of install.</source>
        <translation>Cette version ne propose pas de téléchargement %1, le type d&apos;installation dont provient cette copie. Notepatra ne passera pas à un autre type d&apos;installation.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>No installer matching your platform was found in this release.</source>
        <translation>Aucun programme d&apos;installation correspondant à votre plateforme n&apos;a été trouvé dans cette version.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+21"/>
        <location line="+13"/>
        <source>Update</source>
        <translation>Mise à jour</translation>
    </message>
    <message>
        <location line="-33"/>
        <source>%1 Opening the release page so you can pick a download manually.

Your current installation is untouched.</source>
        <translation>%1 Ouverture de la page de la version pour que vous puissiez choisir un téléchargement manuellement.

Votre installation actuelle n&apos;est pas modifiée.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>This release does not publish a SHA256SUMS file, so we cannot verify the download. Opening the release page so you can download + verify manually.

Your current installation is untouched.</source>
        <translation>Cette version ne publie pas de fichier SHA256SUMS, le téléchargement ne peut donc pas être vérifié. Ouverture de la page de la version pour que vous puissiez télécharger et vérifier manuellement.

Votre installation actuelle n&apos;est pas modifiée.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Could not locate a writable Downloads folder. Aborting.

Your current installation is untouched.</source>
        <translation>Impossible de trouver un dossier Téléchargements accessible en écriture. Abandon.

Votre installation actuelle n&apos;est pas modifiée.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Downloading Notepatra %1</source>
        <translation>Téléchargement de Notepatra %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Starting download…</source>
        <translation>Démarrage du téléchargement…</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Cancel</source>
        <translation>Annuler</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Download Failed</source>
        <translation>Échec du téléchargement</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The download did not complete. Your current installation is untouched.

You can try again later.</source>
        <translation>Le téléchargement ne s&apos;est pas terminé. Votre installation actuelle n&apos;est pas modifiée.

Vous pouvez réessayer plus tard.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Verifying checksum…</source>
        <translation>Vérification de la somme de contrôle…</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Checksum Unreachable</source>
        <translation>Somme de contrôle inaccessible</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not download the SHA256SUMS file. Refusing to install an unverified download.

Your current installation is untouched.</source>
        <translation>Impossible de télécharger le fichier SHA256SUMS. Installation d&apos;un téléchargement non vérifié refusée.

Votre installation actuelle n&apos;est pas modifiée.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Checksum Missing</source>
        <translation>Somme de contrôle manquante</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The SHA256SUMS file does not list %1. Refusing to install an unverified download.

Your current installation is untouched.</source>
        <translation>Le fichier SHA256SUMS ne mentionne pas %1. Installation d&apos;un téléchargement non vérifié refusée.

Votre installation actuelle n&apos;est pas modifiée.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Checksum Mismatch</source>
        <translation>Somme de contrôle différente</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The download does not match the expected SHA-256. It may have been corrupted in transit.

Expected: %1
Actual:&amp;nbsp;&amp;nbsp; %2

The download has been deleted. Your current installation is untouched.</source>
        <translation>Le téléchargement ne correspond pas au SHA-256 attendu. Il a peut-être été corrompu en transit.

Attendu&#xa0;: %1
Obtenu :&amp;nbsp;&amp;nbsp; %2

Le téléchargement a été supprimé. Votre installation actuelle n&apos;est pas modifiée.</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>Verifying signature…</source>
        <translation>Vérification de la signature…</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Signature Verification Failed</source>
        <translation>Échec de la vérification de la signature</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;b&gt;Cosign signature verification failed.&lt;/b&gt;&lt;br&gt;&lt;br&gt;The downloaded file (&lt;code&gt;%1&lt;/code&gt;) does not appear to be a legitimate signed build of Notepatra %2. Refusing to install.&lt;br&gt;&lt;br&gt;The download has been deleted. Your current installation is untouched.&lt;br&gt;&lt;br&gt;&lt;small&gt;cosign stderr: %3&lt;/small&gt;</source>
        <translation>&lt;b&gt;Échec de la vérification de la signature Cosign.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Le fichier téléchargé (&lt;code&gt;%1&lt;/code&gt;) ne semble pas être une version signée authentique de Notepatra %2. Installation refusée.&lt;br&gt;&lt;br&gt;Le téléchargement a été supprimé. Votre installation actuelle n&apos;est pas modifiée.&lt;br&gt;&lt;br&gt;&lt;small&gt;stderr de cosign&#xa0;: %3&lt;/small&gt;</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>Rename Failed</source>
        <translation>Échec du renommage</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not finalize the download file. Your current installation is untouched.</source>
        <translation>Impossible de finaliser le fichier téléchargé. Votre installation actuelle n&apos;est pas modifiée.</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>&lt;b&gt;Download verified.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1 has been saved to your Downloads folder:&lt;br&gt;&lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;We&apos;ll open the folder. Close Notepatra, then unpack the zip over the folder this copy runs from:&lt;br&gt;&lt;code&gt;%3&lt;/code&gt;&lt;br&gt;&lt;br&gt;Your current installation is untouched until you do.</source>
        <translation>&lt;b&gt;Téléchargement vérifié.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1 a été enregistré dans votre dossier Téléchargements&#xa0;:&lt;br&gt;&lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;Le dossier va s&apos;ouvrir. Fermez Notepatra, puis décompressez le zip par-dessus le dossier depuis lequel cette copie s&apos;exécute&#xa0;:&lt;br&gt;&lt;code&gt;%3&lt;/code&gt;&lt;br&gt;&lt;br&gt;Votre installation actuelle reste intacte jusque-là.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>&lt;b&gt;Download verified.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1 is ready to install.&lt;br&gt;&lt;br&gt;&lt;b&gt;This running copy of Notepatra will close now&lt;/b&gt; so the installer can replace it — otherwise Windows will refuse with &amp;ldquo;app already running.&amp;rdquo; Make sure you&apos;ve saved any open files before continuing.&lt;br&gt;&lt;br&gt;The installer launches immediately after; Windows will ask for permission — accept it to complete the install.</source>
        <translation>&lt;b&gt;Téléchargement vérifié.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1 est prêt à être installé.&lt;br&gt;&lt;br&gt;&lt;b&gt;Cette copie de Notepatra va maintenant se fermer&lt;/b&gt; pour que le programme d&apos;installation puisse la remplacer — sinon Windows refusera avec «&#xa0;application déjà en cours d&apos;exécution&#xa0;». Assurez-vous d&apos;avoir enregistré vos fichiers ouverts avant de continuer.&lt;br&gt;&lt;br&gt;Le programme d&apos;installation se lance juste après&#x202f;; Windows demandera une autorisation — acceptez-la pour terminer l&apos;installation.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>&lt;b&gt;Download verified.&lt;/b&gt;&lt;br&gt;&lt;br&gt;The Notepatra %1 disk image will open in Finder. Drag Notepatra.app into your Applications folder to replace the current version.&lt;br&gt;&lt;br&gt;Your current installation is untouched until you drop the new one in.</source>
        <translation>&lt;b&gt;Téléchargement vérifié.&lt;/b&gt;&lt;br&gt;&lt;br&gt;L&apos;image disque de Notepatra %1 va s&apos;ouvrir dans le Finder. Faites glisser Notepatra.app dans votre dossier Applications pour remplacer la version actuelle.&lt;br&gt;&lt;br&gt;Votre installation actuelle reste intacte tant que vous n&apos;y déposez pas la nouvelle.</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>&lt;b&gt;Download verified.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1 has been saved to your Downloads folder:&lt;br&gt;&lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;We&apos;ll open the folder so you can move the new AppImage into place (e.g. replace your existing &lt;code&gt;~/.local/bin/notepatra&lt;/code&gt; or wherever you keep it). Don&apos;t forget &lt;code&gt;chmod +x&lt;/code&gt; if your file manager strips the executable bit. Your current installation is untouched.</source>
        <translation>&lt;b&gt;Téléchargement vérifié.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1 a été enregistré dans votre dossier Téléchargements&#xa0;:&lt;br&gt;&lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;Le dossier va s&apos;ouvrir pour que vous puissiez mettre la nouvelle AppImage en place (par ex. remplacer votre &lt;code&gt;~/.local/bin/notepatra&lt;/code&gt; existant, ou l&apos;emplacement où vous la conservez). N&apos;oubliez pas &lt;code&gt;chmod +x&lt;/code&gt; si votre gestionnaire de fichiers supprime le bit d&apos;exécution. Votre installation actuelle n&apos;est pas modifiée.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>&lt;b&gt;Download verified.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1 has been saved to your Downloads folder:&lt;br&gt;&lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;We&apos;ll open the folder so you can extract the tarball and replace the existing &lt;code&gt;notepatra&lt;/code&gt; binary (typically &lt;code&gt;~/.local/bin/notepatra&lt;/code&gt; if you used the install script, or &lt;code&gt;/usr/local/bin/notepatra&lt;/code&gt; for a system-wide install). Example: &lt;code&gt;tar xzf %3 &amp;amp;&amp;amp; mv notepatra ~/.local/bin/&lt;/code&gt;. Your current installation is untouched.</source>
        <extracomment>%1 = version tag, %2 = downloaded file path, %3 = downloaded file name.</extracomment>
        <translation>&lt;b&gt;Téléchargement vérifié.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1 a été enregistré dans votre dossier Téléchargements&#xa0;:&lt;br&gt;&lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;Le dossier va s&apos;ouvrir pour que vous puissiez extraire l&apos;archive tar et remplacer le binaire &lt;code&gt;notepatra&lt;/code&gt; existant (en général &lt;code&gt;~/.local/bin/notepatra&lt;/code&gt; si vous avez utilisé le script d&apos;installation, ou &lt;code&gt;/usr/local/bin/notepatra&lt;/code&gt; pour une installation système). Exemple&#xa0;: &lt;code&gt;tar xzf %3 &amp;amp;&amp;amp; mv notepatra ~/.local/bin/&lt;/code&gt;. Votre installation actuelle n&apos;est pas modifiée.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>&lt;b&gt;Download verified.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1 has been saved to your Downloads folder:&lt;br&gt;&lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;We&apos;ll open the folder so you can open the downloaded file and replace your current Notepatra installation with its contents. Your current installation is untouched.</source>
        <translation>&lt;b&gt;Téléchargement vérifié.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1 a été enregistré dans votre dossier Téléchargements&#xa0;:&lt;br&gt;&lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;Le dossier va s&apos;ouvrir pour que vous puissiez ouvrir le fichier téléchargé et remplacer votre installation actuelle de Notepatra par son contenu. Votre installation actuelle n&apos;est pas modifiée.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Ready to Install</source>
        <translation>Prêt à installer</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Close Notepatra &amp;&amp; Install</source>
        <translation>Fermer Notepatra &amp;&amp; installer</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Continue</source>
        <translation>Continuer</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Keep file, do it later</source>
        <translation>Garder le fichier, installer plus tard</translation>
    </message>
</context>
<context>
    <name>VegaChartRenderer</name>
    <message>
        <location filename="../src/charts/vega_chart_renderer.cpp" line="+235"/>
        <source>WebEngine page failed to load</source>
        <translation>Échec du chargement de la page WebEngine</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Web view not initialised</source>
        <translation>Vue web non initialisée</translation>
    </message>
    <message>
        <location line="+217"/>
        <source>Inline Vega-Lite charts aren&apos;t available in the macOS build</source>
        <translation>Les graphiques Vega-Lite intégrés ne sont pas disponibles dans la version macOS</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Inline Vega-Lite charts need the Full build (Linux / Windows)</source>
        <translation>Les graphiques Vega-Lite intégrés nécessitent la version Full (Linux / Windows)</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Inline Vega-Lite charts aren&apos;t available on macOS (no Apple-Silicon Qt5 WebEngine). Use the View JSON instead button, or a native ```chart block — those render on every platform.</source>
        <translation>Les graphiques Vega-Lite intégrés ne sont pas disponibles sous macOS (pas de Qt5 WebEngine pour Apple Silicon). Utilisez le bouton Voir le JSON à la place, ou un bloc ```chart natif — ceux-ci s&apos;affichent sur toutes les plateformes.</translation>
    </message>
    <message>
        <source>Inline Vega-Lite charts aren&apos;t available on macOS (no Apple-Silicon Qt5 WebEngine). Use View JSON, or a native ```chart block — those render on every platform.</source>
        <translation type="vanished">Les graphiques Vega-Lite intégrés ne sont pas disponibles sous macOS (pas de Qt5 WebEngine pour Apple Silicon). Utilisez Voir le JSON, ou un bloc ```chart natif — ceux-ci s&apos;affichent sur toutes les plateformes.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Available in the Full build (Linux &amp; Windows) — swap your Lite binary for the Full download to render charts.</source>
        <translation>Disponible dans la version Full (Linux et Windows) — remplacez votre binaire Lite par la version Full pour afficher les graphiques.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Install charts pack</source>
        <translation>Installer le pack Graphiques</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>View JSON instead</source>
        <translation>Voir le JSON à la place</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>JSON shown below</source>
        <translation>JSON affiché ci-dessous</translation>
    </message>
</context>
<context>
    <name>VirtualKeyboard</name>
    <message>
        <location filename="../src/vkeyboard.cpp" line="+264"/>
        <source>Keys</source>
        <translation>Touches</translation>
    </message>
    <message>
        <location line="+63"/>
        <location line="+46"/>
        <source>Quick insert:</source>
        <translation>Insertion rapide&#xa0;:</translation>
    </message>
    <message>
        <location line="+56"/>
        <source>Shift</source>
        <translation>Maj</translation>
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
        <translation>Espace</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>← Backspace</source>
        <translation>← Retour arrière</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Enter</source>
        <translation>Entrée</translation>
    </message>
    <message>
        <location line="+46"/>
        <source>%1 (Shift: %2)</source>
        <translation>%1 (Maj&#xa0;: %2)</translation>
    </message>
    <message>
        <location line="+31"/>
        <location line="+10"/>
        <location line="+112"/>
        <location line="+899"/>
        <location line="+45"/>
        <location line="+43"/>
        <source>On-Screen Keyboard</source>
        <translation>Clavier visuel</translation>
    </message>
    <message>
        <location line="-1019"/>
        <source>Drag to move · resize from the corner</source>
        <translation>Faites glisser pour déplacer · redimensionnez depuis le coin</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Transparent</source>
        <translatorcomment>same-as-source</translatorcomment>
        <translation>Transparent</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Let the editor show through the floating keyboard</source>
        <translation>Laisser l&apos;éditeur transparaître à travers le clavier flottant</translation>
    </message>
    <message>
        <location line="+7"/>
        <location line="+1"/>
        <source>Opacity</source>
        <translation>Opacité</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Layout</source>
        <translation>Disposition</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Click with the mouse</source>
        <translation>Cliquer avec la souris</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Type on your keyboard</source>
        <translation>Taper sur votre clavier</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Each key you press on your own keyboard types the key in the same place on this layout. Shortcuts with Ctrl, Alt or Cmd work as usual.</source>
        <translation>Chaque touche que vous pressez sur votre propre clavier tape la touche située au même endroit dans cette disposition. Les raccourcis avec Ctrl, Alt ou Cmd fonctionnent normalement.</translation>
    </message>
    <message>
        <location line="+15"/>
        <location line="+1"/>
        <source>Close the keyboard</source>
        <translation>Fermer le clavier</translation>
    </message>
    <message>
        <location line="+247"/>
        <source>Float</source>
        <translation>Détacher</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Dock at bottom</source>
        <translation>Ancrer en bas</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Undock into a window you can move</source>
        <translation>Détacher dans une fenêtre déplaçable</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Dock the keyboard at the bottom of the window</source>
        <translation>Ancrer le clavier en bas de la fenêtre</translation>
    </message>
    <message>
        <location line="+161"/>
        <source>Key pressed: %1</source>
        <translation>Touche pressée&#xa0;: %1</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Click a text field first</source>
        <translation>Cliquez d&apos;abord dans un champ de texte</translation>
    </message>
    <message>
        <location line="+384"/>
        <source>On-Screen Keyboard (%1)</source>
        <extracomment>Tooltip of the keyboard button in the status bar and in dialogs; %1 = its shortcut.</extracomment>
        <translation>Clavier visuel (%1)</translation>
    </message>
</context>
<context>
    <name>WelcomeWidget</name>
    <message>
        <location filename="../src/welcome.cpp" line="+239"/>
        <source>Welcome to Notepatra</source>
        <translation>Bienvenue dans Notepatra</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>A native C++/Rust code editor with local-first AI (cloud-optional). Built for the AI era — free forever, no telemetry, no mandatory API key*.</source>
        <translation>Un éditeur de code natif C++/Rust avec une IA locale d&apos;abord (cloud facultatif). Conçu pour l&apos;ère de l&apos;IA — gratuit pour toujours, sans télémétrie, sans clé d&apos;API obligatoire*.</translation>
    </message>
    <message>
        <source>* You can opt into cloud LLMs (OpenAI / OpenRouter / etc.) via Settings → AI; those requests leave your machine if you do.</source>
        <translation type="vanished">* Vous pouvez choisir d&apos;utiliser des LLM cloud (OpenAI / OpenRouter / etc.) via Paramètres → IA&#x202f;; ces requêtes quittent alors votre machine.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>* You can opt into cloud LLMs (OpenAI / OpenRouter / etc.) in the AI panel; those requests leave your machine if you do.</source>
        <translation>* Vous pouvez choisir d&apos;utiliser des LLM cloud (OpenAI / OpenRouter / etc.) dans le panneau IA&#x202f;; ces requêtes quittent alors votre machine.</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>  New file</source>
        <translation>  Nouveau fichier</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>  Open file…</source>
        <translation>  Ouvrir un fichier…</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>  Open folder…</source>
        <translation>  Ouvrir un dossier…</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Recent files</source>
        <translation>Fichiers récents</translation>
    </message>
    <message>
        <location line="+107"/>
        <source>Everything built-in — no plugins to install</source>
        <translation>Tout est intégré — aucun plugin à installer</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Project Search (%1)</source>
        <translation>Recherche dans le projet (%1)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Lightning-fast recursive search across file names AND contents. Any size, any language. Exact line:col coordinates — double-click a match to jump the caret to the exact character.</source>
        <translation>Recherche récursive ultra-rapide dans les noms ET le contenu des fichiers. Toute taille, tout langage. Coordonnées ligne:col exactes — double-cliquez sur une correspondance pour placer le curseur sur le caractère exact.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+117"/>
        <source>AI Assistant</source>
        <translation>Assistant IA</translation>
    </message>
    <message>
        <location line="-116"/>
        <source>Local-first AI — Ollama · llama.cpp (GGUF) · LM Studio · any OpenAI-compatible server. Cloud backends optional: OpenRouter, OpenAI, Azure, Ollama Cloud. Explain · Find Bugs · Refactor · Tests. Zero telemetry.</source>
        <translation>IA locale d&apos;abord — Ollama · llama.cpp (GGUF) · LM Studio · tout serveur compatible OpenAI. Moteurs cloud facultatifs&#xa0;: OpenRouter, OpenAI, Azure, Ollama Cloud. Expliquer · Trouver les bogues · Refactoriser · Tests. Aucune télémétrie.</translation>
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
        <translation>Onglet shell intégré. Exécutez git, npm, make, cargo — sans quitter l&apos;éditeur.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Compare</source>
        <translation>Comparer</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Word-level diff with red/green intra-line highlighting. Pick any two tabs or any file on disk.</source>
        <translation>Diff au niveau des mots avec mise en évidence rouge/verte à l&apos;intérieur des lignes. Choisissez deux onglets ou n&apos;importe quel fichier sur le disque.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>JSON Tools</source>
        <translation>Outils JSON</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Format · Minify · Fix + Format · AI Fix. Fixes trailing commas, unquoted keys, single quotes; says where anything else is wrong.</source>
        <translation>Mettre en forme · Minifier · Corriger + mettre en forme · Correction IA. Corrige les virgules finales, les clés sans guillemets, les apostrophes&#x202f;; indique où se trouve toute autre erreur.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>HTML Tools</source>
        <translation>Outils HTML</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Format with configurable indent, minify, check structure, AI Fix suggestions.</source>
        <translation>Mise en forme avec retrait configurable, minification, vérification de la structure, suggestions de correction IA.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>SQL Formatter</source>
        <translation>Mise en forme SQL</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>T-SQL · PL/SQL · MySQL · PostgreSQL · SQLite. UPPERCASE/lowercase keywords, custom indent.</source>
        <translation>T-SQL · PL/SQL · MySQL · PostgreSQL · SQLite. Mots-clés en MAJUSCULES/minuscules, retrait personnalisé.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Bracket Tools</source>
        <translation>Outils de crochets</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Checks for mismatched brackets / braces / parens. Auto-fix + AI Fix for anything the parser can&apos;t repair.</source>
        <translation>Détecte les crochets, accolades et parenthèses mal appariés. Correction automatique + correction IA pour ce que l&apos;analyseur ne sait pas réparer.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>REST Client</source>
        <translation>Client REST</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Built-in HTTP request tester. Pretty-prints JSON responses. Import curl commands.</source>
        <translation>Testeur de requêtes HTTP intégré. Met en forme les réponses JSON. Importe les commandes curl.</translation>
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
        <translation>Notes de réunion. L&apos;extraction par IA produit un résumé + les actions&#x202f;; les rappels se déclenchent tant que Notepatra tourne (onglet Noter non requis), tous réunis dans une liste centrale de rappels. Local d&apos;abord, sans robot.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Password Generator</source>
        <translation>Générateur de mots de passe</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Random passwords, word passphrases and SSH key pairs (Ed25519 / ECDSA / RSA) from the OS random source, with a real entropy readout. Fully offline · nothing written to disk unless you save a key · the clipboard clears itself after 30 seconds.</source>
        <translation>Mots de passe aléatoires, phrases de passe et paires de clés SSH (Ed25519 / ECDSA / RSA) à partir de la source aléatoire du système, avec un vrai calcul d&apos;entropie. Entièrement hors ligne · rien n&apos;est écrit sur le disque sauf si vous enregistrez une clé · le presse-papiers s&apos;efface tout seul au bout de 30 secondes.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Preview Pane (%1)</source>
        <translation>Volet d&apos;aperçu (%1)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Live Markdown and HTML preview beside the editor, a read-only Jupyter .ipynb viewer, and SQL notebook cells (split on &quot;-- %%&quot; lines) you run one at a time with %1.</source>
        <extracomment>%1 = a keyboard shortcut; &quot;-- %%&quot; is literal SQL notebook cell syntax, keep it.</extracomment>
        <translation>Aperçu Markdown et HTML en direct à côté de l&apos;éditeur, visionneuse Jupyter .ipynb en lecture seule, et cellules de carnet SQL (séparées par des lignes «&#xa0;-- %%&#xa0;») que vous exécutez une à une avec %1.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Data Analyst</source>
        <translation>Analyste de données</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The Data mode of the AI dock: ask about your CSV files and saved database connections in plain words and get answers with charts inline. Add sources with Manage Connections…</source>
        <translation>Le mode Données du panneau IA&#xa0;: posez des questions sur vos fichiers CSV et vos connexions de base de données enregistrées avec des mots simples, et obtenez des réponses avec graphiques intégrés. Ajoutez des sources avec Gérer les connexions…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Diagram</source>
        <translation>Diagramme</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Write flow charts, ER diagrams and system designs as .npd text with a live canvas beside it. AI Generate, Mermaid import, PNG and PDF export. Tools › Diagram.</source>
        <translation>Écrivez des organigrammes, des diagrammes ER et des conceptions système en texte .npd avec un canevas en direct à côté. Génération IA, import Mermaid, export PNG et PDF. Outils › Diagramme.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The notepatra-mcp sidecar lets Claude Desktop and other MCP clients read and edit your open tabs, local only. Every write waits for your Approve in this window. Click for the setup guide.</source>
        <translation>Le module annexe notepatra-mcp permet à Claude Desktop et à d&apos;autres clients MCP de lire et de modifier vos onglets ouverts, en local uniquement. Chaque écriture attend votre approbation dans cette fenêtre. Cliquez pour le guide d&apos;installation.</translation>
    </message>
    <message>
        <location line="+47"/>
        <source>Essential keyboard shortcuts</source>
        <translation>Raccourcis clavier essentiels</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>New file</source>
        <translation>Nouveau fichier</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open file</source>
        <translation>Ouvrir un fichier</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save</source>
        <translation>Enregistrer</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save As…</source>
        <translation>Enregistrer sous…</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save All</source>
        <translation>Tout enregistrer</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close tab</source>
        <translation>Fermer l&apos;onglet</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find</source>
        <translation>Rechercher</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Replace</source>
        <translation>Remplacer</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Go to line</source>
        <translation>Aller à la ligne</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Duplicate line</source>
        <translation>Dupliquer la ligne</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle comment</source>
        <translation>Basculer le commentaire</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Jump to matching brace</source>
        <translation>Aller à l&apos;accolade correspondante</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find next / previous</source>
        <translation>Rechercher le suivant / le précédent</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Fold all</source>
        <translation>Tout replier</translation>
    </message>
    <message>
        <location line="+44"/>
        <source>Tip: run &lt;code&gt;ollama pull qwen2.5-coder:3b&lt;/code&gt; for a local AI Assistant. With Ollama, your code stays on your machine. Cloud backends (OpenAI, OpenRouter, Azure, Ollama Cloud) are available too — opt-in.</source>
        <translation>Astuce&#xa0;: exécutez &lt;code&gt;ollama pull qwen2.5-coder:3b&lt;/code&gt; pour un Assistant IA local. Avec Ollama, votre code reste sur votre machine. Des moteurs cloud (OpenAI, OpenRouter, Azure, Ollama Cloud) sont aussi disponibles — sur option.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Don&apos;t show this tab on startup</source>
        <translation>Ne pas afficher cet onglet au démarrage</translation>
    </message>
</context>
<context>
    <name>main</name>
    <message>
        <location filename="../src/main.cpp" line="+592"/>
        <source>Another Notepatra is running but not responding — opened a temporary window; your saved session is untouched.</source>
        <translation>Une autre instance de Notepatra est en cours d&apos;exécution mais ne répond pas — une fenêtre temporaire a été ouverte&#x202f;; votre session enregistrée n&apos;est pas modifiée.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Notepatra closed unexpectedly last time.</source>
        <translation>Notepatra s&apos;est fermé de manière inattendue la dernière fois.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Could not open: %1 (not found or not a file)</source>
        <extracomment>%1 is a comma-separated list of the file paths given on the command line</extracomment>
        <translation>Impossible d&apos;ouvrir&#xa0;: %1 (introuvable ou n&apos;est pas un fichier)</translation>
    </message>
</context>
</TS>
